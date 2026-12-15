# The 200 MHz CPU (bu2_top) in the whole SoC (branch `cpu200-soc`, 2026-12-15)

Order of the user (2026-12-15): take the best CPU fit of the 200 MHz campaign (RTL `5d51bc80`, "p3", docs/cpu-200mhz-incremental.md sessions 8 - 11), put it in the whole
Dreamcast SoC of the Analogue Pocket, try to close the WHOLE design, first WITHOUT CD-DA, then look at CD-DA again. This file: what was built, how it is verified, what the numbers are
and why the answer (so far) is "does not fit / does not close". Everything is local (no push, nothing installed on the SD card, no kit built).

## 0. Result in one screen

| question | answer |
|---|---|
| the crossing | built, simulated, STA covers it (section 2) |
| functional (sim) | smoke 5/5 seeds, tests/asm 36 of 45 (the 9 known failures), `bu2_regress.sh` all match; **BIOS boot and the JSR attract do NOT run yet** (two CPU bugs found by them, section 4) |
| speed (sim) | section 5 |
| ALMs, no CD-DA, complete feature set | **18,706 + 226 over the device: does not fit** (the LAB count of the fit: 1,891 against 1,848); the shipping 100 MHz SoC with CD-DA is 18,227 (99 %) |
| ALMs of the CPU | 6,327 (+62 for the crossing) against **5,489** for the shipping CPU (FPUSHARE FPUOV): +900 |
| smallest feature set | even without CD-DA, PADS, TA_SPILL and with ISP_HOLD the fit needs 1,875 LABs (27 too many) |
| timing of the CPU in the SoC (audio taken out so that it fits, SoC fit settings) | worst setup **-1.46 / -1.12 ns** (2 seeds, 200 MHz domain; the 100 MHz domain -0.09 .. -0.19) |
| with the harness fit settings (physical synthesis, high effort) | the whole SoC does not fit any more (+425 ALMs) |
| seeds closed | 0 of every set tried |

(Details and the reasons in sections 6 - 8; what the user has to decide in section 9.)

## 1. Clocks

`pocket/target/dc_pll.v`, macro `CPU200BU`: the system PLL (74.25 MHz reference, VCO 1000 MHz) gets a fourth output `clk2` = 200 MHz (C counter 5, phase 0), next to `clk` 100 MHz (C 10),
`clkp` 50 MHz and `clk_dram` 100 MHz (252 degrees). `clk` and `clk2` are outputs of one VCO with the same phase: every second rising edge of `clk2` is a rising edge of `clk`.
`pocket/target/core_constraints.sdc`: `general[3]` is in the clock group of `general[0]` / `[1]` (related clocks, no asynchronous group between them). `core_top` -> `dc_pocket` -> `dc_sys` -> `dc_top`
carry `clk2` (only with CPU200BU).

## 2. The crossing (`rtl/soc/dc_cpu2x.sv`)

`dc_cpu2x` has the port list of `sh4_top` on the `clk` side and contains `bu2_top` (or its mapped netlist `bu2_cpu`, `tools/cpu200_vqm.sh`) on `clk2`. Everything is synchronous and plain
register-to-register; there is no FIFO and no asynchronous synchroniser.

* **Phase**: `p100` toggles on every `clk` edge; `s_p` is its copy in the `clk2` domain; `alq <= p100 ^ s_p` is 1 during the `clk2` cycle that ENDS at an edge shared with `clk` (an "aligned" edge) and 0 during
  the cycle that ends at the mid edge. Nothing else carries phase (no counter that could be wrong after a reset).
* **100 -> 200** (answers, interrupts, reset): `rd_valid` is sampled at the MID edge only (`rv <= ~alq & rd_valid`: a `clk` register is stable for two `clk2` edges, two consecutive beats must not look like one),
  so `rd_valid` is a one-clock pulse and a beat comes at most every second CPU clock (bu2_top's 64 -> 32 bit split needs that); `rd_data` / `rd_last` are sampled every `clk2`. `irq_*`, `nmi`, `rst_n`, `man_rst_n` are
  one register stage; `oc_inv` (a 100 MHz pulse = two `clk2` edges, and the CPU flips its cache epoch on every cycle it is high) goes through an edge detector.
* **200 -> 100** (read and write request): two request stages `x2o_r*` / `x2o_w*` that are loaded only at aligned edges (`rdr` / `wrr`, flops that are 1 only in the cycle before an aligned edge, are the
  CPU's `rd_ready` / `wr_ready`: the stage is empty or `dc_top` takes its content at the coming aligned edge; `dc_top`'s `rd_ready` / `wr_ready` are flop-driven and stable from one aligned edge to the next, so their
  value sampled at the mid edge is their value at the aligned edge). `dc_top` therefore sees a request for a whole 100 MHz cycle; one write beat per 100 MHz cycle, the rate `dc_top` takes them.
* **Order**: `dc_top` takes a read only when no write is queued and `wr_req` (= `x2o_wv`) is 0; a data read of bu2_top is issued only when its writes have left the CPU's stages (`dd_ok`), so
  a read is taken after the writes in front of it as with the 100 MHz CPU.
* **SDC** (`pocket/target/core_constraints.sdc`): the `x2o_*` registers are launched only at aligned edges, so `set_multicycle_path -setup 2 -start` / `-hold 1 -start` from them to the 100 MHz clock (the
  default relation of the closest edge pair, launch at the mid edge, would be 5 ns; the real one is 10 ns: STA shows "Multicycle - Setup Start 2", setup relationship 10.000). Every other path between the two
  clocks is not touched: 200 -> 100 from the other registers and 100 -> 200 are checked with the 5 ns of the closest edge pair. `tools/soc200_sta.tcl` reports the four clock pairs and the worst crossing paths:
  200 -> 100 worst setup +0.58 ns (seed 1 of the audio-less fit; the path is `x2o_wa` -> `dc_top` write queue head, 8.1 ns of data delay, 6 logic levels: the long wire of a CPU placed far from the
  queue), 100 -> 200 +0.43 ns.
* **Hold of the 100 -> 200 hop**: with the SoC's `OPTIMIZE_HOLD_TIMING` (IO paths and minimum tpd) one of two seeds shows -0.09 ns in the fast corners on `out_d -> rdat` (zero-cycle hold between two clock trees: skew 0.297
  ns against 0.267 ns of data delay). Not repaired by the fitter with that option; `ALL PATHS` or an exception for registers whose capture at the aligned edge is not used would be needed (section 9).
* **Parameters**: `bu2_top` got `ORA` (the operand cache as RAM, CCR.ORA, 8 M10K: the SoC passes 0, the 100 MHz CPU has none either). `tools/cpu200_vqm.sh` (the CPU alone with the speed technique of the
  campaign, a mapped netlist `bu2_cpu`; the rest of the SoC is built with the area technique as in `tools/nightly.env`).

## 3. What the BIOS boot found in the CPU (all three fixed here)

The user's boot ROM (`~/dc-capture/xdg/data/flycast/dc_boot.bin`, the place docs/profile-jsr.md names) had never been run on this CPU.

1. **EXPEVT after a power-on reset read 0x020** (the core resets it to the manual-reset code): the ROM then takes its manual-reset path and waits for ever. `bu2_top` now answers 0x000 until a manual reset or an
   exception changes it (`pon`).
2. **`LDC Rm,DBR` / `STC DBR,Rn` were illegal instructions** (the ROM keeps a value in DBR right at the start: illegal instruction at 0x8c000120, then a loop in its exception handler at 0x100). New: the two
   opcodes are generated like `LDS Rm,FPUL` / `STS FPUL,Rn` (a store / an uncached load of the wrapper window 0xE3FC0000 | opcode << 2, privileged) and `bu2_top` keeps the register (`tools/bu2_gen_dec.py`,
   `rtl/bu2/bu2_dec0.sv` regenerated, the generator reproduces the committed file byte for byte before the change; `tests/asm/dbr1.S`).
3. **FPU commands wrote into the store queues** (found by reading `bu2_top`, confirmed by the new `tests/asm/sq4.S`, which failed before the fix): the FPU commands are stores to 0xE3FCxxxx, inside the store queue
   range 0xE0000000 - 0xE3FFFFFF, and the store queue lanes took them as queue words (word `opcode[3:0]`), so every FADD / FMUL / FIPR / FTRV between two store-queue stores of a vertex corrupted a queue word. Now
   `f_sqw` excludes the command window. (The data path of a game's vertex loop therefore never worked with the wrapper before; it is the first thing JSR would have shown.)

The CPU RTL was changed for 2 (decoder, wrapper) and 3 (wrapper). CPI is unchanged: the decoder only gained two patterns, `tools/bu2_regress.sh 12 1`: all 30 sets match; `tests/asm`: 32 of 41 pass (the 9
failures are the known ones: cache1 cache2 cacheef_ocbi1 mac1 mac3 mac4 mac5 sys1 wrongpath1; sq4 and dbr1 are new and pass).

## 4. Verification in simulation

All with Verilator; the testbenches drive `clk2` with two cycles per `clk` cycle and the edges together (`sim/soc/ck2.h`, `tb_snap.cpp` `half()`): `make -C sim/soc CPU200=1 FIPR_SER=1` (+ `bios`, `snap` with
`SNAPDEF="+define+CPU200BU +define+BU2_DBG -I../../rtl/fp2 -I../../rtl/bu2" SNAPCF="-CFLAGS -DCPU200BU"`). A note on make: the targets do not depend on the headers that Verilator reads
through `-I`, and a build that is running when a source changes keeps its old sources while the binary gets a newer time stamp: `touch rtl/bu2/bu2_top.sv` before a rebuild after a source change (three sims were
stale this way during this work).

| check | result |
|---|---|
| `tests/soc/smoke.S` (`dc_top`, NO_CUTS VGA480, seeds 1-5) | **200 MHz CPU: 5 of 5 PASS (0 bytes differ)**; the 100 MHz CPU of the same tree: 0 of 5 (vram read-back mismatch, `exit 90`; it is the same on the unmodified HEAD `8a2b9285`, so it is not caused by this work) |
| `tests/asm` on the wrapper (`SIM=sim/bu2/b_top4/Vsh4_top TBOPT=+bgap=2`) | **36 of 45** pass (after the merge of `cpu200-bu` 4ff525a5: slot1 passes); the 9 failures are the known ones (cache1 cache2 cacheef_ocbi1 mac1 mac3 mac4 mac5 sys1 wrongpath1: MAC.W / MAC.L is not in this tree, cache1 / cacheef_ocbi1 are the documented uncached-eviction premise, sys1 the manual-reset part); new and passing: sq4, dbr1, isr1, ldcsr_miss, ldsl_miss; new and FAILING (open bug): slotser1 |
| `tools/bu2_regress.sh 12 1` (core against the ISS) | all 32 sets match (after the decoder regeneration and the SR change of section 3) |
| BIOS boot (`sim/soc/tb_bios.cpp`, the user's `dc_boot.bin`, `TMUSKIP=60`, 60 M clocks) | 100 MHz CPU: runs to the game-loader area (pc 0x8c0d9fc0), 999,008 video-memory writes, sound CPU released at clock 24.1 M, 526,553 accesses to the sound block. **200 MHz CPU: stops at clock 5,811,614 in the ROM's own exception handler (VBR 0, EXPEVT 0x180 = illegal instruction at 0x8c000120)** (section 4.1) |
| Jet Set Radio attract (5 / 9 / 13 Flycast snapshots, 50 M clocks, `tools/jsr_bench.sh` method) | see section 5 |

### 4.1 The BIOS stops on a stale instruction line (open)

The boot ROM copies itself from the ROM to RAM 0x8c000000 with a 4-instruction loop (`mov.l @r0+,r1; mov.l r1,@r3; add #4,r3; dt r2; bf`; 524 K words, 5.8 M clocks) and jumps into the copy with `bt 0x8c000120`
(no cache maintenance: the 100 MHz CPU never fetches a line before its pc reaches it). The 200 MHz CPU's fetch front end runs ahead of the pc at the start of the loop (before the branch target buffer has learned the loop):
bus trace (`RAMRD=1`): instruction-line reads of 0x0c0000e0 (clock 1000), 0x0c000100 (1057) and **0x0c000120 (1097)**, while the copy loop reaches that address only 4,000 clocks later. The line with the stale zeros is
valid in the I-cache when the loop ends: the first instruction at 0x8c000120 decodes as 0x0000, illegal. Proof: a forced `oc_inv` pulse (both caches invalidated; `INV_AT=5811000` in `tb_bios.cpp`) makes the boot go on past 0x8c000120 (191 accesses to the sound block against 0 before) but it stops again at the end of the 60 M clocks in the ROM's own handler (last pc 0x8c000104, no video-memory writes: a third failure, not analysed).
on past 0x8c000120 (191 accesses to the sound block against 0 before) but it stops again at clock ~58 M in the ROM's own handler (`last pc 0x8c000104`, no video-memory writes: a third failure, not analysed). Fixes (none built, all in the CPU front end or the wrapper and each costs area that the SoC does not have): (a) a store snoop: invalidate the instruction line whose index and tag a RAM store hits
(a shadow copy of the I tags in the wrapper, ~1 M10K + a comparator; the fills are visible there as reads with `rd_pick_d = 0`); (b) forbid line fills for windows past an unresolved branch / past the end of the current line
(a CPI change); (c) leave it to the software (not possible: the ROM is the user's).

### 4.2 Games: what the JSR runs showed

The JSR attract (Flycast snapshots of the title flyover, 100 MHz CPU: **9.99 / 9.99 / 10.42 pictures a second** for snapshots 5 / 9 / 13, CPU build phase 92 / 96 / 84 ms) does not run on the 200 MHz CPU yet. `tb_snap.cpp` has windows
for the retire pc (`PCW_FROM` / `PCW_TO`), the RAM port with the read data (`RW_FROM` / `RW_TO`) and the SR image. What they found, in order:
1. the interrupt handler (0x8c28eb10) ran for ever: an `LDC.L @R15+,SR` of its epilogue whose line had been replaced wrote SR from the stale data of the missing load (user mode, FPU disabled) before the replay:
   fixed (`lm4` in `bu2_tflag`: SR writes are cancelled when the load in M4 missed, like the register file write);
2. **open bug (test `tests/asm/slotser1.S`, fails)**: a serializing instruction in a DELAY SLOT: Sega's FP copy functions end `rts; fschg` (0x8c28219c). The serialization (SZ changes: the instructions behind are squashed and refetched)
   refetches at the BRANCH pc + 2 = the slot again: FSCHG runs twice (SZ back where it was) and the code behind the RTS, here a literal pool, is executed (illegal instruction, handler, an interrupt-like loop). Needs: the refetch of
   a serializing slot instruction goes to the branch target (the target of an RTS / JMP is read at issue, of a conditional delayed branch depends on the branch) instead of `m4_rpc2 = branch pc + 2` (`bu2_rr`, `qS`);
   `LDC SR`, `LDC.L SR` are `noslot` (illegal in a slot) but FSCHG, FRCHG, `LDS FPSCR` are legal and not marked. Not fixed here (a front-end change next to the delay-slot fix of 570de92d; the coordinator should give it to the CPU owner).
Other bugs of the wrapper found on the way (fixed, section 3). (Sampling pitfall of the testbench: a 100 MHz sample sees a `clk2` pulse only half of the time; `ret_n` / `dbg_pc` of `dc_cpu2x` (BU2_DBG) cover two CPU clocks per sample.)

## 5. Speed in simulation (clocks of the 100 MHz domain to the exit store, `tests/soc/bench.S`, `dc_top`, seed 1)

| kernel | 100 MHz CPU | 200 MHz CPU | ratio (speed-up of the 200 MHz CPU) |
|---|---|---|---|
| 0 dependent integer chain (60 K iterations x 8 instructions) | 541,245 | 480,553 | 1.13 |
| 1 cached loads / stores, 8 KB (20 passes) | 333,281 | 277,535 | 1.20 |
| 2 calls + stack (fib 20) | 437,192 | 455,333 | 0.96 |
| 3 FP: dependent FMAC chain (20 K x 2) + FIPR (5 K) | 496,276 | 812,818 | **0.61** |
| 4 streaming copy, 256 KB (main-RAM bound) | 650,606 | 606,653 | 1.07 |
| 5 write 256 KB, read it back through the cache, compare | 1,095,989 | 937,409 | 1.17 |

(Each includes the same ~16 K clocks of testbench start-up.) The 200 MHz CPU is **not twice as fast and on dependent FP code slower**: its CPI in CPU clocks is 1.9 - 2.2 on dependent code (docs/cpu-200mhz-incremental.md CPI table),
so doubling the clock gives about the speed of the 100 MHz core (+10 - 20 % on integer / memory code, -4 % on call-heavy code, -39 % on a dependent FMAC chain: the FMA latency in 100 MHz clocks is longer). That is the
"pace parity" picture of the campaign, not a speed-up. The JSR attract (9.99 pictures / s with the 100 MHz CPU) could not be run on the 200 MHz CPU (section 4.2).

## 6. Area and fit numbers (Pocket project, Quartus 25.1 Standard Edition (Lite device support), 5CEBA4F23C8: 18,480 ALM, 1,848 LABs, 308 M10K, 66 DSP)

Flow of the shipping core (`tools/nightly.sh`: the CPU as a mapped netlist, the rest with the area technique, router options `ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM`, `ROUTER_EFFORT_MULTIPLIER 3.0`) = `tools/cpu200_vqm.sh` + `tools/pocket_build.sh`
with `MACROS="CPU200BU TA_SPILL PADS=4 PADS_SHARE PADS_PULL PADS_A TRIG_BIN"` and `CPU_VQM=`. "Fitter requires N LABs" is the check that stops a fit at the plan stage (the ALM figure of such a run is the packing estimate).

| design | ALM | LABs required / available | M10K | setup / hold / pulse (worst of the 16 analyses) |
|---|---|---|---|---|
| **baseline: 100 MHz CPU, complete feature set with CD-DA** (`tools/nightly.env`, seed 1321, today's sources) | 18,227 (99 %) | fits | 288 | -0.421 / +0.12 / +0.5 (not clean: the sources changed since the recorded closure of 1321; 1 clean seed in ~30 is the documented rate of this build) |
| 200 MHz CPU, complete feature set, **no CD-DA** (seeds 1, 2) | 18,706 / 18,637 estimate | **1,891** / 1,848: does not fit | | |
| the same + `ISP_HOLD` | | 1,889 | | |
| the same without PADS macros, `TA_SPILL`, + `ISP_HOLD` | | 1,881 | | |
| the same without all of it (the default release features, no CD-DA) + `ISP_HOLD` | | **1,875** | | |
| 200 MHz CPU, complete feature set **with CD-DA back** | | 1,908 (CD-DA = +17 LABs ~ +170 ALM) | | |
| CPU alone in the SoC: `dc_cpu2x` | **6,389** (CPU netlist 6,327 + crossing 62) | | 4 | (the shipping `sh4_cpu`: 5,489 ALM, 82 M10K, 4 DSP): **+900 ALM**, -78 M10K (the caches are the real SH-4's 8 + 16 KiB) |
| 200 MHz CPU, complete features, **audio taken out (`NO_AUDIO`)**, so that it fits; SoC fit settings, seeds 1 / 2 | 18,053 / 18,015 (98 %) | fits | 221 | **-1.464 / -1.123** (200 MHz domain; the 100 MHz domain -0.09 .. -0.19) / hold -0.09 in one seed (fast corners, 100 -> 200 hop) / +0.455 |
| the same, hold option `ALL PATHS`, seeds 21 - 24 (earlier CPU netlist) | 18,061 - 18,128 | fits | 221 | **-1.321 / -1.622 / -1.380 / -1.447**; hold >= +0.057 in every analysis (the 100 -> 200 hop is repaired); pulse +0.455 |
| **final RTL (merge of `cpu200-bu` 4ff525a5 + the fixes of section 3)**: complete features, no CD-DA, seed 1 | 18,740 estimate | **1,891**: does not fit | | |
| final RTL, audio out, hold `ALL PATHS`, seeds 41 / 42 | 18,102 / 18,123 | fits | 221 | **-1.790 / -1.112** |
| the same with the harness fit settings (high-effort mode + physical synthesis combo / duplication / retiming + final placement optimisation), seeds 1, 2 | 18,478 / 18,455 | **1,871** / 1,848: does not fit, even without the audio | | (not reached) |
| the same, high-effort mode alone, seeds 31 - 33 | 18,471 / 18,442 / 18,559 | does not fit | | (not reached) |

Reading: (1) the 200 MHz CPU is 900 ALM bigger than the shipping CPU in the SoC (it has 3.2 times the registers: 14.3 K against 4.7 K; the harness comparison "same size as the 100 MHz CPU" (6,299 against 6,273) was against a CPU
without the FLOAT / FTRC sharing and the FP-load overlap that the shipping CPU has); with the audio in, the SoC overflows by 27 - 43 LABs even in its smallest feature set; dropping CD-DA, the pad macros, TA_SPILL and
ISP_HOLD together buys 16 LABs. To fit at the 99 % of the shipping fit the CPU (or something else) has to lose about 480 ALM; for any chance of closure more. (2) With the audio out (-650 ALM) it fits but the CPU is 1.1 - 1.6 ns
short in the SoC (the campaign harness: mean -0.2 ns, 8 % of the seeds close, with physical synthesis worth ~0.65 ns of it), and the harness settings cost +425 ALM, which a SoC at 98 % does not have.
(3) Placement spread is not the only cause: the worst paths are the CPU's own families (`bu2_rr` src / opa / opb / m2_r, `bu2_dc` st_data, the FMA); the crossing paths are not in the list.

## 7. Closure: 0 seeds

Setup + hold + minimum pulse over all four corners: 0 of 9 whole-SoC fits that fitted (audio out: seeds 1, 2, 21 - 24, 41, 42; and the 100 MHz baseline), the best worst setup slack -1.04 ns (slow 0 C). Not tried (and not promising at this area): a LogicLock region
for the CPU (the campaign measured regional clocks / quadrants as worse), the preserved-partition flow of session 8 (a post-fit CPU netlist from a closing standalone seed imported into the SoC: the preserved LABs would not leave room
for the rest at 98 - 100 % utilisation).

## 8. Known issues and risks

* **Does not fit the device with the audio; does not close at 200 MHz without more area for the fitter** (sections 6, 7).
* **Two CPU functional bugs block the BIOS and the games** (4.1: stale instruction line after a copy loop; 4.2: a serializing instruction in a delay slot). Everything the testbenches could reach was fixed; a real game will find more: the CPU was tested by
  random instruction streams and unit tests, never on game code before this work (the three bugs of section 3 and the SR bug were all found within the first two software runs).
* The 100 MHz domain's `VID_XSH(4)` (extra vertical blanking lines because the CPU is slower than the original) and the other pace settings of `dc_sys` / `gpu_spg` were tuned for the 100 MHz CPU; with a CPU of another pace they need a re-tune (docs/mem.md, pace parity note).
* Crossing: latency +15 ns on a write, +10 - 15 ns on a read; the sustained write rate is one beat per 100 MHz cycle (store-queue bursts at the full rate), the sustained read response one beat per 100 MHz cycle. The `x2o_*` paths have 0.3 - 0.6 ns of setup slack
  at 10 ns in the fits with the CPU far from the write queue (8 ns of data delay): a pipeline stage on the 100 MHz side (+104 flops) is the fix if it ever limits.
* The ordering argument of the crossing (section 2) assumes bu2_top's `dd_ok` rule; instruction fetches are not ordered against data writes, as with the 100 MHz CPU.
* MAC.W / MAC.L are not in this tree (parked on `cpu200-bu-mac`, +177 ALM).

## 9. What the user has to decide

1. Area: the CPU has to lose ~480 ALM (to the 99 % of today's fit) or the SoC drops a block of >= 500 ALM. Candidates measured / documented: audio cuts (-650 ALM for the whole sound block: no), the VMU card (-190), CD-DA (already out), the pad macros (-110..-190), TA_SPILL (-40),
   `ISP_HOLD` (-77..-95), in the CPU: the FLOAT / FTRC sharing of the 100 MHz CPU (`FPUSHARE`, -359 ALUT of its FPU) has no counterpart in `fp2` yet, the write buffer in MLABs (~-50), fewer copies for timing (closure cost).
2. Timing: a CPU that closes needs the harness settings (+425 ALM) and then still ~8 % of seeds in the harness: realistically the 200 MHz CPU needs a device with room (a bigger FPGA) or a CPU of the 100 MHz class in the SoC.
3. The CPU bugs of 4.1 / 4.2 go to the CPU owner (fixes in the front end).

## 10. How to build / run

* Simulation: `make -C sim/soc CPU200=1 FIPR_SER=1` (`dc_top`, `build_s1_c200`; with `B=build_full_s1_c200 VEXTRA="+define+NO_CUTS +define+VGA480"` for `tools/soc_smoke.sh`'s configuration), `make -C sim/soc bios CPU200=1 FIPR_SER=1 VEXTRA=+define+BU2_DBG`,
  `make -C sim/soc snap CPU200=1 SB=build_snap_c200 SNAPCF="-CFLAGS -DCPU200BU" SNAPDEF="+define+CPU200BU +define+BU2_DBG -I../../rtl/fp2 -I../../rtl/bu2"`; `tests/soc/bench.S` with `-DKERNEL=n`.
* Fit: `DC_SCRATCH=<dir> tools/cpu200_vqm.sh <dir>/bu2_cpu.vqm` (optional `TECH=`, `OPTMODE=`), then `CPU_VQM=<dir>/bu2_cpu.vqm MACROS="CPU200BU TA_SPILL PADS=4 PADS_SHARE PADS_PULL PADS_A TRIG_BIN" QSF_LINES='set_global_assignment -name OPTIMIZATION_TECHNIQUE AREA' tools/pocket_batch.sh <tag> <seeds>`
  (at most 4 seeds); `NO_AUDIO=1` in `MACROS` for the audio-less variant; `tools/soc200_sta.tcl` in the project directory (`quartus_sta -t`) reports the four clock pairs.
