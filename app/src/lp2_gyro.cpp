// lp2-nx (2026-12-22, a player's request, the user: "the same as LP3's"): gyro aiming, copied from lp3-nx's
// lp3_gyro.cpp (2026-12-11, 2026-12-16). The controller's motion is added to the right stick of the guest's XInput
// state right after each XamInputGetState (the SDK's g_after_input_state, on the game's input thread): the turn speed,
// scaled by lp2_gyro_sensitivity, becomes stick travel past the game's dead zone (lp2_gyro_deadzone), full travel at
// lp2_gyro_full_speed degrees a second. Player 1 only. Sensor: the console in handheld, the Pro Controller, the right
// Joy-Con of a pair or a single Joy-Con; the horizontal turn about the real vertical (gravity).
#include <switch.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <string>

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/input/input.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

REXCVAR_DEFINE_STRING(lp2_gyro_aiming, "off", "LP2/Input",
                      "Gyro aiming: \"aim\" (the controller's motion turns the view while the game's aim zoom is on), \"always\" or "
                      "\"off\"");
// lp2-nx (from lp3-nx) (2026-12-16, modelo-menu-port 16/12): sensitivity 300% by default, full stick at 120 degrees a second.
REXCVAR_DEFINE_INT32(lp2_gyro_sensitivity, 300, "LP2/Input", "Gyro aiming: sensitivity in percent");
REXCVAR_DEFINE_BOOL(lp2_gyro_invert_x, false, "LP2/Input", "Gyro aiming: the horizontal turn reversed");
REXCVAR_DEFINE_BOOL(lp2_gyro_invert_y, false, "LP2/Input", "Gyro aiming: the vertical turn reversed");
REXCVAR_DEFINE_INT32(lp2_gyro_deadzone, 24, "LP2/Input",
                     "Gyro aiming: percent of stick travel the game ignores; any turn starts past it");
REXCVAR_DEFINE_INT32(lp2_gyro_full_speed, 120, "LP2/Input",
                     "Gyro aiming: the controller's turn speed (degrees a second, before the sensitivity) that gives "
                     "the full stick");
REXCVAR_DEFINE_BOOL(lp2_gyro_log, false, "LP2/Diagnostics",
                    "Gyro aiming: log the sensor and the stick it gives every 2 s");

namespace rex::kernel::xam {
extern void (*g_after_input_state)(uint32_t user, rex::input::X_INPUT_STATE *state);
}

namespace {

struct Sensor {
  HidNpadIdType id{};
  uint32_t style = 0;
  HidSixAxisSensorHandle handle{};
  float yaw_sign = 1.0f;
  bool started = false;
};
Sensor g_sensor;

// lp2-nx (2026-12-23, the user: "in this game the aim is a toggle, on the D-pad up"): the game's own aim zoom, read by
// the hook at the end of this file each camera frame. Old news (no camera running: menus, films) counts as not aiming.
std::atomic<uint32_t> g_zoom_owner{0};
std::atomic<uint64_t> g_zoom_tick{0};
std::atomic<bool> g_zoom_on{false};

bool ZoomFresh() {
  return armGetSystemTick() - g_zoom_tick.load(std::memory_order_relaxed) < armNsToTicks(250'000'000ull);
}

// The controller in use (handheld first, else player 1's npad); its sensor started when it changes.
bool PickSensor() {
  struct Choice {
    HidNpadIdType id;
    HidNpadStyleTag style;
    int handles, use;
    float yaw_sign;
  };
  static constexpr Choice kStyles[] = {
      {HidNpadIdType_Handheld, HidNpadStyleTag_NpadHandheld, 1, 0, 1.0f},
      {HidNpadIdType_No1, HidNpadStyleTag_NpadFullKey, 1, 0, -1.0f},
      {HidNpadIdType_No1, HidNpadStyleTag_NpadJoyDual, 2, 1, -1.0f},  // the right Joy-Con
      {HidNpadIdType_No1, HidNpadStyleTag_NpadJoyRight, 1, 0, -1.0f},
      {HidNpadIdType_No1, HidNpadStyleTag_NpadJoyLeft, 1, 0, -1.0f},
  };
  for (const Choice &c : kStyles) {
    if (!(hidGetNpadStyleSet(c.id) & c.style)) continue;
    if (g_sensor.started && g_sensor.id == c.id && g_sensor.style == uint32_t(c.style)) return true;
    if (g_sensor.started) hidStopSixAxisSensor(g_sensor.handle);
    g_sensor = Sensor{};
    HidSixAxisSensorHandle handles[2]{};
    if (R_FAILED(hidGetSixAxisSensorHandles(handles, c.handles, c.id, c.style)) ||
        R_FAILED(hidStartSixAxisSensor(handles[c.use])))
      return false;
    g_sensor.id = c.id;
    g_sensor.style = uint32_t(c.style);
    g_sensor.handle = handles[c.use];
    g_sensor.yaw_sign = c.yaw_sign;
    g_sensor.started = true;
    REXLOG_INFO("[LP2 gyro] sensor of npad {} style {:X} started", int(c.id), uint32_t(c.style));
    return true;
  }
  return false;
}

// Degrees a second (positive: right, up) into stick travel (-1..1): nothing below the sensor's noise, else past the
// game's dead zone, growing to the full stick at lp2_gyro_full_speed.
float Shape(float dps, float deadzone, float full) {
  constexpr float kNoise = 1.5f;
  const float m = std::fabs(dps);
  if (m < kNoise) return 0.0f;
  const float t = std::min(1.0f, (m - kNoise) / std::max(1.0f, full - kNoise));
  return std::copysign(deadzone + (1.0f - deadzone) * t, dps);
}

// lp2-nx t101 (2026-12-30, review audio-ui #8): the stick and the gyro added past the dead zone, which is put back once.
// `add` carries the dead zone (Shape), and it was added to a stick already past it: any turn then jumped 24 % more.
// With the stick at rest the result is `add`, as before.
int16_t AddStick(int16_t now, float add, float deadzone) {
  const auto past = [deadzone](float v) {
    const float m = std::min(1.0f, std::fabs(v));
    return m <= deadzone ? 0.0f : std::copysign((m - deadzone) / (1.0f - deadzone), v);
  };
  const float sum = past(float(now) / 32767.0f) + past(add);
  if (sum == 0.0f) return 0;
  return int16_t(std::copysign(deadzone + (1.0f - deadzone) * std::min(1.0f, std::fabs(sum)), sum) * 32767.0f);
}

void AfterInputState(uint32_t user, rex::input::X_INPUT_STATE *state) {
  if (user != 0) return;
  const std::string &mode = REXCVAR_GET(lp2_gyro_aiming);
  const bool always = mode == "always";
  if (!always && mode != "aim") {
    if (g_sensor.started) {  // lp2-nx t101 (review audio-ui #8): turned off in the menu; it ran on to the end of the game
      hidStopSixAxisSensor(g_sensor.handle);
      g_sensor = Sensor{};
      REXLOG_INFO("[LP2 gyro] sensor stopped (gyro aiming off)");
    }
    return;
  }
  if (!PickSensor()) return;
  HidSixAxisSensorState s{};
  if (hidGetSixAxisSensorStates(g_sensor.handle, &s, 1) == 0) return;
  // The turn speed (1.0 = one revolution a second): horizontal about gravity (the controller's z in free fall).
  const HidVector w = s.angular_velocity, a = s.acceleration;
  const float len = std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z);
  const float about_up = len > 0.3f ? (w.x * a.x + w.y * a.y + w.z * a.z) / len : w.z;
  const float sens = float(REXCVAR_GET(lp2_gyro_sensitivity)) / 100.0f;
  // A turn to the left (counter-clockwise from above, positive about up) is the stick to the left.
  float yaw_dps = -about_up * g_sensor.yaw_sign * 360.0f * sens;
  float pitch_dps = w.x * 360.0f * sens;
  if (REXCVAR_GET(lp2_gyro_invert_x)) yaw_dps = -yaw_dps;
  if (REXCVAR_GET(lp2_gyro_invert_y)) pitch_dps = -pitch_dps;
  const bool aiming = ZoomFresh() && g_zoom_on.load(std::memory_order_relaxed);
  const float deadzone = std::clamp(float(REXCVAR_GET(lp2_gyro_deadzone)) / 100.0f, 0.0f, 0.9f);
  const float full = float(std::max(10, int(REXCVAR_GET(lp2_gyro_full_speed))));
  float sx = 0.0f, sy = 0.0f;
  if (always || aiming) {
    sx = Shape(yaw_dps, deadzone, full);
    sy = Shape(pitch_dps, deadzone, full);
    if (sx != 0.0f) state->gamepad.thumb_rx = AddStick(int16_t(state->gamepad.thumb_rx), sx, deadzone);
    if (sy != 0.0f) state->gamepad.thumb_ry = AddStick(int16_t(state->gamepad.thumb_ry), sy, deadzone);
  }
  if (REXCVAR_GET(lp2_gyro_log)) {
    static uint64_t last = 0;
    const uint64_t now = armGetSystemTick();
    if (now - last >= armNsToTicks(2'000'000'000ull)) {
      last = now;
      REXLOG_INFO("[LP2 gyro] {} aim {}; velocity {:.3f} {:.3f} {:.3f}; accel {:.2f} {:.2f} {:.2f}; dps yaw {:.1f} "
                  "pitch {:.1f}; stick {:.2f} {:.2f}",
                  mode, aiming, w.x, w.y, w.z, a.x, a.y, a.z, yaw_dps, pitch_dps, sx, sy);
    }
  }
}

struct Install {
  Install() { rex::kernel::xam::g_after_input_state = &AfterInputState; }
} g_install;

}  // namespace

// uCtrlCamera::ZoomControl's update (the camera's +0xD88), once a camera frame: +0x8 mZoomLevel (the player's toggle
// writes 0 or 1), +0x24 mIsSniperMode, +0x26 mIsDispScope. With two cameras (split screen) the first one is kept.
REX_EXTERN(__imp__sub_832CE7F0);
REX_HOOK_RAW(sub_832CE7F0) {
  const uint32_t zoom = ctx.r3.u32;
  if (zoom == g_zoom_owner.load(std::memory_order_relaxed) || !ZoomFresh()) {
    g_zoom_owner.store(zoom, std::memory_order_relaxed);
    g_zoom_on.store(base[zoom + 0x8] != 0 || base[zoom + 0x24] != 0 || base[zoom + 0x26] != 0,
                    std::memory_order_relaxed);
    g_zoom_tick.store(armGetSystemTick(), std::memory_order_relaxed);
  }
  __imp__sub_832CE7F0(ctx, base);
}
