# FPUSHARE: FLOAT and FTRC on the FMA unit

Branch `fpushare` (from `cleanup`). Macro `FPUSHARE` (default off: the code and the netlist of the default build are unchanged, checked at map level: `sh4_fpu` 3270 ALUTs / 1870 registers before and after).
`FPUSHARE` = `FPUSHARE_FLOAT` + `FPUSHARE_FTRC`; `FPUSHARE_FLOAT` alone moves FLOAT only; `FPUSHARE_FTRC` implies `FPUSHARE_FLOAT`. Every source file that looks at them repeats the six lines
that make `FPUSHARE` define the other two (a `` `define `` is not relied on to cross files). In Quartus: `MACROS=FPUSHARE` / `CPU_MACROS="FPUSHARE"`; in Verilator `+define+FPUSHARE`
(`DEFS="+define+FPUSHARE" tools/jsr_bench.sh`). `tools/macros.sh` knows the three names.

## What was shared

`sh4_fpu_misc` (FLOAT and FTRC, 373 ALUTs / 210 registers) had its own normaliser (leading-zero count + 32-bit shifter), rounder / packer (`rnd_pack`), sign handling, right shifter and
saturation: every one of them is in the FMA already (R4 alignment shifter with the sticky bit, R5 adder, R6 leading zeros, R7 normaliser, R8 `rnd_pack`).
Both conversions are written as sums the FMA computes exactly, so the result and the flags are bit for bit those of the old unit.

**FLOAT** (`in_fl`, operand `in_i` = FPUL). The integer x is `C + P` with C = the unsigned 32-bit pattern of x (exponent 158, no hidden bit: the pattern sits in bits 47:16 of the
48-bit mantissa field) and P = -2^32 x 1.0 when x < 0, zero otherwise (x = pattern - 2^32). No negation is needed: the adder subtracts the pattern from 2^32 in the datapath
(the larger operand is P, the pattern is aligned one bit down by the ordinary exponent difference, 159 - 158). The sum is exact, the normaliser and the rounder do the rest.
R1 loads the operand registers with the override (`fl`): `ma1`, `mb1`, `mc1`, `ml1` (8 more bits of C), the operand flags (normal / zero), the signs; R2 loads the exponents 159 / 158.

**FTRC** (`in_ft`, operand FRm as FADD's `in_b`, op 0). The result is `x * 1.0 + 2^31` with the aligned product cleared below the integer point (the 20 low bits of `ss4` in R4: truncation
toward zero), so the adder's output bits 51:20 are the integer in offset binary; bit 31 inverted gives the two's complement (`iv7`, R7). Class (in range, +big, NaN / -big, below one:
the same decisions as the old `cls`) comes from the operand's exponent beside the datapath (`ct2`), -2^31 is in range, flags are V only. `in_c`, the denormal kinds and the special-value
summary of the FMA are overridden for it.

Outside the FMA: `sh4_core` marks both ops as pipelined FMA-class ops (`fsf`; `fkd` = {FTRC, FLOAT}, `fmo` = 0 for FTRC), `sh4_pkg::fp_flags` gives them the FMA's write slot
(`ws` = 3), `sh4_fpu` routes the exclusive ones (PR = 1 or exceptions enabled) through `S_FMA` (`op_fmu`), a tag bit `ft_f` follows the 7 stages so that an FTRC result goes to FPUL
(`p_fu`: fpul write, `pend_u` clear), and `sh4_fpu_misc` is not instantiated (with `FPUSHARE_FLOAT` alone it is the FTRC-only version, 153 ALUTs). The scoreboard / calendar logic is
untouched: FLOAT and FTRC use the slot code of FADD that already existed.

## Area (quartus_map, `tools/blk_map.sh`, FIPR_SER = 1, OBS = 0, area technique; combinational ALUTs / registers)

| entity | default | `FPUSHARE_FLOAT` | `FPUSHARE` |
|---|---|---|---|
| `sh4_fpu_misc` | 373 / 210 | 153 / 146 | (gone) |
| `sh4_fpu_fma` | 1070 / 643 | 1090 / 660 | 1141 / 720 |
| `sh4_fpu` own logic | 1160 / 609 | 1180 / 610 | 1109 / 609 |
| `sh4_fpu` total | **3270 / 1870** | **3085 / 1824** (-185 / -46) | **2911 / 1737** (-359 / -133) |
| `sh4_top` (FPU 1, FIPR_SER 1, OBS 0) | 7904 / 4564 | | **7504 / 4436** (-400 / -128) |

(`sh4_top` also loses a few ALUTs in the decoder / issue: the unit select `fkd`, the FTRC class.) The fitter's figure is what counts; at map level -359 ALUTs is about
-200 ALMs of the FPU. Cost of the FMA side: the operand overrides in R1, the class and the tag bits, the 32-bit tap `iv7` and one more branch of the result select in R8.

## Latency

| operation | before | with the macro |
|---|---|---|
| FLOAT, FTRC pipelined (single precision, no exception enabled) | 4 stages, write slot issue + 5 | 7 stages (the FMA's), slot issue + 8: **+3 clocks** |
| FLOAT, FTRC exclusive (PR = 1 or exceptions enabled) | S_MS, 4 stages | S_FMA, 7 stages: +3 clocks |
| throughput | one a clock | one a clock |

`tools/bench_fp.sh` (dependent `float fpul,fr2; ftrc fr2,fpul` loop): **12 -> 18 cycles per iteration** (FLOAT alone: 15) (FADD / FMUL / FMAC unchanged, 9). An independent FLOAT / FTRC costs nothing more; the
cost is for what waits for the result: the FP instruction that reads the FLOAT's FRn (`fmul` after `float`), the `sts fpul,Rn` after an FTRC (the integer pipe waits on `pend_u`).
Frequency (docs/cpu-perf.md, Flycast trace of a JSR picture): float / ftrc are 1.7 % of the instructions and take 1.2 clocks each in the unit's own time (+1.5 waiting for the
`lds r,fpul` before a FLOAT); the real effect is for `tools/jsr_bench.sh` (`DEFS="+define+FPUSHARE"`, or `FPUSHARE_FLOAT` for FLOAT alone).

## Tried and not kept

* The FMA's C > P as one comparator after the product normalisation (`cgt = cn > pn`, equal to the four parallel compares because `cn` is the mux of the addend / chained sum and `pn` the
  normalised product): +7 ALUTs at map level, as docs/perf-all.md found (Quartus had shared them); not applied.
* The second operand conversion of the PR = 1 path (`cpb` / `cvm`, `d2s_a` + `d2s_b`): about 118 ALUTs / 86 registers at map level, but a serial conversion needs the operands of the
  second pair held for a clock (`qr` is reloaded after the start: 64 more flip-flops) and a 40-bit select into `d2s_b`: the net is about -40 ALUTs for +2 clocks of every double operation
  and a new state in the sequencer; not done.
* FDIV / FSQRT's final `rnd_pack` through the FMA: +7 clocks of every divide (the FMA is 7 stages); the pack is about 50 ALUTs: not done.
* FCMP through the FMA: the T bit is wanted in E (a branch follows); `cmpu` / `cmpu32` stay.

## Verification (all with the macro on; the default stays what it was)

* Unit tests (`make -C sim/fpu FPUSHARE=2 build_float/VTOP build_ftrc/VTOP build_fma/VTOP build_chain/VTOP`, `tools/test_fpu.py float|ftrc|fma|chain N seed`; `FPUSHARE=1` builds FLOAT only and
  `FPUSHARE=1 test_fpu.py misc` tests the FTRC-only misc): FLOAT 200,000 + 300,000 + 200,000 vectors (integers of every length, the 24-bit rounding corners, both rounding modes), FTRC
  400,000 + 300,000 + 200,000 (random floats, denormals, NaN, inf, +-2^31 and its neighbours, fractions just below an integer), FMA 200,000 + 300,000, chain (FIPR / FTRV steps) 20,000: 0 mismatches
  against `tools/fpu_model.py`.
* `FIPR_SER=1 VEXTRA="+define+FPUSHARE" tools/regress.sh quick`: **REGRESSION PASS** (system tests with and without caches, random integer programs, random FP programs against qemu: plain, with waits, with
  caches, `check_regidx`, `test_fp_dir.py` single and double precision, FIPR / FTRV, FLOAT / FTRC / FCNV / FCMP). The same run with `FPUSHARE_FLOAT` alone and with no macro passed (the simulator is rebuilt for each: `rm -rf sim/build_s1 sim/build_t1`, make does not see a changed `VEXTRA`), and the **full** `tools/regress.sh` with `FPUSHARE` passed (150 integer seeds x 3 variants, FP seeds 1-100 / 501-550 / 801-850); `test_fsca.py` (FSCA / FSRRA, the FMA's other user): 182 values, 0 wrong.
* Mutations (a broken FLOAT sign handling in the FMA; the FTRC truncation mask one bit short): both caught by `tools/run_fp.sh 1 30 60` on the core.
* The simulator's own checks of the write calendar (`a write landed in a clock the calendar did not reserve`, two writes in a clock, a write during an exclusive operation) are on in the
  Verilator build and did not fire.

## Timing risks (no fit was run)

* The paths into FMA R1 gain a mux on the data of `ma1 mb1 mc1` (24 bits each), the operand flags and `sp1`: the select `in_fl` / `in_ft` is `~tr_on & (g_sf ? g_kind[x] : c_x)`, three levels
  from the E-stage registers, the data it selects between arrive later (`tr_on` mux, exponent test), so the extra input should be absorbed in the last LUT; `tr_on -> fma in1` is the path to
  watch (docs/area.md).
* R2 gets the exponent override muxes (`ep2`, `ec2`, from registers, short) and the FTRC class (`ct2`, from R1's registers).
* R4: the truncation mask on the 20 low bits of `ss4` (a gate after the sticky logic). R8: one more branch in the result select (`out_res` / `out_flags`, from registers).
* `sw3` and the exponent-difference path are untouched (no extra level on pm2 -> sw3).
* The write-back / hazard logic of `sh4_fpu` is the same: FLOAT / FTRC use FADD's slot and tag path; the new terms are `p_fu = p_fv & ft_f[6]` (the FPUL write enable and the `pend_u` clear,
  both registered inputs) and `p_wr = p_fv & ~ft_f[6]`.
