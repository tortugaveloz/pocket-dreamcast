# Area and timing

Device 5CEBA4F23C8 (Cyclone V): 18,480 ALMs, 66 DSP blocks, 3.1 Mbit of M10K (about 308 blocks).
Flow: Quartus Prime Standard 25.1, standalone compile of the CPU top (`tools/fit.sh`), every port a virtual pin, one
clock constrained at 100 MHz (`create_clock -period 10`, `quartus/core.sdc`). Memory interfaces are not on a
board; their delays are modelled by `set_input_delay` / `set_output_delay` (block-RAM clock-to-out and hit
select on the way in, address set-up on the way out). Three seeds (1, 2, 3) per configuration; numbers are
**mean (min-max)**. "Balanced" is Quartus' default `OPTIMIZATION_MODE`; "area" is `AGGRESSIVE AREA` with
`OPTIMIZATION_TECHNIQUE AREA` and area-oriented physical synthesis. Setup slack is the worst slack at the 10 ns
clock in the slow 1100 mV model at 85 C and at 0 C; "Fmax" is Quartus' restricted Fmax in the 85 C model.
Everything recorded below was produced by the commands in README.md; the raw per-seed numbers are in
`$FITROOT/<tag>_s<seed>/summary.json` and the Quartus reports.

## Stage A: integer core

| Configuration | ALMs | Registers | DSP | M10K | Setup slack 85 C (ns) | Setup slack 0 C (ns) | Fmax 85 C (MHz) |
|---|---|---|---|---|---|---|---|
| single issue, balanced | 3810 (3808-3812) | 1676 (1672-1680) | 3 | 0 | -8.50 (-9.19 to -8.15) | -8.58 (-9.17 to -8.23) | 54.1 (52.1-55.1) |
| single issue, area | 3686 (3681-3693) | 1684 (1675-1694) | 3 | 0 | -9.99 (-10.52 to -9.56) | -9.85 (-10.42 to -9.36) | 50.0 (48.7-51.1) |
| dual issue, balanced | 5018 (5008-5024) | 2069 (2062-2072) | 3 | 0 | -10.75 (-11.01 to -10.39) | -10.67 (-10.97 to -10.31) | 48.2 (47.6-49.0) |
| dual issue, area | 4772 (4754-4781) | 2062 (2047-2079) | 3 | 0 | -11.75 (-12.32 to -10.91) | -11.48 (-12.00 to -10.78) | 46.0 (44.8-47.8) |

(The register file is MLAB, which Quartus counts in ALMs; the fetch queue and pipeline registers are flops.
Memory bits: 0 because no M10K is used; the register file takes about 40 MLABs, included in the ALM count.)

**Timing does not close at 100 MHz.** The worst path is about 18 ns: fetch-queue read mux (2 levels), the full
instruction decode (4), the hazard check and issue decision (5), the queue-pointer update (3). The decoder sits in
series with the issue logic because the queue holds raw halfwords. What it takes to reach 100 MHz is a
pre-decoded issue buffer between the queue and D (decode in the previous stage, pair legality precomputed per
buffer entry), a scoreboard instead of register-index compares, and registering the E-stage branch outcome one
cycle before it kills D. Each of those costs flip-flops and about one extra cycle of branch penalty; they were
not built in stage A because the remaining stages (FPU, MMU, caches) change the same logic. The estimate is that
the integer core alone can reach 85-100 MHz with them, the FPU, MMU and cache paths being the next limits. This is an
estimate, not a measurement.

### Per block (balanced, seed 1)

| Block | single ALMs | dual ALMs | Registers (single / dual) |
|---|---|---|---|
| top-level logic of `sh4_core` (fetch queue, issue/hazards, E/M/S pipeline registers and muxes, exceptions, branch unit, ports) | 2565 | 2953 | 1507 / 1910 |
| ALU (`sh4_alu`) | 211 | 403 | - |
| decoders (`sh4_decode`, two copies) | 363 | 689 | - |
| operand forwarding (`sh4_fwd`, `sh4_byp`) | ~120 | ~270 | - |
| MT compare units | 46 | 86 | - |
| multiplier / MAC (`sh4_mul`, 3 DSP) | 247 | 247 | 130 |
| register file (`sh4_regfile`, 6 read ports in MLAB) | 236 | 334 | 32 |
| **total** | **3808** | **5020** | |

(The single-issue build still carries a part of the second decoder and forwarding path; a `generate` on `DUAL` would
remove about 100-150 ALMs. The ALU is larger in the dual build only because Quartus restructures it differently
around the slot steering.)

### Against the budget

The chip has 18,480 ALMs. The integer core alone is 20.6 % (single issue) or 27.2 % (dual issue) of it. The rest
of a Dreamcast (PowerVR2 CLX2 with its tile accelerator, AICA with its ARM7 and DSP, GD-ROM interface, memory
controllers, video) still has to fit in what remains after the FPU, MMU and caches; see the later stages.
MIRLO64's CPU (VR4300 + FPU + TLB in the same chip) is the comparison the user asked for; that figure was not
looked up here (`projects/fits.json` in the MIRLO64 repository has the whole-design counts only).

### CPI of small kernels (RTL simulation, zero-wait memory)

`tools/bench.sh`: cycles per loop iteration, from two runs of different length. `tools/sh4_timing.py` gives a
rough estimate of the same loops on the real 200 MHz dual-issue SH-4 from the manual's Tables 8.2/8.3 (an
estimate, not a measurement).

| Kernel (instructions per iteration) | this core, single | this core, dual | real SH-4, estimated | time per iteration: dual @100 MHz vs real @200 MHz |
|---|---|---|---|---|
| memcpy, 2 words per iteration (7) | 8 cycles, CPI 1.14 | 7 cycles, CPI 1.00 | 6 cycles | 70 ns vs 30 ns: 2.3x slower |
| memcpy, 1 word per iteration (5) | 8, CPI 1.60 | 7, CPI 1.40 | 4 | 70 ns vs 20 ns: 3.5x |
| sum of loads, 2 words (6) | 8, CPI 1.33 | 8, CPI 1.33 | 6 | 80 ns vs 30 ns: 2.7x |
| multiply loop with MUL.L (7) | 13, CPI 1.86 | 13, CPI 1.86 | 13 | 130 ns vs 65 ns: 2.0x |
| MAC.L dot product (3) | 8, CPI 2.67 | 8, CPI 2.67 | about 4 | 80 ns vs 20 ns: 4x |
| call and return of a leaf function (9) | 15, CPI 1.67 | 14, CPI 1.56 | not modelled | |

A 100 MHz core is about 2-3x slower per iteration than the real chip on these loops even with the dual-issue rules,
mostly because of the branch penalty (a taken loop branch costs two bubbles here against none or one there), the
load-use bubble and the dependent or conflicting pairs that cannot issue together. Closing the gap needs, in order of effect:
a branch target buffer or loop buffer, a deeper but pre-decoded front end that allows dependent pairs across
queue entries, three or four GPR write ports, and a faster clock. None of the dual-issue gain shows up in loops
whose critical path is a load-to-use or a loop-carried add.
