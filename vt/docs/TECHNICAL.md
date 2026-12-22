# Technical overview

Virtua Tennis and Virtua Tennis 2 run on the common NAOMI base (`base/`, DC-PC-Base-comun): runtime, code
generator, program, menus, online play, updater. `vt/` holds what is this program's own.

## Games (titles)

| Title (id) | Game | ROM board | Entry point | Program |
|---|---|---|---|---|
| `vtennis` | Virtua Tennis / Power Smash (1999) | M2 with the 315-5881 decryption chip (key 0x2803EB15) | 0x0C021000 | 4 MB from 0x0C020000 |
| `vtenis2c` | Virtua Tennis 2 / Power Smash 2 (2001) | M1, compressed and encrypted DMA (key 0x2D2D4743) | 0x0C021000 | 4 MB from 0x0C020000 |

`vt/game/game.cpp` defines one `vnba::game::Profile` per title; both list the two titles (`titles`,
`titleCount`) and `profile()` returns the current one (`vnba::game::titleIndex()`). The program picks the title
at start (`VNBA_TITLE`, else `title=` in `vnba.ini`, the last one played); left / right in the launcher saves the
other one and starts the program again. Each title has its own module (`<id>_game.dll` / `lib<id>_game.so`),
boot snapshots (`data/<id>_boot_<region>.state`) and save state slots.

VT2's mask ROMs are word-interleaved pairs (`RomLoad::InterleavedWord`) and the program EPROM window is copied
(`RomLoad::Copy`), as in MAME. The base's ROM board (`base/core/vnba/naomi/vnba_naomi.cpp`) implements the
315-5881 (PIO reads at 0x4001FFFE, `vnba_5881.cpp`) and the M1 decompression (DMA from an offset without bit 29).

## Pipeline

```
vtennis.zip / vtenis2c.zip ──► the program boots the title (BIOS once, then boot snapshot)
                 │  at the entry point 0x0C021000 the program is in RAM
                 ▼
          base code generator: seeds (vt/seeds_<id>.txt) + code pointers + prologues
                 │  C++ in builder/gen, compiled by build_game.sh / build_game.ps1
                 ▼  (one pass per title whose ROM is in roms/: GAME_TITLES in vt/game.env)
          vtennis_game.dll / vtenis2c_game.dll   (lib*_game.so on Linux)
```

## Widescreen (native 16:9)

* Every 3D camera of both games is set up from a literal pool holding the far plane (3000, or 300 for the
  player-select cameras), the near plane and the aspect ratio 4/3. Every 4/3 constant found within 12 bytes of
  such a far plane is replaced with 16/9, so the game projects and culls a real 16:9 view. The program is
  rescanned periodically because some pools are written later.
* The frontend stretches the 640x480 frame by 133 %. The base renderer (`base/core/vnba/render/vnba_ta.cpp`) squeezes the 2D layer back by 0.75
  around x = 320: sprites, and flat polygons (constant depth: score panels, menu frames) through the polygon hook.
* Full-screen 2D pictures are extended with their edge texel column; full-screen layers positioned through the
  (now 16:9) camera, such as the attract-mode blur, are widened back to the whole frame.
* The title screen (`vnba_sprite_hook`, `vnba_ta_frame_hook` in `vt/game/game.cpp`) is detected by its background tiles (sprites at depth 2.2222, opaque or translucent while
  fading in) and drawn unsqueezed (stretched). The decision is carried to the next frame because the tiles are
  sent after the logo; an opaque full-screen layer in front of the tiles (the parental warning) cancels it.

## Cheats

Per title in `vt/game/game.cpp`. Score structure, points index 0..3 (0/15/30/40):

| | Player points | Rival points |
|---|---|---|
| Virtua Tennis | 0x0C305E1C | 0x0C305E20 |
| Virtua Tennis 2 | 0x0C23D258 | 0x0C23D25C |

In Virtua Tennis 2 the games are at 0x0C23D250 (player) / 0x0C23D254 (rival) and the deuce/advantage state at
0x0C23D260. *Rival can't score* writes 0 to the rival points every frame; *Start every game at 40* writes 3 to the
player points.

## Testing

`VNBA_TITLE=<id>` selects the title; `VNBA_NOLAUNCHER=1`, `VNBA_SHOT=<frames>:<prefix>` and the other test
variables are the base's (see `base/README.md`).
