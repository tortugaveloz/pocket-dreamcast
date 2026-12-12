# ChuChu Rocket! (USA): the cursor and the actors twice as fast (2026-12-12)

Two patches of the game's own code (the cursor, section 1-3; the actors, section 4), applied by `tools/chuchu_speed_patch.py` or, for this disc, by the CHD page (section 5).

The in-game cursor (the arrow you place panels with: Puzzle, Stage Challenge, 4P / Team Battle) is slow. This is a patch of the game's own data, not of the
core: four float constants in `1ST_READ.BIN`. The tool `tools/chuchu_speed_patch.py` applies it to the user's own disc files; **nothing of the game is in the repository**
(the tool carries 32 bytes of the routine to find it, and the four constants).

## Where the cursor code is

`1ST_READ.BIN` (the game itself: 1,532,256 bytes, loaded as it is at 0x8c010000, unscrambled; `2_DP.BIN` is the Dream Passport web browser).

| address | what |
|---|---|
| 0x8c0174a0 | per-port input wrapper: turns the stick into digital direction bits (threshold +-78) and makes key-repeat "push" bits; this is what the **menus** use (hop from item to item, 6-frame repeat after 30 frames) |
| 0x8c0145a0 | cursor update of one player, called every frame by 0x8c0145ee (puzzle, stage challenge, battles): 0x8c014220 (move), 0x8c0143f0 (clamp to 0..180 x 0..135), 0x8c016442 (position -> tile) |
| 0x8c014220 | the movement. The cursor object (0x8c186cf4 + 20 x player: x float at +8, y at +16) is in board units, a tile is 15 (12 x 9 tiles) |

The movement, from the disassembly and checked in Flycast (`CC` write watch on the object, one write a frame at 59.95 Hz):

* **Analog stick**: `dx = stick_x * 256 * 9.0e-5` units a frame (`stick_x` = the signed 16-bit field at +28 of the controller record, -128..127, so up to 2.93 a
  frame); a component below the dead zone 0.09 (3.9 stick counts) is zero.
* **D-pad**: each frame a direction is held the target becomes the next tile's centre ((tile + 0.5) x 15) and the cursor moves 1.8 units a frame toward it; it has arrived
  when it is within 1.8 of the centre. A tap finishes the move to the next tile, a held key runs at 1.8 a frame (1.8 x 60 / 15 = 7.2 tiles a second).

## The patch

Four constants, all in the literal pool at 0x8c0143c8 (used by that routine only: no other instruction addresses them), multiplied by 2 (an exponent increment: exact):

| address | 1ST_READ offset | before | after | meaning |
|---|---|---|---|---|
| 0x8c0143c8 | 0x43c8 | `62 be bc 38` (9.0e-5)  | `62 be 3c 39` (1.8e-4) | stick scale |
| 0x8c0143cc | 0x43cc | `eb 51 b8 3d` (0.09)    | `eb 51 38 3e` (0.18)   | stick dead zone (twice, so it stays 3.9 stick counts) |
| 0x8c0143d0 | 0x43d0 | `66 66 e6 bf` (-1.8)    | `66 66 66 c0` (-3.6)   | D-pad "arrived" window, low edge |
| 0x8c0143dc | 0x43dc | `66 66 e6 3f` (1.8)     | `66 66 66 40` (3.6)    | D-pad step (and the window's high edge) |

The window grows with the step (a step as long as the window cannot jump over it), so the D-pad cursor can rest up to 3.6 units (a quarter of a tile) from a tile's
centre instead of 1.8; the tile it is in (position / 15) is the same one. Nothing else changes: the clamp to the board is untouched.

The menu cursors (mode select, "Select Players", ...) use the push bits of 0x8c0174a0 and a different object: **unchanged** (checked: no write to the cursor object on the
Select Players screen while moving).

## Applying it

The disc has 19 tracks, so the Pocket's files are the two joined areas (`make_disc_json.py` / the CHD page): `1ST_READ.BIN` is at LBA 548251 in the high-density area,
the second file. Only that file changes, on the SD:

    /Assets/dreamcast/common/ChuChu Rocket! (USA) (En,Ja,Fr,De,Es)/ChuChu Rocket! (USA) (En,Ja,Fr,De,Es) (Area 2).bin

    python3 tools/chuchu_speed_patch.py "ChuChu Rocket! (USA) (En,Ja,Fr,De,Es) (Area 2).bin"           # both patches, in place: three 2352-byte sectors are written
    python3 tools/chuchu_speed_patch.py "... (Area 2).bin" --out "... patched.bin"                      # or on a copy
    python3 tools/chuchu_speed_patch.py "... (Area 2).bin" --check | --revert                           # report / put the original back (--no-cursor / --no-actors: one patch only)

The CHD page (section 5) does the same while it writes the area files, so a disc converted by the page needs no tool. The tool also takes `(Track 19).bin` (Redump layout) or a `.dcimg`. The tool finds the sector by its bytes (no cue, no table), checks the sector is the original (or already patched),
writes the changed bytes and generates the sector's EDC and ECC again (the core's disc feed does not check them, Flycast does not either; the sector stays a valid mode 1
sector: the tool's generator reproduces the stored EDC/ECC of the untouched sector bit for bit). JSON, table (`.tbl`) and the other file are not touched; the memory card is the
game's own. `--factor F` (1 to 4) gives another speed; only 2 was run. Byte offsets of the four cursor constants in `(Area 2).bin`: 1183666152, 1183666156, 1183666160, 1183666172
(in `(Track 19).bin`: 101642664, 101642668, 101642672, 101642684); mice / cats (`(Area 2).bin`): 1183677912 (2 bytes), 1183678048 (4 bytes); game speed table: 1184125228 (4 bytes); in `(Track 19).bin`: 101654424, 101654560, 102101740.

## 4. The mice and the cats at the console's pace

**Why they are slow on the core.** The game steps its logic **once for each frame it draws** (no time delta): the frame function 0x8c02c3aa runs the state handler, then the step 0x8c02c376 (every
task of the task list, the 88-byte records at 0x8c1d9b30 whose callback at +64 is the actor's update, then the collisions), then counts the frame. The loop (0x8c018380) waits for the vertical blank
(SDK 0x8c0fe980) and for 165,000 timer ticks, so a frame takes a whole number of vblanks: on the console this scene (stage 1, 40 mice) is drawn in one (Flycast: 15.4 of the 16.7 ms), so 60 steps a second;
a core that needs two vblanks for the frame (CPU / GPU slower than the console: docs/chuchu.md, docs/cpu-perf.md) gets 30 steps a second: **mice, cats and the cursor at half the speed**.
The cause is the frame rate, not a constant of the game. (A patch that runs the step twice a frame was tried and dropped: it costs CPU time on a core that is already short of it.)

**The game's own speed mechanism.** The actors' speeds come from two getters, `0x8c016b90` (mice, x 1.5) and `0x8c016bb0` (cats, x 1.0), over a record at 0x8c1ae8b8:
`speed = base (1.5 | 1.0) * f16 * (mode < 3 ? f12 : 1)`; `mode` (+0) is 3 in Puzzle (measured), below 3 in the battle modes; `f16` (+16) is the dash factor the game sets (0 while standing, 1.0 once the dash starts);
`f12` (+12) is the **Team Battle / 4P Battle "Game speed" option** (Options > Settings for 4P Battle and Team Battle: Slow 1 2 **3** 4 5 Fast, default 3; its default record is at 0x8c0cfd40, index 2):
the speed multiplier is the table at 0x8c075d6c, `0.25 0.75 1.0 1.25 4.0`, put in `f12` when a battle starts (0x8c016ad4). Fast (4.0) is the game's own maximum: 6 board units a step for a mouse, a tile is 15,
so the tile-centre logic (0x8c019880: if the step is longer than the distance to the tile centre, the actor is put on the centre and the cell's arrow / wall / hole is handled there) was made for steps that long.
The turn rate (`speed * 2730` angle units a step) and the "distance to centre" test are computed from the same speed: nothing else needs to change with it.

**The patch** (constants only, no extra work a frame; the speed option is not used in Puzzle and Stage Challenge, so it cannot be the vehicle there):
* mice: the constant 1.5 (0x8c016c50, 1ST_READ offset 0x6c50) -> 3.0: `00 00 c0 3f` -> `00 00 40 40`;
* cats: the instruction `fmul fr5,fr0` (x 1.0, 0x8c016bc8, offset 0x6bc8) -> `fadd fr0,fr0` (x 2): `52 f0` -> `00 f0`;
* Team Battle's "Game speed" table, entry 5 (Fast, 0x8c075d7c, offset 0x65d7c): 4.0 -> 2.0 (`00 00 80 40` -> `00 00 00 40`). The option keeps its meaning **relative to the new normal**: 3 is now twice the old normal;
  1, 2, 4 are 0.25, 0.75, 1.25 of that (0.5, 1.5, 2.5 of the old normal); 5 (Fast) stays at the game's maximum, 4 times the old normal (so 4 and 5 are closer than before: 2.5x and 4x instead of 1.25x and 4x).
Everything else (timers, countdowns, set-up waits, the frame counter, the HUD, the music, the cursor's own patch) is untouched.

**Checked in Flycast** (instrumented build: write watch on the collision list, whose 24-byte records hold every actor's x / z each step; `FCT_BRK` on the getters):
* Puzzle stage 1, unpatched -> patched: the first mouse's step 1.5 -> 3.0 units (59.95 steps a second in both: the frame still takes one vblank in Flycast); the first 40 cells of the route of **all 40 mice**
  are the same in both runs, and **every turn happens on a tile centre** (420 turns unpatched, 836 patched in the same 12 s, 0 off-centre in both);
* 4P Battle (P1 human, three computers, stage 1): mice 1.5 -> 3.0 and cats (a cat is on the board; its getter is called) 1.0 -> 2.0 a step;
* the option, patched game: Game speed 1 -> mice 0.75 a step (0.25 x 3.0), 3 (default) -> 3.0 (cats 2.0), 5 -> mice 6.0 and cats 4.0 = the unpatched game's own Fast;
* the tool and the page produce the same file from the real CHD (section 5), `--revert` returns the original byte for byte.
Not run: the Pocket, Team Battle itself (only 4P Battle: same getters and option), the other stages' special actors.

Not covered: actors that do not use the two getters (if any: not checked one by one); a scene the core draws at 60 fps gets mice and cats at twice the console's speed (the patch is the console's pace
when the core draws the game at 30 fps).

## 5. The CHD page

`web/patches.js` holds the table of known discs (this one: product MK-51049, title CHUCHU ROCKET, the IP.BIN fields the page already reads) with its patches (cursor, mice and cats, game speed table) as signature + edits; `disc.js` `exportDisc` passes
each data sector of the files it writes through the patcher (EDC/ECC regenerated with `ecc.js`), `app.js` shows "ChuChu Rocket! (USA, MK-51049) detected: cursor 2x, mice and cats 2x patch will be applied" when the CHD is read
(a checkbox in the options turns it off) and, when the files are written, "... patch applied (cursor, actors, game speed table)" or a warning naming the patch not found (another version of the game). Only this disc is in the table.
Tests: `node web/tests/test_patches.mjs` (synthetic sectors: detection, edits, ECC, idempotence, other code left alone, and the page against `tools/chuchu_speed_patch.py`),
`node web/tests/export_patched.mjs game.chd out [--nopatch]` (the page's export of a real CHD; checked on the author's ChuChu CHD: the three sectors (503259, 503264, 503454 of the area file) differ from the unpatched export and the tool applied to the
unpatched export gives the page's file byte for byte), `node web/tests/verify_chd.mjs game.chd` (unchanged: 62,816 hunks, 0 bad).

## How it was checked

* The patched copy differs from the original in the one sector (offsets above, plus its EDC/ECC); `--revert` gives back the original file byte for byte; in the joined area file
  1ST_READ.BIN read through the ISO 9660 directory differs from the original in exactly the 8 bytes of the table.
* Flycast (`tools/flycast_snap.patch` build plus a memory watch and a stick override), USA boot ROM, Puzzle stage 1, cursor x / y per frame (units a frame), unpatched -> patched:

| input | before | after |
|---|---|---|
| D-pad Right / Left / Down held | 1.800 | 3.600 |
| stick +100 counts | 2.304 | 4.608 |
| stick full (+127) | 2.926 | 5.852 |
| stick +6 counts (just out of the dead zone) | 0.138 | 0.276 |
| stick +3 counts (inside it) | 0 | 0 |
| D-pad taps | a tile | a tile (7 of 7 taps one tile, rests within 3 units of the centre) |

  The board's limits (0 and 180, 0 and 135) hold at the doubled speed, the game boots and plays from the patched disc. The routine does not depend on the core: the patched
  numbers are what the SH-4 gives per frame on any correct core.
* Not run: the Pocket. The patch is per frame: the cursor is twice as fast per frame, hence twice as fast per second on any core relative to the unpatched game on that same core,
  whatever frame rate the core reaches in the scene.
