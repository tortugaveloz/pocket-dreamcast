# CPU performance on real Sonic Adventure code (branch `cpu-pipe`)

Where does the CPU lose cycles while Sonic Adventure runs, measured on the RTL itself (not a model of it), and what was done about it.
Everything below is labelled **measured** (cycle counts from the RTL simulation replaying real code), **derived** (arithmetic on measured
numbers) or **estimated** (not measured).

## 1. Method (`tools/replay_*`, `sim/tb_replay.cpp`, `tools/flycast_*`)

1. A patched Flycast (interpreter, cache emulation on, HLE BIOS; patch `tools/flycast_trace.patch`, driver `tools/flycast_capture.sh`) plays
   Sonic Adventure (USA, Rev A) from the BIOS through the title, the memory-card screen, the character select, Station Square and the real-time
   cutscenes. Every N million instructions it writes a **window**: a snapshot (all registers, both register banks, both FPU banks, FPSCR, CCR and the 16 MB
   RAM with the dirty data-cache lines merged in) and the instruction trace of the next 1.2-2 million instructions (PC, opcode, effective address).
   Windows are not opened while the game is in its frame-wait loops (0x8c6420xx, 0x8c6416xx; the loop at 0x8c0517xx is excluded in the analysis).
2. `sim/tb_replay.cpp` runs `sh4_top` (core + 16 KiB operand cache + 8 KiB instruction cache, the real RTL) from that snapshot: a boot stub
   (`tools/replay_stub.py`) restores CCR, the control registers, both banks and FPSCR and ends with RTE into the program. Memory is a flat model with a
   configurable read latency (`+rlat`, clocks to the first beat of a line fill; default 20, SDRAM-like; 2 = nearly free memory). The retired PCs are compared
   with Flycast's trace: **the RTL follows Flycast instruction for instruction** for up to 1.2 million instructions per window (until an interrupt, an
   HLE BIOS call or a hardware poll that the testbench cannot answer; the run then stops: `+stopdiv`).
3. Each clock is classified from the issue stage's own signals (`REPLAY_OBS` block of `sh4_core.sv`, simulation only): issue, or the first
   hazard that holds the instruction at the head of the issue register, or (issue register empty) the open redirect / miss / front-end condition.
   `tools/replay_sum.py` adds windows up, `tools/replay_report.py` lists the hottest instructions, `tools/replay_table.py` the windows with screenshots.
4. The caches start cold in each window (the first 100,000 instructions are skipped), the interrupts of the game are not delivered during a
   window, the real SoC's memory latency under GPU/audio load is not modelled: see 5.

The replay is built in the production configuration (`FIPR_SER = 1`, the default of `dc_sys` / `dc_pocket`: FIPR / FTRV serial on the FMA unit, no dot-product unit); `sim/Makefile` targets `replay` (FIPR_SER = 0) and `replay1` (FIPR_SER = 1).

Windows used for the numbers below: capture `r5` (Station Square, opening cutscene, Chaos 0 cutscene), 129 windows, 19 usable busy ones (the others are
frame-wait loops or stop within a few thousand instructions at an HLE BIOS call), **9.36 million instructions** replayed in the RTL.

## 2. The cycle budget (measured, 9.36 M instructions of busy code, no frame-wait loops)

| cause | `+rlat=20` | `+rlat=2` |
|---|---|---|
| **cycles per instruction (CPI)** | **3.81** | **3.32** |
| issue (one cycle per instruction / micro-op) | 28.9 % | 33.1 % |
| **FPU: the next FP-class instruction waits for the previous one (busy, result, register write)** | **41.5 %** | **47.7 %** |
| data-cache miss (replay, refill; cold caches at the window start, so an upper bound) | 13.4 % | 6.1 % |
| redirect bubbles (mispredicted / unpredicted branch from EX 4.0 %, RTS and JMP/JSR from ISS 0.9 %) | 4.9 % | 5.7 % |
| instruction-cache miss | 5.3 % | 1.0 % |
| load-use (integer) | 2.2 % | 2.5 % |
| decode held (SR/FPSCR writers, FSCHG/FRCHG, SHAD sequences) / fetch queue empty | 1.8 % / 0.5 % | 2.1 % / 0.5 % |
| STC/STS-after-writer (control register) hazards | 0.8 % | 0.9 % |
| everything else (MAC busy, store path full, SHAD, delayed branch, ...) | < 1 % | < 1 % |

(Percentages of all cycles; the table of the 23 causes is in `tb_replay.cpp`; reproduce with `tools/replay_run.sh` and `tools/replay_sum.py`.)

**The CPU is dominated by the FPU's one-operation-at-a-time rule (docs/fpu.md, "Performance")**: every FP-class instruction, including
`fmov` loads, stores and register moves, `fldi`, `lds/sts fpul`, waits until the previous FP-class instruction has completed *and its register write has landed*.
Cycles per instruction by class (measured, `+rlat=20`; the stall part is "FPU busy"):

| class | share of instructions | cycles per instruction | of which waiting for the FPU |
|---|---|---|---|
| FP load (`fmov @Rm+,FRn`, ...) | 9.3 % | 4.7 | 3.4 |
| FP store (`fmov FRm,@-Rn`) | 8.0 % | 4.5 | 3.4 |
| FP register move, fneg, fabs, fldi, flds/fsts | 4.0 % | 6.2 | 4.9 |
| fadd / fsub | 2.4 % | 7.2 | 6.2 |
| fmul | 4.7 % | 7.9 | 6.8 |
| fipr / ftrv (serial on the FMA unit) | 0.9 % | 4.9 | 3.8 |
| fdiv / fsqrt | 0.5 % | 10.7 | 9.7 |
| float / ftrc | 1.7 % | 3.7 | 1.2 (+1.5 waiting for the `lds r,fpul` before it) |
| fcmp/eq, fcmp/gt | 1.1 % | 8.4 | 7.3 |
| `lds/sts fpul`, `lds/sts fpscr` | 2.9 % | 5.0 | 3.1 |
| fschg / frchg | 1.0 % | 5.6 | 4.6 |
| integer instructions (load, ALU, branches, ...) | ~ 63 % | 1.1 - 1.8 | none |

So FP-class instructions are 35 % of the instructions and take about 70 % of the cycles. A single FP load or store occupies the FPU for 3-4 cycles
even if nothing it touches is busy (E stage, start cycle, `busy` registered), which is why the vertex-pack loops (eight `fmov fr,@-r14` and a `pref` per vertex,
code at 0x8c0379e0-0x8c037a4a) run at 3.3 - 5 cycles per instruction.

**Hot code (measured):** 55 % of the busy cycles are in one family of functions at 0x8c0372xx-0x8c0381xx (vertex transform: `ftrv xmtrx,fv0`, `fldi1`, `fdiv` (the 1/w),
`fmul`s, `fadd`s, `fmov` stores of the result into the store queue, 8c0379e0: `float`, `fmul`, seven `fmov` stores, `pref`), then 0x8c639b00-0x8c63a6ff (list handling), 0x8c03ff00.

## 3. Is the CPU the bottleneck of the 25 % real-time figure? (derived, with caveats)

Flycast counts per guest second the instructions executed outside the frame-wait loops and the number of render-done interrupts (`SEC` lines of the capture log):

| seconds of the capture (Flycast, 30 rendered pictures per second in all of them) | instructions outside the wait loops per picture | at CPI 3.81, 100 MHz | at CPI 3.32, 100 MHz |
|---|---|---|---|
| cutscene, the busiest seconds (46-51) | 3.1 M | 118 ms (8.5 pictures/s) | 103 ms |
| the rest of the cutscene and the Chaos 0 scene (seconds 37-45, 52-75) | 1.6 - 2.3 M | 61 - 88 ms | 53 - 76 ms |

Measured on the Pocket: about 6.3 pictures/s (160 ms per picture). **Derived: the CPU alone (this core, 100 MHz, memory at 20 clocks with no contention) already needs 60-120 ms of that
160 ms**, i.e. it is the largest single item but not the only one: the remainder is either memory latency / bandwidth contention from the GPU and audio (the replay's flat memory has none),
or the store-queue/TA path stalling the CPU. **If the FPU stalls (40 %) went away the CPU part would drop to roughly 40-70 ms per picture (estimate).**
The "busy" instruction count includes any polling loop that is not one of the three frame-wait loops (so it is slightly high), and the windows cover only
the cutscenes and the start of the Chaos 0 scene (4 of the 19 windows are from the fight with the HUD: CPI 3.7 - 3.9, FP wait 35 - 50 %).

## 4. What is estimated or unmeasured

* The memory model: flat, fixed read latency, no bus contention; a replay window's caches are cold (the data-cache share is an upper bound; `+rlat=2` bounds the other side).
* Interrupts of the game (vblank, timers, GD-ROM, TA end of list) are not delivered; the busy time of the interrupt handlers is not in the numbers.
* Gameplay proper (Sonic running in a level, enemies): only the Chaos 0 scene was captured; 4 windows are from the fight.
* What the real chip would do on this code (200 MHz, dual issue, FPU pipelined): not simulated; `tools/sh4_timing.py` is still only the estimate of docs/cpu.md 1.2.

## 5. Side findings

* **Bug fixed** (commit fb34a47): the 16-bit slice compare that recognises the on-chip register page `FF00xxxx` lost a carry for `mov.l Rm,@-Rn` from `FF000040`
  (a negative index carries out of the low 16 bits). Sonic's QACR0/QACR1 set-up (`0x8c09e7b2`) uses exactly that, so the store was not treated as an on-chip register
  access. (The BIOS has set QACR before, so it did no visible harm so far.) Test `tests/asm/creg_predec.S`.
* HLE BIOS calls (`0x085b` traps of Flycast's HLE BIOS at 0x8c001006 etc.) and interrupt handlers end a replay window; the tool stops there (`+stopdiv`).

## 6. What was changed: overlapped FP issue (measured on the same 9.36 M instructions)

The measurement of section 2 said the FPU's one-operation-at-a-time rule was 40 % of the cycles, so that is what was changed (`rtl/sh4_fpu.sv`, `rtl/sh4_pkg.sv`
`fp_class` / `fp_flags`, `rtl/sh4_core.sv`):

* Every FP-class micro-op has a class decided at decode: **quick** (FMOV load / store / register move, FNEG FABS FLDI0 FLDI1 FLDS FSTS, LDS / STS FPUL,
  FRCHG FSCHG), **pipelined** (FADD FSUB FMUL FMAC FLOAT FTRC FCMP, single precision, no exception possible) or **exclusive** (FDIV FSQRT FSRRA FIPR FTRV
  FSCA FCNV*, FPSCR transfers, anything with PR = 1 or with exceptions enabled: as before, alone in the FPU).
* Quick and pipelined operations issue back to back. The issue stage checks a **scoreboard** (`pend`: one bit per physical FPR, one for FPUL; set at issue,
  cleared when the write lands; a flush clears the entries of the operations it kills) for read-after-write and write-after-write, and a **write calendar**
  (`cal`: the single FPR write port is promised at issue for the clock the result lands: FP load issue + 3, quick result + 2, FMA + 8, FLOAT / FTRC + 5).
  Exclusive operations wait for an idle FPU (no pending writes) and block younger FP instructions until they are done.
* A pipelined FCMP writes T in the clock after E (BT / BF behind it issue one clock earlier).
* The FMA / FLOAT units now start in E (they take operands straight from the read-port register `qr`; FMAC reads FR0, FRm, FRn on ports 0, 1, 2): one clock less
  latency (FADD / FMUL 10 -> 9, FLOAT / FTRC 14 -> 12 per dependent iteration) and no second operand register. A flush in the clock of the start cannot reach
  the units; the operation is dropped by its tag (`ft_v`, `mt_v`) and, as before, nothing is issued behind a load in E (`h_mf & e_ld`).
* FP loads, stores and FPUL transfers no longer count as "irreversible starts" for that rule (they are plain memory / control-register micro-ops).

Result (`tools/replay_run.sh`, same windows, same instructions, the RTL still follows the Flycast trace):

| | before (5b1676e) | after | change |
|---|---|---|---|
| CPI, `+rlat=20` | 3.809 | **3.007** | -21.1 % cycles |
| CPI, `+rlat=2` | 3.324 | **2.511** | -24.5 % cycles |
| FP stalls (all kinds) | 41.5 % of cycles (14.8 M cycles) | 25.2 % of cycles (7.1 M cycles: -52 %) | |
| FP load / store / move: cycles per instruction | 4.7 / 4.5 / 6.2 | 2.0 / 2.1 / 3.9 | |
| FMUL / FADD: cycles per instruction | 7.9 / 7.2 | 4.8 / 5.5 | |
| FCMP/GT: cycles per instruction | 8.4 | 8.3 | (waits on its operands, which are mostly just computed) |
| (the same with `FIPR_SER = 0`, the dot-product unit: CPI at `+rlat=20` / `+rlat=2`) | 3.715 / 3.229 | 2.923 / 2.426 | -21.3 % / -24.9 % |

What is left of the FP stalls (percent of the new cycles, FIPR_SER = 1): an exclusive operation in flight 11.8 % (FDIV / FSQRT, serial FTRV / FIPR, FSCA), operands still being
written (dependent FP chains, FMA latency 9) 11.2 %, exclusive operation waiting for older writes 1.0 %, write slot taken 0.4 %.

`tools/bench_fp.sh` (cycles per iteration of a loop with the operation, dependent chain), before -> after: FADD / FMUL / FMAC 10 -> 9, FLOAT + FTRC 14 -> 12, FDIV 32 -> 32, FSQRT 31 -> 31,
FIPR 12 -> 12, FTRV 15 -> 15 (FIPR_SER = 0; 23 / 26 and unchanged with FIPR_SER = 1), FMOV load + store 9 -> 9. `tools/bench.sh` (integer kernels) is unchanged.

Verification (all on the final RTL unless noted): `tools/regress.sh` (full set of system tests, random integer and FP programs vs qemu / ISS, FP directed tests): pass;
`tools/diff_fp.sh` (new): 1,000 random FP programs with many quick operations between arithmetic (`FPMIX=q`), plain, with data / bus waits, with caches, run on the old and the new RTL:
the dumps (FR0-FR15, FPUL, T, FPSCR flags) are identical (the FPSCR *cause* field is the flags of the operation that completed last: with overlapped results that is not always the
last in program order; the accumulated flag bits are identical); mutation harness `tools/fpu_ovl_mutations.txt` (10 mutations, `tools/mutate.sh`, test `fpd`): see the end of this file.

Tried or measured and not done: a radix-2 divider doing two iterations per clock (FDIV 32 -> 20 cycles) is +160 ALMs and misses 100 MHz by 1.9 ns (unit fit, seed 1: 467 ALMs, -1.90 ns);
a result bypass from the FPR write port to the issue-stage read (one clock less per dependent FP operation, est. 2 % of cycles) needs about 150 ALMs; dynamic branch prediction: 83 % of the
EX redirects are forward BT / BF that are taken (BF forward 78 % taken, BT forward 67 %), but a predicted-taken branch still costs 2 bubbles, so the gain is about 0.4 % of cycles.

## 7. What is left (estimates from the same replay, none built)

| idea | est. gain (cycles) | cost |
|---|---|---|
| exclusive operations (FDIV, serial FTRV / FIPR, FSCA) no longer block independent younger FP operations (11.8 % of the cycles wait for one in flight) | up to 3 % | write-port arbitration for their variable-time results, read-port sharing with the FIPR / FTRV sequencer; hard |
| FMA / FLOAT latency one clock less (9 -> 8, 5 -> 4) | about 1.3 % per clock on dependent FP chains | operand unpack merged into the multiplier input stage; 100 MHz timing |
| bypass of the FPR write port into the issue-stage read (a reader issues in the clock the value lands) | about 2 % | about 150 ALMs; the `iss` path gets longer (it is the CPU's critical path: `ib0.v / pend -> iss -> qc`) |
| FDIV / FSQRT in 16 clocks instead of 29 (radix 4) | about 1.8 % | +150 ALMs; two radix-2 steps per clock misses 100 MHz by 1.9 ns |
| FLOAT right behind `lds r,fpul` (forward the LDS data into the FLOAT unit) | about 0.9 % | one more mux level on the FLOAT unit's input |
| FSCHG / FRCHG without blocking decode (speculative SZ at decode, undone on a flush) | about 1 % | decode state to undo |
| dynamic prediction of forward BT / BF (taken 67-78 %) | about 0.4 % | a table, a taken branch still costs 2 bubbles |
| data-cache misses (13 % with cold caches, 6 % at 2 clocks of latency), instruction-cache misses (5 %) | up to 10 % | cpu-mem's area |

Dual issue of an LS and an EX instruction (the most common pair in the replay: loads and ALU / moves are 40 % of the instructions) is the only way to take the 1.07 issue clocks per instruction (36 % of
the cycles) down, and needs two more register-file read ports, a second decode / issue path and a second pair of write ports: not feasible in the area and at 100 MHz.
