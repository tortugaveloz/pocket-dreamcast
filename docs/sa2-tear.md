# Sonic Adventure 2, City Escape: the bottom-left of the picture shows another frame (2026-12-12, branch `sa2bl`)

Report (Pocket, kit fitnextc-1321): in City Escape the bottom-left part of the picture is jagged, "as if some frames lag behind" there.

**Cause: the V-blank-in interrupt came in the middle of the picture, and the game swaps the frame buffers and starts the next render in that interrupt.** Not the SA2 ground
fix and not the first-line fix: the same in the tree before both (8698bf0 + the first-line fix, `ef8ff7d`); the ground fix only made it visible (the street now has texture, the flat
blocks hid the difference between two frames).

## Evidence (simulation of the whole console, `tb_snap` on the SA2 snapshot `snap54` of City Escape with the EU disc; the video output's pixels are written one PPM a field, `+disp=<dir>`)

* The game's V-blank-in handler writes FB_R_SOF1/2 (the buffer that was just rendered) and FB_W_SOF1 (the other one) and STARTRENDER within 1,500 clocks of the interrupt. SPG_VBLANK_INT of this game
  is `0x00150104`, SPG_VBLANK `0x00240204` (KallistiOS's values for 480i). `gpu_spg` took all of them as half lines of the interlaced count (`vc`), so V-blank-in came at `vc` = 260 = **line 130 of the field,
  display line 146** (`lc`, with the picture's 240 lines at 18 .. 258), in the middle of the picture. The CPU's frame is further 32 half lines behind the picture's after a frame with the extra
  lines (XSH, AXSH), so in this run it was at `vc` = 292.
* The display is still reading, for the rest of that field, the buffer the render now draws into. The render walks the tiles by columns (`DUMPT` in `tb_frame`: the left column of tiles finishes in the
  first 200 K clocks, the next ones 200 K clocks apart, the last column after 2.4 M clocks), so the **left tiles of the lower rows** are the new picture while the rest of the lines are the old one:
  the field in which a render starts differs from the field before it (the same buffer) in 4.4 % of its pixels, **all of them in the left half of the lower tile rows** (tile rows 5-7: 5 %, 12 %, 17 % of the
  row; the left half of the bottom third: 26 % of its pixels, the right half 0 %), and the next field shows the whole new picture. One field of the six of this snapshot (the picture rate is 10 a second here), more often
  in the game at its normal rate. The tree before the ground fix does the same (3.7 %). 0 late pixels in the read-out in the whole run (the FIFO and the memory are not the cause).

## Why the interrupt line is a field line

KallistiOS writes SPG_VBLANK_INT = `0x00150104` for 240p NTSC, where 260 is the line just after the picture (V-blank from 260; 262 lines) and the same value for 480i NTSC, whose SPG_VBLANK is `0x00240204`, twice the
240p values (`0x0018 .. 0x0104`): the V-blank registers count the 525 lines of the interlaced frame, the interrupt lines the 262 of a field. Taken as half lines, V-blank-in would fall in the middle of the
picture and V-blank-out (`0x15`, 21) before the V-blank's end (36), which no game could use: with 260 whole lines V-blank-in is two lines after the picture, as in 240p. (From the game's registers, not from a description of the hardware.)

## The fix (`rtl/gpu/gpu_spg.sv`, about +20 lines)

* With interlace the V-blank-in / out interrupts compare the count with twice SPG_VBLANK_INT's values (`vin_c`, `vout_c`): the picture's counter and the CPU's lengthened one. Without interlace nothing changes.
  Now V-blank-in is at line 260 of the field (`lc` = 260 in the run above), two lines after the picture, V-blank-out at line 21.
* The CPU's count (the second one of XSH / AXSH) falls behind the picture's by 32 half lines in every frame with the extra lines and never came back, so the interrupt could land anywhere relative to the picture
  after a boot with several of them (the movie player of SA2 and the BIOS poll SPG_STATUS). A frame without the extra lines now ends with the picture's field (`xrelock`): that one frame is shorter by the
  lag, then the CPU's frame is in step with the picture again. The frame that is cut short has not reached the V-blank-in line, so its interrupt comes at its end (the picture's end) instead of being lost
  (`xvin_s`): the interrupts per picture field are 1, 1, ..., 2 (that one), 1, 1.

## Checks (simulation)

* Whole console on `snap54` (`tb_snap +disp=<dir> +regw=1`, the EU disc, the Pocket's CPU and memory timing), pictures of the video output compared field by field. Before (tree with or without the ground fix): in each picture the field in
  which the render starts differs from the field before it in the **lower-left tiles only** (3.4 - 5.7 % of the pixels, 20 - 40 % of the left half of the lower third, 0 % elsewhere) and the next field has the whole new
  picture. After: every field is either the old picture or the new one (the fields that differ from their predecessor differ in 86 - 99 % of the pixels, none in 0 .. 85 %); V-blank-in at line 260, STARTRENDER
  1,500 clocks later, 0 late pixels of the read-out in 40 M clocks.
* `sim/spg_eq/run_irq.sh` (`tb_irq.cpp`, `gpu_spg` alone, XSH 4, 480i and 240p registers, 0 / 3 / 7 frames with extra lines): V-blank-in at line 260 and V-blank-out at line 21 of every field after the relock, no
  interrupt lost: PASS; the tree before this change FAILs it (55 of 60 fields).
* `sim/gpu` `make video_nc` + `tb_video` seeds 1-6 and 21: PASS (`video_model.h` takes the interrupt lines as field lines when interlaced); the old RTL FAILs the new model. Plain `make video` fails as before this work (the 888
  packed mode, see docs/top-line.md).
* `sim/spg_eq/run.sh` (the old pair of generators against `gpu_spg`) now reports differences: the interlaced interrupts and the relock are what changed (every other output is the same).
* BIOS, 60 M clocks: the same boot (same video: 8,099,956 pixel enables, 5,529,232 with DE; 0 SDRAM errors; the same spin loop at the end), JSR attract (snap9, 90 M clocks, `tools/jsr_bench.sh`): the picture period is 100.1 ms (6 V-blanks) in both trees from the second picture on (the first one after the snapshot's restart is 116.8 ms after the change, 100.1 before: the restart's phase, not a rate).
* Not run: the Pocket, a Quartus fit (RTL change: two 10-bit compares of constants selected by registers, `xrelock`, one flag; nothing near the critical paths, but a fit is needed to see it on the Pocket).

## Not changed / to watch

* SPG_HBLANK_INT's line (mode 0 compares `vc` with it) is still taken as a half-line count when interlaced; no game here uses it.
* The game now sees V-blank-in about 130 lines later in the field (the field's whole picture is shown first): a game that does its per-frame work after the V-blank-in interrupt has less time before the picture's top: the
  same as the console's (20 lines of V-blank between the interrupt and the picture's first line) and the CPU's extra lines (XSH) still lengthen the frames that poll SPG_STATUS.
