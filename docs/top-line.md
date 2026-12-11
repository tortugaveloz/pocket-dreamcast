# The first line of the 240p picture (2026-12-11, branch `top-line`)

Report: in ChuChu Rocket (and Jet Set Radio, the settings screens: every 480i game) the picture's first line on the Pocket is wrong, "as if displaced".

**Cause: a field of the 480i frame that starts in the middle of a line has its V-blank end and begin in the middle of a line, so its data enable (DE) has a first
picture line of 375 pixels of 640 and one line after the picture of 265. It is the video path, not the rendering.** Fix: the picture's V-blank changes only between
lines (`gpu_spg`, +20 ALUTs). Not tried on the Pocket (no fit was made).

## 1. Evidence

**The frame buffer is right.** Frame bench (`tb_frame`, `chu2_cap88.pic1`, the ChuChu board with 40 mice; `make -C sim/soc frame FB=build_frame_tl FRAMEDEF="-GISP_L=1 -GMODVOL=0 -GYUV=2"`, then
`Vframe_top ~/dc-capture/chuchu/chu2_cap88.pic1 +mode=3 +png=out.vram`; the 320 x 240 picture is at `FB_W_SOF1` 0x200000, 1,280 bytes a row): row 0 is drawn whole (0 black pixels of 320;
the mean absolute difference to row 1 is 0.14 on the 5-bit scale, the same as rows 1-5 to their next rows: 0.13 - 0.14), the picture is complete and starts at row 0 (the board's dark border; no
displacement, no stale row). The video bench (section 2) then reads a buffer whose rows are complete and gets row 0's pixels in the right order and place; what is wrong is the DE around the line, not its data.

**The captures** (`tools/topline_capture.py`, HDMI capture of the Dock, 1280 x 720: 3 capture pixels for each of the 320 pixels of a line, 3 rows for each line). In every
capture of the ChuChu title (`pocket_now53 54 55 56 58 66` of the test rig, `~/night-captures/f11_chuchu_please_select_vmu`), the JSR title (`240p_jsr_title`) and
`pocket_now59`, capture rows 0-3 (the first line, 3 rows and the scaler's blend) have a dark run and the first full row is 4 (3 in one, 5 in one):

| capture | dark run in the first line (pixels of 320) | lit part | first full row |
|---|---|---|---|
| pocket_now66, 53, 59, 240p_jsr_title | x 0 .. 132 (132 - 133 px) | x 132 .. 320 | 4 (3, 5) |
| pocket_now54, 55, 56, 58, f11_chuchu_please_select_vmu | x 186 .. 320 (134 px) | x 0 .. 186 | 4 |

Every capture shows one of the two, 9 of 9, always at the same two places: the boundaries are 556 (+- 1) and 720 capture pixels, that is **132.5** and **186.7** pixels
of 320. The lit part of the first line is not the row's own: in the second kind (lit at the left), the first line best matches the row below it **shifted by 133 pixels**
(`pocket_now54`, `58`: +133; the other captures have a flat sky there, the shift is not measurable) - the right part of the row, shown at the left: displaced.
The bottom of every capture has its last 3 rows dark: that is the 240th line of the field, black on purpose (ChuChu's FB_R_SIZE is 239 lines; the game's own picture).

**The numbers are the DE's.** ChuChu's registers (`chu2_cap88.pic1.regs`): SPG_LOAD hcount 857 / vcount 524, SPG_CONTROL interlace, SPG_VBLANK `0x24` .. `0x204`
(half lines: an odd number of them a field, 525), VO_STARTX 164, VO_STARTY 18 for both fields, FB_R_SIZE 320 words x 239 lines, `rs_x = rs_y = 1`. The vertical counter
steps twice in a line, after pixel 428 and after pixel 857; a field that starts at the middle of a line (every other field) reaches `vc == 0x24` and `vc == 0x204` at pixel 429
of a line. `vid_de` is the column window (pixels 164 .. 803) and not V-blank, and V-blank changes there, so in that field:

* the first picture line has DE from pixel 429 to 803: **375 pixels** (375 / 2 = 187.5: the lit run 0 .. 186 of the captures; its content is the row's pixels from 265 on:
  the right part, 132.5 pixels in);
* the line after the picture has DE from 164 to 428: **265 pixels** (265 / 2 = 132.5: the dark run 0 .. 132);
* the field has 241 DE lines, the others 240; the lines of both fields have the same hsyncs.

The two kinds of capture are the two fields: the odd field's first line is short and the scaler puts its pixels at the left (the first kind); in the field that follows the 265-pixel
line the picture's first row is shifted right by those 132 pixels (the dark run at the left, the row's first 188 pixels after it: the second kind). I could not see inside the scaler:
this second step is the part that is inferred (the same two numbers, 132 and 187, and the row shifted by -131 in `53` and `240p_jsr_title`). Each capture is one of the two fields at
random, which is why all the nine have it.

## 2. The bench (it fails without the fix)

`sim/gpu/tb_topline.cpp` (`make -C sim/gpu topline`; `build_topline/Vgpu_video +fields=12`): `gpu_video` with ChuChu's registers, `rs_x = rs_y = 1`, the release's `XSH = 4`, a frame
buffer whose every pixel says its row and column, a video memory with latency (`+lat`, `+rdy`, `+gap`, `+busy +every`); each field's DE lines are taken and compared to the buffer (240 lines of 640,
each source pixel twice, the 240th black).

| | even field | odd field |
|---|---|---|
| before | 240 lines of 640, all right | **241 lines: line 0 has 375 pixels (first pixel = source column 132), line 240 has 265** |
| after | 240 lines of 640 | 240 lines of 640 |

Before: `FAIL` (`field 4 (vid_field 1): 241 data-enable lines, 240 expected`, `picture line 0 ... differ`, 4 of 10 fields). After: `PASS`, also with a slow memory
(`+lat=20 +rdy=50 +gap=10`) and a channel taken for 5,500 clocks at every line (`+busy=5500 +every=1`).

## 3. The fix

`rtl/gpu/gpu_spg.sv`: the picture's vertical blanking (`o_vbl`, and `blank_n` that blanks the colour) is decided once a line, at its first pixel, as the state **after the line's
half-line step** (the line is blanked if the V-blank is on at the end of it). Two registered compares of the next vertical count with SPG_VBLANK's two values (`vc_nx`, `f_vbs1`, `f_vbe1`),
one flag for the line's first pixel (`ls_q`) and the held value (`vbl_l`). Without interlace nothing changes (the count steps only at the line's start: `vbl_m = vbl_n`); an interlaced field that starts at a
line's start (the even field) is unchanged too. The status register and the interrupts keep the half lines (`vbl_n`): the console's CPU sees what it saw.

Cost, `tools/area_map.sh` (synthesis only, no fit): `gpu_spg` 210 -> 230 ALUTs (+4 registers), the whole core 27,378 -> 27,390 ALUTs (+12 in all; the other entities move by +-1). Without the wrap of the
count (`vc_nx = vc + 1`, wrong only when SPG_VBLANK holds 0 or the value after the last): `gpu_spg` 221 (+11), core 27,381; not taken, so that the model of the bench stays exact. Timing: two 10-bit
compares behind registers, the enable is 3 clocks apart; nothing near the critical paths.

## 4. Other checks

* `sim/gpu` `tb_video` (the random settings and the console's modes against `video_model.h`; the model has the same rule now): the **de** and **rgb** kinds are clean in 12 seeds x 300
  settings (with the compare of `vbl_m` taken out: 38,000 differences of `de`: the bench sees the change). The full run passes with `make video_nc` (the 888 packed mode, which the release leaves out) seeds 1 - 8 and 21.
  Before this work `tb_video` already failed on the tree for two reasons that are not this change: `pic_de` is not reset (the first 640 pixels after a reset compared the old window: now skipped in the bench,
  `de_from`), and the picture pixels differ for the 888 packed configurations without `NO_CUTS` (`make video_nc`). `+kinds=1` prints the errors by kind.
* `sim/spg_eq/run.sh` (the old two generators against the new one, 20 M clocks x XSH 4, 3, 0): 0 differences; `blank_n` and `o_vbl` are not compared any more (they change in whole lines now).
* Not run: the Pocket (see below), the BIOS boot simulation (nothing it sees changed: `status` and the interrupts are identical in `spg_eq`).

## 5. On the Pocket

The change is RTL, so it needs a build (a fit): the user decides. What to verify with a kit, in this order: (1) ChuChu's title and menus: capture rows 0-3 as lit as row 4 across
x 160 .. 1119 (`tools/topline_capture.py` finds no dark run); (2) JSR title, a 240p game and a non-interlaced game unchanged; (3) the picture does not move vertically between fields
(the odd field's first line is now the line the even field has, 3 capture rows, not half a line lower); (4) a BIOS date screen. If the dark run is still there with 240 full lines (the bench says the
DE is now the same in both fields), the scaler is reacting to something else in the odd field: its VS pulse also starts in the middle of a line (the next candidate: start VS and the odd field's
syncs at the line, which costs another compare; not done: the captures do not show it).

There is no experiment without a build: the DE is the core's.
