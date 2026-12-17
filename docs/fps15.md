# fps15: JSR at 15 pictures a second, the FPU part (branch `fps15-fpu`, 2026-12-16)

Order (user, 2026-12-16): get 15 pictures/s on Jet Set Radio with the 100 MHz CPU; this branch is the FPU's part. Start: `fps100-ta` 7db87887 (lean CPU PREF + DIV4, TA levers behind macros, GPU 4fd5017c).
Everything is measured in the RTL simulation of the whole console (tb_snap, JSR snapshots 5 / 9 / 13, 22 M clocks, `NO_AUDIO`, the kept TA set, CPU `FPUSHARE FPUOV PREF DIV4`) unless it says derived.
The figure of merit is the CPU + TA span of a picture (LISTINIT to the last list end: `tools/fps15_span.py`); a picture takes 4 V-blanks (15 / s) below about 6.5 M clocks, 5 below 8.2 M, 6 below 9.9 M.

## FPU

### 0. A bug found on the way (fixed, f43adba4)

`e_n.fsf` / `e_n.fsm` of `sh4_core` were loaded from the issue register every clock, also when the instruction there did not issue: a FLOAT or FTRC waiting behind a running FIPR / FTRV
switched the FMA unit's `in_fl` / `in_ft` / `in_op` and corrupted the vector operation (reported by the fps15-bounds agent). Fix: `iss &` in both (as `e_n.fxq`). Directed test `tests/asm/fpvecfl1.S`
(fails without the fix, exit 1, passes with it) and a FLOAT / FTRC / FADD right behind the vector operation in the `v` mix of `tools/gen_fp.py`.

### 1. The what-if FPU (`sim/soc/sh4_fpu_wi.sv`, macro `WI_FPU`, simulation only)

A table-driven timing model with the interface of `sh4_fpu`: every FP micro-op is computed at its issue cycle from the register values by host arithmetic (DPI, `sim/soc/fpwi.cpp`: FSCA as the RTL's
own algorithm, FCMP / FTRC by value, flush to zero) and its results land in the FPR file after the latency of its class; a younger micro-op issues when the registers it reads / writes have no landing
ahead. Parameters are plusargs (`+wi_fma=9 +wi_q=3 +wi_cmp=2 +wi_ipr=23 +wi_trv=23 +wi_trvg=1 +wi_div=16 +wi_sqrt=15 +wi_misc=12`, structural: `+wi_divocc= +wi_ipr_occ= +wi_trv_occ= +wi_wp1=`,
exclusive: `+wi_xipr= +wi_xtrv= +wi_xdiv= +wi_xfpul= +wi_xmisc= +wi_xpr= +wi_ovpass=`, forwarding `+wi_fwd=`), the defaults are the current FPU. Build: `make snap SB=build_wi SNAPDEF="+define+WI_FPU ..."
SNAPXTRA="../../sim/soc/sh4_fpu_wi.sv fpwi.cpp"`; run: `tools/fps15_run.sh <tag> "<plusargs>" "5 9 13"`.

Validation of the model (it must not change what the game does):
* `tools/diff_fp.sh` real FPU against the model: mixes `q` (quick operations between arithmetic) 150 seeds identical, `p` (PR = 1, FR) identical but the payload of double NaNs; `v` (FIPR / FTRV) differs in the last bits of cancelling sums (the real chain truncates the partial sums).
* `WI_SHADOW`: the model beside the real FPU on the real issue stream; every write of the real FPU into an FPR, FPUL, T, the FPSCR mode bits and the store data of every FP store are compared: 0 differences in 12 M clocks of snapshot 5
  (after FSCA was taken from the RTL's algorithm: the game's atan2 searches an angle with FSCA / FCMP/EQ and needs the exact bits).
* `WI_CHECK2`: a second, ideal instance (latency 2 for everything) on the same issue stream compares every landing of the table-driven model (a hazard the model misses would be a stale read): 0 differences after the entry age was fixed.
* Calibration: the model with the current FPU's table reproduces the real build: span snap 5 / 9 / 13 **8.42 / 8.82 / 7.58 M** against the real 8.51 / 8.92 / 7.66 M (-1.0 %), the same DMA sizes and instruction counts (3,378,824 against 3,378,821 retired at the first list end), tails 0.61 / 0.79 / 0.43 M as the real.
