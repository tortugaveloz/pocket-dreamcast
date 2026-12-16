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
