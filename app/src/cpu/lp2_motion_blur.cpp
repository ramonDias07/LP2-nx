// lp2-nx t66 (2026-12-17, the user: "the game has a heavy motion blur, take it out or reduce it, an option in the menu").
//
// THE GAME (MT Framework)
//   uMotionBlurFilter (DTI 0x8359CC00, 104 bytes; its properties are registered by sub_82AF8B80):
//     +52 mDepthLimit  +56 mFBLimit  +60 mFBScale  +64 mFBDepthBias      (Camera Blur)
//     +68 mStretchBlur +69 mCameraBlur +70 mMedianBlur +72 mFeedbackNum +76 mSampleLevel
//     +80 mOBLimit     +84 mSBScale  +88 mSBDepthBias                     (Object Blur)
//   sub_82B08210(filter, context) draws it: the camera velocity passes (gated by +69), the object velocity pass
//   (+80/+84/+88, +68) and the final blur over the scene (+72 taps). It already returns at once on its own when the
//   context has no scene (its first branches to 0x82B08FC4, the epilogue), and its caller sub_83483410 skips it on a
//   flag of its own. t68: but skipping it left the sky and far background black in the intro (teste74, mode 0 both
//   boots): the filter's passes also put the far scene into the image. OFF now draws it with both blur scales at 0.
//
// lp2_motion_blur (live, the menu's MOTION BLUR): 0 OFF = the filter is not drawn (its GPU passes are saved too);
//   (t68: OFF = scales 0, drawn) 1 HALF = the camera and object blur scales (+60, +84) at half of what the game set, and half the final pass's taps
//   (+72: its loop draws mFeedbackNum + 1 times, weights normalized by the count, so fewer taps = less GPU, same
//   brightness; t67, the user: "HALF should cost half"); 2 GAME = as the game.
//   HALF keeps the game's values: each instance's own are remembered and given back when the row goes to GAME.

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

#include <atomic>
#include <bit>
#include <cstdint>
#include <cstring>

REXCVAR_DEFINE_INT32(lp2_motion_blur, 0, "Banjo/Renut",
                     "lp2-nx t66: the game's motion blur filter (uMotionBlurFilter, sub_82B08210). 0 = off (drawn with "
                     "its blur scales at 0: skipping it left the far background black), 1 = half (blur scales and final pass taps at half: less GPU), 2 = as the game. Live");

REX_EXTERN(__imp__sub_82B08210);

namespace lp2_motion_blur {
namespace {

constexpr uint32_t kFbScale = 60;  // mFBScale (float)
constexpr uint32_t kSbScale = 84;  // mSBScale (float)
constexpr uint32_t kFeedback = 72;  // mFeedbackNum (u32): the final pass draws it + 1 times

float LdF(u8* base, uint32_t a) {
  uint32_t v;
  std::memcpy(&v, base + a, 4);
  return std::bit_cast<float>(std::byteswap(v));
}
uint32_t LdU(u8* base, uint32_t a) {
  uint32_t v;
  std::memcpy(&v, base + a, 4);
  return std::byteswap(v);
}
void StU(u8* base, uint32_t a, uint32_t u) {
  const uint32_t v = std::byteswap(u);
  std::memcpy(base + a, &v, 4);
}
void StF(u8* base, uint32_t a, float f) {
  const uint32_t v = std::byteswap(std::bit_cast<uint32_t>(f));
  std::memcpy(base + a, &v, 4);
}

// The game's own scales of each filter seen, and what this hook last wrote there (so a value the game sets again is
// taken as its new own one). A handful of instances at most (one per scene's filter list).
struct Seen {
  uint32_t filter = 0;
  float game_fb = 0, game_sb = 0;
  float wrote_fb = 0, wrote_sb = 0;
  uint32_t game_fn = 0, wrote_fn = 0;
  bool scaled = false;
};
constexpr int kSeen = 16;
Seen g_seen[kSeen];
std::atomic<uint32_t> g_logged{0};

Seen& Find(uint32_t filter) {
  for (Seen& s : g_seen)
    if (s.filter == filter) return s;
  for (Seen& s : g_seen)
    if (s.filter == 0) {
      s.filter = filter;
      return s;
    }
  static int next = 0;  // full: reuse in turn
  Seen& s = g_seen[next];
  next = (next + 1) % kSeen;
  s = Seen{};
  s.filter = filter;
  return s;
}

void Scale(u8* base, uint32_t filter, int mode) {
  Seen& s = Find(filter);
  const float fb = LdF(base, filter + kFbScale), sb = LdF(base, filter + kSbScale);
  if (!s.scaled || fb != s.wrote_fb) s.game_fb = fb;  // the game's own (first time, or set again by it)
  if (!s.scaled || sb != s.wrote_sb) s.game_sb = sb;
  const uint32_t fn = LdU(base, filter + kFeedback);
  if (!s.scaled || fn != s.wrote_fn) s.game_fn = fn;
  if (mode == 0 || mode == 1) {
    const float k = mode == 0 ? 0.0f : 0.5f;
    s.wrote_fb = s.game_fb * k;
    s.wrote_sb = s.game_sb * k;
    s.wrote_fn = s.game_fn / 2;  // N + 1 draws -> N/2 + 1 (about half)
    s.scaled = true;
  } else {
    s.wrote_fb = s.game_fb;
    s.wrote_sb = s.game_sb;
    s.wrote_fn = s.game_fn;
    s.scaled = false;
  }
  StF(base, filter + kFbScale, s.wrote_fb);
  StF(base, filter + kSbScale, s.wrote_sb);
  StU(base, filter + kFeedback, s.wrote_fn);
}

}  // namespace
}  // namespace lp2_motion_blur

REX_HOOK_RAW(sub_82B08210) {
  using namespace lp2_motion_blur;
  const int mode = REXCVAR_GET(lp2_motion_blur);
  const uint32_t filter = ctx.r3.u32;
  if (g_logged.fetch_add(1, std::memory_order_relaxed) == 0)
    REXLOG_INFO("[lp2_motion_blur] the game's motion blur filter {:08X}: mode {} (0 off, 1 half, 2 game), game taps {}", filter, mode,
                LdU(base, filter + kFeedback) + 1);
  Scale(base, filter, mode);
  __imp__sub_82B08210(ctx, base);
}
