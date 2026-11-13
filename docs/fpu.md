# FPU

Modules: `sh4_fpu.sv` (controller: 32 registers in two banks, FPSCR, FPUL, sequencing; the FPR file),
`sh4_fpu_fma.sv` (FADD FSUB FMUL FMAC, fused, 7 register stages; also the steps of FIPR / FTRV when `FIPR_SER = 1`),
`sh4_fpu_divsqrt.sv` (FDIV FSQRT, bit-serial, 28-29 cycles), `sh4_fpu_misc.sv` (FLOAT FTRC, 3 stages; and `sh4_fpu_cmp`,
FCMP single and double, combinational), `sh4_fpu_dot.sv` (FIPR / one FTRV row, four multipliers, 8 stages, only with
`FIPR_SER = 0`), `sh4_fp_pkg.sv` (classification, the special-operand summary, rounding and packing, double<->single).
Decode of `0xFxxx` is in `sh4_decode.sv`. Each unit alone closes timing at 100 MHz (docs/area.md).

Parameter `FIPR_SER` (sh4_top -> sh4_core -> sh4_fpu, default 0): 0 = FIPR / FTRV on the four-multiplier dot-product
unit; 1 = FIPR / FTRV as four dependent steps on the FMA unit (no dot-product unit: about 900 ALMs and 4 DSP blocks less,
FIPR / FTRV about 11 cycles slower; see "Performance" and "Area" below).

How an operation flows (cycle 0 = the issue stage of the core):

* 0: the operands are read from the FPR file (four read ports, MLAB) into `qr`; an FP store's data is `qr[0]`.
* 1 (E): `qr` holds them (`go`); the result of an immediate operation (FMOV, FNEG, FABS, FLDI, FSTS, FCNVSD) is computed.
* 2: the command acts unless it was flushed (`kill`, registered): the unit is started from `qr`, an immediate result is
  written, FCMP completes (T is written at the end of the cycle); PR=1 operands are converted (into `qr`) and the unit
  starts in cycle 3.
* The result is written into the FPR file in the cycle it leaves the unit (one write port: the second word of a double
  result takes one more cycle). The next FP instruction can issue in the following cycle.
* `busy` and `tpend` are registers (their next value is computed); an FP load's data is registered and written in the
  cycle after `ld_v` (`ld_v` only enables that write).

Instructions: FADD FSUB FMUL FDIV FSQRT FMAC FLDI0 FLDI1 FNEG FABS FCMP/EQ FCMP/GT FLOAT FTRC FCNVSD FCNVDS FIPR FTRV
FRCHG FSCHG, FMOV in all SZ=0 and SZ=1 forms (including XD registers), FLDS FSTS, LDS/STS (.L) FPUL and FPSCR.
**FSCA and FSRRA** (2026-11-13): the Dreamcast's BIOS executes FSCA (at 0x8C099634, in what looks like the start-up animation's
rotation), so the SH7091 has them, whatever the manual of the SH7750 says. They decode as **no-ops for now** (nothing is written:
a stop-gap so that the BIOS goes on); the real ones are to be built: FSRRA as a square root and a division on `sh4_fpu_divsqrt`,
FSCA as a table of 256 (sin, cos) pairs of the quarter turn and a third-order step on `sh4_fpu_fma`.

## The fp64-as-fp32 rule (FPSCR.PR = 1)

Operands that are doubles (DRn = FR[n], FR[n+1] with n even; FR[n] holds the high word) are converted to single
precision (rounded per FPSCR.RM), the operation is done by the single-precision unit, and the result is widened
back (exactly) into the register pair.

| Instruction with PR = 1 | Result |
|---|---|
| FADD FSUB FMUL FDIV FSQRT | the single-precision result of the converted operands, widened: **the low 29 fraction bits are always zero**, the exponent range is the single's (overflow to infinity above about 3.4e38, flush to zero below 1.2e-38), double denormals read as zero |
| FCMP/EQ, FCMP/GT | **exact**: the 64-bit patterns are compared (NaN: unordered; +0 = -0) |
| FLOAT FPUL,DRn | the single-precision conversion of the integer, widened |
| FTRC DRm,FPUL | converts through single: integers above 2^24 lose their low bits before the truncation |
| FCNVDS DRm,FPUL, FCNVSD FPUL,DRn | the single conversion (rounded per RM) / exact widening |
| FNEG FABS DRn | bit-exact (sign of the high word) |
| FMOV (SZ=1) | bit-exact 64-bit moves, including to and from XD registers |
| FMAC, FIPR, FTRV | defined for PR=0 only on the real chip; here they execute as PR=0 |

NaNs keep their sNaN/qNaN bit and truncate the payload; infinities map to infinities.

Operand conversion flags (overflow, underflow, inexact from the double to single narrowing) are or-ed into the
operation's flags.

## What is bit-exact for PR = 0

`tools/fpu_model.py` (exact rational arithmetic, written from the manual's pseudo-code and special-case tables) and
the RTL agree on 100,000-vector random runs of FADD FSUB FMUL FMAC (all four rounding/denormal settings, special values
and cancellation cases), 20,000 of FDIV/FSQRT and 30,000 of FLOAT/FTRC/FCMP (`tools/test_fpu.py`), with all flags. The
model itself agrees with `numpy.float32` on 325,000 normal-range add/mul/div/sqrt results. FMAC rounds once (fused);
FADD/FSUB/FMUL are correctly rounded IEEE operations.

Behaviour fixed by this design where the manual leaves room or the real unit differs:

* **Denormals.** DN=1 (the reset value 0x00040001): denormal inputs are zeros. DN=0: a denormal input to FADD/FSUB/
  FMUL/FMAC/FDIV/FSQRT/FIPR/FTRV raises the FPU error (cause E, not maskable, destination unchanged); FCMP, FTRC and
  FLOAT read denormals by value. **Results below 2^-126 are flushed to a zero of the same sign in both modes**
  (U and I set); the real chip delivers denormal results with DN=0 (not implemented, area).
* NaN results are 0x7FBFFFFF; an sNaN input sets V (with the enable bit it is an exception and the destination is
  unchanged), a qNaN passes through as 0x7FBFFFFF.
* Overflow: infinity (RN) or the largest normal (RZ); O and I set. x/0: infinity with Z. 0/0, inf/inf, inf*0,
  inf-inf, sqrt(negative): V and qNaN.
* FTRC: positive overflow and +infinity give 0x7FFFFFFF, negative overflow, -infinity and NaN give 0x80000000, all
  with V (manual 10.46).
* **FIPR and FTRV are approximate on the real chip and so here, but not the same approximation.** I is always set;
  V and E follow the manual; special operands (NaN, infinity, inf*0, +inf + -inf, all-zero products) give the same
  results with both settings. The finite sum:
  * `FIPR_SER = 0` (`sh4_fpu_dot`): the four exact 48-bit products (not normalised) are aligned to the largest product
    exponent in a 52-bit window (what falls 50-51 bits below the largest product's leading bit is dropped), summed
    and rounded once (`tools/fpu_model.py: dot_model`).
  * `FIPR_SER = 1` (`sh4_fpu_fma`, four dependent steps): ((p0 + p1) + p2) + p3, each step exact up to a 53-bit window
    with a sticky bit, the partial sum truncated to 48 bits (never rounded to single precision) and fed back as the
    next step's addend; only the last step rounds (`chain_model`). Rounding every step (four FMACs) would not be
    enough: such a chain leaves the manual's bound on about 0.7 % of cancelling vectors.

  In both cases `tools/test_fpu.py dot|chain` checks every result bit for bit against the algorithm's model and against
  the maximum error the manual gives (6.6.1, `dot_exact_bound`); `tools/test_fp_dir.py` checks FIPR / FTRV through
  the core against the same models (with `FIPR_SER=1` in the environment for the serial build), including FTRV with
  DN = 0 and with an enabled exception (destination unchanged). Real hardware will differ from either by up to that
  bound, on cancelling sums in the last bit or two.
* FTRV writes its four results as they leave the unit; when an exception is possible (`DN = 0` or an enable bit set) it
  first runs once without writing, and only if no exception is raised a second time with the writes.
* FPU exceptions (cause/flag/enable, exception code 0x120): when `DN = 0` or an enable bit is set, a computation
  waits for the integer pipeline to drain and blocks younger instructions until it completes, so that the exception
  is precise (SPC = the FP instruction, or the branch if it is in a delay slot). In the normal case (DN=1, enables 0)
  nothing can be raised and integer instructions keep running behind an FP computation.

## Performance (RTL, 100 MHz)

The FPU takes **one FP-class instruction at a time**: a younger FP instruction waits until the previous one has completed
and its register write has landed; integer instructions run in the shadow of an FP computation. `tools/bench_fp.sh`
(cycles per iteration of the loop `op; dt; bf`, ideal memory; the loop's backward BF costs 2 of them):

| Operation | cycles per iteration, `FIPR_SER = 0` | `FIPR_SER = 1` | before this version | Real SH-4 (Table 8.3), cycles at 200 MHz: issue / latency |
|---|---|---|---|---|
| FADD, FSUB, FMUL, FMAC | 10 | 10 | 17 | 1 / 3-4 |
| FDIV | 32 | 32 | 37 | 1 (but 12-13 busy) / 12-13 |
| FSQRT | 31 | 31 | 36 | 1 / 11-12 |
| FLOAT + FTRC (two instructions) | 14 | 14 | 19 | 1 / 3-4 each |
| FIPR | 12 | 23 | 18 | 1 / 4-5 |
| FTRV | 15 | 26 | 22 | 1 (4 busy) / 5-8 |
| FMOV load + store of one word | 9 | 9 | 11 | 1 / 2 |

With FPSCR.PR = 1 (the same loop, `fadd dr2,dr0` / `fdiv dr2,dr0`; measured once, not part of `tests/bench_fp`):
FADD 12 cycles (before: 18), FDIV 34 (before: 38): one cycle for the operand conversion, one for the second result word.
Since then the conversion was split around a register for timing (classification, then rounding and packing: one more cycle
for every PR = 1 operation with converted operands) and FLOAT / FTRC got a fourth stage (one more cycle each); the table
above has the current numbers.

An FP operation therefore costs about 5-6x the real chip's time for a dependent chain (about 9 cycles at 100 MHz against 3-4 at
200 MHz) and, because nothing overlaps, more than that in throughput for independent operations. This is the largest
performance risk of the CPU: a Dreamcast game spends a large share of its time in FIPR / FTRV / FMAC / FADD sequences. What it
would take: a scoreboard on the 32 registers, a write-back calendar, and operand reads for pairs of FP instructions so that
the pipelined units (which accept one operation per cycle) overlap independent operations; none of that was built.
Where the latency goes (FADD): issue, E, the start (the flush decision), 7 FMA stages, the write. FIPR_SER = 1: four
dependent FMA steps 4 cycles apart (the sum of a step is fed back from the normalisation stage, before rounding).

## Area of the options (stage B)

docs/area.md has the CPU configurations at the final commit (sh4_top with the FPU: 6523 ALMs with FIPR_SER=0, 5520 with
FIPR_SER=1, both closing timing). The tables below are the FPU work itself, measured on its own branch against the core of that
time (Quartus 25.1, balanced, seeds 1 and 2, mean (min-max); "before" is commit 0d4ac6a; `tools/entity_table.py`):

`sh4_core` with the FPU (`FPU=1`, `quartus/core.sdc`):

| | ALMs | Registers | DSP | M10K | worst setup slack (ns) |
|---|---|---|---|---|---|
| before | 7966 (7963-7969) | 7522 (7516-7527) | 8 | 5 | -0.92 (-1.06 to -0.79) |
| `FIPR_SER = 0` | 7201 (7189-7212) | 5217 (5207-5226) | 8 | 3 | -0.49 (-0.65 to -0.34) |
| `FIPR_SER = 1` | 6231 (6209-6253) | 4276 (4266-4286) | 4 | 1 | -0.45 (-0.51 to -0.39) |

(The failing paths are in the integer core, as before: `x_cnt` / issue buffer / GPR read address, `ret_n`; no FPU path
is below +0.2 ns.)

The FPU inside those compiles, per entity (ALMs / registers, seed 1 and 2):

| Entity | before | `FIPR_SER = 0` | `FIPR_SER = 1` |
|---|---|---|---|
| controller (`sh4_fpu` own logic) | 807, 814 / 1625, 1626 | 488, 482 / 495, 517 | 469, 460 / 354, 363 |
| FPR file (4 read ports) | 274, 273 (2 write ports, LVT) | 86, 86 (1 write port) | 86, 86 |
| `sh4_fpu_cmp` (FCMP, was in misc + controller) | - | 97, 98 | 108, 100 |
| `sh4_fpu_fma` | 945, 944 / 953, 978 | 718, 710 / 513, 519 | 813, 803 / 581, 581 |
| `sh4_fpu_dot` (4 DSP) | 1176, 1175 / 1437, 1443 | 1048, 1055 / 859, 861 | - |
| `sh4_fpu_misc` | 347, 350 / 279, 284 | 267, 257 / 168, 159 | 267, 269 / 167, 162 |
| `sh4_fpu_divsqrt` | 256, 257 / 261, 251 | 227, 226 / 200, 205 | 234, 237 / 214, 207 |
| **FPU total** | **3809 (3805-3813) / 4605**, 5 DSP, 5 M10K | **2923 (2915-2931) / 2248**, 5 DSP, 3 M10K | **1968 (1957-1979) / 1315**, 1 DSP, 1 M10K |

Each block compiled alone (`quartus/clk_only.sdc`, virtual pins; ALMs, worst setup slack over all corners for seed 1 / seed 2):

| Block | before | after |
|---|---|---|
| `sh4_fpu`, `FIPR_SER = 0` | 3928 (3926-3929), +0.06 / -0.01 | 3032 (3027-3037), +0.43 / +0.61 |
| `sh4_fpu`, `FIPR_SER = 1` | - | 2066 (2061-2071), +0.39 / +0.76 |
| `sh4_fpu_fma` | 1033 (1032-1033), +0.78 / +0.61 | 864 (863-864), +0.61 / +0.53 |
| `sh4_fpu_dot` | 1358 (1356-1359), +0.87 / +0.64 | 1241 (1240-1241), +0.63 / +0.65 |
| `sh4_fpu_misc` | 427 (426-427), +2.67 / +3.22 | 300 (299-300), +1.00 / +1.11 |
| `sh4_fpu_divsqrt` | 324 (322-325), +0.26 / +0.36 | 307 (307), +1.87 / +2.04 |

Where the registers went: the controller kept seven copies of operands (qr, cm_q, qs, ys, ft, the unit operand
registers, dt_x/dt_y: about 1100 flops); now the issue-stage read is held in E and the units start from it. The FMA's
101-bit datapath became 53 bits (enough for one correct rounding: exact where the exponents differ by 0 or 1, guard and
sticky bits otherwise), and every unit carried a 38-bit special result through its pipeline (Quartus put those shift
registers into M10K blocks); now an 8-bit summary of the special operands is carried and decided at the end.
