# Verification

No simulator or reference is run against itself: every check below compares the RTL with something written
independently from the Programming Manual, or checks a result that the manual fixes.

## References

* **`tools/sh4_iss.py`**: an instruction-set simulator written from the manual (integer instructions, delay slots, MAC, DIV,
  the T/S/M/Q bits). It is the primary reference for the random integer programs.
* **qemu-sh4 8.2.2** (user mode): a second reference for the integer programs and the primary one for the random FP programs. It
  disagrees with the manual in several places (the ISS and a reading of the manual were used to decide):
  `ADDV`/`SUBV` write `Rm`; `ROTL`/`ROTR` set T wrongly; `MAC.W` loads with aligned 32-bit accesses; `MAC` with `Rm == Rn` loads
  both operands before incrementing; `FTRC` of a NaN gives `0x7FFFFFFF` (the manual: `0x80000000`; `tools/cmp_fp.py` accepts that
  one pair). `tools/run_rand.sh` prints a note whenever qemu and the ISS differ.
* **`binutils` (sh4)**: the decoder's legal / illegal / privileged / delay-slot map is compared with `objdump` over all 65536
  opcodes (`sim/decode`, `tools/check_decode.py`): 0 mismatches (the two documented exceptions are SH-4A: `LDC Rm,SGR`, `FSCA`, `FSRRA`).
* **`tools/fpu_model.py`**: exact-arithmetic (Python `Fraction`) model of the single-precision operations with the SH-4 rules
  (flags, DN, rounding mode, qNaN `0x7FBFFFFF`, FTRC saturation, flush of tiny results). It agrees with numpy float32 on 325,000
  results where the SH-4 and IEEE agree.

## What is run

| Test | Command | What it checks |
|---|---|---|
| decoder map | `sim/decode`, `tools/check_decode.py` | all 65536 opcodes vs binutils |
| random integer programs | `tools/run_rand.sh a b 30 [tb options]` | `tools/gen_rand.py` programs (all integer instruction classes, delay slots, loops, calls, MAC, DIV1, T/S/M/Q, GBR addressing) vs ISS (and qemu), memory image compared; with `+dwait=` (misses in a toy cache, replays) and `+ilat=` (instruction latency) |
| the same on core + caches | `SIM=sim/build_t/Vsh4_top tools/run_rand.sh a b 30 +cache +dwait=30 +ilat=3` | write-through, line fills, uncached accesses (without `+cache`), bus latency and gaps |
| directed system tests | `tools/run_sys.sh tests/asm/*.S` | exceptions (illegal, slot illegal, TRAPA, address errors, fetch address error), SR/SSR/SPC/SGR/VBR, register banks, privilege, RTE, SR.BL manual reset, interrupts (levels, IMASK, NMI, wake from SLEEP), FPU exceptions, MAC, DIV1 corner cases; expected values written from the manual |
| wrong path / delay slots | `tests/asm/wrongpath1.S` | a delayed branch and its slot behind a mispredicted BF (never executed), multi-micro-op delay slots (MAC.L) behind BRA/BSR/RTS, at four alignments |
| flat register decode | `tools/check_regidx.sh` (`sim/decode/tb_regidx.sv`) | the issue register's read addresses and write port 0's destination (`sh4_pkg::ra_of / rb_of / wd0_of`) against the decoder for every legal opcode, every micro-op, both SZ values |
| cache / multiplier equivalence | `tools/eq_check.sh` (`sim/eq`) | the caches and the multiplier in lockstep with the copies of a git revision on random inputs (used for the area work on those blocks) |
| store queues back to back | `tests/asm/sq2.S` | PREF SQ0 and PREF SQ1 in consecutive instructions, a store into SQ0 behind its PREF, a second PREF of SQ0 |
| cache test | `tests/asm/cache1.S` | write-through, no write-allocate, stale line until OCBI/OCI, hit store update, stale instruction until ICI, store queue + PREF burst, CCR read-back |
| random FP programs | `tools/run_fp.sh a b 60` | `tools/gen_fp.py` programs (FADD ... FTRV, FMOV in both SZ modes, FPUL/FPSCR traffic) vs qemu, NaN payloads and denormals normalised; also with waits and caches |
| FP directed | `tools/test_fp_dir.py` | PR=1 conversions, FIPR, FTRV, SZ=1 moves, exceptions vs the model |
| FP units | `tools/test_fpu.py fma|divsqrt|misc|cmp|dot|chain` | 20,000 vectors each, with all flags, bit-exact against the model (the dot unit against its algorithm and against the manual's error bound) |

`tools/regress.sh` runs all of the simulation checks above (`quick` with fewer seeds); `FIPR_SER=1 tools/regress.sh` does the
same on the build with FIPR / FTRV on the FMA unit. Each of those was repeated after every restructuring step of the timing work (the list of commits in `git log` is the order);
the totals at the final commit are in the final report of the stage.

## Mutation checks

`tools/mutate.sh` copies the RTL, injects one deliberate bug, rebuilds and runs the tests that should notice it
(`tools/mutations.txt`: ALU carry / overflow / divide / shift fill, load-use hazard, W-stage load forwarding, delay-slot kill,
load sign extension, MULS.W sign, post-increment size, replay of a delay slot, SPC of slot-illegal and TRAPA, register bank
select, interrupt mask compare, FMA tie rounding, divide sticky bit, FTRC saturation, FCMP/GT, FP load lane, cache
invalidate, store-hit update, CCR.OCI / ICI, write-allocate, write-through; and for the issue logic of this version: the delay-slot
keep rules, JMP/JSR redirect at issue with a forwarded register, the fall-through of a DEC-predicted branch, the SHAD amount bypass,
the replay resume step, the store-queue conflict replay). Last run (commit 80ad0d2, 36 mutants): 33 caught. Not caught:
`slot_keep_any_branch` and `dq_pred_in_slot` are equivalent mutants (the issue register cannot hold a kept slot of a non-delayed
branch when DQ holds one; a branch predicted in a delay slot is slot-illegal and flushed by the exception);
`dec_pred_keeps_fallthrough` was listed with the random test, which does not produce the case: `tests/asm/wrongpath1.S` (last
block) catches it and the mutant now runs the system tests. `sq_conflict_ignored` was added afterwards; `tests/asm/sq2.S` catches it.

## The sound CPU (ARM7, `rtl/aica/arm7_core.sv`)

Same method, its own tools; the detail and the measured results are in docs/aica.md 2.5 and 2.6.

* Reference: `tools/arm_iss.py`, written from the ARM7DI data sheet; the user-mode programs are also run by `qemu-arm`.
* `tools/run_arm.sh 1 10 300`: random programs (user and with modes, exceptions and interrupts), with a memory that answers at
  once and one that waits; the final registers, flags, banked registers and memory must be equal, and the cycles of
  the original the core charges must be the data sheet's (docs/aica.md 2.3, 2.5).
* `tools/arm_check_decode.py`: 200,000 random words, the decoder's class against the disassembler's.
* `tools/run_arm_sys.sh`: six directed tests (`tests/arm`).
* `tools/arm_mutate.sh`: 120 mutations (`tools/arm_mutations.txt`; 23 of them of the pace counter), all caught.
* Not verified: block transfers with an empty list, the data sheet's unpredictable cases (docs/aica.md 2.4), no abort input, no
  comparison with a real ARM7DI or an AICA program, timing only as a fit of the core alone.

## The sound channels (`rtl/aica/aica_chan.sv`)

The detail and the measured results are in docs/aica.md 3.5 and 3.6.

* Reference: `sim/aica/aica_model.h`, a C++ model of the 64 channels written from the notes listed in docs/aica.md 7.
* `tools/run_chan.sh 1 10 3000`: random registers, keys and memory latency; both outputs and the effects sends equal
  to the model's on every sample of 10 seeds.
* `tools/arm_mutate.sh tools/chan_mutations.txt`: 112 mutations, all caught (the four about the start of the sums after that
  change, the other 103 before it).
* Not verified: the model itself against a real AICA; the engine with the system's bus and sound RAM.

## The sound registers (`rtl/aica/aica_reg.sv`)

The detail and the measured results are in docs/aica.md 4.4 and 4.5.

* Reference: `sim/aica/aica_reg_model.h`, a C++ model of the common registers, the timers, the interrupts and the clock
  written from the notes listed in docs/aica.md 7.
* `tools/run_reg.sh 1 10`: random bus traffic (a quarter of it aimed at the clock of a sample), every read word, strobe
  and interrupt line equal to the model's on every clock of 10 seeds, from registers full of other values before reset;
  and a directed sequence with expectations written by hand from the notes, which starts from every register at its
  highest value and checks what reset leaves.
* `tools/arm_mutate.sh tools/reg_mutations.txt`: 123 mutations, all caught.
* Not verified: the model itself against a real AICA; the block with the system's bus; what the notes call unsure
  (reading a timer's count back).

## The effects DSP (`rtl/aica/aica_dsp.sv`)

The detail and the measured results are in docs/aica.md 5.5 and 5.6.

* Reference: `sim/aica/aica_dsp_model.h`, a C++ model of the 128-step program written from the notes listed in
  docs/aica.md 7, one call a step.
* `tools/run_dsp.sh 1 10`: random programs, sends, bus writes and memory latency; every step's registers, every memory
  operation and every sample's memories equal to the model's on 10 seeds; and a directed program with expectations
  written by hand from the notes.
* `tools/arm_mutate.sh tools/dsp_mutations.txt`: 131 mutations, all caught.
* Not verified: the model itself against a real AICA or a game's effect program; the block with the channel engine, the
  registers and the system's sound RAM (a memory answer has to come within 12 clocks).

## The output mixer (`rtl/aica/aica_mix.sv`)

The detail and the measured results are in docs/aica.md 6.5 and 6.6.

* Reference: `sim/aica/aica_mix_model.h`, a C++ model of a term's level and pan written from the notes listed in
  docs/aica.md 7.
* `tools/run_mix.sh 1 10`: random levels, pans, values, bus writes and starts; both sums equal to the model's in every
  clock outside a mix on 10 seeds; and 48 directed mixes with the sums written by hand from the notes.
* `tools/arm_mutate.sh tools/mix_mutations.txt`: 75 mutations, all caught.
* Not verified: the model itself against a real AICA; the block with the DSP and the channel engine.

## The whole sound block (`rtl/aica/aica_top.sv`)

The detail and the measured results are in docs/aica.md 8.4 and 8.5.

* Reference: the three models above joined as the block joins the RTL, and a program for the sound CPU whose results
  are computed again in C.
* `tools/run_top.sh 1 10`: every sample's outputs and sends, the DSP's ring, the main CPU's reads, the sound CPU's
  words and its count of interrupts equal on 10 seeds, from registers full of other values before a reset.
* `tools/arm_mutate.sh tools/top_mutations.txt`: 20 mutations, all caught.
* Not verified: a game's sound driver; the block inside `dc_top` with the real sound RAM; register writes in the
  middle of a pass.

### In `dc_top`

docs/soc.md 2.5 and 4. `tools/soc_smoke.sh`, part E: the main CPU's words, half and byte in the sound RAM, a channel
register, a fixed register, the real-time clock, five words of ARM code run by the sound CPU, the interrupt line in
SB_ISTEXT bit 1; the testbench's sound RAM waits 0-3 clocks and checks the protocol and the sample rate.
`tools/soc_mutate.sh`: ten mutations of the glue (`tools/soc_mutations.txt`, the last ten), 10 of 10 caught.

## The overlapped FPU and the replay of real code (branch `cpu-pipe`)

* `tools/diff_fp.sh`: random FP programs (`tools/gen_fp.py`, mixes `q` quick operations between arithmetic, `f` FPSCR flags in the dump, `p` PR = 1 and FR-bank sections) on two builds of the
  RTL (the one-at-a-time FPU at 5b1676e and the overlapped one): the dumps (FR0-FR15, FPUL, T, FPSCR flags) must be identical (the FPSCR cause field is masked: it is the flags of the operation that completed last).
  Run on about 2,400 programs in total: plain, with data / bus waits (`+dwait +ilat`), with the caches (`+cache`), with `FIPR_SER = 0` and `1`: identical.
* `tools/irq_fp.sh`: the same programs with interrupts open and a handler that does nothing; each program runs without an interrupt and with an interrupt raised at ten different clocks: the final state is the same.
* `tools/mutate.sh tools/fpu_ovl_mutations.txt` (test `fpd`, reference build in `FPD_REF`): 10 mutations of the scoreboard, calendar, operand ports and flush logic, 10 of 10 caught.
* `tests/asm/creg_predec.S`: `mov.l Rm,@-Rn` into the on-chip register page (QACR0/1 as Sonic sets them up).
* `sim/tb_replay.cpp` with `tools/replay_stub.py`, `replay_run.sh`: a snapshot of a real program (Sonic Adventure, from Flycast) runs on `sh4_top` and the retired PCs are compared with Flycast's trace: the RTL follows it
  for up to 1.2 million instructions per window (until an interrupt or an HLE BIOS call); this found the on-chip-register compare bug above and checks every change that is only supposed to change timing.

## The FDIV two bits an iteration, the FIPR / FTRV overlap and the PREF prefetch (branch `prof-cpu`, docs/prof-cpu.md)

* `tools/test_fpu.py divsqrt`: 80,000 vectors, bit for bit and flags, with the new divider (FDIV 16 clocks).
* `tools/gen_fp.py` mix `v` (FIPR / FTRV among FP loads, FLDIs, divides, every other FP operation, registers drawn so that they collide): `tools/diff_fp.sh` against the tree before the change (plain,
  `+dwait +ilat`, `+cache`) and `tools/irq_fp.sh` (`FPMIX=vi`): identical. The overlap asserts in the RTL that a load landing behind a FIPR / FTRV never shares a clock with its result.
* `tests/asm/cachepf1.S`: a demand miss queued behind a running prefetch, with stores that spoil its fill (`exit = 21` on the build without the `pf_invd` fix).

## Not verified

* No test on a real Dreamcast program or on hardware; no comparison with a real SH7750/SH7091.
* Big-endian mode is only built with the parameter `BE = 1` (default 0: little endian, as the Dreamcast) and is not verified in the
  restructured core (the testbench has `+be`, but the build scripts do not produce big-endian images).
* Timing is a Quartus static analysis of the CPU alone with modelled port delays; no board.
* FP behaviour for denormal inputs with DN = 0 follows the manual's text (FPU error); not checked against hardware.
