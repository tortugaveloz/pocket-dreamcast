# GPU: area and timing per block

Device 5CEBA4F23C8. Flow: Quartus Prime Standard 25.1, standalone compile of one block (`tools/gpu_fits.sh <top> "<params>"
<label>`), every port a virtual pin, one clock at 100 MHz, the ports timed against a virtual clock with the clock tree's
insertion delay (`quartus/gpu.sdc`: 2.5 ns of the neighbour's logic before an input, 1.0 ns of set-up after an output; hold at
the ports not analysed, internal hold analysed). Balanced optimisation, **two seeds (1, 2)**; numbers are mean (min-max).
A configuration **closes** when at least one seed has no negative setup or hold slack in any of the four corners (slow and
fast models, 85 C and 0 C). Raw results: `$FITROOT/G_<label>_balanced_s<seed>/summary.json` (`FITROOT` of the wrapper).

Everything in this file is **measured** unless the row says *estimate*.

## Blocks built

Current versions (rounds 4 and 5; all close at 100 MHz by the criterion above):

| Block | Configuration | ALMs | Registers | M10K | DSP | Setup slack 85 C / 0 C (ns), s1; s2 | Hold, worst (ns) | Fmax 85 C (MHz) | Closes |
|---|---|---|---|---|---|---|---|---|---|
| **`gpu_top` with the read-out** (round 6, commit `adb32a0`: the row below plus `gpu_video` on the read channel, 888 packed, K value, clip and FB_W_SOF2 in the write-back) | balanced, YUV in logic | **9,363 (9,341-9,385)** | 12,049 (11,998-12,099) | **131** | **46** | +0.083 / +0.037; +0.455 / +0.319 | s1 -0.031, s2 +0.046 | 102.8 (100.8-104.8) | yes (s2) |
| Sync generator and frame-buffer read-out (`gpu_video`: `gpu_spg`, `gpu_fbread`, 256-beat line FIFO) | `POL` = 0 | 451 | 690 (684-696) | 2 | 0 | +2.702 / +2.857; +2.452 / +2.519 | s1 -0.015, s2 +0.076 | 158.2 (156.9-159.5) | yes (s2) |
| **`gpu_top` with the tile accelerator** (round 5: ISP, walker, TSP front and back end, TA, registers, sequencer, write-back, sync generator; `INTERIM` = 0) | balanced, YUV in logic | **8,952 (8,947-8,957)** | 11,374 (11,343-11,404) | **129** | **46** | +0.064 / +0.240; +0.006 / -0.007 | s1 +0.001, s2 -0.011 | 100.4 (100.1-100.6) | yes (s1) |
| Tile accelerator (`gpu_ta`) | | 2,131 (2,126-2,136) | 1,852 (1,845-1,859) | 9 | 2 | +0.684 / +0.446; +0.759 / +0.436 | s1 +0.110, s2 +0.035 | 107.8 (107.3-108.2) | yes (both) |
| `gpu_top` before the TA (commit `231ec50`; ISP, object-list walker, TSP front end, TSP back end, registers, sequencer, write-back, sync generator) | balanced, YUV in logic | **7,255 (7,248-7,261)** | 9,525 (9,504-9,546) | **120** | **44** | +0.134 / +0.265; +0.394 / +0.453 | +0.016 | 102.7 (101.4-104.1) | **yes (both)** |
| `gpu_top` before the walker (commit `e64b9bc`) | balanced, YUV in logic | 6,849 (6,848-6,850) | 8,950 (8,931-8,969) | 120 | 44 | +0.358 / +0.433; +0.716 / +0.498 | s1 -0.003, s2 +0.042 | 105.7 (103.7-107.7) | yes (s2) |
| Object-list walker (`gpu_olw`) | | 325 (324-325) | 514 (512-516) | 0 | 0 | +3.291 / +3.613; +3.403 / +3.683 | +0.161 | 180.4 | yes (both) |
| ISP (`isp_tile`): 1/w in the tag sets, stage control in flip-flops | L = 4, autosort | 2,849 (2,848-2,850) | 3,452 (3,446-3,457) | 36 | 2 | -0.427 / -0.307; +0.712 / +0.704 | +0.147 | 101.8 (95.9-107.7) | yes (s2) |
| TSP front end (`tsp_front`): parameter cache, barycentrics, U/V, colours, mip level, texel addressing, texel cache, four decoders | YUV in logic | 3,319 (3,314-3,324) | 3,426 (3,395-3,456) | 62 | 21 | +0.381 / +0.368; +0.607 / +0.280 | +0.055 | 105.2 (104.0-106.5) | yes (both) |
| Texel cache (`tsp_tcache`) with its four decoders | YUV in logic, 112-bit payload | 1,720 (1,716-1,723) | 1,810 (1,799-1,821) | 33 | 0 | +1.067 / +0.988; +0.774 / +0.651 | +0.129 | 110.2 (108.4-111.9) | yes (both) |
| Texel cache, earlier version (64-bit payload) | YUV in DSP blocks | 1,403 (1,398-1,407) | 1,588 (1,580-1,596) | 32 | 12 | +0.464 / +0.515; +0.156 / +0.072 | | 103.2 (101.6-104.9) | yes (both) |
| Texel addressing (`tsp_texel`): shared twiddle, sizes 1-1024 | | 757 (756-757) | 536 (535-537) | 0 | 2 | +0.578 / +0.558; +0.593 / +0.465 | +0.151 | 106.2 (106.1-106.3) | yes (both) |
| Texel decoder (`tsp_texdec`) | YUV = 0: DSP blocks | 152 | 148 | 0 | 3 | +3.340 / +3.300; +3.675 / +3.529 | +0.162 | 154.1 | yes |
| Texel decoder | YUV = 1: shifts and adds | 220 (219-221) | 195 | 0 | 0 | +3.098 / +2.761; +2.635 / +2.226 | +0.152 | 140.3 (135.8-144.9) | yes |
| Texel decoder | YUV = 2: no YUV | 111 | 135 (134-136) | 0 | 0 | +5.381 / +5.447; +5.508 / +5.547 | +0.175 | 265.2 | yes |
| TSP back end (`tsp_shade`) | (round 2) | 712 (711-712) | 777 (772-781) | 14 | 20 | +1.932 / +1.593; +1.719 / +1.674 | +0.084 | 122.4 (120.8-124.0) | yes (both) |

Inside `gpu_top` (seed 2, the fitter's split): ISP 2,550 ALMs; TSP front end 2,997 (texel cache about 1,450 of which the
four decoders about 700, texel addressing about 690, parameters and interpolation 861); TSP back end 522; object-list
walker 184; the rest 995 (registers, the interim command decoder's buffer now also written by the walker and the muxes in
front of the ISP, the read-channel arbiter, tile sequencer with its tag/1-w queue, write-back, sync generator). Adding the
walker cost 406 ALMs in `gpu_top` (7,255 against 6,849): its own 184 and about 200 around it. DSP blocks: ISP 2, back end
20, front end 21 (texel addressing's row multiply 2, the barycentric planes 4, the reciprocal 1, b = S r 2, U and V 4,
colours 8), write-back 1. M10K: ISP 36, front end 62 (texel cache 33, parameter cache 21, reciprocal table and delay
lines 8), back end 14, the rest 8.

**checkpoint with read-out: `adb32a0`** (branch `gpu`). `gpu_top` with the sync generator, the frame-buffer read-out
and the complete write formats closes 100 MHz standalone on seed 2 of 2 (worst setup +0.319 ns at 0 C, worst hold +0.046
ns). Seed 1 has positive setup (+0.037 ns) and one hold miss of 0.031 ns in the fast 0 C corner, `wb_end[3]` to
`wb_ty[3]` in `gpu_top` (a register-to-register hop the fitter left short; the next path, +0.025, is the texel cache's
tag write). Seed 2's worst setup paths are `tsp_texel` (`vq1` / `usz1` to `g2`, +0.455 to +0.540) and `isp_tile`
(`s4_tag` to a candidate RAM's write enable, +0.542); no path of `gpu_video` is among the 24 worst. Standalone,
`gpu_video` has +2.45 ns of setup or more on both seeds; its seed 1 misses hold by 0.015 ns (fast 0 C, `fw_d[47]` into
the line FIFO's RAM), seed 2 is clean. Inside `gpu_top` (seed 2): `gpu_video` 331 ALMs (read-out 227, sync generator
103; 451 standalone, where the registers' read-back and the ports are not shared), TA 1,931, ISP 2,423, TSP front end
2,966, back end 517, walker 178. Round 6 added 411 ALMs and 2 M10K (the line FIFO) to `gpu_top`, no DSP: 331 for
`gpu_video`, about 80 for the 888 packing, the clip's byte enables, the second write address and the third reader in
the arbiter. Tests at this commit and the mutations: docs/gpu.md 9. Interface changes: docs/gpu.md 11 (two outputs
added, `vid_field` and `vid_il`; no existing port changed).

Options to shrink the read-out, none applied (estimates, not measured): the line FIFO's two M10K come from its width (68 bits; an M10K is 40 wide at 256 deep), not its depth, so a shallower
FIFO saves nothing and one M10K would need the beats pushed as two halves (-1 M10K, about +30 ALMs); no 888 packed read-out (about -40 ALMs; the console's own modes are 565, 0555 and 0888); `POL` = 0 already drops
the polarity bits; counters narrowed from 10 to the bits the modes use (under -10).

**checkpoint with TA: `8b4f792`** (branch `gpu`). `gpu_top` with the tile accelerator closes 100 MHz standalone on seed
1 of 2 (worst setup +0.064 ns at 85 C, worst hold +0.001 ns; seed 2 misses by 0.007 ns of setup and 0.011 ns of hold).
The margin is thin and it is not the TA's: in seed 1 the twelve worst path groups are `isp_tile`'s `s4_tag` / `s4_z` /
`s4_cp` / `s4_zb` into the candidate RAMs (+0.06 to +0.56) and `tsp_texel` (+0.41, +0.60), which the timing work on
branch `gpu-opt` addresses; no path of `gpu_ta` is under +0.6 ns there, and standalone the TA has +0.44 ns (0 C) on
both seeds (aim was +0.5). Inside `gpu_top` (seed 1): TA 1,908 ALMs, ISP 2,426, TSP front end 2,957, back end 518,
walker 187, the rest 952. The TA added 1,697 ALMs, 2 DSP and 9 M10K to `gpu_top` (the interim decoder's capture is gone
with `INTERIM` = 0, but its 384-bit buffer stays: the walker fills it). Tests at this commit: `tb_ta` 12 seeds, `tb_gpu`
`+ta=1` 8 seeds (the TA's real parameter stream in, the frame buffer predicted by the models), interim (`make gpu`,
`INTERIM` = 1) and `+walker=1` 8 seeds each; mutations in docs/gpu.md 9. New since `231ec50`: `rtl/gpu/gpu_ta.sv`,
`rtl/gpu/gpu_ta_pkg.sv`; interface changes in docs/gpu.md 11 (no port changed).

The TA's rate, measured in simulation: 121 clocks a triangle untextured, 139 textured (docs/gpu.md 5f, with the
options to lower it).

Earlier checkpoint for the combined CPU + GPU fit: commit `231ec50` on branch `gpu` (`rtl/gpu/gpu_top.sv` with
`gpu_olw`, `isp_tile`, `tsp_front`, `tsp_tcache`, `tsp_texel` (and `tsp_texdec`), `tsp_shade`, `gpu_delay`, `gpu_sdpram`,
`gpu_tdpram`): `gpu_top` closes 100 MHz standalone on both seeds (no negative setup or hold slack in any corner), its
end-to-end test passes in both modes (`sim/gpu`, `make gpu`; interim commands and `+walker=1`: 24 seeds each and 60-tile
runs). Its ports are in docs/gpu.md 11 (unchanged but for the parameter `YUV`; the read channel is now used; new
registers STARTRENDER, REGION_BASE, FPU_PARAM_CFG). Earlier checkpoints: `e64b9bc` (round 4 without the walker), `a37a01b`
(round 2).

### Round 4: what each change cost or saved

| Change | ALMs | Other | What it cost |
|---|---|---|---|
| Texel addressing: the index as F(u) + G(v) (two column parts, two row parts, OR instead of adds) | 1,019 -> 757 (-262) | | nothing (bit-exact; the estimate was -400); sizes widened to 1-1024 at the same time (mip levels) |
| YUV conversion in logic instead of DSP blocks (four decoders) | +267 (measured in the cache: 1,403 -> 1,670) | -12 DSP | nothing (bit-exact) |
| YUV: no conversion in the decoders (YUV = 2) | 4 x 111 instead of 4 x 220: -436 | | YUV textures need another converter: see below |
| ISP: 1/w in the tag sets | registers of the output | +7 M10K | nothing; it removes the 1/w plane from the TSP (2 DSP and its normaliser) |
| ISP: the S1-S4 control in flip-flops (the combined fit's worst path started in its shift-register RAM) | 2,705 -> 2,849 with the above (+144) | | area only; seed 2 +0.712 ns |
| Object-list walker in `gpu_top` | +406 (6,849 -> 7,255; 184 its own) | | the command buffer's partial writes, the ISP's input muxes, the read arbiter |
| Texel cache: fill details loaded every clock, no enable from the tag compare | +46 (1,674 -> 1,720, with the 112-bit payload) | | timing: -0.337 -> +1.067 ns |
| Front end: the barycentric's 47-bit shift in two stages | -5 | one more stage | timing: -0.829 -> +0.607 ns |

YUV, the three alternatives asked for (measured parts): (a) four decoders with DSP products: the smallest in ALMs (-267
against (b)) but 12 DSP blocks, which the device cannot spare (`gpu_top` is at 44 of 66); (b) four decoders in logic: +267
ALMs, 0 DSP, full rate -- **the choice**; (c) one shared converter at a quarter of the rate: the decoders without YUV save
436 ALMs and a converter costs about 110, but the texel cache and the TSP never stop (a miss is replayed, not stalled), so
serialising a YUV quad over four clocks needs a stall path or four replays (about 24 clocks a quad); not built. A better
(d), estimate: convert once per pixel **after** the bilinear filter (filtering is linear; only the clamping order and one
rounding differ from converting each texel): -436 + about 150 (a converter and two more stages in `tsp_shade`) = about
-280 ALMs against (b), 0 DSP, full rate; the user's decision (it changes the order of clamping, which the PowerVR2 does
not document).

### Before and after (round 1 -> round 2)

(Round 2's `gpu_top` with the interim flat shading: 3,665 ALMs (3,664-3,666), 5,199 registers, 54 M10K, 23 DSP, closes on
both seeds; round 3's texel blocks: addressing 1,019 ALMs / 2 DSP, decoder 152 ALMs / 3 DSP. Area-optimised synthesis of
round 2's `gpu_top`: 3,400 ALMs, 88.7 MHz, does not close.)

| Block | ALMs | Registers | M10K | DSP | Slack 85 C, best seed (ns) | What the saving cost |
|---|---|---|---|---|---|---|
| ISP, L = 4, autosort | 2,985 -> **2,705** (-280, -9 %) | 4,261 -> 3,138 (-26 %) | 35 -> 29 | 6 -> **2** | +0.117 -> +0.420 | Setup sequenced on the command's registers instead of a five-stage pipeline: a triangle-tile pair costs at least ~9 clocks instead of ~5 (measured, 60 tiles of tiny triangles: 14.2 instead of 7.0 clocks a pair of 1-4 pixels; 13 pixels and larger unchanged: 18.5 / 17.2, 42.5 / 42.3, 171 / 171). Depth kept modulo 2^35 (exact for covered pixels: no precision lost; the model checks it). Depth products in two 17-bit halves: no precision lost. |
| TSP back end | 748 -> **712** (-36) | 1,003 -> 777 | 13 -> 14 | 20 -> 20 | +1.472 -> +1.932 | Control fields in delay lines in block RAM; the packed lerps with nothing around the multipliers (the operand by concatenation, the rounding and the bias folded into the other operand a stage ahead). Nothing lost: bit-exact with the round-1 model. |

Round 1's other measurements (same flow): ISP L = 4 without autosort 2,316 ALMs / 19 M10K; L = 2 with autosort 2,088 ALMs
(both close); L = 8 with autosort 5,031 ALMs, 75 MHz (first version). Autosort costs about 670 ALMs and 16 M10K; L = 2 saves
about 900 ALMs (those differences were measured on round 1's version and are expected to be a little smaller now).
History: the ISP's first version was 3,503 ALMs at 71 MHz (read-during-write bypass logic around the buffers, a combinational
ready chain, the float conversion in one stage); the TSP back end's first version took 36 DSP blocks at 75 MHz (two
products a stage), 27 with a stage per product, 20 with products that share a factor made two at a time in one
multiplication (Quartus gives every inferred multiplication its own DSP block, even in its two-per-block modes).

### Where the ISP's ALMs are now (L = 4, autosort)

About 3,140 registers: the four lanes' stages S1-S4 with the buffer words for the autosort compares (about 1,500), the
walker and the record buffer (about 800), the command registers P0 and the products (about 450), control (about 300).
Next cuts (estimates): compare the candidates' keys as soon as the buffer words arrive and carry only the results (about
-150 ALMs; needs the float conversion a stage earlier), let the next triangle's setup start during the products (about +40
ALMs, back to ~5 clocks a pair), L = 2 (about -900).

## Blocks not built yet (estimates)

| Block | ALMs | DSP | M10K | Basis |
|---|---|---|---|---|
| ISP additions: punch-through (the TSP's alpha test answering the ISP; **built 2026-11-10**, docs/gpu.md 5.6), modifier volumes, pre-sort | 300-550 | 0 | 0-2 | logic counted from the design of docs/gpu.md 5.6 |
| TA: **built in round 5, measured 1,908 ALMs in `gpu_top` (2,131 standalone), 2 DSP, 9 M10K**; the estimate was | 1,200-2,000 | 2-4 | 6-10 | one shared multiplier, sequenced; the TSP record needs more setup than round 1 assumed |
| TSP remainder: table fog (density product, 128-entry table, interpolation), background plane, punch-through path: **all built by 2026-11-10; table fog measured +79 ALMs, 2 DSP, 2 M10K in `dc_top`**; the estimate was | 150-300 | 0-1 | 1 | |
| SPG and frame-buffer read-out: **built in round 6, measured 331 ALMs in `gpu_top` (451 standalone), 0 DSP, 2 M10K**, without the scaler and the flicker filter; the estimate was | 300-450 | 0 | 2-4 | |
| Frame-buffer scaler and flicker filter (not built; a line buffer and three taps) | 150-300 | 0-1 | 2 | *estimate*, not designed |
| YUV converter (TA's YUV420 -> YUV422 path) | 150-250 | 1-2 | 1 | |
| Video-memory ports and arbitration (several readers) | 150-300 | 0 | 0 | the write-back exists |

## Total

| | ALMs | DSP | M10K |
|---|---|---|---|
| Measured: `gpu_top` (ISP L = 4 with autosort, object-list walker, TSP front end and back end, tile accelerator, registers, palette, sequencer, write-back, SPG and read-out) | 9,363 | 46 | 131 |
| Estimated: the blocks not built (table above, without the TA; modifier volumes and punch-through in the TA and walker +100-200) | 1,150-2,050 | 1-3 | 4-8 |
| **GPU, complete (estimate)** | **10,100-11,000** | **47-49** | **133-137** |

Round 5 measured the TA at 1,908 ALMs in `gpu_top`, at the top of its 1,200-2,000 estimate (the TSP record's planes, the
micro-program ROM in logic and the 36-bit scratch RAM's four read ports are the bulk): the complete GPU moves from
9,500-11,100 to 10,100-11,000, before whatever branch `gpu-opt` saves in the older blocks. The chip-level paragraph
below still uses the round-4 figure; add about 300 ALMs to its mid-point.

Round 6: the read-out is measured (row above), so the measured part is 9,363 ALMs and 131 M10K; the two rows below it
were not recomputed (the read-out's 300-450 estimate is replaced by its 331 measured plus about 80 around it, and the
scaler row is new: the total stays inside 10,100-11,000 give or take 200).

Round 4 measured the TSP front end at 3,019 ALMs inside `gpu_top` (3,319 standalone), against round 1's 1,800-2,800 for
it: the texel cache with its four decoders is about half of it. The walker measured 406 ALMs in `gpu_top` against 300-400
estimated. The estimate moves from 8,700-10,900 to 9,500-11,100 (the interim decoder's buffer, about 100, goes with the
TA); DSP
blocks rise to 47-51 (the front end's 21: perspective-correct colours take 8 of them, U/V 4).

Against the device (18,480 ALMs, 66 DSP, about 308 M10K; MIRLO64's practical ceiling about 17,900-18,200 ALMs): the CPU's
intermediate fits are about 5,500 ALMs / 26 M10K / 4 DSP with FIPR/FTRV serial on the FMA unit, 6,490 / 28 / 8 with the
parallel dot unit; AICA, Holly's system side, the memory controllers and the APF bridge and video are estimated at
6,100-8,100 ALMs. With the CPU at 5,500 the console comes to about **20,900-24,600 ALMs** (21,900-25,600 with the parallel
dot unit) against a practical ceiling of about 18,000: **2,900-7,600 ALMs too many**. DSP blocks: GPU 47-51 + CPU 4-8 +
AICA 3-5 = 54-64 of 66: **tight**. Block RAM (about 200-230 of 308) fits.

## 2026-11-10: timing and area inside `dc_top` (branch `gpu-opt`)

What was changed and why is in docs/gpu.md 11.1; the combined design's tables are in docs/soc.md 6.9 (soc branch).
Measured, standalone (flow of this file's head, seeds 1 / 2), before = a49a61d:

| Block | ALMs before | ALMs after | Slack after (ns) | Measured at |
|---|---|---|---|---|
| `tsp_front` (with `tsp_tcache`, `tsp_texel`, four decoders) | 3,319 | 3,015 / 3,038 | +0.55 / +0.30 | 80ac64f |
| `isp_tile` L = 4, autosort | 2,849 | 2,700 / 2,693 | +0.94 / +0.75 | f29891e |
| `tsp_shade` (HOLD = 1) | 748-712 (rounds 1-2) | 714 | +1.33 (seed 1) | f29891e |
| `tsp_texdec` | 220 (YUV = 1) | 160 + 2 M10K (YUV = 3) | | f18eabc |

Not measured standalone: the last two commits (84e01f5 texel fold and cache fill masks, 258e9b2 front-end look-up and
level sum) and `gpu_top` with the tile accelerator; they are measured in `dc_top` only.

Inside `dc_top` (FIPR_SER = 1, seed 1, measured): `gpu_top` 6,824 -> 6,351 ALMs without the tile accelerator
(`isp_tile` 2,453 -> 2,330, `tsp_front` 2,883 -> 2,545, `tsp_shade` 525 -> 504); 8,013 with it (`gpu_ta` 1,882,
`isp_tile` 2,227, `tsp_front` 2,537 of which `tsp_tcache` 1,171 and `tsp_texel` 504, `tsp_shade` 496, `gpu_olw` 182,
own 688), 46 DSP, 138 M10K.

Where the savings came from (measured in `dc_top` between rounds, seed 1; the rounds mix several changes, so the split
per change is an estimate):

| Change | Saving | Cost |
|---|---|---|
| YUV products from tables (`YUV = 3`), ISP key compares in three parts, texel row multiply from registers | dc_top 12,974 -> 12,715 ALMs together with the next row | +8 M10K; none in latency, rate or results |
| `tsp_shade` without the same-pixel hold in `gpu_top` (`HOLD = 0`) | part of the row above, about 20 ALMs | none: `gpu_top`'s sequencer never repeats a pixel within a layer |
| `tsp_front`: level a stage early, one delay line less | standalone 3,319 -> about 3,030 with the rows above | +1 M10K; same latency |
| Texel fold on registered masks; texture cache fill masks made while the request waits | dc_top 12,727 -> 12,655 | +24 and +12 registers; same sequence of fills |
| Front-end look-up registered, level sum registered | none (timing only) | +1 M10K |

ISP L = 2 (experiment, default unchanged): dc_top 12,750 -> 11,800 ALMs, measured (docs/soc.md 6.9).

Not done (estimates, nothing measured): YUV converted once per pixel after the bilinear filter, behind a parameter
(about -280 ALMs, changes the clamping order); the texture cache's registers (miss words 108, line addresses 72, the
K5 words 128) into block RAM or narrower; `gpu_top`'s own 690-780 ALMs and 1,500 registers; multipliers shared between
colour channels (not possible at one pixel a clock without a faster clock); the tile accelerator (docs below).
The stretch goal, `gpu_top` at 6,000 ALMs in `dc_top` with L = 4 and without the tile accelerator, was not reached
(6,351).

## 2026-11-10, second round: area with the tile accelerator and the read-out in `dc_top`

Measured in `dc_top` (FIPR_SER = 1, TA_INTERIM = 0, ISP L = 4, balanced, seeds 1 / 2; the tables per block are in
docs/soc.md 6.10):

| Change (all bit-exact) | dc_top ALMs | Block | Other | Cost |
|---|---|---|---|---|
| Before (gpu-opt 30e3bc6 + 380847a) | 14,694 / 14,711 | `gpu_ta` 1,865, `gpu_top` own 695 | 165 M10K | |
| `gpu_ta` micro-program in a block RAM | 14,568 / 14,605 | | +2 M10K | no clock added (the RAM's output register is the micro-word register) |
| + one shifter for normalise and fix (c404009) | 14,463 / 14,481 | `gpu_ta` 1,672 | | none |
| + one tag-word register in `gpu_top` (ba49562) | 14,356 / 14,360 | `gpu_top` own 603, registers 1,500 -> 1,285 | -1 M10K | none (rate within 0.1 %) |

Upper bound for "YUV after the filter" (measured, seed 1, on the ROM step): with the decoders' conversion removed
altogether (`YUV = 2`, YUV textures then wrong) dc_top is 14,365 against 14,568 ALMs and 159 against 167 M10K. One
converter after the filter has to be paid back out of those 203 ALMs and 8 M10K, so the net saving is an **estimate of
100-150 ALMs and 6 M10K**; it adds a stage to `tsp_front` for YUV textures (or to every texture) and filters Y, U, V
instead of R, G, B (differences where the conversion clamps). Not built: the parameter does not exist.

Looked at and not changed: `tsp_tcache`'s own 760 ALMs / 1,120 registers are miss and line-address registers used in
parallel by the four lanes (a RAM would serialise them); `gpu_top`'s remaining 603 ALMs / 1,285 registers are the
384-bit record buffer shared with the walker, the pass queue, the write-back and the register file's fields, read in
parallel; no logic table and no multiplier outside a DSP block was found in either.

## Tile accelerator: options to make it smaller or faster (the first row is done; estimates unless marked)

| Option | ALMs | Other | Cost |
|---|---|---|---|
| Micro-program ROM in a block RAM instead of logic: **done**, measured -126 / -106 in dc_top; with the shared shifter `gpu_ta` 1,865 -> 1,672 | (done) | +2 M10K | none |
| Scratch RAM with two read ports and two clocks an operation | -40 | -2 M10K | about +50 clocks a triangle: not wanted |
| Offset colour flat per polygon (no d/dx, d/dy of the offset colour) | -30 | -6 clocks a triangle with offset | specular loses its gradient; saves 4 DSP in the TSP front end (docs/gpu.md 8.3) |
| 16-bit packed tile state (pointer relative to TA_OL_BASE) | -15 | 0 | lists limited to 512 KB |
| Drop the "lists grow downwards" option | -25 | | unconfirmed feature unused by known software |
| Drop intensity colours' face-colour multiply in the TA (do it per vertex in the shared multiplier: already so) | 0 | | - |
| Drop the user clip's "outside" mode | -20 | | rare, visible when used |
| Serial divider shared with a narrower (20-bit) quotient | -15 | -6 clocks | planes lose 6 bits: visible on large triangles, not advised |
| Record's beats straight from the scratch RAM without the 16-entry queue | -30 | -1 M10K | write channel must take four beats without a stall |

Faster (docs/gpu.md 5f): radix-4 divider -13 clocks (+40 ALMs), earlier record start -3 (+10), record as the program's
tail -9 (+20), next vertex taken in during the record -10 to -20 (+60), forwarding -8 (+80), second multiplier lane
-25 (+350, +2 DSP).

## 2026-11-29: ALM-reduction round (branch `area-gpu`)

Measured with `gpu_top` at the Pocket build's parameters (`L=2 AUTOSORT=1 MODVOL=1 YUV=3 INTERIM=0 VLONG=1 VFD=1024 VURG=768 VXSH=3`),
`tools/gpu_fits.sh`, balanced, seeds 1-3. Baseline (c50a805): 8,371 / 8,370 / 8,360 ALMs (mean 8,367), 11,100 registers, 158 M10K,
52 DSP, worst setup +0.49 to +0.70 ns. Where the ALMs are (seed 1): `gpu_ta` 1,777, `tsp_front` 2,600 (of which `tsp_tcache` 1,187
and `tsp_texel` 509), `isp_tile` 1,548, `gpu_top` own 966, `tsp_shade` 511, `gpu_video` 502, `gpu_olw` 306, `gpu_yuv` 162.

What the fit reports say about how to save: the design is **combinational-ALUT bound**, not register bound. 13,221 ALUTs in 8,371
ALMs, 2,553 of them 6-input functions (an ALM holds one) and 1,668 route-through ALUTs; registers pack into the ALMs the logic leaves
free. Removing flip-flops therefore saves nothing, removing LUT logic does. Numbers (synthesis ALUT count, `quartus_map`, is a
good guide for a change in logic only; its "ALMs needed" estimate is not, it moves with the register count):

| Change | Result |
|---|---|
| ISP buffers, delay lines and the colour buffers read through the M10K's own output register (`altsyncram` with `outdata_reg_b`) instead of flip-flops behind the RAM (876 registers less in synthesis, estimate -329 ALMs) | **no gain in the fit**: 8,374 ALMs on seed 1 (baseline 8,371), setup 0.45 ns against 0.74: the fitter already packs those registers into the RAM's output register. Dropped. |
| `tsp_front`: the victim's slot test `inuse[rr]` from the vector of 8 uses made by a loop over 14 stages, to the test of the one slot (same function) | -108 ALUT |
| `tsp_tcache`: the fill's way from the same-set compares the engine makes anyway, not 16 compares of the quad | -28 ALUT |
| `tsp_texel`: the twiddle's shift of the longer side's coordinate made once for the pair of sides (they are never both the longer one) instead of four times | -103 ALUT (`tsp_texel` 803 -> 700) |
| `tsp_shade`: blend factor = pick of {0, colour, source alpha, destination alpha} then inversion | -21 ALUT, no change in the fit (8,368 mean against 8,367) |
| whole `gpu_top` with `OPTIMIZATION_TECHNIQUE AREA` (not an RTL change: the global assignment) | -282 / -299 ALMs (8,085 / 8,068, -3.4 %) but setup -0.22 / -0.20 ns at 100 MHz: does not close. A per-entity `set_instance_assignment` and an `altera_attribute` on the module did not change the synthesis. |

Fits of the kept changes (`gpu_top`, balanced, seeds 1 / 2 / 3; ALMs; worst setup over the four corners): baseline 8,371 / 8,370 / 8,360
(mean 8,367; +0.67 / +0.70 / +0.49 ns); with `tsp_shade` 8,361 / 8,366 / 8,376 (8,368); with `tsp_front` and `tsp_tcache` 8,299 /
8,322 / 8,289 (8,303); with `tsp_texel` as well (the branch tip) 8,275 / 8,258 / 8,254 (**8,262, -105 ALMs, -1.3 %**; +0.47 / +0.67 /
+0.14 ns, the worst path of every seed being the tile accelerator's scratch-RAM read into `pa`, which none of the changes touches). Registers,
M10K (158) and DSP (52) are unchanged. Simulation: no cycle count of `tb_tcache` / `tb_front` changed.

Tried and dropped (synthesis ALUTs): the two expansions of 16-bit texels in `tsp_texdec` as one (+10 each), one adder for the TA
accumulator's four operations (+53), the ISP's second pair of setup subtractors as one (the tool had shared them), `+ 256` on the
colour differences as a bit flip (the tool had done it), the mip offset as a table (-12). Ablation of the biggest logic (ALUTs, the whole
function removed, so an upper bound of what a cheaper form could save): the TA's record beats (`eb` mux with its differences and masks) 516,
the TA's shifter 266, ISP rasteriser's stepping 270, ISP bounding box 250, ISP candidate/previous-key compares 354, ISP depth normalisation
160, table fog 112, tile-write address 176, texture-cache fill compares (`mset`/`mnx`/`cnx`) 216, colour products' sums 127, `bfin` 179.
