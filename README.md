# LP2-nx — Lost Planet 2 for Nintendo Switch

Unofficial homebrew port of **Lost Planet 2** for Nintendo Switch, made from the Xbox 360 edition. ReXGlue recompiles the
game's PowerPC code to ARM64, and drawing uses **reNut**, a Direct3D-level renderer on deko3d, in the version from
[renut_nx_ultimate_base](https://github.com/ChanseyIsTheBest/renut_nx_ultimate_base).

> [!NOTE]
> **Current release: [v1.2.2](https://github.com/ramonDias07/LP2-nx/releases/tag/v1.2.2).** New: a fix for the
> cause of the refusal when joining another Switch's room (both players need v1.2.2), and for the crash when opening the game without internet. Online over the internet without a PC is experimental
> ([guide with pictures](https://github.com/ramonDias07/LP2-nx/blob/main/docs/online/ONLINE-GUIDE.md)). This repository holds the port's source code (GPL-3.0). The
> game is not included: you need your own dump of the Xbox 360 disc.

[Install](#install) · [Status](#status) · [Report a bug](#reporting-a-bug) · [Credits](#credits-and-references) · [Legal notice](#legal-notice)

## Credits and references

**How I work:** honestly, I'm more of a Dr. Frankenstein. I take techniques and pieces from many ports, fit them together, and create whatever is still missing for each game to run. The biggest gains come from people who build things from scratch: **ChanseyIsTheBest** (the renut_nx base behind almost all the new 360 ports) and **StevensND** (NFSMW-NX, LM-NX, Gears-NX, and years of Switch mods and 60 fps patches). Without them, almost nothing here would run as well as it does, or get here so fast. Thank you! This port is built on ChanseyIsTheBest's renut_nx_ultimate_base, with the Horizon SDK layer from StevensND's NFSMW-NX.

### Original game

- **Lost Planet 2** was developed and published by **Capcom** (2010). It runs on **MT Framework**, Capcom's own engine.

The game, characters, art, music, voices and design belong to Capcom and the teams who made them. If you like this port,
please support the official versions.

### Port and tools

- **ChanseyIsTheBest** for [renut_nx_ultimate_base](https://github.com/ChanseyIsTheBest/renut_nx_ultimate_base), the base
  of this port, and for [renut-nx](https://github.com/ChanseyIsTheBest/renut-nx). The base brings together fixes and
  optimizations from many ports (Banjo, Kameo, Halo 3, Viva Piñata, Ridge Racer 6, Sonic & All-Stars Racing Transformed,
  Blur, Dishonored and others).
- **masterspike52** for [reNut](https://github.com/masterspike52/reNut), the Direct3D-level renderer.
- **StevensND** for [nfsmw-nx](https://github.com/StevensND/nfsmw-nx), the source of the SDK's Horizon layer used by the
  base.
- **AdrianCassar** for [Xenia Canary Netplay](https://github.com/AdrianCassar/xenia-canary) and the
  [Xenia-WebServices](https://github.com/AdrianCassar/Xenia-WebServices) room server, the base of the network code (the
  same as in LP3-nx).
- **memeni** for testing and helping since the first release and, together with a friend, for testing the online between two Switches again and again until it worked.
- **3DM** for the Chinese translation of Lost Planet 2 (3DM 潜龙汉化组, PC V1.1), used by the Chinese option, and the
  [Noto Sans SC](https://github.com/notofonts/noto-cjk) font (SIL Open Font License).
- **Thomas Bernard** for [miniupnpc](https://github.com/miniupnp/miniupnp) (BSD license), used to open the router ports
  over UPnP.
- **Tom Clay and the Xenia contributors** for the [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), and
  **hedge-dev** for [XenosRecomp](https://github.com/hedge-dev/XenosRecomp).
- **devkitPro** for the Switch toolchain (devkitA64, libnx, deko3d).

All source projects and their licenses are listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Install

Download from the [v1.2.2 release](https://github.com/ramonDias07/LP2-nx/releases/tag/v1.2.2):

| File | Contents |
| --- | --- |
| `lp2-nx.nro` | Update only: the same file that is inside the main zip. The game's automatic update downloads this one, and you can also replace it by hand in `switch/lp2-nx/`. New install? Get the zip instead. |
| `lp2-nx-v1.2.2.zip` | `switch/lp2-nx/lp2-nx.nro`, `lp2.toml` (recommended settings, small log of warnings and errors), `lp2_padrao.toml` (used by RESTORE DEFAULTS), `README.txt` |
| `lp2-nx-chinese-v1.0.2.zip` | `switch/lp2-nx/chinese.dat`: Simplified Chinese text and font. Optional, only for Chinese. |
| `lp2-nx-installer-v1.0.2b.zip` | Windows installer (`portsetup.exe`), needed for the first install. |

**Updating:** from v1.1.0 or newer, open the game with internet and accept the update. From v1.0.2 or older, download `lp2-nx.nro`
and replace only that file in `switch/lp2-nx/`. Settings, saves and shaders stay as they are.

**New install**

1. Copy the `switch` folder from `lp2-nx-v1.2.2.zip` to the root of the SD card (and the one from
   `lp2-nx-chinese-v1.0.2.zip`, if you want Chinese).
2. On a Windows 10/11 x64 PC (~25 GB free, 8 GB RAM), run `portsetup.exe` from `lp2-nx-installer-v1.0.2b.zip` with your own
   Xbox 360 disc dump of Lost Planet 2 (no title update). It builds the game files and the shader caches. The steps are in
   the installer's `README.txt`.
3. Copy the `switch` folder it creates to the SD card too, merging it with the one from step 1.
4. Start `lp2-nx.nro` (a forwarder is recommended).

**Port menu:** press `+` and `−` together. It has resolution, frame rate cap, MSAA, motion blur, language, controls and clock
settings. **RESTORE DEFAULTS** goes back to `lp2_padrao.toml`.

**Gyro aiming:** off by default. In the port menu: **GYRO AIMING** (OFF / WHILE AIMING / ALWAYS), **GYRO SENSITIVITY** (50% to
500%, default 300%), **GYRO INVERT HORIZONTAL** and **GYRO INVERT VERTICAL**. WHILE AIMING only works with the game's aim zoom
on. Player 1 only. Not tested yet inside a VS or in split screen.

### ⚡ Want more performance? Use the auto boost

Press `+` and `−` together to open the port menu. The boosts only turn on when the game is heavy, then turn off by themselves.

| Option | Default | Up to |
| --- | --- | --- |
| CPU BOOST | 1428 MHz | 1785 MHz |
| GPU BOOST | 614 MHz | 768 MHz |

Higher values use more battery and make the console warmer.

## Reporting a bug

Turn **DIAGNOSTIC LOG** on in the port menu (Settings), reproduce the bug and open an
[issue](https://github.com/ramonDias07/LP2-nx/issues) with the `switch/lp2-nx/logs` folder, your `lp2.toml` and any
`crash_reports`/`fatal_reports` folders. Then turn it off. The log has your gamertag and console IDs; if you do not want them
public, send it to me in private. English or Portuguese are both fine.

## Status

| Area | Status (tests on the Switch, releases v1.0.2 to v1.2.0) |
| --- | --- |
| Progress | Chapter 1 of the campaign played to the end with no crash (best test so far). Later parts are not tested yet. |
| Performance | Dynamic resolution on (in the included settings): handheld between 540 and 720 lines, docked between 540 and 1080 (720p handheld / 1080p docked output). In a recent test, handheld gameplay at ~28–30 FPS with dynamic resolution on (1% low of 15–24 FPS). |
| Shaders | On the first visit to each area the game pauses with the "COMPILING NEW SHADERS" notice and a countdown; later visits to the same area do not pause. Compilation also runs in the background during play. |
| Saves | Saving and the profile work, also with the network code on. |
| Audio | Works (game and CGs). |
| Languages | English. Simplified Chinese works with the optional `chinese.dat` file (PRESS START and MAIN MENU stay in English). |
| Online | **Experimental**, over System Link: on the same network, or over the internet without a PC (port menu, **Profile** tab, **INTERNET SYSTEM LINK**). Finding rooms over the internet works. A player on PC (Xenia) joined a room on the Switch and played. Two Switches: memeni and a friend played the campaign and a 1v1 match with v1.2.2 (both consoles need it). Thanks to them for testing until it worked! [Guide with pictures](https://github.com/ramonDias07/LP2-nx/blob/main/docs/online/ONLINE-GUIDE.md) |
| Achievements | Writes `achievements/names.toml` (PortZone). |
| Known issues | Some dead Akrids don't show their burnt look, and some can flicker when the camera turns or with the muzzle flash. Transitions are black instead of animated. Shader compile stutters in new areas. Memory limit. |

## Resolution, clocks and boosts

**Dynamic resolution** (included settings: on in handheld and docked): docked, the 3D image moves between 540 and 1080 lines
(540/675/810/945/1080) with 1080p output; handheld, between 540 and 720 (540/585/630/675/720) with 720p output. It goes down
one step when the GPU averages more than 30 ms per frame (at most one change every 5 s) and up one step at a time after 3 s
with room to spare. The upscaler and SMAA are off in the included settings.

**Clocks:** the base is the system's own clocks (or your sys-clk/HorizonOC profile); the port does not lock them. If another
tool keeps changing them, the port's boost pauses and respects it. In handheld, OFFICIAL GPU BOOST and BOOST WITH RAM 1600
(both on by default) use the console's official mode, GPU 460 MHz + RAM 1600 MHz; docked, they do nothing.

**CPU BOOST / GPU BOOST** (menu; CPU 0/1224/1428/1581/1785, GPU 0/614/768; included settings: CPU 1428, GPU 614): only under
load (the game's busiest core at ≥ 90 % or the GPU at ≥ 99 % for 1 s, or below ~24 fps), checked again every 3 s, and they turn
off by themselves. With dynamic resolution on, the GPU boost waits until the resolution is already at its lowest step, and
the resolution does not go up while the boost is on.

**LOAD BOOST** (on): while the game waits for shader compilation, the CPU goes to 1785 MHz (system FastLoad) until the shaders
are ready. If your console has an external overclock set up, the system may use that setup's own maximum boost clock
instead, which can be higher than 1785 MHz.

## Building from source

Not needed to play. To build: Windows with the renut_nx_ultimate_base toolchain (Python, CMake, Ninja, LLVM, devkitPro), with
the portable toolchain folder in the `LP2_TOOLCHAIN` environment variable (see `tools/lp2_env.bat`), and your own disc dump
(`default.xex` SHA-256 `7f8c9f8cace2eb721b8fe1c2192be77d7db6e9c0197dad03c1420d012a0813c4`, Title ID `434307ED`, version
0.0.0.2, XDK 2.0.9328, no title update). The release NRO is a PGO + LTO build. See [docs/building.md](docs/building.md) (the
base's documentation).

## What's in the code

| Folder | Contents |
| --- | --- |
| `app/` | App and game layer: codegen manifest, Direct3D hooks remapped to Lost Planet 2's XDK, reNut adjustments for the game, port menu, Chinese (`app/src/lp2_zh.cpp`) and settings. |
| `sdk/` | ReXGlue SDK with the base's Horizon (Switch) layer and the network code (`sdk/src/kernel/xam/netplay`). |
| `shaders/` | The base's shader translator (XenosRecomp). |
| `tools/` | Codegen and passes over the generated code, build, diagnostic censuses and the NRO icon. |
| `dist/switch/` | What goes to the SD card besides the NRO (`lp2-nx/lp2_padrao.toml`). |
| `docs/` | The base's documentation and the screenshots (`screenshots/`). |

## Screenshots on the Switch

Taken on a physical Switch during testing, with the port's FPS counter on (top left corner).

![Campaign menu](docs/screenshots/lp2-menu.jpg)
![Snow, with the mechs](docs/screenshots/lp2-snow.jpg)
![Getting into a VS](docs/screenshots/lp2-vs.jpg)
![Fighting Akrids in the jungle](docs/screenshots/lp2-jungle.jpg)
![Jungle, with the Chinese translation](docs/screenshots/lp2-chinese.jpg)

Videos recorded on the Switch are in the [GBAtemp thread](https://gbatemp.net/threads/release-lost-planet-2-for-nintendo-switch-lp2-nx.687804/).

## Contributing

Tests, suggestions and pull requests are welcome. [Issues](https://github.com/ramonDias07/LP2-nx/issues)

If you find the project useful, leave a star on GitHub to follow the repository.

## Support

If you enjoy my work and want to support me:

[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/houndbrramon)

## Legal notice

This is an unofficial, non-commercial fan project. It is **not affiliated with, sponsored or endorsed by** Capcom, Microsoft
or Nintendo.

- *Lost Planet* is a trademark of Capcom.
- *Xbox 360* is a trademark of Microsoft Corporation and *Nintendo Switch* is a trademark of Nintendo. The names appear here
  only to indicate compatibility.
- This repository **does not distribute** the game, its executables, data files, audio, video, textures, shaders, recompiled
  code or keys. The game files and shaders are generated on your PC from your own disc. You need a legally acquired original
  disc and a dump you made yourself. Do not ask for or share files or NROs that contain game data.
- Rights holders with a concern can open an [issue](https://github.com/ramonDias07/LP2-nx/issues), and the material will be
  reviewed or removed promptly.

## Licenses

This port's code is under GPL-3.0, the same as renut_nx_ultimate_base. Third-party components keep their licenses (see
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)). GPL-3.0 applies only to the code in this repository and does not cover the
original game or data extracted from it. The dump, game executables, generated recompilation, derived shaders and caches,
saves and generated NROs stay on the PC of whoever builds it.
