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

