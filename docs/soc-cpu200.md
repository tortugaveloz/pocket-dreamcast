# The 200 MHz CPU (bu2_top) in the whole SoC (branch `cpu200-soc`, 2026-12-15)

Order of the user (2026-12-15): take the best CPU fit of the 200 MHz campaign (RTL `5d51bc80`, "p3", docs/cpu-200mhz-incremental.md sessions 8 - 11), put it in the whole
Dreamcast SoC of the Analogue Pocket, try to close the WHOLE design, first WITHOUT CD-DA, then look at CD-DA again. This file: what was built, how it is verified, what the numbers are
and why the answer (so far) is "does not fit / does not close". Everything is local (no push, nothing installed on the SD card, no kit built).

## 0. Result in one screen

| question | answer |
|---|---|
| the crossing | built, simulated, STA covers it (section 2) |
| functional (sim) | smoke 5/5 seeds, tests/asm 32 of 41 (the 9 known failures), `bu2_regress.sh` all match, BIOS boot and JSR: section 4 |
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
| `tests/asm` on the wrapper (`SIM=sim/bu2/b_top4/Vsh4_top TBOPT=+bgap=2`) | **35 of 44** pass; the 9 failures are the known ones (cache1 cache2 cacheef_ocbi1 mac1 mac3 mac4 mac5 sys1 wrongpath1); new and passing: sq4, dbr1, isr1, ldcsr_miss, ldsl_miss |
| `tools/bu2_regress.sh 12 1` (core against the ISS, 15 steps x 2 latency sets) | all 30 sets match (after the decoder regeneration and the SR change of section 3) |
| BIOS boot (`sim/soc/tb_bios.cpp`, the user's `dc_boot.bin`, `TMUSKIP=60`, 60 M clocks) | 100 MHz CPU: runs to the game-loader area (pc 0x8c0d9fc0), 999,008 video-memory writes, sound CPU released at clock 24.1 M, 526,553 accesses to the sound block. **200 MHz CPU: stops at clock 5,811,614 in the ROM's own exception handler (VBR 0, EXPEVT 0x180 = illegal instruction at 0x8c000120)** (section 4.1) |
| Jet Set Radio attract (5 / 9 / 13 Flycast snapshots, 50 M clocks, `tools/jsr_bench.sh` method) | see section 5 |

### 4.1 The BIOS stops on a stale instruction line (open)

The boot ROM copies itself from the ROM to RAM 0x8c000000 with a 4-instruction loop (`mov.l @r0+,r1; mov.l r1,@r3; add #4,r3; dt r2; bf`; 524 K words, 5.8 M clocks) and jumps into the copy with `bt 0x8c000120`
(no cache maintenance: the 100 MHz CPU never fetches a line before its pc reaches it). The 200 MHz CPU's fetch front end runs ahead of the pc at the start of the loop (before the branch target buffer has learned the loop):
bus trace (`RAMRD=1`): instruction-line reads of 0x0c0000e0 (clock 1000), 0x0c000100 (1057) and **0x0c000120 (1097)**, while the copy loop reaches that address only 4,000 clocks later. The line with the stale zeros is
valid in the I-cache when the loop ends: the first instruction at 0x8c000120 decodes as 0x0000, illegal. Proof: a forced `oc_inv` pulse (both caches invalidated; `INV_AT=5811000` in `tb_bios.cpp`) makes the boot go
on (section 4.2). Fixes (none built, all in the CPU front end or the wrapper and each costs area that the SoC does not have): (a) a store snoop: invalidate the instruction line whose index and tag a RAM store hits
(a shadow copy of the I tags in the wrapper, ~1 M10K + a comparator; the fills are visible there as reads with `rd_pick_d = 0`); (b) forbid line fills for windows past an unresolved branch / past the end of the current line
(a CPI change); (c) leave it to the software (not possible: the ROM is the user's).

### 4.2 Games: what the first JSR runs showed (all fixed, section 3)

The first JSR attract runs on the 200 MHz CPU never rendered: the Ninja kernel's interrupt handler (0x8c28eb10) ran for ever. `tb_snap.cpp` now has windows for the retire pc (`PCW_FROM` / `PCW_TO`), the RAM port (`RW_FROM`
/ `RW_TO`) and the SR image; the cause: an `LDC.L @R15+,SR` of the handler's epilogue, whose data-cache line had been replaced, **wrote SR from the stale data of the missing load** (SR = 0xa05f80e4: user mode, FPU
disabled) before the replay; SR writes are now cancelled when the load in M4 missed (`lm4` in `bu2_tflag`, the same cancel the register file write has). The two earlier wrapper bugs (FPU commands as store queue data, DBR)
were found on the way. (Sampling pitfall of the testbench: the retire count / pc of a 100 MHz sample is two CPU clocks wide and a once-per-`clk` look at a `clk2` pulse misses half of them; the debug retire trace
`ret_n` / `dbg_pc` of `dc_cpu2x` (BU2_DBG) covers two CPU clocks per sample.)

