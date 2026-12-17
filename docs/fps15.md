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

### 2. The figure of merit: the build phase's CPI, not the span (a trap found on the way)

JSR's content depends on the timing: when a configuration moves a picture by a whole V-blank (6 -> 5), the next picture is a different, smaller scene (DMA of the opaque list 287 KB against 317 KB, 61 K TA beats against 68 K). The CPU + TA span of such a run is not comparable
with the base's. The first spans of this branch (forwarding "-0.6 .. -0.9 M") were wrong for that reason (corrected to the main agent the same day). **The figure of merit is the CPI of the build phase** (LISTINIT to the first list end, clocks / retired
instructions: `tools/fps15_cpi.py`, mean over snapshots 5 / 9 / 13, relative to the real build: 2.381 / 2.345 / 2.414); the span for the base's content is then (base build x CPI ratio) + the tail (0.60 / 0.79 / 0.43 M).
The CPI of the real forwarding build (-3.0 %) and of the model with forwarding (-3.1 %) agree.

### 3. What-if table (calibrated model; CPI of the build phase relative to the real build; span = estimate for the base's content; 22 M clocks, snapshots 5 / 9 / 13)

| configuration | CPI | span snap 5 / 9 / 13 (M clocks) | tag |
|---|---|---|---|
| real build (fps100-ta kept set) | 1.000 | 8.51 / 8.92 / 7.66 | |
| what-if, the current FPU's table | 0.991 | 8.44 / 8.85 / 7.59 | b0 |
| **real RTL: `FPU_FWD` (built)** | **0.970** | 8.27 / 8.67 / 7.45 | fwdr |
| what-if: forwarding of quick + FMA-unit + load results | 0.969 | 8.21 / 8.80 / 7.36 | b11 |
| ... of quick results only / of loads only | 0.985 / 0.978 | | fq / fl |
| FP store reads its data in E (one clock after the issue) | 0.972 | 8.29 / 8.68 / 7.47 | bs1 |
| forwarding + store data in E | 0.960 | 8.14 / 8.73 / 7.30 | bs11 |
| FMA 9 -> 7 (no forwarding) | 0.959 | 8.18 / 8.61 / 7.35 | r_fma7 |
| FMA 9 -> 5 | 0.925 | 7.91 / 8.31 / 7.11 | fma5 |
| FLOAT / FTRC 9 -> 5 (FPUSHARE off: `sh4_fpu_misc` back) | 0.981 | 8.36 / 8.78 / 7.51 | r_flt5 |
| FMUL 6, FADD / FSUB 8 (fast paths in the FMA unit) | 0.967 | 8.25 / 8.65 / 7.42 | mul6add8 |
| FIPR / FTRV not exclusive, serial on the FMA unit (23 / 26 clocks, FMA slots 13 / 16) | 0.974 | 8.29 / 8.73 / 7.46 | r_nxS |
| FIPR / FTRV not exclusive, dot unit (12 / 15 clocks) | 0.945 | 8.06 / 8.51 / 7.24 | r_nxD |
| FDIV / FPUL transfers do not wait for an idle FPU (alone) | 0.997 | | xd / xf |
| forwarding + store in E + FMA 7 (the unit started from the register read) | 0.942 | 7.99 / 8.59 / 7.17 | c2 |
| c2 + FIPR / FTRV serial, not exclusive | 0.922 | 7.84 / 8.41 / 7.04 | c3 |
| c3 + FDIV / FPUL transfers do not drain | 0.915 | 7.78 / 8.37 / 6.96 | r_c6 |
| c3 + FMUL fast path (5) | 0.914 | 7.78 / 8.35 / 6.97 | c5 |
| c2 + FIPR / FTRV on the dot unit, not exclusive | 0.890 | 7.58 / 8.14 / 6.81 | c4 |
| the real SH-4's latency table (FADD / FMUL 3, FIPR 5, FTRV 7, FDIV 12, FLOAT / FTRC 3, quick 2; FP loads stay at 4: the core's) | 0.812 | 7.01 / 7.43 / 6.29 | r_real |
| ideal: every FP operation 2 clocks, nothing exclusive, no port limit | 0.801 | 6.93 / 7.36 / 6.17 | r_ideal |
| ideal + forwarding (1 clock; FP loads 3) | 0.789 | 6.89 / 7.31 / 6.00 | r_idealF |

(`wi_*` arguments of every row: `tools/fps15_run.sh <tag> "<args>"`; the table's arguments are in section 7.) The 2x slower table of the order was not run: the table shows the slope (FMA 9 -> 7 -> 5: -4.1 / -7.5 %).

**What the ideal FPU is worth: 20 % of the build CPI** (21 % with forwarding): span 6.9 / 7.3 / 6.0 M. It does not reach 6.5 M on snapshots 5 and 9 on its own (they need CPI ratios of 0.75 and 0.70).
What a buildable FPU is worth (100 MHz, Cyclone V C8, no hard floating point): forwarding 3.0 %, + store data in E 1 %, + FMA 7 1.7 %, + FIPR / FTRV overlapped 2 % (serial) or 5 % (dot unit), + FDIV / FPUL drains 0.7 %: **8 to 11 %**.
The remaining 9 - 13 % of the way to 6.5 M must come from the rest of the pipeline (instruction buffer empty 14 %, replays 8 %, load use).

### 4. The anatomy of the FP stalls (model, `WISTALL` counters; clocks in which the issue register holds an FP micro-op that cannot issue, 3 snapshots x 20 M clocks)

| | base | c3 | ideal |
|---|---|---|---|
| FP stall clocks | 13.4 M (22 %) | 4.6 M | 2.95 M |
| RAW / WAW on a register | 8.4 M | 3.2 M | 2.9 M |
| ... producer FADD / FSUB / FMUL | 3.95 M | 1.28 M | 0.26 M |
| ... FP load | 1.57 M | 0.29 M | 2.09 M (4 clocks: the core's) |
| ... FMAC / FLOAT / FTRC | 0.97 / 0.86 M | 0.28 / 0.29 M | |
| ... consumer FP store | 2.75 M | 0.78 M | 1.43 M |
| exclusive FIPR / FTRV / FSCA in flight | 3.7 M | 0.06 M | 0 |
| drain (FDIV / FPUL / FPSCR wait for an idle FPU) | 0.45 M | 0.67 M | 0 |
| FPUL pending, write port | 0.47 / 0.26 M | 0.21 / 0.14 M | |

A removed FP stall clock gives back only about 0.4 clocks of CPI (the next stall, a load use or a replay, takes its place): base 22 % FP stall clocks -> ideal 5 %, CPI -20 %.

### 5. Result forwarding (`FPU_FWD`, built; default off)

`sh4_fpu.sv`: the issue stage's four reads (`q[i]`) take the write data in the cycle a load / quick / pipelined result lands (`fwd_v / fwd_i / fwd_d`: the first three branches of the write port's mux, registered state only) and the scoreboard does not
count that register as pending in that cycle (`pend_h = pend & ~fwd_oh`, the decoder shared with `p_hold`). Every dependent link of an FP chain is one clock shorter: FADD / FMUL / FMAC chain 9 -> 8, FP load -> use 4 -> 3, quick (FMOV FLDI FNEG) -> use 3 -> 2
(`tools/bench_fp.sh`: fadd 9 -> 8, fmovld 9 -> 8, float_ftrc 18 -> 17; the loops of `tests/bench_fp` + 8 more kernels of `/tmp`: fmul -> store 13 -> 12, load -> fmul 9 -> 8, FMUL -> FCMP 15 -> 14).
Exclusive results (FIPR, FTRV, FDIV, FSCA) and FPUL are not forwarded (the sequencer's reads and the exclusive release stay as they were).
* **Exactness**: 400 random FP programs (mixes `q`, `p`, `v` and the plain one: 100 seeds each) identical to the build without the macro, byte for byte (`tools/diff_fp.sh`), the FP directed tests and `tests/asm` as before, `tools/regress.sh quick` with `FIPR_SER=1` PASS (with the `fsf / fsm` fix of section 0).
* **Gain** (JSR, real RTL, snapshots 5 / 9 / 13, 22 M clocks): build CPI 2.381 / 2.345 / 2.414 -> 2.310 / 2.272 / 2.344 (-3.0 %); span of the 2nd picture 8.51 / 8.92 / 7.66 -> 8.31 / 8.65 / 7.47 M (-0.20 / -0.27 / -0.19); the vertex loop `0x8c235026` as a program on the core alone (`/tmp`, the 26 words
  of the loop, ideal memory): 104.5 -> 102.5 clocks a vertex (the measured median of the console's run: 104).

### 6. The vertex-transform loop (`0x8c235026..0x8c235079`, 31 instructions a vertex)

The 26 words of the loop as a program on the core alone (ideal memory; `FIPR_SER = 1`, the lean CPU; the console's measured median is 104 clocks a vertex):

| FPU | clocks a vertex |
|---|---|
| real FPU | 104.5 |
| real FPU + `FPU_FWD` | 102.5 |
| what-if: the current table | 101.5 |
| + forwarding / + store data in E / + FMA 7 | 99.5 / 98.5 / 98.0 |
| + FIPR / FTRV serial, not exclusive | 85.0 |
| + FIPR / FTRV on a dot unit (12 / 15), not exclusive | 65.0 |
| the real SH-4's table | 54.5 |

The chain is `ftrv` (26) -> `fdiv` -> `fmac`: only a dot unit that does not hold the FPU brings the loop to 60 - 70 clocks (the vertex loop is 5.4 K iterations = 0.56 M clocks of a picture: 6.6 %, so 30 clocks a vertex are 0.16 M of the span, 2 %).

### 7. Arguments of the table's rows (`tools/fps15_run.sh <tag> "<args>"`, build `build_wi8`)

`b0` none; `b11` `+wi_fwdm=11`; `bs1` `+wi_stk=1`; `bs11` both; `r_fma7` `+wi_fma=7 +wi_flt=7 +wi_mul=7 +wi_add=7`; `r_flt5` `+wi_flt=5`; `r_nxS` `+wi_xipr=0 +wi_xtrv=0 +wi_ipr_occ=13 +wi_trv_occ=16`;
`r_nxD` `+wi_xipr=0 +wi_xtrv=0 +wi_ipr=12 +wi_trv=15 +wi_ipr_occ=1 +wi_trv_occ=4`; `c2` = `+wi_fwdm=11 +wi_stk=1 +wi_fma=8 +wi_flt=8 +wi_mul=8 +wi_add=8` (8 + forwarding = 7); `c3` = `c2` + `r_nxS`'s;
`c4` = `c2` + `r_nxD`'s; `r_c6` = `c3` + `+wi_xdiv=0 +wi_xfpul=0`; `c5` = `c3` with `+wi_mul=6`; `r_real` = `+wi_fma=3 +wi_flt=3 +wi_mul=3 +wi_add=3 +wi_q=2 +wi_ipr=5 +wi_trv=7 +wi_div=12 +wi_sqrt=11 +wi_srra=12 +wi_misc=5 +wi_cmp=2 +wi_divocc=10 +wi_wp1=0 +wi_xipr=0
+wi_xtrv=0 +wi_xdiv=0 +wi_xfpul=0 +wi_xmisc=0 +wi_xpr=0 +wi_ipr_occ=1 +wi_trv_occ=4`; `r_ideal` all of them 2 (`+wi_divocc=1 +wi_ipr_occ=1 +wi_trv_occ=1`), `r_idealF` the same with `+wi_fwd=1`.

### 8. What 15 pictures a second asks of the FPU (measured bounds, and what each step costs)

A picture needs 4 V-blanks: span < 6.5 M clocks. With the base's build (7.91 / 8.13 / 7.23 M on snapshots 5 / 9 / 13) and tail (0.60 / 0.79 / 0.43 M) the build's CPI must fall by **25 % / 30 % / 16 %** (the tail unchanged; the TA's levers of fps100-ta are in the base).
The FPU's share, measured:

| step | CPI | cost | verdict |
|---|---|---|---|
| `FPU_FWD` (built) | -3.0 % | +83 .. +118 ALM at map level (the CPU netlist 5,775 -> 5,858 .. 5,893), 0 DSP, 0 M10K | built, bit-identical; closure: see 9 |
| FP store reads its data in E (a 5th read port, the landing predicted two clocks ahead for stores) | -1.0 % more | about +100 ALM, a path in the issue decision | not built (1 % for the most critical path of the core) |
| FMA 9 -> 7 (start the unit from the register read: R1's unpack on `qb`, the valid bit gated by the issue) | -1.7 % more (c2 - bs11) | 0 ALM | not built: the FMA's R5 / R6 (`ss4 -> lz6`) already fails by -0.29 / -0.50 ns in the fits, and the issue stage's late `iss` would feed the first stage |
| FIPR / FTRV not exclusive on the serial FMA (dedicated sequencer read ports, a calendar of the FMA's input slots and of the 4 result writes, a WAR guard) | -1.9 % more (c3 - c2) | about +150 ALM, a rework of `S_VEC` | not built |
| FIPR / FTRV on the dot unit (`FIPR_SER = 0` + not exclusive) | -3.2 % more than c3 (c4 - c2 = -5.2 %) | +1,100 ALM (fits of 18,157 .. 18,214: 0 / 4 closed), 4 DSP | not affordable with the sound |
| FMUL / FADD fast paths (5 / 7 stages) | -0.9 % | +150 ALM, output arbitration | not built |
| FLOAT / FTRC on `sh4_fpu_misc` (FPUSHARE off) | -1.0 % (real RTL with `FPU_FWD`: CPI 0.962 against 0.970 = -0.8 %, span 8.21 / 8.58 / 7.42 M) | +185 .. 359 ALUT | a macro choice; not fitted |
| FDIV / FPUL transfers do not wait for an idle FPU | -0.7 % | small | not built |
| everything above except the dot unit | about -8.5 % (c5: 0.914) | +500 ALM | |
| **ideal FPU** (every operation 2 clocks, nothing exclusive) | **-20 %** | impossible at 100 MHz on this device | the bound |

So an FPU alone cannot reach 15 / s: its ideal is -20 % (span 6.9 / 7.3 / 6.0 M), a buildable one -3 % (built) to -11 %. The other 14 .. 22 % (snapshots 5 and 9) have to come from the rest of the pipeline (the issue slots lost to the empty instruction buffer 14 %, replays 8 %, load use),
or from a CPU that issues past an FP stall (dual issue / a small window: the FP stalls are overlapped by what is behind them), which is the other agent's part: **15 pictures a second needs the FPU's -8 .. -11 % AND about -15 % from the rest**.

### 9. Closure of `FPU_FWD` (whole SoC, `NO_AUDIO`, the kept TA set, the CPU as a netlist of `tools/cpu_vqm.sh`, 100 MHz; `tools/fps15fpu.env`, `tools/gpusoc_sweep.sh` with `KEEP_PATHS=1`)

| variant | map-level ALM of the CPU netlist | seeds | closed | worst setup of the others |
|---|---|---|---|---|
| base (no `FPU_FWD`, same flow, same day) | 5,775 | 15401 - 15404 | **1 of 4** (15402: +0.011, 16,857 ALM) | -0.63, -0.41, -0.66 |
| v1: the write port's decode in the issue decision | 5,751 | 15001 - 15002 | 0 of 2 | -2.4, -1.2 (the decode in `hz`) |
| v2: the landing predicted a clock ahead as a registered one-hot / number | 5,893 | 15101 - 15104 | 0 of 4 | -0.33, -0.55, -0.05, -0.04 (`pend -> qc / fpc`) |
| v3 / v4: a second scoreboard vector `pend_h` (v4: the prediction without `kill`) | 5,858 / 5,895 | 15201 - 15204, 15301 - 15304 | 0 of 8 | -0.08 .. -0.74 (`pend_h -> dstep / fpc`, `m.v -> pend_h`) |
| **v5: `pend` itself drops the register that lands in the next clock a clock early** (`p_hold & ~fn_oh`; `hz` reads `pend` as before) | **5,851 (+76)** | 15501 - 15504 | **2 of 4** (15502: setup +0.108 / +0.156, hold +0.023, 17,099 ALM; 15504: hold +0.024, 17,107) | -0.136 (`ram_block -> st.S_RD`, not an FPU path), -0.174 |

The failing paths of every variant are the base's own blocks (GPU `sfr`, the core's `w_p1 -> m_p0`, `m.v -> dstep`, the FMA's `ss4 -> lz6`); the FPU paths that `FPU_FWD` touched (`pend -> iss`) are out of the worst list in v5.
Whole-SoC ALM 17,085 .. 17,107 (v5) against 16,857 .. 16,898 (base): +200 ALM in the fit, 0 DSP, 0 M10K. Closing seeds' output files: `/tmp/pocket-dreamcast/fps15fpu_keep/fwd5_s15502`, `fwd5_s15504` (nothing on the SD, no kit made).
