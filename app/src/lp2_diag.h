// lp2-nx: the port's diagnostic capture, ported from lp3-nx's app/src/lp3_diag.h (same runtime base). Header only,
// included once by renut_app.h (no new source file).
//
//   lp2_diag/registros/captura_NNN/   what L3 + R3 writes: log_recente.txt (the last log lines), io.txt (empty here: this
//                              SDK has no IO counters), estado.txt (build stamp, the last milestone and every guest
//                              thread's call chain)
//   lp2_diag/quadros/captura_NNN.bmp  the frame on screen, the same number as the folder
//   Marked lines: [LP2 session] [LP2 build] [LP2 fase] [LP2 menu] [LP2 captura] [LP2 estado]
//
// Differences from the LP3 file: LP3 used rex::lp3diag (sdk/include/rex/diag/lp3_diag.h: uptime, milestones, folder IO
// counters). This SDK has none of it, so the uptime and the milestone are kept here (lp2::diag::UptimeS / Phase /
// LastPhase) and the IO counters are left out (io.txt stays a one-line note, the heartbeat prints no file counts).
// Everything is off by default: the capture only runs on L3 + R3 (or lp2_diag_after_s), the host thread dump needs
// lp2_diag_stall_dump.
#pragma once

#include <rex/cvar.h>
#include <rex/filesystem.h>
#include <rex/logging.h>
#include <rex/logging/api.h>
#include <rex/platform.h>

#include <spdlog/sinks/base_sink.h>

#include <atomic>
#include <chrono>
#include <cstring>
#include <ctime>
#include <deque>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include <fmt/format.h>

#if REX_PLATFORM_SWITCH
#include <rex/input/switch/switch_input_driver.h>
extern "C" const char* RexSwitchLogDir(void);  // sdk/src/ui/switch_crash_hooks.c: <NRO folder>/logs/rex/
#endif
extern "C" size_t RexGuestCallChains(char* out, size_t cap);  // sdk/src/system/xthread.cpp
extern "C" const char* RexAppBuildStamp(void);                 // src/build_stamp.cpp

// lp2-nx: the whole diagnostic capture is off by default: with it false no log ring is made, no chord hook is set and no
// worker thread runs (the runtime is as it was before lp2_diag.h).
REXCVAR_DEFINE_BOOL(lp2_diag_capture, false, "LP2/Diagnostics",
                    "L3 + R3 diagnostic capture (lp2_diag/): the log ring (20000 lines), the chord hook and the diagnostics "
                    "thread. Off: none of them exists")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
// lp2-nx: the stall watchdog's host thread dump at each capture.
REXCVAR_DEFINE_BOOL(lp2_diag_stall_dump, false, "LP2/Diagnostics",
                    "The L3 + R3 capture also asks the stall watchdog for a dump of every host thread (needs "
                    "banjo_stall_watch_seconds above 0); each dump stops every thread for about 300 ms");
REXCVAR_DEFINE_INT32(lp2_diag_after_s, 0, "LP2/Diagnostics",
                     "Write a diagnostic capture (the L3 + R3 one, lp2_diag/) this many seconds after the start, with no pad "
                     "needed (0 = off; the PC bench uses it). On the Switch the capture is also L3 + R3.")
    .range(0, 3600)
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
REXCVAR_DECLARE(int32_t, banjo_stall_watch_seconds);  // profiler/profiler.cpp
REXCVAR_DECLARE(bool, log_file_writer);                // sdk/src/core/logging.cpp

namespace renut::gpu {
void Lp2RequestDrawLogBurst();  // render/draw.cpp (lp2_renut_diag_drawlog_on_capture)
// render/draw.cpp: whether a burst was asked for and is not over; the frame the renderer is on and the burst's last frame.
bool Lp2BurstProgress(uint64_t& current_frame, uint64_t& last_frame);
}

namespace lp2::diag {

// Uptime (the clock starts at the first call, made in LogSession) and the last milestone (Phase), standing in for
// LP3's rex::lp3diag::UptimeS / Phase / LastPhase.
inline double UptimeS() {
  static const auto start = std::chrono::steady_clock::now();
  return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}
inline std::mutex& PhaseMutex() {
  static std::mutex m;
  return m;
}
inline std::string& PhaseText() {
  static std::string s;
  return s;
}
inline void Phase(const char* name, const char* what) {
  {
    std::lock_guard<std::mutex> lock(PhaseMutex());
    PhaseText() = std::string(name) + ": " + what;
  }
  REXLOG_INFO("[LP2 fase] {:.1f} s {}: {}", UptimeS(), name, what);
}
inline std::string LastPhase() {
  std::lock_guard<std::mutex> lock(PhaseMutex());
  return PhaseText();
}

// The last log lines in memory, for the capture (formatted as the file's).
class RingSink final : public spdlog::sinks::base_sink<std::mutex> {
 public:
  static constexpr size_t kLines = 20000;  // a burst's every-draw lines are many (the ring only exists with lp2_diag_capture)
  std::vector<std::string> Tail() {
    std::lock_guard<std::mutex> lock(mutex_);
    return std::vector<std::string>(lines_.begin(), lines_.end());
  }

 protected:
  void sink_it_(const spdlog::details::log_msg& msg) override {
    spdlog::memory_buf_t text;
    formatter_->format(msg, text);
    lines_.emplace_back(text.begin(), text.end());
    if (lines_.size() > kLines) lines_.pop_front();
  }
  void flush_() override {}

 private:
  std::deque<std::string> lines_;
};

struct Context {
  std::shared_ptr<RingSink> ring;
  std::filesystem::path exe_dir, config, game_root;
  bool (*renderer_active)() = nullptr;  // the renderer's state, asked at capture time
  // The picture on screen (RGBX rows), for lp2_diag/quadros/; null or false: none.
  bool (*grab_frame)(uint32_t& width, uint32_t& height, size_t& stride, std::vector<uint8_t>& rgbx) = nullptr;
  std::mutex capture_mutex;
  std::thread worker;  // heartbeat, lp2_diag_after_s and the L3 + R3 captures
  std::atomic<bool> stop{false};
  // The L3 + R3 capture is only asked for from the UI thread and written by 'worker': written on the UI thread, each
  // capture held it for seconds (log, estado.txt, a 2.7 MB BMP to the SD) and the port's menu stayed unseen.
  std::atomic<bool> capture_pending{false};
};
inline Context& C() {
  static Context context;
  return context;
}

inline std::string LocalTime() {
  const std::time_t t = std::time(nullptr);
  std::tm tm{};
#if defined(_WIN32)
  localtime_s(&tm, &t);
#else
  localtime_r(&t, &tm);
#endif
  char buf[32];
  std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
  return buf;
}

inline bool RendererActive() {
  Context& c = C();
  return c.renderer_active && c.renderer_active();
}

// [LP2 session] and [LP2 build]: the first lines of every log, whatever else happens.
// After the logging is up (ReXApp::OnPostInitLogging).
inline void LogSession(const std::filesystem::path& config, const std::filesystem::path& game_root,
                       bool (*renderer_active)()) {
  Context& c = C();
  (void)UptimeS();  // the clock starts here, the first line of the log
  c.config = config;
  c.game_root = game_root;
  c.renderer_active = renderer_active;
  c.exe_dir = rex::filesystem::GetExecutableFolder();
  if (REXCVAR_GET(lp2_diag_capture)) {  // no ring (no sink on every log line) unless the capture is on
    c.ring = std::make_shared<RingSink>();
    c.ring->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] [%n] [t%t] %v");
    rex::AddSink(c.ring);
  }

  REXLOG_INFO("[LP2 session] ===== Lost Planet 2 (lp2-nx) | start {} | {} =====", LocalTime(),
              REX_PLATFORM_SWITCH ? "Switch" : "PC bench");
  REXLOG_INFO("[LP2 build] {}", RexAppBuildStamp());
  REXLOG_INFO("[LP2 session] pack={} config={} game_root={}", c.exe_dir.string(), config.string(),
              game_root.string());
  REXLOG_INFO("[LP2 session] renderer: {}; log_level={} log_file_writer={}",
              RendererActive() ? "reNut (the picture is drawn)" : "none in this build (no picture; the guest runs, GPU calls are ignored)",
              REXCVAR_GET(log_level), REXCVAR_GET(log_file_writer) ? "on" : "off");
  std::error_code ec;
  const auto crash = c.exe_dir / "logs" / "rex" / "rex_crash.log";
  if (std::filesystem::is_regular_file(crash, ec)) {
    REXLOG_INFO("[LP2 session] an earlier session left logs/rex/rex_crash.log ({} bytes): it is not from this session "
                "unless a crash is reported below",
                std::filesystem::file_size(crash, ec));
  }
  REXLOG_INFO("[LP2 session] chords: + and - together = quick menu, L + R + Right = advanced menu, L3 + R3 = "
              "diagnostic capture (lp2_diag/)");
}

// The capture (L3 + R3). Can run on any thread; one at a time.
inline void Capture(const char* reason) {
  Context& c = C();
  std::lock_guard<std::mutex> one_at_a_time(c.capture_mutex);
  // Each file is made in memory and written with one call. Line by line (log_recente.txt, 2000 lines) and row by row
  // (the BMP's 720 rows), one capture kept an FS session busy for 15-20 s and the game's reads waited behind it. The
  // time of each step goes on the "done" line.
  using CaptureClock = std::chrono::steady_clock;
  const auto ms_since = [](CaptureClock::time_point t) {
    return std::chrono::duration<double, std::milli>(CaptureClock::now() - t).count();
  };
  const auto capture_start = CaptureClock::now();

  // The frame on screen first: before any SD write, so the picture is the one the user saw when pressing (the file
  // writes below can take seconds). A second one is taken on the last frame of the draw-log burst.
  uint32_t w = 0, h = 0, w2 = 0, h2 = 0;
  size_t stride = 0, stride2 = 0;
  std::vector<uint8_t> rgbx, rgbx2;
  uint64_t frame_press = 0, frame_last = 0, burst_last = 0;
  renut::gpu::Lp2BurstProgress(frame_press, burst_last);
  auto step = CaptureClock::now();
  const bool grabbed = RendererActive() && c.grab_frame && c.grab_frame(w, h, stride, rgbx);
  double grab_ms = ms_since(step);
  // Wait until the burst has ended (about 3 s at most) before the ring is copied: its lines are the burst's.
  bool grabbed2 = false, tried2 = false, timed_out = false, waited = false;
  step = CaptureClock::now();
  {
    uint64_t cur = 0, last = 0;
    while (renut::gpu::Lp2BurstProgress(cur, last)) {
      waited = true;
      if (!tried2 && last > 0 && cur >= last) {  // the burst's last frame is the one being built: its picture
        tried2 = true;
        frame_last = cur;
        grabbed2 = RendererActive() && c.grab_frame && c.grab_frame(w2, h2, stride2, rgbx2);
      }
      if (ms_since(step) > 3000.0) {
        timed_out = true;
        break;
      }
      std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
  }
  const double wait_ms = ms_since(step);

  std::error_code ec;
  const auto base = c.exe_dir / "lp2_diag" / "registros";
  int n = 1;
  while (std::filesystem::exists(base / fmt::format("captura_{:03d}", n), ec) && n < 999) ++n;
  const auto dir = base / fmt::format("captura_{:03d}", n);
  std::filesystem::create_directories(dir, ec);
  if (ec) {
    REXLOG_ERROR("[LP2 captura] cannot make {}: {}", dir.string(), ec.message());
    return;
  }
  REXLOG_INFO("[LP2 captura] request ({}): capture {} -> {}; frame at the press {}, burst last frame {}{}", reason, n,
              dir.string(), frame_press, burst_last,
              waited ? fmt::format("; waited {:.0f} ms for the burst{}", wait_ms, timed_out ? " (timed out)" : "")
                     : std::string(""));

  step = CaptureClock::now();
  size_t lines = 0;
  if (c.ring) {
    const std::vector<std::string> tail = c.ring->Tail();
    size_t bytes = 0;
    for (const std::string& line : tail) bytes += line.size();
    std::string text;
    text.reserve(bytes);
    for (const std::string& line : tail) {
      text += line;
      ++lines;
    }
    std::ofstream out(dir / "log_recente.txt", std::ios::binary);
    out.write(text.data(), std::streamsize(text.size()));
  }
  const double log_ms = ms_since(step);
  step = CaptureClock::now();
  {
    // LP3 wrote its SDK IO counter table here (rex::lp3diag::SummaryText); this SDK has no such counters.
    const std::string text = "(no IO counters in this SDK)\n";
    std::ofstream out(dir / "io.txt", std::ios::binary);
    out.write(text.data(), std::streamsize(text.size()));
  }
  const double io_ms = ms_since(step);
  step = CaptureClock::now();
  {
    std::ostringstream out;  // made here, written below in one call
    out << "Lost Planet 2 (lp2-nx) capture " << n << " (" << reason << ") at " << LocalTime() << ", uptime "
        << UptimeS() << " s\n"
        << RexAppBuildStamp() << "\n\n"
        << "pack " << c.exe_dir.string() << "\nconfig " << c.config.string() << "\ngame_root " << c.game_root.string()
        << "\n\n"
        << "renderer: " << (RendererActive() ? "reNut" : "none in this build") << "\n"
        << "frames: "
        << (RendererActive() ? "lp2_diag/quadros/captura_NNN.bmp, the same number as this folder (when the grab worked)"
                             : "none, there is no renderer in this build")
        << "\n"
        << "last milestone: " << LastPhase() << "\n\n"
        << "guest threads, each with its r1 and the return addresses of its frames (as the stall dumps print them):\n";
    static char chains[65536];
    const size_t len = RexGuestCallChains(chains, sizeof(chains));
    out << (len ? std::string(chains, len) : std::string("(none: the guest has no threads yet)\n"));
    const std::string text = out.str();
    std::ofstream file(dir / "estado.txt", std::ios::binary);
    file.write(text.data(), std::streamsize(text.size()));
  }
  const double estado_ms = ms_since(step);
#if REX_PLATFORM_SWITCH
  // The stall watchdog (profiler/stall_watch_switch.cpp) dumps every host thread on request: a file named stall_dump in
  // logs/rex/. It only runs when banjo_stall_watch_seconds is above 0; its dump goes to rex_profile.log.
  bool host_threads = false;
  // Only with lp2_diag_stall_dump: each dump stops every thread for 250-340 ms.
  if (REXCVAR_GET(lp2_diag_stall_dump) && REXCVAR_GET(banjo_stall_watch_seconds) > 0) {
    if (const char* dir_rex = RexSwitchLogDir(); dir_rex && dir_rex[0]) {
      std::ofstream trigger(std::string(dir_rex) + "stall_dump", std::ios::binary);
      host_threads = trigger.good();
    }
  }
  REXLOG_INFO("[LP2 captura] host thread dump: {}", host_threads
                  ? "asked of the stall watchdog (see logs/rex/rex_profile.log)"
                  : "not asked (set lp2_diag_stall_dump = true and banjo_stall_watch_seconds = 5 in lp2.toml to have it)");
#endif
  // The pictures grabbed above: 24-bit BMPs (no compression to write, opens anywhere), the frame number in the name.
  std::string frame_note = RendererActive() ? "the renderer gave no picture" : "none, no renderer in this build";
  double bmp_ms = 0;
  const auto write_bmp = [&](const std::filesystem::path& path, uint32_t bw, uint32_t bh, size_t bstride,
                             const std::vector<uint8_t>& px) -> std::string {
    if (!bw || !bh || px.size() < size_t(bh - 1) * bstride + size_t(bw) * 4) return "the picture is empty";
    const uint32_t row = (bw * 3 + 3) & ~3u;
    const uint32_t image_size = row * bh, file_size = 54 + image_size;
    uint8_t hdr[54] = {'B', 'M'};
    auto put32 = [&hdr](int at, uint32_t v) {
      for (int i = 0; i < 4; ++i) hdr[at + i] = uint8_t(v >> (8 * i));
    };
    put32(2, file_size);
    put32(10, 54);
    put32(14, 40);
    put32(18, bw);
    put32(22, bh);
    hdr[26] = 1;
    hdr[28] = 24;
    put32(34, image_size);
    // The whole file in one buffer and one write.
    std::vector<uint8_t> bmp(file_size, 0);
    std::memcpy(bmp.data(), hdr, sizeof(hdr));
    for (uint32_t y = 0; y < bh; ++y) {  // BMP rows go bottom-up, BGR
      const uint8_t* src = px.data() + size_t(bh - 1 - y) * bstride;
      uint8_t* line = bmp.data() + 54 + size_t(y) * row;
      for (uint32_t x = 0; x < bw; ++x) {
        line[x * 3 + 0] = src[x * 4 + 2];
        line[x * 3 + 1] = src[x * 4 + 1];
        line[x * 3 + 2] = src[x * 4 + 0];
      }
    }
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(bmp.data()), std::streamsize(bmp.size()));
    out.flush();
    return out.good() ? fmt::format("{} ({}x{})", path.string(), bw, bh) : "the BMP could not be written";
  };
  step = CaptureClock::now();
  if (grabbed || grabbed2) {
    const auto qdir = c.exe_dir / "lp2_diag" / "quadros";
    std::filesystem::create_directories(qdir, ec);
    if (grabbed)
      frame_note = write_bmp(qdir / fmt::format("captura_{:03d}_f{}.bmp", n, frame_press), w, h, stride, rgbx);
    if (grabbed2)
      frame_note += "; burst end: " +
                    write_bmp(qdir / fmt::format("captura_{:03d}_burst_end_f{}.bmp", n, frame_last), w2, h2, stride2, rgbx2);
  }
  bmp_ms = ms_since(step);
  REXLOG_INFO("[LP2 captura] done: log_recente.txt ({} lines), io.txt, estado.txt in {}; frame: {}; times: log_recente "
              "{:.0f} ms, io {:.0f} ms, estado {:.0f} ms, frame grab {:.0f} ms, BMP {:.0f} ms, {:.0f} ms in all",
              lines, dir.string(), frame_note, log_ms, io_ms, estado_ms, grab_ms, bmp_ms, ms_since(capture_start));
}

// A chord of the port menu model (rex::input::nx::Chord): logged, and L3 + R3 writes the capture.
inline void OnChord(int chord) {
  // The chord is only passed on here; the menu opens when the UI thread gets to it.
  const char* menu_note = RendererActive() ? "passed to the menu" : "the menu is not drawn: this build has no renderer";
  switch (chord) {
    case 0:
      REXLOG_INFO("[LP2 menu] chord + and - (quick menu) detected: {}", menu_note);
      break;
    case 1:
      REXLOG_INFO("[LP2 menu] chord L + R + Right (advanced menu) detected: {}", menu_note);
      break;
    case 2:
      if (C().capture_pending.exchange(true))
        REXLOG_INFO("[LP2 menu] chord L3 + R3 (diagnostic capture) detected: a capture is still being written, this one "
                    "is left out");
      else {
        // The draw-log burst starts at the press (the capture's worker comes later).
        renut::gpu::Lp2RequestDrawLogBurst();
        REXLOG_INFO("[LP2 menu] chord L3 + R3 (diagnostic capture) detected: written by the diagnostics thread");
      }
      break;
    default:
      break;
  }
}

// After the runtime is set up (ReXApp::OnPostSetup).
inline void Start() {
  Context& c = C();
  if (!REXCVAR_GET(lp2_diag_capture)) return;  // off: no chord hook, no worker thread
#if REX_PLATFORM_SWITCH
  rex::input::nx::SetChordHook(&OnChord);
#endif
  // One small thread: the [LP2 estado] heartbeat (every 10 s for the first five minutes, then every minute: a log that
  // goes quiet says whether the process is gone) and, for the PC bench, lp2_diag_after_s (the capture after a delay:
  // the bench has no pad driver here). It only reads counters and logs.
  const int after = REXCVAR_GET(lp2_diag_after_s);
  c.worker = std::thread([after] {
    Context& ctx = C();
    double next_beat_s = 10.0;
    bool captured = after <= 0;
    while (!ctx.stop.load()) {
      std::this_thread::sleep_for(std::chrono::milliseconds(20));  // the press is answered with the frame on screen
      const double now = UptimeS();
      if (!captured && now >= after) {
        captured = true;
        Capture("lp2_diag_after_s");
      }
      if (ctx.capture_pending.load()) {  // the L3 + R3 capture, off the UI thread
        Capture("L3+R3");
        ctx.capture_pending.store(false);
      }
      if (now >= next_beat_s) {
        next_beat_s = now + (now < 300.0 ? 10.0 : 60.0);
        REXLOG_INFO("[LP2 estado] up {:.0f} s; last milestone: {}", now, LastPhase());
      }
    }
  });
}

// At the end of the run: the last milestone, so a log always ends with where it got.
inline void Stop() {
  Context& c = C();
  c.stop.store(true);
  if (c.worker.joinable()) c.worker.join();
  const std::string last = LastPhase();
  REXLOG_INFO("[LP2 fase] end of the run at {:.1f} s; last milestone: {}", UptimeS(),
              last.empty() ? "(none)" : last);
}

}  // namespace lp2::diag
