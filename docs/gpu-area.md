# GPU: area and timing per block

Device 5CEBA4F23C8. Flow: Quartus Prime Standard 25.1, standalone compile of one block (`tools/gpu_fits.sh <top> "<params>"
<label>`), every port a virtual pin, one clock at 100 MHz, the ports timed against a virtual clock with the clock tree's
insertion delay (`quartus/gpu.sdc`: 2.5 ns of the neighbour's logic before an input, 1.0 ns of set-up after an output; hold at
the ports not analysed, internal hold analysed). Balanced optimisation, **two seeds (1, 2)**; numbers are mean (min-max).
A configuration **closes** when at least one seed has no negative setup or hold slack in any of the four corners (slow and
fast models, 85 C and 0 C). Raw results: `$FITROOT/G_<label>_balanced_s<seed>/summary.json` (`FITROOT` of the wrapper).

Everything in this file is **measured** unless the row says *estimate*.

## Blocks built

| Block | Configuration | ALMs | Registers | M10K | DSP | Setup slack 85 C / 0 C (ns) | Hold, worst corner (ns) | Fmax 85 C (MHz) | Closes |
|---|---|---|---|---|---|---|---|---|---|
| ISP (`isp_tile`) | L = 4, autosort | 2,985 (2,977-2,992) | 4,261 (4,252-4,269) | 35 | 6 | s1 +0.117 / +0.046, s2 -0.484 / -0.212 | +0.125 | 98.3 (95.4-101.2) | **yes** (seed 1) |
| ISP | L = 4, no autosort | 2,316 (2,301-2,330) | 3,727 (3,707-3,746) | 19 | 6 | s1 +0.434 / +0.468, s2 +0.816 / +0.842 | +0.053 | 106.7 (104.5-108.9) | yes (both) |
| ISP | L = 2, autosort | 2,088 (2,077-2,099) | 3,636 (3,628-3,643) | 35 | 6 | s1 +0.393 / +0.429, s2 +0.544 / +0.599 | +0.063 | 104.9 (104.1-105.8) | yes (both) |
| ISP | L = 8, autosort (previous version) | 5,031 (one seed) | 5,799 | 63 | 6 | -3.39 | | 74.7 | no |
| TSP back end (`tsp_shade`) | filter, instruction, offset, fog, alpha test, blend, 2 colour buffers, write-back packing | 748 (747-749) | 1,003 (1,001-1,005) | 13 | 20 | s1 +1.367 / +1.090, s2 +1.472 / +1.120 | +0.074 | 116.5 (115.8-117.3) | yes (both) |

History of the ISP (L = 4, autosort), same flow: first version 3,503 (3,501-3,505) ALMs, 71 MHz (read-during-write bypass
logic around the buffers, a combinational ready chain, the float conversion in one stage); second 3,030 (3,029-3,032), 85-89
MHz; third (above) closes. The first TSP back end (each 8-bit product inferred separately, two products a stage) took 36 DSP
blocks and ran at 75 MHz (651 ALMs); with a stage per multiplication it closed with 27 DSP blocks (686 ALMs: Quartus gives
every inferred multiplication its own DSP block, also in the two-per-block modes); with the products that share a factor
made two at a time in one 27 x 10 multiplication, 20 (above).

Autosort costs 669 ALMs, 534 registers and 16 M10K at L = 4 (2,985 against 2,316). L = 2 saves 897 ALMs against L = 4
(the four lanes' depth conversion and compare are about 225 ALMs a lane); its cost in speed is in docs/gpu.md 4.4.

### Where the ISP's ALMs go (seed 1, L = 4, autosort)

The block is one entity (the buffers are its only sub-blocks), so the split is from the fitter's summary and the RTL:
2,977 ALMs, of which 1,161 hold registers only, 1,595 logic only, 766 both. The 4,265 registers are about: the setup pipeline
P0-P4 with its copies of the vertices (about 1,100), the products and the record buffers RB/RO (about 900), the walker (about
400), the four lanes' stages S1-S4 with the buffers' words for the autosort compare (about 1,500), control (about 300).
DSP: 6 (the two 34 x 22 products of the setup). M10K: 35 (per lane: depth 1, two tag sets 2, two candidate sets 4; the
per-triangle fields 6).

Where it can be cut later (not done: the first version favours function and timing): keep the vertices in the slot RAM
instead of the P stages (about -150 ALMs), narrow the walker's 42-bit edge values to the 34 bits a tile needs (about -60),
compare the candidates' keys in S3 and carry only the results (about -150), share one record buffer instead of RB + RO
(about -100), L = 2 (row above).

## Blocks not built yet (estimates)

| Block | ALMs | DSP | M10K | Basis |
|---|---|---|---|---|
| ISP additions: punch-through, modifier volumes, pre-sort | 300-550 | 0 | 0-2 | logic counted from the design of docs/gpu.md 5.6 |
| Object-list walker, record fetch | 300-400 | 0 | 2 | |
| TA: FIFO, parser, conversions, per-triangle setup, binning | 1,000-1,700 | 2-3 | 6-10 | one shared multiplier, sequenced |
| TSP front end: parameter cache, attribute setup and interpolation, 1/w, texture address (wrap, mip, twiddle, VQ, palette), texture cache, texel decode | 1,800-2,800 | 8-12 | 25-35 | |
| SPG and frame-buffer read-out | 300-450 | 0 | 2-4 | |
| Registers, palette RAM, fog table | 300-450 | 0 | 5-6 | |
| YUV converter | 150-250 | 1-2 | 1 | |
| Write-back address generator and video-memory ports, arbitration | 400-550 | 0 | 2 | |

## Total

| | ALMs | DSP | M10K |
|---|---|---|---|
| Measured: ISP (L = 4, autosort) + TSP back end | 3,733 | 26 | 48 |
| Estimated: the blocks not built (table above) | 4,550-7,150 | 11-17 | 43-62 |
| **GPU, first complete version (estimate)** | **8,300-10,900** | **37-43** | **91-110** |

The ISP came out at about twice what docs/gpu.md first assumed for it (1,000-1,500): the estimates of the blocks not
built are kept as they were, so the total's range is likely optimistic in the same way for the TSP front end and the TA.

Against the device (18,480 ALMs, 66 DSP, about 308 M10K): the CPU is about 8,300 ALMs, 8 DSP, 32 M10K today; AICA, Holly's
system side, the memory controllers and the APF bridge and video are estimated at 6,100-8,100 ALMs (docs/gpu.md 8.2). With
this GPU the whole console is estimated at 22,700-27,300 ALMs: **it does not fit as built today**; it needs 4,000-9,000 ALMs
less in all. DSP blocks (about 50-57 of 66) and M10K (about 150-180 of 308) fit. The area work after the first version is
listed in docs/gpu.md 8.3.
