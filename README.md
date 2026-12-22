# VIRTUA TENNIS - RECOMP

A static recompilation of **Virtua Tennis** (Sega NAOMI, 1999) and **Virtua Tennis 2** (Sega NAOMI, 2001)
for Windows and Linux. Both games run from the same program; the launcher switches between them.
Made by **Pocket_lucho** with Claude. [Leer en español](README.es.md)

The games' SH-4 machine code is translated ahead of time into C++ (one function per basic block) and compiled
to native code. The rest of the NAOMI hardware (PowerVR2 graphics, AICA sound, JVS input, the cartridges: VT1's
315-5881 decryption chip, VT2's compressed M1 board) is emulated by the project's own runtime, the common base of
the NAOMI recompilations ([DC-PC-Base-comun](https://github.com/PocketLucho/DC-PC-Base-comun), the `base/`
submodule), shared with [Virtua NBA - Recomp](https://github.com/PocketLucho/Virtua-NBA---Recompilation) and
[The House of the Dead 2 - Recomp](https://github.com/PocketLucho/House-of-the-Dead-2---recomp). The project
started from [Flycast](https://github.com/flyinghead/flycast).

If you want to support me: https://buymeacoffee.com/pocket_lucho

## What you need

* Your own cartridge romsets (MAME naming), one or both:
  * **Virtua Tennis** / Power Smash: `vtennis.zip`
  * **Virtua Tennis 2** / Power Smash 2: `vtenis2c.zip`
* The **NAOMI BIOS** (`naomi.zip`): only for the first start of each game and region, to create a boot
  snapshot. After that, the games boot straight to the SEGA logo without it.
* Windows 10/11 x64, or Linux x86_64 (glibc 2.35+: SteamOS 3, Ubuntu 22.04 or newer, Fedora, Arch...).

**No game code, graphics, sound or BIOS is included in this repository or in the releases.**
The recompiled code is generated on your PC from your own ROMs (see below).

## Getting started (Windows)

1. Download the release zip and extract it.
2. Copy `vtennis.zip` and/or `vtenis2c.zip` to `roms\` and `naomi.zip` to `data\`.
3. Run **`BUILD_GAME.bat`** (once). For each game it finds it
   * downloads the free [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) compiler (180 MB, first time only,
     checked by SHA-256),
   * runs the game up to its entry point and decodes its program into C++ (~65,000 blocks, a few seconds),
   * compiles it into `vtennis_game.dll` / `vtenis2c_game.dll` (3–15 minutes each),
   * deletes the generated sources.
4. Run **`VirtuaTennis-Recompiled.exe`**. Left / right in the launcher switches the game.

If you add the other game later, run `BUILD_GAME.bat` again.

## Controls

| | |
|---|---|
| Arrows / left stick | move |
| Z / gamepad A | shot |
| X / gamepad B | lob |
| Enter / Start | START |
| 5 / Back | insert coin |
| F2 / F3 | Test / Service |
| Tab / Guide | menu (Resume, Reset, Settings, Cheats, Exit) |
| Alt+Enter | full screen |

Keys and buttons can be changed in Settings → Controls.

## Features

* Native performance (recompiled code, no JIT), cycle-exact fallback for anything not precompiled.
* BIOS-free boot from a snapshot per game and region (Japan, USA, Export, Korea), with a region selector.
* **Native 16:9**: every camera of both games renders the real wide view (Hor+), while the scoreboard and the
  menus keep their 4:3 proportions; the title screen is stretched.
* OpenGL 4.3, Vulkan 1.3 or DirectX 11 (Windows), FXAA antialiasing on top of supersampling (internal
  resolution), smooth 2D, FPS counter; a fast transparency mode and an automatic quality step for slow GPUs.
* Built-in cheats: "Rival can't score" (unlocks Master / King: clear the Arcade mode on Normal without losing
  a game), "Start every game at 40".
* Online play (lockstep), own launcher and menus in Spanish and English, button remapping, save states.
* Built-in updater (Settings → System → Updates).

## Getting started (Linux x86_64 / SteamOS)

Download `VirtuaTennis-Recomp-linux-x64.tar.gz`, extract it, copy the ROMs and the BIOS as above, then run
`./build_game.sh` once and play with `./VirtuaTennis.sh`. Nothing needs to be installed: if there is no C++
compiler (SteamOS), the builder downloads a portable one (Zig) into its own folder. On SteamOS do this in
Desktop Mode, then add `VirtuaTennis.sh` to Steam as a non-Steam game. See `README-linux.txt` in the package.

## Releases

Pushing a tag `v*` runs `.github/workflows/release.yml`, which builds both packages
(`base/tools/package_windows.sh vt`, `base/tools/package_linux.sh vt`) and publishes them as a GitHub release.
The updater looks for `VirtuaTennis-Recomp-win64.zip` / `VirtuaTennis-Recomp-linux-x64.tar.gz`: keep these names.

## Building from source

```bash
git clone --recursive https://github.com/PocketLucho/Virtua-Tennis---Recompilation
cd Virtua-Tennis---Recompilation
# Windows package (program + builder), cross-compiled from Linux:
LLVM_MINGW=/path/to/llvm-mingw-20251104-ucrt-ubuntu-22.04-x86_64 base/tools/package_windows.sh vt dist
# Linux package (see the script header for the apt dependencies):
base/tools/package_linux.sh vt dist
# just the program, for development:
cmake -S base/program -B build -G Ninja -DNAOMI_GAME_DIR=$PWD/vt -DCMAKE_BUILD_TYPE=Release && ninja -C build
```

Layout: `base/` is the common base (submodule, see its README); `vt/` is what is this program's own: `game.env`
(names, and `GAME_TITLES`: the two games), `game/game.cpp` (one profile per game: ROM sets, ROM board and key,
entry point, cheats, the widescreen camera patch and 2D rules), `seeds_<game>.txt`, `res/` (icon), `docs/`.

Technical documentation: [vt/docs/TECHNICAL.md](vt/docs/TECHNICAL.md). Development notes:
[vt/docs/STATUS.es.md](vt/docs/STATUS.es.md).

## Legal

* This project is licensed under the **GNU GPL v2** (inherited from Flycast, see `LICENSE`).
* It contains **no copyrighted material from Sega**: no ROM, BIOS, graphics, sounds, music or translated
  game code. The recompiled code (`*_game.dll`) and the boot snapshots (`data/*_boot_*.state`, which contain
  the BIOS and the game's memory) are generated locally from the user's files and **must not be redistributed**.
* `vt/seeds_*.txt` only list addresses of code entry points, used to guide the decoder.
* The program icon is an original drawing; the games' logos are not used.
* "Virtua Tennis", "Power Smash", "SEGA" and "NAOMI" are trademarks of their owners; they are used only to describe
  what this software is compatible with. This project is not affiliated with or endorsed by them.
* This is not legal advice. Dumping your own cartridge is the only way to obtain the ROM legitimately.
