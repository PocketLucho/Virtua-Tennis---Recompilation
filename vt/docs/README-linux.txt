VIRTUA TENNIS - RECOMP for Linux x86_64 and SteamOS  (Made by Pocket_lucho with Claude)
======================================================================================

Static recompilation of Virtua Tennis (1999) and Virtua Tennis 2 (2001), Sega NAOMI, in one
program. If you want to support me: https://buymeacoffee.com/pocket_lucho

REQUIREMENTS: nothing to install. If the system has no C++ compiler, build_game.sh downloads a
portable one (Zig, ~45 MB) the first time, into this folder. No sudo needed.

SETUP
1. Copy your romsets to the "roms" folder: vtennis.zip and/or vtenis2c.zip.
2. Copy the NAOMI BIOS naomi.zip to the "data" folder (only the first time of each game and region).
3. Open a terminal in this folder and run ONCE:   ./build_game.sh
   It generates the code of each game it finds and compiles it into libvtennis_game.so /
   libvtenis2c_game.so. If you add the other game later, run it again.
4. To play:   ./VirtuaTennis.sh   (left / right in the launcher switches the game)

STEAMOS (Steam Deck / Legion Go S)
1. Switch to Desktop Mode (Steam button > Power > Switch to Desktop).
2. Extract the .tar.gz (for example to ~/Games/VirtuaTennis-Recomp) and copy the ROMs and the BIOS.
3. In the file manager, inside the folder: right click > "Open Terminal Here" and type:
       chmod +x build_game.sh VirtuaTennis.sh VirtuaTennis-Recompiled
       ./build_game.sh
4. Try the game with ./VirtuaTennis.sh
5. To play in Game Mode: in Steam (desktop) > "Add a Game" > "Add a Non-Steam Game" > Browse >
   VirtuaTennis.sh (filter "All Files").

This package contains nothing from the games. The lib*_game.so and data/*_boot_*.state files are
generated from your files: do not share them.

CONTROLS
  Arrows / stick         move           Z / pad A           shot
  X / pad B              lob            Enter / Start       START
  5 / Back               coin           F2 / F3             Test / Service
  Tab / Guide            menu           Alt+Enter           full screen
Keys and buttons: Settings -> Controls.

OPTIONS (Tab key)
- Game: in the launcher, left / right switches between Virtua Tennis and Virtua Tennis 2
  (the program opens again with the other game).
- Video: OpenGL, Vulkan or DirectX 11 graphics (Windows; usually faster on Intel), Widescreen
  16:9 (real 16:9 camera, 4:3 scoreboard and menus), FXAA antialiasing, internal resolution,
  smooth 2D, FPS, "Accurate transparency" (turn it off on slow GPUs such as Intel: much lighter).
- Slow computers: the first time you play the speed is measured; below 45 FPS accurate
  transparency is turned off and the resolution drops to 1.5x (1x if still slow).
- System: region (Japan, USA, Export, Korea; naomi.zip is needed the first time a region is
  used), language, updates.
- Online play: a match between two players (same version and romset on both sides).
- Cheats (pause menu): "Rival can't score" (makes it easy to clear the Arcade mode on Normal
  without losing a game and without continues, which unlocks Master / King) and "Start every
  game at 40".

UPDATES: Settings > System > Updates looks for a new version on GitHub, downloads and installs it
(settings and built games are kept). If the new version improves the game code, the menu
suggests Settings > System > Build the game code again.

TROUBLESHOOTING
- "The game code is missing": run ./build_game.sh.
- Boot problems: delete data/*_boot_*.state (recreated with naomi.zip).

GPL v2 license (born from Flycast; it now uses its own base, DC-PC-Base-comun). Source code:
https://github.com/PocketLucho/Virtua-Tennis---Recompilation
