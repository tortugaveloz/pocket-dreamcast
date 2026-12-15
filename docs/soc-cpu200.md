# The 200 MHz CPU (bu2_top) in the whole SoC (branch `cpu200-soc`, 2026-12-15; CPU bugs of the whole-SoC simulations: sections 3, 4.1 - 4.4)

Order of the user (2026-12-15): take the best CPU fit of the 200 MHz campaign (RTL `5d51bc80`, "p3", docs/cpu-200mhz-incremental.md sessions 8 - 11), put it in the whole
Dreamcast SoC of the Analogue Pocket, try to close the WHOLE design, first WITHOUT CD-DA, then look at CD-DA again. This file: what was built, how it is verified, what the numbers are
and why the answer (so far) is "does not fit / does not close". Everything is local (no push, nothing installed on the SD card, no kit built).

## 0. Result in one screen

| question | answer |
|---|---|
| the crossing | built, simulated, STA covers it (section 2) |
| functional (sim) | smoke 5/5 seeds, tests/asm 42 of 51 (only the 9 known failures: cache1 cache2 cacheef_ocbi1 mac1 mac3 mac4 mac5 sys1 wrongpath1), `bu2_regress.sh` 34 of 34 sets match (incl. the new step 25), run_fp 1..40 match; **the BIOS boots to the game loader and its video memory is byte-identical to the 100 MHz CPU's at 60 M clocks (4.1); the JSR attract runs (snapshots 5 / 9 / 13, 50 M clocks) but at 4.73 pictures a second, 0.47 of the 100 MHz CPU (4.4)** |
| speed (sim) | kernels: section 5 (0.61 .. 1.2 of the 100 MHz CPU); **JSR attract 4.73 pictures / s (9.99 / 9.99 / 10.42 with the 100 MHz CPU): FP-move bound (4.4)** |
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
* **Speed: the 200 MHz CPU is half as fast as the 100 MHz CPU on JSR (4.7 against 10 pictures a second)**: the FP moves go through the coprocessor wrapper one after the other (10 CPU clocks per FMOV in a copy loop, 4.4). A
  pace re-tune of the SoC (`VID_XSH`, `SPG_ADAPT`) does not help; the CPU's FMOV / FP store path needs a redesign (pipelined FP register moves) or the clock gain is lost on FP-heavy games.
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
