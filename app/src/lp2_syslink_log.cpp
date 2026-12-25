// lp2-nx (2026-12-23, teste89): why a System Link host does not answer a search. With netplay_log on, each search the
// game parses (sub_828E5430: the 22-byte datagram, type 1) is written with every condition the game checks before it
// answers (sub_828E5088). Read only: nothing of the game is changed.
//   session = [this+0x14A24]; answers only when +532 != -1, +443 == 0, +442 == 0, +440 != 0, (+536 & 0xE0) is 0 or
//   0x40, [this+0x1665A] == 0, the host's game mode (sub_828F0EB8, context 0x800B) == the search's, and
//   +620 - +628 (free places) >= the search's players.
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <string>

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>
#include <rex/ppc/context.h>

REXCVAR_DECLARE(bool, netplay_log);

REX_EXTERN(__imp__sub_828E5430);
REX_EXTERN(__imp__sub_828E5088);
REX_EXTERN(__imp__sub_828E4A90);
REX_EXTERN(__imp__sub_828DC5E0);
REX_EXTERN(__imp__sub_828C9050);
REX_EXTERN(__imp__sub_828C9048);
REX_EXTERN(sub_828F0EB8);

namespace {
uint32_t Be32(const uint8_t* p) {
  return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3];
}
std::atomic<int> g_searches{0}, g_answers{0}, g_replies{0}, g_filters{0};
}  // namespace

REX_HOOK_RAW(sub_828E5430) {
  if (REXCVAR_GET(netplay_log)) {
    const int n = g_searches.fetch_add(1);
    if (n < 40) {
      const uint32_t self = ctx.r3.u32, msg = ctx.r4.u32, session = Be32(base + self + 0x14A24);
      const uint8_t* m = base + msg;  // xuid (8), sequence (4), game mode (4), players (1)
      const PPCContext saved = ctx;
      ctx.r3.u64 = Be32(base + 0x837A9334);
      sub_828F0EB8(ctx, base);
      const uint32_t mode = ctx.r3.u32;
      ctx = saved;
      REXLOG_INFO("[syslink] search {}: xuid {:08X}{:08X} seq {} mode {:X} players {}; host: session {:08X}, mode {:X}, "
                  "flag 1665A {}",
                  n + 1, Be32(m), Be32(m + 4), Be32(m + 8), Be32(m + 12), m[16], session, mode, base[self + 0x1665A]);
      if (session) {
        const uint8_t* s = base + session;
        REXLOG_INFO("[syslink]   +532 {:08X} +440 {} +442 {} +443 {} +536 {:02X} places {} taken {}", Be32(s + 532),
                    s[440], s[442], s[443], s[536], Be32(s + 620), Be32(s + 628));
      }
    }
  }
  __imp__sub_828E5430(ctx, base);
}

REX_HOOK_RAW(sub_828E5088) {
  if (REXCVAR_GET(netplay_log) && g_answers.fetch_add(1) < 40)
    REXLOG_INFO("[syslink] the host answers search seq {}", ctx.r4.u32);
  __imp__sub_828E5088(ctx, base);
}

// teste97 (2026-12-24): the PC's answer (152 bytes) arrived and the game dropped it without a word. The searching side:
// sub_828E4A90 takes an answer only when a search is on ([this+32]), its request nonce is the search's (+116), the XUID is
// this console's and sub_828DC5E0 finds the room's 8 attributes within the search's filter ([this+0x14B84] conditions of
// 12 bytes: attribute, operator 1-6, value; the room's attribute i is at r4+12+8*i).
REX_HOOK_RAW(sub_828E4A90) {
  if (REXCVAR_GET(netplay_log) && g_replies.fetch_add(1) < 40) {
    const uint32_t search = Be32(base + ctx.r3.u32 + 32);
    const uint8_t* m = base + ctx.r4.u32;
    REXLOG_INFO("[syslink] an answer: nonce {:08X}, the search on: {}, its nonce {:08X}", Be32(m + 16), search != 0,
                search ? Be32(base + search + 116) : 0);
  }
  __imp__sub_828E4A90(ctx, base);
}

REX_HOOK_RAW(sub_828DC5E0) {
  const uint32_t self = ctx.r3.u32, room = ctx.r4.u32;
  __imp__sub_828DC5E0(ctx, base);
  if (!REXCVAR_GET(netplay_log) || g_filters.fetch_add(1) >= 40) return;
  const uint32_t count = Be32(base + self + 0x14B84);
  REXLOG_INFO("[syslink]   the room {} the search's filter ({} conditions)",
              (ctx.r3.u32 & 0xFF) ? "passes" : "DOES NOT PASS", count);
  for (uint32_t i = 0; i < count && i < 8; ++i) {
    const uint8_t* c = base + self + 0x14B88 + 12 * i;
    REXLOG_INFO("[syslink]     attribute {} operator {} value {:X}; the room has {:X}", c[0], c[1], Be32(c + 8),
                Be32(base + room + 12 + 8 * (c[0] & 7)));
  }
}

// teste98 (2026-12-24): "Could not connect." with no packet sent: the game refuses by itself. Its session code says why at
// every step ("Reject: ...", "XNetRegisterKey() failed"), to a log object ([837A9330], vtable 823D1438) whose two
// functions are empty in the retail game: entry 8, sub_828C9050 (this, level, format, ...), and entry 9, sub_828C9048
// (this, format, ...), the errors. With netplay_log on, what they are given is written to the port's log.
namespace {
std::string GuestText(const uint8_t* base, uint32_t at, size_t most) {
  std::string out;
  while (at && out.size() < most && base[at]) {
    const char c = char(base[at++]);
    out += c == '\n' || c == '\r' ? ' ' : (uint8_t(c) < 32 || uint8_t(c) > 126) ? '?' : c;
  }
  return out;
}

// The guest's printf: arguments from register `next` on (r3 = 3 ... r10 = 10), then the caller's stack (8 bytes each).
std::string GuestPrint(PPCContext& ctx, const uint8_t* base, uint32_t format, int next) {
  const uint64_t regs[] = {ctx.r3.u64, ctx.r4.u64, ctx.r5.u64, ctx.r6.u64, ctx.r7.u64, ctx.r8.u64, ctx.r9.u64, ctx.r10.u64};
  const auto argument = [&]() -> uint64_t {
    const int i = next++ - 3;
    if (i < 8) return regs[i];
    const uint8_t* p = base + ctx.r1.u32 + 0x50 + 8 * (i - 8);
    return uint64_t(Be32(p)) << 32 | Be32(p + 4);
  };
  const std::string text = GuestText(base, format, 300);
  std::string out;
  for (size_t i = 0; i < text.size(); ++i) {
    if (text[i] != '%') {
      out += text[i];
      continue;
    }
    std::string spec = "%";
    bool wide = false;
    for (++i; i < text.size() && std::string("0123456789.-+ #lhI").find(text[i]) != std::string::npos; ++i) {
      if (text[i] == 'l' || text[i] == 'h' || text[i] == 'I') wide = wide || text.compare(i, 2, "ll") == 0 || text[i] == 'I';
      else spec += text[i];
    }
    if (i >= text.size()) break;
    char piece[64];
    if (text[i] == '%') {
      out += '%';
    } else if (text[i] == 's') {
      out += GuestText(base, uint32_t(argument()), 120);
    } else if (spec.size() < 12 && std::string("diuxXc").find(text[i]) != std::string::npos) {
      const uint64_t v = argument();
      const bool is_signed = text[i] == 'd' || text[i] == 'i';
      spec += text[i] == 'c' ? "c" : std::string("ll") + text[i];
      if (text[i] == 'c') std::snprintf(piece, sizeof(piece), spec.c_str(), int(v & 0x7F));
      else std::snprintf(piece, sizeof(piece), spec.c_str(),
                         wide ? (long long)v : is_signed ? (long long)int32_t(v) : (long long)uint32_t(v));
      out += piece;
    } else {
      argument();
      out += '?';
    }
  }
  return out;
}

std::atomic<int> g_lines{0};
void Say(PPCContext& ctx, const uint8_t* base, const char* kind, uint32_t format, int next) {
  if (REXCVAR_GET(netplay_log) && g_lines.fetch_add(1) < 4000)
    REXLOG_INFO("[game net] {}{}", kind, GuestPrint(ctx, base, format, next));
}
}  // namespace

REX_HOOK_RAW(sub_828C9050) {
  Say(ctx, base, "", ctx.r5.u32, 6);
  __imp__sub_828C9050(ctx, base);
}

REX_HOOK_RAW(sub_828C9048) {
  Say(ctx, base, "ERROR ", ctx.r4.u32, 5);
  __imp__sub_828C9048(ctx, base);
}
