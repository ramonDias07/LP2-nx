// lp2-nx (2026-11-29, t49/t50): the on-demand clock boost and the frame totals. Included ONCE, at the end of
// renut_engine/gpu/banjo_renut_tuning.cpp (so it adds no .cpp and no CMake change). Taken from lp3-nx's lp3_bench_impl.h
// (its clock part, end of the file) without the in-game A/B bench; the frame totals replace lp3::bench::FrameTotals.
#pragma once
#include "lp2_clock.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include <rex/cvar.h>
#include <rex/logging.h>

// lp2-nx (2026-11-28): the GPU totals StatsGpuFrame keeps (banjo_renut_tuning.cpp), and the Swap count the clock's OnSwap keeps.
namespace banjo::renut_gpu {
extern std::atomic<uint64_t> g_lp2_gpu_ns, g_lp2_gpu_frames;
}
namespace lp2::frame {
namespace {
std::atomic<uint64_t> g_swaps{0};  // every Swap since the start (the clock boost; the overlay's startup check)
std::atomic<uint64_t> g_shown{0};  // lp2-nx (2026-12-07, t36): every image shown (the overlay's FPS)
}  // namespace
void NoteShown() { g_shown.fetch_add(1, std::memory_order_relaxed); }
uint64_t Shown() { return g_shown.load(std::memory_order_relaxed); }
void Totals(uint64_t* swaps, uint64_t* gpu_ns, uint64_t* gpu_frames) {
  *swaps = g_swaps.load(std::memory_order_relaxed);
  *gpu_ns = banjo::renut_gpu::g_lp2_gpu_ns.load(std::memory_order_relaxed);
  *gpu_frames = banjo::renut_gpu::g_lp2_gpu_frames.load(std::memory_order_relaxed);
}
}  // namespace lp2::frame
#if defined(__SWITCH__)
#include <pthread.h>  // lp2-nx (2026-11-29, t50, like XMOW 0.1.35d): the clock worker is a pthread
#include <switch.h>   // lp2-nx (2026-12-10, like gears2-nx): idle ticks, the GPU load ioctl, the CPU-only clkrst read
#endif
#include <string_view>
// lp2-nx (2026-11-29, t50, like XMOW 0.1.35d): the clock options, a line-by-line port of XMOW's xmow_cpu_clock.cpp (CPU
// BOOST: 0.1.35d; GPU BOOST: the same mechanism for the GPU, 0.1.35e, tested in XMOW's test 62) and xmow_gpu_boost.cpp
// (OFFICIAL GPU BOOST + BOOST WITH RAM 1600). Table and reasons: lp3-nx docs/diag/t50-clock-like-xmow.md. Replaces t49's own
// design (one boost state for three clocks, EMC set by clkrst, 3-session reads, "not ours any more -> give up").
//  - CPU BOOST / GPU BOOST are CEILINGS: the clock stays where it is (stock or a sys-clk / HorizonOC profile) and goes up
//    to the ceiling only while the average frame interval is above 1.1 x 33.33 ms (below ~27 fps) for 0.25 s; a boost
//    lasts at least 2 s and ends 3 s after the need ends, giving back the clock read when it started. While boosting the
//    worker ticks every 0.1 s and sets the ceiling again whenever the clock was put back to that base (the system / a
//    clock tool rewriting its own value: the boost wins while needed). A clock moved to any OTHER value 3 times in 30 s =
//    another tool owns it: that part pauses until its row changes.
//  - When both ceilings are on and a need starts, the GPU boost starts when the GPU is busy >= 85 % of the time, else the
//    CPU; with no GPU busy measure both. The GPU never touches the memory clock (XMOW does not either).
//  - lp2-nx (2026-12-10, like gears2-nx / Melhorar Ports): the frame-rate rule and the routing above are REPLACED by the
//    load rule: each boost follows its own load (CPU: the busiest of the game's 3 cores, idle ticks; GPU: the driver's
//    PMU_GET_GPU_LOAD); 1 s at >= 99 % at the base clock starts it; every 3 s load x ceiling / base < 99 % ends it; the
//    CPU is checked every 0.05 s while boosting. Without a load measure the old frame-rate rule is the fallback.
//  - Every clkrst call is initialize / open session / call / close session / exit (sdk switch_apm.cpp RexSwitchClkRead /
//    RexSwitchClkSet); a read is the CPU and the GPU only (2 sessions), at most once per tick.
//  - The worker is a pthread, detached with pthread_detach (its return value ignored, as XMOW: std::thread::detach throws
//    ENOSYS on libnx, the t49 crash).
extern "C" {
int RexSwitchClkRead(uint32_t* cpu_hz, uint32_t* gpu_hz, uint32_t* emc_hz);  // sdk/src/ui/switch_apm.cpp; emc_hz may be null
int RexSwitchClkSet(int which, uint32_t hz);                                  // 0 CPU, 1 GPU, 2 EMC; 1 = accepted
void RexSwitchApmRequestGpuMhz(int mhz);
void RexSwitchApmAllowRam1600(int allow);
void RexSwitchApmApply(void);
int RexSwitchApmRestore(void);
int RexSwitchApmActive(void);
int RexSwitchApmTried(void);     // lp2-nx t101: 1 = the last request was carried out (applied or really rejected)
int RexSwitchApmHandheld(void);  // lp2-nx t101: 1 = apm itself is in the handheld mode now
int RexSwitchDockedEffective(void);
}
REXCVAR_DECLARE(bool, banjo_gpu_boost);  // cpu/banjo_enhancements.cpp

// lp2-nx (2026-11-29, t50, like XMOW 0.1.35d): xmow_gpu_boost. The key keeps its t49 name so a saved value still works.
REXCVAR_DEFINE_BOOL(lp2_factory_boost, true, "LP2/Clock",
                    "lp2-nx: OFFICIAL GPU BOOST (XMOW's xmow_gpu_boost): the official GPU profile of 460.8 MHz (apm), "
                    "handheld only; docked it does nothing. Turning it off restores the previous profile. Live.");
// lp2-nx (2026-11-29, t50, like XMOW 0.1.35d): xmow_gpu_boost_ram1600.
REXCVAR_DEFINE_BOOL(lp2_factory_ram1600, true, "LP2/Clock",
                    "lp2-nx: BOOST WITH RAM 1600 (XMOW's xmow_gpu_boost_ram1600): the GPU boost uses the official handheld "
                    "mode GPU 460 + RAM 1600 (fixes audio crackle at stock CPU). Live.");
// lp2-nx (2026-11-29, t50, like XMOW 0.1.35d): xmow_cpu_mhz (XMOW's code default is 0; 1785 is the value of the user's
// tested XMOW config, which the user calls XMOW's default). The key keeps its t49 name: the user's saved OFF still works.
REXCVAR_DEFINE_INT32(lp2_cpu_boost_mhz, 1428, "LP2/Clock",
                     "lp2-nx: CPU boost CEILING in MHz (clkrst), handheld and docked: 0 = off (the port never touches the CPU "
                     "clock), 1224, 1428, 1581 or 1785 (any other value becomes the nearest one). The CPU stays at the "
                     "system's rate and goes up to this clock when its busiest core is at 90 % load for 1 s; every 3 s the "
                     "load is checked again and the CPU comes back when the base clock would no longer be saturated, when "
                     "set to 0 and when the game closes. If sys-clk or HorizonOC also "
                     "sets the CPU the port pauses itself and keeps that clock. Live");
// lp2-nx t101 (2026-12-30, diff review b #1): v1.2.2 ended every CPU boost about 3 s after the frame rate was fine (its load
// test was the wrong way round); the corrected rule keeps it for as long as the base clock would be saturated. Both here, to
// compare the console's power without another build.
REXCVAR_DEFINE_INT32(lp2_cpu_boost_end_rule, 0, "LP2/Clock",
                     "lp2-nx: when a CPU boost ends. 0: when the load check (every 3 s) says the base clock would no longer be "
                     "saturated. 1: also when the frame rate has been fine (above ~27 fps) for 3 s, as v1.2.2 did (shorter "
                     "boosts, started again more often). Live")
    .range(0, 1);
// lp2-nx (2026-11-29, t50, like XMOW 0.1.35e xmow_gpu_boost_teto): the list the user approved, 0 / 614 / 768.
REXCVAR_DEFINE_INT32(lp2_gpu_boost_mhz, 614, "LP2/Clock",
                     "lp2-nx: GPU boost CEILING in MHz (clkrst), handheld and docked: 0 = off, 614 or 768 (any other value "
                     "becomes the nearest one). The GPU stays at the rate it has (the official GPU boost's 460, a HorizonOC "
                     "profile, the docked 768) and goes up to this clock when the GPU load is 99 % for 1 s; every 3 s the load is "
                     "checked again and the GPU comes back when the base clock would no longer be saturated, when set to 0 "
                     "and when the game closes. Nothing happens when the GPU already runs at or above the ceiling. If sys-clk or HorizonOC also "
                     "sets the GPU the port pauses that part. Live");

namespace plume {
bool Deko3DCompileBoostActive();  // lp2-nx t69 (plume_deko3d.h): LOAD BOOST's FastLoad is on
}

namespace renut::gpu {
bool DynamicResolutionCanStepDown();     // lp2-nx t73 (render/surfaces.cpp): a lower dynamic resolution step is left
int32_t DynamicResolutionLinesNow();     // the 3D's lines now (0: dynamic resolution off)
}

namespace lp2::clock {
namespace {

using Clk = std::chrono::steady_clock;

constexpr int kAllowed[] = {0, 1224, 1428, 1581, 1785};
constexpr int kAllowedGpu[] = {0, 614, 768};
constexpr uint32_t kTolHz = 5000000u;              // 5 MHz: the clock tables round differently
constexpr int64_t kOtherWindowNs = 30000000000LL;  // 30 s
constexpr size_t kOthersToPause = 3;               // another tool seen this many times in the window: pause
// lp2-nx (2026-11-29, t50 log 07:49:49): appletSetCpuBoostMode(FastLoad), used by deko3d while a draw waits on a
// shader compile, drops the GPU to 76.8 MHz for its duration. Below this rate the reading is the system's temporary
// one: no boost starts from it, and it never counts as a tool.
constexpr uint32_t kGpuFloorHz = 300000000u;
constexpr int64_t kTickActiveNs = 250000000LL;     // 0.25 s while a ceiling is on (load check)
constexpr int64_t kTickBoostNs = 100000000LL;      // 0.1 s while only the GPU boost is on
constexpr int64_t kTickCpuBoostNs = 50000000LL;    // 0.05 s while the CPU boost is on (CPU-only read, see the top)
constexpr int64_t kGpuCheckNs = 100000000LL;       // the GPU rate is read at most every 0.1 s
constexpr int64_t kBetweenLogsNs = 5000000000LL;   // at most one change line per 5 s
constexpr int64_t kGapNs = 3000000000LL;           // ticks further apart than this: the console slept (resume)
// lp2-nx (2026-12-10, like gears2-nx): the load rule.
constexpr double kLoadPct = 99.0;                  // saturated
constexpr double kCpuLoadPct = 90.0;               // CPU boost threshold (Gears 2: bad scenes sat at 86-94 %)
constexpr int64_t kStartWinNs = 1000000000LL;      // 1 s saturated at the base clock starts a boost
constexpr int64_t kCheckNs = 3000000000LL;         // a boost is checked again every 3 s
constexpr int kCores = 3;                          // the cores an application runs on
constexpr int64_t kSamplerNs = 100000000LL;        // each core's idle ticks read every 0.1 s
// lp2-nx t101 (2026-12-30, review cpu-core #6): a core without a new reading counts with its last one, up to this age.
constexpr int64_t kCoreKeepNs = 500000000LL;
constexpr int kNoNewTicksToFallback = 60;          // ticks in a row without any reading (3 s boosting): no measure

std::atomic<bool> g_paused_pub{false};
std::atomic<bool> g_thread_started{false};
std::atomic<bool> g_exit{false};
std::atomic<bool> g_atexit{false};
std::atomic<uint32_t> g_resets_cpu{0};  // times the CPU rate was found moved and set again
std::atomic<uint32_t> g_resets_gpu{0};

// Frame-rate fallback (no load measure), written by OnSwap (game thread), read by the worker.
constexpr float kAlpha = 0.2f;                    // ~8 frames
constexpr float kLimitMs = 33.333f * 1.10f;       // average frame interval above this = below ~27 fps = need
constexpr float kMaxSampleMs = 250.0f;            // one stall (loading, sleep) must not swamp the average
constexpr int64_t kNeedNs = 250000000LL;          // need must last this long to start a boost
constexpr int64_t kBoostMinNs = 2000000000LL;     // a boost stays at least 2 s
constexpr int64_t kNoNeedNs = 3000000000LL;       // and ends after 3 s without need
constexpr int64_t kSummaryNs = 60000000000LL;     // counters line every 60 s
std::atomic<float> g_avg_ms{0.0f};
std::atomic<int64_t> g_need_since{0};  // ns since when the average is above the limit, 0 = no need
// lp2-nx t55 (menu standard 13/12, copied from lp3-nx t92): a real drop below ~24 fps for 1 s starts the CPU and GPU
// boost even when no load reaches its threshold, and a boost never ends while the frame rate stays below ~24 fps.
constexpr float kLowMs = 1000.0f / 24.0f;
std::atomic<int64_t> g_low_since{0};   // ns since when the average is above kLowMs, 0 = not low
std::atomic<bool> g_released{false};   // Release .. Resume: the focus is away, the worker sets nothing
std::atomic<bool> g_active_pub{false};
// The official GPU boost: an apply or a restore is running on its thread. (Here since t101: TickGpu waits for it.)
std::atomic<bool> g_factory_busy{false};

// Time-weighted average of a load (%).
struct LoadAcc {
  double sum = 0.0;
  int64_t t = 0;
  void Add(double v, int64_t dt) {
    sum += v * double(dt);
    t += dt;
  }
  double Avg() const { return t > 0 ? sum / double(t) : -1.0; }
  void Reset() {
    sum = 0.0;
    t = 0;
  }
};

std::mutex g_lock;  // guards `g`, `gg` and every clkrst call of the worker and of Shutdown
struct State {
  bool held = false;     // we took the CPU rate (orig is the one to give back)
  uint32_t orig_hz = 0;
  int set_mhz = 0;       // the rate we asked for last (MHz), 0 = none
  int last_want = -1;    // lp2_cpu_boost_mhz (normalized) at the last tick
  bool paused = false;
  std::vector<int64_t> others;  // ns of the changes to a value that is not the base
  std::vector<int64_t> all;     // ns of every change away from what we set
  bool dock_known = false;
  bool dock = false;
  int64_t last_tick_ns = 0;
  int64_t last_log_ns = 0;
  bool boost = false;    // false = IDLE: the base rate, the port touches nothing
  int64_t boost_since_ns = 0;
  int64_t last_need_ns = 0;
  LoadAcc acc;           // the load since the last decision
  // lp2-nx t101 (2026-12-30, review verificacao-resto "New bug"): the figures of the line that says why a boost ended.
  int checks = 0;            // 3 s load checks made in this boost
  double check_avg = -1.0;   // the last check: busiest core (%), and the same scaled to the base clock
  double check_eq = -1.0;
  uint32_t kept_start = 0;   // g_cpu_kept when the boost started
  LoadAcc minute;        // the load over the 60 s summary window
  int64_t boost_acc_ns = 0;  // time in BOOST in the current 60 s window
  int64_t window_start_ns = 0;
  uint32_t resets_cpu_start = 0;
  uint32_t resets_gpu_start = 0;
} g;

// The GPU boost state, independent of the CPU one (own base, timers and pause). Guarded by g_lock.
struct GpuState {
  bool boost = false;
  uint32_t base_hz = 0;  // the GPU rate read when the boost started (given back at the end)
  int set_mhz = 0;       // ceiling asked for
  int last_want = -1;
  bool paused = false;
  std::vector<int64_t> others;
  std::vector<int64_t> all;
  bool dock_known = false;
  bool dock = false;
  int64_t boost_since_ns = 0;
  int64_t last_need_ns = 0;
  int64_t last_read_ns = 0;
  LoadAcc acc;
  LoadAcc minute;
  int64_t boost_acc_ns = 0;
} gg;
std::atomic<bool> g_gpu_active_pub{false};
std::atomic<bool> g_gpu_paused_pub{false};

int64_t NowNs() {
  return std::chrono::duration_cast<std::chrono::nanoseconds>(Clk::now().time_since_epoch()).count();
}

// ---- load measures (gears2-nx 2026-12-10) ----
// CPU: one sampler thread pinned to each of the game's cores reads that core's idle ticks (the kernel gives them only
// to a thread running on the core) every 0.1 s; the worker turns two readings into the share of time the core was busy.
struct CoreSample {
  std::atomic<uint64_t> tick{0};
  std::atomic<uint64_t> idle{0};
};
CoreSample g_core[kCores];
struct CoreLast {
  uint64_t tick = 0, idle = 0;
  double busy = -1.0;   // lp2-nx t101 (review cpu-core #6): the last busy share (%) of this core, -1 = none yet
  int64_t busy_ns = 0;  // and when it was read
};
CoreLast g_core_last[kCores];
uint32_t g_cpu_kept = 0;  // readings whose busiest core was one without a new sample (worker only)
int g_cpu_no_new = 0;     // ticks in a row without any reading (worker only)
int g_cpu_measure = 0;  // 0 not known yet, 1 ok, -1 none (worker only)
int64_t g_cpu_measure_since = 0;
int g_gpu_measure = 0;  // 0 not opened yet, 1 ok, -1 none (worker only)
#if defined(__SWITCH__)
Thread g_sampler[kCores];
u32 g_nv_fd = 0;

void SamplerMain(void* arg) {
  const int c = int(reinterpret_cast<intptr_t>(arg));
  while (!g_exit.load(std::memory_order_relaxed)) {
    u64 idle = 0;
    if (R_SUCCEEDED(svcGetInfo(&idle, InfoType_IdleTickCount, INVALID_HANDLE, UINT64_MAX))) {
      g_core[c].idle.store(idle, std::memory_order_relaxed);
      g_core[c].tick.store(svcGetSystemTick(), std::memory_order_release);
    }
    svcSleepThread(kSamplerNs);
  }
}
#endif

void StartSamplers() {
#if defined(__SWITCH__)
  for (int c = 0; c < kCores; ++c) {
    // Priority 0x20 (above the game's usual 0x2C): a few microseconds every 0.1 s, so a busy core still gets its reading.
    Result rc = threadCreate(&g_sampler[c], SamplerMain, reinterpret_cast<void*>(intptr_t(c)), nullptr, 0x4000, 0x20, c);
    if (R_SUCCEEDED(rc)) rc = threadStart(&g_sampler[c]);
    if (R_FAILED(rc)) REXLOG_WARN("[LP2 clock] CPU load sampler on core {} did not start (0x{:X})", c, unsigned(rc));
  }
#endif
}

// The busiest core's busy share (%) since the previous call; -2 = measured, but no new reading since the previous call
// (the worker ticks faster than the samplers while boosting, and while the measure is still being checked); -1 = no
// measure (the frame-rate fallback).
double SampleCpuLoad(int64_t now) {
  if (g_cpu_measure < 0) return -1.0;
  bool fresh = false;       // a core has a new reading
  double best_new = -1.0;   // the busiest of the cores with a new reading
  for (int c = 0; c < kCores; ++c) {
    uint64_t t = g_core[c].tick.load(std::memory_order_acquire);
    uint64_t i = g_core[c].idle.load(std::memory_order_relaxed);
    if (g_core[c].tick.load(std::memory_order_acquire) != t) {  // written in between: read again
      t = g_core[c].tick.load(std::memory_order_acquire);
      i = g_core[c].idle.load(std::memory_order_relaxed);
    }
    if (t == 0) continue;
    CoreLast& last = g_core_last[c];
    if (last.tick == 0 || t < last.tick || i < last.idle) {
      last = {t, i};
      continue;
    }
    if (t == last.tick) continue;  // no new reading yet (the worker ticks faster than the sampler while boosting)
    const double busy = 100.0 * (1.0 - double(i - last.idle) / double(t - last.tick));
    last = {t, i, std::clamp(busy, 0.0, 100.0), now};
    best_new = std::max(best_new, last.busy);
    fresh = true;
  }
  // lp2-nx t101 (2026-12-30, review cpu-core #6): the samplers are not in step with each other nor with the 0.05 s ticks, so
  // one tick can see only some of the cores. The busiest is taken over all of them, the others with their last reading.
  double best = -1.0;
  if (fresh) {
    for (const CoreLast& last : g_core_last) {
      if (last.busy >= 0.0 && now - last.busy_ns <= kCoreKeepNs) best = std::max(best, last.busy);
    }
    if (best > best_new) ++g_cpu_kept;
  }
  if (g_cpu_measure == 0) {
    if (g_cpu_measure_since == 0) g_cpu_measure_since = now;
    if (best >= 0.0) {
      g_cpu_measure = 1;
      REXLOG_WARN("[LP2 clock] CPU load measure: per-core idle ticks OK (busiest core {:.0f}%)", best);
    } else if (now - g_cpu_measure_since > 3000000000LL) {
      g_cpu_measure = -1;
      REXLOG_WARN("[LP2 clock] CPU load measure: NONE (no idle ticks in 3 s): CPU BOOST follows the frame rate");
    }
  }
  if (best >= 0.0) {
    g_cpu_no_new = 0;
    return best;
  }
  if (g_cpu_measure < 0) return -1.0;
  // lp2-nx t101 (2026-12-30): samplers that stopped answering must not hold a boost for ever: the frame-rate rule decides
  // until a reading comes back.
  if (g_cpu_measure > 0 && ++g_cpu_no_new >= kNoNewTicksToFallback) {
    static bool said = false;
    if (!said) {
      said = true;
      REXLOG_WARN("[LP2 clock] CPU load measure: no new reading in {} ticks: CPU BOOST follows the frame rate meanwhile",
                  g_cpu_no_new);
    }
    return -1.0;
  }
  return -2.0;
}

// lp2-nx t101 (2026-12-30, review verificacao-resto "New bug"): what SampleCpuLoad's value means. The old test (load > -1.5)
// had it the wrong way round: "no new reading" (-2) went to the frame-rate rule and "no measure" (-1) to the load rule.
bool CpuLoadNoNew(double load) { return load < -1.5; }                        // -2: measured, nothing new this tick
bool CpuLoadMeasured(double load) { return load >= 0.0 || CpuLoadNoNew(load); }  // the load rule decides

// The GPU load (%) from the driver; -1 = no measure.
double SampleGpuLoad() {
#if defined(__SWITCH__)
  if (g_gpu_measure < 0) return -1.0;
  if (g_gpu_measure == 0) {
    Result rc = nvInitialize();  // reference counted: deko3d holds it already
    if (R_SUCCEEDED(rc)) {
      rc = nvOpen(&g_nv_fd, "/dev/nvhost-ctrl-gpu");
      if (R_FAILED(rc)) nvExit();
    }
    if (R_FAILED(rc)) {
      g_gpu_measure = -1;
      REXLOG_WARN("[LP2 clock] GPU load measure: NONE (nvhost-ctrl-gpu 0x{:X}): GPU BOOST follows the frame rate",
                  unsigned(rc));
      return -1.0;
    }
    g_gpu_measure = 1;
  }
  u32 load = 0;  // per mille
  const Result rc = nvIoctl(g_nv_fd, 0x80044715u, &load);  // NVGPU_GPU_IOCTL_PMU_GET_GPU_LOAD
  if (R_FAILED(rc)) {
    REXLOG_WARN("[LP2 clock] GPU load measure: NONE (PMU_GET_GPU_LOAD 0x{:X}): GPU BOOST follows the frame rate",
                unsigned(rc));
    nvClose(g_nv_fd);
    nvExit();
    g_gpu_measure = -1;
    return -1.0;
  }
  static bool said = false;
  if (!said) {
    said = true;
    REXLOG_WARN("[LP2 clock] GPU load measure: driver counter OK ({:.1f}%)", load / 10.0);
  }
  return std::min(100.0, load / 10.0);
#else
  g_gpu_measure = -1;
  return -1.0;
#endif
}

// A value that is not allowed becomes the nearest allowed one (logged once).
int NormalizeGpu(int32_t asked) {
  int best = 0;
  int64_t dist = INT64_MAX;
  for (const int p : kAllowedGpu) {
    const int64_t d = std::llabs(int64_t(asked) - int64_t(p));
    if (d < dist) {
      dist = d;
      best = p;
    }
  }
  if (best != asked) {
    static int32_t warned = INT32_MIN;
    if (warned != asked) {
      warned = asked;
      REXLOG_WARN("[LP2 clock] lp2_gpu_boost_mhz {} is not an allowed value (0 / 614 / 768): using {}", asked, best);
    }
  }
  return best;
}

int Normalize(int32_t asked) {
  int best = 0;
  int64_t dist = INT64_MAX;
  for (const int p : kAllowed) {
    const int64_t d = std::llabs(int64_t(asked) - int64_t(p));
    if (d < dist) {
      dist = d;
      best = p;
    }
  }
  if (best != asked) {
    static int32_t warned = INT32_MIN;
    if (warned != asked) {
      warned = asked;
      REXLOG_INFO("[LP2 clock] lp2_cpu_boost_mhz {} is not an allowed value (0 / 1224 / 1428 / 1581 / 1785): using {}", asked,
                  best);
    }
  }
  return best;
}

bool SetCpu(uint32_t hz) { return RexSwitchClkSet(0, hz) != 0; }
bool SetGpu(uint32_t hz) { return RexSwitchClkSet(1, hz) != 0; }

// The CPU rate alone: one clkrst session instead of two (the 0.05 s check while the CPU boost is on).
uint32_t ReadCpuOnly() {
#if defined(__SWITCH__)
  if (R_FAILED(clkrstInitialize())) return 0;
  u32 hz = 0;
  ClkrstSession ses{};
  if (R_SUCCEEDED(clkrstOpenSession(&ses, PcvModuleId_CpuBus, 3))) {
    if (R_FAILED(clkrstGetClockRate(&ses, &hz))) hz = 0;
    clkrstCloseSession(&ses);
  }
  clkrstExit();
  return hz;
#else
  return 0;
#endif
}

// Clocks read at most once per tick, only when a path needs them.
struct Reads {
  bool done = false, cpu_done = false;
  uint32_t cpu = 0, gpu = 0;
  void Read() {  // both (2 sessions)
    if (done) return;
    done = cpu_done = true;
    RexSwitchClkRead(&cpu, &gpu, nullptr);
  }
  void ReadCpu() {  // the CPU only (1 session)
    if (cpu_done) return;
    cpu_done = true;
    cpu = ReadCpuOnly();
  }
};

bool Near(uint32_t a, uint32_t b) { return (a > b ? a - b : b - a) <= kTolHz; }

void Prune(std::vector<int64_t>& v, int64_t now) {
  std::erase_if(v, [now](int64_t t) { return now - t > kOtherWindowNs; });
}

// A line for a real change, at most one per 5 s (the pause line does not use this).
void LogChange(int64_t now, uint32_t before_hz, int new_mhz, const char* why, bool ok) {
  if (g.last_log_ns != 0 && now - g.last_log_ns < kBetweenLogsNs) return;
  g.last_log_ns = now;
  if (ok) {
    REXLOG_INFO("[LP2 clock] CPU {} -> {} MHz ({}; {} re-sets so far)", before_hz / 1000000u, new_mhz, why,
                g_resets_cpu.load(std::memory_order_relaxed));
  } else {
    REXLOG_WARN("[LP2 clock] CPU {} -> {} MHz ({}): clkrst REFUSED the rate", before_hz / 1000000u, new_mhz, why);
  }
}

// lp2-nx t101 (2026-12-30, review verificacao-resto "New bug"): one line per CPU boost end, with the rule that ended it.
// Call it before g.boost is cleared. Holds g_lock.
void LogCpuBoostEnd(int64_t now, const char* rule) {
  REXLOG_INFO("[LP2 clock] CPU boost ended by: {}; lasted {:.1f} s, {} load checks, the last {:.1f} % at the ceiling = {:.1f} % at "
              "the base {} MHz (stays from {:.0f} %; -1 = no check); average frame {:.1f} ms; {} readings used a core's kept value",
              rule, double(now - g.boost_since_ns) / 1e9, g.checks, g.check_avg, g.check_eq, g.orig_hz / 1000000u, kCpuLoadPct,
              g_avg_ms.load(std::memory_order_relaxed), g_cpu_kept - g.kept_start);
}

// The CPU part of a tick. Holds g_lock. `load`: the busiest core's load over `dt`, -2 = no new reading this tick,
// -1 = no measure.
void TickCpu(int want, int64_t now, int64_t dt, bool gap, Reads& reads, double load) {
  if (want != g.last_want) {
    g.last_want = want;
    g.paused = false;  // the pause ends only when the cvar changes
    g_paused_pub.store(false);
    g.others.clear();
    g.all.clear();
    g.acc.Reset();
  }

  if (want == 0) {
    if (g.held) {
      if (!g.paused && g.orig_hz != 0) {
        const bool ok = SetCpu(g.orig_hz);
        LogChange(now, uint32_t(g.set_mhz) * 1000000u, int(g.orig_hz / 1000000u), "restored", ok);
      }
      g.held = false;
      g.set_mhz = 0;
    }
    if (g.boost) LogCpuBoostEnd(now, "the menu (set to 0)");
    g.boost = false;
    g_active_pub.store(false);
    g.window_start_ns = 0;
    return;
  }
  if (g.paused) return;

  const bool measured = CpuLoadMeasured(load);  // lp2-nx t101: false only when there is no measure at all
  if (gap) {
    g.acc.Reset();
  } else if (load >= 0.0) {
    g.acc.Add(load, dt);
    g.minute.Add(load, dt);
  }

  if (!g.boost) {
    // IDLE -> BOOST: 1 s saturated at the base clock (or, with no measure, the old frame-rate need).
    double avg = -1.0;
    if (measured) {
      if (g.acc.t < kStartWinNs) return;
      avg = g.acc.Avg();
      g.acc.Reset();
      const int64_t low = g_low_since.load(std::memory_order_relaxed);
      if (avg < kCpuLoadPct && (low == 0 || now - low < kStartWinNs)) return;
    } else {
      const int64_t since = g_need_since.load(std::memory_order_relaxed);
      if (since == 0 || now - since < kNeedNs) return;
    }
    reads.ReadCpu();
    const uint32_t cpu = reads.cpu;
    if (cpu == 0 || cpu + kTolHz >= uint32_t(want) * 1000000u) return;  // nothing to do at or above the ceiling
    g.boost = true;
    g.boost_since_ns = now;
    g.last_need_ns = now;
    g.held = true;
    g.orig_hz = cpu;
    g.set_mhz = 0;
    g.acc.Reset();
    g.checks = 0;
    g.check_avg = g.check_eq = -1.0;
    g.kept_start = g_cpu_kept;
    g_active_pub.store(true);
    if (avg >= 0.0) {
      REXLOG_WARN("[LP2 clock] CPU boost on (busiest core {:.1f}% at {} MHz for 1 s) -> {} MHz", avg, cpu / 1000000u, want);
    } else {
      REXLOG_WARN("[LP2 clock] CPU boost on (no load measure; avg {:.1f} ms) -> {} MHz (base {} MHz)",
                  g_avg_ms.load(std::memory_order_relaxed), want, cpu / 1000000u);
    }
  } else if (g.set_mhz != want && g.orig_hz + kTolHz >= uint32_t(want) * 1000000u) {
    // lp2-nx t101 (2026-12-30): the ceiling was lowered in the menu to the base clock or under it (as TickGpu does): the base
    // back and no boost. The frame-rate end used to hide this within 3 s; the load rule could hold the CPU under its base.
    const bool ok = SetCpu(g.orig_hz);
    LogChange(now, uint32_t(g.set_mhz) * 1000000u, int(g.orig_hz / 1000000u), "ceiling not above the base", ok);
    LogCpuBoostEnd(now, "the menu (ceiling not above the base)");
    g.boost = false;
    g.held = false;
    g.set_mhz = 0;
    g.acc.Reset();
    g_active_pub.store(false);
    return;
  } else {
    // BOOST: checked every 3 s. The load at the ceiling scaled to the base clock still saturated = stay.
    bool end = false;
    double avg = -1.0, eq = -1.0;
    const char* rule = measured ? "the load rule" : "the frame-rate rule (no load measure)";
    // lp2-nx t101 (2026-12-30, diff review b #1): with a measure too, for lp2_cpu_boost_end_rule = 1 (kept fresh in rule 0,
    // so that a change in the middle of a boost does not end it at once).
    if (g_need_since.load(std::memory_order_relaxed) != 0) g.last_need_ns = now;
    if (measured) {
      if (g.acc.t >= kCheckNs) {
        avg = g.acc.Avg();
        g.acc.Reset();
        const double base_mhz = double(g.orig_hz) / 1e6;
        eq = base_mhz > 0.0 ? avg * double(want) / base_mhz : 0.0;
        ++g.checks;
        g.check_avg = avg;
        g.check_eq = eq;
        end = eq < kCpuLoadPct && g_low_since.load(std::memory_order_relaxed) == 0;
      }
      if (!end && REXCVAR_GET(lp2_cpu_boost_end_rule) == 1 && now - g.last_need_ns >= kNoNeedNs) {
        end = true;
        rule = "the frame-rate rule (fine for 3 s; lp2_cpu_boost_end_rule = 1)";
      }
    } else {
      end = now - g.boost_since_ns >= kBoostMinNs && now - g.last_need_ns >= kNoNeedNs;
    }
    if (end) {
      const bool ok = g.orig_hz != 0 ? SetCpu(g.orig_hz) : true;
      if (avg >= 0.0) {
        REXLOG_WARN("[LP2 clock] CPU boost off after {:.1f} s (busiest core {:.1f}% at {} MHz = {:.0f}% at {} MHz) -> {} "
                    "MHz{}",
                    double(now - g.boost_since_ns) / 1e9, avg, want, eq, g.orig_hz / 1000000u, g.orig_hz / 1000000u,
                    ok ? "" : ", REFUSED");
      } else {
        REXLOG_WARN("[LP2 clock] CPU boost off after {:.1f} s (CPU -> {} MHz{})", double(now - g.boost_since_ns) / 1e9,
                    g.orig_hz / 1000000u, ok ? "" : ", REFUSED");
      }
      LogCpuBoostEnd(now, rule);
      g.boost = false;
      g.held = false;
      g.set_mhz = 0;
      g.acc.Reset();
      g_active_pub.store(false);
      return;
    }
    reads.ReadCpu();
  }

  const bool dock = RexSwitchDockedEffective() != 0;
  const bool dock_change = g.dock_known && dock != g.dock;
  g.dock_known = true;
  g.dock = dock;
  const uint32_t cpu = reads.cpu;
  if (cpu == 0) return;  // no read: nothing to compare

  const uint32_t want_hz = uint32_t(want) * 1000000u;
  const char* why = nullptr;
  if (g.set_mhz == 0) {
    why = "boost";  // just entered BOOST (logged by the boost on line)
  } else if (g.set_mhz != want) {
    why = "menu";
  } else if (!Near(cpu, want_hz)) {
    // The rate moved away from what we set. Back to the base (the original one) or right after a dock change or a resume
    // from sleep = the system / the clock tool put its own rate back: set it again. Any other value = another tool.
    const bool system = Near(cpu, g.orig_hz) || dock_change || gap;
    g.all.push_back(now);
    if (!system) g.others.push_back(now);
    Prune(g.all, now);
    Prune(g.others, now);
    if (g.others.size() >= kOthersToPause) {
      g.paused = true;
      g_paused_pub.store(true);
      REXLOG_WARN("[LP2 clock] another clock tool (sys-clk / HorizonOC) is setting the CPU: CPU BOOST paused, it keeps its "
                  "clock");
      // lp2-nx t101 (2026-12-30, review cpu-core #2): paused = not boosting. No clock is written: the tool's stays.
      LogCpuBoostEnd(now, "another clock tool (paused)");
      g.boost = false;
      g.held = false;
      g.set_mhz = 0;
      g.acc.Reset();
      g_active_pub.store(false);
      return;
    }
    why = dock_change ? "docked change" : gap ? "resumed" : system ? "reset to the base rate" : "changed by another tool";
    g_resets_cpu.fetch_add(1, std::memory_order_relaxed);
  }
  if (!why) return;
  if (Near(cpu, want_hz)) {
    g.set_mhz = want;  // already there: nothing to set
    return;
  }
  const bool ok = SetCpu(want_hz);
  g.set_mhz = want;  // asked (a refusal shows up as another change at the next tick and is counted)
  if (ok && std::string_view(why) == "boost") return;  // the "boost on" line already says it
  LogChange(now, cpu, want, why, ok);
}

// The GPU part of a tick. Holds g_lock. `load`: the GPU load over this tick, -1 = no measure.
void TickGpu(int want, int64_t now, int64_t dt, bool gap, Reads& reads, double load) {
  if (want != gg.last_want) {
    gg.last_want = want;
    gg.paused = false;  // the pause ends only when the cvar changes
    g_gpu_paused_pub.store(false);
    gg.others.clear();
    gg.all.clear();
    gg.acc.Reset();
  }
  if (want == 0) {
    if (gg.boost) {
      if (!gg.paused && gg.base_hz != 0) {
        const bool ok = SetGpu(gg.base_hz);
        REXLOG_WARN("[LP2 clock] GPU boost off (set to 0) (GPU -> {} MHz{})", gg.base_hz / 1000000u, ok ? "" : ", REFUSED");
      }
      gg.boost = false;
      g_gpu_active_pub.store(false);
    }
    return;
  }
  if (gg.paused) return;
  const uint32_t want_hz = uint32_t(want) * 1000000u;
  const bool measured = load >= 0.0;
  if (gap) {
    gg.acc.Reset();
  } else if (measured) {
    gg.acc.Add(load, dt);
    gg.minute.Add(load, dt);
  }

  if (!gg.boost) {
    double avg = -1.0;
    if (measured) {
      if (gg.acc.t < kStartWinNs) return;
      avg = gg.acc.Avg();
      gg.acc.Reset();
      const int64_t low = g_low_since.load(std::memory_order_relaxed);
      if (avg < kLoadPct && (low == 0 || now - low < kStartWinNs)) return;
      // lp2-nx t73 (the user 20/12, as di-nx t53): the dynamic resolution steps down first; the GPU boost starts at
      // the lowest step, or when the frame rate is already low (the ~24 fps rule above). The CPU boost is not held.
      if ((low == 0 || now - low < kStartWinNs) && renut::gpu::DynamicResolutionCanStepDown()) {
        static int held_logged = 0;
        if (held_logged < 20) {
          ++held_logged;
          REXLOG_INFO("[LP2 clock] GPU boost held (load {:.1f}%): dynamic resolution at {} lines steps down first", avg,
                      renut::gpu::DynamicResolutionLinesNow());
        }
        return;
      }
    } else {
      const int64_t since = g_need_since.load(std::memory_order_relaxed);
      if (since == 0 || now - since < kNeedNs) return;
    }
    // lp2-nx t101 (2026-12-30, diff review b #3): the official profile is being applied or taken away: the rate read now is
    // not the base to give back, and the apply would take the boost's rate for its own. Looked at again in 1 s.
    if (g_factory_busy.load()) return;
    reads.Read();
    if (reads.gpu == 0 || reads.gpu + kTolHz >= want_hz) return;  // nothing to do at or above the ceiling
    if (reads.gpu < kGpuFloorHz) return;  // FastLoad's temporary rate: wait for the real base
    gg.base_hz = reads.gpu;
    gg.boost = true;
    gg.boost_since_ns = now;
    gg.last_need_ns = now;
    gg.last_read_ns = now;
    gg.acc.Reset();
    gg.others.clear();
    gg.all.clear();
    gg.dock = RexSwitchDockedEffective() != 0;
    gg.dock_known = true;
    const bool ok = SetGpu(want_hz);
    gg.set_mhz = want;
    g_gpu_active_pub.store(true);
    if (avg >= 0.0) {
      REXLOG_WARN("[LP2 clock] GPU boost on (load {:.1f}% at {} MHz for 1 s) -> {} MHz{}", avg, gg.base_hz / 1000000u, want,
                  ok ? "" : " (clkrst REFUSED)");
    } else {
      REXLOG_WARN("[LP2 clock] GPU boost on (no load measure; avg {:.1f} ms) -> GPU {} MHz (base {} MHz){}",
                  g_avg_ms.load(std::memory_order_relaxed), want, gg.base_hz / 1000000u, ok ? "" : " (clkrst REFUSED)");
    }
    return;
  }

  // BOOST
  const bool dock = RexSwitchDockedEffective() != 0;
  if (gg.dock_known && dock != gg.dock) {
    // Docked <-> handheld: the system sets its own GPU rate; the base is no longer valid. End without writing anything.
    gg.dock = dock;
    gg.boost = false;
    gg.acc.Reset();
    g_gpu_active_pub.store(false);
    REXLOG_WARN("[LP2 clock] GPU boost off (dock change after {:.1f} s)", double(now - gg.boost_since_ns) / 1e9);
    return;
  }
  bool end = false;
  double avg = -1.0, eq = -1.0;
  if (measured) {
    if (gg.acc.t >= kCheckNs) {
      avg = gg.acc.Avg();
      gg.acc.Reset();
      const double base_mhz = double(gg.base_hz) / 1e6;
      eq = base_mhz > 0.0 ? avg * double(want) / base_mhz : 0.0;
      end = eq < kLoadPct && g_low_since.load(std::memory_order_relaxed) == 0;
    }
  } else {
    if (g_need_since.load(std::memory_order_relaxed) != 0) gg.last_need_ns = now;
    end = now - gg.boost_since_ns >= kBoostMinNs && now - gg.last_need_ns >= kNoNeedNs;
  }
  // lp2-nx t101 (2026-12-30, diff review b #3): not while the official profile is being applied: the old base written now would
  // read as a rejection of it, which is final. The next check ends the boost, at the base the apply leaves.
  if (end && g_factory_busy.load()) end = false;
  if (end) {
    const bool ok = gg.base_hz != 0 ? SetGpu(gg.base_hz) : true;
    if (avg >= 0.0) {
      REXLOG_WARN("[LP2 clock] GPU boost off after {:.1f} s (load {:.1f}% at {} MHz = {:.0f}% at {} MHz) -> {} MHz{}",
                  double(now - gg.boost_since_ns) / 1e9, avg, want, eq, gg.base_hz / 1000000u, gg.base_hz / 1000000u,
                  ok ? "" : ", REFUSED");
    } else {
      REXLOG_WARN("[LP2 clock] GPU boost off after {:.1f} s (GPU -> {} MHz{})", double(now - gg.boost_since_ns) / 1e9,
                  gg.base_hz / 1000000u, ok ? "" : ", REFUSED");
    }
    gg.boost = false;
    gg.acc.Reset();
    g_gpu_active_pub.store(false);
    return;
  }
  if (now - gg.last_read_ns < kGpuCheckNs && gg.set_mhz == want) return;  // the GPU rate is read every 0.1 s
  gg.last_read_ns = now;
  reads.Read();
  if (reads.gpu == 0) return;
  if (gg.set_mhz != want) {  // the ceiling was changed in the menu while boosting
    if (gg.base_hz + kTolHz >= want_hz) {
      if (gg.base_hz != 0) SetGpu(gg.base_hz);
      gg.boost = false;
      gg.acc.Reset();
      g_gpu_active_pub.store(false);
      return;
    }
    SetGpu(want_hz);
    gg.set_mhz = want;
    return;
  }
  if (!Near(reads.gpu, want_hz)) {
    // Back to the base = the system / a tool reset it: set it again at once. Any other value = another tool.
    const bool system = Near(reads.gpu, gg.base_hz) || gap || reads.gpu < kGpuFloorHz;  // FastLoad: the system's
    gg.all.push_back(now);
    if (!system) gg.others.push_back(now);
    Prune(gg.all, now);
    Prune(gg.others, now);
    if (gg.others.size() >= kOthersToPause) {
      gg.paused = true;
      g_gpu_paused_pub.store(true);
      REXLOG_WARN("[LP2 clock] another clock tool (sys-clk / HorizonOC) is setting the GPU: GPU BOOST paused, it keeps its "
                  "clock");
      // lp2-nx t101 (2026-12-30, review cpu-core #2): paused = not boosting. While it stayed marked active the dynamic
      // resolution could not step up (surfaces.cpp, t74). No clock is written: the tool's stays.
      REXLOG_INFO("[LP2 clock] GPU boost ended by: another clock tool (paused); lasted {:.1f} s, GPU at {} MHz; the dynamic "
                  "resolution may step up again", double(now - gg.boost_since_ns) / 1e9, reads.gpu / 1000000u);
      gg.boost = false;
      gg.acc.Reset();
      g_gpu_active_pub.store(false);
      return;
    }
    g_resets_gpu.fetch_add(1, std::memory_order_relaxed);
    if (!SetGpu(want_hz)) REXLOG_WARN("[LP2 clock] GPU -> {} MHz: clkrst REFUSED the rate", want);
  }
}

// One tick of the worker. Holds g_lock while it works.
void Tick() {
  const int want = Normalize(REXCVAR_GET(lp2_cpu_boost_mhz));
  const int want_gpu = NormalizeGpu(REXCVAR_GET(lp2_gpu_boost_mhz));
  std::lock_guard<std::mutex> lock(g_lock);
  if (g_exit.load() || g_released.load()) return;  // released: nothing is read or set until the focus is back
  const int64_t now = NowNs();
  const bool gap = g.last_tick_ns != 0 && now - g.last_tick_ns > kGapNs;
  const int64_t dt_ns = g.last_tick_ns != 0 && !gap ? now - g.last_tick_ns : 0;
  g.last_tick_ns = now;

  // The loads are sampled every tick while their ceiling is on (the CPU one also keeps its last readings fresh).
  double cpu_load = want > 0 && !g.paused ? SampleCpuLoad(now) : -1.0;
  // A CPU reading covers every tick since the previous one: its weight is all that time.
  static int64_t cpu_dt_pending = 0;
  int64_t cpu_dt = 0;
  if (cpu_load >= 0.0) {
    cpu_dt = cpu_dt_pending + dt_ns;
    cpu_dt_pending = 0;
  } else {
    // lp2-nx t101 (2026-12-30, review verificacao-resto "New bug"): kept for the next reading only when there will be one.
    cpu_dt_pending = CpuLoadNoNew(cpu_load) && !gap ? cpu_dt_pending + dt_ns : 0;
  }
  const double gpu_load = want_gpu > 0 && !gg.paused ? SampleGpuLoad() : -1.0;
  if (g.boost) g.boost_acc_ns += dt_ns;
  if (gg.boost) gg.boost_acc_ns += dt_ns;

  Reads reads;
  // lp2-nx (t69, test 75, the user: LOAD BOOST used to confuse the automatic boosts): while the shader compile boost
  // (FastLoad: CPU 1785, GPU 76.8) is on, the clocks are the system's; nothing is read as moved or set again. When it
  // ends the system's base comes back and the next tick sets the boost again (a "reset to the base rate").
  if (!plume::Deko3DCompileBoostActive()) {
    TickCpu(want, now, cpu_dt, gap, reads, cpu_load);
    TickGpu(want_gpu, now, dt_ns, gap, reads, gpu_load);
  }

  // 60 s counters of both boosts.
  if (want == 0 && want_gpu == 0) {
    g.window_start_ns = 0;
    g.boost_acc_ns = 0;
    gg.boost_acc_ns = 0;
    g.minute.Reset();
    gg.minute.Reset();
  } else {
    if (g.window_start_ns == 0) {
      g.window_start_ns = now;
      g.resets_cpu_start = g_resets_cpu.load();
      g.resets_gpu_start = g_resets_gpu.load();
    }
    if (now - g.window_start_ns >= kSummaryNs) {
      const double span = double(now - g.window_start_ns);
      REXLOG_WARN("[LP2 clock] CPU boost {:.0f} %, GPU boost {:.0f} % of the time; load busiest core {:.0f} %, GPU {:.0f} %; "
                  "re-sets CPU {} GPU {}",
                  100.0 * double(g.boost_acc_ns) / span, 100.0 * double(gg.boost_acc_ns) / span, g.minute.Avg(),
                  gg.minute.Avg(), g_resets_cpu.load() - g.resets_cpu_start, g_resets_gpu.load() - g.resets_gpu_start);
      g.window_start_ns = now;
      g.resets_cpu_start = g_resets_cpu.load();
      g.resets_gpu_start = g_resets_gpu.load();
      g.boost_acc_ns = 0;
      gg.boost_acc_ns = 0;
      g.minute.Reset();
      gg.minute.Reset();
    }
  }
}

void* Worker(void*) {
  StartSamplers();
  while (!g_exit.load()) {
    Tick();
    const bool active = (REXCVAR_GET(lp2_cpu_boost_mhz) > 0 && !g_paused_pub.load(std::memory_order_relaxed)) ||
                        (REXCVAR_GET(lp2_gpu_boost_mhz) > 0 && !g_gpu_paused_pub.load(std::memory_order_relaxed));
    const int64_t sleep_ns = g_active_pub.load(std::memory_order_relaxed)       ? kTickCpuBoostNs
                             : g_gpu_active_pub.load(std::memory_order_relaxed) ? kTickBoostNs
                             : active                                           ? kTickActiveNs
                                                                                : 1000000000LL;
    std::this_thread::sleep_for(std::chrono::nanoseconds(sleep_ns));
  }
  return nullptr;
}

// A detached background thread. On the Switch a pthread with pthread_detach (its result ignored): std::thread::detach
// throws ENOSYS on libnx (the t49 crash), and XMOW's pthread_detach has worked since 0.1.26. Returns 0 or the error.
int StartDetached(void* (*fn)(void*)) {
#if defined(__SWITCH__)
  pthread_t thread;
  const int rc = pthread_create(&thread, nullptr, fn, nullptr);
  if (rc == 0) pthread_detach(thread);
  return rc;
#else
  try {
    std::thread([fn] { fn(nullptr); }).detach();
  } catch (...) {
    return -1;
  }
  return 0;
#endif
}

void AtExit() { Shutdown(); }

// ---- OFFICIAL GPU BOOST + BOOST WITH RAM 1600 (XMOW xmow_gpu_boost.cpp) ----
bool g_factory_state = false;             // what ProbeFactory believes is applied (the game thread only)
bool g_ram_applied = false;               // lp2_factory_ram1600 at the time of the last apply
// lp2-nx t101 (2026-12-30, review cpu-core #1): the last apply changed nothing and was not a real rejection: ask again.
std::atomic<bool> g_factory_retry{false};
constexpr int kFactoryRetries = 5;        // per handheld period: the clocks may never be readable

bool FactoryWanted() { return REXCVAR_GET(lp2_factory_boost) && REXCVAR_GET(banjo_gpu_boost); }

// true = the request was taken (or there was nothing to do); false = try again at the next ProbeFactory.
bool FactoryApply(bool on) {
  const bool dock = RexSwitchDockedEffective() != 0;
  if (!on) {
    // A request to turn it on is still being applied in the background: "off" now would find nothing to restore and the
    // thread would turn it on afterwards, stuck until restart. Return false so ProbeFactory tries again later.
    if (g_factory_busy.load()) return false;
    if (!RexSwitchApmActive()) return true;  // nothing to restore
    if (g_factory_busy.exchange(true)) return false;
    // Restore sleeps ~0.5 s and reads clkrst: keep it off the game's threads.
    const int rc_off = StartDetached([](void*) -> void* {
      if (RexSwitchApmRestore() == 1) {
        REXLOG_WARN("[LP2 gpu boost] off: previous profile restored");
      } else {
        REXLOG_WARN("[LP2 gpu boost] off, but apm REJECTED the previous profile (see [apm] in rex_stderr.log)");
      }
      g_factory_busy.store(false);
      return nullptr;
    });
    if (rc_off != 0) {
      REXLOG_WARN("[LP2 gpu boost] thread start failed ({}): boost not restored", rc_off);
      g_factory_busy.store(false);
      return false;
    }
    return true;
  }
  if (dock) {
    REXLOG_INFO("[LP2 gpu boost] ignored: console is docked (handheld only)");
    return false;
  }
  if (g_factory_busy.load()) return false;  // an apply or a restore is still running in the background
  if (RexSwitchApmActive()) return true;
  if (g_factory_busy.exchange(true)) return false;
  // Off the game's threads: RexSwitchApmApply waits for the clocks (up to a few seconds) and checks the memory clock did
  // not move; if it did, it falls back to the original profile (see switch_apm.cpp).
  RexSwitchApmAllowRam1600(REXCVAR_GET(lp2_factory_ram1600) ? 1 : 0);
  const int rc = StartDetached([](void*) -> void* {
    RexSwitchApmRequestGpuMhz(460);
    RexSwitchApmApply();
    REXLOG_WARN("[LP2 gpu boost] on: {}", RexSwitchApmActive() ? "GPU 460.8 MHz active"
                                                               : "not applied (see [apm] in rex_stderr.log: no safe profile)");
    if (!RexSwitchApmActive() && !RexSwitchApmTried()) g_factory_retry.store(true);  // lp2-nx t101: before busy is cleared
    if (!FactoryWanted() && RexSwitchApmActive()) {
      // Turned off from the menu while this was being applied.
      RexSwitchApmRestore();
      REXLOG_WARN("[LP2 gpu boost] turned off right after applying (asked during the apply): previous profile restored");
    }
    // lp2-nx t101 (2026-12-30, diff review b #3): a GPU boost that started before the profile (just after undocking, at 307.2
    // MHz) would have written that rate over it at its end, with nothing to apply the profile again.
    if (RexSwitchApmActive()) {
      constexpr uint32_t kProfileHz = 460800000u;
      std::lock_guard<std::mutex> lock(g_lock);
      if (gg.boost && !gg.dock && gg.base_hz + kTolHz < kProfileHz) {
        REXLOG_INFO("[LP2 clock] GPU boost: the base to give back is now {} MHz (was {}): the official profile is on",
                    kProfileHz / 1000000u, gg.base_hz / 1000000u);
        gg.base_hz = kProfileHz;
      }
    }
    g_factory_busy.store(false);
    return nullptr;
  });
  if (rc != 0) {
    REXLOG_WARN("[LP2 gpu boost] thread start failed ({}): boost not applied", rc);
    g_factory_busy.store(false);
    return false;
  }
  return true;
}

// Every 30 Swaps (XMOW: gpu_boost::Sondear): docked it turns itself off, and returns on undocking; a RAM 1600 change while
// on restores now and applies again on the next cycle.
void ProbeFactory() {
  const bool dock = RexSwitchDockedEffective() != 0;
  const bool want = FactoryWanted() && !dock;
  // lp2-nx t101 (2026-12-30, review cpu-core #1): game thread only.
  static int handheld_probes = 0;  // probes in a row in handheld (2 = the clocks had time to settle after undocking)
  static int failed = 0;
  handheld_probes = dock ? 0 : std::min(handheld_probes + 1, 2);
  if (!want) failed = 0;
  if (g_factory_retry.exchange(false)) {
    g_factory_state = false;  // nothing is applied
    if (want) ++failed;
  }
  const bool ram = REXCVAR_GET(lp2_factory_ram1600);
  if (want && g_factory_state && RexSwitchApmActive() && ram != g_ram_applied) {
    if (FactoryApply(false)) {
      REXLOG_WARN("[LP2 gpu boost] lp2_factory_ram1600 changed ({}): boost reapplied on the next cycle", ram);
      g_factory_state = false;
    }
    return;
  }
  if (want == g_factory_state) return;
  // lp2-nx t101 (2026-12-30, review cpu-core #1): a session started docked applies the profile once the console is really in
  // handheld: apm's own mode says so, the docked clocks are gone, and no FastLoad holds the GPU at 76.8 MHz (the check of
  // the apply would read it as a rejection, which is final).
  if (want && !RexSwitchApmActive()) {
    if (failed >= kFactoryRetries || g_factory_busy.load() || plume::Deko3DCompileBoostActive()) return;
    if (!RexSwitchApmHandheld()) {
      handheld_probes = 0;
      return;
    }
    if (handheld_probes < 2) return;
  }
  if (FactoryApply(want)) {
    g_factory_state = want;
    if (want) g_ram_applied = ram;
  }
}

// Every 30 Swaps (XMOW: cpu_clock::Sondear): starts the worker the first time a ceiling is on.
void ProbeWorker() {
  if (g_thread_started.load(std::memory_order_relaxed)) return;
  if (REXCVAR_GET(lp2_cpu_boost_mhz) <= 0 && REXCVAR_GET(lp2_gpu_boost_mhz) <= 0) return;
  if (g_thread_started.exchange(true)) return;
  if (!g_atexit.exchange(true)) std::atexit(AtExit);
  const int rc = StartDetached(Worker);
  if (rc != 0) {
    REXLOG_WARN("[LP2 clock] thread start failed ({}): CPU BOOST and GPU BOOST not active", rc);
    g_thread_started.store(false);
  }
}

// XMOW Fotograma: only atomics, no IPC, no locks, no allocation. Single writer (the game thread).
void Frame(float ms_frame) {
  if (REXCVAR_GET(lp2_cpu_boost_mhz) <= 0 && REXCVAR_GET(lp2_gpu_boost_mhz) <= 0) {
    if (g_need_since.load(std::memory_order_relaxed) != 0) g_need_since.store(0, std::memory_order_relaxed);
    if (g_low_since.load(std::memory_order_relaxed) != 0) g_low_since.store(0, std::memory_order_relaxed);
    g_avg_ms.store(0.0f, std::memory_order_relaxed);
    return;
  }
  if (!(ms_frame > 0.0f)) return;
  if (ms_frame > kMaxSampleMs) ms_frame = kMaxSampleMs;
  const float previous = g_avg_ms.load(std::memory_order_relaxed);
  const float avg = previous <= 0.0f ? ms_frame : previous + kAlpha * (ms_frame - previous);
  g_avg_ms.store(avg, std::memory_order_relaxed);
  if (avg > kLimitMs) {
    if (g_need_since.load(std::memory_order_relaxed) == 0) g_need_since.store(NowNs(), std::memory_order_relaxed);
  } else if (g_need_since.load(std::memory_order_relaxed) != 0) {
    g_need_since.store(0, std::memory_order_relaxed);
  }
  if (avg > kLowMs) {
    if (g_low_since.load(std::memory_order_relaxed) == 0) g_low_since.store(NowNs(), std::memory_order_relaxed);
  } else if (g_low_since.load(std::memory_order_relaxed) != 0) {
    g_low_since.store(0, std::memory_order_relaxed);
  }
}

}  // namespace

// Game thread, every Swap (XMOW gow2_gpu.cpp Swap: gpu_boost::Sondear at swap % 30 == 1, cpu_clock::Sondear at == 2, and
// Fotograma with the interval between two Swaps every frame).
void OnSwap() {
  static uint64_t swaps = 0;
  static Clk::time_point previous{};
  ++swaps;
  lp2::frame::g_swaps.fetch_add(1, std::memory_order_relaxed);  // lp2-nx (overlay): the FPS counter's frames
  if (swaps % 30 == 1) ProbeFactory();
  if (swaps % 30 == 2) ProbeWorker();
  const Clk::time_point now = Clk::now();
  if (previous != Clk::time_point{}) Frame(float(std::chrono::duration<double, std::milli>(now - previous).count()));
  previous = now;
}

// The base CPU and GPU rates back (once; nothing when not set or paused). Holds g_lock.
void RestoreLocked(const char* when) {
  if (g.held && !g.paused && g.orig_hz != 0) {
    const bool ok = SetCpu(g.orig_hz);
    REXLOG_WARN("[LP2 clock] CPU -> {} MHz (restored {}{})", g.orig_hz / 1000000u, when, ok ? "" : ", REFUSED");
  }
  if (g.boost) LogCpuBoostEnd(NowNs(), when);  // lp2-nx t101
  g.held = false;
  g.set_mhz = 0;
  g.boost = false;
  g.acc.Reset();  // lp2-nx (2026-12-10, like gears2-nx): a fresh load window after a restore
  gg.acc.Reset();
  g_active_pub.store(false);
  if (gg.boost && !gg.paused && gg.base_hz != 0) {
    const bool ok = SetGpu(gg.base_hz);
    REXLOG_WARN("[LP2 clock] GPU -> {} MHz (restored {}{})", gg.base_hz / 1000000u, when, ok ? "" : ", REFUSED");
  }
  gg.boost = false;
  g_gpu_active_pub.store(false);
}

// OnShutdown and the window's closing (XMOW Restaurar): the base rates back and the worker stopped.
void Shutdown() {
  std::lock_guard<std::mutex> lock(g_lock);
  g_exit.store(true);  // the worker does not set anything after this
  RestoreLocked("at exit");
}

// lp2-nx (2026-12-03): the game lost the focus (HOME, a system dialog): the process may be suspended or closed from
// there with no further call, and clkrst's rates are the console's, not the process's. The base rates come back now;
// the worker starts a boost again when the game is back and needs one.
void Release() {
  std::lock_guard<std::mutex> lock(g_lock);
  if (g_exit.load()) return;
  g_released.store(true);  // a tick before the suspension would see the old need and boost again
  g_need_since.store(0, std::memory_order_relaxed);
  RestoreLocked("on focus loss");
}

// The focus is back: the worker decides again, from a fresh need.
void Resume() {
  g_need_since.store(0, std::memory_order_relaxed);
  g_released.store(false);
}

bool CpuActive() { return g_active_pub.load(std::memory_order_relaxed); }
bool CpuPaused() { return g_paused_pub.load(std::memory_order_relaxed); }
bool GpuActive() { return g_gpu_active_pub.load(std::memory_order_relaxed); }
bool GpuPaused() { return g_gpu_paused_pub.load(std::memory_order_relaxed); }

}  // namespace lp2::clock
