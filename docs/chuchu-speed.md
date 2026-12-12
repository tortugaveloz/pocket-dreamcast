# ChuChu Rocket! (USA): a cursor twice as fast (2026-12-12)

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

    python3 tools/chuchu_speed_patch.py "ChuChu Rocket! (USA) (En,Ja,Fr,De,Es) (Area 2).bin"           # in place: one 2352-byte sector is written
    python3 tools/chuchu_speed_patch.py "... (Area 2).bin" --out "... patched.bin"                      # or on a copy
    python3 tools/chuchu_speed_patch.py "... (Area 2).bin" --check | --revert                           # report / put the original back

It also takes `(Track 19).bin` (Redump layout) or a `.dcimg`. The tool finds the sector by its bytes (no cue, no table), checks the sector is the original (or already patched),
writes the four constants and generates the sector's EDC and ECC again (the core's disc feed does not check them, Flycast does not either; the sector stays a valid mode 1
sector: the tool's generator reproduces the stored EDC/ECC of the untouched sector bit for bit). JSON, table (`.tbl`) and the other file are not touched; the memory card is the
game's own. `--factor F` (1 to 4) gives another speed; only 2 was run. Byte offsets of the four constants in `(Area 2).bin`: 1183666152, 1183666156, 1183666160, 1183666172
(in `(Track 19).bin`: 101642664, 101642668, 101642672, 101642684).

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
