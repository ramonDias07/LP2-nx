// lp2-nx zh (2026-12-06): Chinese (Simplified) text, from chinese.dat next to the NRO. Modelled on X-Men Origins
// Wolverine's xmow_zh.cpp.
//
// chinese.dat holds no game data, only recipes. Each recipe rebuilds one game file from the player's own disc: COPY
// ops take a range of the source, LIT ops add our bytes (Chinese strings, CJK glyph outlines, numbers). Two files:
//   nativeXenon/arcLp2Xml/ID_FCORE_EN_360.arc   every message of the game (table 1, the English one, in Chinese: the
//                                               3DM 潜龙汉化组 PC translation V1.1 moved to the 360's messages, plus
//                                               the 360-only lines translated here). Its rewritten entries are stored
//                                               as LZX "uncompressed" blocks, which the game's own XMemDecompress
//                                               reads like any other.
//   nativeXenon/flash/common/font_region1.gnd   the Scaleform fonts Rodin ($Normal) and Continuum ($ContinuumM), with
//                                               the CJK glyphs they lack (Noto Sans SC, OFL) added.
// Kind 0 sources are the disc file as it is; kind 2 sources are the 360 .arc followed by each of its entries
// decompressed (XMemCompress LZX, 32 KB window) in table order, so the recipe copies text the player already has.
// The output goes to zh/ next to the NRO once (zh/stamp holds the crc of chinese.dat). Every source and output is
// checked by size and CRC-32, so a different disc or a broken file only leaves the game in English.
// The SDK's file tree then serves those files in place of the disc's (g_host_path_redirect, host_path_entry.h). The
// startup preload (masseffect_io_preload, off in this port) reads the disc files directly and must stay off with it.
//
// The language key "Chinese (Simplified)" / "Chinese (Traditional)" (or "System" on a console set to Chinese) turns
// it on; the game itself is told English (rex::system::GameLanguage).

#include <rex/filesystem/devices/host_path_entry.h>
#include <rex/logging.h>
#include <rex/system/flags.h>
#include <rex/system/lzx.h>

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <string>
#include <vector>

namespace lp2_zh {
namespace {

using Buf = std::vector<uint8_t>;

std::filesystem::path g_package;
std::once_flag g_once;
bool g_ready = false;

struct Target {
  const char* rel;  // under game_root
  std::filesystem::path out;
  bool built = false;  // listed in chinese.dat and written to zh/
};
Target g_targets[] = {{"nativeXenon/arcLp2Xml/ID_FCORE_EN_360.arc", {}},
                      {"nativeXenon/flash/common/font_region1.gnd", {}}};
constexpr uint32_t kTargetCount = sizeof(g_targets) / sizeof(g_targets[0]);

uint32_t Crc32(const uint8_t* p, size_t n, uint32_t c = 0) {
  static uint32_t table[256];
  static bool built = false;
  if (!built) {
    for (uint32_t i = 0; i < 256; i++) {
      uint32_t v = i;
      for (int k = 0; k < 8; k++) v = (v & 1) ? 0xEDB88320u ^ (v >> 1) : v >> 1;
      table[i] = v;
    }
    built = true;
  }
  c = ~c;
  for (size_t i = 0; i < n; i++) c = table[(c ^ p[i]) & 0xFF] ^ (c >> 8);
  return ~c;
}

bool ReadFile(const std::filesystem::path& path, Buf& out) {
  FILE* f = std::fopen(path.string().c_str(), "rb");
  if (!f) return false;
  std::fseek(f, 0, SEEK_END);
  const long n = std::ftell(f);
  std::fseek(f, 0, SEEK_SET);
  out.resize(n > 0 ? size_t(n) : 0);
  const bool ok = n >= 0 && std::fread(out.data(), 1, out.size(), f) == out.size();
  std::fclose(f);
  return ok;
}

bool WriteFile(const std::filesystem::path& path, const uint8_t* data, size_t n) {
  const std::filesystem::path tmp = path.string() + ".tmp";
  FILE* f = std::fopen(tmp.string().c_str(), "wb");
  if (!f) return false;
  bool ok = std::fwrite(data, 1, n, f) == n;
  ok = (std::fclose(f) == 0) && ok;
  std::error_code ec;
  if (ok) {
    std::filesystem::remove(path, ec);
    std::filesystem::rename(tmp, path, ec);
    ok = !ec;
  }
  if (!ok) std::filesystem::remove(tmp, ec);
  return ok;
}

uint32_t Be32(const uint8_t* p) { return uint32_t(p[0]) << 24 | uint32_t(p[1]) << 16 | uint32_t(p[2]) << 8 | p[3]; }

// ---- 360 MT Framework .arc ("\0CRA") image: the file, then every entry decompressed, in table order ----
// Entry: name[64], u32 type, u32 compressed size, u32 size << 3 | flags, u32 offset (big-endian). An entry whose
// compressed size equals its size is stored; any other is XMemCompress: frames [u16be size] or
// [0xFF, u16be unpacked, u16be size], their data joined into one LZX stream (window 2^15).
// Same as the host tool traducao-zh/ferramentas/mtarcx.
bool ArcImage(const Buf& raw, Buf& out, std::string& err) {
  if (raw.size() < 8 || std::memcmp(raw.data(), "\0CRA", 4) != 0) return err = "not a 360 arc", false;
  const uint32_t n = uint32_t(raw[6]) << 8 | raw[7];
  if (8 + size_t(n) * 80 > raw.size()) return err = "short table", false;
  uint64_t total = raw.size();
  for (uint32_t i = 0; i < n; i++) total += Be32(&raw[8 + i * 80 + 72]) >> 3;
  if (total > 0x8000000) return err = "too big", false;
  out.assign(raw.begin(), raw.end());
  out.resize(size_t(total));
  size_t at = raw.size();
  Buf cat;
  for (uint32_t i = 0; i < n; i++) {
    const uint8_t* e = &raw[8 + i * 80];
    const uint32_t cs = Be32(e + 68), size = Be32(e + 72) >> 3, off = Be32(e + 76);
    if (uint64_t(off) + cs > raw.size()) return err = "entry " + std::to_string(i) + " beyond file", false;
    if (cs == size) {
      std::memcpy(&out[at], &raw[off], size);
    } else {
      const uint8_t* s = &raw[off];
      cat.clear();
      size_t sp = 0;
      while (sp + 2 <= cs) {
        size_t len;
        if (s[sp] == 0xFF) {
          if (sp + 5 > cs) break;
          len = size_t(s[sp + 3]) << 8 | s[sp + 4];
          sp += 5;
        } else {
          len = size_t(s[sp]) << 8 | s[sp + 1];
          sp += 2;
        }
        if (len == 0 || sp + len > cs) break;
        cat.insert(cat.end(), s + sp, s + sp + len);
        sp += len;
      }
      cat.resize(cat.size() + 16, 0);
      if (size && ::lzx_decompress(cat.data(), cat.size(), &out[at], size, 0x8000, nullptr, 0) != 0)
        return err = "LZX error in entry " + std::to_string(i), false;
    }
    at += size;
  }
  return true;
}

// ---- chinese.dat ----
struct Reader {
  const Buf& b;
  size_t p = 0;
  bool bad = false;
  explicit Reader(const Buf& buf) : b(buf) {}
  const uint8_t* take(size_t n) {
    if (bad || p + n > b.size()) {
      bad = true;
      return nullptr;
    }
    const uint8_t* r = &b[p];
    p += n;
    return r;
  }
  uint32_t u32() {
    const uint8_t* q = take(4);
    return q ? uint32_t(q[0]) | uint32_t(q[1]) << 8 | uint32_t(q[2]) << 16 | uint32_t(q[3]) << 24 : 0;
  }
  uint16_t u16() {
    const uint8_t* q = take(2);
    return q ? uint16_t(q[0] | q[1] << 8) : 0;
  }
  uint8_t u8() {
    const uint8_t* q = take(1);
    return q ? q[0] : 0;
  }
};

bool Build(const std::filesystem::path& game_root, const Buf& dat, uint32_t dat_crc) {
  Reader r(dat);
  const uint8_t* magic = r.take(4);
  if (!magic || std::memcmp(magic, "LPZH", 4) != 0 || r.u32() != 1) {
    REXLOG_ERROR("lp2 zh: chinese.dat is not a version 1 file");
    return false;
  }
  const uint32_t files = r.u32();
  const uint32_t body_crc = r.u32();
  if (r.bad || files == 0 || files > kTargetCount || Crc32(&dat[r.p], dat.size() - r.p) != body_crc) {
    REXLOG_ERROR("lp2 zh: chinese.dat is damaged (crc)");
    return false;
  }
  const std::filesystem::path dir = g_package / "zh";
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  {
    Buf stamp;
    if (ReadFile(dir / "stamp", stamp) && stamp.size() == 4 && std::memcmp(stamp.data(), &dat_crc, 4) == 0) {
      // zh/ only ever holds files of the dat named by the stamp: a rebuild removes all of them first.
      uint32_t n = 0;
      for (auto& t : g_targets) n += (t.built = std::filesystem::is_regular_file(t.out, ec)) ? 1 : 0;
      if (n == files) {
        REXLOG_INFO("lp2 zh: zh/ is up to date ({} files)", n);
        return true;
      }
      for (auto& t : g_targets) t.built = false;
    }
  }
  std::filesystem::remove(dir / "stamp", ec);
  for (auto& t : g_targets) std::filesystem::remove(t.out, ec);
  for (uint32_t f = 0; f < files; f++) {
    const uint8_t kind = r.u8();
    const uint16_t plen = r.u16();
    const uint8_t* pd = r.take(plen);
    const uint32_t src_size = r.u32(), src_crc = r.u32(), out_size = r.u32(), out_crc = r.u32(), ops = r.u32();
    if (r.bad) return false;
    const std::string rel(reinterpret_cast<const char*>(pd), plen);
    Target* target = nullptr;
    for (auto& t : g_targets)
      if (rel == t.rel) target = &t;
    if (!target || target->built || (kind != 0 && kind != 2)) {
      REXLOG_ERROR("lp2 zh: chinese.dat names an unknown file {} (kind {})", rel, kind);
      return false;
    }
    Buf src;
    if (!ReadFile(game_root / rel, src)) {
      REXLOG_ERROR("lp2 zh: cannot read {}", (game_root / rel).string());
      return false;
    }
    if (kind == 2) {
      Buf image;
      std::string err;
      if (!ArcImage(src, image, err)) {
        REXLOG_ERROR("lp2 zh: {}: {}", rel, err);
        return false;
      }
      src.swap(image);
    }
    if (src.size() != src_size || Crc32(src.data(), src.size()) != src_crc) {
      REXLOG_ERROR("lp2 zh: {} is not the file this chinese.dat was made for (size {}, expected {})", rel, src.size(),
                   src_size);
      return false;
    }
    Buf out;
    out.reserve(out_size);
    for (uint32_t o = 0; o < ops && !r.bad; o++) {
      const uint8_t op = r.u8();
      if (op == 0) {
        const uint32_t off = r.u32(), len = r.u32();
        if (r.bad || uint64_t(off) + len > src.size()) return false;
        out.insert(out.end(), src.begin() + off, src.begin() + off + len);
      } else {
        const uint32_t len = r.u32();
        const uint8_t* q = r.take(len);
        if (!q) return false;
        out.insert(out.end(), q, q + len);
      }
    }
    if (r.bad || out.size() != out_size || Crc32(out.data(), out.size()) != out_crc) {
      REXLOG_ERROR("lp2 zh: {}: rebuilt file does not check out", rel);
      return false;
    }
    if (!WriteFile(target->out, out.data(), out.size())) {
      REXLOG_ERROR("lp2 zh: cannot write {}", target->out.string());
      return false;
    }
    REXLOG_INFO("lp2 zh: wrote {} ({} bytes)", target->out.string(), out.size());
    target->built = true;
  }
  if (r.p != dat.size()) {
    REXLOG_ERROR("lp2 zh: chinese.dat has {} extra bytes", dat.size() - r.p);
    for (auto& t : g_targets) t.built = false;
    return false;
  }
  return WriteFile(dir / "stamp", reinterpret_cast<const uint8_t*>(&dat_crc), 4);
}

void Prepare(const std::filesystem::path& game_root) {
  if (!rex::system::ChineseRequested()) return;
  const std::filesystem::path dat_path = g_package / "chinese.dat";
  Buf dat;
  if (!ReadFile(dat_path, dat)) {
    REXLOG_WARN("lp2 zh: Chinese was asked for, but {} is missing; the game stays in English", dat_path.string());
    return;
  }
  for (auto& t : g_targets) t.out = g_package / "zh" / std::filesystem::path(t.rel).filename();
  const uint32_t dat_crc = Crc32(dat.data(), dat.size());
  g_ready = Build(game_root, dat, dat_crc);
  REXLOG_INFO("lp2 zh: Chinese text {}", g_ready ? "on" : "off (see above); the game stays in English");
}

std::string Lower(std::string s) {
  for (auto& c : s) c = c == '\\' ? '/' : char(std::tolower(static_cast<unsigned char>(c)));
  return s;
}

bool Redirect(std::string_view, const std::filesystem::path& host_path, std::filesystem::path* out) {
  const std::string host = Lower(host_path.generic_string());
  for (auto& t : g_targets) {
    const std::string rel = Lower(t.rel);
    if (host.size() <= rel.size() || host.compare(host.size() - rel.size(), rel.size(), rel) != 0 ||
        host[host.size() - rel.size() - 1] != '/')
      continue;
    std::call_once(g_once, [&] {
      const std::string root = host_path.generic_string();
      Prepare(std::filesystem::path(root.substr(0, root.size() - rel.size() - 1)));
    });
    if (!g_ready || !t.built) return false;
    *out = t.out;
    return true;
  }
  return false;
}

}  // namespace

// Called from OnConfigurePaths with the folder of the NRO (chinese.dat and zh/ live there).
void Install(const std::filesystem::path& package) {
  g_package = package;
  rex::filesystem::g_host_path_redirect = &Redirect;
}

}  // namespace lp2_zh
