# FPU (stage B)

Modules: `sh4_fpu.sv` (controller: 32 registers in two banks, FPSCR, FPUL, sequencing), `sh4_fpu_fma.sv`
(FADD FSUB FMUL FMAC, fused, six register stages), `sh4_fpu_divsqrt.sv` (FDIV FSQRT, bit-serial, 27 cycles),
`sh4_fpu_misc.sv` (FLOAT FTRC FCMP, one stage), `sh4_fpu_dot.sv` (FIPR / one FTRV row, four multipliers, six stages),
`sh4_fp_pkg.sv` (classification, rounding and packing, double<->single). Decode of `0xFxxx` is in `sh4_decode.sv`.

Instructions: FADD FSUB FMUL FDIV FSQRT FMAC FLDI0 FLDI1 FNEG FABS FCMP/EQ FCMP/GT FLOAT FTRC FCNVSD FCNVDS FIPR FTRV
FRCHG FSCHG, FMOV in all SZ=0 and SZ=1 forms (including XD registers), FLDS FSTS, LDS/STS (.L) FPUL and FPSCR.
**Not implemented: FSCA and FSRRA**: they are SH-4A additions, not in the SH7750/SH7091 (the decoder raises the
illegal-instruction exception for them; `tools/check_decode.py` records the exception).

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
* **FIPR and FTRV are approximate on the real chip and so here, but not the same approximation.** The four exact
  48-bit products are aligned to the largest exponent in a 50-bit window (what falls below it is dropped), summed
  and rounded once; I is always set; V and E follow the manual. Over 60,000 random vectors the RTL agrees bit for bit
  with a Python model of this algorithm and every result is inside the maximum error the manual gives (6.6.1). Real
  hardware will differ from this by up to that bound, on cancelling sums in the last bit or two.
* FPU exceptions (cause/flag/enable, exception code 0x120): when `DN = 0` or an enable bit is set, a computation
  waits for the integer pipeline to drain and blocks younger instructions until it completes, so that the exception
  is precise (SPC = the FP instruction, or the branch if it is in a delay slot). In the normal case (DN=1, enables 0)
  nothing can be raised and integer instructions keep running behind an FP computation.

## Performance (RTL, 100 MHz)

The FPU takes **one FP-class instruction at a time**: a younger FP instruction waits until the previous one has
completed; integer instructions (and T-free branches) run in the shadow of an FP computation. `tools/bench_fp.sh`
(cycles per loop iteration of the loop `op; dt; bf`):

| Operation | cycles in this core | Real SH-4 (Table 8.3), cycles at 200 MHz: issue / latency |
|---|---|---|
| FADD, FSUB, FMUL, FMAC | 9 | 1 / 3-4 |
| FDIV | 32 | 1 (but 12-13 busy) / 12-13 |
| FSQRT | 31 | 1 / 11-12 |
| FLOAT + FTRC (two instructions) | 9 | 1 / 3-4 each |
| FIPR | 10 | 1 / 4-5 |
| FTRV | 14 | 1 (4 busy) / 5-8 |
| FMOV load + store of one word | 9 | 1 / 2 |

(9 cycles = 1 for D, 1 for E/go, 6 for the fused pipeline, 1 write; the loop overhead hides in the shadow.) An FP
operation therefore costs about 4-6x the real chip's latency in time and, because nothing overlaps, up to 18x in
throughput for independent operations. A scoreboard on the 32 registers, a write-back slot calendar and operand
reads for pairs of FP instructions would restore the overlap; they were not built.

## Area of the options (stage B)

See docs/area.md.
