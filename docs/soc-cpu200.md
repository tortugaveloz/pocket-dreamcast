# The 200 MHz CPU (bu2_top) in the whole SoC (branch `cpu200-soc`, 2026-12-15; CPU bugs of the whole-SoC simulations: sections 3, 4.1 - 4.4; FP performance: section 11)

Order of the user (2026-12-15): take the best CPU fit of the 200 MHz campaign (RTL `5d51bc80`, "p3", docs/cpu-200mhz-incremental.md sessions 8 - 11), put it in the whole
Dreamcast SoC of the Analogue Pocket, try to close the WHOLE design, first WITHOUT CD-DA, then look at CD-DA again. This file: what was built, how it is verified, what the numbers are
and why the answer (so far) is "does not fit / does not close". Everything is local (no push, nothing installed on the SD card, no kit built).

## 0. Result in one screen

| question | answer |
|---|---|
| the crossing | built, simulated, STA covers it (section 2) |
| functional (sim) | smoke 5/5 seeds, tests/asm 42 of 51 (only the 9 known failures: cache1 cache2 cacheef_ocbi1 mac1 mac3 mac4 mac5 sys1 wrongpath1), `bu2_regress.sh` 34 of 34 sets match (incl. the new step 25), run_fp 1..40 match; **the BIOS boots to the game loader and its video memory is byte-identical to the 100 MHz CPU's at 60 M clocks (4.1, again after section 11); the JSR attract runs (snapshots 5 / 9 / 13, 50 M clocks) at 4.73 pictures a second at the start of this branch, 5.62 after the FP work of section 11 (100 MHz CPU 10.1); ChuChu stage 1 15.0 -> 19.98 pictures a second (100 MHz CPU 20.0)** |
| speed (sim) | kernels: section 5 (0.61 .. 1.2 of the 100 MHz CPU, the miss kernels 0.5); **JSR attract 4.73 -> 5.62 pictures / s (9.99 / 9.99 / 10.42 with the 100 MHz CPU; CPU build phase 209 -> 164 ms against 92 - 96 ms)**, ChuChu 15.0 -> 19.98 (20.0): section 11 |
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

## 3. What the BIOS boot found in the CPU (all three fixed in the first session; the later ones in 4.1 - 4.3)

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
| `tests/asm` on the wrapper (`SIM=sim/bu2/b_top4/Vsh4_top TBOPT=+bgap=2`) | **42 of 51** pass; the 9 failures are the known ones (cache1 cache2 cacheef_ocbi1 mac1 mac3 mac4 mac5 sys1 wrongpath1) ; new and passing: sq4 dbr1 isr1 isr2 ldcsr_miss ldsl_miss slotser1 icsnoop1 fpscr_sz1 pop1 pop2 |
| `tools/bu2_regress.sh 12 1` (core against the ISS) | all 34 sets match (steps 3 .. 23 and the new step 25 at two latency sets each); step 25 additionally 4 x 160 seeds at +rlat=6/0/15/2: all match |
| BIOS boot (`sim/soc/tb_bios.cpp`, the user's `dc_boot.bin`, `TMUSKIP=60`, 60 M clocks) | 100 MHz CPU: runs to the game-loader area (pc 0x8c0d9fc0), 999,008 video-memory writes, 526,553 accesses to the sound block. **200 MHz CPU (final RTL): the same state (last pc 0x8c0d9fc6, sound block 526,553, 912,307 video writes); video memory (8 MB) after 60 M clocks byte-identical to the 100 MHz CPU's, main RAM (4 MB dump) 5 words differ (timing dependent)** (4.1) |
| Jet Set Radio attract (5 / 9 / 13 Flycast snapshots, 50 M clocks, `tools/jsr_bench.sh` method, `build_snap_c200`) | **4.73 pictures a second** (4.61 / 4.61 / 5.00; 100 MHz CPU 9.99 / 9.99 / 10.42): section 4.4, 5 |

### 4.1 The BIOS stopped on a stale instruction line (FIXED: store snoop of the instruction cache)

The boot ROM copies itself from the ROM to RAM 0x8c000000 with a 5-instruction loop (`mov.l @r0+,r1; mov.l r1,@r3; add #4,r3; dt r2; bf`; 524 K words, 5.8 M clocks, the loop lives at 0x8c0000e8) and
jumps into the copy (0x8c000120) without any cache maintenance. Its first iterations are slow (uncached ROM reads), so the branch is not resolved for ~100 clocks and the 200 MHz fetch front end, which has
no prediction for the loop yet, runs ahead down the fall-through path and FILLS the instruction lines 0x8c000100 and 0x8c000120 while the RAM still holds zeros (bus trace `RAMRD=1`: line reads at clock 1057 and
1097). The lines stay valid for the 5.8 M clocks of the copy; when the loop ends the first instruction fetched at 0x8c000120 decodes as 0x0000 (illegal). The 100 MHz CPU fetches a line only when the pc gets
there; the real SH-4 does not run that far ahead of its pc either (it fetches 4-8 bytes ahead), so software never invalidates (and the ROM does not).

**Fix (rtl/bu2/bu2_ifq.sv, bu2_top.sv, bu2_core.sv; parameter `SNOOP`, default 1): a store snoop.** Every write that the bus takes (`wr_req & wr_ready` of `bu2_top`, byte address bits 28:5, registered:
`sn_v` / `sn_a`) reads a second copy of the instruction tag RAM (`u_t2`, 256 x 18 bit = 1 M10K, written with the same registers as the first), compares the tag three clocks later (valid, epoch, 16 tag bits) and a
hit puts an invalid tag into BOTH copies through the existing tag write port (a pending register `inv_v` / `inv_a`; a fill's last beat and a sweep write have priority, a store is at most every third clock). A line
fill that is in flight (or whose tag lands in the next three clocks) for the stored line is made invalid too (`fdirty`: the tag written by the fill gets valid = 0, and the pending invalidation behind it).
Nothing is added to the fetch / decode / issue cones: the snoop reads registers and writes the tag port through registers. The data of an instruction that was already in the FIFO is not touched (as on the SH-4).
Cost: 1 M10K and about +94 ALM for the whole set of fixes of this session (closure sanity, the core alone, `tools/bu2_fits.sh bu2_core <tag> 16`, 4 fits at a time, 5.0 ns: `soc_before` = the tree
at the start of the session: ALM 3,542, M10K 25, **5 of 16 seeds close, mean worst slack -0.070 ns**, min hold +0.028; `soc_after` = snoop + slot serialization + vfy: ALM 3,636, M10K 26, **8 of 16 close, mean -0.061 ns**, min hold -0.013 in one seed,
one seed (-0.199) with its worst path `maddr -> inv_v` = the snoop's compare of the fill line, registered since (`hfe`); `soc_after2` = final RTL (+ `hfe`, + LDS FPSCR serialization): ALM 3,662 (+120 over the start, +3.4 %), M10K 26, **7 of 16 close, mean -0.033 ns**, min hold -0.007; results in `study/bu2/soc_before_b*`, `soc_after_b*`, `soc_after2_b*` (final RTL)); within the noise of the campaign (+-3 seeds, +-0.06 ns). Test: `tests/asm/icsnoop1.S` (a loop whose first iterations wait for an uncached load stores new code behind itself; fails on the old
core with exit 5 = the old line ran, passes now).

**BIOS result (`sim/soc/tb_bios.cpp`, the user's boot ROM, `TMUSKIP=60`, 60 M clocks, final RTL):** the copy loop ends at clock 5,811,5xx, 0x8c000120 is entered at 5,811,594 and the boot runs on to the
game-loader area (**last pc 0x8c0d9fc4**, the loop `0x8c0d9fbe .. 0x8c0db2aa` of the 100 MHz CPU's final state, interrupts and TMU as there), main CPU accesses to the sound block **526,553 (identical to the 100 MHz
CPU)**, sound CPU fetches 252,326, video-memory writes **912,307** (100 MHz CPU: 999,008; the same state at another pace). The "third failure at ~58 M" of the first analysis was the missing FPSCR
serialization (4.3): it needed the interrupt handler of the ROM's own timer path.

### 4.2 `rts; fschg`: a serializing instruction in a delay slot (FIXED)

The refetch behind a serializing micro-op (SR write, CLRS / SETS, FSCHG, LDS FPSCR; `qS` in `bu2_rr`) goes to `m4_rpc2` = pc of the micro-op + 2, and the pc chain of a delay slot micro-op carries the
BRANCH's pc (the replay of a slot re-executes the branch): the refetch landed on the slot again (FSCHG ran twice, SZ back where it was) and the code behind the RTS, here a literal pool, was executed.

**Fix (bu2_rr, bu2_tflag, bu2_core):** (1) `snx_q`: the pc the instruction stream continues at behind a delay slot as the fetch follows it (the branch's target when the slot of a taken branch is next, the pc
behind the slot when not: `redir_pc_q` / `redir_pc_m` or `bpc_q + 4`), captured in the clock after the slot's first micro-op issued, locked while an older serializing micro-op is in flight (`snx_lock`, 12 clocks at
most). (2) The serialization of the LAST micro-op of a slot (`m3_isl & m3_ser`) is handled as an EVENT of the branch logic of RR in the slot's M4 clock (`ser_sl`: `br_q` = the kill window of the micro-ops behind it,
`qSL` selects `snx_q` for `rp5`): it must share that clock with a mispredict / indirect-target event of its own branch (`slot_ev`, `ind_ev`), which the old path (one clock earlier, own squash pulse that
masks the event for 5 clocks) lost. The tflag chain `ser3` does not carry a slot's serialization any more (input `sl3`); the younger micro-ops' `qS` / `qV` / `qD` selects are suppressed in the clock (`~ser_sl`).
The BTB training of the event is off (`br_q & ~qSL`). Cost: 32 + 1 + 1 + 4 flops, one OR term of `rp5`; no change in the issue / stall / bypass cones.
Tests: `tests/asm/slotser1.S` (rts / jmp / bsr / jsr / bra with FSCHG / FRCHG in the slot, repeated so that the return address stack predicts; bt/s bf/s taken and not taken, 3 runs each),
`tools/bu2_cmp.py` **step 25** (= step 23 + CLRS / SETS in 30 % of the delay slots, the serializing instructions the ISS knows; + `pops`, below): failed 12 of 12 seeds before, 0 of 1000+ now at the four latency sets.

### 4.3 Games: what the JSR runs showed (all FIXED in this session; see 4.4 for the rest)

The JSR attract (Flycast snapshots of the title flyover, 100 MHz CPU: **9.99 / 9.99 / 10.42 pictures a second** for snapshots 5 / 9 / 13). `tb_snap.cpp` has windows for the retire pc (`PCW_FROM` /
`PCW_TO`; now with VBR, SZ, R15), the RAM port with the read data (`RW_FROM` / `RW_TO`) and the CPU's bus writes (`WLO` / `WHI` + `+talog=`; works for the 200 MHz CPU now). What they found, in order:
1. the interrupt handler (0x8c28eb10) ran for ever: an `LDC.L @R15+,SR` of its epilogue whose line had been replaced wrote SR from the stale data of the missing load (earlier session, `lm4`).
2. `rts; fschg` (4.2).
3. **The check chain of a predicted indirect branch started in a squash clock** (`vfy = fire0 & d_pt & d_pk & ictv` had no `~sq`): the slot of a `jsr @r14` that was dropped by the squash of an interrupt
   (exception entry) still started its verification; the chain is not cleared by a squash, so 5 clocks later, behind the kill window, its event redirected the fetch to the target of the squashed `jsr`
   (`tests`: `tools/bu2_cmp.py` step 25 seed 11 at `+rlat=0` / `+rlat=2`: the interrupt handler never ran, the program went on at the fall-through; the same for a load-miss squash). Fix: `vfy & ~sq` (one input).
   The pop of the queue of predicted targets (`ptq_pop`) was misaligned the same way.
4. **LDS Rm,FPSCR did not serialize** (found in snapshot 13, 1.19 M clocks): the interrupt handler of the game sets FPSCR = 0x00040000 (SZ = 0) right before it pushes the FP registers while the interrupted
   code runs with SZ = 1 (FPSCR 0x00141004). The decoder looks at `fsz` when it decodes: the first `fmov.s fr15,@-r15` behind `lds r0,fpscr` was still decoded with SZ = 1 (three micro-operations, the pointer
   moved by 8: a hole of one word in the frame), so the epilogue popped every register from the word below its own (SR = 0x70000100 popped as FPUL's slot, VBR = 4, ... the program jumped to VBR = 4). The
   decoder table said "serializing" in a comment but only FSCHG and `LDS.L @Rm+,FPSCR` carried the serialization class: `LDS Rm,FPSCR` got it (`tools/bu2_gen_dec.py`, one table bit; `bu2_dec0.sv`
   regenerated, the generator reproduced the committed file byte for byte before the change). Tests: `tests/asm/fpscr_sz1.S` (LDS / LDS.L / FSCHG followed by FMOV with the other SZ, both directions; failed with exit 2),
   `tests/asm/isr2.S` (the game's handler prologue / epilogue instruction for instruction with FPSCR = 0x00141004 at entry and all registers restored; hangs on the old core), `tests/asm/pop1.S`, `pop2.S`
   (back-to-back pointer-update pops of the special registers / 15 general registers at every word offset of a cold line: pass, kept as regression tests of the data cache path; the lock-step `pops` kind).

### 4.4 Speed on the game (JSR) and what is still open

`build_snap_c200`, snapshots 5 / 9 / 13, 50 M clocks of the 100 MHz domain (no exception, no hang; the interrupt handler runs, the TA lists and DMA complete, the render ends): **4.61 / 4.61 / 5.00 pictures a
second, 4.73 on average, CPU build phase 208.8 ms** (100 MHz CPU: 9.99 / 9.99 / 10.42, 92 - 96 ms): the first STARTRENDER comes at 22.6 - 24.3 M clocks (100 MHz CPU: 9.3 - 11.0 M); per 1.67 M clocks the 200 MHz CPU
retires 0.30 M instructions where the 100 MHz CPU retires 0.66 M, i.e. CPI 11 in CPU clocks (the 100 MHz CPU: 2.5 in its clocks). The same without the store snoop (`SNOOP` = 0): 612,725 against 612,676 retired
instructions at 3.5 M clocks, so the snoop is not it. **Where the time goes** (retire pcs of a 4,000 clock window of snapshot 5, the vertex copy loop 0x8c2961b0 .. 0x8c296300 of the game): the loop is
`fmov @r4+,fr3 ; fmov fr3,@-r7` (store queue writes); the 100 MHz CPU retires one of these instructions per clock (dual issue), the 200 MHz CPU one per **5 clocks of the 100 MHz domain = 10 CPU
clocks** (each FMOV of the wrapper is a load into the scratch register, a command store with its data into the FPU, and for a store a round trip to read the FPU register, all one after the other because fr3 is reused:
dependent chain through the coprocessor wrapper). FP moves are 22 % of what JSR executes, so this alone halves the speed. The 200 MHz CPU is therefore NOT at pace parity on game code (kernels of section 5: 0.61 - 1.2).
**ChuChu Rocket stage 1** (Flycast snapshot `gfly/chu2/snap60`, stubs `~/dc-capture/chuchu/chu2_t60.*`, `chuchu.dcimg`, 30 M clocks, same sim builds): runs, a picture every **6.67 M clocks = 15.0 pictures / s** against 5.00 M = 20.0 pictures / s with the 100 MHz CPU (0.75). Not done: Sonic / SA2 snapshot sims, a profile by pc (`+prof=`).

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
"pace parity" picture of the campaign, not a speed-up. The JSR attract: 4.73 pictures / s against 9.99 / 9.99 / 10.42 (section 4.4).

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
* **CPU functional bugs found by the whole-SoC simulations (sections 3, 4.1 - 4.3): eight so far, all fixed** (EXPEVT power-on, LDC/STC DBR, FPU commands vs store queues, SR written by a missing LDC.L, stale instruction line,
  serializing instruction in a delay slot, check chain in a squash clock, LDS FPSCR not serializing). The CPU was tested by random instruction streams and unit tests, never on game code before this work: BIOS and JSR now run,
  ChuChu / Sonic / SA2 / the other games are untested on this CPU and will find more. Known deviations that were NOT fixed: a CCR store with OCI / ICI in a delay slot (found by address in M3: still the old refetch at
  the branch pc + 2); `LDC Rm,SR` / `LDC.L SR` are illegal in a slot (the manual says so too).
* **Speed: the 200 MHz CPU is still 1.7 times slower than the 100 MHz CPU on JSR (5.6 against 10 pictures a second after section 11; 4.7 at the start of this branch)**: section 11 pipelined the FP moves / commands (a copy loop 180 -> 60 clocks), took the
  coprocessor front end from 5 to 3 clocks per command, ran FDIV / FSQRT in the background and enlarged the BTB; what is left is the data-cache miss path (2.1 times the 100 MHz CPU's latency: a miss is a replay of 48 clocks), FCMP / STS FPUL (58 / 43 clocks)
  and the FP latencies (11.6). ChuChu stage 1 is at the 100 MHz CPU's pace (19.98 against 20.0 pictures a second).
* The 100 MHz domain's `VID_XSH(4)` (extra vertical blanking lines because the CPU is slower than the original) and the other pace settings of `dc_sys` / `gpu_spg` were tuned for the 100 MHz CPU; with a CPU of another pace they need a re-tune (docs/mem.md, pace parity note).
* Crossing: latency +15 ns on a write, +10 - 15 ns on a read; the sustained write rate is one beat per 100 MHz cycle (store-queue bursts at the full rate), the sustained read response one beat per 100 MHz cycle. The `x2o_*` paths have 0.3 - 0.6 ns of setup slack
  at 10 ns in the fits with the CPU far from the write queue (8 ns of data delay): a pipeline stage on the 100 MHz side (+104 flops) is the fix if it ever limits.
* The ordering argument of the crossing (section 2) assumes bu2_top's `dd_ok` rule; instruction fetches are not ordered against data writes, as with the 100 MHz CPU.
* MAC.W / MAC.L are not in this tree (parked on `cpu200-bu-mac`, +177 ALM).

## 9. What the user has to decide

1. Area: the CPU has to lose ~480 ALM (to the 99 % of today's fit) or the SoC drops a block of >= 500 ALM. Candidates measured / documented: audio cuts (-650 ALM for the whole sound block: no), the VMU card (-190), CD-DA (already out), the pad macros (-110..-190), TA_SPILL (-40),
   `ISP_HOLD` (-77..-95), in the CPU: the FLOAT / FTRC sharing of the 100 MHz CPU (`FPUSHARE`, -359 ALUT of its FPU) has no counterpart in `fp2` yet, the write buffer in MLABs (~-50), fewer copies for timing (closure cost).
2. Timing: a CPU that closes needs the harness settings (+425 ALM) and then still ~8 % of seeds in the harness: realistically the 200 MHz CPU needs a device with room (a bigger FPGA) or a CPU of the 100 MHz class in the SoC.
3. The CPU fixes of 4.1 - 4.3 (commits 36c29c13, c0de2eca, c74dbcd8, a0cf8b5c on `cpu200-soc`) have to be ported to `cpu200-bu` (the CPU owner branch): they touch `bu2_ifq`, `bu2_top`, `bu2_core`, `bu2_rr`, `bu2_tflag`, the decoder generator and `bu2_dec0.sv`.

## 10. How to build / run

* New in the second session: `tools/bu2_cmp.py <sim> 25 ...` (lock-step with CLRS / SETS in delay slots and pop chains; part of `tools/bu2_regress.sh`), `tb_snap.cpp`: `PCW_FROM / PCW_TO` print VBR, SZ and R15 too, `WLO / WHI` + `+talog=file` log the CPU's bus writes (`M` lines) for
  both CPUs. BIOS comparison with the 100 MHz CPU: `DUMPVRAM=f DUMPRAM=g TMUSKIP=60 build_bios_s1_c200/Vdc_sys dc_boot.bin +cycles=60000000` and the same with `build_bios_s1/Vdc_sys`. JSR: `make -C sim/soc snap CPU200=1 FIPR_SER=1 SB=build_snap_c200 SNAPCF="-CFLAGS -DCPU200BU" SNAPDEF="+define+CPU200BU +define+BU2_DBG -I../../rtl/fp2 -I../../rtl/bu2"`, then
  `build_snap_c200/Vsnap_top ~/dc-capture/gfly/jsr1/snap<N> ~/dc-capture/jsr/t<N>.rom +flash=~/dc-capture/jsr/t<N>.flash +disc=~/dc-capture/jsr/jsr.dcimg +cycles=50000000 +every=10000000 +idle=0` and `tools/jsr_report.py` on the logs (about 1 hour for 50 M clocks with three at once).

* Simulation: `make -C sim/soc CPU200=1 FIPR_SER=1` (`dc_top`, `build_s1_c200`; with `B=build_full_s1_c200 VEXTRA="+define+NO_CUTS +define+VGA480"` for `tools/soc_smoke.sh`'s configuration), `make -C sim/soc bios CPU200=1 FIPR_SER=1 VEXTRA=+define+BU2_DBG`,
  `make -C sim/soc snap CPU200=1 SB=build_snap_c200 SNAPCF="-CFLAGS -DCPU200BU" SNAPDEF="+define+CPU200BU +define+BU2_DBG -I../../rtl/fp2 -I../../rtl/bu2"`; `tests/soc/bench.S` with `-DKERNEL=n`.
* Fit: `DC_SCRATCH=<dir> tools/cpu200_vqm.sh <dir>/bu2_cpu.vqm` (optional `TECH=`, `OPTMODE=`), then `CPU_VQM=<dir>/bu2_cpu.vqm MACROS="CPU200BU TA_SPILL PADS=4 PADS_SHARE PADS_PULL PADS_A TRIG_BIN" QSF_LINES='set_global_assignment -name OPTIMIZATION_TECHNIQUE AREA' tools/pocket_batch.sh <tag> <seeds>`
  (at most 4 seeds); `NO_AUDIO=1` in `MACROS` for the audio-less variant; `tools/soc200_sta.tcl` in the project directory (`quartus_sta -t`) reports the four clock pairs.

## 11. FP performance (second session of `cpu200-soc`, 2026-12-15 afternoon): the FPU command port, the faster coprocessor front end

Order: the 200 MHz CPU must be at least as fast as the 100 MHz one on game code (JSR attract >= 10 pictures / s, ChuChu >= 20) without losing the 5.0 ns timing or the closure level. This section: the
profile, what was built, the numbers, what is still missing.  (Tools of the session: `sim/soc/tb_snap.cpp` `+rtrace=<file> +rtfrom= +rtto=` = every retired pc of the CPU with its clock (both CPUs),
`/tmp` scripts `rtprof.py` (clocks by the class of the retiring instruction, the pairs previous -> this class, the stall histogram) recreated from this text: classify the instruction word read from the snapshot's `ram.bin`,
attribute the clocks since the previous retire to the retiring instruction.)

### 11.1 Profile of the starting point (HEAD 75301f62, snapshot 5, clocks 8 M - 11 M of the 100 MHz domain = 6.0 M CPU clocks of 5 ns)

478,720 instructions retired = CPI 12.5 (the 100 MHz CPU, same code, same length of window: 1,219,749 instructions = CPI 4.9 in the same 5 ns units).  Clocks by class of the retiring instruction (clocks since the previous retire):

| class | instr | % clocks | clocks / instr |
|---|---|---|---|
| FMOV load | 48,716 | 23.5 | 28.9 |
| FCMP (+ the T read) | 6,764 | 17.6 | 155.9 |
| alu / other | 168,671 | 13.1 | 4.7 |
| FMOV store | 31,835 | 10.3 | 19.4 |
| integer load | 33,661 | 10.3 | 18.3 |
| pc-relative load | 21,206 | 7.2 | 20.4 |
| STS FPUL / FPSCR | 2,905 | 5.8 | 119.5 |
| the rest (branches, stores, FP ops, FMOV reg, FLDI, ...) | | 12.2 | |

The stall histogram: stalls of 60 clocks and more are 64 % of all the time (the 100 MHz CPU: 10 %); the long ones are FCMP / STS (28 % of the time), loads that miss the data cache (110 - 126 clocks each: replay of the
load every 24 clocks, so a fill that takes more than 24 clocks costs 48), FMOV loads / stores (the command channel).  Causes found: (1) FMOV load = `LD r28` + a wait of six clocks + a store of r28 to the window (the integer
pipe has no load-to-store forwarding) + the write channel of the wrapper (one write per 3 clocks) + the coprocessor front end (5 clocks per command); (2) FMOV store = a write buffer entry that waits for the register's
value, which the coprocessor delivers only when the whole FPU is quiet: it blocks the write path behind it; (3) FCMP / STS FPUL = an uncached read that executes the command: wait for quiet, push, issue, answer, then
the token path and the replay (24 clocks each): 80 clocks with an idle FPU, 160 on average in JSR because FDIV (74 clocks, exclusive: no younger FP instruction issues) is in front of 47 % of them.

### 11.2 What was built

* **FPU command port** (`bu2_dc`, `bu2_core`, `bu2_top`, `fp2_cop`, decoder generator): the FP commands (stores of the window: FP operations, LDS ...,FPUL / FPSCR) are no longer write buffer entries.  The micro-op
  has the new X control bit `XC_FPK`; at M4 it is committed like a store (same squash / fault / full gating) and goes to a register stage (M5) and from there straight into the coprocessor's command FIFO (`fpc_v / fpc_ir / fpc_d`).
  **FMOV @Rm,FRn is one micro-op `LDFP`** (`XC_FPL`: a load without an integer destination): at M4 the loaded word is the command's data (`st_data <= dq`), the command is the FMOV-load opcode with the register
  field (`st_ir`), and a load that missed is dropped one clock later (`fpc_missq`): the load replays like any other.  No r28, no six-clock wait.  **FMOV FRm,@Rn** (STFP) stays a write buffer entry (it carries the address
  and waits for the data) AND sends the command `F_ST FRm` through the port; the coprocessor executes it in program order like any other operation (scoreboard, no drain) and puts the register's value into a data FIFO
  (`sd_*`, 8 entries: at most the write buffer's 4 + the wrapper's two stages are outstanding) that the wrapper pops in the order of the entries.  The write buffer is no longer blocked behind an FP store's data by the FP
  commands that follow.
* **Back pressure** = the replay of the write buffer: `st_blk` (a register formed in M3: write buffer full, or the coprocessor FIFO is not ready for a command) replaces `wb_full` in the replay events and the commit gates.
  The coprocessor FIFO has 16 entries and `rdy_r = (q_n < 10)`; at most five commands are in flight behind the count, a command that arrives is always taken (no overflow: `$error` in the simulation).
* **Pointer-update micro-ops of the FP sequences inherit the base register's bypass** (`u_inh`, new step-table field `inh`; the bubble between two steps inherits too): `fmov @Rm+,FRn` and `fmov FRm,@-Rn` no longer wait six
  clocks for the register file (the old sequences had a `dep` wait on the pointer update).
* **fp2_cop front end at three clocks per command** (was five): the head register is refilled in the clock its entry moves on (`mv_d`), the issue register is refilled in the clock after the issue of a quick /
  pipelined operation (`d2_ld` armed from `i_iss`; exclusive operations keep the old rule because they hold the operand registers), and the destination of the operation issued two clocks ago is a hazard term of its own
  (`wm_h` / `hz_wa` / `hz_wb` in `fp2_fpu`: the scoreboard needs two clocks to show it).
* **FX reads** (FCMP, STS): the window read no longer waits for the write stages (`dd_ok`); FCMP with no exception possible is pushed into the FIFO at once and answered when T is written (not when the FPU is quiet);
  STS FPUL,Rn waits only for FPUL to be stable (`fpul_busy`), not for the FPU to be quiet; STS is a NOP micro-op followed by the read (the replay of the read comes six clocks later).
* **FDIV / FSQRT in the background** (PR = 0, no exception possible; `fp2_fpu`: new class `i_cb` / `g_cls = 3`): the divide waits for an idle FPU like an exclusive operation but does not block the operations behind it: they
  issue while it runs (a younger operation that reads or writes its destination waits in the scoreboard, a younger exclusive operation waits for the scoreboard to fall); its result is captured when the unit gives it
  (`bg_cap`), the destination was kept at the start (`bg_wi`) and the result is written through the exclusive operations' write stage in a clock the calendar leaves free (`bg_go`: no reservation for the next clock,
  nothing issued in the clock before); the flags go to FPSCR at the capture.  `fdiv` with independent FP work behind it: 302 -> 182 clocks per iteration of a small kernel.
* **Branch target buffer 16 -> 64 entries** (`bu2_ifq`, MLAB): the code of the game does not fit 16 windows of 8 bytes; about 13,600 of 34,000 taken branches of the JSR window were not predicted and cost 26 clocks each.
  (256 entries in M10K gave more speed but the core alone closed 0 of 16 seeds with it; 64 entries in MLAB closes 7 of 16 like the start.)

### 11.3 Numbers

**Game code** (`build_snap_c200`, 50 M clocks, same method as 4.4; 3 snapshots of JSR, ChuChu stage 1 30 M clocks):

| | baseline (75301f62) | command port + 3-clock front end + FX reads (`f1`) | final (`f2`: + background FDIV, 64-entry BTB) | 100 MHz CPU |
|---|---|---|---|---|
| JSR attract, pictures / s | 4.73 | 5.62 (5.45 / 5.45 / 5.99) | 5.62 (5.45 / 5.45 / 5.99) | 9.99 / 9.99 / 10.42 |
| JSR CPU build phase | 208.8 ms | 172.2 ms | 164.5 ms | 92 - 96 ms |
| ChuChu stage 1, pictures / s | 15.0 (6.67 M clocks a picture) | 19.98 (50.0 ms: three V-blanks, the 100 MHz CPU's pace) | 19.98 (3.00 V-blanks a picture, build phase 47.4 ms) | 20.0 |
| retired instructions in the 6.0 M-clock window of snapshot 5 (8 - 11 M clocks of the 100 MHz domain) | 478,720 (CPI 12.5) | 575,401 (10.4) | 600,968 (10.0) | 1,219,749 (4.9) |

The picture counts are quantised (a JSR picture is 10 or 11 V-blanks); the build phase and the retired-instruction count of a fixed window are the continuous figures.

**FP table** (clocks of 5 ns, `fpmeas.py`: differences of unrolled programs on the wrapper):

| | before | after |
|---|---|---|
| FADD / FMUL dependent | 29.6 | 30.4 |
| FADD / FMUL / FMAC independent | 6.1 | 3.9 |
| FMOV FRm,FRn / FNEG / FLDI / FLOAT independent | 5.4 | 2.8 |
| FMOV load, cached (with the pointer update) | 12.0 | 2.7 |
| FTRC | 15.2 | 14.6 |
| FCMP/GT + T read | 80.5 | 58.0 |
| STS FPUL,Rn | 51.3 | 42.8 |
| FDIV / FSQRT (alone) | 77.1 / 74.1 | 72.0 / 72.0 (and the work behind it runs: 302 -> 182 clocks per iteration of a divide + 5 independent FP operations) |
| FIPR / FTRV | 79.2 / 79.2 | 83.2 / 77.8 |
| FSCA | 103.2 | 104.5 |
| copy loop `fmov @r3+,fr3 ; fmov fr3,@-r5` x 6 + loop (tests/bench style, `cpy.S`) | 180 clocks | 60 clocks |

**Kernels of section 5** (clocks of the 100 MHz domain; `tests/soc/bench.S`; 100 MHz CPU / 200 MHz CPU): 0: 541,245 / 480,553; 1: 333,281 / 277,535; 2: 437,192 / 455,333; 3 (FMAC chain + FIPR): 496,276 / 812,703 (unchanged:
the FPU's own latency); 4: 650,606 / 606,653; 5: 1,095,989 / 937,409; **6 (new: 4,000 dependent loads that each miss the data cache): 83,969 / 161,923**; 7 (the same behind a store): 88,037 / 171,717.
Kernels 6 and 7 are the data-cache miss latency: **2.1 times the 100 MHz CPU's** (17 against 36.5 clocks of 100 MHz per miss).

**CPI table** (`tools/bu2_bench.sh +rlat=6`): unchanged (alu_dep 1.857, alu_ind 1.143, loop 2.000, calls_b/i 2.222, calls_s 7.712, memcpy_s 2.984, sumload_s 2.140).

### 11.4 Verification

`tools/bu2_regress.sh 12 1`: 34 of 34 sets match; `tests/asm` on the wrapper: 42 of 51 (the same nine known failures); random FP programs (`fpcmp.sh`, reference cores `sim/build_s1` and `sim/build_s1l`, mixes "" q v qf vf f p pf, 60 seeds each): 0 differences;
new directed tests used during the work are in the scratchpad only (`ldt`, `fsch`, `fc2`, `fdk` ...).  Bugs found on the way (all fixed): the cop accepted a command only when `rdy_r` was set although the core had committed it (lost
commands), the sequences of `fld` / `fldr0` with SZ = 0 still had a second micro-op (decoder `FQ_SZ1`), a pointer-update micro-op behind a bubble did not inherit.  The BIOS boot (`tb_bios`, 60 M clocks) ends in the same state as the 100 MHz CPU's: **video memory (8 MB) byte-identical** (main RAM: 13 bytes differ, timing dependent), last pc 0x8c0d9fca (100 MHz CPU 0x8c0d9fc0), 526,553 accesses to the sound block (the same).

### 11.5 Closure and area (16 seeds, 5.0 ns, Quartus 25.1 Standard, the campaign's harness)

| | start of this session | final |
|---|---|---|
| core alone (`bu2_core`) | 7 / 16 closed, mean -0.033, ALM 3,662 | 7 / 16 closed (+0.15 .. -0.37), ALM 3,769 (+107) |
| fp2_cop alone | 5 / 16 (worst -0.31), ALM 2,570 - 2,620 | **12 / 16 closed** (+0.39 .. -0.30), ALM 2,651 |
| whole design (`bu2_top`, harness, flat flow) | 1 - 6 of 32 | **1 / 16 closed**, mean worst slack about -0.19 (+0.00 .. -0.56), ALM 6,629 (harness, M10K 39): the flat flow is where it was (1 - 6 of 32); the preserved-partition QXPs of session 8 (`study/bu2/qxp`) are for the old core / coprocessor RTL and have to be regenerated (steps 1 - 2 of the preserved-partition flow of docs/cpu-200mhz-incremental.md, ~40 minutes of fits): not done |

Closure of intermediate states (core alone, same harness): the command port (`p1c`) 9 / 16, ALM 3,729; the final RTL without the BTB change 4 / 16, ALM 3,717; **a 256-entry M10K BTB 0 / 16** (rejected), the 64-entry MLAB BTB 7 / 16.
The fp2_cop with the 3-clock front end (before the background divide): 10 / 16 closed, ALM 2,548.  The equivalent-netlist noise of the campaign (about 0.15 ns on 8 seeds) applies to all of these.

### 11.6 What is left (the 200 MHz CPU is still about 1.7 times slower than the 100 MHz one on JSR) and what to do

1. **Data-cache misses are 2.1 times as slow** (kernel 6): a miss is a replay: the load is squashed and refetched, it comes back to M4 24 clocks later and finds the line missing unless the fill took less than 24 clocks (a fill never does:
   the memory alone is 26 clocks), so a miss costs 48 clocks plus the loop.  In the JSR window 13,000 loads (27 % of the time) are such stalls of 110 - 126 clocks (the 100 MHz CPU's: about 60).  A stall-capable miss path is needed
   (hold the missed load in a buffer and complete its register write when the fill is done, refetch only what was squashed behind it), or the redirect of a missed load has to be delayed to arrive when the fill ends.  The fill itself can be shortened by
   about 10 clocks: `bu2_dfill` writes the eight words into the array only after all of them have arrived (states V, V2, W, S1, S2, T: 17 clocks after the last word).
2. **FCMP and STS FPUL are still 58 / 43 clocks** (the uncached read executes the command and the data comes back through the token path: the first replay of the read comes 24 clocks after the miss event, the answer is ready a few clocks later: 48).
   In the JSR window 9,900 FCMP take 120 clocks each (20 % of the time): the rest of the wait is the FP operations in front (FTRV / FIPR 78 - 83 clocks, FDIV 72, FTRC 15 + the front end) -- FCMP and BT after a divide should not
   wait for the divide's issue.  Needed: the result of FCMP / STS not through the cache's token (a command in the port + a result FIFO that the read pops, with a token against the replay duplicating the command, or an FP-to-T path in `bu2_tflag`).
3. **FP latencies**: FADD / FMUL dependent 30 clocks (the 100 MHz CPU: 18), FIPR 83 / FTRV 78 (46 / 52): the FMA is 22 stages and the dependent issue waits for pend -> pc16 -> hz (4 clocks after the write); forwarding of the result into the
   operand read and a shorter FIPR loop (`FMA_CD` 14) would give about 5 clocks / 25 clocks.
4. **Unpredicted taken branches** still cost 26 clocks (34 % of the JSR window's 34,000 taken branches); a BTB in M10K needs its read path restructured (0 / 16 closure as built).
5. **Area** (+900 ALM over the shipping CPU, section 6): the 100 MHz CPU's FPUSHARE (FLOAT / FTRC on the FMA unit, -200 ALM) has no counterpart in `fp2_fma`; the wrapper (743 ALM in the harness: write stages, response FIFO, store queue) and the decoder copies for timing are the rest.

**Area of the whole design (harness, one seed of the final RTL, ALMs of the fitter's hierarchy: own / tree):** harness ports 249 / -; `bu2_top` wrapper 332 own (6,379 tree = core 3,495 + coprocessor 2,472 + wrapper and store queue 412); core: `bu2_rr` 987 / 1,250 (with the register file), decoder `bu2_dec0` 691 + `bu2_dec` 95 + `bu2_fsdec` 21 = 807, `bu2_ifq` 556 / 717 (the 64-entry BTB is 118 of it), `bu2_dc` 228 (+17 M10K), `bu2_x` 147, `bu2_mulu` 116, `bu2_shd` 87, `bu2_wb` 86, `bu2_dfill` 80, core own 143; coprocessor: `fp2_fma` 733, `fp2_fpu` own 670, `fp2_divsqrt` 259, `fp2_misc` 250, `fp2_trig` 163 (+5 M10K), `fp2_cmp` 68, `fp2_cop` own 181 (FIFOs, front end).
Against the shipping 100 MHz CPU (5,489 ALM in the SoC; 6,273 in the same harness without `FPUSHARE`): the coprocessor is the size of the 100 MHz FPU (2,472 against 2,422), the integer part (core + wrapper 3,907 + 80 against 3,583 with the 100 MHz CPU's caches) is where the extra ~500 ALM are, and `FPUSHARE` (-200) has no counterpart.  **Options to cut the CPU's area** (measured / estimated): (1) FLOAT / FTRC on the FMA unit as `FPUSHARE` does for the 100 MHz FPU: `fp2_misc` -250 + about 50 for the operand overrides, +3 clocks on FLOAT / FTRC (their share of JSR is 1.7 %): about -200; (2) the BTB in M10K: -118 ALM, but needs its read path restructured to close (the straight M10K version closed 0 / 16); (3) the decoder / operand-select copies for timing (`bu2_dec0`, `bu2_rr`: `dq_ir` x5, private cones; `tools/bu2_rstsplit.py`): about -150 .. -250 at a closure cost; (4) `fp2_trig` (FSCA / FSRRA, 163 + 5 M10K): microcode on the FMA unit would be -150 but FSCA is 0.02 % of JSR and slow; (5) the data FIFOs of the port (`q_*` 16 x 48, `sd_*` 8 x 32 in MLAB: about 60 ALM): 12 / 4 entries -20; (6) the crossing's 62 ALM and the wrapper's response FIFO are as small as they got in the campaign.

Entity table of that fit (own / tree ALMs, units with 60 or more):

```
entity                              ALMs(own) ALMs(tree)   regs  M10K  DSP
|bu2_top_top                              249       6628    239    39    4
|bu2_top:u|                               332       6379    811    39    4
|bu2_core:core|                           143       3495    624    26    3
|bu2_dc:dc|                               228        228    571    17    0
|bu2_dec:dec|                              95        807    233     0    0
|bu2_dec0:g|                              691        691   1655     0    0
|bu2_ifq:u_if|                            556        717   1619     9    0
|bu2_rr:rr|                               987       1250   2193     0    3
|bu2_mulu:mu|                             116        116    308     0    3
|bu2_shd:shd|                              87         87    150     0    0
|bu2_wb:wbuf|                              86         86    293     0    0
|bu2_x:alu|                               147        147    147     0    0
|fp2_cop:g_fpw.fpw|                       181       2472    580     5    1
|fp2_fpu:fpu|                             670       2240   1411     5    1
|fp2_cmp:cmpu|                             68         68     61     0    0
|fp2_divsqrt:dsq|                         259        259    537     0    0
|fp2_fma:fma|                             733        733   2381     0    1
|fp2_misc:msc|                            250        250    711     0    0
|fp2_trig:trg|                            163        163    494     5    0
```

## 12. Third session of `cpu200-soc` (2026-12-15 evening): area options 1 and 2, the data cache miss path (work in progress)

### 12.1 FLOAT / FTRC on the FMA unit (commit 3d5ef2bc; the 100 MHz unit's `FPUSHARE` ported to `fp2_fma`)

`fp2_pkg::FP_SHARE = 1`: `fp2_misc` is not instantiated (its FCMP half `fp2_cmp` stays), `fp2_fma` has the ports `in_fl`, `in_ft`, `in_i` (the integer of FLOAT = FPUL).  FLOAT = C + P (C the unsigned pattern of the integer, exponent 158, 24 + 8 mantissa bits
`cn = {mc, ml, 16'd0}`; P = -2^32 for a negative integer through the product of two operands with the right flags); FTRC = x * 1.0 + 2^31 with the low 20 bits of the aligned smaller operand cleared before the complement (R11); the sum is the integer in offset binary.
The integer then travels through the normaliser stages with the shift amounts forced to 0 (`gi15`, `lz17`, `lzf17` by the FTRC tag `ftq[k]`, a shift register beside the pipeline: `ftq[22]` is the tag of the last registers: the rounder has the extra stage R20a), its class (in range / +big / NaN or -big / below one, from the operand's exponent: R2, R3, `ct3 .. ct7`) rides in the exponent field
(`el8 = class - 1`, the normaliser adds 1 back), the low nine bits in `lw19 .. lw21`, and R22 packs it (`{~sm21[22], sm21[21:0], lw21}`, 0x7FFFFFFF / 0x80000000 + V, 0).  In an inner product the controller's start registers (`c_fl`, `c_ftrc`) stay set: the FMA ignores `in_fl` / `in_ft` when `in_chain != 0`.
`fp2_cop`: FLOAT / FTRC count as FMA-class operations (`d1_fma`, write slot 3, FTRC `g_fmaop = 0`); `fp2_fpu`: `in_fl` / `in_ft` from `g_fop` (pipelined) or `c_fl` / `c_ftrc` (exclusive), `ft_f[FMA_LAT-1]` sends an FTRC result to FPUL (`p_fu`, `fu_msx`).
Tests: `make -C sim/fp2 fma float ftrc` then `FPU_SIM_ROOT=$PWD/sim/fp2/root python3 tools/test_fpu.py fma|float|ftrc N seed` (1.1 M vectors each over 7 seeds: 0 mismatches against `fpu_model.py`), chain 0 mismatches, `tools/test_fsca.py` 0 wrong, `tests/asm` 42 of 51 (the same nine), random FP mixes 100 seeds x 8 mixes identical to the reference.
A bug of the first version that the unit tests cannot see (one operation kind per run): the tag chain was one stage short at the end (an op behind a FTRC took its class): the mixes with FIPR / FTRV and FLOAT / FTRC around them found it.

| | before | after |
|---|---|---|
| `fp2_cop` alone, ALM (16 seeds, 5.0 ns) | 2,651 | **2,444 (-207)** |
| closure | 12 / 16 | **15 / 16** (+0.32 .. -0.23) |
| FLOAT independent / FTRC + `sts` (clocks of 5 ns, `fpmeas`) | 2.78 / 14.6 | 3.88 / 28.7 (FLOAT / FTRC latency 11 -> 25 clocks: FTRC and FLOAT are 1.7 % of the JSR window) |

### 12.2 Branch target buffer in M10K (commit c5c588f3)

`bu2_btram` (64 x 62 bits, M10K, zero at power up): the read address is a register next to the block (`rb_q <= ra_d[5:0]`: the next-address cone of the instruction RAM), the block's output register is the stage `bt1`: same latency, the prediction path is not touched.
Core alone: ALM 3,769 -> **3,670 (-99)**, M10K +2, closure **6 / 16** (7 / 16 before: inside the +-2 noise; the worst paths are not the BTB's), CPI table unchanged, `bu2_regress.sh` 34 / 34.

### 12.3 The data cache miss path (branch `cpu200-soc-misspath-wip`, commit 12b773fe: NOT correct yet, not merged into `cpu200-soc`)

Profile (kernel 6 trace, clocks of 5 ns): miss at M4 = t0; request on the bus t0 + 2; first beat t0 + 15 .. 21 (memory 13 clocks of 100 MHz); replay of the load back in M1 at t0 + 24 (a miss again: the fill is not in the array), third pass at t0 + 48 (tag valid: the fill wrote the words only after all eight had arrived and the tag
17 clocks after the last).  Built (in the work copy, tested there):
* **bu2_dfill**: the old tag is invalidated at once (V, V2 run beside the request), every word is written into the array as it arrives (`av` words received and not written, `wgo`), `nwr` counts the array writes (`fl_nv`: 3 clocks late, readable by a load in M2), `rcv` the words received.
* **bu2_dc: hit under fill**: a load whose line is the line under fill and whose word is already in the array hits (`fh_q`, `ldc <= m3_ld & ~sq & ~fh_q`: no new term in the miss cone).  A store to the line: a word the fill has written is updated by the store itself (`fu2` into `stw_q`), a word still to come
  keeps the line invalid (`fl_dirty`, `fkill`: no hit under fill), an FP store always keeps it invalid, a store through the uncached alias holds the write buffer until the line has been read (`fl_ast`, `wr_hold` in `bu2_wb`): the cache semantics of `cacheocbp1` / `cacheef1` / `pop1`.  Loads within four clocks of a store to the line miss (`fm_q`).
* **Front end hold** (`hold` in `bu2_rr`: `stall_nx = stall_q ? rem_nz | (hold & d_v) : any_w | (hold & u_v)` in all 13 stall copies: one copy missed gave an instruction skipped in the decoder, found by `pop1`): from the accept of the fill until the word of the load that missed has been received (`rcv > kw`), the first refetched micro-op waits in RR, so the replayed load
  reaches M1 when its word is in the array (the replay is 24 clocks, the fill 25 - 30).
Kernels (clocks of 100 MHz; 100 MHz CPU / 200 MHz CPU of section 11 / this branch): 1: 333,281 / 277,535 / 272,559; 2: 437,192 / 455,333 / 455,211; 3: 496,276 / 812,703 / 812,699 (the FPU's latency); 4: 650,606 / 606,653 / **465,548**; 5: 1,095,989 / 937,409 / **781,311**; **6: 83,969 / 161,923 / 100,306**; **7: 88,037 / 171,717 / 104,039**.
Verification state: `bu2_regress.sh 12 1` 34 / 34 (+ step 25, 160 seeds x 4 latency sets), `tests/asm` 42 / 51 (the nine known), BUT the random FP mixes differ (6 of 30 seeds of the plain mix, 14 of 30 of the quick mix; minimal program `fmov.s @r9,fr14 ; fmov.s fr7,@r9 ; fmov.s @r9,fr2`: the last load gets 0 instead of the stored word:
an FP store / FP load on a line that is being filled).  Experiments: with the hit under fill switched off (`fh_q = 0`) the program passes, with the hold off (`BU2_NOHOLD`), the store update off (`wlf = 0`) it still fails, so the fault is a load that hits under fill; the failing program runs with SZ = 1
(`fschg` before it: `fmov.s` moves a pair of words, two micro-operations, here across the line boundary 0x5010fc / 0x501100): the first micro-op of the pair hits under fill, the second misses (next line, the fill FSM is busy), the instruction is replayed from its first micro-op, whose command (LDFP / F_ST) has already gone through the
command port once: the hit under fill makes this much more frequent (before, the first micro-op of a pair that missed was a miss itself).  To do: make the replay of a pair idempotent (drop the commands of the micro-ops already sent, or make a load that completes early wait for the pair), then rerun the mixes.
Not measured: JSR / ChuChu, BIOS, closure of this RTL (core-alone fit of an earlier state of it, `core_mp`, 16 seeds at 5.0 ns: **1 / 16 closed**, 13 worse than -0.1 (-0.58 .. +0.03), ALM 3,683, M10K 28; worst path `rr|br_q -> fill|wa_q`: the new write-register / count cones of `bu2_dfill` and the hold in the stall cones need restructuring before it can be kept; results in `study/bu2/core_mp_b*`).  Open.

### 12.4 What was not done in this session

FCMP / STS FPUL (step 2), FP latency forwarding (step 3), unpredicted taken branches (step 4), option 4 (`fp2_trig` as a sequence on the FMA: an experiment without the duplicate register stages `rq_r`, `rh_r`, `tr_aq / bq / cq` passes `tools/test_fsca.py` (407 values, 0 wrong); its fit was not run), the whole-design closure of the committed state (16 seeds flat).
## 13. Fourth session of `cpu200-soc` (2026-12-15 night): the miss path merged, the profile after it

### 13.1 The two bugs behind the FP mix differences of the miss path (FIXED, merged: commit a7ac92b4)

The hypothesis of 12.3 (the replay of an SZ = 1 pair repeating the first micro-op's FPU command) was **wrong**: with the cases below fixed, the mixes with line-crossing pairs (new mix `x`, below) and the directed pair test pass, and
a pair that is replayed repeats an idempotent command (a load) or none (a store has no FPU side effect before its write buffer entry).  Found by shrinking the failing programs (`tools/fp_bisect.sh` / `fp_shrink.py` method, work copies in the scratchpad) and a debug print in `bu2_dc` / `bu2_dfill`:
1. **An FP store never reached the fill's dirty logic.**  In the data cache an `fmov FRm,@Rn` (STFP, size 3) is a *cache maintenance micro-op* (`m2_cop` = 1: it invalidates the line of its index when the tag is valid, `oc_d`); the store-to-the-line-under-fill terms
   `s_ln` / `s_la` were written `m2_st & ~m2_cop & ...`, so the store was invisible to them: a load that hit under the fill (or the tag written valid at the end of the fill) returned the memory word from before the store.  Minimal program: `fmov.s @r9,fr14 ; fmov.s fr7,@r9 ; fmov.s @r9,fr2` on a cold line (fr2 got 0).  Fix: `(~m2_cop | m2_fps)` in both terms.
2. **The tag was written valid in the clock after a store had been seen** (`f_twd` looked at `dirty` and `fl_dirty`, but `st_hit_line` = `fl_dirty` one clock later was not in the T-state clock's term and the watch states start a clock after T): a store to a word the fill had
   not yet written (the written-word count is three clocks late), seen two clocks before T, left a valid line holding the memory word.  Fix: `~st_hit_line` in the tag write data.  Found by the plain quick mix on seeds 26 / 32 / 38 ... (7 of 100 with the first fix alone).
Tests: `tests/asm/fppair1.S` (SZ = 1 pairs across a line boundary: load / store / load; passes before and after, a regression test for the hypothesis), `tests/asm/fpfill1.S` (a store (FP or integer) at every delay 0 .. 39 after a miss (FP or integer load, word 0 or 7), words 0 / 3 / 7, read back by integer and FP loads: fails on the first bug
with exit 1, does not reach the timing window of the second), the FP mix generator's new mix `x` (`tools/gen_fp.py`: the pointers start at word 7 of a line, so the SZ = 1 pairs cross a line; `tools/fp_fpcmp.sh` runs it).
Verification of the merged tree: random FP mixes, 100 seeds each, mixes "" q v qf vf f p pf x qx vx fx: **0 differences** (before the fixes: 6 / 30 and 14 / 30); `tools/bu2_regress.sh 12 1` 34 / 34 and step 25 160 seeds x 4 latency sets all match; `tests/asm` 44 of 53 (the nine known failures, two new tests pass); CPI table unchanged
(alu_dep 1.857, alu_ind 1.143, loop 2.000, calls_b/i 2.222, calls_s 7.712, memcpy_s 2.984, sumload_s 2.140).

### 13.2 Closure of the miss path (core alone, 16 seeds, 5.0 ns)

| RTL | ALM | closed | mean worst slack |
|---|---|---|---|
| committed before (BTB in M10K, `core_o2`) | 3,670 | 6 / 16 | -0.088 |
| first complete miss path (`mp3`, 12 seeds) | 3,680 | 0 / 12 | -0.236 (worst families: `miss_qr -> fill wd_q / dd_req / Equal1`, `br_q -> fill wd_q`) |
| **restructured (`mp4`, merged)** | 3,677 - 3,689 | **6 / 16** | **-0.037** |
The restructuring (`bu2_dfill`, `bu2_core`, `bu2_rr`): the fill's request registers (`inv_r uc_r uw ltop lidx ltag wp` and the counters) follow the miss registers in **every idle clock** (the clock in which the request is accepted is the last one) instead of loading on `s[I] & miss_q`, so the enables of the line buffer
path and of `wd_q / wa_q` no longer depend on the decision of the load that missed (physical synthesis had retimed `miss_qr` into those cones); `sw_last` (the last index of the sweep) and `fl_bsy` are registers; the front end `hold` is four registers (one per group of stall copies).

### 13.3 Speed with the miss path (clocks of the 100 MHz domain; 100 MHz CPU / before (12) / after)

| kernel | 100 MHz CPU | 200 MHz before | 200 MHz now |
|---|---|---|---|
| 0 dependent integer chain | 541,245 | 480,553 | 480,540 |
| 1 cached loads / stores | 333,281 | 277,535 | 272,559 |
| 2 calls + stack | 437,192 | 455,333 | 455,211 |
| 3 FMAC chain + FIPR | 496,276 | 812,703 | 812,699 |
| 4 streaming copy 256 KB | 650,606 | 606,653 | **465,548** |
| 5 write 256 KB, read back, compare | 1,095,989 | 937,409 | **781,311** |
| 6 4,000 dependent loads that miss | 83,969 | 161,923 | **100,306** |
| 7 the same behind a store | 88,037 | 171,717 | **104,039** |

Game snapshots (`build_snap_mp`, 50 M clocks): **JSR attract 6.31 pictures / s** (5.99 / 5.99 / 6.66; mean of the runs 6.22; before 5.62; 100 MHz CPU 9.99 / 9.99 / 10.42), CPU build phase 150 ms (164.5 before, 92 - 96 for the 100 MHz CPU);
**ChuChu stage 1: 19.98 pictures / s** (50.0 ms, 3.00 V-blanks, build phase 47.5 ms: the 100 MHz CPU's pace; the rest is the render).

### 13.4 Where the JSR time is now (retire trace of snapshot 5, 8 - 11 M clocks of the 100 MHz domain = 6.0 M clocks of 5 ns; `+rtrace`, `tools/fp_rtprof*.py`)

655,817 instructions retired (CPI 9.15 in 5 ns clocks; before the miss path 600,968; **the 100 MHz CPU 1,512,519 in the same window, CPI 3.97 in the same units**).  Clocks by class: FCMP 22.2 % (9,997 x 133 clocks), alu / other 17.4 %, FMOV load 15.4 % (14.3 clocks each), FMOV store 10.1 %, integer load 8.9 %, pc-relative load 7.2 %,
STS FPUL 5.3 % (2,351 x 136), branch 4.9 %, FP arithmetic 2.4 %.  The 100 MHz CPU in its window: FCMP 1.2 % of the time, FMOV load 4.9 %, FMOV store 3.0 %, FDIV 0.8 %.
Stall lengths: 16 - 32 clocks 17.4 % of the time (42 K events: one replay = the refetch distance of 24 clocks: unpredicted branches, FSCHG, one-pass load misses), 48 - 100 clocks 24 %, 100 - 300 clocks 33 % (the FPU's dependent chains and the token path).
* **One loop is 25 % of the time**: the vertex transform at 0x8c235026 .. 0x8c235078 (2,935 iterations of ~502 clocks): six `fmov @r3+` (the first misses: 31 clocks), `ftrv`, `fipr`, `fdiv`, then `fcmp/gt fr15,fr3` waits **214 clocks** (FTRV 78 -> FIPR 83 -> the FCMP's token path: 12 % of the whole window in this one instruction),
  the second `fcmp/gt` 66, two `fschg` 24 each (**FSCHG serializes: the instruction behind it is refetched, 24 clocks; 15,296 FSCHG in the window = 6 % of the time**), `fmac` 24, `fmov fr0,@-r2` (store queue) 14.6.
* FCMP / STS FPUL through the token path (28 % of the time): the FP work in front of them is intrinsic, the token path adds about 25 - 45 clocks to each (12.3 K of them: 5 - 8 % of the time).
* What was designed and not built (see 13.6): FSCHG without refetch, FCMP / STS result FIFO.

### 13.5 FP latency of the coprocessor against the 100 MHz unit (same units: clocks of 5 ns): FADD chain 30 / 18, FIPR 83 / 46, FTRV 78 / 52.  These dependent chains (FTRV -> FIPR -> FCMP in the loop above = 214 clocks) are the largest single cost of JSR now.

### 13.7 FSCHG without the refetch (the decoder tracks SZ itself)

FSCHG was a serializing instruction (class 18): the instructions behind it were decoded with the old FPSCR.SZ, so the commit of FSCHG at M4 refetched everything after it (24 clocks, 15,296 FSCHG in the JSR window = 6 % of the time).
**Now** `bu2_dec0` (generator `tools/bu2_gen_dec.py`, regenerated) keeps its own copy of SZ: `dsz` toggles when an FSCHG passes the P -> B edge (`p_ir == 0xF3FD`), so the next instruction is decoded with the new SZ; `b_sz` = the SZ the instruction in stage B was decoded
with (used for `b_seqc` at the P -> B edge via `dsz`, and for the step table `u_fid`, `u_more` and the immediate of `FMOV FRm,@-Rn` (-4 / -8: `g_infp`) in the stages behind it, where the old code read the live `fsz`); after every decoder flush `dsz` follows the architectural SZ (`fsz` of `bu2_tflag`)
until the first instruction is decoded again (`dsz_sync`).  Why the recovery is safe: every flush of the decoder comes from an event at M4 (`br_q`, replays, exception entry: `flush_dec` is the registered redirect of RR), and an FSCHG older than the event has been committed at M4 (`r_fsz` toggles at the end of its M4 clock)
before the flush reaches the decoder, one that is younger is killed with everything else (it never toggled `r_fsz`).  The FSCHG micro-op keeps class 22 (the architectural toggle at M4) and loses class 18 (the serialization); LDS Rm,FPSCR / LDS.L @Rm+,FPSCR still serialize.
A latent bug showed first: the base micro-op's immediate of `FMOV FRm,@-Rn` read the live `fsz` (-4 or -8), a stored pair went to the wrong address with the decoder one FSCHG ahead of the architecture; now `b_sz`.

### 13.8 Uncached reads: one word, the token 10 clocks sooner, the front end holds (FCMP / STS FPUL and every register read)

An uncached read (P2 / P4: the FPU window of FCMP / STS FPUL, device registers, the boot ROM) was a line fill of eight junk words behind the one that matters: V, V2, W (8 words), S1, S2, T, W1 = the token 17 clocks after the data had arrived, and the replayed load
(it comes back 16 - 24 clocks after the miss) found no token, missed again and came back 24 clocks later.  Changes in `bu2_dfill` / `bu2_core`:
* **the word alone**: `rp` starts at the word and `sent` at 7 (one write, the address `{lidx, uw}`), no S2 / T / second tag write: the tag `{invalid, tag}` of the index (the hit compare of the token wants the tag bits) is written at V; V / V2 run at the accept beside the request (as for a cached fill) and W
  starts at the end of F; the token (W1) follows the array write directly: **token 17 -> about 11 clocks after the answer** (STS FPUL: accept 240, answer 247, token 257 -> 253).
* **hold**: the uncached accept (`uc_acc`) also arms the front-end hold of 12.3 (`h_acc`), released when the token is up (`h_sent` = 8 from W1): the replayed load waits in RR instead of missing again every 24 clocks.  A timeout of 255 clocks stays.
Single instructions (`fcmp/gt` + `bt`, `sts fpul,r2`, clocks of 5 ns for the whole small program): FCMP 479 -> 442, STS 437 -> 413.
JSR window (snapshot 5, 6.0 M clocks): retired 682,680 (FSCHG) -> 685,269 (one word) -> **693,297** (hold); FCMP 136 -> 121 clocks each.  Tests: bu2_regress 34 / 34 and step 25 160 seeds x 4 latency sets, `tests/asm` 45 of 54 (the nine known), FP mixes 100 seeds x 14 mixes.

### 13.9 Tried and not kept
* **BTB with 256 entries** (`BTI` = 8; M10K): JSR window 655,817 -> 670,245 retired (+2.2 %), but core alone closure 0 of 6 seeds (mean -0.27): rejected, as in 11.5.
* **`fp2_trig` trimmed** (FSCA's registers are copies of the table's output: removing `rq_r / rh_r / tr_aq / tr_bq / tr_cq`: fp2_cop alone ALM 2,430 -> 2,393 (-37), closure 15 / 16 -> 10 / 16; only the copies `sac cac n6c s6c`: ALM about 2,420 (-10), 8 of 9 seeds closed): FSCA is already a sequence on the FMA unit (213 angles + 106 roots exact, 0 wrong in both), the area is flops, the gain is at the noise level: not committed.
