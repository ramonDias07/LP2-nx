// blur-nx (2026-11-18): the game menu (game_menu.h).
#include "game_menu.h"

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <filesystem>
#include <iterator>
#include <map>
#include <system_error>

#include <imgui.h>

#include <rex/cvar.h>
#include <rex/logging.h>
#include <rex/platform.h>
#include <rex/runtime.h>
#include <rex/string.h>
#include <rex/system/achievement_manager.h>
#include <rex/system/kernel_state.h>
#include <rex/ui/imgui_drawer.h>
#include <rex/ui/immediate_drawer.h>
#include <rex/ui/keybinds.h>
#include <rex/ui/overlay/achievement_icon_cache.h>

#if REX_PLATFORM_SWITCH
#include <unistd.h>  // fsync
#endif

#include "../../sdk/src/kernel/xam/netplay/lan_relay.h"  // lp2-nx t93: the server screen
#include "../../sdk/src/kernel/xam/netplay/lan_relay_servers.h"
#include "game_menu_fonts.h"
#include "lp2_online_tip.h"  // lp2-nx t103
#include "game_menu_zh.h"    // lp2-nx t100: this port's own rows in Chinese
#include "game_menu_text.h"  // blur-nx (2026-11-18): the menu's text in the Xbox 360's twelve languages

#include <rex/system/flags.h>              // rex::system::EffectiveLanguage
#include <rex/system/util/xdbf_utils.h>    // the game's own languages (its XDBF)  // blur-nx (2026-11-18): Dear ImGui's misc/fonts, embedded by CMake (app/CMakeLists.txt)

#if REX_PLATFORM_SWITCH
#include <rex/input/switch/switch_input_driver.h>  // rex::input::nx::RebuildButtonMaps

// libnx's shared font service (switch.h is not included: its types clash with the SDK's). pl.h's PlFontData.
extern "C" {
void RexSwitchPerfSetStacks(bool on);  // lp2-nx t61 (sdk/src/ui/switch_perf.cpp)
void RexSwitchPerfSetReports(bool on);  // lp2-nx t101: the 10 s reports, with DIAGNOSTIC LOG
struct BlurPlFontData {
  uint32_t type, offset, size;
  void* address;
};
uint32_t plInitialize(int service_type);
uint32_t plGetSharedFontByType(BlurPlFontData* font, int shared_font_type);
int RexSwitchApplyFourCoreMode(int on);  // threading_switch.cpp: the forwarder's NPDM written or removed
}
#endif

// lp3-nx t73: the Switch's keyboard applet (sdk/src/kernel/xam/xam_ui_switch.cpp, XamShowKeyboardUI's), for the
// GAMERTAG row. Off the Switch it answers kUnavailable.
namespace rex::kernel::xam {
enum class SwitchKeyboardResult { kAccepted, kCancelled, kUnavailable };
SwitchKeyboardResult ShowSwitchKeyboard(const std::u16string& title, const std::u16string& description,
                                        const std::u16string& default_text, uint32_t flags, uint32_t max_chars,
                                        std::u16string& out_text);
}  // namespace rex::kernel::xam
namespace rex::kernel::xam::netplay {
void ApplyGamertag(const std::string& tag);  // lp2-nx t93: at once
uint64_t OnlineXuid();  // xlive_api.cpp: this console's online XUID (0009...), made once, kept in the SD
}  // namespace rex::kernel::xam::netplay

namespace rex::cvar {
std::string ConfigFileError(const std::string& path);  // cvar.cpp: empty when the file parses
}

// blur-nx (2026-11-18): the menu's colour and font, both at once (the font: the atlas made again between frames).
REXCVAR_DEFINE_STRING(menu_color, "Green", "UI",
                      "The game menu's colour: Green, Yellow, Red, Blue, Purple, Pink, Orange, White or Rainbow");
REXCVAR_DEFINE_STRING(menu_font, "System", "UI",
                      "The game menu's font: System (the console's own), Pixel (the debug overlay's ProggyTiny), "
                      "Roboto, Karla or Cousine. The menu changes it at once (the ImGui drawer's RequestFontRebuild)");
// Port 180 (the user, 2026-11-18: the black background's opacity as an option, in the toml and in the menu under the
// font and the colour): the window's black, read at every frame.
REXCVAR_DEFINE_INT32(menu_background_opacity, 80, "UI",
                     "The game menu's black background, in percent opaque: 0 (the game shows through) to 100; 80 by "
                     "default (the user's choice; the menu's first look was 97). The menu changes it at once");

// lp2-nx (2026-11-28, the user: an FPS counter turned on and off from the quick menu; lp2_overlay.h draws it).
REXCVAR_DEFINE_BOOL(lp2_show_fps, false, "LP2/Overlay",
                    "A small counter in a corner while playing: the game's frames per second and the GPU's time per "
                    "frame, updated twice a second. The quick menu's Settings tab turns it on and off");
REXCVAR_DEFINE_INT32(lp2_overlay_corner, 0, "LP2/Overlay",
                     "The corner of the FPS counter and of the shader notice: 0 top-left, 1 top-right, 2 bottom-left, "
                     "3 bottom-right")
    .range(0, 3);

// lp2-nx (2026-11-28, shader notice; the user: a notice on screen while the game compiles shaders it did not know; lp2_overlay.h).
// lp2-nx t103 (2026-12-31, the user: a notice about the online mode at the main menu; lp2_online_tip.h, lp2_overlay.h).
REXCVAR_DEFINE_BOOL(lp2_online_tip, true, "LP2/Overlay",
                    "A notice at the main menu, once a session: how to choose the gamertag and the server for the "
                    "online co-op (in the console's or the menu's language)");
REXCVAR_DEFINE_BOOL(lp2_shader_notice, true, "LP2/Overlay",
                    "A line in the overlay's corner while the game compiles shaders it did not have yet (each one can "
                    "hold the game 100-150 ms): how many are left, then DONE for 3 s. Apart from the FPS counter; the "
                    "quick menu's Settings tab turns it on and off");

// lp2-nx (2026-12-05, shader hold): render_thread.cpp ShaderHold.
REXCVAR_DEFINE_BOOL(lp2_shader_hold, true, "LP2/Overlay",
                    "Pauses the game at area loads while the new shaders compile, instead of hitching during play; at "
                    "most 90 s per pause. The quick menu's Settings tab turns it on and off");

// blur_keys.cpp: the frame cap from the next frame, and the one in force.
void BlurSetFrameCapLive(int fps);
int BlurFrameCapNow();

namespace blur {

// banjo-nx (2026-11-19): a game's own Settings rows (game_menu.h, SetGameMenuRows).
static GameMenuRowsHook g_game_rows = nullptr;
void SetGameMenuRows(GameMenuRowsHook hook) { g_game_rows = hook; }

namespace {

// ---- Fonts ----------------------------------------------------------------------------------------------------------

ImFont* g_font_small = nullptr;       // for a 720-line display
ImFont* g_font_large = nullptr;       // for a 1080-line one
ImFont* g_font_small_text = nullptr;  // their smaller text (help, descriptions, the footer): baked at its own size, as
ImFont* g_font_large_text = nullptr;  // the Switch's drawer has a fixed atlas (another size would be scaled, blurred)

// Only a font of this context's atlas (the PC draws the app's dialogs with Renut's own ImGui context).
ImFont* InAtlas(const ImGuiIO& io, ImFont* font) {
  return font && io.Fonts && io.Fonts->Fonts.contains(font) ? font : nullptr;
}
ImFont* MenuFont(const ImGuiIO& io) { return InAtlas(io, io.DisplaySize.y > 900.0f ? g_font_large : g_font_small); }
// The sizes the fonts are drawn at (the bakes' own, but for Japanese and Chinese, baked at the 720-line sizes only).
float g_size_main[2] = {22.0f, 33.0f};
float g_size_text[2] = {18.0f, 27.0f};
bool g_cjk_sizes_once = false;
float MenuFontSize(const ImGuiIO& io) { return g_size_main[io.DisplaySize.y > 900.0f ? 1 : 0]; }

// The smaller text's font and size this frame (OnDraw sets them): its own font, else the current one at 0.8.
ImFont* g_text_font = nullptr;
float g_text_size = 0.0f;
void PickTextFont(const ImGuiIO& io) {
  ImFont* own = InAtlas(io, io.DisplaySize.y > 900.0f ? g_font_large_text : g_font_small_text);
  g_text_font = own ? own : ImGui::GetFont();
  g_text_size = own ? g_size_text[io.DisplaySize.y > 900.0f ? 1 : 0] : ImGui::GetFontSize() * 0.8f;
}
ImVec2 TextSize(const char* text, float wrap = 0.0f) {
  return g_text_font->CalcTextSizeA(g_text_size, FLT_MAX, wrap, text);
}

// ---- The menu's language ----

int g_lang = 0;  // kMenuTextTable's row in use

const char* Tr(int id) {
  const char* s = kMenuTextTable[g_lang][id];
  return s ? s : kMenuTextTable[0][id];
}
std::string TrS(int id, const char* a) {
  char b[640];
  std::snprintf(b, sizeof(b), Tr(id), a);
  return b;
}
std::string TrD(int id, int a) {
  char b[640];
  std::snprintf(b, sizeof(b), Tr(id), a);
  return b;
}
std::string TrSD(int id, const char* a, int d) {
  char b[640];
  std::snprintf(b, sizeof(b), Tr(id), a, d);
  return b;
}
std::string TrDD(int id, int a, int d) {
  char b[640];
  std::snprintf(b, sizeof(b), Tr(id), a, d);
  return b;
}

bool MenuIsZh() { return g_lang == 10 || g_lang == 11; }  // lp2-nx t101: game_menu_zh.h's texts (Simplified for both)
const char* ZhOr(const char* en, const char* zh) { return MenuIsZh() ? zh : en; }

// XLanguage (1 English ... 12 Russian) to the table's row.
int RowOfXLanguage(uint32_t x) {
  static const int kRows[] = {0, 0, 8, 2, 1, 4, 3, 9, 11, 7, 10, 5, 6};
  return x < std::size(kRows) ? kRows[x] : 0;
}

// The Switch button names the file writes, as the menu shows them.
std::string ButtonName(const std::string& raw) {
  if (raw == "PLUS") return "+";
  if (raw == "MINUS") return "-";
  if (raw == "LSTICK") return Tr(C_LSTICK);
  if (raw == "RSTICK") return Tr(C_RSTICK);
  if (raw == "UP") return Tr(C_DPAD_UP);
  if (raw == "DOWN") return Tr(C_DPAD_DOWN);
  if (raw == "LEFT") return Tr(C_DPAD_LEFT);
  if (raw == "RIGHT") return Tr(C_DPAD_RIGHT);
  if (raw == "NONE") return Tr(C_NONE);
  return raw;
}

// ---- Colours: green and black ---------------------------------------------------------------------------------------

const ImVec4 kBlack(0.012f, 0.020f, 0.014f, 0.97f);
const ImVec4 kText(0.880f, 1.000f, 0.900f, 1.00f);
const ImVec4 kTextDim(0.500f, 0.660f, 0.540f, 1.00f);
const ImVec4 kWarn(1.000f, 0.720f, 0.180f, 1.00f);  // the four-core option's warning, and its Off

// blur-nx (2026-11-18, the user: "add a colour change option for the menu UI yellow, red, green, blue, purple, pink,
// orange, white, and rainbow ... the current green should be default"): menu_color. The accent and its shades, set at
// every frame (Rainbow turns through the hues every 12 s); Green is the first menu's colours exactly.
ImVec4 kAccent(0.200f, 0.930f, 0.420f, 1.00f);
ImVec4 kAccentDim(0.090f, 0.420f, 0.190f, 1.00f);
ImVec4 kAccentDark(0.050f, 0.230f, 0.105f, 1.00f);
ImVec4 kPanel(0.030f, 0.060f, 0.038f, 1.00f);
ImVec4 kPending(0.780f, 0.960f, 0.350f, 1.00f);  // a * setting's value for the next start
bool g_rainbow = false;
float g_rainbow_hue = 0.0f;

ImVec4 Hue(float h, float s = 0.72f, float v = 0.97f) {
  ImVec4 c(0, 0, 0, 1);
  ImGui::ColorConvertHSVtoRGB(h - std::floor(h), s, v, c.x, c.y, c.z);
  return c;
}

void SetTheme(const std::string& name, double time) {
  struct Named {
    const char* name;
    float r, g, b;
  };
  static const Named kNamed[] = {
      {"Yellow", 0.98f, 0.86f, 0.20f}, {"Red", 0.96f, 0.27f, 0.25f},    {"Blue", 0.27f, 0.56f, 1.00f},
      {"Purple", 0.67f, 0.42f, 1.00f}, {"Pink", 1.00f, 0.44f, 0.76f},   {"Orange", 1.00f, 0.58f, 0.17f},
      {"White", 0.93f, 0.93f, 0.93f},
  };
  g_rainbow = rex::string::compare_case(name.c_str(), "Rainbow") == 0;
  ImVec4 a(0.200f, 0.930f, 0.420f, 1.0f);
  bool green = !g_rainbow;
  if (g_rainbow) {
    g_rainbow_hue = float(std::fmod(time / 12.0, 1.0));
    a = Hue(g_rainbow_hue);
  } else {
    for (const Named& n : kNamed)
      if (rex::string::compare_case(name.c_str(), n.name) == 0) {
        a = ImVec4(n.r, n.g, n.b, 1.0f);
        green = false;
      }
  }
  if (green) {  // the default: the first menu's own colours
    kAccent = ImVec4(0.200f, 0.930f, 0.420f, 1.00f);
    kAccentDim = ImVec4(0.090f, 0.420f, 0.190f, 1.00f);
    kAccentDark = ImVec4(0.050f, 0.230f, 0.105f, 1.00f);
    kPanel = ImVec4(0.030f, 0.060f, 0.038f, 1.00f);
    kPending = ImVec4(0.780f, 0.960f, 0.350f, 1.00f);
    return;
  }
  auto scale = [&](float f, float base) { return ImVec4(a.x * f + base, a.y * f + base, a.z * f + base, 1.0f); };
  kAccent = a;
  kAccentDim = scale(0.45f, 0.0f);
  kAccentDark = scale(0.24f, 0.0f);
  kPanel = scale(0.06f, 0.015f);
  kPending = ImVec4(a.x * 0.5f + 0.5f, a.y * 0.5f + 0.5f, a.z * 0.5f + 0.38f, 1.0f);  // lighter
}

ImU32 U32(const ImVec4& c, float alpha = 1.0f) { return ImGui::GetColorU32(ImVec4(c.x, c.y, c.z, c.w * alpha)); }

// Port 180: the window's black at menu_background_opacity (0-100 %; 80 by default, kBlack's own alpha was 0.97).
ImVec4 BackgroundBlack() {
  const int percent = std::clamp(int(REXCVAR_GET(menu_background_opacity)), 0, 100);
  return ImVec4(kBlack.x, kBlack.y, kBlack.z, float(percent) / 100.0f);
}

// ---- The player's file, key by key ----------------------------------------------------------------------------------

struct FileEdit {
  std::string key;
  bool remove = false;
  std::string toml;
};

std::string Trim(const std::string& s) {
  size_t a = s.find_first_not_of(" \t");
  size_t b = s.find_last_not_of(" \t\r");
  return a == std::string::npos ? std::string() : s.substr(a, b - a + 1);
}

bool LineIsKey(const std::string& line, const std::string& key) {
  const std::string t = Trim(line);
  if (t.size() <= key.size() || t.compare(0, key.size(), key) != 0)
    return false;
  size_t i = key.size();
  while (i < t.size() && (t[i] == ' ' || t[i] == '\t'))
    ++i;
  return i < t.size() && t[i] == '=';
}

bool IsTableLine(const std::string& line, std::string* name) {
  const std::string t = Trim(line);
  if (t.size() < 3 || t.front() != '[' || t.back() != ']')
    return false;
  if (name)
    *name = t.substr(1, t.size() - 2);
  return true;
}

// lp2-nx t101 (2026-12-30, review audio-ui #4): the save's steps, safe at every point where the console can lose power.
// The new text goes to lp2.toml.tmp and to the card (fsync); lp2.toml becomes lp2.toml.save-old; the .tmp becomes
// lp2.toml (the Switch's file system renames onto no existing file); the old one goes. It was: lp2.toml removed, then the
// rename, so a stop between them left no lp2.toml and the next start wrote the template over the player's options.
constexpr const char* kSaveTmp = ".tmp";
constexpr const char* kSaveOld = ".save-old";
std::string g_config_recovered;  // RecoverConfigFile's line, for the log (it runs before the log is up)

std::filesystem::path Beside(const std::filesystem::path& path, const char* suffix) {
  std::filesystem::path p = path;
  p += suffix;
  return p;
}

// The file's text; a missing file is an empty one. False when it is there and could not be read whole.
bool ReadConfigText(const std::filesystem::path& path, std::string* text) {
  text->clear();
  std::error_code ec;
  if (std::filesystem::status(path, ec).type() == std::filesystem::file_type::not_found)
    return true;
  std::FILE* f = std::fopen(path.string().c_str(), "rb");
  if (!f)
    return false;
  char buffer[4096];
  size_t n;
  while ((n = std::fread(buffer, 1, sizeof(buffer), f)) > 0)
    text->append(buffer, n);
  const bool ok = std::ferror(f) == 0;
  std::fclose(f);
  return ok;
}

bool WriteConfigText(const std::filesystem::path& path, const std::string& text) {
  std::FILE* f = std::fopen(path.string().c_str(), "wb");
  if (!f)
    return false;
  bool ok = std::fwrite(text.data(), 1, text.size(), f) == text.size();
  ok = std::fflush(f) == 0 && ok;
#if REX_PLATFORM_SWITCH
  // lp2-nx t101 (2026-12-30, diff review a C9): a refused flush alone does not fail the save (as in the game saves' code):
  // if the Switch always refused it here, the menu would never save again.
  if (fsync(fileno(f)) != 0)
    REXLOG_WARN("game menu: the card refused the flush of {}: the save goes on", path.string());
#endif
  return std::fclose(f) == 0 && ok;
}

// A whole settings file: some text, its last line ended (UpdateConfigFile ends every line), and it parses.
bool WholeConfigFile(const std::filesystem::path& path) {
  std::string text;
  return ReadConfigText(path, &text) && !text.empty() && text.back() == '\n' &&
         rex::cvar::ConfigFileError(path.string()).empty();
}

// Each key set (its line replaced, or added at the end of its part) or removed; the rest of the file as it was. A map key
// (input_p1_a) goes in its table ([input_p1] a = ...) when the file has that table, as the shipped files did.
bool UpdateConfigFile(const std::filesystem::path& path, const std::vector<FileEdit>& edits) {
  std::string text;
  // lp2-nx t101 (2026-12-30, diff review a B1): a save before this one may have failed at both renames: no lp2.toml, its
  // text beside it. Read as "no file", this save's few keys became the whole file. Not back even now: nothing is written.
  RecoverConfigFile(path);
  {
    std::error_code path_ec, old_ec;
    const auto old_size = std::filesystem::file_size(Beside(path, kSaveOld), old_ec);
    if (!old_ec && old_size != 0 && std::filesystem::status(path, path_ec).type() == std::filesystem::file_type::not_found)
      return false;
  }
  if (!ReadConfigText(path, &text))
    return false;  // lp2-nx t101: never write a file with only this save's keys over one that could not be read
  const bool crlf = text.find("\r\n") != std::string::npos;
  std::vector<std::string> lines;
  {
    size_t start = 0;
    while (start < text.size()) {
      size_t end = text.find('\n', start);
      if (end == std::string::npos)
        end = text.size();
      std::string line = text.substr(start, end - start);
      if (!line.empty() && line.back() == '\r')
        line.pop_back();
      lines.push_back(std::move(line));
      start = end + 1;
    }
  }
  for (const FileEdit& e : edits) {
    std::string table, sub = e.key;
    if (e.key.rfind("input_p", 0) == 0 && e.key.size() > 9 && e.key[8] == '_') {
      const std::string want = e.key.substr(0, 8);
      for (const std::string& l : lines) {
        std::string name;
        if (IsTableLine(l, &name) && name == want) {
          table = want;
          sub = e.key.substr(9);
          break;
        }
      }
    }
    // The part: the top (before the first table), or the table's lines.
    size_t begin = 0, end = lines.size();
    if (table.empty()) {
      for (size_t i = 0; i < lines.size(); ++i)
        if (IsTableLine(lines[i], nullptr)) {
          end = i;
          break;
        }
    } else {
      for (size_t i = 0; i < lines.size(); ++i) {
        std::string name;
        if (IsTableLine(lines[i], &name) && name == table) {
          begin = i + 1;
          end = lines.size();
          for (size_t j = begin; j < lines.size(); ++j)
            if (IsTableLine(lines[j], nullptr)) {
              end = j;
              break;
            }
          break;
        }
      }
    }
    bool found = false;
    for (size_t i = begin; i < end; ++i) {
      if (!LineIsKey(lines[i], sub))
        continue;
      found = true;
      if (e.remove)
        lines.erase(lines.begin() + long(i));
      else
        lines[i] = sub + " = " + e.toml;
      break;
    }
    if (!found && !e.remove) {
      size_t at = end;
      while (at > begin && Trim(lines[at - 1]).empty())
        --at;
      lines.insert(lines.begin() + long(at), sub + " = " + e.toml);
    }
  }
  std::string out;
  for (const std::string& l : lines) {
    out += l;
    out += crlf ? "\r\n" : "\n";
  }
  const std::filesystem::path temporary = Beside(path, kSaveTmp), old = Beside(path, kSaveOld);
  std::error_code ec, ignored;
  if (!WriteConfigText(temporary, out)) {
    std::filesystem::remove(temporary, ignored);
    return false;
  }
  const bool had_file = std::filesystem::status(path, ec).type() != std::filesystem::file_type::not_found;
  if (had_file) {
    std::filesystem::remove(old, ignored);
    ec.clear();
    std::filesystem::rename(path, old, ec);
    if (ec) {  // lp2.toml is still there, as it was
      std::filesystem::remove(temporary, ignored);
      return false;
    }
  }
  ec.clear();
  std::filesystem::rename(temporary, path, ec);
  if (ec) {
    if (had_file)
      std::filesystem::rename(old, path, ignored);
    return false;
  }
  if (had_file)
    std::filesystem::remove(old, ignored);
  return true;
}

// ---- The settings ---------------------------------------------------------------------------------------------------

using Setting = GameMenuDialog::Setting;
using Choice = GameMenuDialog::Choice;

Choice C(std::string label, std::string raw, std::string toml) { return {std::move(label), std::move(raw), std::move(toml)}; }
Choice Q(std::string label, std::string raw) {  // a string key: quoted in the file
  std::string toml = "\"" + raw + "\"";
  return {std::move(label), std::move(raw), std::move(toml)};
}
// lp2-nx (2026-11-29, t50): ON / OFF in English in every menu language (the user: the "Sim/Nao" of the Dragon Ball menu
// draft's Portuguese row is not wanted next to the English labels).
constexpr const char* kOn = "ON";
constexpr const char* kOff = "OFF";
std::vector<Choice> OnOff() { return {C(kOn, "true", "true"), C(kOff, "false", "false")}; }

// lp2-nx (2026-12-06, the user: "veja como xmow e lp3 fazem pra gravar minhas configs padrao sem ter q recompilar toda
// vez"), as LP3's game_menu.cpp (2026-12-02) and XMOW 0.1.39's CargarPadrao: two rows at the end of the Settings tab, each
// run by A twice. RESTORE DEFAULTS puts every row of the menu (and the controls) back to the user's own defaults: the
// values of lp2_padrao.toml beside lp2.toml (read at each restore: a change of the file needs no rebuild and no restart),
// else the row's default_choice. FACTORY SETTINGS puts them all back to default_choice. The rows and the
// "#reset" of the controls tabs are actions (IsAction): no value of the file.
// lp2-nx t101 (2026-12-30, review audio-ui #1): default_choice, not the cvar's C++ default, which is the base's for many
// keys (log "info", rumble 100, sharpness 0 ...). Every row's default_choice is the released lp2.toml's value: a release
// that changes one there changes it in MakeSettings and in katamari_switch_defaults.toml too.
constexpr const char* kRestoreKey = "#restore";
constexpr const char* kFactoryKey = "#factory";
// `key = value` lines before the first [table], strings quoted, "#" starts a comment.
std::string TrimPadrao(std::string_view v) {
  const size_t a = v.find_first_not_of(" \t\r\n");
  if (a == std::string_view::npos)
    return {};
  const size_t b = v.find_last_not_of(" \t\r\n");
  return std::string(v.substr(a, b - a + 1));
}
std::map<std::string, std::string> ReadPadrao(const std::filesystem::path& path) {
  std::map<std::string, std::string> out;
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    REXLOG_INFO("game menu: no {}: RESTORE DEFAULTS uses the menu's own defaults", path.string());
    return out;
  }
  std::string line;
  while (std::getline(in, line)) {
    const std::string t = TrimPadrao(line);
    if (t.empty() || t[0] == '#')
      continue;
    if (t[0] == '[')
      break;
    const size_t eq = t.find('=');
    if (eq == std::string::npos)
      continue;
    const std::string key = TrimPadrao(std::string_view(t).substr(0, eq));
    std::string value = TrimPadrao(std::string_view(t).substr(eq + 1));
    if (!value.empty() && value[0] == '"') {
      std::string text;
      for (size_t i = 1; i < value.size() && value[i] != '"'; ++i) {
        if (value[i] == '\\' && i + 1 < value.size())
          ++i;
        text += value[i];
      }
      value = text;
    } else if (const size_t hash = value.find('#'); hash != std::string::npos) {
      value = TrimPadrao(std::string_view(value).substr(0, hash));
    }
    out[key] = value;
  }
  // lp2-nx t101 (2026-12-30, review audio-ui #1): the file as v1.2.2 shipped it, never touched, says CPU boost 0 while the
  // release's own lp2.toml has 1428 (the row's default). Only that exact file: one the player edited is obeyed.
  static const std::map<std::string, std::string> kShippedV122 = {
      {"msaa_level", "1"},
      {"frame_cap", "30"},
      {"input_xbox_layout", "false"},
      {"input_joycon_sideways", "true"},
      {"input_joycon_sideways_stick", "true"},
      {"banjo_renut_render_height_handheld", "540"},
      {"lp2_show_fps", "true"},
      {"input_rumble", "false"},
      {"lp2_cpu_boost_mhz", "0"},
  };
  if (out == kShippedV122) {
    out.erase("lp2_cpu_boost_mhz");
    REXLOG_INFO("game menu: {} is v1.2.2's own: its CPU boost 0 is not used", path.string());
  }
  REXLOG_INFO("game menu: {}: {} key(s) for RESTORE DEFAULTS", path.string(), out.size());
  return out;
}
bool IsAction(const GameMenuDialog::Setting& s) { return !s.key.empty() && s.key[0] == '#'; }

// lp3-nx t73: the gamertag row (user_gamertag, sdk user_profile.cpp): A opens the keyboard; its one choice is the
// tag. Xenia's rule (profile_manager.cc IsGamertagValid): 1-15 characters, a letter first, then letters and digits,
// single spaces between words.
constexpr const char* kGamertagKey = "user_gamertag";
constexpr const char* kXuidKey = "#xuid";  // the PROFILE tab's online XUID line (shown only)
// lp3-nx t84: online over the internet (sdk xlive_api.cpp / upnp.cpp): on/off, the server (typed on the keyboard, as
// the gamertag) and the router forwarding. Xenia Canary Netplay's public server is the default.
constexpr const char* kOnlineKey = "netplay_online";
constexpr const char* kServerKey = "netplay_api_address";
constexpr const char* kUpnpKey = "netplay_upnp";
constexpr const char* kRelayKey = "netplay_lan_relay";  // lp2-nx t91
// lp2-nx t93: "BRAZIL  host", the port only when it is not the usual one
std::string ServerHost(const rex::kernel::xam::netplay::RelayServer& server) {
  std::string host = server.address;
  if (host.size() > 6 && host.compare(host.size() - 6, 6, ":11451") == 0)
    host.resize(host.size() - 6);
  return host;
}
std::string ServerLabel(const rex::kernel::xam::netplay::RelayServer& server) {
  return std::string(server.country) + "  " + ServerHost(server);
}
bool IsTextKey(const std::string& k) { return k == kGamertagKey || k == kServerKey; }  // A / touch: the keyboard
std::string g_gamertag_refused;  // the last name the keyboard gave that Xenia's rule refuses (shown on the row)
bool GamertagValid(const std::string& t) {
  if (t.empty() || t.size() > 15) return false;
  auto alpha = [](char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); };
  auto alnum = [&](char c) { return alpha(c) || (c >= '0' && c <= '9'); };
  if (!alpha(t[0]) || t.back() == ' ') return false;
  for (size_t i = 1; i < t.size(); ++i) {
    if (t[i] == ' ') {
      if (t[i - 1] == ' ') return false;
    } else if (!alnum(t[i])) {
      return false;
    }
  }
  return true;
}
const GameMenuDialog::Setting* g_restore_confirm = nullptr;  // the restore row waiting for its second A
const GameMenuDialog::Setting* g_restore_done = nullptr;     // the restore row just run (its value says so)

// lp3-nx t73: the PROFILE tab, as Xenia's Create Profile (gamertag box; its Xbox Live: this console's online XUID).
// lp2-nx t100 (2026-12-30): this port's own rows in Chinese (game_menu_zh.h), by their English label, when the menu's
// language is Chinese (rows 10 and 11 of the table; one Simplified text for both).
void ZhApply(std::vector<Setting>& s) {
  if (g_lang != 10 && g_lang != 11)
    return;
  for (Setting& x : s)
    for (const MenuZhRow& z : kMenuZhRows)
      if (x.label == z.label) {
        x.label = z.zh_label;
        if (z.zh_help)
          x.help = z.zh_help;
        break;
      }
}

std::vector<Setting> MakeProfile() {
  std::vector<Setting> s;
  if (rex::cvar::GetFlagInfo(kGamertagKey)) {
    Setting x;
    x.label = "GAMERTAG";
    x.key = kGamertagKey;  // lp2-nx t93: at once
    x.choices = {Q("User", "User")};  // LoadValues puts the current tag here
    x.help = "YOUR NAME ONLINE AND FOR XENIA PLAYERS: 1 TO 15 CHARACTERS, A LETTER FIRST, THEN "
             "LETTERS, DIGITS AND SINGLE SPACES. TOUCH THE NAME OR PRESS A: THE SWITCH KEYBOARD. A ROOM ALREADY OPEN KEEPS THE OLD NAME. "
             "LEFT AS User: User AND 4 DIGITS OF THIS CONSOLE. TWO PLAYERS WITH THE SAME NAME CANNOT JOIN EACH OTHER";
    s.push_back(std::move(x));
  }
  Setting id;
  id.label = "ONLINE ID (XUID)";
  id.key = kXuidKey;
  char hex[17];
  std::snprintf(hex, sizeof(hex), "%016llX", static_cast<unsigned long long>(rex::kernel::xam::netplay::OnlineXuid()));
  id.choices = {C(hex, hex, hex)};
  id.help = "THIS CONSOLE'S ONLINE ID, AS XENIA GIVES EACH PROFILE ONE: MADE ONCE AND KEPT ON THE SD CARD "
            "(netplay_xuid.txt). THE SAVES KEEP THEIR OWN";
  s.push_back(std::move(id));
  auto on_off_row = [&](const char* label, const char* key, int def, std::string help) {
    if (!rex::cvar::GetFlagInfo(key))
      return;
    Setting x;
    x.label = label;
    x.key = key;
    x.restart = true;
    x.choices = OnOff();
    x.default_choice = def;  // lp2-nx t52: the cvar's own default (ONLINE on since t89)
    x.help = std::move(help);
    s.push_back(std::move(x));
  };
  on_off_row("ONLINE", kOnlineKey, 0,
             "PLAY WITH XENIA AND SWITCH PLAYERS: XBOX LIVE AND SYSTEM LINK IN THE GAME'S MENUS GO TO THE SERVER BELOW. "
             "OFF: NO NETWORK USE AT ALL. TAKEN AT THE NEXT START");
  if (rex::cvar::GetFlagInfo(kRelayKey)) {  // lp2-nx t91: public switch-lan-play relays that answered on 2026-12-26
    Setting x;
    x.label = "INTERNET SYSTEM LINK";
    x.key = kRelayKey;
    x.choices = {Q("OFF", "")};  // t93: then every server of lan-play.com's list, in the list's order
    for (const auto& server : rex::kernel::xam::netplay::kRelayServers)
      x.choices.push_back(Q(ServerLabel(server), server.address));
    x.default_choice = 0;
    x.help = "SYSTEM LINK WITH PLAYERS IN OTHER HOUSES, NO PC NEEDED. A: THE LIST OF SERVERS. EVERYONE PICKS THE SAME "
             "SERVER, THEN USES SYSTEM LINK IN THE GAME. WHILE ON, XBOX LIVE AND PLAYERS ON YOUR OWN NETWORK ARE NOT REACHED. TAKEN AT "
             "ONCE: CHANGE IT BEFORE YOU MAKE OR SEARCH FOR A ROOM";
    s.push_back(std::move(x));
  }
  if (rex::cvar::GetFlagInfo(kServerKey)) {
    Setting x;
    x.label = "SERVER";
    x.key = kServerKey;
    x.restart = true;
    x.choices = {Q("", "")};  // LoadValues puts the current address here
    x.help = "THE ROOM SERVER (XENIA-WEBSERVICES). XENIA CANARY NETPLAY'S PUBLIC ONE BY DEFAULT, SO XENIA PLAYERS "
             "SEE YOUR ROOMS. TOUCH IT OR PRESS A: THE SWITCH KEYBOARD. TAKEN AT THE NEXT START";
    s.push_back(std::move(x));
  }
  on_off_row("UPNP", kUpnpKey, 0,
             "ASKS THE ROUTER TO OPEN THE PORTS THE GAME OPENS, SO PLAYERS ON OTHER NETWORKS CAN JOIN THE ROOMS YOU "
             "CREATE. OFF, OR A ROUTER WITHOUT UPNP: OPEN THEM BY HAND. TAKEN AT THE NEXT START");
  ZhApply(s);
  return s;
}

std::vector<Setting> MakeSettings(const std::string& file) {
  std::vector<Setting> s;
  auto add = [&](int label, std::string key, bool restart, std::vector<Choice> choices, int def, std::string help,
                 bool always_in_file = true) {
    // renut-ultimate (2026-11-19, port 189; sasrt-nx's): no row for a key this build does not define (Katamari's
    // frame_cap in a port that took app/src/katamari_keys.cpp out; four_core_mode and the Joy-Con keys off the Switch),
    // so a port needs no edit here. The file keeps any such line as it is.
    if (!rex::cvar::GetFlagInfo(key))
      return;
    Setting x;
    x.label = Tr(label);
    x.key = std::move(key);
    x.restart = restart;
    x.choices = std::move(choices);
    x.default_choice = def;
    x.help = std::move(help);
    x.always_in_file = always_in_file;
    s.push_back(std::move(x));
  };
  auto on_off = [] { return OnOff(); };  // lp2-nx (2026-11-29, t50): English ON / OFF (was Tr(C_ON) / Tr(C_OFF))
  // The languages by their own names (the file's value in English).
  // lp2-nx t31 (2026-12-06, the user: "as XMOW"): only the languages the game has (its message tables: English, French,
  // German, Italian, Spanish, Japanese, Korean) and one Chinese row (chinese.dat), not the Xbox 360's whole list.
  std::vector<Choice> languages = {Q(Tr(C_SYSTEM), "System")};
  for (int i = 0; i < kMenuLanguages; ++i) {
    const std::string key = kMenuLanguageKeys[i];
    if (key == "Polish" || key == "Russian" || key == "Portuguese" || key == "Chinese (Traditional)") continue;
    languages.push_back(key == "Chinese (Simplified)" ? Q("Chinese 中文", key.c_str())
                                                      : Q(kMenuLanguageNames[i], kMenuLanguageKeys[i]));
  }
  add(T_LANGUAGE, "language", true, languages, 0, Tr(H_LANGUAGE));
  add(T_FRAMERATE, "frame_cap", false, {Q("30 fps", "30"), Q("60 fps", "60"), Q(kOff, "Off")}, 0,  // lp2-nx (t50): OFF
      Tr(H_FRAMERATE));
  add(T_HANDHELD, "banjo_renut_render_height_handheld", false,
      // lp2-nx t57 (the xmow-nx standard 14/12): its list; 480 is 477 here (the internal height is a multiple of 9)
      {C("1280x720", "720", "720"), C("1088x612", "612", "612"), C("960x540", "540", "540"),
       C("848x477", "477", "477"), C("640x360", "360", "360")},
      2, Tr(H_HANDHELD));  // lp2-nx t101: 540, the release's
  // lp2-nx (2026-12-14, from lp3-nx 13/12): handheld OUTPUT RESOLUTION, a 960x540 swapchain at 540 (surfaces.cpp)
  // lp2-nx t57 (the xmow-nx standard): 1080 above the screen's own, refused (720) without the memory (plume resize)
  add(T_OUTPUT_HANDHELD, "lp2_output_height_handheld", false,
      {C("1920x1080", "1080", "1080"), C("1280x720", "720", "720"), C("1088x612", "612", "612"),
       C("960x540", "540", "540"), C("854x480", "480", "480"), C("640x360", "360", "360")},
      1, Tr(H_OUTPUT_HANDHELD));
  // rr6-nx (2026-11-22, the user: "a separate toggle for handheld and docked dynamic resolution"): each mode's switch
  // under its fixed resolution; the help says its range (banjo_renut_dynamic_*_low / _high, as set).
  const auto lines = [](const char *key) { return std::atoi(rex::cvar::GetFlagByName(key).c_str()); };
  add(T_DYN_HANDHELD, "banjo_renut_dynamic_resolution_handheld", false, on_off(), 0,  // t101: ON, the release's
      TrDD(H_DYN_HANDHELD, lines("banjo_renut_dynamic_handheld_low"), lines("banjo_renut_dynamic_handheld_high")));
  add(T_DOCKED, "banjo_renut_render_height_docked", false,
      // lp2-nx t57 (the xmow-nx standard 14/12): its list (480 is 477, a multiple of 9)
      {C("1920x1080 (EXPERIMENTAL)", "1080", "1080"), C("1600x900 (EXPERIMENTAL)", "900", "900"),
       C("1280x720", "720", "720"),
       C("1088x612", "612", "612"), C("960x540", "540", "540"), C("848x477", "477", "477"),
       C("640x360", "360", "360")},
      2, Tr(H_DOCKED));  // lp2-nx t100: 720 the default (the release file's), not 1080
  // lp2-nx t55 (menu standard 13/12: OUTPUT RESOLUTION under the internal one): this renderer has two display sizes
  // when docked (render_scale codes 0 and 2: 720 and 1080, surfaces.cpp); handheld is the 720 screen's own. At the next
  // start: the HUD's surfaces are made at the display's scale.
  // lp2-nx t57 (the xmow-nx standard): lp2_output_height_docked, the swapchain at once (surfaces.cpp); the HUD keeps
  // banjo_renut_display_height_docked's size. 1440 refused (1080) without the memory (plume resize).
  add(T_OUTPUT_DOCKED, "lp2_output_height_docked", false,
      {C("2560x1440", "1440", "1440"), C("1920x1080", "1080", "1080"), C("1600x900", "900", "900"),
       C("1280x720", "720", "720"), C("1088x612", "612", "612"), C("960x540", "540", "540"),
       C("854x480", "480", "480"), C("640x360", "360", "360")},
      1, Tr(H_OUTPUT_DOCKED));
  // lp2-nx (2026-12-14, menu standard: UPSCALER under OUTPUT): banjo_renut_upscale_filter, read every frame (ui_scale.cpp)
  add(T_UPSCALER, "banjo_renut_upscale_filter", false,
      {C("Off", "4", "4"), C("Bilinear", "0", "0"), C("Bicubic", "1", "1"), C("CAS", "2", "2"), C("FSR1", "3", "3")}, 0,
      Tr(H_UPSCALER));  // lp2-nx t57: OFF (4, nearest) first, as xmow-nx; t101: and the default, the release's
  // lp2-nx (2026-12-14): CAS's sharpness (banjo_renut_upscale_sharpness, read every frame)
  add(T_UPSCALE_SHARP, "banjo_renut_upscale_sharpness", false,
      {C("0%", "0", "0"), C("25%", "25", "25"), C("50%", "50", "50"), C("75%", "75", "75"), C("100%", "100", "100")}, 4,
      Tr(H_UPSCALE_SHARP));  // t101: 100 %, the release's
  add(T_DYN_DOCKED, "banjo_renut_dynamic_resolution_docked", false, on_off(), 0,
      TrDD(H_DYN_DOCKED, lines("banjo_renut_dynamic_docked_low"), lines("banjo_renut_dynamic_docked_high")));
  // lp2-nx (2026-12-10, t88, the user): ONE rumble row (OFF, 25 to 100 %) instead of on/off: input_rumble_strength (sdk
  // input_system.cpp). input_rumble = false reads as OFF (CurrentRaw); a choice here makes input_rumble true again in memory
  // (Apply) and drops the line from the file (Save). The help is the table's "Controller vibration." in every language.
  add(T_RUMBLE, "input_rumble_strength", false,
      {C(kOff, "0", "0"), C("25%", "25", "25"), C("50%", "50", "50"), C("75%", "75", "75"), C("100%", "100", "100")}, 0,  // OFF: the user's setting = the default
      Tr(H_RUMBLE));
  // lp2-nx t103 (2026-12-31, the user: "tira coisa q não tem efeito no port, acredito q msaa e saa não fazem nda"): the
  // SMAA row is out of this port's menu: it runs on no frame here (banjo_renut_smaa_after_ps is empty: no composite
  // shader of LP2 is listed). MSAA stays (the user: "se tem efeito pode deixar"): none, or the game's own 2x.
#ifdef LP2_MENU_AA
  add(T_SMAA, "banjo_renut_smaa", false, on_off(), 1, Tr(H_SMAA));  // lp2-nx t101: OFF, the release's
#endif
  // lp2-nx t66 (2026-12-17, the user: "a heavy motion blur, take it out or reduce it, an option in the menu"):
  // lp2_motion_blur over the game's uMotionBlurFilter (src/cpu/lp2_motion_blur.cpp), read every frame.
  if (rex::cvar::GetFlagInfo("lp2_motion_blur")) {
    Setting x;
    x.label = "MOTION BLUR";
    x.key = "lp2_motion_blur";
    x.restart = false;
    x.choices = {C(kOff, "0", "0"), C("HALF", "1", "1"), C("GAME", "2", "2")};
    x.default_choice = 0;  // OFF
    x.help = "THE GAME'S MOTION BLUR. OFF = NO BLUR. HALF = HALF AS STRONG. GAME = AS THE "
             "ORIGINAL. APPLIES LIVE.";
    s.push_back(std::move(x));
  }
  // lp2-nx t101 (2026-12-30, review audio-ui #1): off, as the release and the base (port 118); 4x was Katamari's.
  constexpr int kMsaaDefault = 0;
  add(T_MSAA, "msaa_level", false, {C(kOff, "1", "1"), C("2x", "2", "2"), C("4x", "4", "4")}, kMsaaDefault,
      Tr(H_MSAA));
  // blur-nx (2026-11-18, the user: "make 4 core mode an option ... on by default and a warning that it is highly
  // reccomended to be left on").
  add(T_FOURCORE, "four_core_mode", true, on_off(), 0, Tr(H_FOURCORE));
  add(T_XBOXLAYOUT, "input_xbox_layout", false, on_off(), 1, Tr(H_XBOXLAYOUT));  // lp2-nx t101: OFF, the release's
  add(T_SIDEWAYS, "input_joycon_sideways", false, on_off(), 0, Tr(H_SIDEWAYS));
  add(T_SIDEWAYS_STICK, "input_joycon_sideways_stick", false, on_off(), 0, Tr(H_SIDEWAYS_STICK));
  // lp2-nx (2026-12-22, a player's request, the user: "the same as LP3's"): gyro aiming (lp2_gyro.cpp), off by default.
  auto row = [&](const char* label, const char* key, std::vector<Choice> choices, int def, std::string help) {
    if (!rex::cvar::GetFlagInfo(key))
      return;
    Setting x;
    x.label = label;
    x.key = key;
    x.choices = std::move(choices);
    x.default_choice = def;
    x.help = std::move(help);
    s.push_back(std::move(x));
  };
  row("GYRO AIMING", "lp2_gyro_aiming", {Q(kOff, "off"), Q("WHILE AIMING", "aim"), Q("ALWAYS", "always")}, 0,
      "TURN THE CONTROLLER (OR THE CONSOLE IN HANDHELD) TO AIM. WHILE AIMING: ONLY WITH THE AIM ZOOM ON. APPLIES LIVE.");
  row("GYRO SENSITIVITY", "lp2_gyro_sensitivity",
      {C("50%", "50", "50"), C("75%", "75", "75"), C("100%", "100", "100"), C("125%", "125", "125"),
       C("150%", "150", "150"), C("200%", "200", "200"), C("300%", "300", "300"), C("400%", "400", "400"),
       C("500%", "500", "500")},
      6, "HOW FAST THE VIEW TURNS FOR THE SAME MOTION. 100% = 120 DEGREES A SECOND MOVES THE STICK FULLY OVER.");
  row("GYRO INVERT HORIZONTAL", "lp2_gyro_invert_x", OnOff(), 1, "TURNING THE CONTROLLER LEFT LOOKS RIGHT. APPLIES LIVE.");
  row("GYRO INVERT VERTICAL", "lp2_gyro_invert_y", OnOff(), 1, "TILTING THE CONTROLLER UP LOOKS DOWN. APPLIES LIVE.");
#ifdef LP2_AREA_TOUR
  row("TEST: AREA TOUR", "lp2_area_tour", {Q(kOff, "off"), Q("ONE JUMP", "one"), Q("TOUR", "tour")}, 0,
      "TEST BUILD ONLY. IN A CAMPAIGN MISSION: ONE JUMP GOES TO THE NEXT AREA, TOUR GOES ON EVERY MINUTE.");
#endif
  // blur-nx (2026-11-18, the user: "add an option to the config please exposed to the user to change the button config
  // combo to open the menu"): input_menu_combo; any other set in the file shows as it is written.
  add(T_MENUBUTTONS, "input_menu_combo", false,
      {Q("(+)+(-)", "PLUS+MINUS"), Q("A+B+X+Y+L+R", "A+B+X+Y+L+R"), Q("L+R+(-)", "L+R+MINUS"), Q("L+R+(+)", "L+R+PLUS"),
       Q("ZL+ZR+(-)", "ZL+ZR+MINUS"), Q(Tr(C_STICKS), "LSTICK+RSTICK")},
      0, TrS(H_MENUBUTTONS, file.c_str()));
  // blur-nx (2026-11-18, the user's requests): the menu's colour and font, both at once.
  add(T_MENUCOLOR, "menu_color", false,
      {Q(Tr(C_GREEN), "Green"), Q(Tr(C_YELLOW), "Yellow"), Q(Tr(C_RED), "Red"), Q(Tr(C_BLUE), "Blue"),
       Q(Tr(C_PURPLE), "Purple"), Q(Tr(C_PINK), "Pink"), Q(Tr(C_ORANGE), "Orange"), Q(Tr(C_WHITE), "White"),
       Q(Tr(C_RAINBOW), "Rainbow")},
      0, Tr(H_MENUCOLOR));
  for (Setting& x : s)  // the render targets are made anew for these: once, when the menu closes
    if (x.key == "banjo_renut_render_height_handheld" || x.key == "banjo_renut_render_height_docked" ||
        x.key == "banjo_renut_dynamic_resolution_handheld" || x.key == "banjo_renut_dynamic_resolution_docked" ||
        x.key == "msaa_level")
      x.apply_on_close = true;
  add(T_MENUFONT, "menu_font", false,
      {Q(Tr(C_SYSTEM), "System"), Q(Tr(C_PIXEL), "Pixel"), Q("Roboto", "Roboto"), Q("Karla", "Karla"),
       Q("Cousine", "Cousine")},
      0, Tr(H_MENUFONT));
  // Port 180 (the user, 2026-11-18): menu_background_opacity, under the colour and the font; Right: more solid.
  {
    std::vector<Choice> opacity;
    for (int p = 0; p <= 100; p += 10)
      opacity.push_back(C(std::to_string(p) + " %", std::to_string(p), std::to_string(p)));
    add(T_MENUOPACITY, "menu_background_opacity", false, std::move(opacity), 8, Tr(H_MENUOPACITY));  // 80 %
  }
  // lp2-nx (2026-11-28): the FPS counter (lp2_overlay.h). English only (no id in game_menu_text.h).
  if (rex::cvar::GetFlagInfo("lp2_show_fps")) {
    Setting x;
    x.label = "FPS counter";
    x.key = "lp2_show_fps";
    x.choices = on_off();  // 0 On, 1 Off
    x.default_choice = 0;  // On: the release's (lp2-nx t101)
    x.help = "Frames per second and the GPU's time per frame in a corner while playing (lp2_overlay_corner in the "
             "config file picks the corner)";
    s.push_back(std::move(x));
  }
  // lp2-nx (2026-11-28, shader notice): the shader compile notice (lp2_overlay.h). English only, as the FPS counter row.
  if (rex::cvar::GetFlagInfo("lp2_shader_notice")) {
    Setting x;
    x.label = "Shader compile notice";
    x.key = "lp2_shader_notice";
    x.choices = on_off();  // 0 On, 1 Off
    x.default_choice = 0;  // On
    x.help = "A line in the corner while the game compiles new shaders (short hitches): press START to pause and let "
             "them finish";
    s.push_back(std::move(x));
  }
  // lp2-nx t103 (2026-12-31): the online notice at the main menu (lp2_online_tip.h). English and Chinese, as the rows around.
  if (rex::cvar::GetFlagInfo("lp2_online_tip")) {
    Setting x;
    x.label = "Online tip at the main menu";
    x.key = "lp2_online_tip";
    x.choices = on_off();  // 0 On, 1 Off
    x.default_choice = 0;  // On
    x.help = "A short notice when the main menu appears, once each time the game is opened: how to choose the gamertag "
             "and the server for the online co-op";
    s.push_back(std::move(x));
  }
  // lp2-nx (2026-12-05, shader hold): holds the game at the frame boundary while an area's new shaders compile.
  if (rex::cvar::GetFlagInfo("lp2_shader_hold")) {
    Setting x;
    x.label = "Shader loading pause";
    x.key = "lp2_shader_hold";
    x.choices = on_off();  // 0 On, 1 Off
    x.default_choice = 0;  // On
    x.help = "Holds the picture while an area's new shaders compile (a longer load, fewer hitches in play)";
    s.push_back(std::move(x));
  }
  // lp2-nx (2026-11-29, t49): the clock rows, in XMOW 0.1.35d's style (labels, value lists, upper-case help; xmow_menu_tabelas.h
  // kGpuOptions / kCpuMhz): FACTORY BOOST = the apm profile (XMOW's OFFICIAL GPU BOOST), GPU BOOST and CPU BOOST = the
  // on-demand ceilings (lp2_clock_impl.h). English only, live, saved like the other rows.
  // lp2-nx (2026-11-29, t50, like XMOW 0.1.35d): the rows of XMOW's menu, in its advanced menu's order (xmow_menu_tabelas.h
  // kGpuOptions: OFFICIAL GPU BOOST, BOOST WITH RAM 1600, CPU BOOST, GPU BOOST), labels, values and help; all live
  // (restart = false: no * and no restart note), saved like the other rows. GPU BOOST keeps the list the user approved.
  if (rex::cvar::GetFlagInfo("lp2_factory_boost")) {
    Setting x;
    x.label = "OFFICIAL GPU BOOST";
    x.key = "lp2_factory_boost";
    x.restart = false;
    x.choices = on_off();  // 0 ON, 1 OFF
    x.default_choice = 0;  // ON
    x.help = "HANDHELD ONLY. ASKS THE SYSTEM FOR ITS OFFICIAL 460 MHZ GPU MODE: MORE SPEED, MORE BATTERY AND HEAT. DOES NOTHING "
             "DOCKED. NO OVERCLOCK. ON BY DEFAULT. APPLIES LIVE.";
    s.push_back(std::move(x));
  }
  if (rex::cvar::GetFlagInfo("lp2_factory_ram1600")) {
    Setting x;
    x.label = "BOOST WITH RAM 1600";
    x.key = "lp2_factory_ram1600";
    x.restart = false;
    x.choices = on_off();  // 0 ON, 1 OFF
    x.default_choice = 0;  // ON
    x.help = "OFFICIAL HANDHELD MODE GPU 460 + RAM 1600 (USED BY COMMERCIAL GAMES). CLEAN AUDIO AT STOCK CPU. APPLIES LIVE.";
    s.push_back(std::move(x));
  }
  if (rex::cvar::GetFlagInfo("lp2_cpu_boost_mhz")) {
    Setting x;
    x.label = "CPU BOOST";
    x.key = "lp2_cpu_boost_mhz";
    x.restart = false;
    x.choices = {C("OFF", "0", "0"), C("UP TO 1224", "1224", "1224"), C("UP TO 1428", "1428", "1428"),
                 C("UP TO 1581", "1581", "1581"), C("UP TO 1785", "1785", "1785")};
    x.default_choice = 2;  // UP TO 1428 (the user's setting = the default, 2026-12-10)
    x.help = "THE CPU GOES UP TO THIS CLOCK WHEN ITS BUSIEST CORE IS AT 90 % LOAD FOR 1 S; EVERY 3 S THE LOAD IS CHECKED AGAIN AND "
             "IT COMES BACK BY ITSELF AS SOON AS THE NORMAL CLOCK WOULD BE ENOUGH (MORE HEAT AND BATTERY ONLY WHILE IT IS NEEDED). OFF = THE PORT NEVER TOUCHES THE CPU CLOCK. IF SYS-CLK OR HORIZONOC "
             "ALREADY SETS A CLOCK FOR THIS GAME, LEAVE IT OFF. APPLIES LIVE.";
    s.push_back(std::move(x));
  }
  if (rex::cvar::GetFlagInfo("lp2_gpu_boost_mhz")) {
    Setting x;
    x.label = "GPU BOOST";
    x.key = "lp2_gpu_boost_mhz";
    x.restart = false;
    x.choices = {C("OFF", "0", "0"), C("UP TO 614", "614", "614"), C("UP TO 768", "768", "768")};
    x.default_choice = 1;  // UP TO 614
    x.help = "THE GPU GOES UP TO THIS CLOCK FROM THE ONE IT HAS (THE OFFICIAL GPU BOOST'S 460, STOCK OR A CLOCK TOOL'S) WHEN ITS "
             "LOAD IS 99 % FOR 1 S; EVERY 3 S THE LOAD IS CHECKED AGAIN AND IT COMES BACK BY ITSELF AS SOON AS THE NORMAL CLOCK "
             "WOULD BE ENOUGH. 614 BY DEFAULT IN HANDHELD; 768 IS "
             "THE DOCKED CLOCK. DOCKED IT ONLY ACTS ABOVE THE DOCKED CLOCK. OFF = THE PORT KEEPS THE GPU WHERE IT IS. APPLIES "
             "LIVE.";
    s.push_back(std::move(x));
  }
  // lp2-nx (2026-11-29, the user's request): the shader-compile boost (banjo_deko3d_compile_wait_boost, read live by deko3d)
  // next to the clock rows.
  if (rex::cvar::GetFlagInfo("banjo_deko3d_compile_wait_boost")) {
    Setting x;
    x.label = "LOAD BOOST";
    x.key = "banjo_deko3d_compile_wait_boost";
    x.restart = false;
    x.choices = on_off();  // 0 ON, 1 OFF
    x.default_choice = 0;  // ON (lp2-nx t69: whole holds, the CPU BOOST no longer fights it; 2026-12-01 to t68: OFF)
    x.help = "WHILE THE GAME STOPS FOR NEW SHADERS (THE SHADER SCREEN AND SHORT HITCHES) THE SYSTEM'S FAST LOAD MODE PUTS THE "
             "CPU AT 1785 MHZ AND THE GPU AT 76.8 MHZ, ONLY UNTIL THE SHADERS ARE READY. CPU BOOST WAITS MEANWHILE. OFF = THE "
             "CLOCKS STAY AS THEY ARE. APPLIES LIVE.";
    s.push_back(std::move(x));
  }
  if (g_game_rows)  // banjo-nx (2026-11-19): the game's own rows (game_menu.h)
    g_game_rows(s, g_lang, file);
  // lp2-nx t58 (2026-12-14): the dead Akrid test (English only, diagnostic; not kept in the file).
#ifdef LP2_DIAG_MENU  // lp2-nx t103 (2026-12-31): a diagnostic, not in a release's menu
  if (rex::cvar::GetFlagInfo("lp2_diag_akrid_burn")) {
    Setting x;
    x.label = "AKRID BURN TEST";
    x.key = "lp2_diag_akrid_burn";
    x.choices = {C(kOff, "0", "0"), C("ALL BURNT", "1", "1"), C("NONE BURNT", "2", "2"),
                 C("NONE, JUNGLE ONLY", "3", "3"), C("NONE, NO DISCARD", "4", "4"), C("NO REFLECTION", "5", "5"),
                 C("NO SUN", "6", "6"), C("NO GLOW MAP", "7", "7")};
    x.default_choice = 3;  // lp2-nx t101 (2026-12-30): as published in v1.2.2 (the cvar's default, draw.cpp)
    x.always_in_file = false;
    x.help = "DIAGNOSTIC FOR THE DEAD AKRIDS. NONE BURNT: NO BURN EFFECT IN ANY OF THE GAME'S SHADERS. JUNGLE ONLY: AS IN "
             "V1.2.2. THE LAST FOUR ACT ON THE JUNGLE AKRID ONLY. LOOK AT A DEAD AKRID WITH EACH, THEN SET IT BACK TO "
             "NONE, JUNGLE ONLY (THE DEFAULT). LIVE.";
    s.push_back(std::move(x));
  }
#endif
  // lp2-nx t60 (2026-12-15): the CPU profile (stack sampling) live, for the localized copies; not kept in the file.
  if (rex::cvar::GetFlagInfo("switch_profile_stacks")) {
    Setting x;
    x.label = "CPU PROFILE";
    x.key = "switch_profile_stacks";
    x.restart = false;
    x.choices = on_off();  // 0 ON, 1 OFF
    x.default_choice = 1;
    x.always_in_file = false;
    x.help = "DIAGNOSTIC: RECORDS WHERE THE CPU SPENDS ITS TIME (A LITTLE SLOWER WHILE ON). TURN IT ON IN A HEAVY PART, "
             "PLAY 3-5 MINUTES, THEN SET IT BACK TO OFF. LIVE.";
    s.push_back(std::move(x));
  }
  // lp2-nx (2026-12-16): Renut's GPU profile live (renut_gpu_profile is read at every frame): where the GPU's time goes,
  // a report in the log every 10 s; not kept in the file.
  if (rex::cvar::GetFlagInfo("renut_gpu_profile")) {
    Setting x;
    x.label = "GPU PROFILE";
    x.key = "renut_gpu_profile";
    x.restart = false;
    x.choices = {C(kOn, "10", "10"), C(kOff, "0", "0")};
    x.default_choice = 1;
    x.always_in_file = false;
    x.help = "DIAGNOSTIC: RECORDS WHERE THE GPU SPENDS ITS TIME (A LITTLE SLOWER WHILE ON). TURN IT ON IN A HEAVY PART, "
             "PLAY 2-3 MINUTES, THEN SET IT BACK TO OFF. LIVE.";
    s.push_back(std::move(x));
  }
  // lp2-nx (2026-12-16): with GPU PROFILE, the split by pixel shader and the pixels each part shaded (gpu_profile.cpp
  // re-reads it each frame); not kept in the file.
  if (rex::cvar::GetFlagInfo("banjo_renut_diag_gpu_shaders")) {
    Setting x;
    x.label = "GPU PROFILE DETAIL";
    x.key = "banjo_renut_diag_gpu_shaders";
    x.restart = false;
    x.choices = on_off();  // 0 ON, 1 OFF
    x.default_choice = 1;
    x.always_in_file = false;
    x.help = "DIAGNOSTIC, WITH GPU PROFILE ON: SPLITS THE GPU TIME BY SHADER AND COUNTS THE PIXELS DRAWN (SLOWER WHILE ON). "
             "TURN BOTH ON IN A HEAVY PART, PLAY 2-3 MINUTES, THEN SET BOTH BACK TO OFF. LIVE.";
    s.push_back(std::move(x));
  }
  // lp2-nx t96 (2026-12-28): the log of a bug report without editing lp2.toml. The file is open at "warn" too.
  if (rex::cvar::GetFlagInfo("log_level")) {
    Setting x;
    x.label = "DIAGNOSTIC LOG";
    x.key = "log_level";
    x.choices = {Q(kOff, "warn"), Q(kOn, "info")};
    x.default_choice = 0;
    x.help = "FOR BUG REPORTS: TURN IT ON, REPEAT THE PROBLEM, CLOSE THE GAME AND SEND THE NEWEST FILE OF THE LOGS FOLDER "
             "(IT HAS YOUR GAMERTAG AND CONSOLE IDS: SEND IT IN PRIVATE). THEN SET IT BACK TO OFF. LIVE.";
    s.push_back(std::move(x));
  }
  // lp2-nx (2026-12-24): the update at the start (lp2_update.cpp). English only, as the rows around.
  if (rex::cvar::GetFlagInfo("lp2_update_check")) {
    Setting x;
    x.label = "AUTO UPDATE";
    x.key = "lp2_update_check";
    x.restart = true;
    x.choices = on_off();  // 0 On, 1 Off
    x.default_choice = 0;  // On
    x.help = "WITH INTERNET, THE GAME LOOKS FOR A NEWER VERSION OF THE PORT WHEN IT OPENS, INSTALLS IT AND OPENS IT. THE OLD ONE "
             "STAYS AS LP2-NX.NRO.PREVIOUS.";
    s.push_back(std::move(x));
  }
  // lp2-nx (2026-12-06, as LP3): the restore rows, last (English only, as the clock rows).
  for (int factory = 0; factory < 2; ++factory) {
    Setting x;
    x.label = factory ? "FACTORY SETTINGS" : "RESTORE DEFAULTS";
    x.key = factory ? kFactoryKey : kRestoreKey;
    x.choices = {C("PRESS A", "", "")};
    x.help = factory ? "PUTS EVERY SETTING OF THE MENU AND THE CONTROLS BACK TO THE PORT'S ORIGINAL VALUES (NOT YOUR DEFAULTS). "
                       "PRESS A TWICE. SAVED WHEN THE MENU CLOSES; * ROWS APPLY AFTER A RESTART."
                     : "PUTS EVERY SETTING OF THE MENU AND THE CONTROLS BACK TO THE DEFAULTS (LP2_PADRAO.TOML BESIDE LP2.TOML). "
                       "PRESS A TWICE. SAVED WHEN THE MENU CLOSES; * ROWS APPLY AFTER A RESTART.";
    s.push_back(std::move(x));
  }
  ZhApply(s);
  return s;
}

struct XboxButton {
  const char* label;      // as it is (A, LB, ...), or
  int label_id;           // the table's (-1: none)
  const char* suffix;     // input_pN_<suffix>
  const char* by_letter;  // the default Switch button (as the file names it), by letter / by position
  const char* by_position;
};
const XboxButton kXboxButtons[] = {
    {"A", -1, "a", "A", "B"},
    {"B", -1, "b", "B", "A"},
    {"X", -1, "x", "X", "Y"},
    {"Y", -1, "y", "Y", "X"},
    {"LB", -1, "lb", "L", "L"},
    {"RB", -1, "rb", "R", "R"},
    {"LT", -1, "lt", "ZL", "ZL"},
    {"RT", -1, "rt", "ZR", "ZR"},
    {nullptr, X_START, "start", "PLUS", "PLUS"},
    {nullptr, X_BACK, "back", "MINUS", "MINUS"},
    {nullptr, X_LS, "ls", "LSTICK", "LSTICK"},
    {nullptr, X_RS, "rs", "RSTICK", "RSTICK"},
    {nullptr, C_DPAD_UP, "up", "UP", "UP"},
    {nullptr, C_DPAD_DOWN, "down", "DOWN", "DOWN"},
    {nullptr, C_DPAD_LEFT, "left", "LEFT", "LEFT"},
    {nullptr, C_DPAD_RIGHT, "right", "RIGHT", "RIGHT"},
};
constexpr const char* kResetKey = "#reset";

const char* XboxButtonName(const XboxButton& b) { return b.label ? b.label : Tr(b.label_id); }

std::vector<Setting> MakeControls(int player) {
  std::vector<Choice> buttons = {Q(Tr(C_DEFAULT), "")};
  for (const char* raw : {"A", "B", "X", "Y", "L", "R", "ZL", "ZR", "PLUS", "MINUS", "LSTICK", "RSTICK", "UP", "DOWN",
                          "LEFT", "RIGHT", "SL", "SR", "NONE"})
    buttons.push_back(Q(ButtonName(raw), raw));
  std::vector<Setting> s;
  for (const XboxButton& b : kXboxButtons) {
    Setting x;
    x.label = std::string("Xbox ") + XboxButtonName(b);
    x.key = "input_p" + std::to_string(player + 1) + "_" + b.suffix;
    x.restart = false;
    x.always_in_file = false;
    x.choices = buttons;
    x.default_choice = 0;
    x.help = TrSD(H_CONTROL, XboxButtonName(b), player + 1);
    s.push_back(std::move(x));
  }
  Setting reset;
  reset.label = Tr(R_RESET);
  reset.key = kResetKey;
  reset.choices = {C(Tr(R_PRESS), "", "")};
  reset.help = TrD(H_RESET, player + 1);
  s.push_back(std::move(reset));
  return s;
}

int FindChoice(const Setting& s, const std::string& raw) {
  for (size_t i = 0; i < s.choices.size(); ++i)
    if (rex::string::compare_case(s.choices[i].raw.c_str(), raw.c_str()) == 0)
      return int(i);
  return -1;
}

std::string CurrentRaw(const Setting& s) {
  if (s.key == "frame_cap") {
    const int fps = BlurFrameCapNow();
    return fps <= 0 ? "Off" : std::to_string(fps);
  }
  // lp2-nx (2026-12-10, t88): input_rumble = false (an old config) reads as OFF of the strength row.
  if (s.key == "input_rumble_strength" && rex::cvar::GetFlagByName("input_rumble") == "false")
    return "0";
  // lp2-nx (2026-12-16): a double ("10.000000" or so): ON when above zero.
  if (s.key == "renut_gpu_profile")
    return std::atof(rex::cvar::GetFlagByName(s.key).c_str()) > 0.0 ? "10" : "0";
  return rex::cvar::GetFlagByName(s.key);
}

const ImGuiKey kGamepadKeys[] = {
    ImGuiKey_GamepadFaceDown, ImGuiKey_GamepadFaceRight, ImGuiKey_GamepadFaceUp,   ImGuiKey_GamepadFaceLeft,
    ImGuiKey_GamepadDpadUp,   ImGuiKey_GamepadDpadDown,  ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadDpadRight,
    ImGuiKey_GamepadL1,       ImGuiKey_GamepadR1,        ImGuiKey_GamepadL2,       ImGuiKey_GamepadR2,
    ImGuiKey_GamepadStart,    ImGuiKey_GamepadBack,      ImGuiKey_GamepadL3,       ImGuiKey_GamepadR3,
    ImGuiKey_Escape,          ImGuiKey_F8,               ImGuiKey_Enter,
};

bool Pressed(ImGuiKey a, ImGuiKey b = ImGuiKey_None, ImGuiKey c = ImGuiKey_None, bool repeat = true) {
  return ImGui::IsKeyPressed(a, repeat) || (b != ImGuiKey_None && ImGui::IsKeyPressed(b, repeat)) ||
         (c != ImGuiKey_None && ImGui::IsKeyPressed(c, repeat));
}

// lp2-nx (2026-12-10, like LP3 t88, the user): Lost Planet 2 has 2-player split-screen co-op, so the P1 and P2 tabs are shown. Set this to
// the number of local players the game supports; more tabs only when the game needs them. The enum keeps all four tabs
// (and controls_[4], the p2-p4 keys of the file): the tab indices 2..5 are kP1..kP4, those from 2 + kLocalPlayers are hidden.
constexpr int kLocalPlayers = 2;
bool TabHidden(int i) { return i >= 2 + kLocalPlayers && i <= 5; }

// The tabs' names in the menu's language (DrawTabs).
std::string TabName(int i) {
  if (i == 0) return Tr(T_TAB_SETTINGS);
  if (i == 1) return Tr(T_TAB_ACHIEVEMENTS);
  if (i == 6) return MenuIsZh() ? kMenuZhTabProfile : "Profile";  // lp2-nx t52: kProfile (as LP3 t73); t101: Chinese too
  return TrD(T_TAB_CONTROLS, i - 1);
}

}  // namespace

void RecoverConfigFile(const std::filesystem::path& path) {
  const std::filesystem::path temporary = Beside(path, kSaveTmp), old = Beside(path, kSaveOld);
  std::error_code ec;
  const std::filesystem::file_type type = std::filesystem::status(path, ec).type();
  if (type != std::filesystem::file_type::not_found) {
    if (type != std::filesystem::file_type::regular)
      return;  // the card did not answer: touch nothing
    std::filesystem::remove(temporary, ec);
    std::filesystem::remove(old, ec);
    return;
  }
  bool recovered = false;
  // The save cut short, else the file it replaced. lp2-nx t101 (2026-12-30, diff review a B2): else that file as it is, even
  // with an error in it: it is the player's own, only renamed, and can be repaired (the start screen names the line).
  for (int pass = 0; pass < 3 && !recovered; ++pass) {
    const std::filesystem::path& from = pass == 0 ? temporary : old;
    if (pass < 2) {
      if (!WholeConfigFile(from))
        continue;
    } else {
      std::error_code size_ec;
      const auto size = std::filesystem::file_size(from, size_ec);
      if (size_ec || size == 0)
        continue;
    }
    ec.clear();
    std::filesystem::rename(from, path, ec);
    g_config_recovered = path.string() + " was missing, " + (ec ? "NOT recovered from " : "recovered from ") + from.string();
    std::fprintf(stderr, "%s\n", g_config_recovered.c_str());
    recovered = !ec;
  }
  if (recovered) {
    std::filesystem::remove(temporary, ec);
    std::filesystem::remove(old, ec);
  }
}

const char* GameMenuText(int id) { return Tr(id); }  // banjo-nx (2026-11-19): game_menu.h
std::vector<GameMenuDialog::Setting> GameMenuSettingsRows(int language_row, const std::string& file) {
  const int saved = g_lang;
  g_lang = language_row >= 0 && language_row < kMenuLanguages ? language_row : 0;
  std::vector<GameMenuDialog::Setting> rows = MakeSettings(file);
  g_lang = saved;
  return rows;
}
std::string GameMenuCurrentRaw(const GameMenuDialog::Setting& s) { return CurrentRaw(s); }

// ---- Fonts ----------------------------------------------------------------------------------------------------------

int g_tip_row = 0;  // lp2-nx t103: lp2::tip::kTexts' row the fonts were made for (AddGameMenuFonts)

// lp2-nx t103 (2026-12-31, the user: a notice about the online mode at the main menu): a panel at the top right, in the
// menu's colours and smaller font, three paragraphs. No window and no input: the foreground draw list. UI thread, inside
// a frame (lp2_overlay.h's OnDraw).
void DrawOnlineTip(ImGuiIO& io, float alpha) {
  PickTextFont(io);
  if (!g_text_font || alpha <= 0.0f)
    return;
  const lp2::tip::Text& t = lp2::tip::kTexts[g_tip_row];
  const float w = io.DisplaySize.x * 0.46f, pad = g_text_size * 0.75f, gap = g_text_size * 0.45f, wrap = w - 2.0f * pad;
  const ImVec2 s0 = TextSize(t.title, wrap), s1 = TextSize(t.line1, wrap), s2 = TextSize(t.line2, wrap);
  const float h = pad * 2.0f + s0.y + gap + s1.y + gap + s2.y;
  const ImVec2 a(io.DisplaySize.x * 0.97f - w, io.DisplaySize.y * 0.17f), b(a.x + w, a.y + h);
  ImDrawList* dl = ImGui::GetForegroundDrawList();
  const float round = g_text_size * 0.35f;
  dl->AddRectFilled(a, b, U32(kBlack, 0.92f * alpha), round);
  dl->AddRect(a, b, U32(kAccent, alpha), round, 0, std::max(1.0f, io.DisplaySize.y / 720.0f * 1.5f));
  float y = a.y + pad;
  dl->AddText(g_text_font, g_text_size, ImVec2(a.x + pad, y), U32(kAccent, alpha), t.title, nullptr, wrap);
  y += s0.y + gap;
  dl->AddText(g_text_font, g_text_size, ImVec2(a.x + pad, y), U32(kText, alpha), t.line1, nullptr, wrap);
  y += s1.y + gap;
  dl->AddText(g_text_font, g_text_size, ImVec2(a.x + pad, y), U32(kText, alpha), t.line2, nullptr, wrap);
}

void AddGameMenuFonts(ImFontAtlas* atlas) {
  if (!atlas)
    return;
  // blur-nx (2026-11-18, the user: "add a couple font options as well for the UI including the debug pixelly font but
  // keep the current as default"): menu_font, baked at start (the Switch's drawer has a fixed atlas). The others are
  // Dear ImGui's own (misc/fonts: game_menu_fonts.h, made by CMake), kept in the NRO.
  // The glyphs: Latin (with Latin Extended-A), Cyrillic, punctuation and the CJK forms the texts use; every character
  // of the menu's texts in its language at start (the language key, "System" the console's) and the languages' own
  // names; Japanese and Chinese: their common characters too (the game's achievements in them).
  static ImVector<ImWchar> s_ranges;
  {
    static const ImWchar kBase[] = {0x0020, 0x017F, 0x0400, 0x045F, 0x2010, 0x2027, 0x2190, 0x2193, 0x25B2, 0x25C0,
                                    0x3000, 0x303F, 0xFF01, 0xFF5E, 0};
    ImFontGlyphRangesBuilder builder;
    builder.AddRanges(kBase);
    const int lang = RowOfXLanguage(rex::system::EffectiveLanguage());
    for (int i = 0; i < kMenuTextCount; ++i)
      if (kMenuTextTable[lang][i])
        builder.AddText(kMenuTextTable[lang][i]);
    for (const char* n : kMenuLanguageNames)
      builder.AddText(n);
    {  // lp2-nx t103 (2026-12-31): the online notice's characters, in this row (lp2_online_tip.h)
      g_tip_row = lang >= 0 && lang < lp2::tip::kRows ? lang : 0;
      const lp2::tip::Text& tip = lp2::tip::kTexts[g_tip_row];
      builder.AddText(tip.title);
      builder.AddText(tip.line1);
      builder.AddText(tip.line2);
    }
    if (lang == 8)
      builder.AddRanges(atlas->GetGlyphRangesJapanese());
    // lp2-nx t100 (2026-12-30): Chinese, only the characters the menu's own texts use (the table's row above and
    // game_menu_zh.h), not the 2500 common ones: the game's achievements have no Chinese, and that set made an atlas
    // of thousands of glyphs twice (a player's photo of the menu: every letter a block).
    if (lang == 10 || lang == 11) {
      for (const MenuZhRow& z : kMenuZhRows) {
        builder.AddText(z.zh_label);
        if (z.zh_help)
          builder.AddText(z.zh_help);
      }
      for (const char* text : kMenuZhTexts)  // lp2-nx t101
        builder.AddText(text);
      builder.AddText("Chinese 中文");
    }
    s_ranges.clear();
    builder.BuildRanges(&s_ranges);
    g_cjk_sizes_once = lang >= 8;
  }
  const ImWchar* kRanges = s_ranges.Data;
  const std::string& name = REXCVAR_GET(menu_font);
  auto is = [&](const char* n) { return rex::string::compare_case(name.c_str(), n) == 0; };
  ImFontConfig config;
  config.FontDataOwnedByAtlas = false;  // static data, or the system's shared memory
  config.OversampleH = 2;
  config.OversampleV = 1;
  const void* data = nullptr;
  int size = 0;
  float sizes[4] = {22.0f, 33.0f, 18.0f, 27.0f};  // the rows' and the smaller text's, for 720 and 1080 lines
  if (is("Pixel")) {
    // ProggyTiny (10 px) at 2x and 3x, whole pixels (the debug overlay's font).
    data = kMenuFontProggyTiny;
    size = int(sizeof(kMenuFontProggyTiny));
    config.OversampleH = 1;
    config.PixelSnapH = true;
    sizes[0] = 20.0f, sizes[1] = 30.0f, sizes[2] = 20.0f, sizes[3] = 30.0f;
  } else if (is("Roboto")) {
    data = kMenuFontRoboto, size = int(sizeof(kMenuFontRoboto));
  } else if (is("Karla")) {
    data = kMenuFontKarla, size = int(sizeof(kMenuFontKarla));
  } else if (is("Cousine")) {
    data = kMenuFontCousine, size = int(sizeof(kMenuFontCousine));
    sizes[0] = 20.0f, sizes[1] = 30.0f, sizes[2] = 17.0f, sizes[3] = 25.0f;
  }
#if REX_PLATFORM_SWITCH
  plInitialize(0 /* PlServiceType_User */);  // for the shared fonts (System, and the merged ones)
  if (!data) {  // System (the default): the console's shared font
    BlurPlFontData font{};
    if (plGetSharedFontByType(&font, 0 /* PlSharedFontType_Standard */) == 0 && font.address && font.size) {
      data = font.address;
      size = int(font.size);
    }
  }
#endif
  if (!data) {  // no system font (the PC): Roboto
    data = kMenuFontRoboto;
    size = int(sizeof(kMenuFontRoboto));
  }
  void* bytes = const_cast<void*>(data);
  g_size_main[0] = sizes[0], g_size_main[1] = sizes[1], g_size_text[0] = sizes[2], g_size_text[1] = sizes[3];
  // The console's fonts merged in for the glyphs the chosen one lacks (Cyrillic, CJK, the languages' own names): the
  // standard (Latin, Cyrillic, Japanese), Korean, and the two Chinese ones.
  auto add = [&](float px) {
    ImFont* f = atlas->AddFontFromMemoryTTF(bytes, size, px, &config, kRanges);
#if REX_PLATFORM_SWITCH
    for (int type : {0 /* Standard */, 4 /* KO */, 1 /* ChineseSimplified */, 3 /* ChineseTraditional */}) {
      BlurPlFontData shared{};
      if (plGetSharedFontByType(&shared, type) != 0 || !shared.address || !shared.size || shared.address == data)
        continue;
      ImFontConfig merge = config;
      merge.MergeMode = true;
      merge.FontDataOwnedByAtlas = false;
      merge.PixelSnapH = false;
      merge.OversampleH = 2;
      atlas->AddFontFromMemoryTTF(shared.address, int(shared.size), px, &merge, kRanges);
    }
#endif
    return f;
  };
  // Japanese and Chinese (thousands of characters) at the 720-line sizes only; a 1080-line display scales them.
  g_font_small = add(sizes[0]);
  g_font_small_text = add(sizes[2]);
  g_font_large = g_cjk_sizes_once ? g_font_small : add(sizes[1]);
  g_font_large_text = g_cjk_sizes_once ? g_font_small_text : add(sizes[3]);
}

// ---- The dialog -----------------------------------------------------------------------------------------------------

GameMenuDialog::GameMenuDialog(rex::ui::ImGuiDrawer* drawer, std::filesystem::path config_path,
                               std::function<rex::Runtime*()> runtime,
                               std::function<rex::ui::ImmediateDrawer*()> immediate_drawer)
    : rex::ui::ImGuiDialog(drawer),
      config_path_(std::move(config_path)),
      runtime_(std::move(runtime)),
      immediate_drawer_(std::move(immediate_drawer)) {
  rex::ui::RegisterBind("bind_game_menu", "F8", "Open or close the game menu (+ and - together on the Switch)",
                        [this] { Toggle(); });
  if (!g_config_recovered.empty())  // lp2-nx t101 (review audio-ui #4)
    REXLOG_WARN("game menu: {}", g_config_recovered);
}

GameMenuDialog::~GameMenuDialog() {
  rex::ui::UnregisterBind("bind_game_menu");
  if (state_ != State::kClosed)
    rex::ui::SetGameInputBlocked(false);
}

void GameMenuDialog::Toggle() {
  if (state_ == State::kClosed)
    Open();
  else if (state_ == State::kOpening || state_ == State::kOpen)
    BeginClose();
}

void GameMenuDialog::Open() {
  // The menu's language: the game's (the language key's choice, "System" the console's), as the game shows it: its own
  // data's language for that one (English when the game lacks it). The rows take it at their first open, and again
  // when it differs (the game's data may load after a first open).
  const int lang = UiLanguage();
  if (!loaded_ || lang != g_lang) {
    g_lang = lang;
    if (loaded_)
      Relabel();
  }
  LoadValues();
  g_restore_confirm = g_restore_done = nullptr;  // lp2-nx (2026-12-06, as LP3): a pending restore is cancelled
  rex::ui::SetGameInputBlocked(true);
  state_ = State::kOpening;
  ach_card_ = false;  // lp2-nx (2026-12-10, t88): opens on the list
  server_list_ = false;
  scroll_to_row_ = true;
  REXLOG_INFO("game menu: open");
}

void GameMenuDialog::BeginClose() {
  // The heavy live settings (the resolutions, MSAA) take their last choice now, once.
  for (Setting& s : settings_)
    if (s.apply_on_close && s.dirty)
      Apply(s);
  Save();
  state_ = State::kClosing;
  REXLOG_INFO("game menu: closed");
}

int GameMenuDialog::UiLanguage() const {
  uint32_t lang = rex::system::EffectiveLanguage();
  // lp2-nx t100 (2026-12-30): Chinese stays Chinese. The game's own data has no Chinese (the Chinese pack replaces its
  // files), so the check below gave English: an English menu drawn with the Chinese font set (a player's photo: every
  // letter a block). 8 Traditional, 10 Simplified.
  if (lang == 8 || lang == 10)
    return RowOfXLanguage(lang);
  rex::Runtime* runtime = runtime_ ? runtime_() : nullptr;
  if (runtime && runtime->kernel_state()) {
    const auto db = runtime->kernel_state()->title_xdbf();
    if (db.is_valid())
      lang = uint32_t(db.GetExistingLanguage(static_cast<rex::system::XLanguage>(lang)));
  }
  return RowOfXLanguage(lang);
}

void GameMenuDialog::Relabel() {
  auto copy = [](std::vector<Setting>& to, const std::vector<Setting>& from) {
    for (size_t i = 0; i < to.size() && i < from.size(); ++i) {
      to[i].label = from[i].label;
      to[i].help = from[i].help;
      for (size_t j = 0; j < to[i].choices.size() && j < from[i].choices.size(); ++j)
        to[i].choices[j].label = from[i].choices[j].label;
    }
  };
  copy(settings_, MakeSettings(config_path_.filename().string()));
  for (int p = 0; p < 4; ++p)
    copy(controls_[p], MakeControls(p));
}

void GameMenuDialog::LoadValues() {
  if (!loaded_) {
    settings_ = MakeSettings(config_path_.filename().string());
    profile_ = MakeProfile();
    for (int p = 0; p < 4; ++p)
      controls_[p] = MakeControls(p);
  }
  auto load = [&](Setting& s) {
    if (IsAction(s))
      return;
    // A * setting keeps what was chosen for the next start; the others show what the game runs with now.
    if (loaded_ && (s.restart || s.dirty))
      return;
    const std::string raw = CurrentRaw(s);
    if (IsTextKey(s.key))
      s.choices = {Q(raw, raw)};  // lp3-nx t73: the row's one choice is the tag (t84: or the server)
    s.value = FindChoice(s, raw);
    if (s.value < 0)
      s.custom = raw;
    if (!loaded_)
      s.running = s.value;
  };
  for (Setting& s : settings_)
    load(s);
  for (Setting& s : profile_)
    load(s);
  for (auto& player : controls_)
    for (Setting& s : player)
      load(s);
  loaded_ = true;
}

void GameMenuDialog::Change(Setting& s, int step) {
  if (s.key == kRestoreKey || s.key == kFactoryKey) {  // lp2-nx (2026-12-06, as LP3)
    if (g_restore_confirm != &s) {  // the first A: the second one runs it
      g_restore_confirm = &s;
      g_restore_done = nullptr;
      return;
    }
    g_restore_confirm = nullptr;
    const bool factory = s.key == kFactoryKey;
    const std::map<std::string, std::string> padrao =
        factory ? std::map<std::string, std::string>{} : ReadPadrao(config_path_.parent_path() / "lp2_padrao.toml");
    int changed = 0, from_padrao = 0;
    auto restore = [&](Setting& b) {
      if (IsAction(b))
        return;
      int target = b.default_choice;  // the controls: their Default row
      if (b.key.rfind("input_p", 0) != 0) {
        // lp2-nx t101 (2026-12-30, review audio-ui #1): else default_choice, the release's value (was the C++ default).
        if (const auto from_file = padrao.find(b.key); from_file != padrao.end()) {
          target = FindChoice(b, from_file->second);
          if (target < 0) {
            REXLOG_WARN("game menu: restore {}: \"{}\" is none of the row's values, left as it is", b.key,
                        from_file->second);
            return;
          }
          ++from_padrao;
        }
      }
      if (b.value == target)
        return;
      b.value = target;
      b.dirty = true;
      ++changed;
      if (!b.apply_on_close)
        Apply(b);
    };
    for (Setting& b : settings_)
      restore(b);
    for (auto& player : controls_)
      for (Setting& b : player)
        restore(b);
    g_restore_done = &s;
    REXLOG_INFO("game menu: {}: {} setting(s) changed ({} row(s) from lp2_padrao.toml)",
                factory ? "factory settings" : "restore defaults", changed, from_padrao);
    return;
  }
  g_restore_confirm = g_restore_done = nullptr;
  if (s.key == kRelayKey) {  // lp2-nx t93: the server screen
    server_sel_ = s.value - 1;  // OFF, or an address of the file's own that is not in the list: the first row
    if (server_sel_ < 0)
      server_sel_ = -1;
    server_list_ = true;
    scroll_to_row_ = true;
    rex::kernel::xam::netplay::RelayScan();
    return;
  }
  if (s.key == kXuidKey)
    return;  // lp3-nx t73: shown only
  if (s.key == kGamertagKey) {  // lp3-nx t73: the keyboard (blocks this frame until it closes)
    if (step == 0)  // A, or a touch anywhere on the row's value (its arrows too): the keyboard
      return;
    const std::string old = s.choices.empty() ? std::string("User") : s.choices[0].raw;
    std::u16string out;
    const auto r = rex::kernel::xam::ShowSwitchKeyboard(
        u"Gamertag", u"1-15 characters: a letter first, then letters, digits and single spaces",
        std::u16string(old.begin(), old.end()), 0, 15, out);
    if (r != rex::kernel::xam::SwitchKeyboardResult::kAccepted)
      return;
    std::string tag;
    for (char16_t c : out)
      tag.push_back(c < 0x80 ? char(c) : '?');
    if (!GamertagValid(tag)) {
      g_gamertag_refused = tag.empty() ? std::string("(EMPTY)") : tag;
      REXLOG_WARN("game menu: gamertag \"{}\" refused (Xenia's rule)", tag);
      return;
    }
    g_gamertag_refused.clear();
    if (tag == old)
      return;
    s.choices = {Q(tag, tag)};
    s.value = 0;
    s.dirty = true;
    rex::cvar::SetFlagByName(s.key, tag);
    rex::kernel::xam::netplay::ApplyGamertag(tag);
    REXLOG_INFO("game menu: gamertag changed");
    return;
  }
  if (s.key == kServerKey) {  // lp3-nx t84: the server address on the keyboard, as the gamertag
    if (step == 0)
      return;
    const std::string old = s.choices.empty() ? std::string() : s.choices[0].raw;
    std::u16string out;
    const auto r = rex::kernel::xam::ShowSwitchKeyboard(
        u"Server", u"Room server address, e.g. https://xenia-netplay-2a0298c0e3f4.herokuapp.com/",
        std::u16string(old.begin(), old.end()), 0, 120, out);
    if (r != rex::kernel::xam::SwitchKeyboardResult::kAccepted)
      return;
    std::string addr;
    for (char16_t c : out)
      if (c > 0x20 && c < 0x7F && c != '"' && c != '\\')
        addr.push_back(char(c));  // no spaces, quotes or backslashes: the toml line stays valid
    if (addr.empty() || addr == old)
      return;
    s.choices = {Q(addr, addr)};
    s.value = 0;
    s.running = -1;
    s.dirty = true;
    REXLOG_INFO("game menu: online server \"{}\" (from the next start)", addr);
    return;
  }
  if (s.key == kResetKey) {
    for (auto& player : controls_)
      if (&player.back() == &s)
        for (Setting& b : player)
          if (b.key != kResetKey && b.value != b.default_choice) {
            b.value = b.default_choice;
            b.dirty = true;
            Apply(b);
          }
    return;
  }
  const int n = int(s.choices.size());
  if (n == 0)
    return;
  s.value = s.value < 0 ? (step > 0 ? 0 : n - 1) : (s.value + step % n + n) % n;
  s.dirty = true;
  if (!s.apply_on_close)
    Apply(s);
}

void GameMenuDialog::Apply(Setting& s) {
  if (s.restart || s.value < 0)
    return;  // read at start: written for the next one
  const Choice& c = s.choices[size_t(s.value)];
  if (s.key == "frame_cap") {
    BlurSetFrameCapLive(c.raw == "Off" ? 0 : std::atoi(c.raw.c_str()));
    return;
  }
  if (s.key == "menu_font") {  // the atlas made again before the next frame, with this font
    rex::cvar::SetFlagByName(s.key, c.raw);
    imgui_drawer()->RequestFontRebuild();
    return;
  }
  if (s.key == "input_menu_combo") {  // the driver's own copy (the key's string is read at start only), and the key
    rex::cvar::SetFlagByName(s.key, c.raw);  // (the row reads it back at the next opening: the first test showed the old)
#if REX_PLATFORM_SWITCH
    rex::input::nx::SetGameMenuCombo(c.raw);
#endif
    return;
  }
  if (s.key == "input_rumble_strength")  // lp2-nx (2026-12-10, t88): the strength carries the state now (0 = off)
    rex::cvar::SetFlagByName("input_rumble", "true");
  if (!rex::cvar::SetFlagByName(s.key, c.raw))
    REXLOG_WARN("game menu: {} = {} not taken", s.key, c.raw);
#if REX_PLATFORM_SWITCH
  if (s.key == "switch_profile_stacks")  // lp2-nx t61: the sampler reads this flag, not the cvar (no registry lock)
    RexSwitchPerfSetStacks(c.raw == "true");
  if (s.key == "log_level")  // lp2-nx t101 (review audio-ui #9): the 10 s reports start and stop with the log, live
    RexSwitchPerfSetReports(c.raw == "info");
#endif
#if REX_PLATFORM_SWITCH
  if (s.key.rfind("input_p", 0) == 0)
    rex::input::nx::RebuildButtonMaps();
#endif
}

void GameMenuDialog::Save() {
  std::vector<FileEdit> edits;
  std::vector<Setting*> written;
  auto collect = [&](Setting& s) {
    if (!s.dirty || IsAction(s) || s.value < 0)
      return;
    s.dirty = false;
    written.push_back(&s);
    FileEdit e;
    e.key = s.key;
    if (!s.always_in_file && s.value == s.default_choice)
      e.remove = true;
    else
      e.toml = s.choices[size_t(s.value)].toml;
    edits.push_back(std::move(e));
    if (s.key == "input_rumble_strength") {
      // lp2-nx (2026-12-10, t88): the strength row owns the state now: drop an old `input_rumble = false` line (Apply made it
      // true in memory), else the file would say off next start.
      FileEdit r;
      r.key = "input_rumble";
      r.remove = true;
      edits.push_back(std::move(r));
    }
  };
  for (Setting& s : settings_)
    collect(s);
  for (Setting& s : profile_)
    collect(s);
  for (auto& player : controls_)
    for (Setting& s : player)
      collect(s);
  if (edits.empty())
    return;
  const bool ok = UpdateConfigFile(config_path_, edits);
  if (!ok)  // lp2-nx t101 (review audio-ui #4): the file is as it was; the next close of the menu tries again
    for (Setting* s : written)
      s->dirty = true;
  REXLOG_INFO("game menu: {} setting(s) written to {}{}", edits.size(), config_path_.string(), ok ? "" : ": FAILED");
#if REX_PLATFORM_SWITCH
  // The four-core option's file at once (the forwarder's NPDM), so the next start has the cores it says.
  for (const FileEdit& e : edits)
    if (e.key == "four_core_mode")
      REXLOG_INFO("game menu: four-core mode {}: {}", e.toml, RexSwitchApplyFourCoreMode(e.toml == "true" ? 1 : 0));
#endif
}

rex::system::AchievementManager* GameMenuDialog::Achievements() const {
  rex::Runtime* runtime = runtime_ ? runtime_() : nullptr;
  return runtime && runtime->kernel_state() ? &runtime->kernel_state()->achievements() : nullptr;
}

bool GameMenuDialog::AnyButtonDown() const {
  for (ImGuiKey k : kGamepadKeys)
    if (ImGui::IsKeyDown(k))
      return true;
  return false;
}

int GameMenuDialog::RowCount() const {
  if (tab_ == kSettings)
    return int(settings_.size());
  if (tab_ == kProfile)
    return int(profile_.size());
  if (tab_ == kAchievements) {
    rex::system::AchievementManager* manager = Achievements();
    return manager ? int(manager->ListAchievements().size()) : 0;
  }
  return int(controls_[tab_ - kP1].size());
}

void GameMenuDialog::OnDraw(ImGuiIO& io) {
  rex::ui::NoteGameInputBlockDrawn();  // lp2-nx (2026-11-25): the input block holds while the menu is drawn
  if (state_ == State::kClosed)
    return;
  if (state_ == State::kClosing) {
    // Nothing drawn; the game gets its controllers back once every button is up (the + that closed the menu too).
    if (!AnyButtonDown()) {
      rex::ui::SetGameInputBlocked(false);
      state_ = State::kClosed;
    }
    return;
  }
  if (state_ == State::kOpening && !AnyButtonDown())
    state_ = State::kOpen;  // the six buttons that opened it are up: from now on the presses are the menu's

  ImFont* font = MenuFont(io);
  if (font)
    ImGui::PushFont(font, MenuFontSize(io));
  const float scale = font ? 1.0f : std::max(1.0f, io.DisplaySize.y / 720.0f) * 1.55f;

  // ---- Input (the menu's own: the window takes no ImGui navigation) ----
  const int before_tab = tab_;
  if (state_ == State::kOpen) {
    if (Pressed(ImGuiKey_GamepadStart, ImGuiKey_Escape, ImGuiKey_None, false)) {
      if (font)
        ImGui::PopFont();
      BeginClose();
      return;
    }
    // lp2-nx (2026-12-10, like LP3 t88): L/R skip the hidden player tabs (kLocalPlayers).
    if (Pressed(ImGuiKey_GamepadL1, ImGuiKey_PageUp, ImGuiKey_None, false)) {
      do tab_ = (tab_ + kTabCount - 1) % kTabCount; while (TabHidden(tab_));
    }
    if (Pressed(ImGuiKey_GamepadR1, ImGuiKey_PageDown, ImGuiKey_None, false)) {
      do tab_ = (tab_ + 1) % kTabCount; while (TabHidden(tab_));
    }
    const int rows = RowCount();
    int& row = row_[tab_];
    if (tab_ != before_tab)
      ach_card_ = server_list_ = false;  // lp2-nx (2026-12-10, like LP3 t88): leaving the tab closes the card
    const bool card = tab_ == kAchievements && ach_card_;  // the card takes Left/Right and B
    if (server_list_) {  // lp2-nx t93
      const std::vector<int> order = ServerOrder();
      const int n = int(order.size());
      int at = int(std::find(order.begin(), order.end(), server_sel_) - order.begin()) % n;
      const ImGuiKey confirm = io.ConfigNavSwapGamepadButtons ? ImGuiKey_GamepadFaceRight : ImGuiKey_GamepadFaceDown;
      const ImGuiKey back = io.ConfigNavSwapGamepadButtons ? ImGuiKey_GamepadFaceDown : ImGuiKey_GamepadFaceRight;
      const int step = Pressed(ImGuiKey_GamepadDpadUp, ImGuiKey_GamepadLStickUp, ImGuiKey_UpArrow)         ? n - 1
                       : Pressed(ImGuiKey_GamepadDpadDown, ImGuiKey_GamepadLStickDown, ImGuiKey_DownArrow) ? 1
                                                                                                           : 0;
      if (step) {
        server_sel_ = order[size_t((at + step) % n)];
        scroll_to_row_ = true;
      }
      if (Pressed(confirm, ImGuiKey_Enter, ImGuiKey_None, false)) {
        PickServer(server_sel_);
      } else if (Pressed(back, ImGuiKey_Backspace, ImGuiKey_None, false)) {
        server_list_ = false;
        scroll_to_row_ = true;
      } else if (Pressed(ImGuiKey_GamepadFaceUp, ImGuiKey_GamepadFaceLeft, ImGuiKey_None, false)) {
        rex::kernel::xam::netplay::RelayScan();
      }
    } else if (rows > 0) {
      if (!card && Pressed(ImGuiKey_GamepadDpadUp, ImGuiKey_GamepadLStickUp, ImGuiKey_UpArrow)) {
        row = (row + rows - 1) % rows;
        scroll_to_row_ = true;
      }
      if (!card && Pressed(ImGuiKey_GamepadDpadDown, ImGuiKey_GamepadLStickDown, ImGuiKey_DownArrow)) {
        row = (row + 1) % rows;
        scroll_to_row_ = true;
      }
      row = std::clamp(row, 0, rows - 1);
      if (tab_ != kAchievements) {
        Setting& s = tab_ == kSettings  ? settings_[size_t(row)]
                     : tab_ == kProfile ? profile_[size_t(row)]
                                        : controls_[tab_ - kP1][size_t(row)];
        // Confirm by the layout, as ImGui's own (ApplyEntry): the bottom button with the Xbox layout, else A.
        const ImGuiKey confirm = io.ConfigNavSwapGamepadButtons ? ImGuiKey_GamepadFaceRight : ImGuiKey_GamepadFaceDown;
        // lp2-nx (2026-12-06, as LP3 2026-12-03): an action row (RESTORE DEFAULTS, FACTORY SETTINGS, the controls'
        // reset) answers A only; Left and Right repeat while held.
        // lp3-nx t73: the GAMERTAG row too (Left/Right held would open the keyboard again as it closes).
        const bool action = IsAction(s) || IsTextKey(s.key) || s.key == kRelayKey;
        if (!action && Pressed(ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadLStickLeft, ImGuiKey_LeftArrow))
          Change(s, -1);
        if ((!action && Pressed(ImGuiKey_GamepadDpadRight, ImGuiKey_GamepadLStickRight, ImGuiKey_RightArrow)) ||
            Pressed(confirm, ImGuiKey_Enter, ImGuiKey_None, false))
          Change(s, +1);
      } else if (tab_ == kAchievements) {
        // lp2-nx (2026-12-10, t88, the model's detail card, modelo-menu-port LEIA-ME): A on the selected achievement opens its
        // card; there Left/Right = the previous/next one, B = back to the list (same selection).
        const ImGuiKey back = io.ConfigNavSwapGamepadButtons ? ImGuiKey_GamepadFaceDown : ImGuiKey_GamepadFaceRight;
        const ImGuiKey confirm = io.ConfigNavSwapGamepadButtons ? ImGuiKey_GamepadFaceRight : ImGuiKey_GamepadFaceDown;
        if (!card) {
          if (Pressed(confirm, ImGuiKey_Enter, ImGuiKey_None, false))
            ach_card_ = true;
        } else if (Pressed(back, ImGuiKey_Backspace, ImGuiKey_None, false)) {
          ach_card_ = false;
          scroll_to_row_ = true;
        } else if (Pressed(ImGuiKey_GamepadDpadLeft, ImGuiKey_GamepadLStickLeft, ImGuiKey_LeftArrow)) {
          row = (row + rows - 1) % rows;
        } else if (Pressed(ImGuiKey_GamepadDpadRight, ImGuiKey_GamepadLStickRight, ImGuiKey_RightArrow)) {
          row = (row + 1) % rows;
        }
      }
    }
  }
  if (tab_ != before_tab)
    scroll_to_row_ = true;

  // ---- The window ----
  // Sized to its contents (the user: "get rid of some white space at the bottom"): the tabs, the list in whole rows, the
  // footer; centred. The same height on every tab.
  SetTheme(REXCVAR_GET(menu_color), ImGui::GetTime());
  const float font_px = font ? MenuFontSize(io) : ImGui::GetFontSize() * scale;
  row_height_ = font_px * 1.75f;
  PickTextFont(io);
  const ImVec2 pad(22.0f, 12.0f);
  const float win_w = std::floor(io.DisplaySize.x * 0.88f);
  const float tabs_h = font_px * 2.4f + 6.0f;  // DrawTabs: the bar, the line under it, a gap
  const float footer = FooterHeight(win_w - 2.0f * pad.x);
  const float room = io.DisplaySize.y * 0.92f - 2.0f * pad.y - tabs_h - footer;
  const float list = std::max(row_height_, std::floor(room / row_height_) * row_height_);
  const float win_h = 2.0f * pad.y + tabs_h + list + footer + 2.0f;
  ImGui::SetNextWindowPos(ImVec2(std::floor((io.DisplaySize.x - win_w) * 0.5f), std::floor((io.DisplaySize.y - win_h) * 0.5f)),
                          ImGuiCond_Always);
  ImGui::SetNextWindowSize(ImVec2(win_w, win_h), ImGuiCond_Always);
  ImGui::SetNextWindowFocus();
  ImGui::PushStyleColor(ImGuiCol_WindowBg, BackgroundBlack());  // port 180: menu_background_opacity
  ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
  ImGui::PushStyleColor(ImGuiCol_Border, kAccent);
  ImGui::PushStyleColor(ImGuiCol_Text, kText);
  ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, kPanel);
  ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, kAccentDim);
  ImGui::PushStyleColor(ImGuiCol_PlotHistogram, kAccent);
  ImGui::PushStyleColor(ImGuiCol_FrameBg, kAccentDark);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 10.0f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 2.0f);
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, pad);
  ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));
  const ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                                 ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings |
                                 ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoScrollbar |
                                 ImGuiWindowFlags_NoScrollWithMouse;
  if (ImGui::Begin("##blur_game_menu", nullptr, flags)) {
    if (!font)
      ImGui::SetWindowFontScale(scale);
    const float width = ImGui::GetContentRegionAvail().x;
    DrawTabs(width);
    // The Achievements tab has no help: its list takes the footer's help space (the window's height stays).
    const float footer_here = tab_ == kAchievements ? FooterKeysHeight() : footer;
    ImGui::BeginChild("##list", ImVec2(0.0f, list + footer - footer_here), ImGuiChildFlags_None,
                      ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoScrollbar);
    if (!font)
      ImGui::SetWindowFontScale(scale);
    if (tab_ == kSettings)
      DrawSettingsRows(settings_, false, 0);
    else if (tab_ == kAchievements)
      DrawAchievements();
    else if (tab_ == kProfile && server_list_)
      DrawServers();
    else if (tab_ == kProfile)  // lp3-nx t73
      DrawSettingsRows(profile_, false, 0);
    else
      DrawSettingsRows(controls_[tab_ - kP1], true, tab_ - kP1);
    ImGui::EndChild();
    DrawFooter(footer_here);
  }
  ImGui::End();
  ImGui::PopStyleVar(4);
  ImGui::PopStyleColor(8);
  if (font)
    ImGui::PopFont();
}

void GameMenuDialog::DrawTabs(float width) {
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const float font = ImGui::GetFontSize();
  const float height = font * 1.9f;
  const ImVec2 origin = ImGui::GetCursorScreenPos();
  // L and R at the ends, the tabs between them, as the mockup: names split by bars. The names in the rows' font when
  // they fit between L and R, else in the smaller text's (the console's first test: P3 and P4 ran off the right).
  const float hint_w = font * 1.6f;
  auto hint = [&](float x, const char* t) {
    const ImVec2 a(x, origin.y + height * 0.14f), b(x + hint_w, origin.y + height * 0.86f);
    dl->AddRect(a, b, U32(kAccentDim), 5.0f, 0, 2.0f);
    const ImVec2 ts = ImGui::CalcTextSize(t);
    dl->AddText(ImVec2(a.x + (hint_w - ts.x) * 0.5f, origin.y + (height - ts.y) * 0.5f), U32(kTextDim), t);
  };
  hint(origin.x, "L");
  hint(origin.x + width - hint_w, "R");
  const float room = width - 2.0f * (hint_w + font * 0.6f);
  ImFont* tab_font = ImGui::GetFont();
  float tab_size = font;
  float sep = font * 1.1f, pad = font * 0.45f;
  auto total_of = [&](ImFont* f, float size, float s) {
    float total = 0.0f;
    bool first = true;  // lp2-nx (2026-12-10, t88): the hidden player tabs take no room
    for (int i = 0; i < kTabCount; ++i) {
      if (TabHidden(i))
        continue;
      total += f->CalcTextSizeA(size, FLT_MAX, 0.0f, TabName(i).c_str()).x + (first ? 0.0f : s);
      first = false;
    }
    return total;
  };
  if (total_of(tab_font, tab_size, sep) > room) {
    tab_font = g_text_font;
    tab_size = g_text_size;
    sep = tab_size * 1.1f;
    pad = tab_size * 0.45f;
  }
  const float total = total_of(tab_font, tab_size, sep);
  float x = origin.x + hint_w + font * 0.6f + std::max(0.0f, (room - total) * 0.5f);
  bool first_tab = true;
  for (int i = 0; i < kTabCount; ++i) {
    if (TabHidden(i))  // lp2-nx (2026-12-10, t88): no drawing and no touch target for a hidden player tab
      continue;
    if (!first_tab) {
      const ImVec2 bar(x + sep * 0.5f, origin.y + height * 0.22f);
      dl->AddLine(bar, ImVec2(bar.x, origin.y + height * 0.78f), U32(kAccentDim), 2.0f);
      x += sep;
    }
    first_tab = false;
    const std::string name = TabName(i);
    const ImVec2 ts = tab_font->CalcTextSizeA(tab_size, FLT_MAX, 0.0f, name.c_str());
    const ImVec2 a(x - pad, origin.y + height * 0.1f), b(x + ts.x + pad, origin.y + height * 0.9f);
    ImGui::SetCursorScreenPos(a);
    ImGui::PushID(i);
    ImGui::InvisibleButton("##tab", ImVec2(b.x - a.x, b.y - a.y));
    if (ImGui::IsItemClicked() && state_ == State::kOpen && tab_ != i) {
      tab_ = i;
      ach_card_ = server_list_ = false;  // lp2-nx (2026-12-10, t88)
      scroll_to_row_ = true;
    }
    ImGui::PopID();
    if (i == tab_)
      dl->AddRectFilled(a, b, U32(kAccent), 6.0f);
    dl->AddText(tab_font, tab_size, ImVec2(x, origin.y + (height - ts.y) * 0.5f),
                i == tab_ ? U32(kBlack, 1.0f / kBlack.w) : U32(kText), name.c_str());
    x += ts.x;
  }
  // The thick line under the tabs (with Rainbow, the hues along it, turning).
  if (g_rainbow) {
    constexpr int kParts = 12;
    const float x0 = origin.x - 4.0f, w = width + 8.0f;
    for (int i = 0; i < kParts; ++i) {
      const ImU32 c0 = U32(Hue(g_rainbow_hue + float(i) / kParts)), c1 = U32(Hue(g_rainbow_hue + float(i + 1) / kParts));
      dl->AddRectFilledMultiColor(ImVec2(x0 + w * i / kParts, origin.y + height + 2.0f),
                                  ImVec2(x0 + w * (i + 1) / kParts, origin.y + height + 6.0f), c0, c1, c1, c0);
    }
  } else {
    dl->AddRectFilled(ImVec2(origin.x - 4.0f, origin.y + height + 2.0f),
                      ImVec2(origin.x + width + 4.0f, origin.y + height + 6.0f), U32(kAccent));
  }
  ImGui::SetCursorScreenPos(ImVec2(origin.x, origin.y + height + 6.0f + font * 0.5f));
  ImGui::Dummy(ImVec2(width, 0.0f));
}

void GameMenuDialog::DrawSettingsRows(std::vector<Setting>& rows, bool controls, int player) {
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const float width = ImGui::GetContentRegionAvail().x;
  const float font = ImGui::GetFontSize();
  const float pad = font * 0.7f;
  const float value_x = width * 0.52f;
  const float value_w = width - value_x - pad;
  const float arrow_w = font * 1.6f;
  const bool by_position = rex::cvar::GetFlagByName("input_xbox_layout") == "true";
  int& selected = row_[tab_];
  for (size_t i = 0; i < rows.size(); ++i) {
    Setting& s = rows[i];
    const bool sel = int(i) == selected;
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImGui::PushID(int(i));
    ImGui::InvisibleButton("##row", ImVec2(width, row_height_));
    if (ImGui::IsItemClicked() && state_ == State::kOpen) {
      const float mx = ImGui::GetIO().MousePos.x - p.x;
      if (!IsAction(s) && mx >= value_x && mx < value_x + arrow_w)
        Change(s, -1);
      else if (mx >= value_x + value_w - arrow_w || (sel && mx >= value_x) || IsAction(s) ||
               IsTextKey(s.key))  // lp3-nx t73: a touch anywhere on the name box opens the keyboard (t84: server)
        Change(s, +1);
      selected = int(i);
    }
    if (sel && scroll_to_row_) {
      // Whole rows: the chosen one in the middle where the list allows.
      const int visible = std::max(1, int(ImGui::GetWindowHeight() / row_height_ + 0.01f));
      const int first = std::clamp(int(i) - visible / 2, 0, std::max(0, int(rows.size()) - visible));
      ImGui::SetScrollY(float(first) * row_height_);
      scroll_to_row_ = false;
    }
    ImGui::PopID();
    // The row: a band and a bar for the chosen one, a thin line under the others.
    const ImVec2 a(p.x, p.y + 2.0f), b(p.x + width, p.y + row_height_ - 2.0f);
    if (sel) {
      dl->AddRectFilled(a, b, U32(kAccentDark), 6.0f);
      dl->AddRectFilled(a, ImVec2(a.x + 5.0f, b.y), U32(kAccent), 2.0f);
    } else {
      dl->AddLine(ImVec2(a.x + pad, b.y + 1.0f), ImVec2(b.x - pad, b.y + 1.0f), U32(kAccentDim, 0.35f), 1.0f);
    }
    const float ty = p.y + (row_height_ - font) * 0.5f;
    std::string label = s.label;
    dl->AddText(ImVec2(p.x + pad * 1.6f, ty), U32(sel ? kText : kTextDim), label.c_str());
    if (s.restart) {
      const float lw = ImGui::CalcTextSize(label.c_str()).x;
      dl->AddText(ImVec2(p.x + pad * 1.6f + lw + font * 0.15f, ty), U32(kAccent), "*");
    }
    // The value, between its arrows.
    std::string value;
    if (s.key == kGamertagKey && !sel)
      g_gamertag_refused.clear();  // lp3-nx t73: moved away
    if (&s == g_restore_confirm && !sel)
      g_restore_confirm = nullptr;  // lp2-nx (2026-12-06, as LP3): moved away, the restore is cancelled
    if (&s == g_restore_confirm) {
      value = ZhOr("PRESS A AGAIN TO CONFIRM", kMenuZhConfirm);
    } else if (&s == g_restore_done) {
      value = ZhOr("DONE (SAVED ON CLOSE)", kMenuZhDone);
    } else if (s.key == kGamertagKey && !g_gamertag_refused.empty()) {
      // lp3-nx t73: Xenia's rule refused it; the old name stays
      value = std::string(ZhOr("NOT VALID: ", kMenuZhNotValid)) + g_gamertag_refused;
    } else if (IsAction(s)) {
      value = s.choices[0].label;
    } else if (s.value < 0) {
      value = s.custom;
    } else if (controls && s.value == 0) {
      // "Default (B)": the Switch button the layout gives this Xbox button.
      const XboxButton& xb = kXboxButtons[i < std::size(kXboxButtons) ? i : 0];
      value = TrS(C_DEFAULT_OF, ButtonName(by_position ? xb.by_position : xb.by_letter).c_str());
    } else {
      value = s.choices[size_t(s.value)].label;
      // lp2-nx (2026-11-29, t50, like XMOW 0.1.35d gow2_menu.cpp kCpuReloj / kGpuTetoFila): a boost row shows its state.
      if (!controls && s.value > 0 && (s.key == "lp2_cpu_boost_mhz" || s.key == "lp2_gpu_boost_mhz")) {
        const bool cpu = s.key == "lp2_cpu_boost_mhz";
        if (cpu ? lp2::clock::CpuPaused() : lp2::clock::GpuPaused())
          value += ZhOr(" (PAUSED: ANOTHER TOOL)", kMenuZhPaused);
        else if (cpu ? lp2::clock::CpuActive() : lp2::clock::GpuActive())
          value += ZhOr(" (ACTIVE)", kMenuZhActive);
      }
    }
    const bool pending = s.restart && s.value != s.running;
    const bool warn = s.key == "four_core_mode" && s.value != s.default_choice;  // Off: the warning's colour
    const ImVec2 vs = ImGui::CalcTextSize(value.c_str());
    const float vx = p.x + value_x + (value_w - vs.x) * 0.5f;
    dl->AddText(ImVec2(vx, ty), U32(warn ? kWarn : pending ? kPending : (sel ? kAccent : kText)), value.c_str());
    if (sel && !IsAction(s)) {
      const float cy = p.y + row_height_ * 0.5f, h = font * 0.32f;
      const float lx = p.x + value_x + arrow_w * 0.35f, rx = p.x + value_x + value_w - arrow_w * 0.35f;
      dl->AddTriangleFilled(ImVec2(lx, cy), ImVec2(lx + h * 1.3f, cy - h), ImVec2(lx + h * 1.3f, cy + h), U32(kAccent));
      dl->AddTriangleFilled(ImVec2(rx, cy), ImVec2(rx - h * 1.3f, cy - h), ImVec2(rx - h * 1.3f, cy + h), U32(kAccent));
    }
    if (pending) {
      const char* tag = Tr(F_NEXT);
      const ImVec2 tsz = TextSize(tag);
      const float tx = std::min(vx + vs.x + font * 0.6f, p.x + width - tsz.x - pad);
      dl->AddText(g_text_font, g_text_size, ImVec2(tx, ty + (font - g_text_size) * 0.7f), U32(kPending, 0.85f), tag);
    }
  }
  (void)player;
}

std::vector<int> GameMenuDialog::ServerOrder() const {
  namespace net = rex::kernel::xam::netplay;
  std::vector<std::pair<int, int>> rank;  // what to sort by, the server
  for (int i = 0; i < net::kRelayServerCount; ++i) {
    const int ping = net::RelayStatusOf(i).ping;
    rank.emplace_back(ping >= 0 ? ping : ping == net::RelayStatus::kNotAsked ? 100000 : 200000, i);
  }
  std::sort(rank.begin(), rank.end());
  std::vector<int> order{-1};
  for (const auto& r : rank)
    order.push_back(r.second);
  return order;
}

void GameMenuDialog::PickServer(int server) {
  for (Setting& s : profile_) {  // the screen stays: it shows CONNECTED
    if (s.key != kRelayKey || s.value == server + 1)
      continue;
    s.value = server + 1;
    s.dirty = true;
    const std::string& address = s.choices[size_t(s.value)].raw;
    rex::cvar::SetFlagByName(s.key, address);
    rex::kernel::xam::netplay::ApplyRelay(address);
    REXLOG_INFO("game menu: internet System Link server \"{}\"", address);
  }
}

// lp2-nx t93 (the user: "the whole list as on the site, with the ping beside it, and the person chooses").
void GameMenuDialog::DrawServers() {
  namespace net = rex::kernel::xam::netplay;
  ImDrawList* head = ImGui::GetWindowDrawList();
  const float width = ImGui::GetContentRegionAvail().x;
  const float font = ImGui::GetFontSize();
  const float x_country = width * 0.47f, x_ping = width * 0.70f, x_online = width * 0.84f, x_lp2 = width * 0.95f;
  auto centred = [&](ImDrawList* dl, float x, float y, ImU32 color, const std::string& t) {
    dl->AddText(g_text_font, g_text_size, ImVec2(x - TextSize(t.c_str()).x * 0.5f, y + (row_height_ - g_text_size) * 0.5f),
                color, t.c_str());
  };
  const ImVec2 h = ImGui::GetCursorScreenPos();
  const float hy = h.y + (row_height_ - g_text_size) * 0.5f;
  const bool scanning = net::RelayScanning();
  head->AddText(g_text_font, g_text_size, ImVec2(h.x + font, hy), U32(kAccent),
                scanning ? ZhOr("SERVER (CHECKING...)", kMenuZhServerChecking) : ZhOr("SERVER", kMenuZhServer));
  head->AddText(g_text_font, g_text_size, ImVec2(h.x + x_country, hy), U32(kAccent), ZhOr("COUNTRY", kMenuZhCountry));
  centred(head, h.x + x_ping, h.y, U32(kAccent), ZhOr("PING", kMenuZhPing));
  centred(head, h.x + x_online, h.y, U32(kAccent), ZhOr("ALL GAMES", kMenuZhAllGames));
  centred(head, h.x + x_lp2, h.y, U32(kAccent), "LP2");
  ImGui::Dummy(ImVec2(width, row_height_));

  int chosen = -1;
  for (const Setting& s : profile_)
    if (s.key == kRelayKey)
      chosen = s.value - 1;  // -2: an address that is not in the list
  ImGui::BeginChild("##servers", ImVec2(0.0f, 0.0f), ImGuiChildFlags_None,
                    ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoScrollbar);
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const std::vector<int> order = ServerOrder();
  int touched = -2;
  for (size_t i = 0; i < order.size(); ++i) {
    const int server = order[i];
    const bool sel = server == server_sel_;
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImGui::PushID(server + 1);
    ImGui::InvisibleButton("##server", ImVec2(width, row_height_));
    if (ImGui::IsItemClicked() && state_ == State::kOpen)
      touched = server;
    ImGui::PopID();
    if (sel && scroll_to_row_) {
      const int visible = std::max(1, int(ImGui::GetWindowHeight() / row_height_ + 0.01f));
      const int first = std::clamp(int(i) - visible / 2, 0, std::max(0, int(order.size()) - visible));
      ImGui::SetScrollY(float(first) * row_height_);
      scroll_to_row_ = false;
    }
    if (!ImGui::IsRectVisible(p, ImVec2(p.x + width, p.y + row_height_)))
      continue;
    const ImVec2 a(p.x, p.y + 2.0f), b(p.x + width, p.y + row_height_ - 2.0f);
    if (sel) {
      dl->AddRectFilled(a, b, U32(kAccentDark), 6.0f);
      dl->AddRectFilled(a, ImVec2(a.x + 5.0f, b.y), U32(kAccent), 2.0f);
    }
    const net::RelayStatus st = net::RelayStatusOf(server);
    const bool dead = server >= 0 && st.ping == net::RelayStatus::kNoAnswer;
    const ImU32 color = server == chosen ? U32(kPending) : U32(dead ? kTextDim : kText, dead ? 0.6f : 1.0f);
    const float ty = p.y + (row_height_ - g_text_size) * 0.5f;
    std::string name = server < 0 ? std::string(ZhOr("OFF (LOCAL NETWORK)", kMenuZhOffLocal))
                                  : ServerHost(net::kRelayServers[server]);
    if (server == chosen)
      name += server < 0                ? ZhOr("  < CHOSEN", kMenuZhChosen)
              : net::RelayConnected() ? ZhOr("  < CONNECTED", kMenuZhConnected)
                                      : ZhOr("  < CONNECTING...", kMenuZhConnecting);
    dl->AddText(g_text_font, g_text_size, ImVec2(p.x + font, ty), color, name.c_str());
    if (server < 0)
      continue;
    dl->AddText(g_text_font, g_text_size, ImVec2(p.x + x_country, ty), color, net::kRelayServers[server].country);
    centred(dl, p.x + x_ping, p.y, st.ping > 200 ? U32(kWarn) : color,
            st.ping >= 0 ? std::to_string(st.ping) + " ms" : dead ? ZhOr("NO ANSWER", kMenuZhNoAnswer) : "...");
    if (st.ping < 0)
      continue;
    centred(dl, p.x + x_online, p.y, color, st.online < 0 ? std::string("-") : std::to_string(st.online));
    centred(dl, p.x + x_lp2, p.y, st.lp2 ? U32(kAccent) : color, std::to_string(st.lp2));
  }
  ImGui::EndChild();
  if (touched != -2) {  // the first touch selects, the second one picks
    if (touched == server_sel_)
      PickServer(touched);
    else
      server_sel_ = touched;
  }
}

void GameMenuDialog::DrawAchievements() {
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const float width = ImGui::GetContentRegionAvail().x;
  const float font = ImGui::GetFontSize();
  const float pad = font * 0.7f;
  rex::system::AchievementManager* manager = Achievements();
  if (!manager) {
    ImGui::TextColored(kTextDim, "%s", Tr(A_NOT_LOADED));
    return;
  }
  if (!icons_) {
    rex::ui::ImmediateDrawer* immediate = immediate_drawer_ ? immediate_drawer_() : nullptr;
    rex::Runtime* runtime = runtime_ ? runtime_() : nullptr;
    if (immediate && runtime)
      icons_ = std::make_unique<rex::ui::AchievementIconCache>(immediate, runtime);
  }
  const auto list = manager->ListAchievements();
  int unlocked = 0, earned = 0, total = 0;
  for (const auto& a : list) {
    total += int(a.gamerscore);
    if (manager->IsUnlocked(a.id)) {
      ++unlocked;
      earned += int(a.gamerscore);
    }
  }
  if (list.empty()) {
    ImGui::TextColored(kTextDim, "%s", Tr(A_NONE));
    return;
  }
  // lp2-nx (2026-12-10, t88, the user; modelo-menu-port LEIA-ME "Cartao de detalhe", the Dragon Ball B3 card): the selected
  // achievement's detail card in place of the list: the icon large (about 96 px at the 720-line font, scaled with it), the name,
  // the gamerscore, the state, the description (the game's "locked" one while locked) and "ACHIEVEMENT n OF m". A opens it,
  // Left/Right = previous/next, B = the list again (OnDraw); touch: the left / right fifth = previous / next, elsewhere = back.
  if (ach_card_) {
    int& sel_row = row_[tab_];
    sel_row = std::clamp(sel_row, 0, int(list.size()) - 1);
    const auto& a = list[size_t(sel_row)];
    const bool got = manager->IsUnlocked(a.id);
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const ImVec2 avail = ImGui::GetContentRegionAvail();
    ImGui::InvisibleButton("##card", ImVec2(avail.x, std::max(1.0f, avail.y)));
    if (ImGui::IsItemClicked() && state_ == State::kOpen) {
      const float mx = ImGui::GetIO().MousePos.x - p.x;
      if (mx < avail.x * 0.2f)
        sel_row = (sel_row + int(list.size()) - 1) % int(list.size());
      else if (mx > avail.x * 0.8f)
        sel_row = (sel_row + 1) % int(list.size());
      else {
        ach_card_ = false;
        scroll_to_row_ = true;
      }
    }
    const float left = p.x + pad * 2.6f, right = p.x + avail.x - pad * 2.6f;
    float y = p.y + font * 0.3f;
    char head[64];
    std::snprintf(head, sizeof(head), ZhOr("ACHIEVEMENT %d OF %d", kMenuZhAchievementOf), sel_row + 1, int(list.size()));
    dl->AddText(ImVec2(left, y), U32(kAccent), head);
    y += font * 1.7f;
    const float icon = std::clamp(std::floor(font * (96.0f / 22.0f)), font * 2.0f, std::max(font * 2.0f, avail.y * 0.42f));
    const ImVec2 ia(left, y), ib(left + icon, y + icon);
    rex::ui::ImmediateTexture* tex = icons_ ? icons_->GetIcon(a) : nullptr;
    if (tex)
      dl->AddImage(reinterpret_cast<ImTextureID>(tex), ia, ib, ImVec2(0, 0), ImVec2(1, 1),
                   got ? IM_COL32_WHITE : IM_COL32(90, 110, 95, 255));
    dl->AddRect(ia, ib, U32(got ? kAccent : kAccentDim), 4.0f, 0, got ? 2.0f : 1.0f);
    const float tx = ib.x + pad * 1.4f;
    const float name_w = right - tx;
    const ImVec2 ns = ImGui::GetFont()->CalcTextSizeA(font, FLT_MAX, name_w, a.label.c_str());
    dl->AddText(ImGui::GetFont(), font, ImVec2(tx, y), U32(got ? kText : kTextDim), a.label.c_str(), nullptr, name_w);
    char score[24];
    std::snprintf(score, sizeof(score), "%uG", a.gamerscore);
    const float line = font * 1.45f;
    dl->AddText(ImVec2(tx, y + ns.y + font * 0.25f), U32(got ? kAccent : kTextDim), score);
    dl->AddText(ImVec2(tx, y + ns.y + font * 0.25f + line), U32(got ? kAccent : kTextDim),
                got ? Tr(A_UNLOCKED) : ZhOr("LOCKED", kMenuZhLocked));
    y += std::max(icon, ns.y + font * 0.25f + 2.0f * line) + font * 0.9f;
    const std::string& desc = got ? a.description : a.unachieved_description;
    dl->AddText(g_text_font, g_text_size, ImVec2(left, y), U32(kText, got ? 1.0f : 0.8f), desc.c_str(), nullptr, right - left);
    // The arrows at the sides: the previous and the next one.
    const float cy = p.y + avail.y * 0.5f, h = font * 0.32f;
    const float lx = p.x + pad * 0.9f, rx = p.x + avail.x - pad * 0.9f;
    dl->AddTriangleFilled(ImVec2(lx, cy), ImVec2(lx + h * 1.3f, cy - h), ImVec2(lx + h * 1.3f, cy + h), U32(kAccent));
    dl->AddTriangleFilled(ImVec2(rx, cy), ImVec2(rx - h * 1.3f, cy - h), ImVec2(rx - h * 1.3f, cy + h), U32(kAccent));
    return;
  }
  // The summary and its bar.
  {
    const ImVec2 p = ImGui::GetCursorScreenPos();
    char line[96];
    std::snprintf(line, sizeof(line), "%s", TrDD(A_UNLOCKED_OF, unlocked, int(list.size())).c_str());
    dl->AddText(ImVec2(p.x + pad, p.y), U32(kText), line);
    std::snprintf(line, sizeof(line), "%dG / %dG", earned, total);
    const float gw = ImGui::CalcTextSize(line).x;
    dl->AddText(ImVec2(p.x + width - pad - gw, p.y), U32(kAccent), line);
    const float by = p.y + font * 1.35f, bh = font * 0.32f;
    dl->AddRectFilled(ImVec2(p.x + pad, by), ImVec2(p.x + width - pad, by + bh), U32(kAccentDark), bh * 0.5f);
    const float frac = float(unlocked) / float(list.size());
    if (frac > 0.0f)
      dl->AddRectFilled(ImVec2(p.x + pad, by), ImVec2(p.x + pad + (width - 2.0f * pad) * frac, by + bh), U32(kAccent),
                        bh * 0.5f);
    ImGui::Dummy(ImVec2(width, font * 2.1f));
  }
  const float row_h = font * 2.9f;
  const float icon = row_h - font * 0.6f;
  int& selected = row_[tab_];
  ImGui::BeginChild("##ach", ImVec2(0.0f, 0.0f), ImGuiChildFlags_None, ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoScrollbar);
  ImDrawList* cl = ImGui::GetWindowDrawList();
  const float cw = ImGui::GetContentRegionAvail().x;
  for (size_t i = 0; i < list.size(); ++i) {
    const auto& a = list[i];
    const bool got = manager->IsUnlocked(a.id);
    const bool sel = int(i) == selected;
    const ImVec2 p = ImGui::GetCursorScreenPos();
    ImGui::PushID(int(i));
    ImGui::InvisibleButton("##a", ImVec2(cw, row_h));
    if (ImGui::IsItemClicked() && state_ == State::kOpen) {
      if (selected == int(i))
        ach_card_ = true;  // lp2-nx (2026-12-10, t88): a touch on the selected one opens its card (the first touch selects)
      selected = int(i);
    }
    if (sel && scroll_to_row_) {
      const int visible = std::max(1, int(ImGui::GetWindowHeight() / row_h + 0.01f));
      const int first = std::clamp(int(i) - visible / 2, 0, std::max(0, int(list.size()) - visible));
      ImGui::SetScrollY(float(first) * row_h);
      scroll_to_row_ = false;
    }
    ImGui::PopID();
    const ImVec2 ra(p.x, p.y + 2.0f), rb(p.x + cw, p.y + row_h - 2.0f);
    if (sel) {
      cl->AddRectFilled(ra, rb, U32(kAccentDark), 6.0f);
      cl->AddRectFilled(ra, ImVec2(ra.x + 5.0f, rb.y), U32(kAccent), 2.0f);
    } else if (got) {
      cl->AddRectFilled(ra, rb, U32(kPanel), 6.0f);
    }
    // The game's own image (its default.xex's), dimmed while locked.
    const ImVec2 ia(p.x + pad * 1.4f, p.y + (row_h - icon) * 0.5f), ib(ia.x + icon, ia.y + icon);
    rex::ui::ImmediateTexture* tex = icons_ ? icons_->GetIcon(a) : nullptr;
    if (tex)
      cl->AddImage(reinterpret_cast<ImTextureID>(tex), ia, ib, ImVec2(0, 0), ImVec2(1, 1),
                   got ? IM_COL32_WHITE : IM_COL32(90, 110, 95, 255));
    else
      cl->AddRect(ia, ib, U32(kAccentDim), 4.0f, 0, 2.0f);
    cl->AddRect(ia, ib, U32(got ? kAccent : kAccentDim), 4.0f, 0, got ? 2.0f : 1.0f);
    const float tx = ib.x + pad;
    const float text_w = p.x + cw - pad - tx;
    char score[16];
    std::snprintf(score, sizeof(score), "%uG", a.gamerscore);
    const float sw = ImGui::CalcTextSize(score).x;
    cl->AddText(ImVec2(p.x + cw - pad - sw, p.y + font * 0.35f), U32(got ? kAccent : kTextDim), score);
    cl->AddText(ImVec2(tx, p.y + font * 0.35f), U32(got ? kText : kTextDim), a.label.c_str());
    const std::string& desc = got ? a.description : a.unachieved_description;
    const char* tag = got ? Tr(A_UNLOCKED) : nullptr;
    const float tw = tag ? TextSize(tag).x + pad : 0.0f;
    cl->AddText(g_text_font, g_text_size, ImVec2(tx, p.y + font * 1.55f), U32(kTextDim, got ? 1.0f : 0.8f), desc.c_str(),
                nullptr, text_w - tw);
    if (tag)
      cl->AddText(g_text_font, g_text_size, ImVec2(p.x + cw - pad - TextSize(tag).x, p.y + font * 1.55f), U32(kAccent), tag);
  }
  ImGui::EndChild();
}

namespace {
// The footer's texts, in the menu's language.
#define kNote Tr(F_NOTE)
#define kKeysList Tr(F_KEYS)
#define kKeysScroll Tr(F_KEYS_SCROLL)
}  // namespace

// The chosen row's help (and whether it is the four-core warning).
static const std::string* HelpOf(int tab, const int* rows, const std::vector<GameMenuDialog::Setting>& settings,
                                 const std::vector<GameMenuDialog::Setting>* controls, bool* warning) {
  if (warning)
    *warning = false;
  if (tab == 0 && rows[0] < int(settings.size())) {
    if (warning)
      *warning = settings[size_t(rows[0])].key == "four_core_mode";
    return &settings[size_t(rows[0])].help;
  }
  if (tab >= 2 && tab < 6 && rows[tab] < int(controls[tab - 2].size()))
    return &controls[tab - 2][size_t(rows[tab])].help;
  return nullptr;
}

// The footer: the chosen row's help, then the * note (the Settings tab) and the buttons, on one line when they fit
// side by side, else on two. Its height is the same on every tab (the window's too): the tallest help of any row, and
// the note's line whether shown or not. Little padding (the user: "get rid of some white space at the bottom").
float GameMenuDialog::FooterHeight(float width) const {
  const float font = ImGui::GetFontSize();
  const float line = g_text_size * 1.3f;
  float help_h = line;
  auto taller = [&](const std::vector<Setting>& rows) {
    for (const Setting& s : rows)
      if (!s.help.empty())
        help_h = std::max(help_h, TextSize(s.help.c_str(), width - font * 0.6f).y + g_text_size * 0.3f);
  };
  taller(settings_);
  taller(controls_[0]);
  taller(profile_);
  const bool one_line = TextSize(kNote).x + TextSize(kKeysList).x + font * 1.5f <= width;
  return font * 0.55f + help_h + line * (one_line ? 1.0f : 2.0f);
}

float GameMenuDialog::FooterKeysHeight() const {
  return ImGui::GetFontSize() * 0.55f + g_text_size * 1.3f;
}

void GameMenuDialog::DrawFooter(float height) {
  ImDrawList* dl = ImGui::GetWindowDrawList();
  const float width = ImGui::GetContentRegionAvail().x;
  const float font = ImGui::GetFontSize();
  const float line = g_text_size * 1.3f;
  const ImVec2 p = ImGui::GetCursorScreenPos();
  dl->AddLine(ImVec2(p.x - 4.0f, p.y + font * 0.2f), ImVec2(p.x + width + 4.0f, p.y + font * 0.2f), U32(kAccentDim), 2.0f);
  bool warning = false;
  const std::string* help = HelpOf(tab_, row_, settings_, controls_, &warning);
  if (tab_ == kProfile && row_[kProfile] >= 0 && row_[kProfile] < int(profile_.size()))  // lp3-nx t73
    help = &profile_[size_t(row_[kProfile])].help;
  static const std::string kServersHelp =
      "PICK THE SAME SERVER AS YOUR FRIENDS; A LOWER PING IS BETTER. ALL GAMES: EVERYONE ON THE SERVER. LP2: CONSOLES WITH "
      "THIS PORT (THIS VERSION OR NEWER) CONNECTED THERE NOW, YOURS TOO. TAKEN AT ONCE: CHANGE IT OUTSIDE A ROOM";
  static const std::string kServersHelpZh = kMenuZhServersHelp;
  if (server_list_)
    help = MenuIsZh() ? &kServersHelpZh : &kServersHelp;
  if (help && !help->empty())
    dl->AddText(g_text_font, g_text_size, ImVec2(p.x + font * 0.3f, p.y + font * 0.45f),
                U32(warning ? kWarn : kTextDim), help->c_str(), nullptr, width - font * 0.6f);
  // The * note and the buttons, at the bottom.
  // lp2-nx (2026-12-10, t88): the Achievements tab's hints say A opens the card; in the card Left/Right and B (English only,
  // as the card's own texts).
  // lp2-nx t101 (2026-12-30): in Chinese too (game_menu_zh.h).
  const bool zh = MenuIsZh();
  const std::string keys_text =
      server_list_            ? std::string(zh ? kMenuZhKeysServers : "A: choose   B: back   X/Y: check again   +: close")
      : tab_ != kAchievements ? std::string(kKeysList)
      : ach_card_ ? std::string(zh ? kMenuZhKeysCard : "Left/Right: previous/next   B: back   L/R: tabs   +: close")
                  : std::string(kKeysScroll) + (zh ? kMenuZhKeysDetails : "   A: details");
  const char* keys = keys_text.c_str();
  // lp2-nx (2026-11-29, t50, like XMOW 0.1.35d: only (R) rows say they need a restart, the others apply live): the *
  // note only while the selected row is a * one.
  const bool note = (tab_ == kSettings && row_[0] >= 0 && row_[0] < int(settings_.size()) &&
                     settings_[size_t(row_[0])].restart) ||
                    (tab_ == kProfile && row_[kProfile] >= 0 && row_[kProfile] < int(profile_.size()) &&
                     profile_[size_t(row_[kProfile])].restart);  // lp3-nx t73
  const bool one_line = TextSize(kNote).x + TextSize(kKeysList).x + font * 1.5f <= width;
  const float keys_y = p.y + height - line + (line - g_text_size) * 0.5f;
  dl->AddText(g_text_font, g_text_size, ImVec2(p.x + width - TextSize(keys).x - font * 0.3f, keys_y), U32(kTextDim),
              keys);
  if (note)
    dl->AddText(g_text_font, g_text_size, ImVec2(p.x + font * 0.3f, one_line ? keys_y : keys_y - line), U32(kAccent),
                kNote);
  ImGui::Dummy(ImVec2(width, height));
}

}  // namespace blur
