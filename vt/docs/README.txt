VIRTUA TENNIS - RECOMP  (Made by Pocket_lucho with Claude)
=========================================================

Static recompilation of Virtua Tennis (1999) and Virtua Tennis 2 (2001), Sega NAOMI, in one
program. If you want to support me: https://buymeacoffee.com/pocket_lucho

SETUP
1. Copy your romsets to the "roms" folder: vtennis.zip (Virtua Tennis) and/or vtenis2c.zip
   (Virtua Tennis 2).
2. Copy the NAOMI BIOS naomi.zip to the "data" folder (only needed the first time each game
   and region starts).
3. Run BUILD_GAME.bat ONCE. It downloads the free llvm-mingw compiler (180 MB, first time
   only), generates the code of each game it finds from YOUR ROMs and compiles it into
   vtennis_game.dll / vtenis2c_game.dll (3 to 15 minutes each).
   If you add the other game later, run it again.
4. Run VirtuaTennis-Recompiled.exe. Left / right in the launcher switches the game.

This package contains nothing from the games: no ROM, BIOS, graphics, sound or code.
The *_game.dll and data\*_boot_*.state files are generated from your files: do not share them.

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
- "The game code is missing": run BUILD_GAME.bat (it builds the games you have).
- If the menu says the game code can be improved: Settings > System > Build again.
- Boot problems: delete data\*_boot_*.state (recreated with naomi.zip).
- If a graphics backend cannot start, the program uses OpenGL and writes why to data\graphics.log.

GPL v2 license (born from Flycast; it now uses its own base, DC-PC-Base-comun). Source code:
https://github.com/PocketLucho/Virtua-Tennis---Recompilation
