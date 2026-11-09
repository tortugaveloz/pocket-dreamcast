# GPU: area and timing per block

Device 5CEBA4F23C8. Flow: Quartus Prime Standard 25.1, standalone compile of one block (`tools/gpu_fits.sh <top> "<params>"
<label>`), every port a virtual pin, one clock at 100 MHz, the ports timed against a virtual clock with the clock tree's
insertion delay (`quartus/gpu.sdc`: 2.5 ns of the neighbour's logic before an input, 1.0 ns of set-up after an output; hold at
the ports not analysed, internal hold analysed). Balanced optimisation, **two seeds (1, 2)**; numbers are mean (min-max).
A configuration **closes** when at least one seed has no negative setup or hold slack in any of the four corners (slow and
fast models, 85 C and 0 C). Raw results: `$FITROOT/G_<label>_balanced_s<seed>/summary.json` (`FITROOT` of the wrapper).

Everything in this file is **measured** unless the row says *estimate*.

## Blocks built

Current versions (round 2, area reduced; all close at 100 MHz):

| Block | Configuration | ALMs | Registers | M10K | DSP | Setup slack 85 C / 0 C (ns), s1; s2 | Hold, worst (ns) | Fmax 85 C (MHz) | Closes |
|---|---|---|---|---|---|---|---|---|---|
| ISP (`isp_tile`) | L = 4, autosort | 2,705 (2,702-2,708) | 3,138 (3,131-3,144) | 29 | 2 | +0.220 / +0.354; +0.420 / +0.403 | +0.056 | 103.3 (102.3-104.4) | yes (both) |
| TSP back end (`tsp_shade`) | | 712 (711-712) | 777 (772-781) | 14 | 20 | +1.932 / +1.593; +1.719 / +1.674 | +0.084 | 122.4 (120.8-124.0) | yes (both) |
| **`gpu_top`** (the two above, registers, palette RAM, interim command decoder, tile sequencer, write-back, sync generator) | balanced | **3,665 (3,664-3,666)** | 5,199 (5,185-5,213) | **54** | **23** | +0.553 / +0.645; +0.291 / +0.223 | +0.050 | 104.4 (103.0-105.9) | **yes (both)** |
| TSP front end, part 1: texel addressing (`tsp_texel`): four texels' addresses a clock (wrap/clamp/flip, twiddled with square blocks, stride, VQ index, palette nibbles, mip offset), 5 stages | | 1,019 (1,013-1,024) | 616 (611-621) | 0 | 2 | +1.079 / +0.968; +1.352 / +1.059 | +0.161 | 113.9 (112.1-115.6) | yes (both) |
| TSP front end, part 1: texel decoding (`tsp_texdec`): one texel a clock (1555, 565, 4444, YUV422, palette entries), 3 stages | | 152 (152-152) | 148 (147-148) | 0 | 3 | +3.340 / +3.300; +3.675 / +3.529 | +0.162 | 154.1 (150.2-158.1) | yes (both) |
| `gpu_top` | area-optimised synthesis (`AGGRESSIVE AREA`) | 3,400 (3,392-3,407) | 5,185 (5,158-5,212) | 54 | 23 | -1.314 / -0.979; -1.247 / -0.795 | +0.053 | 88.7 (88.4-88.9) | no |

Inside `gpu_top` (balanced, seed 1, the fitter's split): ISP 2,458 ALMs, TSP back end 509 (some of its inputs are constant
there), the rest 697 (the registers' copies the hardware reads, the interim command decoder's 384-bit burst buffer, the tile
sequencer, the write-back with its address stepping and beat queue, the sync generator). The DSP blocks: ISP 2, TSP 20, the
write-back's row offset 1.

**Checkpoint for the combined CPU + GPU fit: commit `a37a01b` on branch `gpu`** (`rtl/gpu/gpu_top.sv` with `isp_tile`,
`tsp_shade`, `gpu_delay`, `gpu_sdpram`): `gpu_top` closes 100 MHz on both seeds standalone (balanced synthesis), every
built block reachable from its ports, and its end-to-end test passes (`sim/gpu`, `make gpu`, 24 seeds). Its ports are in
docs/gpu.md 11.

Round 3 (so far): the two texel blocks above are measured standalone and **not yet wired into `gpu_top`** (the texel cache
between them, which reads video memory, is the next piece); the checkpoint for the combined fit is unchanged. Notes for their
use: the TSP needs four texels a clock, so four decoders; their YUV conversion's constant products (3 DSP each, 12 in all)
should then be made in logic (shift-and-add, about +60 ALMs a decoder) or the pair's U/V decoded once; the addressing's
1,019 ALMs are four full address computations, which could share the twiddle of the top-left texel (about -400, estimate).

### Before and after (round 1 -> round 2)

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
| ISP additions: punch-through, modifier volumes, pre-sort | 300-550 | 0 | 0-2 | logic counted from the design of docs/gpu.md 5.6 |
| Object-list walker, record fetch | 300-400 | 0 | 2 | |
| TA: FIFO, parser, conversions, per-triangle setup, binning | 1,000-1,700 | 2-3 | 6-10 | one shared multiplier, sequenced |
| TSP front end, the rest: parameter cache, attribute setup and interpolation, 1/w, mip level select, texel cache with VQ codebook and palette reads, YUV pairs (the texel addressing and decoding above are measured) | 1,200-2,000 | 6-10 | 25-35 | |
| SPG and frame-buffer read-out | 300-450 | 0 | 2-4 | |
| Registers, palette RAM, fog table | 300-450 | 0 | 5-6 | |
| YUV converter | 150-250 | 1-2 | 1 | |
| Write-back address generator and video-memory ports, arbitration | 400-550 | 0 | 2 | |

## Total

| | ALMs | DSP | M10K |
|---|---|---|---|
| Measured: `gpu_top` (ISP L = 4 with autosort, TSP back end, registers, palette, sequencer, write-back, SPG) | 3,665 | 23 | 54 |
| Measured, not yet in `gpu_top`: texel addressing + four texel decoders (YUV in logic: +240 ALMs, -12 DSP, estimate) | 1,019 + 4 x 152 (+240) = 1,867 | 2 (+12 before the YUV change) | 0 |
| Estimated: the blocks not built (table above) | 3,200-5,400 | 9-15 | 35-55 |
| **GPU, complete (estimate)** | **8,700-10,900** | **34-40** | **89-109** |

Round 3 raised the estimate: the texel path measured about 1,900 ALMs (with four decoders) against the 600-1,000 its share
of the TSP front end's estimate allowed. Sharing the addressing between the four texels (about -400) is the first saving to
make there.

The estimates of the blocks not built are kept from round 1; the ISP came out at about twice its first estimate, so they
are probably optimistic.

Against the device (18,480 ALMs, 66 DSP, about 308 M10K; MIRLO64's practical ceiling about 17,900-18,200 ALMs): the CPU's
intermediate fits (coordinator, round 2) are about 5,500 ALMs / 26 M10K / 4 DSP with FIPR/FTRV serial on the FMA unit, 6,490
/ 28 / 8 with the parallel dot unit; AICA, Holly's system side, the memory controllers and the APF bridge and video are
estimated at 6,100-8,100 ALMs. With the CPU at 5,500 the console comes to about 20,300-24,500 ALMs (21,300-25,500 with
the parallel dot unit), against a practical ceiling of about 18,000: **2,300-6,500 ALMs too many**, before the GPU's next
cuts (below and docs/gpu.md 8.3). DSP blocks (about 42-54 of 66) and block RAM (about 150-175 of 308) fit.
