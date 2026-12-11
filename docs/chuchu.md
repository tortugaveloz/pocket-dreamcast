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

## 8. A full pool degrades, it does not lose the end of the picture (2026-12-11, branch `chuchu2`)

**Superseded (2026-12-11, branch `ta-spill`): the graceful overflow described here (`OV_SOFT`, `ov_lvl`, the zone) was removed when `TA_SPILL` came (docs/ta-spill.md): a full pool now spills into memory the game cannot see instead of dropping the smallest triangles. This section is the record of what it did.**

Report from the Pocket with the pool kit: the mice are back, but in the heavy pictures the cursor and the mouse at the bottom right blink. The
pool of section 3 is 855,168 bytes whatever the game sized (6,681 records less the object lists' blocks), and **the heavy pictures need more**.

### 8.1 The count (frame bench `tb_frame`, release configuration, TA stream only; `tools/pool_table.sh`)

The stress test is Puzzle 1P, **stage 8 "Lots of mice"** (about 70 mice standing; Flycast snapshots `~/dc-capture/gfly/chu4`, stage 8 reached with
`xdotool`: Start, VMU A1, Down x3 + A (Puzzle), Down Right Right + A (stage 8); `tb_snap +cap=` with `+cycles=6000000`: a picture of this size
needs more than 2.7 M clocks to reach its STARTRENDER). Flycast's own per-picture count: 417,600 bytes of TA stream a picture (13,050 bursts)
against 338,912 for stage 1.

| picture | triangles | records stored before | dropped at the limit before | record bytes + object-list bytes | pool | margin |
|---|---|---|---|---|---|---|
| stage 1, snapshot 60 | 6,642 | 6,485 | 7 | 830,080 + 25,088 | 855,168 | 0 (full) |
| stage 1, 70 | 6,649 | 6,484 | 4 | 829,952 + 25,216 | 855,168 | 0 |
| stage 1, 75 | 6,648 | 6,483 | 5 | 829,824 + 25,344 | 855,168 | 0 |
| stage 1, 80 | 6,653 | 6,482 | 4 | 829,696 + 25,472 | 855,168 | 0 |
| stage 1, 88 (the worst) | 6,651 | 6,481 | 10 | 829,568 + 25,600 | 855,168 | 0 |
| stage 1, 95 (mice running) | 5,686 | 5,472 | 0 | 700,416 + 22,016 | 855,168 | 132,736 |
| **stage 8, 25 (standing)** | **8,136** | **6,465** | **1,479** | 827,520 + 27,648 | 855,168 | 0 |
| **stage 8, 32 (standing)** | **8,146** | **6,464** | **1,529** | n/a | 855,168 | 0 |
| 4P battle demo, 10 | 7,462 | 6,462 | 672 | 827,136 + 28,032 | 855,168 | 0 |
| 4P battle demo, 13 | 7,691 | 6,460 | 972 | 826,880 + 28,288 | 855,168 | 0 |

What a picture needs with no limit at all (`tools/ta_nolimit.py`: the records go to a hole of the capture's video memory, the pool is off): stage 1 (88)
**6,491 records, 856,448 bytes with the lists' blocks** (1,280 bytes, 10 records, over the pool: the blink of the cursor, which is the last triangles of
the translucent list, 496 records in this picture); stage 8 **7,889 records (7,241 opaque, 648 translucent), 1,041,792 bytes** (186,624 bytes, 22 %, over
the pool: the whole translucent layer, the side panel, the cursor and about 1,200 opaque triangles are lost; the picture differs from the no-limit
one in 12,599 of 76,800 pixels). The pictures of the game are fixed from the moment the board is shown (the ChuChu stream is 417 - 419 KB for the
whole of the 70 s the mice stand and run), so the demand does not vary from frame to frame: the blink is the pool being exactly full and the last
triangles being in or out as the mice animate (records 6,481 - 6,485 stored of the 6,491 wanted).

### 8.2 What was not done, and why

* **A smaller record.** The fields of a triangle are 64 bits of words, 3 x 54 bits of plane parameters (+ 30 bits of the sprite corners), 14 bits of
  flags and 3 x 50 bits of texture planes, 64 bits of colours, 3 x 36 bits of colour differences and the ISP's 240 bits (`eb` in `gpu_ta.sv`): about 870 of
  the 1,024 bits of the record. Packed perfectly the record is 15 beats (120 bytes: +6 %); 112 bytes (drop the two offset-colour beats, which would
  make the record's size depend on the polygon: the walker's tag, the front's addresses and the 32-byte alignment of the bursts all assume a fixed 128)
  gives 7,636 records, **less than stage 8's 7,889**; 96 bytes (8,908 records) would have to move plane arithmetic from the TA into the TSP front. None
  of these is a change that the area budget of the fit (+10 ALUT) allows, and none alone makes stage 8 fit.
* **More memory.** The game's two areas are the only memory the TA may use without trampling a texture: the 256-byte gap and the rounding of
  `TA_ISP_BASE` are 2 records. In the captures video memory has holes (0x160000 - 0x200000, 0x560000 - 0x68ffff, the other buffer set's area while the
  frame is rendered), but they are the game's free memory at that moment, not a layout rule.
* **The ISP / TSP parameter overflow interrupt.** The core raises no error interrupt for a full pool (`sb_err_in` is tied to 0). The Holly ISTERR
  bit of that event is not confirmed by a public source (`docs/soc.md`), and ChuChu does not use it; not added.
* **A reserve for the translucent list** (stop the opaque list early to keep room for what follows): the translucent list is 496 - 648 records
  here, so a reserve big enough to keep the cursor takes about as many opaque triangles as the 10 it saves.

### 8.3 What was done: the graceful overflow (`ov_lvl`, `gpu_ta.sv`)

The mice are about 20 x 20 pixels at 320 x 240 and 145 triangles: more than half of the stored triangles have a pixel box of 8 pixels or less (stage 8:
box of 1 pixel 338, 2 pixels 1,028, 3 - 4 1,657, 5 - 8 1,906 of 7,889; the determinant's exponent `ed`, which the TA computes anyway, follows the box:
`ed` <= -17 is a triangle of about 2 pixels, <= -16 of about 4, <= -15 of about 8). Dropping the smallest of them near the pool's end costs a few
pixels, dropping the last mouse costs the mouse.

* A picture that hits the pool's limit (`ov_hit`: a triangle is dropped at `lim_i`) raises the **level** (`ov_lvl`, 0 .. 3) of the next pictures at their
  `TA_LIST_INIT`. A picture whose zone saw no drop lowers it, one whose zone dropped something keeps it. A picture that fits at level 0 never changes
  anything (the whole logic is behind `zone_r`, which is 0 at level 0).
* At level 1 / 2 / 3 the **zone** is the last 256 / 512 / 1,024 records of the pool (in 256-record steps below the lists' lowest block: `itp[16:8] + k >=
  next_opb[20:13]`, k = 1, 2, 4) and the triangles with `ed` <= -17 / -16 / -15 are not stored in it (`soft_kill`, part of `kill`, as any culled
  triangle). Modifier-volume lists and layouts that are not the Katana pool keep the game's own limits and are never touched.
* Cost: `gpu_ta` +25 ALUT, +6 registers (`quartus_map`, `tools/blk_map.sh gpu_ta MODVOL=0`: 2,826 -> 2,851 ALUT, 1,751 -> 1,757 registers);
  `gpu_top` (`L=1 MODVOL=0 YUV=2`): 11,139 -> 11,129 ALUT, 12,410 -> 12,416 registers (the map moved other logic by more than the change adds).

Result (frame bench, 4 pictures one after the other from level 0: the level and the stored records of the last; `PASSES=4`):

| picture | before: stored / dropped | after: stored / dropped | level | pixels that differ from the no-limit picture before -> after |
|---|---|---|---|---|
| stage 1, 88 (worst) | 6,481 / 10 | 6,368 / 0 | 1 | 363 -> 29 of 76,800 |
| stage 1, 60 / 70 / 75 / 80 | 6,485 / 7 ... 6,482 / 4 | 6,368 ... 6,361 / 0 | 1 | |
| **stage 8, 25** | 6,465 / 1,479 | 5,757 / 0 | 3 | **12,599 -> 221** |
| stage 8, 32 | 6,464 / 1,529 | 5,771 / 0 | 3 | (no free hole for the reference: its frame buffer is at 0x600000) |
| 4P battle demo, 10 / 13 | 6,462 / 672, 6,460 / 972 | 6,376 / 0, 5,890 / 0 | 2, 3 | |

(Level 3 drops 2,132 of stage 8's 7,889 triangles, 27 %, and leaves 730 records of the pool unused; level 2 alone (512 records, `ed` <= -16) still drops
767 at the limit and level 1 1,348, so the escalation to 3 is needed.) The first picture of a heavy scene still loses its end (the level goes up one
picture at a time); stage 8 is at its level after 3 pictures, about 0.1 s.

### 8.4 Verification

* Stage 1 (88) and stage 8 (25) replayed on the frame bench against the picture with no limit (`tools/ta_nolimit.py`): **no object lost**, triangles
  in 6,651 / 8,136, records stored 6,368 / 5,757 (the difference to 6,491 / 7,889 is the dropped small triangles, counted by `soft_zone_seen`), the
  differing pixels above.
* `make ta` / `tan` (the model has no soft zone: built with `OV_SOFT=0`): seeds 1 - 12 PASS; `make tas` (`OV_SOFT=1`, the chip's): seeds 1 - 24 PASS;
  `gputn` `+ta=1 +walker=1` seeds 1 - 10 PASS.
* Jet Set Radio, snapshot 13 (`~/dc-capture/jsr/cap13.pic1`, 114,736 TA beats): the whole of video memory after the picture is byte-identical to the tree
  before.
* Not run: the BIOS boot (nothing in it reaches a limit: level 0), the CPU regression (no CPU change), a Quartus fit.

