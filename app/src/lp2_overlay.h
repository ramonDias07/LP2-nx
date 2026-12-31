// lp2-nx (2026-11-28, the user: an FPS counter from the quick menu and a notice while the game compiles shaders it did
// not know): a small ImGui window in a corner while the game menu is closed, with no
// background (text with a black outline, as X-Men's). Header only, included once by renut_app.h (no new .cpp: a CMake
// change would run the 50-minute code generation again). Drawn by the SDK's ImGuiDrawer on the UI thread (Renut's
// OverlayPump, ~60 Hz); it takes no input (NoInputs, NoNav) and the game's pads are gated only by GameInputBlocked() and
// the SDK's own overlays (rex_app.cpp, SetActiveCallback), so it never holds the game's buttons. Its numbers are sampled
// twice a second from atomics the game thread keeps (lp2::frame::Totals; lp2_clock_impl.h); the
// notice's count (plume's g_deko3dCompilesInFlight, via deko3d::CompilesInFlight) four times a second.
#pragma once

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <string>
#include <utility>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/ui/imgui_dialog.h>

#include "imgui.h"
#include <rex/system/xam/save_seen.h>  // lp2-nx t103: the online notice's moment

#include "lp2_clock.h"
#include "lp2_online_tip.h"
#include "lp2_update.h"
#include "renut_engine/gpu/banjo_renut_deko3d.h"  // CompilesInFlight (lp2-nx, the shader notice)
#include "renut_engine/gpu/backend/render_thread.h"  // ShaderHoldLeft (lp2-nx, 2026-12-05, shader hold)
#include "renut_engine/overlays/app_imgui.h"       // AppImGuiReady (port 66)

REXCVAR_DECLARE(bool, lp2_show_fps);           // game_menu.cpp
REXCVAR_DECLARE(int32_t, lp2_overlay_corner);  // game_menu.cpp
REXCVAR_DECLARE(bool, lp2_shader_notice);      // game_menu.cpp
REXCVAR_DECLARE(bool, lp2_online_tip);         // game_menu.cpp

namespace lp2::overlay {

class OverlayDialog final : public rex::ui::ImGuiDialog {
 public:
  static constexpr double kNoticeDoneS = 3.0;     // "NEW SHADERS: DONE" stays this long
  static constexpr double kNoticeRefreshS = 0.25; // the count shown, refreshed 4x a second

  OverlayDialog(rex::ui::ImGuiDrawer* drawer, std::function<bool()> menu_open)
      : rex::ui::ImGuiDialog(drawer), menu_open_(std::move(menu_open)) {}

  // Cheap: called by the drawer at every pump tick (not always: the drawer stops at the first dialog that wants one, so
  // OnDraw updates the notice too). While false the drawer builds no ImGui frame at all.
  bool WantsFrame() const override {
    ConfirmUpdate();
    return REXCVAR_GET(lp2_show_fps) || UpdateNotice() || Holding() || TipAlpha() > 0.0f;
  }

 protected:
  void OnDraw(ImGuiIO& io) override {
    ConfirmUpdate();  // the drawer may stop before this dialog's WantsFrame
    const bool fps_on = REXCVAR_GET(lp2_show_fps);
    const bool notice = UpdateNotice();
    const bool hold = Holding();
    const float tip = TipAlpha();  // lp2-nx t103: the online notice at the main menu
    if (!fps_on && !notice && !hold && tip <= 0.0f) {
      have_ = false;  // a new baseline next time
      return;
    }
    if (!AppImGuiReady()) return;
    if (menu_open_ && menu_open_()) {  // the game menu is up (or closing): nothing in the corner
      if (tip_state_ == 1) {  // the player opened the menu the notice points at: it does not come back
        tip_state_ = 2;
        REXLOG_INFO("[LP2 overlay] online tip: closed by the game menu");
      }
      return;
    }
    // lp2-nx t31 (2026-12-06, teste 29 prints 04:22 / 05:26: green-white stripes and a blue screen held for seconds): while
    // the game thread waits in the shader hold, the last presented frame (often a half-drawn transition) stays up; black
    // in its place, under the notice. Nothing else changes: the hold is a loading pause.
    if (hold)
      ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0.0f, 0.0f), io.DisplaySize, IM_COL32(0, 0, 0, 255));
    if (tip > 0.0f && !hold) blur::DrawOnlineTip(io, tip);
    if (!fps_on && !notice) return;
    Sample();
    if (!logged_) {
      logged_ = true;
      REXLOG_INFO("[LP2 overlay] first drawn: fps counter {}, shader notice {}, corner {}", fps_on ? "on" : "off",
                  REXCVAR_GET(lp2_shader_notice) ? "on" : "off", int(REXCVAR_GET(lp2_overlay_corner)));
    }

    const float scale = std::max(1.0f, io.DisplaySize.y / 720.0f);
    // lp2-nx t71 (2026-12-18, the user, teste77: "na pausa para compilação de shader, o aviso ficasse no meio da tela, e
    // se possivel um countdown do tempo q falta"): the hold's notice in the middle of the screen, larger, with the shaders
    // left and an estimate of the seconds left (HoldEta). The corner keeps the FPS line and the in-game notice.
    const bool centred = notice && notice_ == Notice::kHolding;
    if (centred) DrawHoldNotice(io, scale);
    if (!fps_on && (!notice || centred)) return;
    const float margin = 8.0f * scale;
    const int corner = std::clamp(int(REXCVAR_GET(lp2_overlay_corner)), 0, 3);
    const bool right = (corner & 1) != 0, bottom = (corner & 2) != 0;
    ImGui::SetNextWindowPos(ImVec2(right ? io.DisplaySize.x - margin : margin,
                                   bottom ? io.DisplaySize.y - margin : margin),
                            ImGuiCond_Always, ImVec2(right ? 1.0f : 0.0f, bottom ? 1.0f : 0.0f));
    ImGui::PushFont(nullptr, 17.0f * scale);  // ImGui 1.92.5: nullptr keeps the current font, changes the size
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(6.0f * scale, 4.0f * scale));  // room for the outline
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 2.0f * scale));
    // lp2-nx (2026-11-28, the user: no background, as X-Men's): NoBackground; the outline keeps the text readable.
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing |
                                   ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoBringToFrontOnFocus |
                                   ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoBackground;
    const float o = std::max(1.0f, std::floor(scale + 0.5f));  // the outline's offset in pixels
    char line[128];
    if (ImGui::Begin("##lp2_overlay", nullptr, flags)) {
      if (fps_on) {
        if (!valid_) {
          OutlinedText(ImVec4(0.85f, 0.85f, 0.85f, 1.0f), "-- FPS", o);
        } else {
          const ImVec4 col = fps_ >= 29.0   ? ImVec4(0.3f, 1.0f, 0.3f, 1.0f)
                             : fps_ >= 20.0 ? ImVec4(1.0f, 0.9f, 0.2f, 1.0f)
                                            : ImVec4(1.0f, 0.3f, 0.3f, 1.0f);
          if (gpu_ms_ >= 0.0)
            std::snprintf(line, sizeof(line), "%.0f FPS  GPU %.1f ms", fps_, gpu_ms_);
          else
            std::snprintf(line, sizeof(line), "%.0f FPS", fps_);
          OutlinedText(col, line, o);
        }
      }
      if (notice && !centred) {  // under the FPS line when both are on; alone, in the same corner
        if (notice_ == Notice::kCompiling) {
          std::snprintf(line, sizeof(line), "NEW SHADERS: COMPILING %d - PRESS START (PAUSE) TO LET THEM FINISH",
                        notice_n_);
          OutlinedText(ImVec4(1.0f, 0.7f, 0.2f, 1.0f), line, o);
        } else {
          OutlinedText(ImVec4(0.3f, 1.0f, 0.3f, 1.0f), "NEW SHADERS: DONE", o);
        }
      }
    }
    ImGui::End();
    ImGui::PopStyleVar(4);
    ImGui::PopFont();
  }

 private:
  // lp2-nx (2026-12-24): a version just installed counts as good once the pump has run 20 s (lp2_update.cpp).
  // lp2-nx t101 (2026-12-30, review net-update #3): or once 90 images of the game were on the screen (about 3 s). With the
  // 20 s alone, a player who closed a good version at the logos twice had it taken away. UI thread only.
  static void ConfirmUpdate() {
    static const auto first = std::chrono::steady_clock::now();
    static bool confirmed = false;
    if (confirmed) return;
    if (lp2::frame::Shown() < 90 && std::chrono::steady_clock::now() - first <= std::chrono::seconds(20)) return;
    confirmed = true;
    lp2::update::Confirm();
  }

  using Clock = std::chrono::steady_clock;
  // lp2-nx t103 (2026-12-31, the user: a notice about the online mode when the player reaches the main menu): once a
  // session, kTipDelayS after the game first lists the saves (right after PRESS START: save_seen.h), for kTipShowS, the
  // last second fading. 0 = not shown now. UI thread only (mutable: WantsFrame is const).
  static constexpr double kTipDelayS = 2.5, kTipShowS = 20.0;
  float TipAlpha() const {
    if (tip_state_ == 2) return 0.0f;
    if (tip_state_ == 0) {
      if (!REXCVAR_GET(lp2_online_tip) ||
          rex::system::xam::g_save_list_asked.load(std::memory_order_relaxed) == 0)
        return 0.0f;
      tip_state_ = 1;
      tip_at_ = Clock::now();
      REXLOG_INFO("[LP2 overlay] online tip: the game listed the saves, shown in {:.1f} s for {:.0f} s", kTipDelayS,
                  kTipShowS);
    }
    const double s = std::chrono::duration<double>(Clock::now() - tip_at_).count() - kTipDelayS;
    if (s >= kTipShowS || !REXCVAR_GET(lp2_online_tip)) {
      tip_state_ = 2;
      return 0.0f;
    }
    if (s < 0.0) return 0.0f;
    return float(std::clamp(std::min(s / 0.4, kTipShowS - s), 0.0, 1.0));
  }
  mutable int tip_state_ = 0;  // 0 waiting for the main menu, 1 timing or shown, 2 done for this session
  mutable Clock::time_point tip_at_{};

  enum class Notice { kOff, kCompiling, kDone, kHolding };  // kHolding: lp2-nx (2026-12-05, shader hold)

  static double Seconds(Clock::duration d) { return std::chrono::duration<double>(d).count(); }
  // lp2-nx t31: the game thread is held (render_thread.cpp ShaderHold), compiles or not.
  static bool Holding() { return renut::gpu::render_thread::ShaderHoldLeft() >= 0; }

  // lp2-nx (2026-11-28, the user: no background): the text in black at four offsets, then in its colour, at the
  // cursor; the cursor then moves on as after ImGui::Text. Uses the window's current font and size (PushFont above).
  static void OutlinedText(const ImVec4& colour, const char* text, float o) {
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImDrawList* dl = ImGui::GetWindowDrawList();
    const ImU32 shadow = IM_COL32(0, 0, 0, 220);
    dl->AddText(ImVec2(p.x - o, p.y), shadow, text);
    dl->AddText(ImVec2(p.x + o, p.y), shadow, text);
    dl->AddText(ImVec2(p.x, p.y - o), shadow, text);
    dl->AddText(ImVec2(p.x, p.y + o), shadow, text);
    dl->AddText(p, ImGui::ColorConvertFloat4ToU32(colour), text);
    ImGui::Dummy(ImGui::CalcTextSize(text));
  }

  // lp2-nx t71: the hold's notice, centred, two lines (title; left and time). UI thread only.
  void DrawHoldNotice(ImGuiIO& io, float scale) {
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always,
                            ImVec2(0.5f, 0.5f));
    ImGui::PushFont(nullptr, 30.0f * scale);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f * scale, 6.0f * scale));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 8.0f * scale));
    const ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoMove |
                                   ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing |
                                   ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoBringToFrontOnFocus |
                                   ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoBackground;
    const float o = std::max(1.0f, std::floor(scale * 1.5f + 0.5f));
    char line[96];
    if (ImGui::Begin("##lp2_hold_notice", nullptr, flags)) {
      CentredLine(ImVec4(1.0f, 0.7f, 0.2f, 1.0f), "COMPILING NEW SHADERS", o);
      if (eta_shown_ >= 0)
        std::snprintf(line, sizeof(line), "%d left  -  about %d s", notice_n_, eta_shown_);
      else
        std::snprintf(line, sizeof(line), "%d left  -  estimating time...", notice_n_);
      CentredLine(ImVec4(0.95f, 0.95f, 0.95f, 1.0f), line, o);
    }
    ImGui::End();
    ImGui::PopStyleVar(3);
    ImGui::PopFont();
  }

  // One line centred in the window's width (the title is the widest, so the window takes its size).
  static void CentredLine(const ImVec4& colour, const char* text, float o) {
    const float avail = ImGui::GetContentRegionAvail().x, w = ImGui::CalcTextSize(text).x;
    if (avail > w) ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (avail - w) * 0.5f);
    OutlinedText(colour, text, o);
  }

  // lp2-nx t71: the hold's time left. Every drop of the count is work done (a rise is new work, not counted); the rate
  // is the work done since the hold began over its time; the estimate shows after 1 s with work done, and the number
  // shown only goes down (one step a second) unless the new estimate is 50% higher (a burst of new shaders).
  void HoldEta(int held, Clock::time_point now) const {
    if (hold_prev_n_ >= 0 && held < hold_prev_n_) hold_done_ += hold_prev_n_ - held;
    hold_prev_n_ = held;
    const double el = Seconds(now - notice_since_);
    if (el < 1.0 || hold_done_ <= 0) return;
    const double eta = double(held) / (double(hold_done_) / el);
    const int want = std::max(1, int(std::ceil(eta)));
    if (eta_shown_ < 0 || want * 2 > eta_shown_ * 3) {
      eta_shown_ = want;
      eta_at_ = now;
      if (eta_first_ < 0) eta_first_ = want, eta_first_el_ = el;
    } else if (want < eta_shown_ && Seconds(now - eta_at_) >= 1.0) {
      eta_shown_ = std::max(want, eta_shown_ - std::max(1, int(Seconds(now - eta_at_))));
      eta_at_ = now;
    } else if (Seconds(now - eta_at_) >= 1.0 && eta_shown_ > 1 && want <= eta_shown_) {
      eta_shown_ -= 1;  // the clock keeps running while the estimate holds
      eta_at_ = now;
    }
  }

  // lp2-nx (2026-11-28, the shader notice): UI thread only (WantsFrame and OnDraw). True while the notice has something
  // to show: compiles in flight, or DONE for kNoticeDoneS after the last one. Off: one cvar read and one relaxed load.
  bool UpdateNotice() const {
    if (!REXCVAR_GET(lp2_shader_notice)) {
      notice_ = Notice::kOff;
      return false;
    }
    // lp2-nx (2026-12-05, shader hold): the game thread is held at its frame boundary (render_thread.cpp ShaderHold); the
    // notice shows the hold's count (pipelines queued plus compiles, read every 100-250 ms) instead of the compiling text.
    // lp2-nx t31 (2026-12-06): only a hold with real compiles shows; the pipeline list rebuilt from the SD cache at every
    // start (the same shaders, about 2 s) is silent.
    if (const int held = renut::gpu::render_thread::ShaderHoldLeft();
        held >= 0 && renut::gpu::render_thread::ShaderHoldCompiling()) {
      const Clock::time_point now = Clock::now();
      if (notice_ != Notice::kHolding) {
        notice_ = Notice::kHolding;
        notice_since_ = notice_n_at_ = now;
        notice_n_ = notice_peak_ = held;
        hold_prev_n_ = held;  // lp2-nx t71: a new estimate per hold
        hold_done_ = 0;
        eta_shown_ = eta_first_ = -1;
        eta_first_el_ = 0.0;
      } else {
        HoldEta(held, now);
        notice_peak_ = std::max(notice_peak_, held);
        if (Seconds(now - notice_n_at_) >= kNoticeRefreshS) {
          notice_n_ = held;
          notice_n_at_ = now;
        }
      }
      return true;
    }
    const int n = banjo::renut_gpu::deko3d::CompilesInFlight();
    if (n > 0) {
      const Clock::time_point now = Clock::now();
      if (notice_ != Notice::kCompiling) {
        notice_ = Notice::kCompiling;
        notice_since_ = notice_n_at_ = now;
        notice_n_ = notice_peak_ = n;
        if (notice_logs_ < 200) {
          ++notice_logs_;
          REXLOG_INFO("[LP2 overlay] shader notice: compiling ({} in flight)", n);
        }
      } else {
        notice_peak_ = std::max(notice_peak_, n);
        if (Seconds(now - notice_n_at_) >= kNoticeRefreshS) {
          notice_n_ = n;
          notice_n_at_ = now;
        }
      }
      return true;
    }
    if (notice_ == Notice::kCompiling || notice_ == Notice::kHolding) {
      const Clock::time_point now = Clock::now();
      if (notice_ == Notice::kHolding && notice_logs_ < 200) {  // lp2-nx t71: how good the countdown was
        ++notice_logs_;
        REXLOG_INFO("[LP2 overlay] hold countdown: first estimate {} s at {:.1f} s (real left then {:.1f} s); hold {:.1f} "
                    "s, {} done, at most {} waiting", eta_first_, eta_first_el_,
                    Seconds(now - notice_since_) - eta_first_el_, Seconds(now - notice_since_), hold_done_, notice_peak_);
      }
      notice_ = Notice::kDone;
      notice_done_at_ = now;
      if (notice_logs_ < 200) {
        ++notice_logs_;
        REXLOG_INFO("[LP2 overlay] shader notice: done after {:.1f} s (at most {} in flight)",
                    Seconds(now - notice_since_), notice_peak_);
      }
      return true;
    }
    if (notice_ == Notice::kDone) {
      if (Seconds(Clock::now() - notice_done_at_) < kNoticeDoneS) return true;
      notice_ = Notice::kOff;
    }
    return false;
  }

  // The figures twice a second.
  void Sample() {
    const Clock::time_point now = Clock::now();
    const double since = have_ ? Seconds(now - last_) : 1e9;
    const bool figures = !have_ || since >= 0.5;
    if (!figures) return;
    uint64_t swaps = 0, gpu_ns = 0, gpu_frames = 0;
    lp2::frame::Totals(&swaps, &gpu_ns, &gpu_frames);
    // lp2-nx (2026-12-07, t36, the user: an absurd FPS at the opening): the count is the images shown (at most one a
    // display refresh), not the game's Swaps, which the opening can issue faster than the display shows them.
    const uint64_t shown = lp2::frame::Shown();
    if (have_ && since < 1.5) {
      fps_ = double(shown - shown0_) / since;
      const double swap_fps = double(swaps - swaps0_) / since;
      if (swap_fps > 65.0 && swap_logs_ < 20) {
        ++swap_logs_;
        REXLOG_INFO("[LP2 overlay] game Swaps faster than the display: {:.0f} Swaps/s, {:.0f} images shown/s ({} Swaps, "
                    "{} images in {:.2f} s)", swap_fps, fps_, swaps - swaps0_, shown - shown0_, since);
      }
      const uint64_t frames = gpu_frames - gpu_frames0_;
      gpu_ms_ = frames ? double(gpu_ns - gpu_ns0_) / 1e6 / double(frames) : -1.0;
      valid_ = true;
    } else {
      valid_ = false;  // the first sample, or not drawn for a while (menu open, HOME): a new baseline
    }
    have_ = true;
    last_ = now;
    swaps0_ = swaps;
    shown0_ = shown;
    gpu_ns0_ = gpu_ns;
    gpu_frames0_ = gpu_frames;
  }

  std::function<bool()> menu_open_;
  bool have_ = false, valid_ = false, logged_ = false;
  Clock::time_point last_{};
  uint64_t swaps0_ = 0, shown0_ = 0, gpu_ns0_ = 0, gpu_frames0_ = 0;
  int swap_logs_ = 0;  // lp2-nx t36: at most 20 "Swaps faster than the display" lines
  double fps_ = 0.0, gpu_ms_ = -1.0;
  // The notice (mutable: WantsFrame is const; UI thread only).
  mutable Notice notice_ = Notice::kOff;
  mutable Clock::time_point notice_since_{}, notice_n_at_{}, notice_done_at_{};
  mutable int notice_n_ = 0, notice_peak_ = 0, notice_logs_ = 0;
  // lp2-nx t71: the hold's countdown (HoldEta).
  mutable int hold_prev_n_ = -1, hold_done_ = 0, eta_shown_ = -1, eta_first_ = -1;
  mutable double eta_first_el_ = 0.0;
  mutable Clock::time_point eta_at_{};
};

}  // namespace lp2::overlay
