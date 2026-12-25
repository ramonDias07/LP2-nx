// lp2-nx (2026-12-23, the user: a test-only build to see whether the game changes area on command): a tour of the
// campaign's areas, to collect shader recipes on the console. TEST BUILDS ONLY (CMake LP2_AREA_TOUR=ON): never shipped.
// The game's own way (833A0320, 8350209C): the episode and the area through the setters of sPlanetGame
// ([837A91A0]: sub_82453C20 +603, sub_82453C88 +606), then sPlanetArea ([837A85F4]) vtable[9] = sub_83356CE0 with the
// MtDTI of aCampaign (837ABEF0). Done where the game itself does it with a debug button: at the start of
// sPlanetArea's per-frame update (sub_83356828). The area list is the game's own: 193 records of 16 bytes at
// 8370BF20 (+0 area, +2 episode).
#include <atomic>
#include <chrono>
#include <cstdint>
#include <string>

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

REXCVAR_DEFINE_STRING(lp2_area_tour, "off", "LP2/Diagnostics",
                      "Test builds: off, one (a single jump to the next area), tour (a jump every lp2_area_tour_seconds)");
REXCVAR_DEFINE_INT32(lp2_area_tour_seconds, 60, "LP2/Diagnostics", "Test builds: seconds in each area of the tour");

REX_EXTERN(__imp__sub_83356828);
REX_EXTERN(__imp__sub_83356CE0);
REX_EXTERN(sub_83356CE0);
REX_EXTERN(sub_82453C20);
REX_EXTERN(sub_82453C88);

namespace {

constexpr uint32_t kGamePtr = 0x837A91A0, kAreaPtr = 0x837A85F4, kCampaign = 0x837ABEF0;
constexpr uint32_t kTable = 0x8370BF20, kTableCount = 193;

using Clock = std::chrono::steady_clock;

std::atomic<uint32_t> g_last_mode{0};  // the MtDTI of the last jump, the game's or ours (sub_83356CE0)

uint32_t Load32(const uint8_t* base, uint32_t a) {
  return uint32_t(base[a]) << 24 | uint32_t(base[a + 1]) << 16 | uint32_t(base[a + 2]) << 8 | base[a + 3];
}

// The record after episode/area among the campaign's (episodes 1 to 6, areas 1 to 98); wraps around.
bool NextArea(const uint8_t* base, int& episode, int& area) {
  const int now = episode * 100 + area;
  int best = 1 << 30, first = 1 << 30;
  for (uint32_t i = 0; i < kTableCount; ++i) {
    const int a = base[kTable + i * 16], e = base[kTable + i * 16 + 2];
    if (e < 1 || e > 6 || a < 1 || a > 98) continue;
    const int k = e * 100 + a;
    if (k < first) first = k;
    if (k > now && k < best) best = k;
  }
  if (first == 1 << 30) return false;
  const int k = best == 1 << 30 ? first : best;
  episode = k / 100;
  area = k % 100;
  return true;
}

void Tick(PPCContext& ctx, uint8_t* base) {
  static std::string last_mode = "off";
  static Clock::time_point next;
  static uint32_t last_state = ~0u;
  const uint32_t self = ctx.r3.u32, game = Load32(base, kGamePtr);
  if (!game || self != Load32(base, kAreaPtr)) return;
  const uint32_t mode_dti = Load32(base, self + 14380);
  int episode = base[game + 603], area = base[game + 606];
  const uint32_t state = mode_dti ^ uint32_t(episode << 8 | area);
  if (state != last_state) {
    last_state = state;
    REXLOG_INFO("[area tour] now: pending {:08X}{}, episode {} area {}", mode_dti, mode_dti == kCampaign ? " (campaign)" : "",
                episode, area);
  }
  const std::string mode = REXCVAR_GET(lp2_area_tour);
  const Clock::time_point now = Clock::now();
  if (mode != last_mode) {
    REXLOG_INFO("[area tour] {} -> {}", last_mode, mode);
    last_mode = mode;
    next = now + std::chrono::seconds(3);  // the menu closes first
    return;
  }
  if (mode == "off" || now < next) return;
  next = mode == "one" ? Clock::time_point::max()
                       : now + std::chrono::seconds(REXCVAR_GET(lp2_area_tour_seconds));
  // teste90: +14380 is a jump still PENDING (0 once taken), not the mode the game is in. Refuse only while one is
  // pending or outside episodes 1 to 6; the mode of the last jump goes to the log.
  if (mode_dti != 0 || episode < 1 || episode > 6 || !NextArea(base, episode, area)) {
    REXLOG_INFO("[area tour] no jump: pending {:08X}, episode {} area {}", mode_dti, episode, area);
    return;
  }
  REXLOG_INFO("[area tour] jump to episode {} area {} (last mode {:08X})", episode, area, g_last_mode.load());
  const PPCContext saved = ctx;
  ctx.r3.u64 = game;
  ctx.r4.u64 = uint32_t(episode);
  sub_82453C20(ctx, base);
  ctx.r3.u64 = game;
  ctx.r4.u64 = uint32_t(area);
  sub_82453C88(ctx, base);
  ctx.r3.u64 = self;
  ctx.r4.u64 = kCampaign;
  sub_83356CE0(ctx, base);
  ctx = saved;
  REXLOG_INFO("[area tour] jump asked");
}

}  // namespace

REX_HOOK_RAW(sub_83356CE0) {
  const uint32_t dti = ctx.r4.u32;
  g_last_mode.store(dti);
  REXLOG_INFO("[area tour] jump call: mode {:08X}{}", dti, dti == kCampaign ? " (campaign)" : "");
  __imp__sub_83356CE0(ctx, base);
}

REX_HOOK_RAW(sub_83356828) {
  Tick(ctx, base);
  __imp__sub_83356828(ctx, base);
}
