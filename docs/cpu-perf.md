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


---

# Memory side (branch `cpu-mem`)

# CPU memory system: what it costs on Sonic Adventure, and what to change (branch `cpu-mem`)

Section 1 is the measurement of the memory side (2026-11-30). The later sections are the changes and their numbers.

## 1. Measurement

### 1.1 Method

* **Trace.** A Flycast (STRICT_MODE: instruction interpreter, cache emulation) patched to write the CPU's address trace
  (`tools/cpuperf/flycast_trace.patch`: every instruction fetch with its opcode, every load / store with its size and, for stores, the low 16 bits of the data,
  store-queue PREFs, OCBI / OCBP, Holly interrupts, so that CCR.OCI writes, the operand-cache address-array stores and the GD-DMA end that
  pulses `oc_inv` can be replayed). Sonic Adventure (USA Rev A) was driven with keystrokes to Station Square (the opening cutscene, 3D in real time) and the Chaos 0
  fight (the first level with the HUD: control of Sonic; the stick held right in the second window). Four windows of 50 M instructions each
  (`cut1`, `cut2`, `fight1`, `fight2`; 0.2 s of the console's time, 6-7 rendered frames).
* **Idle loops removed.** About 70-80 % of the instructions of a window are the game waiting: the main loop's poll at `0x8c642058`
  (`jsr @r2` through a callback, `tst`, `bf`) and the flag wait at `0x8c051794` (`mov.l @r4,r2; cmp/pl; bt`). On the real console the CPU idles there for most of
  the frame; on the Pocket (a few times slower) it does not. `tools/cpuperf/filt.py` drops every block of 20,000 instructions that visits fewer than 300
  distinct PCs. What is left, the **busy code**: 2.2 M instructions per rendered frame (fight), 13.1 M / 6 frames in `cut1`, 9.2 M / 6 in `cut2`.
* **Models** (C++, `tools/cpuperf/`): `memtrace` = miss rates of the current caches and of variants (sets, ways, LRU, prefetch);
  `memtime` = a timeline: one instruction a cycle + the integer pipeline's penalties (load-use 1, taken branches 1-4 by kind, mispredicted
  backward branch 3) + the memory side with the latencies of 1.2 + the write buffer as a queue in time. **Not modelled: the FPU
  (FTRV / FIPR at 26 / 23 cycles with `FIPR_SER=1`, FDIV, FSQRT, dependent FP chains), multiplier latencies, interrupt entries.** The busy code is 33 % FP instructions
  (loads and stores of FRs included: 1.4 M `FMOV` loads per 16 M instructions), FTRV 5.6 per 1000, FIPR 2.5 per 1000. So the CPI below is a lower bound and the memory share an upper bound
  (stalls of a miss and of the FPU can overlap).
* **Calibration against the RTL** (`tests/cpuperf/memlat.S`, `sim/soc` `make cm FIPR_SER=1`, `tb_cm.cpp`, `tools/cpuperf/analyze_ml.py`): the same loops as synthetic traces
  (`gen_micro.py`) through `memtime` give the RTL's cycles per iteration within 0.2: hit loop 7, sequential misses 42, new row 46, store + miss 53, uncached 30, eight stores 32, miss behind independent work 45.

### 1.2 What the RTL does (`dc_sys`: core + caches + SDRAM controller + chip model; cycles of 10 ns)

| | cycles | how |
|---|---|---|
| hit loop: `mov.l @r4,r0; add r0,r1; add r6,r4; dt r5; bf` | 7 | 5 instructions, load-use 1, backward `bf` 1 |
| data miss, next line of an open row | **+35** (iteration 42) | miss seen in MEM at 0; `d_rd_req` at +2; SDRAM READ commands at +6 .. +21; **first 64-bit beat at +15, then one every 4 (16-bit bus)**; last beat +27, `hold` drops +28; the replayed load retires +36 |
| data miss, new row in the bank | +39 | PRECHARGE + ACTIVATE |
| data miss with a store just before | +46 (iteration 53, 8 of the store) | the miss waits for the write buffer (8 entries), the output register and dc_top's queue (`rd_ready` needs `wq_n == 0`), then the SDRAM write |
| instruction line fill (straight-line code, 4 KiB of NOPs) | **+25.6 per line** (5,328 cycles for 128 lines + 2,048 NOPs against 2,057 warm) | request at +3, burst of 16 words |
| uncached load of RAM (P2) | +23 | one 64-bit read |
| stores (write-through, no coalescing) | **one every 3.75 cycles** (8 stores to one line: 32 cycles) | each 32-bit store is one 64-bit write beat = 4 SDRAM words, 4 cycles on the data bus, whether 4 or 32 bits of it are used |
| store queue: 8 words + PREF | 16 per burst (11 instructions) | |

Of the 35 cycles of a data miss, 9 are the SDRAM's command-to-data latency, 16 the line (16 words of 16 bits) and about 10 the pipeline: the miss is found in MEM, the load and everything behind it is flushed, and after
`hold` drops the load is fetched again from the instruction cache and goes through the 7 stages. The 8-byte beats arrive every 4 cycles, so **a critical-beat-first restart would save on average 6 cycles (0 to 12)**.

### 1.3 Results: busy code of the four windows (model, cycles per 1000 instructions)

Gameplay = `fight1` + `fight2` (27.0 M busy instructions), cutscene = `cut1` + `cut2` (22.3 M).

| | gameplay | cutscene |
|---|---|---|
| loads / stores / SQ words, % of instructions | 27.1 / 13.8 / 4.2 | 26.1 / 14.4 / 7.5 |
| taken branches, % of instructions | 8.4 | 7.9 |
| operand-cache load misses per 1000 instructions (16 KiB direct mapped, now) | 14.9 (5.5 % of loads) | 15.5 (6.2 %) |
| instruction-cache line fills per 1000 instructions (8 KiB direct mapped, now) | 14.7 (4.7 % of requests) | 8.9 (2.5 %) |
| modelled CPI without FPU stalls: now / ideal memory | **2.35 / 1.26** | 2.29 / 1.25 |
| of which: data misses / instruction misses / waits for the write buffer / store-queue bursts / write buffer full | 552 / 385 / 58 / 70 / 19 | 683 / 100 / 40 / 120 / 6 |

**The memory side is 46 % of the modelled cycles of the busy code (an upper bound, see 1.1) and about 38 % once a rough FPU term is added.**
It is in the data misses (23 %), the instruction misses (16 % in gameplay) and the store queues (3-5 %).

Where it comes from:

* **Data misses are capacity misses on streams.** 16 KiB DM 14.9 per 1000 instructions; 2-way 11.7; 4-way 10.5; 32 KiB DM 11.9; 32 KiB 2-way 9.6; 64 KiB DM 10.1; an infinite cache (the compulsory misses
  plus the lines the game invalidates) 1.8. The game walks arrays much larger than any cache we can build (the vertex source, the scene lists: 0x0c030000, 0x0c7a0000, 0x0c900000-0x0c91ffff ...), and
  the top 20 load-PC blocks give 35 % of the misses. **A bigger cache helps little (32 KiB 2-way: -36 % of the misses); a next-line prefetch on a miss and on the first hit of a prefetched line (tagged) removes -38 % of
  them from the 16 KiB DM cache, -56 % from a 2-way, with 1.4x the fills** (memtrace "tagged next-line pf").
* **Instruction misses are conflicts.** 8 KiB DM 14.7; 16 KiB DM 7.6; **8 KiB 2-way 6.8**; 16 KiB 2-way 4.0; 32 KiB 2-way 2.8. The ten worst lines are pairs 0x8c6056xx / 0x8c6556xx (the same sets, 320 KiB apart: two
  routines that call each other ping-pong in a direct-mapped cache). Next-line prefetch on a miss: 9.9 (8 KiB), 4.9 (16 KiB); a two-line stream buffer 7.2.
* **Stores**: 4 cycles each on the bus, 25 % of the stores hit the beat of the previous one; the write buffer is full for 2 % of the cycles, loads wait for the drain 2.5 %.
* Window `cut1` is almost pure streaming (4.9 data misses per 1000 instructions of the whole window, 18.6 of the busy part).

Model, cycles of the busy code (all four windows; 49.3 M instructions, CPI 2.317 now):

| change | cycles | note |
|---|---|---|
| ideal memory | -45.5 % | limit |
| operand cache 32 KiB 2-way | -9.3 % | +16 M10K |
| operand cache 16 KiB 2-way | -5.5 % | same M10K |
| instruction cache 16 KiB 2-way | -9.5 % | +7 M10K |
| instruction cache 16 KiB DM (`ICACHE16`) | -6.3 % | +7 M10K |
| next-line prefetch for instructions (free bus) | -4.4 % | |
| critical beat first (-6 on a data miss) | -4.1 % | |
| data miss path 8 cycles shorter | -5.4 % | |
| no wait for the write buffer before a miss (upper bound) | -2.2 % | |
| write entries of 2 cycles (a one-word store needs 2 SDRAM words) | -2.0 % | |
| stores to one beat merged in the buffer | -0.6 % | |
| both | -2.1 % | |
| write buffer 16 entries | -0.3 % | |

(8 KiB 2-way instruction cache: not in the timeline run; by the miss count (6.8 against 14.7 per 1000) it is worth about -8 %, the 16 KiB 2-way's -9.5 % being 4.0.)

### 1.4 Is the CPU the bottleneck of Sonic on the Pocket?

The busy code is 2.2-2.3 M instructions per rendered frame (gameplay and cutscene alike; the game renders at 30 Hz). At the modelled CPI of 2.3 (without the FPU) that is 5.1 M cycles = 51 ms; with a rough
FPU term (FTRV 145 + FIPR 58 per 1000 instructions, no dependent chains) about 6-7 M cycles. The Pocket shows 133 ms per frame (6.3-7.5 pictures per second): **the CPU instruction stream, with its memory stalls, explains about half of the
frame time, not all of it.** The rest is either stalls this model has no term for (FPU dependencies, fetch bubbles, the TA's back-pressure on the store queues, GD / interrupt traffic) or time the CPU spends
waiting for the GPU (the idle loops above run while the render and the vertical sync finish). This needs one measurement on the real design: the share of cycles the CPU is in the poll loops at 0x8c642058 / 0x8c051794
(a counter in simulation, or the retired-instruction counter of the old DBG_PERF build compared with the busy instruction count above).

## 2. Changes (branch `cpu-mem`)

All of them are in `rtl/sh4_mem.sv`, `rtl/sh4_top.sv` and `rtl/mem/dc_sdram.sv`; none touches the core, the decoder or the FPU.

| # | change | what it does | cost |
|---|---|---|---|
| 1 | **instruction cache 2-way** (`sh4_icache` `IWAYS`/`ISETB`, default 2 x 128 sets = 8 KiB; macro `ICACHE16` = 2 x 256 sets = 16 KiB) | LRU (one bit a set, a RAM), an invalid way first; misses of two routines that share sets disappear (t10 below) | standalone sh4_top +37 ALMs, +3 M10K (16 KiB: +7 more) |
| 2 | **early release of a line fill** (`er`) | the replayed load is fetched again when three of the four beats are in: it reaches MEM 8 clocks later, the last beat 4 clocks after the third; if the line is still busy the load just misses again | ~0 |
| 3 | **a read starts at once when nothing is waiting for the bus** | S_WAIT skipped (1 clock) | ~0 |
| 4 | **two-clock stores** (`dc_sdram`) | a write beat sends only the words that have a byte enable (a 32-bit store 2 clocks of the 16-bit bus, a byte 1; a store-queue beat 4) | ~20 ALMs |
| 5 | **tagged next-line prefetch** for the operand cache (main RAM) | a demand fill and the first hit on a line that a prefetch brought name the next line; it is read if the write buffer is empty and the line is not in a second copy of the tag RAM; the core keeps running meanwhile (hits to other lines are served); a load that misses meanwhile is queued and fetched when the prefetch ends (or dropped if the prefetch brought its line); an instruction-fetch miss goes first on the read channel | +1 M10K x 2 (second tags, one bit a line), ~100 ALMs |

Details and rules of 5 (the best-effort rules are what makes it safe): its victim line is invalidated before the first beat; the line is made valid at the last beat only if nothing happened to it
meanwhile (a store or OCBI to the line, a beat lost to a store that wanted the data port in the same clock; a store or OCBI that read the tags before the last beat and commits right after it
invalidates the line again). `oc_inv` / `CCR.OCI` wait for the prefetch like for a demand fill, and a prefetch does not start while one is pending. The prefetch never goes outside `0x0C000000-0x0FFFFFFF`.

### 2.1 Cycles (RTL, `tests/cpuperf/memlat.S`, `sim/soc` `make cm`; cycles per iteration of each loop)

| test | before (5b1676e) | now |
|---|---|---|
| t1 hit loop (7 instructions' worth) | 7.0 | 7.0 |
| t2 load, a new line each time (rows open) | 42.4 | 37.2 |
| t3 load, a new row each time (stride 4128: the prefetch is useless and costs) | 46.5 | 61.2 |
| t4 store, then a load that misses | 52.9 | 39.3 |
| t6 uncached load | 30.3 | 29.2 |
| t7 eight stores to one line | 32.8 | 16.3 |
| t8 store queue: 8 words + PREF | 16.0 | 16.0 |
| t9 miss behind four independent instructions | 45.4 | 37.3 |
| t10 two routines 8 KiB apart called in turn | 163.7 | 50.0 |
| t11 a stream of loads, one line (8 words) an iteration | 62.6 | 37.2 |
| t5 4 KiB of straight-line code, first call (128 line fills) | 5,328 | 5,350 |

The one loss is t3: with a stride that never uses the next line, every miss is followed by a useless 25-clock prefetch that the next miss has to wait for (+15). On the Sonic traces
the prefetched line is used 71 % of the time (memtrace), so the model still gains 5.5 % (gameplay) and 9 % (cutscene) from it, with the bus held by the prefetch accounted for.

### 2.2 Model, busy code of Sonic (`tools/cpuperf/memtime`, same method as 1.1; CPI without FPU stalls)

| | gameplay (27.0 M instr) | cutscene (22.3 M) |
|---|---|---|
| before | 2.349 | 2.279 |
| now (all of the above) | **1.924 (-18.1 %)** | **1.895 (-16.9 %)** |
| of that, the prefetch | -5.5 % | -9.1 % |
| ideal memory (limit) | 1.269 | |

What remains in the memory side (gameplay, cycles per 1000 instructions): data misses 333, instruction misses 195 (the prefetch holds the bus), store-queue bursts about 70, waits for the write buffer 25.
Ideas that the model values and that were not built: D 16 KiB 2-way (-6.3 % more; the way select would sit in front of the load data path), I 16 KiB 2-way (-3.6 %: macro `ICACHE16`, built as a fit variant),
critical-beat-first (-2.9 %, needs the SDRAM controller to reorder a burst), a replay path 8 clocks shorter (-3.9 %: the core, `rh_r` / `rp_wait` / the refetch pipeline, not the memory), prefetching two or three lines ahead (worse: +3 / +7 %).

### 2.3 Verification

* `tools/regress.sh` (FIPR_SER=1) before the prefetch: pass; the prefetch is on in the test builds at every address (`-DPF_ALL`, `sim/Makefile`; main RAM is at `0x0C000000` only in the system): `tests/asm` cache group, 650 random
  integer programs with `+cache` and latencies (seeds 2001-2200, 3001-3150, 4001-4150, 5001-5100), 100 random FP programs with `+cache`: all match. Bugs found by these on the way (all fixed): the prefetch's victim invalidation
  swallowing a store's data-array update, a store committing in the clock after the last beat (stale line), a comment that swallowed `tag_wd`.
  A shadow-memory check (`-DPF_DEBUG`, in `sh4_mem.sv`) compares every hit and every fill with the committed stores.
* `sim/mem` `tb_sdram` seeds 1-6 PASS with the two-clock stores; `tools/sys_smoke.sh` seeds 1-8 PASS (dc_sys: the SDRAM controller, the chip model, GPU, sound, with the prefetch on).
* Directed: `tests/asm/icache2.S` (2-way LRU behaviour through patched code at three aliasing addresses); the existing cache tests (cacheocbp1, cacheoci1, cacheaa1: the DMA / array flush paths).
* Mutations (`tools/mutations.txt`, 7 for the instruction cache, 5 for the prefetch; `tools/mem_mutations.txt`, 5 for the write skipping): see the results in 2.5.

### 2.4 Fits (whole system, `tools/pocket_build.sh`, real AICA, FIPR_SER=1, router MAXIMUM, `quartus/pocket.sdc`)

Standalone `sh4_top` (FIPR_SER=1, OBS=0, top.sdc, seed 1): `sound` 5b1676e 5,742 ALMs / 39 M10K, setup +0.65; the I-cache 2-way 5,779 / 42 (+37 ALMs, +3 M10K), the final tree
(with the prefetch, the second tag RAM, the write skipping is in dc_sdram) 5,816 / 44 (+74 ALMs, +5 M10K), setup +0.39 (the fits close; the margin is thin).

| tag | what | seeds | ALMs | M10K | worst slack (all 16 analyses), clean ones |
|---|---|---|---|---|---|
| cm1 (32001-4) | I-cache 2-way + early hold release | 4 | 17,550 - 17,976 | 228 | **+0.088 (s32002, kit `~/pocket-bitstreams/dreamcast-cm1-s32002`)**; -0.040, -0.276, -0.327 |
| cm2 (33001-8) | + two-clock stores + prefetch (commit 1672f57) | 8 (33001-3 were killed by the machine's memory pressure, not by timing) | 18,087 - 18,154 | 230 | **+0.114 (s33004, kit `~/pocket-bitstreams/dreamcast-cm2-s33004`)**, +0.061 (s33007, no kit); -0.143, -0.097, -0.535 |
| cm2x (34001-4) | cm2 with `ICACHE16` (16 KiB 2-way I-cache) | 4 | 18,033 - 18,142 | 236 | **+0.036 (s34004, kit `~/pocket-bitstreams/dreamcast-cm2x-s34004`)**; -0.482, -0.314, -0.059 |
| cm3 (35001-8) | final tree (cm2 + a read starts at once, prefetch limited to RAM) | 8 | 18,051 - 18,150 | 230 | none closes (-0.057 .. -0.914); the worst paths are the ORA RAM's write enable (`m.v` -> `ocram`), the I-cache tag RAM -> fetch queue and `rs_flash` -> `dc_sdram` expander, i.e. mostly old logic: seed luck at 98 % |

The whole system is at 98 % of the ALMs now (it was 95 % in cm1): the prefetch and the write skipping cost about what the standalone fit says (+37 ALMs for the instruction cache, ~+40 for
the rest of the CPU, ~+30 in dc_sdram); the rest of the growth between cm1 and cm2 is the fitter packing a fuller device. Closure is the limit: expect 1 seed in 4 at this fill.
Kits carry no boot ROM image (the SD already has `dc_boot.bin`). Not measured on the Pocket.


### 2.5 Mutations and what was not caught

`tools/mutate.sh` on the instruction cache and the prefetch (`tools/mutations.txt`): victim always way 0, victim = most recently used, LRU bit not updated on a hit, fill data written to way 0 only, tag written to the other way,
the data of the answer taken from the wrong way, the prefetch's store-beat collision ignored, a store to the prefetched line ignored, the victim not invalidated, a spoiled line made valid:
**all caught except two**: `icache_ici_one_way` (ICI invalidating one way only: `tests/asm/icache2.S` was extended to patch all three functions before the ICI and still does not see it; not understood, the way holding the
patched function at that point may be way 0), and `dcache_pf_start_with_writes_pending` (a prefetch that starts with stores still in the write buffer: 100 random programs with `+cache` do not hit the window).
`tools/mem_mutate.sh`: the 5 new mutations of the two-clock stores: 2 caught, 3 not (`tb_sdram` reads back too few of the partially written words to see a skipped word; the system tests and the micro-benchmark t7 exercise
the path: t7 writes 32-bit stores and `sys_smoke` runs full programs through it, all pass).
`tools/regress.sh quick` (FIPR_SER=1) on the final tree: REGRESSION PASS; `tools/sys_smoke.sh` seeds 1-4: PASS.


---

# Merge of `cpu-pipe` and `cpu-mem` (branch `cpu-merge`)

The two branches touch disjoint files (pipe: `sh4_fpu`, `sh4_core`, `sh4_pkg`; mem: `sh4_mem`, `sh4_top`, `dc_sdram`); the merge had no RTL conflict. Replay of the same 19 windows (9.36 M instructions of busy Sonic code,
the flat-memory replay of section 1 above, FIPR_SER = 1; the replay sees the caches and the 2-clock-store-free bus of `tb_replay`, not the SDRAM controller):

| tree | CPI, 20 clocks | CPI, 2 clocks | sh4_top ALUTs (synthesis, whole Pocket build) |
|---|---|---|---|
| `sound` 5b1676e | 3.809 | 3.324 | 7282 |
| `cpu-pipe` (overlapped FPU) | 3.007 | 2.511 | 7698 (+416) |
| merged, everything | **2.713 (-28.8 %)** | 2.371 (-28.7 %) | 7948 (+666) |
| merged, no prefetch (`NOPF=1` in `tools/pocket_build.sh`, macro `NOPF`) | 2.825 (-25.8 %) | 2.445 (-26.4 %) | 7703 (+421) |
| merged, no pipelined FP arithmetic (`NOPIPE`, experiment: only the quick FP operations overlap) | 3.135 | | |

Cycles lost per ALUT saved (replay): the next-line prefetch gives 4.0 % (20 clocks) / 3.1 % (2 clocks) of the cycles for 246 ALUTs (all in `sh4_dcache`: 694 -> 448), i.e. 0.014 % per ALUT; the pipelined FP
arithmetic gives 13.5 % for roughly 100 ALUTs (0.1 % per ALUT or better); the whole overlap 21 % for 416 (0.05 %); the 2-way instruction cache, the early release and the 2-clock stores cost 5 ALUTs in sh4_top
and about 30 in `dc_sdram` together. So the prefetch is the one piece worth cutting for area (the memory-side model of `cpu-mem` gives it 5.5-9 % on the SDRAM controller's real timing, the flat replay 3-4 %).

Fits of the merge (whole Pocket build, FIPR_SER = 1, real AICA, router MAXIMUM; worst slack of the 16 analyses; "full" = prefetch on, "nopf" = `NOPF=1`):

| tag / seed | tree | ALMs | worst slack | worst path |
|---|---|---|---|---|
| mg1 51001 | full | 18,222 (99 %) | -0.558 | GPU `isp_tile` `w_seg -> w_y` |
| mg3 52001 | nopf | 18,152 | -0.469 | FPU `st -> pend` (fixed: the scoreboard is cleared by the loads' / quick / pipelined writes only) |
| mg6 55001 | nopf | 18,152 | -0.022 | GPU `tsp_tcache` (0 C only; 85 C clean) |
| mg7 55002 | full | 18,242 (99 %) | -0.468 | |
| mg8 56001 | nopf | 18,156 | -0.702 | `tv_p`, `e.fcl -> FMA in1` (fixed: registered E-stage selects `e.fxq / fsf / fsm`) |
| mg9 57001 | nopf | 18,209 | -0.345 | |
| mg11 59001 | nopf (final RTL) | 18,179 | -0.284 | integer `e.vba -> m.t_val` (not changed here) |
| mg12 59002 | nopf (final RTL) | 18,189 | -0.267 | |
| mg13 60001 | nopf (final RTL) | 18,153 | -1.870 | |

The full merge fits the device (18,222 - 18,242 ALMs of 18,480, 99 %); without the prefetch about 70 ALMs less. Closure is the problem, as for either branch alone: the failing paths are the GPU's, the CPU's integer
write-back paths (`e.vba / m_p0.data -> m.t_val`) and the instruction-cache RAM's write enable, not the FPU after the two timing fixes above.

Later seeds of the final RTL (nopf): 61001 18,170 ALMs -0.132; 62001 18,133 -0.405; 63001 18,153 -0.010; 64001 18,209 -0.342; **64002 18,168 ALMs (98 %), +0.029 ns, all 16 analyses >= 0: kit `~/pocket-bitstreams/dreamcast-merge-s64002`**
(RTL commit bee3f5b, `NOPF=1`). One clean seed in 9 of the final RTL (2 seeds of the earlier RTL variants were within 0.03 ns). With the prefetch (full merge) two seeds were run, 99 %, -0.56 / -0.47: no clean one.
Verification on the final RTL: `tools/regress.sh quick` FIPR_SER = 0 and 1 pass, `tools/sys_smoke.sh` seeds 1-6 pass (prefetch on in that simulation), `diff_fp` (mix p / qf, 250 programs vs the one-at-a-time FPU) identical,
`irq_fp` and `fpovl1` pass; the NOPF build: tests/asm cache group, 60 random integer programs with `+cache`, 50 random FP programs with `+cache` pass.
