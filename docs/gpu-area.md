# GPU: area and timing per block

Device 5CEBA4F23C8. Flow: Quartus Prime Standard 25.1, standalone compile of one block (`tools/gpu_fits.sh <top> "<params>"
<label>`), every port a virtual pin, one clock at 100 MHz, the ports timed against a virtual clock with the clock tree's
insertion delay (`quartus/gpu.sdc`: 2.5 ns of the neighbour's logic before an input, 1.0 ns of set-up after an output; hold at
the ports not analysed, internal hold analysed). Balanced optimisation, **two seeds (1, 2)**; numbers are mean (min-max).
A configuration **closes** when at least one seed has no negative setup or hold slack in any of the four corners (slow and
fast models, 85 C and 0 C). Raw results: `$FITROOT/G_<label>_balanced_s<seed>/summary.json` (`FITROOT` of the wrapper).

Everything in this file is **measured** unless the row says *estimate*.

## Blocks built

Current versions (round 4; all close at 100 MHz by the criterion above):

| Block | Configuration | ALMs | Registers | M10K | DSP | Setup slack 85 C / 0 C (ns), s1; s2 | Hold, worst (ns) | Fmax 85 C (MHz) | Closes |
|---|---|---|---|---|---|---|---|---|---|
| **`gpu_top`** (ISP, object-list walker, TSP front end, TSP back end, registers, sequencer, write-back, sync generator) | balanced, YUV in logic | **7,255 (7,248-7,261)** | 9,525 (9,504-9,546) | **120** | **44** | +0.134 / +0.265; +0.394 / +0.453 | +0.016 | 102.7 (101.4-104.1) | **yes (both)** |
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

**Latest checkpoint for the combined CPU + GPU fit: commit `231ec50` on branch `gpu`** (`rtl/gpu/gpu_top.sv` with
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
| ISP additions: punch-through (the TSP's alpha test answering the ISP), modifier volumes, pre-sort | 300-550 | 0 | 0-2 | logic counted from the design of docs/gpu.md 5.6 |
| TA: FIFO, parser, conversions, per-triangle setup (ISP record and the TSP record of 5d: planes, U/V, colours, K), binning | 1,200-2,000 | 2-4 | 6-10 | one shared multiplier, sequenced; the TSP record needs more setup than round 1 assumed |
| TSP remainder: table fog (density product, 128-entry table, interpolation), background plane, punch-through path | 150-300 | 0-1 | 1 | |
| SPG and frame-buffer read-out | 300-450 | 0 | 2-4 | |
| YUV converter (TA's YUV420 -> YUV422 path) | 150-250 | 1-2 | 1 | |
| Video-memory ports and arbitration (several readers) | 150-300 | 0 | 0 | the write-back exists |

## Total

| | ALMs | DSP | M10K |
|---|---|---|---|
| Measured: `gpu_top` (ISP L = 4 with autosort, object-list walker, TSP front end and back end, registers, palette, sequencer, write-back, SPG) | 7,255 | 44 | 120 |
| Estimated: the blocks not built (table above) | 2,250-3,850 | 3-7 | 10-18 |
| **GPU, complete (estimate)** | **9,500-11,100** | **47-51** | **130-138** |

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
