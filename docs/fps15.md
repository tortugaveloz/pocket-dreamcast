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

# fps15: Jet Set Radio at 15 pictures a second, the bounds and the integer / front-end side (branch `fps15-bounds`, 2026-12-16)

Order (the user, 2026-12-16): 15 pictures a second on the JSR attract with the 100 MHz CPU. A picture takes 4 V-blanks of 16.68 ms (66.7 ms) when the **span** (LISTINIT to the last list end,
CPU build + TA tail) is below about **6.5 M clocks** (5 V-blanks: 8.2 M, 6: 9.9 M). Start: lean CPU + TA levers (`fps100-ta` 7db87887), spans of the three snapshots 5 / 9 / 13
(the pictures after the snapshot's own: 8.20 .. 8.92 / 8.53 / 7.54 .. 7.67 M clocks). This file: **section 1 the bounds** (this agent), **section 2 the integer / front-end side** (this agent), section 3 the FPU
(the agent of `fps15-fpu`: see that branch's docs). Everything is **measured** (whole-console RTL simulation, `tools/jsr_bench.sh`) or **model** (per-clock trace of the RTL, `tools/f15_model.py`).

## 0. Tools made for this (all macros default off, the shipping netlist unchanged)

| tool | what |
|---|---|
| `tb_snap +ctrace=<f> +ctfrom= +ctto=` | one 16-byte record per clock: pc in the issue register, pc committed in MEM, the issue stage's state (issue, ib0 valid, replay, FP serialisation, x_busy, SR block, FP / load-use / store-path / control-register / MAC hazards, delay slot, redirect pending, queue state, I-cache busy, retire, commit, TA stall ...) |
| `tools/f15_span.py <log>...` | per picture: CPU + TA span, build (LISTINIT to the first list end), V-blanks |
| `tools/f15_model.py <log> <ctrace> <snapdir> <picture>` | the what-if model (section 1.2): reasons of every stall clock, removal of any set of them, dual-issue pairing by the SH-4's rules on the issue slots |
| `sim/decode/tb_dump2.sv` | the RTL decoder's view of all 65536 opcodes (group, registers read / written, FP fields) for the pairing model |
| `WI_FPUFAST` (`sh4_core`, `sh4_fpu`, `tb_core`, `tb_snap`: `+gotick= +fticks=`) | **the ideal FPU, in the RTL**: the real FPU on a clock that the testbench ticks N times per core clock (the first tick with the core's edge), every latency inside the FPU is then below one core clock; one-shot inputs gated to one tick, the FPR write of a load at the last tick, FCMP's T held to the core's edge. Verified bit for bit: `tools/diff_fp.sh` (mixes v p q f, 100 seeds) and `tools/run_fp.sh` against qemu |
| `WI_DIW=n` / `WI_ICSB=n`, `WI_ICW=n`, `WI_ICH` | the operand cache of 2^(n+5) bytes (direct mapped) / the instruction cache of 2^(n+5) bytes, `WI_ICW` ways, hashed index with `WI_ICH` |
| `WI_BIGD` / `WI_BIGI` / `WI_TAFREE` | the existing what-ifs of fps100 (512 KiB caches, the video memory free for the TA) |

## 1. The bounds

### 1.1 What is measured, what is a model

* **RTL what-ifs** (the whole console on the snapshots 5 / 9 / 13, 22 M clocks, lean + TA levers + `NO_AUDIO`; the table lists the 2nd picture of each run: LISTINIT at 10.16 / 10.16 / 8.50 M clocks;
  chaos of the memory traffic makes single numbers +- 0.1 M): the existing `WI_BIGD` / `WI_BIGI` / `WI_TAFREE`, and new: `WI_FPUFAST` (the ideal FPU), `WI_TAFAST` (the ideal TA), `WI_DIW` / `WI_ICSB` (cache sizes).
* **The ideal FPU in the RTL** (`WI_FPUFAST`, `+gotick=0`, `sh4_fpu.sv` / `sh4_core.sv` / `tb_snap.cpp`): the real `sh4_fpu` on `fclk`, which the testbench ticks, between two core clocks, until the FPU has nothing left to do
  (`qsc`); the first tick coincides with the core's edge, the one-shot inputs (`go`, the issue pulse) reach it in that tick, the loads' / FPUL / FPSCR writes of the MEM stage in a tick of their own once it has settled, FCMP's T is held
  from the FPU's tick to the core's edge. Every latency inside the FPU (FMA 9, FDIV 16, FTRV 26, FSRRA 60 ...) is therefore less than one core clock; what is left is the interface of the core: an FP op issues, is in E the next
  clock, executes at the end of E, so a **dependent FP op issues 3 clocks after its producer** (the real SH-4 has 3-4). Exact: `tools/diff_fp.sh` (mixes `v p q f`, 100 seeds, identical to the normal build), `tools/run_fp.sh` against qemu.
  `+gotick=1` (the one-shot go in the E clock itself: a dependent op 1 clock later) is faster still but changes the order of an older load's write and a younger FRCHG in the same clock: 1 of 100 random programs differ and JSR's list-insertion loop
  never ends: **not used**, the model (below) stands for the zero-latency FPU.
* **The model** (`tools/f15_model.py` on `+ctrace`): every clock of the build phase is an issue slot or a stall clock with its reasons; a what-if removes the reasons of its class and the clocks that no reason holds any more disappear.
  Validated: `WI_BIGI` measured -0.29 / -0.28 / -0.26 M, the model's "no I-fill bubbles" -0.32; `WI_BIGD` measured -0.57 / -0.54 / -0.53, the model's "no replays" -0.75 (it also removes the store-queue conflicts and the cold misses, which a
  bigger cache does not): the model is an upper bound of the gain of a reason, to within 20 - 30 %. Dual issue: the SH-4's pairing rules (groups MT EX BR LS FE CO, no register / T dependency inside a pair, FIPR / FTRV / sequences alone) on adjacent useful issue slots
  with no stall clock between them (a pair issues in one clock); `any` = any two non-CO instructions.

### 1.2 What the build phase (LISTINIT to the first list end) is made of, per picture (clocks; model)

| picture | build | tail | issue slots (useful / wasted) | FP stalls | replay | I-fill bubbles | other front-end bubbles | load-use | store path etc. |
|---|---|---|---|---|---|---|---|---|---|
| snap 5, 2nd | 7.91 M | 0.61 | 3.65 M (3.52 / 0.13) | 2.19 | 0.68 | 0.33 | 0.73 | 0.16 | 0.20 |
| snap 5, 3rd | 7.59 | 0.60 | 3.51 (3.38 / 0.13) | 2.05 | 0.67 | 0.32 | 0.72 | 0.16 | 0.19 |
| snap 9, 2nd | 8.13 | 0.79 | 3.79 (3.66 / 0.12) | 2.30 | 0.67 | 0.32 | 0.72 | 0.15 | 0.21 |
| snap 9, 3rd | 7.74 | 0.79 | 3.62 (3.50 / 0.12) | 2.11 | 0.66 | 0.31 | 0.72 | 0.15 | 0.20 |
| snap 13, 2nd | 7.23 | 0.43 | 3.31 (3.18 / 0.13) | 1.98 | 0.64 | 0.31 | 0.69 | 0.15 | 0.18 |
| snap 13, 3rd | 7.10 | 0.44 | 3.25 (3.13 / 0.12) | 1.92 | 0.64 | 0.30 | 0.68 | 0.15 | 0.17 |

The useful issue slots alone are 3.1 - 3.7 M clocks: a single-issue CPU with **no** stall at all would take 3.1 - 3.7 M; the build must fit in 5.7 - 6.1 M clocks (6.5 M minus the tail) to give 15 pictures a second, so the stalls may cost 2.3 - 2.8 M
of the 3.9 - 4.6 M they cost now (a 40 - 50 % cut), or the issue slots must shrink (dual issue).

### 1.3 The RTL what-ifs, measured (span in M clocks of the 2nd picture of snapshots 5 / 9 / 13, V-blanks, pictures/s of these three pictures)

| configuration | span 5 / 9 / 13 | V-blanks | pictures/s |
|---|---|---|---|
| base: lean (PREF DIV4 FPUSHARE FPUOV) + TA levers, `NO_AUDIO` | 8.52 / 8.92 / 7.67 | 6 / 6 / 5 | 10.59 (the console's 11.15 is over 8 pictures) |
| `FSCHG_SPEC` (the decode does not wait for FSCHG; `rtl/sh4_core.sv`) | 8.49 / 8.90 / 7.64 | 6 / 6 / 5 | 10.59 |
| `IC_EF` (the instruction cache asks for the missing 8 bytes first and answers from the first beat; `rtl/sh4_mem.sv`) | 8.48 / 8.89 / 7.63 | 6 / 6 / 5 | 10.59 |
| `WI_TAFREE` (the video memory free for the TA) | 8.37 / 8.76 / 7.57 | 6 / 6 / 5 | 10.59 |
| **64 KiB operand cache (`WI_DIW=11`, an index bit: 0 ALM, +30 M10K: fits without the sound (267 -> 297 of 308), **not with it** (the ship build is 282))** | 8.31 / 8.72 / 7.47 | 6 / 6 / 5 | 10.59 |
| 128 KiB operand cache (`WI_DIW=12`; **not buildable**: the device has 308 M10K, this build uses 267, with the sound about 280) | 8.16 / 8.60 / 7.34 | 5 / 6 / 5 | 11.25 |
| 128 KiB instruction cache, direct mapped, not hashed (`WI_ICSB=12`) | 8.34 / 8.76 / 7.49 | 6 / 6 / 5 | 10.59 |
| 512 KiB instruction cache (`WI_BIGI`) | 8.23 / 8.64 / 7.40 | 6 / 6 / 5 | 10.59 |
| 512 KiB operand cache (`WI_BIGD`) | 7.94 / 8.37 / 7.13 | 5 / 6 / 5 | 11.25 |
| **ideal FPU** (`WI_FPUFAST`, dependent FP ops 3 clocks apart) | **6.81 / 7.02 / 6.15** | 5 / 5 / **4** | 12.86 |
| ideal FPU + 512 KiB caches | 5.95 / 6.21 / 5.30 | 4 / 4 / 4 | **15.00** |
| ideal FPU + 512 KiB caches + TA's video memory free | 5.81 / 6.05 / 5.21 | 4 / 4 / 4 | 15.00 |

(`FSCHG_SPEC` does not combine with `WI_FPUFAST`: the decode's SZ prediction assumes the FPU toggles SZ at the end of the clock FSCHG is in MEM; with the fast ticks it has toggled already: a run of that mix hangs; the sum of the separate gains stands: ideal FPU + 64 KiB D cache + `IC_EF` = 6.81 - 0.21 - 0.04 = 6.56 / 6.77 / 5.90 by arithmetic.)

The ideal FPU alone leaves snapshots 5 and 9 at 5 V-blanks (12 a second, 0.3 and 0.5 M clocks short of 6.5) and puts snapshot 13 at 4 V-blanks (6.15, 15 a second). The three of them reach 15 only when the caches are
ideal as well (not buildable) or when the same 0.3 - 0.5 M clocks are found elsewhere. `IC_EF` and `FSCHG_SPEC` are real but small (-0.04 and -0.03 M, the same in all three snapshots): they were not fitted.

### 1.4 The model: every combination (span in M clocks, the six pictures: snapshot 5 2nd / 3rd, 9 2nd / 3rd, 13 2nd / 3rd; pictures/s of the six)

| what-if (model) | single issue | pictures/s | + dual issue (SH-4's pairing rules) | pictures/s |
|---|---|---|---|---|
| base (as measured) | 8.52 8.20 8.92 8.53 7.67 7.54 | 10.59 | 7.76 7.48 8.13 7.79 6.99 6.87 | 12.00 |
| ideal FPU (no FP stalls: zero latency) | 6.45 6.26 6.75 6.54 5.79 5.72 | 13.85 | 5.65 5.50 5.91 5.75 5.07 5.02 | 15.00 |
| ideal operand cache (no replays, no wasted slots of them) | 7.76 7.45 8.17 7.80 6.95 6.82 | 12.00 | 7.00 6.73 7.38 7.06 6.27 6.16 | 12.86 |
| no front-end bubbles (I fills, taken transfers, redirects, SR writers) | 7.37 7.07 7.79 7.42 6.59 6.48 | 12.41 | 6.51 6.25 6.89 6.57 5.81 5.72 | 13.33 |
| no I-fill bubbles only | 8.19 7.88 8.60 8.22 7.36 7.24 | 11.25 | 7.44 7.16 7.81 7.48 6.68 6.57 | 12.00 |
| no load-use stalls | 8.38 8.06 8.78 8.40 7.53 7.41 | 10.91 | 7.62 7.34 7.99 7.65 6.85 6.74 | 12.00 |
| no store-path / control-register / MAC hazards | 8.41 8.09 8.81 8.42 7.56 7.44 | 10.91 | 7.65 7.37 8.01 7.67 6.88 6.77 | 12.00 |
| **ideal FPU + no front-end bubbles** | 5.30 5.13 5.62 5.42 4.72 4.65 | **15.00** | 4.39 4.27 4.67 4.53 3.90 3.86 | 15.00 |
| ideal FPU + ideal operand cache | 5.68 5.50 5.99 5.80 5.07 4.99 | 15.00 | 4.88 4.75 5.15 5.01 4.35 4.29 | 15.00 |
| all stalls removed (the issue slots alone: 3.1 - 3.7 M) | 4.13 3.98 4.46 4.29 3.63 3.57 | 15.00 | 3.20 3.10 3.49 3.37 2.79 2.75 | 15.00 |

* Dual issue **alone** (the SH-4's rules, with today's stalls): -0.66 .. -0.80 M, **12.00 pictures/s** (+1.4). Only 45 % of the pairs have no FP instruction in them (323 K of 715 K pairs in snapshot 5's 3rd picture: -0.32 M); the pairs are
  LS + EX 204 K, EX + LS 95 K, FE + LS 81 K, LS + FE 69 K, LS + MT 57 K, BR + LS 30 K, FE + EX 29 K ...; 1.05 M of the 2.5 M adjacent slots fail on the groups (LS + LS, FE + FE: the vertex loops are strings of loads and stores), 0.21 M on a register dependency.
* **What this core could pair** (a fused micro-op: one ALU part + one AGU part, as `mov.l @r4+,r5` already is): an ALU / MT instruction with a plain integer load or store, no pointer update, no FP register: about 230 K pairs, **-0.23 M (3 %)**; it needs
  a second decoder, a fourth register-file read port with its bypass, a second operand set in EX and a second set of issue hazards: **estimated +900 .. 1,100 ALM**; the full SH-4 pairing (FP loads and stores with an FE op, post-increment loads with the pointer update on a unit of their own) is
  about -0.7 M and **+2,000 .. 3,000 ALM** (docs/profile-jsr.md C4) and needs the FPU's issue interface to take two operations a clock.

### 1.5 What is required for 15 a second (all six pictures at 4 V-blanks; model, additive)

Pictures a second (mean of the six pictures) as a function of the share of the FP stalls that disappear (rows) and the other clocks taken out of the build (columns; the build's other stall classes, dual issue, the tail ...), in M clocks:

| FP stalls removed \ other clocks removed | 0 | 0.2 | 0.4 | 0.6 | 0.8 | 1.0 | 1.4 |
|---|---|---|---|---|---|---|---|
| 0 % | 10.59 | 10.91 | 11.61 | 11.61 | 12.00 | 12.00 | 12.86 |
| 30 % | 11.61 | 12.00 | 12.00 | 12.86 | 12.86 | 12.86 | 14.40 |
| 50 % | 12.00 | 12.86 | 12.86 | 12.86 | 13.33 | 14.40 | 15.00 |
| 60 % | 12.86 | 12.86 | 12.86 | 13.33 | 14.40 | 14.40 | 15.00 |
| 70 % | 12.86 | 12.86 | 13.33 | 14.40 | 14.40 | 15.00 | 15.00 |
| 80 % | 12.86 | 13.33 | 14.40 | 15.00 | 15.00 | 15.00 | 15.00 |
| 90 % | 13.33 | 14.40 | 15.00 | 15.00 | 15.00 | 15.00 | 15.00 |
| 100 % | 14.40 | 15.00 | 15.00 | 15.00 | 15.00 | 15.00 | 15.00 |

All six pictures at 4 V-blanks need (FP stalls removed -> other clocks): 100 % -> 0.15 M, 90 % -> 0.40, 80 % -> 0.60, 70 % -> 0.85, 60 % -> 1.05, 50 % -> 1.30 M clocks.
The 100 % row is the model's zero-latency FPU; the RTL ideal FPU (3 clocks between dependent operations) leaves 0.3 .. 0.5 M of the FP stalls behind (6.81 / 7.02 against the model's 6.45 / 6.75), so it stands for **77 %** (the issue stage's FP stall clocks of snapshot 9's picture: 2.18 M in the base, 0.50 M with it; the rest is the 3-clock interface and the loads' latency).
**The picture of the answer: 15 a second needs the FPU to remove 70 - 90 % of the FP stalls (2.0 - 2.3 M clocks a picture, 25 - 28 % of the build) *and* 0.4 - 0.85 M clocks from everything else together.**

## 2. The integer / front-end side: what exists, what each lever is worth, what it costs

Where the non-FP clocks of a build go (snapshot 5, 3rd picture, 7.59 M clocks, 3.38 M useful instructions; model): replay (operand-cache misses) 0.67 M + 0.11 M wasted slots, instruction-buffer-empty 1.05 M of which I fills 0.32,
taken control transfers about 0.5 M (219 K transfers: BT / BF 86 K at 1.7 clocks, BT/S / BF/S 54 K at 1.8, JSR / JMP 24 K at 5.2 (with the I fills of the targets), RTS 26 K at 2.8, BRA / BSR 25 K at 2.2) and the rest in short bubbles
(FSCHG's decode wait 140 K); load-use 0.16 M; store path 0.2 M (`dw_full`: the write queue, not the TA: the TA stalls the CPU 4.8 K clocks in a build); delay slots 0.06 M. A loop of five instructions with a taken BF takes 6 clocks
(one bubble) without caches and 7 with the instruction cache's two-clock hit cadence.
An operand-cache fill is 29.5 clocks (accept to last beat: 16 READ commands of the 16-bit SDRAM, 7.9 clocks of read latency, 1 each of hand-over, busy, PRE / ACT, timers, the sound lane): the physical limit of the bus; the early fill already restarts at the
missing beat.

| lever | bound (model, M clocks a picture) | measured / estimated | area | state |
|---|---|---|---|---|
| bigger operand cache | 64 KiB -0.21 / -0.20 / -0.20, 128 KiB -0.33, 512 KiB -0.57 (measured) | `WI_DIW=11` | **M10K: 308 in the device, 267 used without the sound, 282 with it (ship build)**: 64 KiB is +30 blocks | 64 KiB fits only without the sound; nothing larger |
| bigger / better instruction cache | 512 KiB -0.28 (measured), I-fill bubbles 0.32 | `IC_EF` (the first beat answers the fetch; the rest of the line fills behind it) -0.04 in all three snapshots; a hit under the fill would need per-beat valid bits | +30 ALM | `IC_EF` built (`rtl/sh4_mem.sv`, off); random core + cache programs (`tools/run_rand.sh` +cache +dwait +ilat) and the cache system tests pass; not fitted |
| FSCHG: the decode toggles its own SZ and does not wait | front-end bubbles of FSCHG 0.14 | `FSCHG_SPEC` -0.03 (the FP serialisation behind it and the memory chaos give back the rest); a loop of fschg / fmov dr / fschg: 16.2 -> 10.2 clocks | 3 XOR in the decode | built (`rtl/sh4_core.sv`, off); `diff_fp.sh` mixes v p q f identical |
| zero-bubble taken branches (a target buffer or BTB) | 0.5 M of bubbles, 0.3 M of static targets | estimated -0.17 (one clock a predicted transfer: the I cache's request / answer round trip stays) | +300 ALM, 1 - 2 M10K, the fetch queue's redirect paths (the timing's worst class) | not built |
| dual issue (SH-4 rules) | -0.66 .. -0.80 | model | +2,000 .. 3,000 ALM | not built (section 1.4) |
| fused ALU + integer load / store pair | -0.23 | model | +900 .. 1,100 ALM | not built |
| integer instructions past a stalled FP instruction | at most -0.15 (-0.24 passing branches): the FP class is 40 % of the instructions and its stalls are true dependency chains | model | a second issue register | not built |
| FP stores with late data (the store waits in a queue, not in the issue register) | the FP stalls on stores are 0.52 M (25 % of them: 106 K stores at 4.9 clocks), half of it hideable | model | +300 .. 400 ALM, interacts with the FPU's scoreboard | not built (the FPU agent's side) |
| the tail (first to last list end, 0.43 - 0.79 M) | `WI_TAFREE` (the video memory free): -0.05 .. -0.15; the TA's sequencer is the bound (docs/fps100.md 8) | `WI_TAFAST` (the TA on a fast clock, no sequencer time) was written (`gpu_top`, `tb_snap`) but the game never sees the list-end interrupts in it: not finished | | open |

Total of what could be built on this side: about **-0.5 .. -0.6 M** (BTB -0.17, fused pairs -0.23, I cache -0.04, FSCHG -0.03, FP-store queue -0.1 .. -0.25, the tail -0.1) for **+1,500 ALM** and a change of every critical block of the issue stage. Against the table of 1.5: with it, 70 % of the FP
stalls must go for 13.3 pictures a second and 80 - 90 % for 15.

## 3. A bug found on the way (fixed in the branch, `rtl/sh4_core.sv`)

`e_n.fsf` / `e_n.fsm` (the FMA-unit / FLOAT-class flags the FPU's input multiplexers select on) were loaded from the issue register in every clock, also when the instruction did not issue. A FLOAT or FTRC that waited behind a running FIPR or FTRV
(`fipr fv8,fv12; ftrc fr5,fpul`) switched the FMA's chain flags: the vector operation's result was wrong (NaN, or 0 for FLOAT). Fixed by qualifying them with `iss` as `fxq` is; `fpvecfl1` in the `fps15-fpu` branch tests it.

## 4. Verification of what was built

* `tools/regress.sh quick` (macros off): PASS, twice (after the bug fix, and at the end).
* `WI_FPUFAST`: `tools/diff_fp.sh` mixes `v p q f`, 100 seeds each, identical to the normal build (adaptive ticks too); `tools/run_fp.sh` 200 seeds, 100 with +dwait +ilat, all equal to qemu.
* `FSCHG_SPEC`: `diff_fp.sh` mixes v p q f identical; `IC_EF`: 60 random programs on core + caches with misses and the cache system tests.
* The JSR runs: `tools/jsr_bench.sh` (`CF=` and `TBARGS=` for the testbench's C++ flags and arguments), snapshots 5 / 9 / 13, 22 M or 40 M clocks; the traces `/tmp/f15` are not kept.

## 5. The integer side build (branch `fps15-int`, 2026-12-17)

Measured in the RTL (whole console, `tools/jsr_bench.sh` through `/tmp/f15i/bench.sh`-style runs: lean + TA levers + `NO_AUDIO`, snapshots 5 / 9 / 13, 22 M clocks). **Figure of merit: the CPI of the build phase** (`tools/fps15_cpi.py`, LISTINIT to
the first list end, clocks per retired instruction) on the same picture of the same snapshot (the instruction counts of the first two pictures are identical in all runs below: no config changed a V-blank of those pictures, so
the spans are comparable too). Base CPI of the 2nd picture of snaps 5 / 9 / 13: 2.378 / 2.340 / 2.413; spans 8.52 / 8.92 / 7.67 M.

| lever (macro, all off by default) | what | span 5 / 9 / 13 (M clocks) | CPI vs base | area | state |
|---|---|---|---|---|---|
| `D64K` | 64 KiB operand cache, direct mapped, four tag banks of 512 lines (the address-array store writes all banks: the bank named by the tag's bits 15:14 takes the tag, the others are invalidated: exact for software that flushes with the array), `rtl/sh4_mem.sv` | 8.31 / 8.72 / 7.47 (-0.21 / -0.20 / -0.20) | 0.974 / 0.977 / 0.973 | +34 ALM (map), **+30 M10K (267 -> 297 of 308: only without the sound)** | built, tested |
| `BTB` (`BTB_IB`, default 7 = 128 entries) | a branch target buffer in the fetch unit (`sh4_core`): per 64-bit window the taken PC-relative branch last seen (BRA BSR BT BF BT/S BF/S, a delayed branch in the window's last halfword through a second 'slot window' request), looked up a clock after a request is taken (the cache takes one request in two clocks), the response keeps the halfwords up to the branch and its slot, the next request is the target's window, DEC does not redirect the flagged branch, EX writes / forgets the entry (weak / strong), cleared by an instruction-cache invalidation. 3 M10K (M10K read: the lookup is registered), the fetch tag grows to 8 bits | 8.39 / 8.80 / 7.55 (-0.13 / -0.12 / -0.12) | 0.984 / 0.985 / 0.984 | **+118 ALM** (map, first version; +about 150 with slot windows / strength) | built, tested |
| `IC_EF` (fps15 bounds) | I cache answers from the first beat | -0.04 | -0.5 % | +30 ALM | built before, combined below |
| `FSCHG_SPEC` (bounds) | decode does not wait for FSCHG | -0.03 | -0.4 % | ~0 | built before, combined below |
| `IC_PF` (`IC_PFD`) | next-line prefetch in the instruction cache (hits served while the prefetch runs, a miss waits for it, tags copy, prefetched-line bit) | 8.50 / 8.91 / 7.65 (-0.02; with distance 2: +0.03) | 0.997 | +66 ALM | **dropped**: 26 K prefetches, 25 K first uses, but 14 K demand misses still wait for the running prefetch (the prefetch starts ~10-20 clocks before the line is needed, a fill is 30) |
| `WF16` | write buffer of 16 entries (stores wait at 13 queued) | 8.50 / 8.90 / 7.65 (-0.02) | 0.998 | +2 MLAB | dropped: the 120 K `dw_full` stall clocks are a sustained store rate above the bus's drain rate, not bursts |
| `BTB_IB = 9 / 11` | 512 / 2048 entries | 8.39 / 8.79 / 7.55 | = | +0 M10K (9) | no gain: capacity is not the limit |
| **D64K + BTB + IC_EF + FSCHG_SPEC** | all four | see section 5.3 | **0.949 / 0.953 / 0.947** (first picture) | **+273 ALM (map, CPU alone: 5,773 -> 6,046; before the slot window / strength additions, which are in)** | built, tested |

### 5.1 What the measurements say

* The branch cost after the BTB: per build about 100 K conditional branches are mispredicted at EX (25 % of 531 K conditional branches in 18 M clocks; BTB-flagged 37 K of them), each 4-5 clocks: 0.4 M clocks. By class (mispredicted / correct,
  `{delay slot, backward, taken, flagged}`): forward taken without entry 20 K / 19 K, delayed forward taken without entry 25 K, flagged forward not taken 13 K + 15 K, unflagged forward not taken (BHT said taken) 14 K. These are data-dependent
  branches; entries kept through one wrong outcome (strong / weak) changed nothing, a 512 / 2048-entry table changed nothing.
* Jumps: JSR / JMP (24.6 K, 5.3 clocks each with the I fill of the target) and RTS (25.9 K, 2.8) redirect at issue / EX (200 K bubble clocks of 398 K left). RTS needs a return stack (PR is stale at fetch for the epilogue `lds.l @r15+,pr; rts`);
  JSR / JMP a target compare in EX and the target carried to EX: **est. -0.10 M, +150 ALM, not built** (the FIFO of targets pops before the jump reaches EX, so the predicted target needs its own register path).
* `MT` followed by `BT / BF` (compare + branch): 96 K + 13 K (`dt`) adjacent pairs, 63 K for FCMP; fusing them in one micro-op saves the issue slot (-0.1 M if the branch still resolves from the registered T): needs the branch halfword
  consumed together with the compare (a second raw-opcode decode at the queue head, an adder for the target: the `pq` machinery in DEC already does the raw peek for the prediction). **Not built.**
* **Dual issue with this front end does not pay as the model of 1.4 says.** DQ -> ib0 moves one decoded instruction a clock: a pair (X in ib0, Y in DQ) issues together, but the clock after, ib0 is empty (the next instruction is still in the queue, DQ has
  to be loaded first): 2 instructions in 2 clocks, no gain, except right after a stall (backlog). A real gain needs a 2-wide front end (two halfwords from the queue to two DQ registers, two decoders (+260 ALM), a second issue register, a fourth register read port with bypass
  (+100 ALM), a second set of operand selects and hazard terms in ISS): estimated +1,000 .. 1,500 ALM and the issue stage's timing. Pairs of a plain integer load / store with an ALU / MT instruction (no pointer update, no dependency): 149 K = -0.15 M (-1.9 % CPI); a delayed branch with an ALU slot 111 K more
  (-0.11 M); all together 298 K = -0.30 M (-3.8 %). **Not built.**
* `h_mf & e_ld` (an FP operation may not issue right behind a load in EX) costs 83 K clocks per build (1.1 %). Removing it (`FP_BEHIND_LD`, tried, not kept) breaks the random FP programs with cache misses: the FPU needs a replay-safe start first (the fps15-fpu agent's side).
* The store path stalls (`dw_full`, 120 K clocks) and the replay episodes (44.9 K a build, mean 15 stall clocks, 0.68 M) are bus limits: a 29.5-clock line fill, first beat after 15; D64K is the only lever found that removes fills (22 K -> 16 K).

### 5.2 Verification

* `tools/regress.sh quick` (macros off): PASS (after the D64K / BTB / IC_PF code, and again at the end).
* Random programs on core + caches with misses (`tools/run_rand.sh ... +cache +dwait +ilat`) with D64K, BTB, IC_PF, WF16 and all of D64K BTB IC_EF FSCHG_SPEC WF16 together; the core alone with BTB (`sim/Makefile build_sb`); `tools/gen_loops.py`
  (new: loops, BF / BF/S at every halfword of a window, forward skips, BRA, BSR + RTS) 500+ seeds with BTB, all equal to the ISS; random FP programs (mixes) with the combination, the cache system tests with D64K.
* BIOS boot simulation (`make bios`): see 5.3.

### 5.3 Combination and closure


**Combination, measured in the RTL** (D64K + BTB + IC_EF + FSCHG_SPEC, the lean + TA build, 22 M clocks): spans of the 2nd pictures 8.10 / 8.52 / 7.27 M (base 8.52 / 8.92 / 7.67: -0.42 / -0.40 / -0.40 M); CPI of the build 2.255 / 2.227 / 2.280
(base 2.378 / 2.340 / 2.413) = **0.948 / 0.952 / 0.945, -5.2 %**; the sum of the single levers (-0.21 -0.12 -0.04 -0.03) is the same -0.4 M: they do not overlap. ChuChu stage 1 (snap60): 20.04 pictures/s in both (render bound).
BIOS boot simulation (`make bios`, 60 M clocks, base and the four macros): the same last pc (8c1840e6), registers, INTC / TMU / Holly status, ISTNRM 000038 and no video memory access in both (the pixel and sound counters differ by the timing only).

**Closure (whole SoC, `tools/fps100ta.env`, the CPU as the mapped netlist of `tools/cpu_vqm.sh`, `tools/gpusoc_sweep.sh`; 100 MHz CPU clock):**

| fit | ALM | M10K | setup (worst of 4 corners) |
|---|---|---|---|
| fps100ta reference (lean + TA levers) | about 16,950 | 267 | (4 of 10 close for the lean build) |
| D64K alone, seed 15201 | 17,046 | 303 | -0.032 (slow85) / -0.181 (slow0): the worst path `ms_a -> bank compare -> tag RAM write enable` |
| BTB alone, seed 15202 | 17,073 | 269 | -0.164: `dstep -> d_last -> dq_load_nx -> ld_jp -> the target FIFO's enables` |
| all four, seeds 15101 - 15104 (first version) | 17,225 - 17,258 | 305 | -0.56 / -0.71 / -0.89 / -0.30: 0 of 4 |
| all four after the two path fixes (ring pointer for the FIFO, registered one-hot bank, sweep writes all banks), seeds 15111 - 15114, 15131 - 15138 (six ran) | 17,202 - 17,261 | 305 | -0.21 .. -0.71: 0 of 10; the failing paths were all `tag bank read -> hit -> another bank's write enable` (the OCBI's `ocbi_commit && st_hit`) |
| + OCBI invalidates its index without the hit (`ocbi_ih`, D64K only: an unmatched line invalidated is a refetch), seeds 15141 - 15144, 15151 - 15158 | 17,213 - 17,280 | 305 | **1 of 12 closes: seed 15154, 17,238 ALM, setup +0.032 (slow85) / +0.040 (slow0), hold +0.004 (fast0)**; the others -0.11 .. -0.45 |

The kept closing fit: `/tmp/f15i/keep/a5_s15154` (rbf, sta.log; not installed anywhere). The CPU netlist of that fit: `/tmp/f15i/cv_a3/out/sh4_cpu.vqm` (macros `FPUSHARE FPUOV PREF DIV4 D64K BTB IC_EF FSCHG_SPEC` on `tools/cpu_vqm.sh`; SoC macros `tools/fps100ta.env`).
The closing rate (1 of 12 here, 4 of 10 for the lean build, 7 of 32 for the shipping one) is low because the whole SoC is at 93 % of the ALMs (17,238 of 18,480) and the issue stage is the worst class: more seeds are needed to
install this build, and the FPU agent's area comes on top (the budget for both agents together is about 1,550 ALM over the lean build's 16,762; this build uses 17,238 - 16,950 = about +290 over the fps100ta fit, the FPU agent's +ALMs are not in it).

### 5.4 What is left (integer side), what it would cost

| item | est. gain (CPI) | est. area | why not built here |
|---|---|---|---|
| jump prediction (JSR / JMP last target, RTS return stack) | -1.3 % (-0.10 M) | +150 ALM | the predicted target has to travel to EX for the check (the FIFO pops before), RTS needs a speculative return stack |
| compare + branch fusion (`cmp/xx; bt/bf`: 96 K + 13 K adjacent, FCMP 63 K) | -1.3 % (issue slot only) | +100 .. 150 ALM | the branch halfword must be consumed with the compare (peek + target adder), timing of the redirect path |
| DQ bypass (first halfword after a redirect decoded straight from the response, one clock less per redirect restart: ~150 K restarts a build, up to -2 %) | -2 % | +60 ALM | the cache RAM's output -> decode -> ib0 in one clock does not fit 100 MHz |
| 2-wide front end + pairs (plain LS + ALU / MT 149 K, delayed branch + ALU slot 111 K) | -3.8 % | +1,000 .. 1,500 ALM | see 5.1: with one decoded instruction a clock into ib0 a pair gains nothing |
| FP start behind a load (`h_mf & e_ld`, 83 K clocks) | -1.1 % | 0 | needs a replay-safe FPU start (fps15-fpu agent) |
| better direction prediction (2-bit, bigger, tagged): measured no gain from hysteresis / 512-2048 entries | ~0 | | the mispredicted branches are data dependent |

Sum of everything that could still be built on this side: about **-5 .. -8 % CPI** for +1,300 .. 1,800 ALM; with the built -5.2 % that is -10 .. -13 %, **at the very top of what the 4-V-blank target asks of the integer side (-10 .. -13 %)**, at a cost the area budget does not have (the budget of both agents is ~1,550 ALM).


# fps15 max package (branch `fps15-max`, 2026-12-17): everything that measures a gain and fits, without sound

Base: `fps15-fpu` (325d176f: `FPU_FWD`, the TA levers of fps100-ta) with `fps15-int` merged (`D64K`, `BTB`, `IC_EF`, `FSCHG_SPEC`); the merge's conflicts were the FPU instance of `sh4_core.sv` (the integer branch's WI_FPUFAST ports and
the fast-clock `t_we` hold next to this branch's `qb` read bypass and WI_FPU model), `qr <= qb` in `sh4_fpu.sv`, `tools/macros.sh`, this file (both sections kept); the bounds agent's `sim/build_f` build products were committed in the integer branch and are
not in the merge. Checks: `tools/max_check.sh [quick]` (the checks of `tools/regress.sh` on the package's builds: core alone with the BTB `sim/build_sb`, core + caches `sim/build_x`, `tests/asm` 24 + 13 tests incl. `fpvecfl1`, random integer programs, random FP programs against
qemu, and the same FP programs on the shipping CPU (`sim/build_t1`) and on the package **byte for byte** in the four mixes), `tools/fp_stress.sh` (the same, plus the interrupt test, on `sim/build_xv`), the macro list is `tools/max.def`.

## M.1 Levers, measured on the real RTL (build-phase CPI of the 2nd picture of snapshots 5 / 9 / 13; 22 M clocks; `tools/max_bench.sh`)

| tag | CPU macros (SoC: lean + TA set, `NO_AUDIO`) | CPI snap 5 / 9 / 13 | vs base | spans of the 2nd pictures (M clocks) |
|---|---|---|---|---|
| base | `FPUSHARE FPUOV PREF DIV4` | 2.378 / 2.340 / 2.413 | 1.000 | 8.52 / 8.92 / 7.67 |
| m1 merged | + `D64K BTB IC_EF FSCHG_SPEC FPU_FWD` | 2.176 / 2.145 / 2.210 | 0.915 / 0.917 / 0.916 | 7.95 / 8.24 / 7.06 |
| m3 | m1 + `FPBL` (class-2 FP operations issue behind a load in EX; the unit's tag is dropped by the replay) | 2.173 / 2.143 / 2.208 | -0.1 % | **dropped** (bit-exact, but the 83 K clocks were mostly something else) |
| m5 | m1 + `FPUL_ND` (LDS / STS FPUL do not drain) | 2.176 / 2.145 / 2.210 | 0 | **dropped** |
| m4 | m1 + `FDIV_ND` + `FPUL_ND` | 2.171 / 2.140 / 2.206 | -0.2 % | `FDIV_ND` kept (0 ALM) |
| m6 | m1 + `FDIV_ND` + `FPST_E` | 2.146 / 2.118 / 2.179 | 0.902 / 0.905 / 0.903 | 7.82 / 8.1 / 6.94 |
| m7 | m6 + `SDR_SB` (SoC) | 2.121 / 2.088 / 2.151 | -1.2 % more | |
| m8 | m6 without `FPUSHARE` | 2.123 / 2.093 / 2.157 | -1.1 % more | |

New macros of this branch (all default off, `tools/macros.sh`): `FPST_E` (an FP store reads its data in E: a fifth FPR read port `st_ra` at the register named at the issue, the write data of a result that lands in that clock is bypassed; the store's hazard on its source register is dropped when the register lands in the next clock: a compare of `ib0.f_rm` with the registered landing `fn2q_*` (a load issued one clock before or a pipelined result two stages before its end; a quick result is not predicted two clocks ahead, so a store behind a quick producer waits as before), in parallel with the scoreboard's selection; needs `FPU_FWD`),
`FDIV_ND` (a background FDIV / FSQRT (PR = 0, no exception) checks its operands and destination in the scoreboard and the divider's busy state instead of waiting for an idle FPU), `FPU_FWD_Q1` (timing: the quick-landing prediction of `FPU_FWD` from a register `s1q` (set at issue) and the one-hots `s1m / s2m` instead of `go & the opcode's decode` and a decoder: `e.u.fop -> fn_q -> pend` was the worst path of the FPST_E fits), `DC_CONF` (timing: the three address compares of the operand cache's conflict check are made a clock ahead, in EX, against the registers the check will use in MEM: `ea_c -> compares -> serve -> miss -> ms_a / kind_fill` was 5 of 10 ns of the worst path). Dropped after measurement: `FPBL`, `FPUL_ND` (table M.1).

## M.2 Closure rounds (whole SoC, `NO_AUDIO`, TA set, 100 MHz, `tools/gpusoc_sweep.sh`, `tools/fps15max.env`; a fit takes 12 - 15 minutes)

| round | CPU netlist | ALM | seeds | worst setup (slow 85 / 0 C) | worst paths |
|---|---|---|---|---|---|
| r1 | merged (`FPU_FWD D64K BTB IC_EF FSCHG_SPEC`), no new lever | 17,369 - 17,405 | 4 | -0.05 .. -0.45 | `sq_nz -> bht rdaddr / fpc`; D64K tag bank -> hit -> `ms_a / ldw_v`; `ea_c -> ms_a` |
| r2 | + FPST_E FDIV_ND, **without FPUSHARE, + SDR_SB** | 18,022 - 18,095 (307 M10K) | 3 | -0.49 .. -0.89 | `dstep -> fpc / bht` (BTB); 97.9 %: not a candidate |
| r3 | + FPST_E (pend_st version) FDIV_ND | 17,385 - 17,400 | 2 | -0.34 .. -0.74 | `ib0.u.fm -> fpc` (the second 32:1 selection), `e.u.fop -> pend` |
| r5 | + hazard as a compare, `FPU_FWD_Q1`, `DC_CONF` | 17,345 - 17,398 | 4 | -0.29 .. -0.76 | `pend / ib0.u.fn -> hz -> stall -> fpc / dq_ir / bht rdaddr` (the FPU's hazard in the issue stall) |
| r6 | r5's netlist + `SDR_SB` | 17,519 | 1 | -1.02 | |

## M.3 Measured in the whole-console simulation (the package of `tools/max.def` without `FPC_SEL` / `DC_CONF` (timing only, same clocks); `NO_AUDIO`, TA set; `tools/max_bench.sh`, `tools/max_games.sh`)

JSR attract mode, snapshots 5 / 9 / 13, 40 M clocks (8 - 9 pictures; `tools/jsr_bench.sh`):

| config | pictures / s | V-blanks per picture (snap 5 / 9 / 13) | build CPI of the 2nd picture (snap 5 / 9 / 13) | span of the 2nd picture (M clocks) |
|---|---|---|---|---|
| lean CPU (`FPUSHARE FPUOV PREF DIV4`), the fps100-ta base | 11.15 (8 pictures) | 6 5 5 / 6 6 / 5 5 5 | 2.378 / 2.340 / 2.413 | 8.52 / 8.92 / 7.67 |
| **max package** | **11.99** (9 pictures) | 5 5 5 / 5 5 5 / 5 5 5 | 2.146 / 2.118 / 2.179 (-9.8 %) | 7.85 / 8.14 / 6.94; the 4th picture of snapshot 13: **6.77** |
| max + `SDR_SB` (SoC) | 11.99 | 5 5 5 each | 2.121 / 2.088 / 2.151 (-11 %) | 7.76 / 8.04 / 6.86; snapshot 13: **6.73** |

(30 M-clock runs of `tools/max_games.sh`, the same base config: JSR 11.10 -> 11.99; ChuChu stage 1 (snap60) 19.99 -> 19.99; Sonic Adventure snap4 11.99 -> 13.32, snap6 11.99 -> 11.99; Sonic Adventure 2 snap54 8.56 -> 9.99 (the disc image of that run is the Sonic Adventure one: the snapshot reads no disc in the window).)
Video memory, TA stream and registers of JSR snapshot 9 picture 1, ChuChu snap60 pictures 1 and 2, SA2 snap54 picture 1: **byte-identical** to the base build. BIOS boot (60 M clocks, `make bios`): the same last pc (8c1840e6), registers, INTC / TMU / Holly status and ISTNRM 000038, no video memory access in both (the sound CPU's fetch count differs by the timing only).

## M.4 Closure (whole SoC, `NO_AUDIO`, the kept TA set, 100 MHz CPU, `tools/fps15max.env`): the structural timing fixes and the closing seed

The package has the area of a build with the TA levers + 400 ALM (17.3 - 17.47 K of 18,480; 305 of 308 M10K, 61 of 66 DSP) and, as built first, closed in 0 of ~60 seeds: the worst paths were the issue stall's chain `FPU hazard (pend / ib0.u.fm -> hz) -> stall -> dq_load_nx -> fpc / dq_ir / bht address`, the operand cache's `ea_c -> conflict -> serve -> miss -> ms_a`, and the fetch-side decodes. Every fix below changes **no clock** (JSR cycle counts and the BIOS run are identical with and without; the checks of `tools/max_check.sh` and `tools/fp_stress.sh` pass with every macro):

| macro | what | effect on the worst paths |
|---|---|---|
| `FPU_FWD_Q1` | the quick-landing prediction of `FPU_FWD` from a register set at issue and the issue stage's one-hots (`s1m / s2m`), not `go & the opcode's decode` and a decoder | `e.u.fop -> pend` gone |
| `DC_CONF` | the operand cache's three conflict compares made a clock ahead in EX (against the registers MEM will use) | 5 of 10 ns of `ea_c -> ms_a` gone |
| `FPC_SEL` | the fetch pc as one last-level select behind the late `dq_load_nx`; DQ's data registers (`dq_ir`, `dq_pc`) enabled by `dq_load_nx` alone | 3 LUT levels after `dq_load_nx` -> 1 |
| `FPU_HZQ` | the FPU's register hazard of the issue register formed **a clock ahead** (the scoreboard of the next clock, the lookups as bit selects + compares of the write indices, candidates for 'the issue register stays' and 'the decode's entry is loaded' apart, `dec_take_nx` chooses; the register numbers of the new entry from the opcode's bits, only bit 0 from the decode) | the 32:1 selection leaves the stall chain; a simulation assertion checks that it never misses a hazard the in-clock lookup finds |
| `DQ_PRE` | the sequence decode of DQ's opcode (`seq_of`, `seq_lastidx`) registered when DQ is loaded | `d_last` no longer 3 levels from `dq_ir` |
| `IC_ACLS` | the instruction cache's address class of the request in flight as a register | `a_addr[31] -> a_cacheable -> response mux -> DQ_PRE's decode` gone |

Rounds (`/tmp/f15x/fit`, 17 rounds, about 80 fits of 12 - 15 minutes, at most 5 whole-SoC fits at once; worst setup of the seeds): r1 merged only -0.05 .. -0.45; FPST_E added (second scoreboard vector) -0.34 .. -0.74; + `FPU_FWD_Q1` + `DC_CONF` -0.29 .. -0.76; + `FPC_SEL` (13 seeds) -0.07 .. -0.60; + `FPU_HZQ` -0.15 .. -0.75; + `DQ_PRE`, raw register numbers -0.06 .. -1.26; + `IC_ACLS` (r17): -0.13, -0.34, -0.18, -0.31, -0.28 and **seed 17606 closes**.

**The closing seed: 17606**, 17,466 ALM (94.5 %), 305 M10K, 61 DSP, 21,685 registers. Setup / hold / minimum pulse per corner: slow 85 C +0.110 / +0.293 / +0.500, slow 0 C +0.029 / +0.282 / +0.500, fast 85 C +5.042 / +0.075 / +0.500, fast 0 C +5.583 / +0.010 / +0.500; worst of the 16 analyses **+0.010 ns**.
CPU macros `FPUSHARE FPUOV PREF DIV4 D64K BTB IC_EF FSCHG_SPEC FPU_FWD FPU_FWD_Q1 FPST_E FDIV_ND DC_CONF FPC_SEL FPU_HZQ DQ_PRE IC_ACLS` (CPU netlist of `tools/cpu_vqm.sh`); SoC macros `NO_AUDIO=1 TA_SPILL PADS=4 PADS_SHARE PADS_PULL PADS_A TRIG_BIN TA_STREAM TA_BINOV TA_NOMIPK TA_EMDLY=3 TA_INTCV TA_MVSKIP` (no `CDDA`; `VMU` and four pads as shipped, nothing cut for area). Kit `~/pocket-kits/fps15-max-s17606-noaudio` (made by `tools/pocket_kit.sh`, **not on the SD**), the fit's output files, qsf, sta.log and the CPU netlist in `~/pocket-kits/fps15-max-s17606-fit`.

## M.5 The measured ceiling, and what blocks 15 pictures a second

Final package, whole-console simulation (`tools/max_bench.sh final40`, `tools/max_games.sh`): JSR 8-picture bench **11.15 -> 11.99 pictures/s** (all nine pictures at 5 V-blanks), snapshot 5 / 9 / 13 span of the 2nd picture 7.85 / 8.14 / 6.94 M clocks (the lean base 8.52 / 8.92 / 7.67; later pictures of snapshot 13 reach **6.77 M**), build CPI -9.8 %; ChuChu stage 1 19.99 (no change), Sonic Adventure snap4 11.99 -> 13.32, snap6 11.99, Sonic Adventure 2 snap54 8.56 -> 9.99; pictures of JSR snap9 / ChuChu snap60 / SA2 snap54 and the BIOS run identical to the base.
**15 pictures a second needs a span under about 6.5 M clocks (4 V-blanks)**: snapshot 13 is 0.27 M (-4.3 % of its build CPI) short, snapshots 5 and 9 are 1.0 M (-14 %) and 1.3 M (-19 %) short. What is left (real-RTL gains are 0.3 - 1.0 of the what-if model's):

| lever | gain (real / model) | area | state |
|---|---|---|---|
| `FPUSHARE` off (FLOAT / FTRC back on `sh4_fpu_misc`) | -1.1 % measured | +300 ALM | with `SDR_SB` the SoC is 18.0 K ALM (97.9 %): 0 of 3 seeds close (-0.49 .. -0.89) |
| `SDR_SB` | -1.2 % measured | +170 ALM, a suspect of the 2026-12 hardware freeze | snapshot 13 6.77 -> 6.73 M: no V-blank changes |
| FMA 9 -> 7 (unit started from the register read) | -1.7 % model | 0 | the FMA's R5 / R6 path and the late issue decision: not built |
| FIPR / FTRV not exclusive (serial) | -1.9 % model | +150 ALM | not built: the loop's FIPR waits for the FTRV's result anyway (516 K of the build's 6.8 M clocks are 'an exclusive FP operation in flight', 156 K of them the vertex loop `0x8c235038`) |
| FMUL / FADD fast paths | -0.9 % model | +150 ALM | not built (calendar, forwarding and `pend_st` predictions all shift) |
| jump prediction (JSR / JMP last target, RTS stack) | -1.3 % model | +150 ALM | not built |
| compare + branch fusion | -1.3 % model | +100 .. 150 ALM | not built |
| dot unit (`FIPR_SER = 0`) | -3 .. -5 % | **+1,100 ALM** (18.5 K: does not fit; with VMU_OFF and one pad port 18.2 K, 0 of 4 close) | not affordable |
| 2-wide front end + pairs | -3.8 % model | **+1,000 .. 1,500 ALM** | not affordable |

All the unbuilt FPU / front-end levers together would be -5 .. -8 % of the model, about -3 % real: snapshot 13 only, at the area the SoC does not have. The vertex loop's dependent chain `FTRV (26) -> FIPR (23) -> FDIV -> FMAC` is the bound: only a dot unit shortens it.


# fps15 sound back (branch `fps15-snd`, 2026-12-18): audio + CD-DA in the max package

Goal: the max package's whole SoC (`tools/fps15max.env`: seed 17606 closes at 17,466 ALM, 305 M10K, `NO_AUDIO`, no CD-DA) with the sound block (AICA) and CD-DA back, closing, VMU and four pads kept. The permission to make room was "make the GPU somewhat slower".
Result in one line: **M10K is solved without any cost in speed; the ALMs are not: the GPU's slow-downs return nothing the fit can see (inside its +-50 ALM noise), and audio + CD-DA need about 350 - 450 ALM more than any GPU lever gives.** No closing seed with audio + CD-DA exists. Env files: `tools/fps15snd.env` (audio + CD-DA), `tools/fps15snd_a.env` (audio only).

## S.1 What audio and CD-DA cost (CPU netlist of seed 17606, `tools/cpu_vqm.sh`; synthesis `MAP_ONLY`, then the fitter's early stage)

| config | map ALUT / registers | fitter's ALM estimate at its RAM / LAB check | M10K |
|---|---|---|---|
| max package, `NO_AUDIO` (the closing build) | 26,803 / 22,682 | 17,466 final (305 M10K, 1,847 LABs of 1,848) | 305 |
| + audio | 27,930 / 23,266 (+1,127 / +584) | 19,136 (its first check: the RAM count) | est. +16 |
| + audio + CD-DA | 28,245 / 23,422 (+1,442 / +740) | 19,343 | est. +16 (310 counted by the fitter) |

Audio + CD-DA = about **+1,030 ALM** (the fitter's `Logic utilization` field 17,466 -> 18,497 with the same CPU minus `D64K`: 18,433 - 18,497 over four netlists) and **+12 .. 16 M10K**. 18,480 ALM / 1,848 LABs are the device; the max package already fills 1,847 LABs at 17,466 ALM.
Where the M10K went (fitter, audio build): the sound block's per-channel RAMs are 16 blocks of 64 words (one M10K each at 10 - 20 % use), the three KYONB bit RAMs (64 x 1) one block each, `vbad` of the TA three blocks of 4 bits.

## S.2 M10K, no cost in speed (all bit-exact; kept)

| change | M10K | check |
|---|---|---|
| `aica_ramw` / `aica_ram5` (`rtl/aica`): the channels' state (frac, pos, prev, cur, ads, lcur, lstep, e; l, g, y with `NO_CUTS`) in one RAM of byte lanes, the 9 register RAMs in another (blocks of five lanes = 40 bits, the form of `aica_ram4`; a first version with a loop over the lanes was inferred as 26 RAMs or as flip-flops: +1,235 registers) | -7 (16 -> 9) | `sim/aica` `chan`, `chan_cut` 32 seeds x 3,000 samples and `top_cut` 24 seeds: every line equal to the old RTL's (`tb_chan.cpp` / `tb_top.cpp` read the new RAM names) |
| `aica_ram1`: the three KYONB bit RAMs (64 x 1) forced into MLABs | -3 | same benches |
| `gpu_ta` `vbad` written bit by bit (a variable-index write and three reads made it three M10K blocks of 4 bits; `ramstyle` on a vector is ignored) | -3 | the 12 pictures of `sim/gpun`: video memory after the TA and the render identical, clocks identical |
| `dc_onchip`: the kept registers' four byte RAMs (512 x 8) as one RAM of four lanes | -2 | BIOS boot 60 M clocks: output byte-identical (md5) to the old RTL's |

With these the audio + CD-DA build with `D64K` **passes the fitter's RAM stage** (before: "needs 310 of 308", then "cannot place" at 307 - 308; the max package had 305). Not touched, and not needed: the 1024-deep audio FIFO (`pocket/target/audio.sv`, 4 M10K; a 512 / 256 deep one frees 2 / 3 but changes the output buffer's drift tolerance, not measurable here), the loader FIFO (1024 x 55, 6 M10K), the video FIFO (7 M10K; docs/gpu-soc.md: 1024 was chosen because the read-out ran dry under a heavy render).

## S.3 The GPU levers, measured

Render clocks on the 12 captured pictures (`sim/gpun` `tools/gpun_run.sh`, the max package's TA macros; video memory after the TA and after the render **byte-identical** to the reference on all 12 for every row; `ISP_NOREJ` is new: `rtl/gpu/isp_tile.sv`, the row rejection of docs/gpu-new.md D4 and its three setup products left out):

| lever | render, 12 pictures (sum) | ChuChu cap60 / c31 / g54 / jsrcap13 | map ALUT / registers (whole SoC) | fitter ALM / LABs needed |
|---|---|---|---|---|
| reference (D4 on, `ISP_HOLD` off, `TA_INTCV`) | 38,684,220 | | 28,245 / 23,422 | 18,433 / 1,861 (CPU without `D64K`; same netlist class) |
| `ISP_HOLD` | **+4.71 %** | +2.3 / +5.7 / +6.4 / +7.1 % | +17 / **-249** | 18,464 / 1,866 (**+5 LABs**) |
| `ISP_NOREJ` | **+4.21 %** | +1.2 / +10.9 / +7.9 / +3.5 % | **-128** / -166 | 18,529 / 1,875 (**+14**, a second netlist 18,376 / 1,859) |
| both | +8.04 % | +2.8 / +15.2 / +13.6 / +9.2 % | | f_hnrv (with VMU off) 18,248 / 1,850 |
| no `TA_INTCV` | TA phase +10 % | | **-182** / -241 | 18,409 / 1,863 (-24 ALM) |

The map's ALUT / register counts fall as the notes of docs/isp-copies.md and docs/gpu-new.md say, **the fit does not see it**: the ALM figure of a netlist moves +-50 ALM (+-14 LABs) with no change at all (the same RTL with the AICA merge alone: 18,497 -> 18,433). The three levers together return **0 .. 60 ALM**, against the 350 - 450 that are missing.
Whole-console sim (`tools/max_games.sh`, 30 M clocks, `NO_AUDIO`, the max package; pictures a second / V-blanks, render time in ms):

| | JSR snap 5 / 9 / 13 | ChuChu stage 1 | SA1 snap4 / snap6 | SA2 snap54 |
|---|---|---|---|---|
| reference (max package) | 11.99 5 5 / 11.99 5 5 / 11.99 5 5 (render 41 / 31 / 57) | 19.99, 3 V-blanks (render 47) | 13.32 / 11.99 (26 / 32) | 9.99 (24) |
| `ISP_NOREJ` | same, render 44 / 34 / 59 | 19.99 (47 - 48) | 13.32 / 11.99 (27 / 34) | 9.99 (26) |
| `ISP_HOLD` + `ISP_NOREJ` | same, render 46 / 35 / 62 | 19.99 (48) | 13.32 / 11.99 (29 / 36) | 9.99 (27) |
| `ISP_HOLD` + `ISP_NOREJ` + no `TA_INTCV` | **snap 9: 6 V-blanks, 10.90** (the others 11.99); JSR attract 11.60 | 19.99 (48) | same | same |

Two limits that bound any GPU slow-down: **ChuChu stage 1 renders 47 ms in a 50 ms period** (3 V-blanks; CPU build phase 47.7 ms), so it has room for about +6 % of render; JSR snapshot 9's span is 0.06 M clocks under its 5-V-blank limit, so `TA_INTCV` (and every TA lever) must stay. `ISP_HOLD` and `ISP_NOREJ` keep every picture rate of the references and are not enough area; they stay macros, off.

## S.4 What the fit says (whole SoC, `tools/gpusoc_sweep.sh`, area flow, one seed unless noted)

| config | fitter's check | note |
|---|---|---|
| audio + CD-DA, `D64K`, reference GPU, all of S.2 | RAM stage passes; **1,895 LABs needed of 1,848** (18,731 ALM) | -47 LABs (about -470 ALM) short |
| the same, `NO_AUDIO` max package | 1,847 LABs, closes (seed 17606) | |
| audio + CD-DA, max package without `D64K`, all GPU levers (`ISP_HOLD ISP_NOREJ`, no `TA_INTCV`) | 1,856 LABs | -8 LABs; but no `TA_INTCV` breaks JSR |

Experiments with the **VMU switched off (`VMU_OFF`, which the user did not allow; not for a kit)**, only to measure what is missing: audio + CD-DA, `D64K`, `ISP_NOREJ` (+ `ISP_HOLD`), the M10K temporarily cut further by a 256-deep loader and audio FIFO (not kept): the fitter places at 18,221 - 18,233 ALM, 308 M10K, 62 DSP, and **fails timing**: seed 1: setup -0.907 / -1.189 ns (slow 85 / 0 C, `VMU_OFF` alone), -0.624 / -0.641 ns (+ `ISP_NOREJ`); hold +0.29 / +0.28 / +0.13 / +0.08, minimum pulse +0.5. With the legit M10K (S.2 only, no FIFO cut) `VMU_OFF` + `ISP_NOREJ` (+ `ISP_HOLD`) needs 1,850 - 1,861 LABs: seeds 1 - 4 all stopped at the fitter's LAB check (18,347 - 18,422 ALM); only the two fits with the FIFO cut got through it. 98.6 % of the device is above anything the max package's CPU has closed at (94.5 %: 1 seed in about 60).

## S.5 What is missing, and the next options (nothing below is applied)

Missing: **about 47 LABs (470 ALM) for a fit that starts, and a margin of 30 - 60 ALM more for the closure the max package had (1,847 LABs at 17,466 ALM)**. The GPU cannot give it: its slow-downs are worth under 60 ALM in the fit, the one that returns more (`TA_INTCV` -24 .. -190 ALM) takes pictures a second from JSR.

| option | ALM (fit) | cost |
|---|---|---|
| VMU card cut (`VMU_OFF`) | -330 (early-stage estimate 19,296 -> 18,963; 1,895 -> about 1,861 LABs) | the memory card slot; not enough alone (1,850 - 1,861 LABs measured) |
| + `ISP_HOLD` + `ISP_NOREJ` | 0 .. -60 | render +8 % (ChuChu +2.8 %): pictures a second unchanged |
| max package's CPU levers (docs/fps15.md M.1, map ALM / CPI): `BTB` +150 (-1.6 %), `D64K` +34 (+30 M10K, -2.6 %), `IC_EF` +30 (-0.5 %), `FPST_E` / `FDIV_ND` (-1.2 %), `FPUSHARE` -300 | | JSR snapshot 9 has 0.7 % of its limit left: any of them flips a V-blank |
| rework of `dc_g1`'s CD-DA (+315 ALUT in the map, ~160 ALM) and the AICA's mixer | maybe -60 .. -100 | days of work, bench: `sim/cdda`, `tools/cdda_check.sh` |
| pads 4 -> 2 (`PADS=2`) | -50 .. -100 | two controllers |
| `AUTOSORT` off (translucent autosort) | -66 ALM, -14 M10K | translucent sorting |

## S.6 Verification of what is kept

`sim/aica` `chan` / `chan_cut` (32 seeds) and `top_cut` (24 seeds) equal to the old RTL's line by line; BIOS boot 60 M clocks byte-identical output (md5); `sim/gpun` 12 pictures: memory after TA and render and the clocks identical to the reference (`vbad`). **Not run**: `top_sdr_cut`, `drv` (a game's sound driver), `sim/cdda` (CD-DA RTL not touched), `tools/max_check.sh` / `fp_stress.sh` (CPU not touched), hardware.

## S.7 Second round (2026-12-18, afternoon): where the ALMs come from, the fps-vs-ALM curve, the closing attempts

Tools made for it: `tools/cpu_vqm.sh` takes `CPU_TECH=AREA` (the CPU's synthesis technique), `CPU_MODE`, `CPU_QSF_EXTRA` (more synthesis lines); every number below is from `tools/cpu_vqm.sh` (5 - 6 minutes a CPU netlist), `tools/max_bench.sh` (JSR snapshots 5 / 9 / 13, 22 M clocks, `NO_AUDIO`, the max package's TA set; the CPU levers change no other block) and `tools/gpusoc_sweep.sh` with `tools/fps15snd.env` (audio + CD-DA + VMU + 4 pads + AUTOSORT all in; a fit that fails the fitter's LAB check is a "needs N LABs" line, one that passes goes on to timing).

### S.7.1 Area rewrites: what was found

Fitted ALM per block of the whole SoC with audio + CD-DA (fit of the passing netlist, `~/fps15snd/rpt/nobtb_nofwd_s2.rpt`, 18,215 ALM): CPU `sh4_core` 5,017 + caches 681; GPU 6,710 (`gpu_ta` 1,935, `isp_tile` 1,230, `tsp_front` 1,822 with its cache, `tsp_shade` 497, `gpu_top` own 523); **the sound block `aica_top` 1,533** (`aica_chan` 696, `arm7_core` 455, `aica_reg` 191, glue 137, `aica_cdmix` 54); **`dc_g1` 692** (the GD-ROM unit and CD-DA: 870 registers); `dc_sdram` 404, `dc_vmem` + psram 362, `dc_onchip` 269, `dc_dma` 248, `dc_maple` 228, `dc_vram_arb` 206, `core_bridge_cmd` 192, pad controller 160. These blocks went through three area campaigns already (docs/aica.md 10, docs/area.md, docs/cdda.md 4: the ARM7 walks the shifter a place a clock and the channel engine is micro-coded at 35 clocks a channel; the pad / Maple / DMA registers keep only the bits that do something). What is left in them is registers that copy registers:
* `dc_g1`: the backing-store read's address is `br_a` itself (-21 registers, kept; sim/cdda `EQ=1` lock-step seeds 1-3 and sim/g1_eq seeds 1-8 identical, BIOS boot 60 M clocks md5 `3bffd2a4...` equal to the old RTL's). The same change on the DMA write's address and data (-85 registers more) is **not** bit-exact: sim/g1_eq seeds 3 and 5 differ (the random host rewrites GDSTAR, or resets the drive and starts a read, while a beat waits for its slot, and the old design kept the beat's own copy); reverted.
* Worth about 1 LAB: below the fit's +-10 LAB netlist noise (the same RTL moves 1,854 / 1,857 / 1,863 / 1,865 LABs between netlists that differ by one macro: `nobtb_fwdonly`, `nobtb_nofpst`, `nobtb_ic_fs`, `nobtb_fwdonly_noicef`). **No rewrite of the audio blocks or of `dc_g1` can give 470 ALM (they would need to lose a quarter of 1,700 ALM); none was found that gives 50.**

### S.7.2 The CPU levers: area (map ALM of the CPU alone, `quartus_map` estimate) against speed (build-phase CPI of the 2nd picture, mean of JSR snapshots 5 / 9 / 13; JSR pictures a second and V-blanks of snapshots 5 / 9 / 13 over the 22 M clocks)

Max package (all levers) 6,239 map ALM, CPI 2.148, **11.99 (5 / 5 / 5)**. Taken out of it one at a time (map ALM, CPI): `BTB` -231 (+1.8 %), `D64K` -83 (+2.7 % on top of no BTB; +30 M10K freed), the FWD set `FPU_FWD FPU_FWD_Q1 FPST_E` -166 (+3.8 % on top of no BTB), `FPST_E` -24 (+1.1 %), `FSCHG_SPEC` -16 (+0.8 %), `IC_EF` -17 (+0.4 %, **no V-blank changes**), `FDIV_ND` 0, the five timing-only macros (`FPU_HZQ FPC_SEL DQ_PRE DC_CONF IC_ACLS`) -61 (no clock); lean (`FPUSHARE FPUOV PREF DIV4`) 5,767, CPI +10.7 %. The fps lost per ALM: `BTB` is the dearest in ALM (and the one whose removal flips JSR snapshot 9 from 5 to 6 V-blanks), `FSCHG_SPEC` / `FPST_E` / `IC_EF` the cheapest in fps but only 16 - 24 ALM each.

| config (CPU macros removed from the max package) | CPI vs max | JSR pictures/s (V-blanks 5 / 9 / 13) | LABs the fitter needs, audio + CD-DA all in (seed 1) |
|---|---|---|---|
| none (the S.4 reference) | 1.000 | 11.99 (5 5 5) | 1,895 |
| `IC_EF` | +0.3 % | 11.99 (5 5 5; with the area CPU netlist below) | |
| `BTB` | +1.8 % | 11.24 (5 6 5) | 1,859 |
| `BTB IC_EF FSCHG_SPEC` | +3.0 % | 11.24 | 1,863 |
| `BTB FPST_E` | +2.9 % | 11.24 | 1,857 |
| `BTB FPST_E FPU_FWD_Q1` (= FPU_FWD alone) | +2.9 % | 11.24 | 1,854 |
| `BTB FPST_E FPU_FWD_Q1 IC_EF` | | | 1,865 |
| `BTB D64K` | +4.6 % | 11.24 | 1,857 |
| `BTB D64K FPST_E` | +5.7 % | 11.24 | |
| `BTB FPU_FWD FPU_FWD_Q1 FPST_E` ("nofwd") | +6.7 % | 10.58 over the first picture of each snapshot (6 6 5 V-blanks, 22 M clocks); **11.24 over the six pictures of the 30 M-clock run** (snapshot 5: 6 5, 9: 6 5, 13: 5 5; re-measured 2026-12-18, S.8) | **passes the check: 18,176 - 18,279 ALM, 308 M10K, 62 DSP** (14 of the 15 seeds tried fit; seed 8 stops at the check) |
| `BTB D64K FPU_FWD FPU_FWD_Q1 FPST_E` | +9.5 % | 10.58 | passes (18,208, -1.214) |
| lean | +10.7 % | 10.58 | |

30 M-clock whole-console runs (`tools/max_games.sh`): max package JSR 11.99, ChuChu stage 1 20.00 (3 V-blanks, render 47 ms), Sonic Adventure 2 snap54 9.99; "nofwd" JSR 11.24 over the six pictures of the 30 M run (6 5 / 6 5 / 5 5 V-blanks; the 22 M-clock bench of the table above sees only the first picture of each snapshot: 6 6 5 = 10.58, the same netlist), ChuChu 19.99, Sonic Adventure 2 8.56 (the lean base's 8.56). (Sonic Adventure 1's stubs of `/tmp/f100` are gone: not rerun.)

### S.7.3 A lever that costs no fps: the CPU netlist synthesised with the area technique

`CPU_TECH=AREA` on the same CPU RTL (identical clocks: the benches above are the same): CPU alone 6,239 -> 5,839 map ALM (-400; fitted alone 6,364 -> 6,094 ALM, worst setup +0.09 -> -0.47 ns). Whole SoC, audio + CD-DA all in:
| config | LABs / result |
|---|---|
| max package, area CPU | **1,850** needed (of 1,848; the reference 1,895): 2 over |
| max package without `FPST_E`, area CPU | 1,849 |
| max package without `IC_EF` (11.99 pictures/s), area CPU | **passes**: 18,231 ALM, setup -1.522 / -1.232 ns |
| the same without `FSCHG_SPEC` (11.24) | passes: 18,244, -1.442 |
| `BTB FPST_E FPU_FWD_Q1` removed, area CPU | passes: 18,025 ALM (97.5 %), -0.995 |
The area netlist gets the FPS package into the device (or 2 LABs from it), but its timing is 1 - 1.5 ns short at this fill; seeds 2 - 4 of the `IC_EF`-less netlist were stopped (the first seed is -1.5). `MUX_RESTRUCTURE`, `ADV_NETLIST_OPT_SYNTH_WYSIWYG_REMAP` and `SYNTH_TIMING_DRIVEN_SYNTHESIS OFF` change the CPU by 0 / 0 / -20 map ALM. `tools/cpu_vqm.sh` keeps `BALANCED` as its default.

### S.7.4 Closure: no whole-SoC seed closes yet

Balanced CPU, "nofwd" (JSR 11.24 over six pictures, the fastest balanced netlist that fits): worst setup over the 16 analyses of the 14 fitted seeds 1 - 7 and 9 - 15: -0.206, -0.509, **-0.100** (seed 3, `slow85` -0.014), -0.416, -0.141 (seed 5: `slow0` +0.125), -0.740, -0.324, -0.427, -0.372, -0.258, -0.535, -0.521, -0.283, -0.526 (seeds 1 - 7 are the tree before the `dc_g1` change, 9 - 15 after; seed 3 again after it: -0.194); hold +0.0 .. +0.29, minimum pulse +0.5. At 18.2 K ALM (98.5 %) this is the closing rate the max package had at 94.5 % (about 1 seed in 60) or worse: what fails changes from seed to seed (the CPU's data-cache tag RAM write enable, `rr_e_v`, the FPU's `pend_u`, and in the paths kept of seed 3 a GPU path `gpu_top.bq_avail -> gpu_ta.sfr`, -0.194, the write-channel arbiter). `notim` (the five timing-only macros out as well) gives no area (18,239) and -0.115.

No seed of any config closed in this round (0 of about 20 fits that got through the LAB check: 15 balanced "nofwd", 2 other balanced netlists, 3 with the area CPU; 3 more area-CPU fits were stopped after the first one showed -1.5). Nothing was installed; no kit was made (a kit only for a timing-clean bitstream).

## S.8 Third round (2026-12-18, evening): a closing whole SoC with audio + CD-DA + VMU + 4 pads + AUTOSORT all in

**Result: seed 104 of the "nofwd" balanced CPU closes everything.** 18,203 ALM (98.5 %), 308 M10K, 62 DSP, 21,802 registers; worst setup **+0.005 ns** (slow 85 C; slow 0 C +0.024, fast 85 C +4.718, fast 0 C +5.284), hold +0.295 / +0.239 / +0.133 / +0.090, minimum pulse +0.500 in all four, recovery / removal positive (16 analyses, worst +0.005). Kit `~/pocket-kits/fps15-snd-s104` (`tools/pocket_kit.sh`; `dreamcast.sta.log` in it: "worst slack of 16 analyses: 0.005 ns -> CLEAN"; bitstream md5 of the rbf `eb157234...`). Not installed anywhere. The fit was repeated from scratch (own work area, same inputs): the same rbf byte for byte and the same slacks, and an independent `quartus_sta` on that database with the original sdc gives +0.005 as worst setup (`dq_ir[12]` -> ...; the next paths +0.020, +0.026: a thin margin, as every closure at this fill).

What is in: CPU macros `FPUSHARE FPUOV PREF DIV4 D64K IC_EF FSCHG_SPEC FDIV_ND DC_CONF FPC_SEL FPU_HZQ DQ_PRE IC_ACLS` (the max package minus `BTB FPU_FWD FPU_FWD_Q1 FPST_E`: `IC_EF` and `FSCHG_SPEC` were in it already; the netlist is `~/fps15snd/v2/nobtb_nofwd/sh4_cpu.vqm`, `tools/cpu_vqm.sh` balanced); SoC macros of `tools/fps15snd.env` (`CDDA TA_SPILL PADS=4 PADS_SHARE PADS_PULL PADS_A TRIG_BIN TA_STREAM TA_BINOV TA_NOMIPK TA_EMDLY=3 TA_INTCV TA_MVSKIP`, no `NO_AUDIO`, no `VMU_OFF`, AUTOSORT on), `OPTIMIZATION_TECHNIQUE AREA`, router level MAXIMUM, router effort 3.0, **`FIT_UNCERT=0.4`** (below).

### S.8.1 What made it close

* **`FIT_UNCERT=<ns>` (`tools/pocket_build.sh`)**: the fit runs against a system clock that is tightened by that many ns (`set_clock_uncertainty -setup -add` from the 100 MHz clock to itself, appended to `core_constraints.sdc` for the fitter only; the sdc is put back before `quartus_sta`, so every slack reported is against the real 10 ns, checked: the sdc of the work area is byte-equal to `pocket/target/core_constraints.sdc` and a fresh `quartus_sta` agrees). The fitter keeps working on paths that are nearly met instead of stopping at zero. Without it, 24 seeds of the same netlist (3 stopped at the LAB check): worst setup -0.135 .. -1.944, median -0.47; with `FIT_UNCERT=0.4` 8 seeds: **+0.005 (closed)**, -0.166, -0.192, -0.197, -0.275, -0.365, -0.727, -0.949 (median -0.28). Same RTL and netlist; the effect is a shift of about 0.2 ns, not a different design.
* **`gpu_top`: `wb_req` (= `bq_avail != 0`) is a register `bq_nz` of its own** (`e20d44d6`, `rtl/gpu/gpu_top.sv`): the zero test of the write-back queue's count was the first level of the GPU path of an earlier seed (`bq_avail -> vm_wr_req -> dc_vram_arb sel_g -> g_wr_ready -> the TA's list-word queue -> sfr`, -0.194). Clock-exact by construction (its next value from the terms of `bq_avail`'s: with a pop, non-zero if the count was 2 or more or a beat becomes readable; without, if non-zero or one becomes readable) and checked: an `$error` in the simulation if `bq_nz != (bq_avail != 0)`; `sim/gpun` on 12 captured pictures (`c31 cap13 cap93 chu2_cap60 / 88 / 98 g54 sa1s4.pic1 / pic3 sa1s6 sf3s2 sf3s3`, the max package's TA macros): **clocks (ta, render) and the video memory after the TA and after the render identical** to the tree before the change (`d72478a3`), `late=0`. The seeds 17 .. 108 have it; seed 16 not.
* The seed lottery: seeds 16 - 39 (plain) and 101 - 108 (`FIT_UNCERT=0.4`), 32 seeds in all, 3 of them stopped at the LAB check (1,849 LABs: seeds 21, 25, 32). Worst setup per seed, plain: 16 -1.944, 17 -0.478, 18 -0.794, 19 -0.738, 20 -0.279, 22 -0.135, 23 -0.416, 24 -0.649, 26 -0.651, 27 -0.426, 28 -0.450, 29 -0.494, 30 -0.238, 31 -0.687, 33 -0.570, 34 -0.201, 35 -0.475, 36 -0.242, 37 -0.753, 38 -0.303, 39 -0.676.
* What fails in the plain seeds (worst paths of the failing seeds, `KEEP_PATHS`): the data cache's tag RAM -> hit -> the miss machine (`pf_invd`, `pf_bad`, `st.S_RD`, `kind_fill`, `ub_v`, `ms_a`, `w_p0.en`: in 7 of 16 seeds with path files), the FPU's hazard queue `dq_ir -> hzq_m / hzq_n` (5 / 4), `e.sa2 / e.va -> cf_p_q / cf_l5_q / cf_l2_q` (the `DC_CONF` compares, 3 / 3 / 2), `sh4_fpu_fma pm2 / c_fmaop -> sw3 / ep1` (2), `dc_maple`, `dc_g1 fad -> sbeat`, `gpu_ta sq_v -> sfn`. A flat wall of near-critical paths, none worth a rewrite alone (each rewrite is a new netlist and a new lottery; none was made).

### S.8.2 Verification of the final RTL

BIOS boot, 60 M clocks (`make bios FIPR_SER=1` with the nofwd CPU macros and the SoC macros above; `~/fps15snd/bios_check.sh`): output md5 `45397f9e...` **identical** between the tree before the change (`d72478a3`) and the final one. The CPU netlist is the one of the earlier seeds (no CPU RTL was touched). `tools/max_check.sh` / `fp_stress.sh` not rerun (no CPU RTL change). Not run: hardware (nothing is installed).

### S.8.3 fps of the closing config against the max package (whole-console simulation, `tools/max_games.sh`, 30 M clocks, `NO_AUDIO` as every bench of this document: the audio block costs no clocks in it)

| | max package | **closing nofwd config (seed 104)** |
|---|---|---|
| JSR snapshots 5 / 9 / 13, six pictures (V-blanks) | 11.99 (5 5 / 5 5 / 5 5) | **11.24** (6 5 / 6 5 / 5 5) |
| JSR, first picture of each snapshot, 22 M clocks (`tools/max_bench.sh`) | 11.99 (5 5 5) | 10.58 (6 6 5) |
| ChuChu stage 1 (snap60) | 19.99 (3 V-blanks) | **19.99** (3 3 3 3 3) |
| Sonic Adventure 2 snap54 | 9.99 | 8.56 (7 V-blanks) (S.7.2: the lean base's 8.56) |
| Sonic Adventure 1 snap4 / snap6 | 13.32 / 11.99 | not rerun (the stubs of `/tmp/f100` are gone) |

(The two JSR lines are the two benches of one netlist: the 22 M-clock bench sees only the first picture of each snapshot, the 30 M-clock run six; S.7.2 / S.7.4 now say so.)

### S.8.4 Phase 2: adding the dropped levers back (16 seeds, `FIT_UNCERT=0.4`, 8 at once)

`IC_EF` and `FSCHG_SPEC` are in the closing config already: **what can be added back is `FPST_E`, and it needs `FPU_FWD`** (`sh4_fpu.sv` stops the simulation: "FPST_E needs FPU_FWD"; `FPU_FWD` is the lever of the three that was taken out for area). Whole-console runs (`tools/max_games.sh`, 30 M clocks, six JSR pictures), pictures a second / V-blanks:

| config | JSR (6 pictures) | ChuChu | SA2 snap54 | LABs the fitter needs (seeds) |
|---|---|---|---|---|
| nofwd (closing) | 11.24 (6 5 / 6 5 / 5 5) | 19.99 | 8.56 | 1,840 - 1,849 (seed 104 closes) |
| + `FPU_FWD` | **11.6** (5 5 / 6 5 / 5 5) | 19.99 | 8.56 | **1,855 - 1,859** (seeds 211 - 218: all 8 stop at the LAB check) |
| + `FPU_FWD` + `FPST_E` | 11.6 (5 5 / 6 5 / 5 5) | 19.99 | 8.56 | **1,858 - 1,863** (seeds 201 - 208: all 8 stop at the LAB check) |
| + `FPU_FWD` + `FPU_FWD_Q1` + `FPST_E` ("nobtb") | 11.6 (5 5 / 6 5 / 5 5) | 19.99 | 8.56 | 1,859 at seed 1 (S.7.2), not repeated |
| max package (BTB too) | 11.99 | 19.99 | 9.99 | |

`FPST_E` adds nothing to the picture rate over `FPU_FWD` in these runs (it is -1.1 % CPI, S.7.2); `FPU_FWD` is +3 % pictures a second on JSR. **None of the 16 seeds reaches the timing stage**: the lever costs 10 - 15 LABs that the device does not have (the LAB count varies by +-5 between seeds, never below 1,855). Phase 2 does not close with this area; to get `FPU_FWD` in, about 10 - 15 LABs (100 - 150 ALM) must be found elsewhere (the options of S.5 that are not feature cuts do not return that: S.7.1).

### S.8.5 Still open

* The margin of seed 104 is 5 ps (setup, slow 85 C): every other analysis is above +0.02. Timing-clean for Quartus, hardware not tried.
* `FPU_FWD` (+3 % JSR) does not fit; the max package's BTB neither. `FIT_UNCERT` with a larger value (0.6 - 0.8) was not tried; the closing rate of the nofwd netlist with 0.4 is 1 in 8 (plain: 0 in 24).
* The clock-exact rewrites of the recurring paths (the data cache's tag compare -> miss machine, the FPU's hazard queue) were not made: each is a new netlist and a new lottery, and the gain per path is below the seed noise (+-0.3 ns).
* Not rerun: Sonic Adventure 1 (stubs missing), `tools/max_check.sh` / `fp_stress.sh` (CPU RTL unchanged), hardware.

## S.9 The UseAlpha fix (2026-12-20): the closing seed moves from 104 to 138

`tsp_shade` treated `UseAlpha = 0` as a final override to 255 after the texture combine, so a texel with alpha 0x00 / 0x8C drew solid (Power Stone 2, Display Mode Select font; issue 13). Now a `UseAlpha = 0` vertex carries base alpha 255 into the combine and the texture's own alpha is kept (`sim/gpu/tsp_model.h` the same; a directed case in `tb_tsp`). Checks: `tb_tsp` seeds 1 - 4 (20,000 pixels) 0 errors; `gputn` seeds 1 - 16 with `+walker=1` and `+ta=1`: 30 of 32 pass, the two others (seeds 9, 13) show 0 bytes differ, the bench's own video-underflow flake; BIOS boot, 60 M clocks, output md5 `45397f9e...` identical to the tree before the change.

The change moves the fit lottery: the tree before it closed at seed 104 (now -0.449). 64 seeds (101 - 164, `FIT_UNCERT=0.4`, 8 at once): **seed 138 closes**, 18,231 ALM, 308 M10K, 62 DSP, worst setup **+0.012 ns** (slow 85 C; slow 0 C +0.122, fast 85 C +4.794, fast 0 C +5.353), hold +0.293 / +0.266 / +0.119 / +0.043, minimum pulse +0.500; the best of the others -0.05 .. -0.14 ns. Recorded in `tools/nightly.env`. A thin margin, as every closure at this fill; no kit made and nothing installed (hardware not tried).
