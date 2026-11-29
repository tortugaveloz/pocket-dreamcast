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

Windows used for the numbers below: capture `r5` (Station Square, opening cutscene, Chaos 0 cutscene), 129 windows, 19 usable busy ones (the others are
frame-wait loops or stop within a few thousand instructions at an HLE BIOS call), **9.36 million instructions** replayed in the RTL.

## 2. The cycle budget (measured, 9.36 M instructions of busy code, no frame-wait loops)

| cause | `+rlat=20` | `+rlat=2` |
|---|---|---|
| **cycles per instruction (CPI)** | **3.71** | **3.23** |
| issue (one cycle per instruction / micro-op) | 29.7 % | 34.1 % |
| **FPU: the next FP-class instruction waits for the previous one (busy, result, register write)** | **40.0 %** | **46.1 %** |
| data-cache miss (replay, refill; cold caches at the window start, so an upper bound) | 13.8 % | 6.2 % |
| redirect bubbles (mispredicted / unpredicted branch from EX 4.1 %, RTS and JMP/JSR from ISS 1.0 %) | 5.1 % | 5.8 % |
| instruction-cache miss | 5.5 % | 1.0 % |
| load-use (integer) | 2.3 % | 2.6 % |
| decode held (SR/FPSCR writers, FSCHG/FRCHG, SHAD sequences) / fetch queue empty | 1.9 % / 0.5 % | 2.1 % / 0.5 % |
| STC/STS-after-writer (control register) hazards | 0.8 % | 0.9 % |
| everything else (MAC busy, store path full, SHAD, delayed branch, ...) | < 1 % | < 1 % |

(Percentages of all cycles; the table of the 23 causes is in `tb_replay.cpp`; reproduce with `tools/replay_run.sh` and `tools/replay_sum.py`.)

**The CPU is dominated by the FPU's one-operation-at-a-time rule (docs/fpu.md, "Performance")**: every FP-class instruction, including
`fmov` loads, stores and register moves, `fldi`, `lds/sts fpul`, waits until the previous FP-class instruction has completed *and its register write has landed*.
Cycles per instruction by class (measured, `+rlat=20`; the stall part is "FPU busy"):

| class | share of instructions | cycles per instruction | of which waiting for the FPU |
|---|---|---|---|
| FP load (`fmov @Rm+,FRn`, ...) | 9.3 % | 4.5 | 3.2 |
| FP store (`fmov FRm,@-Rn`) | 8.0 % | 4.5 | 3.4 |
| FP register move, fneg, fabs, fldi, flds/fsts | 4.0 % | 5.6 | 4.3 |
| fadd / fsub | 2.4 % | 7.2 | 6.2 |
| fmul | 4.7 % | 7.6 | 6.5 |
| fipr / ftrv | 0.9 % | 4.2 | 3.2 |
| fdiv / fsqrt | 0.5 % | 7.4 | 6.4 |
| float / ftrc | 1.7 % | 3.7 | 1.2 (+1.5 waiting for the `lds r,fpul` before it) |
| fcmp/eq, fcmp/gt | 1.1 % | 8.4 | 7.3 |
| `lds/sts fpul`, `lds/sts fpscr` | 2.9 % | 5.0 | 3.1 |
| fschg / frchg | 1.0 % | 4.3 | 3.3 |
| integer instructions (load, ALU, branches, ...) | ~ 63 % | 1.1 - 1.8 | none |

So FP-class instructions are 35 % of the instructions and take about 68 % of the cycles. A single FP load or store occupies the FPU for 3-4 cycles
even if nothing it touches is busy (E stage, start cycle, `busy` registered), which is why the vertex-pack loops (eight `fmov fr,@-r14` and a `pref` per vertex,
code at 0x8c0379e0-0x8c037a4a) run at 3.3 - 5 cycles per instruction.

**Hot code (measured):** 55 % of the busy cycles are in one family of functions at 0x8c0372xx-0x8c0381xx (vertex transform: `ftrv xmtrx,fv0`, `fldi1`, `fdiv` (the 1/w),
`fmul`s, `fadd`s, `fmov` stores of the result into the store queue, 8c0379e0: `float`, `fmul`, seven `fmov` stores, `pref`), then 0x8c639b00-0x8c63a6ff (list handling), 0x8c03ff00.

## 3. Is the CPU the bottleneck of the 25 % real-time figure? (derived, with caveats)

Flycast counts per guest second the instructions executed outside the frame-wait loops and the number of render-done interrupts (`SEC` lines of the capture log):

| seconds of the capture (Flycast, 30 rendered pictures per second in all of them) | instructions outside the wait loops per picture | at CPI 3.71, 100 MHz | at CPI 3.23, 100 MHz |
|---|---|---|---|
| cutscene, the busiest seconds (46-51) | 3.1 M | 115 ms (8.7 pictures/s) | 100 ms |
| the rest of the cutscene and the Chaos 0 scene (seconds 37-45, 52-75) | 1.6 - 2.3 M | 59 - 85 ms | 52 - 74 ms |

Measured on the Pocket: about 6.3 pictures/s (160 ms per picture). **Derived: the CPU alone (this core, 100 MHz, memory at 20 clocks with no contention) already needs 60-115 ms of that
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
