# Area and timing

Device 5CEBA4F23C8 (Cyclone V): 18,480 ALMs, 66 DSP blocks, 3.1 Mbit of M10K (about 308 blocks).
Flow: Quartus Prime Standard 25.1, standalone compile of one top level (`tools/fit.sh`), every port a virtual pin, one
clock constrained at 100 MHz, `OPTIMIZATION_MODE BALANCED`. Port timing is modelled (`quartus/core.sdc` for the core alone,
`quartus/top.sdc` for core + caches): the ports are timed against a virtual clock with 4.2 ns of source latency (the clock-tree
insertion delay that on-chip neighbours would see), with input and output delays for the RAM / logic on the other side.
All four corners are analysed (slow 1100 mV 85 C and 0 C, fast 85 C and 0 C). **A seed "closes" when no setup and no hold slack
is negative in any corner and for any clock.** Numbers are **mean (min-max)** over the seeds run (1, 2, 3).
`tools/final_fits.sh` produces every row of the first table from one snapshot of `rtl/`; the raw numbers are in
`$FITROOT/<tag>_s<seed>/summary.json` and the Quartus reports (`tools/fit_table.py`, `tools/area_row.py` tabulate them).

## Configurations (three seeds each)

sh4_top at commit 7f5e31f (the final RTL); the core-alone rows at 4a6e6e8 (the RTL before the store-queue fix of 7f5e31f, which
only touches the M stage of the core and the data cache; the sh4_top rows of 4a6e6e8 are given below for comparison).

| Configuration | ALMs | Registers | M10K | DSP | Setup slack 85 C (ns) | Worst setup, all corners | Worst hold, all corners | Fmax 85 C (MHz) | Seeds closing |
|---|---|---|---|---|---|---|---|---|---|
| **sh4_top: core + caches, no FPU** (`FPU=0`) | 3544 (3538-3554) | 2841 | 25 | 3 | +0.45 (+0.25 to +0.70) | +0.08 (-0.19 to +0.29) | +0.057 (+0.042 to +0.081) | 104.7 (102.6-107.5) | **2/3** |
| **sh4_top: core + FPU + caches, FIPR_SER=0** (dot-product unit) | 6529 (6515-6543) | 5278 | 28 | 8 | +0.51 (+0.23 to +0.70) | +0.45 (+0.21 to +0.59) | +0.067 (+0.043 to +0.082) | 105.4 (102.4-107.5) | **3/3** |
| **sh4_top: core + FPU + caches, FIPR_SER=1** (FIPR/FTRV on the FMA) | 5524 (5516-5535) | 4331 | 26 | 4 | +0.46 (+0.39 to +0.56) | +0.44 (+0.39 to +0.50) | +0.033 (+0.015 to +0.058) | 104.9 (104.1-106.0) | **3/3** |
| sh4_top no FPU, at 4a6e6e8 | 3528 (3518-3533) | 2865 | 25 | 3 | +0.42 (+0.27 to +0.56) | +0.42 (+0.27 to +0.56) | +0.057 (+0.048 to +0.074) | 104.4 (102.7-106.0) | 3/3 |
| sh4_top FIPR_SER=0, at 4a6e6e8 | 6523 (6517-6527) | 5291 | 28 | 8 | +0.30 (+0.03 to +0.48) | +0.16 (+0.02 to +0.26) | -0.035 (-0.197 to +0.062) | 103.2 (100.3-105.0) | 2/3 |
| sh4_top FIPR_SER=1, at 4a6e6e8 | 5520 (5516-5527) | 4331 | 26 | 4 | +0.31 (+0.21 to +0.49) | +0.31 (+0.21 to +0.49) | +0.075 (+0.010 to +0.143) | 103.2 (102.2-105.1) | 3/3 |
| sh4_core alone, no FPU | 3133 (3132-3133) | 2260 | 0 | 3 | +0.52 (+0.43 to +0.62) | -0.19 (-0.38 to 0.00) | -0.275 | 98.1 (96.3-100.0) | 0/3 (ports) |
| sh4_core alone + FPU, FIPR_SER=0 | 6179 (6172-6186) | 4697 | 3 | 8 | +0.01 (-0.17 to +0.23) | 0.00 (-0.17 to +0.21) | -0.085 | 100.1 (98.3-102.3) | 0/3 (ports) |
| sh4_core alone + FPU, FIPR_SER=1 | 5085 (5076-5100) | 3747 | 1 | 4 | +0.21 (-0.07 to +0.41) | -0.42 (-0.59 to -0.32) | -0.292 | 96.0 (94.4-96.9) | 0/3 (ports) |

The sh4_top rows are the CPU as it will be used: they are compiled with `OBS=0` (the testbench observation outputs `ret_n`,
`dbg_pc`, `trc_*` tied off; with them, seed 1 of the FIPR_SER=0 row is 6545 ALMs instead of 6526, and that compile closes: setup +0.50, hold +0.083). The core-alone rows carry the
observation outputs and model the cache ports with 3.0 ns input delays; their negative numbers are on those modelled ports
(the same paths are internal and close in sh4_top), so they are listed for the area split only.

**What does not close.** Two seeds of all the sh4_top fits above fail, both on output ports of sh4_top, never on a
clock-to-clock path. Seed 2 of the final no-FPU row: setup -0.19 ns from the data cache's miss state to `rd_addr[23]`, of which
8.4 ns are interconnect to the virtual pin (the fitter put the pin's buffer cell far away; a placement artefact of the
standalone compile). Seed 1 of the FIPR_SER=0 row at 4a6e6e8: hold -0.197 ns on outputs (`rd_addr`,
`wr_data` from registers in the data cache) in the fast corners. It is a property of the port model: the virtual clock carries
the slow-corner insertion delay (4.2 ns) in every corner, while the real clock tree in the fast corners is about 2.4 ns, so
an output path must be about 1.8 ns long to meet hold, and the fitter does not add hold delay on paths to virtual pins (it
pads only clock-to-clock paths: "Estimated Delay Added for Hold Timing" lists clk -> clk only). clk -> clk hold is positive
in every fit. This was left as it is: the I/O delays were not relaxed. An on-chip neighbour clocked by the same tree would not
see this hold requirement; with a corner-correct model (or a -min output delay of about -1.8 ns) these outputs would pass.
That is an open question for the user, not something done here.

The setup margin is small (0.02-0.56 ns depending on the seed); the paths that come within 0.3 ns are spread over the core
(T flag from the compare unit, the ALU result into `m_p0`, the instruction-fetch response into the fetch-queue count, the
decode of the issue register's read addresses) and the FPU (operand conversion for PR = 1, the dot unit's exponent tree).

## Against MIRLO64's VR4300

MIRLO64's CPU (VR4300, in the whole N64 design, 93.75 MHz, single issue, with TLB and the same write-through caches) is
**4,802 ALMs**: FPU 1,367, integer core + TLB + cache logic about 3,392, 37 M10K, 4 DSP.

| | this CPU, FIPR_SER=0 | this CPU, FIPR_SER=1 | VR4300 (MIRLO64) |
|---|---|---|---|
| integer core + caches (no TLB here) | 3544 | 3544 | 3392 (with TLB) |
| FPU | 2985 (6529 - 3544) | 1980 (5524 - 3544) | 1367 |
| **total** | **6529** | **5524** | **4802** |
| M10K / DSP | 28 / 8 | 26 / 4 | 37 / 4 |

(FPU = the difference between the rows with and without FPU; inside the FIPR_SER=0 fit, seed 1, the `sh4_fpu` entity is 2919 ALMs.)
The integer side is 4.5 % above the VR4300's. About 125 of its 3544 ALMs are an artefact of the standalone compile: sh4_top's
own 160 ALMs are mostly the buffer cells of the virtual pins on its bus ports (about 200 port bits); the read arbiter is about
35 cells (estimate from the node names of that entity, not a separate compile). The SH-4 integer side has things the VR4300 does
not: 16-bit instructions in a fetch queue with prediction from the queue, register banks, the MAC unit with saturation, the store
queues, the T/S/M/Q logic and the multi-micro-op sequences; and it has no TLB yet (to be measured separately). The FPU is 1.5x
(FIPR_SER=1) to 2.2x (FIPR_SER=0) the VR4300's: the SH-4 adds FIPR / FTRV, FMAC, FSQRT, FCMP of doubles, register banks and
the FPSCR / FPUL machinery, and its units are pipelined deeper to reach 100 MHz.

## Per block (sh4_top at 4a6e6e8, seed 1)

| Block | no FPU | FIPR_SER=0 | FIPR_SER=1 | at the start of this work (seed 1) |
|---|---|---|---|---|
| core own logic (fetch queue, DEC, issue register, ISS/EX/MEM, exceptions, control registers) | 1924 | 1966 | 1955 | 2530 (+139 in the two extra sequence decoders) |
| ALU (`sh4_alu`) / compare (`sh4_mt`) | 339 / 31 | 332 / 31 | | 201 / 45 |
| decoder (`sh4_decode`) | 248 | 276 | | 319 |
| issue-stage bypass (`sh4_byp` x3) | 67 | 71 | | 39 |
| GPR file (`sh4_regfile`, 3 read ports, LVT of MLABs) | 199 | 194 | | 241 (4 read ports) |
| multiplier / MAC (`sh4_mul`, 3 DSP) | 132 | 144 | | 243 |
| operand cache (`sh4_dcache`) | 327 | 317 | | 498 |
| instruction cache (`sh4_icache`) | 90 | 91 | | 80 |
| `sh4_top` own (arbiter, virtual-pin buffers) | 160 | 185 | 186 | 161 |
| FPU (`sh4_fpu` and units) | - | 2919: controller 481, dot 1062, FMA 717, misc 258, div/sqrt 229, compare 92, FPR file 80 | 1928: controller 463, FMA 796, misc 257, div/sqrt 232, compare 100, FPR file 80 | 3805 (FIPR_SER=0 only) |
| **total** | **3518** | **6526** | **5527** | **4496** (no FPU) / **8446** (FPU) |

## Where the ALMs went, and what was cut

At the start (commit e30a47d) the integer side was 4490 ALMs and the CPU 8443; now 3544 and 6529 (FIPR_SER=0). Measured
contributions of the steps (same flow; one or two seeds each; the commits are in `git log`):

* **Issue logic.** The core had a two-entry decoded issue buffer, a third decoded entry (`nx`) for the next micro-op of a
  sequence and two extra decoders to fill it (about 260 + 260 + 140 registers and their muxes). Now the sequence is expanded
  in DEC (the instruction stays in DQ) and there is one issue register: CPU -560 ALMs (8443 -> 7885, with the two items
  below), then about -280 more for the single issue register (7918 -> 7640, seeds 1-2).
* **Fetch queue** 16 -> 8 halfwords (two windows are enough for one instruction per cycle; the cycle counts did not change).
* **GPR file**: the fourth read port, which only read R15 for SGR at an exception, is gone (the R0 port reads it then).
* **Adders and muxes in EX**: branch targets on the address adder, @Rm+ and @-Rn pointer updates on the ALU adder, the control
  register read at issue (STC/STS move it through the ALU), MOV Rm,Rn as an ALU move: the result select has three inputs.
* **Event registers** keep only their defined bits (TRA 8, EXPEVT/INTEVT 12); big-endian support only with `BE = 1`.
* **Caches**: the 8-entry write buffer and the 16 store-queue words in one MLAB pair instead of 1000 flip-flops and 8:1 muxes;
  one miss-address register (`sh4_dcache` 498 -> 327 ALMs, 1071 -> 448 registers).
* **Multiplier**: one 64-bit accumulate adder with a prepared addend instead of three (243 -> 132 ALMs, 510 -> 311 registers);
  this also fixed MAC.L with S = 1 and a negative accumulator (`tests/asm/mac5.S`).
* **FPU** (3805 -> 2919 ALMs; 1928 with FIPR_SER=1): about 1100 flip-flops of operand copies removed (the operands read at issue
  are held and the units start from them), one FPR write port instead of a live-value table, a 53-bit FMA datapath in 7 stages
  instead of 101 bits in 10, a shorter dot unit, FCMP as a small combinational unit. Details in docs/fpu.md.

Registers added for timing in this work: per-byte-lane copies of the forwarding selects (12), the one-hot result / T selects
(about 25), the PR = 1 conversion register (80), the DQ-prediction target (32), the load-extraction and register-read selects
(about 15).

## FIPR / FTRV: dot-product unit or the FMA

| | ALMs (sh4_top) | DSP | M10K | FIPR, cycles per `fipr; dt; bf` iteration | FTRV, cycles per iteration | seeds closing |
|---|---|---|---|---|---|---|
| FIPR_SER=0: four multipliers, one rounding (`sh4_fpu_dot`) | 6529 (6515-6543) | 8 | 28 | 12 | 15 | 3/3 |
| FIPR_SER=1: four dependent steps on the FMA, the partial sum kept unrounded | 5524 (5516-5535) | 4 | 26 | 23 | 26 | 3/3 |

FIPR_SER=1 saves 1005 ALMs, 4 DSP blocks and 2 M10K for 11 more cycles per FIPR / FTRV (both settings stay inside the
error bound of the manual; docs/fpu.md). Before this work the only setting was the dot unit, at 18 / 22 cycles. Which one to
build is the user's decision.

## Area round 2026-11-29 (branch area-cpu): sh4_top, FIPR_SER=1, OBS=0, `quartus/top.sdc`, balanced, seeds 1-4

The CPU as the Pocket build uses it, at c50a805 (the start of the round) and after it: **5928.5 ALMs (5906-5946) -> 5757.8 (5742-5766),
-170.7 ALMs (-2.9 %)**, registers 4548-4580 -> 4367-4440, worst setup over all corners +0.08 to +0.61 ns (before: +0.11 to +0.50),
clock-to-clock hold +0.09 to +0.15 on every seed, 4 of 4 seeds close setup. (Hold on the virtual output pins of the standalone compile,
the artefact described above, was -0.095 and -0.015 on two of the four seeds; it was +0.01 to +0.09 before; the whole-system build has no such pins.)
The seed-to-seed spread of one design is about 20 ALMs and 0.4 ns, so the steps are listed with their effect in synthesis (ALUTs and
registers of `quartus_map`, the whole of sh4_top: 7765 / 4387 at the start, 7502 / 4228 at the end).

| change | map-level effect (ALUTs / registers of sh4_top) |
|---|---|
| QACR0 / QACR1 keep bits 4:2 (the reserved bits read 0); SSR keeps the 12 bits SR defines; TEA and TRA are written as the exception starts (no x_teav, x_has_tea, x_is_trapa, x_tra); the exception code travels as the 5 bits that differ (ecode_c / ecode_x); the trap number travels as the immediate down the store-data path (no tra field in uop_t / e / m) | -35 / -125, then -23 / -33 |
| sh4_decode: one adder for every PC-relative address (BT BF BT/S BF/S BRA BSR, MOV.W / MOV.L @(disp,PC), MOVA) instead of four; the DEC redirect target (rr_id_tgt) takes it from the decoder | -161 / 0 (measured in the order applied, with SPC still written at the start) |
| M stage: one PC adder (pc + 4 link register, pc + 2 for TRAPA, pc - 2 for a delay slot's SPC and the replay address) instead of three | -61 / 0 (the final tree with the three adders put back: 7563 against 7502 ALUTs) |
| EX: one PC adder for the branch fall-through (pc + 4 / 2) and, for an FP instruction in a delay slot, the branch's address (pc - 2), which the FPU now holds as its exception PC (no fpu_exc_pc - 2 adder, no fp_isds) | -67 / 0 |

Tried and not kept: SPC written as the exception starts (x_spcv gone: +37 ALUTs, -32 registers, no gain in ALMs); BRAF / BSRF's pc + 4
from the decoder's adder (0 ALUTs). Equivalence of the decoder change: the old and the new decoder compared on all 65,536 opcodes at six PCs
(`up`, `us`, `seq_last`: 0 mismatches).

Behaviour that changed: only the read-back of reserved bits: QACR0 / QACR1 bits other than 4:2 and SSR bits other than
MD RB BL FD M Q IMASK S T read 0 (they used to return what was written). The tests pin it (`cache1.S` 17-20, `fpe1.S` 50-52).

Area-for-speed trades found and **not** applied (map-level figures on the final tree): `opa2 = opa` (one 4:1 forwarding mux fewer, but the
address adder, the branch and the multiplier then share the select's fan-out with the ALU): -27 ALUTs; no `(* preserve *)` on the EX bundle
(the per-byte select copies merge): -44 ALUTs, -17 registers; the FMA's C > P as one comparator after the product's normalisation mux
instead of four in parallel (an estimate, about -35 ALMs; one LUT level on pm2 -> sw3, the path that fails in some seeds); FLOAT through the FMA instead of
its own normaliser and rounder in sh4_fpu_misc (an estimate, about -100 ALMs; FLOAT takes 3 cycles more) (done later as the macro FPUSHARE: docs/fpushare.md, -359 ALUTs of sh4_fpu with FTRC too); DBR (32 flip-flops and a read-mux input; no game
touches it, but it is architectural). The paths that fail in the seeds that do not close are in the FPU and the fetch redirect (pm2 -> sw3,
tr_on -> fma in1, rr_e_v -> fe_redir -> fpc), not in anything changed here.

## Overlapped FPU issue (branch `cpu-pipe`, docs/cpu-perf.md 6)

Synthesis estimate, whole Pocket build (`MAP_ONLY`, FIPR_SER = 1), sh4_top: combinational ALUTs 7282 -> 7698 (+416), registers 4197 -> 4349 (+152); sh4_fpu's own logic 760 -> 1090 ALUTs, 373 -> 514
registers (scoreboard `pend`, write calendar `cal`, the tags of the pipelined units, the quick result register, the hazard logic), sh4_core +80 ALUTs (decode fields, class bits). The second operand register
of the first version (128 flip-flops) was dropped when the pipelined units started to read `qr` in E. Fitted whole system (real AICA, 2-3 seeds per round, Quartus 25.1, router effort maximum):
**18,150 - 18,200 ALMs of 18,480 (98 %)**, against about 17,550 for the tree before this change (the fits of the other branches of this campaign at the same base): about +600 ALMs, not offset by any saving. What would
pay for it: FIPR_SER is already 1 in the Pocket build; a radix-4 divider is more area, not less; nothing in the CPU was found that costs less than it gives (docs/cpu-perf.md 6, "tried").

Fit rounds (whole system, FIPR_SER = 1, worst slack over the 16 analyses; **49002 is clean: 18,131 ALMs, +0.031 ns, kit `~/pocket-bitstreams/dreamcast-pipe-s49002`**): v1 (second operand register) 41001 -0.270; start-in-E 43001 -0.537 (GPU; CPU -0.45 `e.u.fop` -> FMA unpack),
44001 -0.273 (CPU: `ib0.v` -> `qc`), 44002 -0.578 (GPU `r_bg_z`); 45001 -0.514 (CPU `m_p0.data` -> `m.t_val`), 45002 -0.050 (`ib0.pb` -> `e.vba`); 46001 -0.118 (85 C clean; 0 C: `lv` -> FMA first stage, fixed since),
46002 -0.114 (`m.ea` -> `w_p1.data`); 48001 -0.175 (SDRAM `rq_ext`, `dq_v` -> `fa`), 48002 -0.501 (`dq_ir` / `pend[15]` -> `qc[3]`); 49001 -0.248; 49002 +0.031 (clean). The paths that fail are the GPU's (`gpu_olw`, `tsp_front`, `r_bg_z`), the SDRAM controller's
and the integer issue / write-back paths; the paths of the new logic that were on the lists were `e.u.fop` -> FMA unpack (-0.45, removed by taking the pipelined units' class and operation from registers of the E bundle: `e.fcl`, `e.fkd`,
`e.fmo`, `e.ftr`), `lv` -> FMA first stage (-0.12 at 0 C, removed: `lchq`) and `pend[...]` -> `qc[3]` through `iss` (-0.08 .. -0.42 ns, 3 of 8 seeds, always behind or next to the integer paths into the same endpoint).

## Area round 2026-12-05 (branch `all`): the peripherals, and what the cuts left behind

The d32a build (kit `dreamcast-all-d32a-s55`) was at 18,242-18,284 ALMs of 18,480 and closed timing on one seed in four. This round looked
for logic that does nothing for a game: peripherals never given an area round of their own, and the parts of the existing cuts
(docs/audio-cuts.md) that were still built. Measured with synthesis alone (`quartus_map`, ALUTs: the design is ALUT bound) of the block,
and of the whole Pocket build with the d32a macros (`tools/area_map.sh <tag>`, `tools/area_map.sh diff <a> <b>`: per-entity ALUTs).

| change | ALUTs | what a game sees | verified by |
|---|---|---|---|
| `dc_g1`: the progress count in 8-byte beats up to bit 24 (GDLEND / GDSTARD show bits 24:5), the ring slot's base `fad * 294` in a DSP block, the DMA's write address a counter of its own, the beat's words into the FIFO by index (no shift, no REQ_SES repack), the window test as one unsigned difference | block 1147 -> 1012, whole build -143; +1 DSP | nothing | `sim/g1_eq` (old and new block on one random host: every output equal every clock, seeds 1-6; 5 of 6 injected faults caught, the 6th is equivalent) |
| `dc_onchip`: TCNT0-2 in a block RAM (two ports; a channel's step reads, then writes two clocks later; the channels' decisions at prescaler phases 0 / 1 / 4 so that the steps never meet; a CPU write during a step wins; a read of the word being written gets the count before the step). TCNT writes are whole longwords (the manual's access size) | block 673 -> 566, whole build -98; +2 M10K | the counters' phase a few clocks off (the rate as set) | `sim/mem/tb_onchip` model updated (the step's clocks and drop rules): seeds 1-6; four injected faults caught (the RAM's undefined read is 0xDEADBEEF in Verilator); `tools/sys_smoke.sh` |
| `gpu_top`: `GPU_NO888P` also drops the 24-bit packed write-back (the read-out of that mode was already cut; a render in it is written as 16-bit pixels inside the tile's bytes) | gpu_top own 1010 -> 799 (-211) | a render in 888 packed (already not shown) | `sim/gpu` `make gputn` (the Pocket's GPU options) and `gput` (mode 4 still right without the macro) |
| `dc_dma`: SAR2's end value from the source counter instead of an adder | 510 -> 487 | nothing | `tools/sys_smoke.sh` (SAR2 after a PVR DMA) |
| `gpu_olw`, `gpu_ta`: with the modifier volumes cut (`GPU_NOMODVOL`, MODVOL = 0) the walker does not walk the opaque volume list, and the TA takes the volume lists as lists of no blocks (as TA_ALLOC_CTRL 0 would): the parameters are read and dropped, no triangle set up, no record or list word written, the end interrupt raised. A list of no blocks also skips the tiles' set-up at its start | gpu_olw 508 -> 490, gpu_ta 2901 -> 2809 | nothing more than the cut (no shadows); the TA's and the walker's time on the volumes is gone (tb_ta seed 1: 330,895 -> 204,922 clocks busy) | `ta_model` (`nomv`), `make tan` seeds 1-8, `tb_ta` seeds 1-12 with volumes, `gputn` / `gput` |

Whole build after the first three (synthesis): 27,376 -> 27,085 ALUTs. The Chaos 0 snapshots (4 and 6) run with these changes give the
same instructions retired and the same picture times as before, clock for clock (15,973,467 / 15,541,751 retired in 40 M clocks); the
BIOS with the Sonic disc runs identically too (the GD-ROM unit's log, cycle for cycle).

Fits (whole system, d32a macros, 4 seeds each, worst slack over the 16 analyses):

| round | tree | ALMs | worst slack | failing paths |
|---|---|---|---|---|
| d32a (before) | 5c38bd2 | 18,242-18,284 | +0.034 (55), -0.15, -0.58, (56 incomplete) | `dc_sdram`, I-cache -> VRAM request, `rd_uses_reg` |
| alm1 | d8796fb (dc_g1, dc_onchip, 888 write-back) | 18,075-18,125 (98 %) | -0.29, -0.50, -0.57, -0.59 | DCACHE32's tag banks: tags' read -> bank mux -> hit -> a RAM's write (seeds 61, 64, and 62 at 0 C); `m.ea` -> `w_p1.data`; `ib0` -> `dq_ir`; gpu_top's write-back row address (three terms, seed 63) |
| alm2 | e5bbb4f (+ dc_dma, no volume lists, the bank-wise hit, the row address in two adds) | 18,014-18,101 | -0.65, -0.14, -0.97, -0.12 | every seed: the tags -> the store's hit -> the data RAM's write enable / address / data (the store-or-fill choice of the data port); seed 66 also the texel cache's data RAM write and FMA `out_v` -> `pend` |
| alm3 | 760fea5 (+ the load's event registers after the lanes) | 18,026-18,126 | -0.09, -0.34, -0.18, -0.22; -0.48, -0.40, -0.31, -0.16 (seeds 69-76) | 5 of 8: tags -> store hit -> the data RAM's write; also `tsp_front`, `tsp_texel`, the texel cache's RAM, `x_cnt` -> the I-cache's address, `rd_uses_reg` -> a GPU register |
| alm4 | f94a732 (+ the store's delayed write, gpu_top's registers a clock late) | 18,020-18,154 | -0.24, -0.41, -0.27, -0.34; **+0.058 (81)**, -0.29, **+0.026 (83)**, -0.09 (seeds 77-84) | spread: `dc_sdram`'s command choice, the FPU's `pend`, the I-cache tags -> `qc`, the FMA, `tsp_shade`, `dq_ir` -> `ib0`. **Kit `dreamcast-all-alm4-s81`** (clean +0.058) |
| il2 | f94a732 with the ISP at two pixels a clock (`CUT_ISPL1=0`) | 18,393-18,453 placed, **does not fit**: 1,861-1,866 LABs needed of 1,848 | - | synthesis: +665 ALUTs (isp_tile 1,796 -> 2,439). In the Chaos 0 snapshots the render goes from 66-80 to 53-62 ms a picture, the pictures stay at 5 V-blanks (the CPU is the limit) |

After alm1: the DCACHE32 hit from each bank's own compare, then bit 14 picks; the write-back row address in two adds a clock apart
(e5bbb4f). Cache system tests, 300 random integer and 80 FP programs with +cache +bgap=4 pass on the Pocket's cache options.
Then (77d418d) a load's byte lanes and sign come from the cache's word alone and TEA / TRA / EXPEVT / INTEVT (longword registers)
are ORed in after them: the decode of the address is out of the load's path (`m.ea` -> `w_p1.data`). A byte or word read of those
four registers, which the manual does not define, now gives the whole word.
Tried after alm2 and reverted (5f2c309, 760fea5): the data port's choice between an early fill's beat and a store made from early signals (a
cacheable store committing during an early fill takes the port; the hit only its write enable). A store that misses then loses the fill's
beat too, and such stores are common (no allocation on a write): in Chaos 0 snapshot 6 picture 2 went from 5 to 6 V-blanks.
After alm3 (f94a732): a store that hits writes the data RAM a clock later from registers (a load of that word in the store's clock or the next
is replayed; a fill beat in the write's clock is lost as before); gpu_top's register writes a clock late from registers. Chaos 0: every
picture still 5 V-blanks, the margin 0.1 ms smaller at most.

## History: stage A (the first version, not 100 MHz)

The first version (5 stages, optional dual issue, decode and pair check in one stage) was 3810 ALMs single issue and 5018 dual
issue for the integer core alone, with a critical path of about 18 ns (54 / 48 MHz); docs/cpu.md, 1.3 has the comparison. The
second version (the 100 MHz restructure) was at 4088 ALMs for the integer core alone and -0.65 ns of worst slack for the whole
CPU when this round of work started; the table above is the result.
