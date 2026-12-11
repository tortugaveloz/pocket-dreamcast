# Sonic Adventure 2 (Europe): the level drew only the sky (2026-12-11, branch `sa2`)

Report: after a story is chosen (Hero), the 3D screens are wrong. **Cause found: vertices that are not numbers.** City Escape's pictures contain strips whose vertices are
x = +-inf, y = +-inf, z (1/w) = inf (about 660 vertices in 38 polygons in the picture below, a sky dome / far geometry with w = 0). The TA converted them with its saturating
float-to-fixed conversions (coordinates +-2^19 sixteenths of a pixel, depth the largest exponent): each such triangle covered the whole screen at the nearest depth and
hid the picture; what showed was one flat background colour (3 colours of dither). Flycast drops them (`core/hw/pvr/ta_util.cpp`, `is_vertex_inf`: NaN, |x| or |y| > 1e25, z > 3.4e37),
and so does `gpu_ta` now (commit of this file): a vertex with x or y exponent >= 211 or z exponent >= 252 (infinities and NaNs among them) drops the triangles it belongs to.

## How it was found

* Flycast (`~/dc-capture/fcp`, the patched interpreter of `tools/flycast_snap.patch`, European boot ROM and flash of the user's zips in `~/dc-capture/sa2xdg`, EU disc `/tmp/.../sa2`) driven
  by `xdotool` with the key presses timed on the console's own time (the `EV t=` lines of its log): Return x 2 at the title, `x` (A) at the memory-card screen, new file, 1P PLAY, HERO.
  `GP_DUMP_T` every 10 s of console time: the story's opening cutscene is guest 85 - 380 s (about 85 s after the START of a new game in the NTSC run), City Escape from 380 s.
  A PAL run (`-config config:Dreamcast.Broadcast=1 -config config:Dreamcast.Region=2`) first shows the game's own 50 Hz / 60 Hz / TEST screen (A on the middle ball = 50 Hz).
* `tools/snap_stub.py` (the EU flash has two stray bytes at 0x2aaa and 0x5555 that the stub's check refuses: erased in a copy), `tools/make_disc_image.py`, `sim/soc` `make snap` (this tree's
  `snap_top.sv` lacked the Maple ports of the `ports` merge: added), `tb_snap +cap=` and `make frame` (the release GPU parameters: `-GISP_L=1 -GMODVOL=0 -GYUV=2`; and the full GPU).
* Cutscene pictures (guest 100 s, 110 s, 190 s, 260 s: helicopter, Sonic falling, Sonic's face): rendered like Flycast's, release and full GPU identical to each other, 0 pixels change
  with the fix. 5,300 - 5,400 records of 6,350 - 6,700 triangles, far under the game's pool (`TA_ISP_LIMIT` - `TA_ISP_BASE` = 7,734 records).
* City Escape (guest 400 s, Sonic on the rails, 9,510 triangles, 7,524 records): **the whole picture was one flat blue** (release and full GPU alike): the ISP drew 439 K depth-passing pixels,
  but every pixel's tag was a screen-sized triangle with z = inf. `tools/ta_badverts.py <capture>` lists them. Replacing the strips that hold such a vertex by degenerate ones in the captured stream
  gave the street, Sonic, the HUD and the rings (3,481 colours); with the fix in `gpu_ta` the same capture draws the same scene plus the sky and the sea (3,806 colours, 4,153 pixels differ from the
  stripped stream because the fix drops only the triangles that touch a bad vertex, not whole strips).
* Tests: `sim/gpu` `tb_ta` (`make ta tan tasp`): the model (`ta_model.h`) drops the same triangles and the generator sends infinities, NaNs and huge numbers in 1 vertex of 48: seeds 1-6 and 11-14,
  PASS in all three builds; with the term removed from `kill` it FAILs (mutation). `tb_gpu` (`make gputn`) seeds 1-3 PASS. The captured cutscene pictures render byte for byte as before.

## Pictures of this game, for the record

TA stream sizes from Flycast (32-byte units a picture): opening cutscene 8.5 - 12.3 K, City Escape 11 - 24 K (the Pocket's records: 5.3 - 5.4 K in the cutscenes, 7.5 K at guest 400 s). The pool of
the heaviest level pictures (24 K units, about 14 K triangles) is more than the game's 7,734 records: **those need `TA_SPILL`** (docs/ta-spill.md); not measured here (the replay of such a picture takes
more than the 12 M clocks tried).

## Not checked on hardware, but suspect: the 50 Hz mode

The European game offers 50 Hz / 60 Hz at its first start (stored on the card). At 50 Hz it sets 625 lines (`SPG_LOAD` 0x270 / 0x35f), reads **271 + 1 lines a field** (`FB_R_SIZE`) from a picture drawn 480 lines
high, with `SCALER_CTL` = 0x387 (vertical scale 0.88: the PVR's scaler stretches 480 to 544 lines). The scaler is not built (docs/gpu.md 5g): `gpu_fbread` reads 272 lines of the 240-line half-size picture, the
last 32 lines are whatever the frame buffer holds below the picture, and the picture is not stretched. At 60 Hz (`SPG_LOAD` 0x20c / 0x359, scaler 0x401, 238 lines a field) there is nothing of the kind. What the Pocket
shows with 544 lines of data enable is not known (JSR EU runs 49.5 Hz, but JSR's snapshots in `~/dc-capture` are NTSC).
