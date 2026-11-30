# CPU performance

(Each branch of the 2026-11-30 campaign has its own section here; this file holds the section "clock" of branch `cpu-clk`. Merging it with the
sections of `cpu-mem` and `cpu-pipe` is a text merge.)

## clock: how fast can the CPU's clock be, and is it worth it (branch `cpu-clk`, 2026-11-30)

**Short answer.** The SH-4 core with its caches does not get past 105-107 MHz on its own (slow 85 C model, 3 seeds each at 100, 110, 125 MHz,
section 1), and on the Pocket the whole console runs on ONE 100 MHz clock, so any CPU clock above 100 MHz needs a clock-domain crossing in the
bus (`rtl/sh4_cdc.sv`, built and verified here, section 3). The crossing costs about 8 console clocks (80 ns) on every cache miss and every
register read, and the CPU's memory stalls are in nanoseconds of SDRAM, not in CPU cycles: on the Sonic Adventure instruction mix of `cpu-mem`
(section 4) **a CPU at 111 MHz behind the crossing is about 3 % slower than the 100 MHz single clock, and break-even needs about 120 MHz**. Nothing
above 100 MHz is timing-clean on the whole system, and no kit above 100 MHz is offered: it would not be faster.

### 1. Where the standalone CPU stands (`sh4_top`, FPU=1 FIPR_SER=1 OBS=0, `tools/qfit.sh`, balanced, 1 seed per line; quartus/top.sdc, top110.sdc, top125.sdc)

| target | seed | ALMs | worst setup, slow 85 C | Fmax |
|---|---|---|---|---|
| 100 MHz | 1 / 2 / 3 | 5742 / 5766 / 5758 | +0.645 / +0.661 / +0.299 | 106.9 / 107.1 / 103.1 MHz |
| 110 MHz | 1 / 2 / 3 | 5760 / 5722 / 5753 | -0.755 / -0.273 / -0.519 | 101.6 / 106.8 / 104.1 |
| 125 MHz | 1 / 2 / 3 | 5758 / 5746 / 5734 | -1.600 / -1.387 / -1.615 | 104.2 / 106.5 / 104.0 |

The fitter reaches the same 9.3-9.6 ns whatever the target; asking for more only moves which path class is worst. At 125 MHz (8 ns), of the 3000
worst endpoints of seed 1, **1203 fail** (92 by more than 1 ns, 356 by 0.5-1 ns, 755 by 0-0.5 ns): the failing paths are 5-7 LUT levels with 65-70 %
of their delay in routing (1.0-1.4 ns per hop), spread over the fetch redirect (tgt_f mux -> fetch address), DEC (dq_ir -> ib0.*), the operand forwarding
and load-data path (w_p1.data -> m_p0.data), the FPU register-file ports and FMA, the caches' tag -> select paths. It is the same finding as the 150 MHz
study of branch `cpu150`: this is not a handful of long cones, it needs roughly one more pipeline stage everywhere. At 110 MHz only 3-5 path classes fail
by 0.3-0.75 ns in a given seed and a different set in the next:

* instruction cache tag RAM (M10K clock-to-output 2.8 ns) -> hit compare (2 LUTs) -> `if_rvalid` -> `resp_ok` -> `byp` (fan-out 32) -> `dq_ir` sload: -0.52 .. -0.76 (seeds 1, 3).
* `x_cnt` -> `x_code` / `dq_ir` (exception sequence enables), `dq_ir` (fan-out 145) -> decoder (6 levels) -> `ib0.srw`: -0.27 .. -0.52.
* `ib0.u.dly` -> `qc[3]` (fetch queue count), `sh4_fpu` st -> busy_q, FP register-file read -> `cmp_tr`: -0.15 .. -0.78.

### 2. What runs on which clock

Everything of the console is on `clk` = 100 MHz (one PLL: `clkp` = 50 MHz for the PSRAMs, `clk_dram` = 100 MHz with the SDRAM's phase, the
27 MHz video clock from the second PLL). The CPU (`sh4_top`: core, FPU, both caches) shares `clk` with the GPU, the glue (`dc_top`), the SDRAM
controller and the sound block; the video pixel rate and the sound block's rates come from enables / fractional counters on `clk`, so they are not
touched by a different CPU clock. Everything that crosses between the CPU and the rest is the bus of `sh4_top`: one read channel (request, then
beats `rd_valid/rd_data/rd_last` in order, no back-pressure), one write channel (`wr_req/wr_ready`), `irq_req/lvl/code`, `nmi_req`, the operand
cache invalidate pulse `oc_inv` (end of a GD DMA), `sleeping`. `dc_top` orders a CPU read after every CPU write that is queued
(`rd_ready` needs an empty write queue).

### 3. The crossing (`rtl/sh4_cdc.sv`, `dc_top` parameter `CPU_X`, `pocket_build.sh CPU_X=1 [CPU_MHZ=f]`)

* **One in-order command queue** CPU -> console (104 bits: read or write; 16 entries, 15 usable; MLAB; Gray pointers, two flops each way), so a read
  stays behind the writes before it exactly as `dc_top` requires; the console takes the head through a register. **One response queue** console -> CPU
  (65 bits, 16 entries, the receiver pops every clock it can: one read is outstanding and a line is 4 beats). `irq_req` + level + code cross with the payload
  held steady 6 console clocks on each side of its change (a mixture is never seen), NMI and `sleeping` through two flops, `oc_inv` as a level
  through two flops (the CPU clock is not slower than the pulse). Reset is synchronised per domain; the queues reset with the system reset only.
* **PLL**: `dc_pll.v` gets a fourth output from the same 1000 MHz VCO (`CPU_MHZ`, default 111.111111 = VCO/9; any VCO/N with the console's 100/50 as
  integers divides: 110 (1100/10), 109.09, 108.33, ... 106.67 (1600/15) ; 125 = 1000/8). The SDC puts the CPU clock in its own asynchronous
  group (`pocket_build.sh` edits `core_constraints.sdc` for `CPU_X`); the PSRAM, SDRAM, video and audio clocks and rates are unchanged.
* **Cost**: 390 ALMs for the crossing alone (`quartus/cdc.sdc`, standalone fit: 169 MLAB bits-ALUTs, 246 registers, fmax 225 MHz); whole system: see section 5.
* **Verification**: `sim/mem/tb_cdc.cpp` (`make -C sim/mem cdc`): 5000 random commands per run, reads and writes in the same clock, random stalls on both
  sides, ratios 9:10, 8:10, 10:10, 10:7 ...; order and every field checked; response beats in order with the data; the interrupt output never shows a
  payload that was not driven and settles; invalidate pulses and NMI arrive. `tools/cdc_mutate.sh`: 10 mutations of the queue / reset / interrupt
  logic, 10 caught. System: `sim/soc` with `CPU_X=1` (`make sys FIPR_SER=1 CPU_X=1`, run with `+cpuper=<ps>`): the dc_sys smoke (interrupts, DMA, store queues,
  TA, flash, Maple ...) passes at CPU periods 5000, 6667, 8000, 9000, 10000, 12500 and 20000 ps, seeds 1-3. The testbench's clocks are generated in
  picoseconds with rising edges together at time 0.
* **Latency, measured on the RTL** (`tests/soc/bench.S`, `dc_sys` with the SDRAM controller and chip model, console clocks of 10 ns per iteration,
  difference of two runs of different length):

| kernel | single clock 100 MHz | crossing, CPU 100 | CPU 111.1 | CPU 125 |
|---|---|---|---|---|
| ALU loop in the cache (5 instr + slot) | 6.00 | 6.00 | 5.40 | 4.80 |
| a load that misses every iteration (32 B stride over 2 MiB) | 42.36 | 50.28 (+7.9) | 47.30 | 45.41 |
| load, add, store loop in the cache (write-through stores) | 17.34 | 17.83 | 16.17 | 14.64 |
| read of an uncached register (SB_ISTNRM) | 17.00 | 25.00 (+8.0) | 22.50 | 20.00 |

  Each read pays about 8 console clocks (4 for the request, 4 for the answer: two flops, the output register and the alignment of the two clocks).
  Stores are posted: the store loop is nearly unaffected. The two output registers (console side `o_d`, CPU side `c_rd_*`) cost 1.8 of the 8 clocks (tried: both
  removed, the queue's read port straight into `dc_top` and into the CPU's cache fill: miss kernel 48.45 at CPU 100, 45.44 at 111.1, 44.0 at 125; not kept: those
  paths would start in the MLAB read of the Gray-pointer compare in both timing-critical domains). The rest is the two synchroniser flops of each direction
  (about 3 clocks each way): below about 6 clocks a crossing between these two clocks cannot go without leaving the two-flop rule.

### 4. Is a faster CPU worth the crossing? (Sonic Adventure)

The `cpu-mem` measurement (docs/cpu-perf.md section 1 of that branch: Flycast trace of the Chaos 0 fight, 50 M busy instructions, calibrated against the RTL
within 0.2 cycles) gives, per 1000 busy instructions: 1260 cycles of non-memory time, 937 cycles in the 29.6 cache misses (14.9 data + 14.7 instruction
line fills, 31.7 cycles each) and 147 of write-buffer / store-queue waits, 2344 in all. Moving the CPU to its own clock changes: the non-memory
part by the clock ratio, each miss by the measured `delta` (the kernel above, minus the same kernel's hit loop: +7.9 at 100, +5.5 at 111.1, +4.2 at 125; the SDRAM
part of a miss stays in nanoseconds), the rest not at all:

| CPU clock | with this crossing | with a free crossing (not buildable) |
|---|---|---|
| 100 MHz, crossing present | -9.1 % | 0 |
| 111.1 MHz | **-1.6 %** | +5.6 % |
| 125 MHz | +5.7 % | +12.0 % |
| 150 MHz | (+21.7 % free; no crossing exists at 150: the CPU does not get there) | |

(The percentages are the change of the speed of the CPU's busy code; the Pocket shows 6.3 pictures per second and `cpu-mem` finds the CPU explains
about half of the frame time, so even the +5.7 % is about 3 % of a frame.) **A CPU clock behind a crossing breaks even at about 115 MHz.** The memory
side dominates (46 % of the busy cycles) and does not scale with a CPU clock; the crossing adds 20 % to every miss. A clock-domain crossing would
become a gain only together with a much shorter miss path or a CPU at 125 MHz or more.

### 5. Whole-system fits (`tools/pocket_batch.sh`, real AICA, the `sound` build, slow 85 C and the 16 analyses of `sta.log`)

| tag | RTL | CPU clock | seeds | ALMs | worst slack of the 16 analyses | CPU domain Fmax (slow 85 C) |
|---|---|---|---|---|---|---|
| cx | CDC only | 111.1 (9.0 ns) | 1 / 2 | 18,197 / 18,159 | -0.998 / -0.622 | 100.4 (s1) |
| cy | CDC + DQ data load early + registered x_busy/x_fire + short fetch-address increment | 111.1 | 1 / 2 | 18,268 / 18,228 | -0.525 / -0.838 | 106.3 / 102.2 |
| cb | the same RTL, CPU on the console clock (CPU_X=0) | 100 | 1 / 2 / 3 / 4 | 17,518 / 17,492 / 17,491 / 17,542 | **+0.012 / +0.055** / -0.239 / -1.093 | |

* In cx / cy only the CPU domain fails (path_groups: 182 / 19 / 57 endpoints, all `sh4_top -> sh4_top`); the 100 MHz console domain closes in these seeds.
  The failing classes differ by seed: fetch redirect (`dq_v` -> `fa`: gone with the short increment), `dq_ir` -> `ib0.*` / `qc` (decode), `ib0.v` -> `qc` / `shd_a_q`
  (the issue condition: irq_hold, boundary), the FPU register-file read and FMA, `e.sa2` -> data-cache selects, instruction-cache tag -> `fpc` / `f_stale`.
* **The crossing costs 730 ALMs** in the whole system (cb -> cy: 17,518 -> 18,268, 95 % -> 99 % of the device; the crossing's own 390 plus the fitter's duplication
  under the tighter clock). The device would be full.
* **The best CPU clock a seed closed at is about 106 MHz** (cy s1: Fmax 106.3 MHz; the slowest of the seeds 102). The PLL can give the CPU 100 * k / (k - 1) MHz
  next to the console's 100 / 50 (111.1, 110, 109.1, 108.3, 107.7, 107.1, 106.7 for VCO 1000 ... 1600): no seed closes at any of them, and by section 4 none
  of them would be faster than 100 MHz without the crossing.
* No kit above 100 MHz exists. Kits of the same RTL at 100 MHz (timing-clean, **no CPI change**: kernels of tools/bench.sh identical):
  `~/pocket-bitstreams/dreamcast-clk100-cb1` (+0.012) and `dreamcast-clk100-cb2` (+0.055). They differ from branch `sound` only by the three small timing changes below; 2 of 4 seeds closed
  (the history of `sound` is about half of the seeds, so this is no evidence of an improvement).

Standalone `sh4_top` at 110 MHz, 3 seeds, before / after the three changes: -0.755 / -0.273 / -0.519 -> -0.680 / -0.453 / -0.563 (Fmax 101.6 / 106.8 / 104.1 -> 102.3 / 104.8 / 103.6): no
measurable change; the next class of path is always 0.3-0.5 ns behind the one that was fixed.

### 6. The changes in `sh4_core.sv` (all cycle-for-cycle identical except the rare carry case)

1. `dq_ldd`: the DQ register's data (`dq_ir`, `dq_pz`, `dq_pc`) loads whenever the register is free, from the queue or the response, without waiting for the late
   instruction-cache hit; only `dq_v` / `qh` / `fpc` / `qc` wait for it. Removes the 32-wide `byp` -> sload fan-out that ended the I-cache tag path.
2. `x_busy_q` / `x_fire_q`: registers of their own (the enable of the exception sequence's registers, `iss`, `dec_take`).
3. After a redirect `fa` takes only a five-bit increment of the line number (one LUT level) instead of the 29-bit carry chain behind the 7-way target select
   (`tgt_f` -> `Add29` -> `fa`: the worst path in several fits). When the five bits are all ones (1 redirect in 32) fa keeps the target line and the next request waits a
   clock (`f_sent`): at most one fetch bubble per 32 redirects; `tests/asm/fetchcarry1.S` (3 passes, targets at address bits 7:3 all ones, BRA / JMP / conditional).

Checks: `tools/regress.sh` full on FIPR_SER=1 and 0 (REGRESSION PASS), the system smoke on `dc_sys` (default and CPU_X) PASS, `tools/clk_mutations.txt` 9 of 10
caught (the one not caught, `dqldd_no_queue`, is equivalent: `qc != 0` with `pzw` or stale responses does not occur; `f_sent_no_hold` is equivalent while the instruction cache
does not accept a request in the clock after one), `tools/cdc_mutations.txt` 10 of 10.

### 7. What did not help / what would

* Asking the fitter for more (125 MHz target, speed / aggressive-performance modes of `cpu150`): the same 9.3-9.6 ns.
* Each local fix gains 0.2-0.4 ns on its own path and the standalone Fmax does not move: the paths are 5-7 LUT levels at 1.0-1.4 ns of routing a hop,
  so the wall is flat. 125 MHz needs about one more stage in fetch redirect, decode (dq_ir -> ib0), issue (`iss` -> qc, shd, rr_i_v), operand forwarding, load data, FPU
  register-file read, the cache selects: a restructure of `sh4_core` / `sh4_decode` / `sh4_fpu` that conflicts with `cpu-pipe` and costs branch / load-use CPI.
* A faster CPU clock only pays together with a CPU at 125 MHz or more *and* a shorter miss path (`cpu-mem`), or a free crossing. The better lever is the
  memory side (46 % of the busy cycles, in nanoseconds of SDRAM) and the instruction stream.
