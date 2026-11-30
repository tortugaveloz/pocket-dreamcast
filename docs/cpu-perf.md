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
