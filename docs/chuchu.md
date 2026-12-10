# ChuChu Rocket! (USA): the missing mice (2026-12-10, branch `chuchu`)

Report: Puzzle mode, 1 player, stage 1: mice are missing from the board, and the other things drawn late in the picture
(the side panel with "Start Dash" / "Cancel", "stage 01", the "Available panels" strip, the cursor) come and go.

**Cause: the picture does not fit in the parameter area the game gave the tile accelerator, because this design's records are
fatter than the original's. Not a GPU cut.** Fix: the two areas of a frame share their memory (`pool` in `rtl/gpu/gpu_ta.sv`),
+10 ALUTs (Quartus synthesis of `gpu_top`, 11,371 -> 11,374 ALUTs in all, `gpu_ta` 2,810 -> 2,820).

## 1. How it was found

* Flycast (`~/dc-capture/fcp`, the patched interpreter of `tools/flycast_snap.patch`, USA boot ROM and flash of `~/dc-capture/xdg`) played
  with the keyboard to Puzzle / 1P / stage 1 (`/tmp/claude-1000/cc.sh`-style `xdotool`: Return = Start, x = A, d = Y, v = R trigger,
  c = B; a VMU in slot 1 is needed, the game asks for one first), `GP_DUMP_T` every 2 s of console time: `~/dc-capture/gfly/chu2/snapN`
  (N = 0..103; the board with the 40 mice standing: N 55 - 90, running: N 91 - 103).
* The whole-system RTL simulation (`sim/soc` `make snap`, the release macros plus `VMEM_OLD RING_LEAN`, without `TC_BLK`; stubs by
  `tools/snap_stub.py`, disc image by `tools/make_disc_image.py`; the frame buffer of this game is 0555 at `FB_W_SOF1`, not
  RGB565: `fb_png.py` needs the format) gives a board whose last row of mice (bottom right) and the whole translucent layer are
  missing in 88 and 60, as on the Pocket. `tb_snap +cap=` captures the picture (registers, TA stream, video memory at STARTRENDER)
  and `make frame` (`tb_frame`) replays it on the GPU alone in a minute: with the cuts of the release (`GPU_NOMODVOL`, `GPU_NOYUV`,
  `GPU_NO888P`, `GPU_NORCACHE`, `ISP_L1`, `TP16`, `RSCALE`) **and without any** (`ISP_L=2`, modifier volumes, YUV, no `RSCALE`): the
  same pictures, the same mice missing. So no cut.
* The TA stream is complete: Flycast's per-picture count (`ta=` in its log, 338,912 bytes = 10,591 store-queue bursts in snapshot 88)
  equals the captured stream (677,824 bytes of 16 = 338,912). Reading `TA_ITP_CURRENT` after the stream (`tb_frame` prints
  it now) gave `0x4af700` = `TA_ISP_LIMIT` in every heavy picture: the TA stopped keeping triangles at the game's limit.

## 2. Cause

The game's two areas for a frame (Katana's layout, identical in Jet Set Radio, MvC, Bangai-O and ChuChu: `TA_ISP_BASE`
.. `TA_ISP_LIMIT`, then 256 bytes, then `TA_OL_LIMIT` .. `TA_NEXT_OPB_INIT` = `TA_OL_BASE`, the object lists' grown blocks going down,
`TA_ALLOC_CTRL` bit 20) are sized for the original's parameter format (a strip's shared words and a vertex of 24 bytes: 50 - 70 bytes
a triangle). This design's record is **128 bytes a triangle** (16 beats: 4 for the ISP, 12 for the TSP: all of them used, the plane
parameters are solved in the TA). ChuChu's stage-1 board with 40 mice is 6,651 triangles (6,491 kept; each mouse is about 145 triangles):

| | bytes |
|---|---|
| ISP area (`0x400000` .. `0x4af700`) | 718,592 = **5,614 records** |
| object-list grown blocks (`0x4af800` .. `0x4d0c80`) | 133,248, of which this picture uses 25,600 |
| the picture's records | 6,491 x 128 = 830,848 |

After the 5,614th record every triangle is dropped (`kill_box`: `itp >= TA_ISP_LIMIT`): the last objects of the opaque list (the
last row of mice) and of the translucent list (the side panel, texts, cursor: the translucent list follows the opaque one in the
stream, so it goes first in a heavy picture). 133 KB of object-list room, 82 % of it unused, sat next to a full parameter area.

## 3. Fix

`gpu_ta.sv`, "the shared parameter pool". When the registers have the Katana layout (`r_alloc_down` and
`TA_OL_LIMIT` less `TA_ISP_LIMIT` at most two 128-byte blocks) the two limits are replaced by the two pointers meeting:

* a record is kept while it ends below the lowest grown block: `itp < next_opb[20:5]` (`lim_i`);
* a grown block is taken while it lies above the last record: `next_opb - n >= itp * 32 words` (`lim_o`, in `nb_ok`).

Any other layout (OL growing up, a gap between the areas, `TA_ALLOC_CTRL` bit 20 clear) keeps the game's two limits unchanged. The
area is the game's own (inside `TA_ISP_BASE` .. `TA_NEXT_OPB_INIT`), the other buffer set of a double-buffered game is not touched.

Result on ChuChu (frame bench, release configuration): snapshot 88: 6,481 of 6,491 records (10 dropped: the pool is 855,168 bytes, the
picture needs 856,448), every mouse, the side panel, the strip and the cursor drawn; snapshot 60 and 93 the same (all kept).

## 4. Area

`quartus_map` of `gpu_top` (L=1, MODVOL=0, YUV=2, RSCALE, TP16, GPU_NO888P, GPU_NORCACHE, area technique), no fit: `gpu_ta` 2,810 ->
2,820 ALUTs (+1 register), `gpu_top` 11,371 -> 11,374. The two limit muxes disappear into the carry chains of the compares; the pool
flag is a 16-bit difference against 2. Expect about +5 ALMs; no saving elsewhere was needed.

## 5. What is left

The pool is 855,168 bytes = **6,681 records** whatever the game does. ChuChu's 4-player battle demo has pictures of 7,400 - 7,700
triangles (snapshots 10 and 13 of `gfly/chu3`: the pointers meet at 6,468 records), which still lose about 10 % of the last
triangles. The original needs about half the bytes a triangle, so the true fix for those is a smaller record. Where the bits are
(measured on this design's record: 16 beats, 4 for the ISP, 12 for the TSP, `tsp_front.sv` header): the TSP's 12 beats hold about 630 bits of
fields in 768 (words 64, plane parameters 192, UV 139, base / offset colour 64, colour deltas 144), the last two beats (the offset
colour's deltas) are zero in a polygon without an offset colour, which is every triangle of the ChuChu pictures seen (92 % opaque
gouraud textured, 7 % translucent, nothing with an offset colour). A 112-byte record for those (14 beats) would need the walker's two
addresses (`{blk, 4'b0000}` in `gpu_olw`, the tag `{blk, 2'b00}`) and the object-list entry's 16-bit block index in 16-byte units, and
the TSP front's 12-beat read (the two extra beats are read, unused, when there is no offset colour); 96 bytes (3 quads) needs two
beats more folded into spare bits. Not done: it changes the TA's emission, the walker, the entry format and the front's parse, for 12.5 % /
25 % more triangles.

## 6. Verification

* ChuChu stage 1: whole-system simulation of snapshot 88 with the fix: side panel, strip, all 40 mice (compare with Flycast's own screenshot
  of the same board; `~/dc-capture/chuchu/compare_stage1.png`: before | after | Flycast). Frame bench, release configuration:
  snapshots 88, 60 (6,481 / 6,485 records kept of 6,491 / 6,492), 93 (all 5,907 kept, 5,614 before): complete pictures.
* `tb_ta` (`make ta`, `make tan`): seeds 1 - 30 PASS; the bench has a Katana-layout case now (`tb_ta.cpp`, areas that meet in the
  middle, `ta_model.h` `pool()`), and the model with the pool switched off fails seed 3. Three new mutations (`ta_pool_isp`,
  `ta_pool_ol`, `ta_pool_gap`, `tools/gpu_mutations.txt`) are caught; `ta_isp_limit`'s pattern follows `lim_i`.
* `gputn` / `gput` `+ta=1` `+walker=1` seeds 1 - 14: output byte-identical to the tree before (seeds 5 and 8 `+walker=1`, and `gput` `+ta=1` seed 5, fail
  the video read-out check in the tree before as well). `tb_isp` L=1 seeds 1 - 2 PASS. `tools/regress.sh quick` PASS.
* Jet Set Radio (snapshots 9 and 13, GPU-alone replay, release cuts): video memory byte-identical to the tree before (those pictures stay
  far from the limit, pointers `0c2c80` / `0b8300` of `0x10f700`).
* BIOS boot, 100 M clocks, the recipe's whole-system macros (`make bios FIPR_SER=1`, release macros without `TC_BLK` / `RSCALE` plus
  `VMEM_OLD RING_LEAN NODIV4 NOPREF NOFPUOV`): log byte-identical to the tree before (last pc `8c0db2a0`, 13,499,956 pixel enables, 9,211,540 with DE, 60 V-syncs, 1,372,033
  video-memory writes, 0 chip errors).

## 7. The fit

The CPU netlist is unchanged. From the worktree:

    AUDIO=1 MACROS_DROP="TC_BLK" MACROS_ADD="VMEM_OLD RING_LEAN" VQM_REUSE=/tmp/dc-ringdpad-timing-vqm/sh4_cpu.vqm tools/prof_fit.sh chuchu "NODIV4 NOPREF NOFPUOV" 841 842 843 844

Timing risk to look at: `gpu_ta`'s `nb_ok` (adder + compare, one mux level more in front) and `kill_box` (17-bit compare, one mux level).
