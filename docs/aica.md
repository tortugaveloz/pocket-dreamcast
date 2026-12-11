# The sound block: AICA on the Pocket

Design document for the Dreamcast's sound processor (Yamaha AICA: an ARM7 CPU, 64 sample channels, an effects DSP, 2 MiB
of sound RAM, the real-time clock) on the Analogue Pocket's Cyclone V. It runs on the single 100 MHz system clock, like
the SH-4 and the PowerVR2. **Area is the first goal here**: the SH-4 and the GPU together take about 14,900 of the
18,480 ALMs (docs/soc.md), so everything in this block is built for size, with speed only where the console needs it.

Everything below is labelled **measured** (RTL simulated, or a Quartus fit of this repository) or **estimated** (a
reasoned figure that has not been built).

## 1. Plan and budget

| Part | State | ALMs | DSP blocks | M10K | Notes |
|---|---|---|---|---|---|
| ARM7 sound CPU (`arm7_core`) | **built, verified in simulation** (section 2) | 570-576 alone with the area technique, 641-642 balanced (measured, 2.6) | 0 | 2 | multi-cycle, registers of all modes in block RAM, held to the original's cycles |
| 64 channels (`aica_chan`: address generator, ADPCM, envelopes, LFO, filter, mixer) | **built, verified in simulation** (section 3) | 986-1,001 alone with the area technique, 1,076-1,081 balanced (measured, 3.6) | 1 | 20 | one channel engine, time-multiplexed: 100 MHz / 44.1 kHz = 2,267 clocks a sample, about 35 a channel |
| Registers, timers, interrupts, clocks, RTC (`aica_reg`) | **built, verified in simulation** (section 4) | 321-323 alone with the area technique, 346-349 balanced (measured, 4.5) | 0 | 8 | everything written kept in block RAM; the arbiter between the two CPUs is the top level's (section 8) |
| Effects DSP (`aica_dsp`, 128 steps a sample) | **built, verified in simulation** (section 5) | 290 alone with the area technique, 302-303 balanced (measured, 5.6) | 3 | 16 | a step in 16 clocks, the float conversions as multiplications |
| Output mixer for the effect outputs and the CD (`aica_mix`) | **built, verified in simulation** (section 6) | 84-86 alone, either way (measured, 6.6) | 1 | 2 | one term a clock after the DSP's last step; the shifts as one multiplication |
| **The whole block** (`aica_top`: the five above, the CPUs' bus, the sound RAM's arbiter) | **built, verified in simulation** (section 8) | 2,113-2,116 alone with the area technique, 2,248-2,261 balanced (measured, 8.5) | 5 | 48 | inside `dc_top` since 2026-11-12: about 2,121 ALMs, glue not measurable (docs/soc.md 2.5, 6.19) |
| Sound RAM, 2 MiB | - | - | - | - | in the SDRAM, shared with main RAM (docs/gpu.md section 9) |

Order of work: (1) the ARM7 core, (2) the channel engine against a C++ model written from the notes of section 7,
(3) registers, timers, interrupts and the clock, (4) the DSP, (5) the block inside `dc_top`, fitted with the CPU and the
GPU. The Pocket's audio output is 48 kHz I2S: the 44.1 kHz stream is resampled where the block meets the Pocket's
interface, outside this block.

## 2. The ARM7 core (`rtl/aica/arm7_core.sv`)

### 2.1 What it is

The AICA's CPU is an ARM7DI-class core: ARM architecture version 3 in its 32-bit program and data configuration,
little endian, no Thumb, no long multiplies, no halfword loads, no coprocessor. It runs the sound driver each game
loads into sound RAM; the SH-4 holds it in reset while it loads the driver. Its interrupts come from the AICA on the FIQ
line (section 4).

### 2.2 Shape

One instruction at a time through a state machine; one ALU, one shifter, and the registers of every mode in a block
RAM of 128 words kept in two copies (two read ports: Rn or Rs, and Rm or Rd), indexed by `{bank, register}`. Slot 15 of
a mode's bank is its SPSR; r15 is a register of its own (`pcf`, the address of the next instruction, 30 bits), with one
incrementer that gives both "the next instruction" and "the value r15 reads as". N and Z are taken from the result
register a clock after it is written (the 32-bit zero compare is out of the adder's path).

* **ALU**: one 33-bit adder on the two operands, each as it is or inverted (so SUB, RSB and the carry forms are the same
  adder), and the four logic operations on the same pair. Its controls (`aop`: the operation, `bsel`: second operand =
  the register, the constant 4 or zero) are registers written by the state before, so the adder's path starts at
  registers. Everything that is written to a register goes through it: a moved value, the CPSR read by MRS, the SPSR
  saved by an exception, the link value of BL, SWI, the undefined trap and the interrupts ("the value r15 reads as,
  less 4" or "less 0"). The one exception is an aligned word load, written from the memory's data in the clock of the
  answer.
* **Shifter**: the second operand's register moves one place a clock, as many clocks as the amount (at most 33: past
  32 places a shift gives the same result, and a rotation is taken by its low five bits). The bit that leaves is the
  carry. It also does the rotation of an unaligned load, the byte of a byte load and of SWPB, and the multiply's
  shift. A barrel shifter (a rotator and a mask, the version before) did any amount in one clock for about 135 ALMs
  more: the original's CPU has about 35 of these clocks for each of its own (section 3.2), so the speed bought
  nothing.
* **Decode**: the instruction's class (`arm7_dec`: MRS, MSR, data processing, load/store ...) is registered in a clock of its
  own after the fetch (`S_PD`; 2026-11-13): in the system the compares of the decoder and the decisions of `S_DEC` were one
  path that failed by 0.175 ns (docs/soc.md 6.21). One clock more an instruction; the pace brake charges the data sheet's
  cycles, so nothing the program sees changes.
* **Multiply**: shift-and-add, one bit of the multiplier a clock, ending when the rest of the multiplier is zero (no
  DSP block).

Memory port: `m_req` with `m_addr` / `m_we` / `m_byte` / `m_wdata` held until the clock where `m_ack` is high; a read's
word is on `m_rdata` in that clock (always the aligned word: the core takes the byte or rotates the word); a byte store
has the byte in all four lanes; `m_fetch` marks an instruction fetch.

### 2.3 Clocks per instruction (measured in simulation)

| Memory | Clocks an instruction, random programs | At 100 MHz |
|---|---|---|
| answers in the request's clock | 8.6-9.4 | about 11 million instructions a second |
| synchronous RAM (one clock later) | 9.9-10.7 | about 9.6 million |

(The random programs shift by every amount equally, 16 places on average; an instruction without a shift takes 4 to 6
clocks.)

**The original's pace.** The core does not run at its own speed: the input `cyc` is one pulse for each clock of the
original's CPU, and the core spends them as the ARM7DI's data sheet says the original does (the table below). A
counter holds the cycles it may still spend; an instruction's cycles are taken from it, and the next fetch goes out
only when the counter is above zero. So an instruction never starts before the original would have started it, and
when the core is the late one (a long shift, a slow memory) the counter goes up and the core catches up: the average
rate is the original's, cycle for cycle. `cyc` held high: no brake.

| Instruction | Cycles of the original |
|---|---|
| any, its condition false | 1 |
| data processing | 1, +1 with a shift by a register, +2 when it writes r15 |
| MRS, MSR | 1 |
| LDR / STR | 3 (5 into r15) / 2 |
| LDM / STM of n registers | n + 2 (n + 4 with r15) / n + 1 |
| SWP | 4 |
| B, BL, SWI | 3 |
| undefined trap | 4 |
| MUL / MLA | 1 + m / 2 + m; m = 1, and 1 more for every two bits of the multiplier up to its highest 1 |
| interrupt entry | 3 (not in the data sheet's table; taken as SWI's) |

One difference from the data sheet, known: a multiplier with bit 31 set is charged m = 17; the data sheet stops at 16.

The rate itself is the integration's (the pulses come from outside the core). The system's technical overview gives
22.5792 MHz (two thirds of 33.8688 MHz) for the AICA's audio block; for the CPU only secondary sources were found,
which give an eighth of that, **about 2.82 MHz: not confirmed by a primary source**. At that rate the original's
cycle is 35.4 clocks of 100 MHz, and the core needs 5.3 on the random programs (which shift far more than a sound
driver does). At 22.5792 MHz a cycle would be 4.4 clocks and this core would not reach it on such code: the barrel
shifter would have to come back.

### 2.4 Behaviour where the data sheet leaves a choice

| Case | Here |
|---|---|
| Instruction words with no instruction in version 3 (coprocessor, the later versions' long multiplies and halfword loads, PSR patterns that are neither MRS nor MSR, `011x` with bit 4, a shift by register with bit 7 set that is not a multiply or a swap) | undefined instruction trap |
| MOV / MVN with a number in the Rn field | runs (the field is not looked at) |
| A data processing instruction with S and r15 as destination, including the old TEQP forms | CPSR from the SPSR in a privileged mode; in user mode nothing (no flags either) |
| MUL / MLA | C is left as it was; V is left |
| A load with write-back to the register it loads | the loaded word wins |
| A store of r15 (STR, STM) | the instruction's address + 12 |
| STM with the base in the list and write-back | the original base if it is the first register of the list, the written-back one otherwise |
| LDM with the base in the list | the loaded word wins |
| LDM / STM with an empty list | r15 is transferred and the base moves by zero (the data sheet: unpredictable; the ARM7 moves the base by 0x40) - not tested |
| Word access at an unaligned address | the store goes to the aligned word; the load rotates the word right by 8 times the low two address bits |
| MSR | the field mask's bits 19 (flags) and 16 (control); the control field only in a privileged mode; the SPSR keeps bits 31:28 and 7:0 |
| SPSR in user mode | MRS reads zero, MSR does nothing (the data sheet: must not be used) |
| Interrupts | sampled when a fetch is answered; FIQ before IRQ; link = the address of the instruction not run + 4 |
| Aborts | none: there is no abort input (the AICA's bus does not fault) |
| Multiply with r15 or with Rd = Rm, SWP with r15, r15 as shift amount, write-back to r15, a byte load to r15, base r15 in a block transfer, a user-bank block transfer with write-back | unpredictable in the data sheet, whatever the data path gives here, **not tested** (the simulator stops on them, the generator does not emit them) |

### 2.5 Verification (measured)

The method is the SH-4's (docs/verification.md): an instruction-set simulator written from the architecture's
description, not from the RTL (`tools/arm_iss.py`), random programs, a second reference where there is one, a decoder
check against a disassembler, directed tests with expectations written by hand, and mutations.

| Check | What | Result |
|---|---|---|
| `tools/run_arm.sh 1 10 300` | 10 random bare-metal programs (`tools/gen_arm.py`: every data processing form, shifts, conditions, r15 operands, multiplies, every addressing mode, block transfers, PSR access, SWP, exceptions, mode changes, FIQ and IRQ at random instruction counts): the RTL's registers of every mode and the first 256 KiB of RAM against the simulator's, with a synchronous RAM and `cyc` held high, and with a RAM that answers 0-3 clocks later and `cyc` at random (one clock in 16). In both the bench adds up the cycles the core charges and compares the sum with the table of 2.3 written again in the bench (`cost()` in `sim/aica/tb_arm.cpp`, from the instruction word and the multiplier's value); with `cyc` at random it also keeps its own count of cycles given less cycles in the table, which must equal the core's counter at every fetch, and the fetch must go out exactly when that count is above zero; with `cyc` held high the core must never wait | see 2.6 |
| the same, `user` kind | 10 user-mode programs run three ways: RTL = simulator = `qemu-arm` | see 2.6 |
| `tools/arm_check_decode.py` | the class of 200,000 instruction words (`arm7_dec`) against the binutils disassembler; the differences accepted are listed in the script with their reasons (section 2.4's first two rows) | see 2.6 |
| `tools/run_arm_sys.sh` | six directed tests (`tests/arm/`) with register values written by hand: the lines high from reset, an IRQ into IRQ mode, FIQ and IRQ together, SWI and undefined traps from user mode, the fixed cases of 2.4 | see 2.6 |
| `tools/arm_mutate.sh` | deliberate bugs (`tools/arm_mutations.txt`), each to be noticed by the test named in its line | see 2.6 |

`qemu-arm` is a second opinion only on the user-mode subset that later ARMs run the same way; exceptions, modes and
interrupts rest on the simulator, the directed tests and the data sheet's text.

### 2.6 Results

Simulation, 2026-11-12, on the core of this commit:

| Check | Result |
|---|---|
| `tools/run_arm.sh 1 10 300` | seeds 1-10, both kinds, both memory timings and paces: all match, cycles charged = the table's (the user kind also equal to `qemu-arm`). The regression was 300 seeds, then 50 (the core before the charge went through a register passed the 300, this core the 50); 10 is the run from now on, for every small block of the project: every mutation is caught by seeds 1-10 |
| `tools/arm_check_decode.py` | ARM DECODE PASS (200,000 words; accepted differences: 355 MSR with other bits in its fixed fields, 17,137 compares without S that are neither MRS nor MSR, 941 shifts by register with bit 7 set, all three trap here) |
| `tools/run_arm_sys.sh` | six directed tests pass (`block_banks` added: the registers a block load with S writes, rotations by a register amount of 32 and its multiples) |
| `tools/arm_mutate.sh` | 113 mutations, 113 caught, each run against the test its line names (the random programs: seeds 1-10; with ten seeds one was missed at first, a block load with S and r15 writing the user's registers, and the generator now makes that return more often, mostly with the link register in its list, and reads the link register after it): the 90 of the core (the 18 of the shifter rewritten for the one-place shifter, four added) and 23 of the pace counter (each row of the table of 2.3, the fetch a cycle early, no brake, the counter going past its stop). A 114th, the charge register holding its value in the fetch, changes nothing the core does (no state that charges is followed by the fetch) and was taken out |

The mutation runs found six gaps in the tests, none in the core; each is closed by an addition to the generator
(`tools/gen_arm.py`) or by the directed test `block_banks`:

* a rotation by a register amount of 32: the amounts 0, 1, 31, 32, 33, 64, 96, 128, 224, 255, 256, 288 are now used;
* a block load with S and r15 writes the current mode's registers: modes are now also left by such a load, mostly with
  a register the mode has of its own in the list;
* MSR to the CPSR's control field in user mode (must do nothing): now emitted;
* the two fields of the SPSR written in either order (each write keeps the other field);
* MSR and MRS of the SPSR in user mode: now emitted (the write does nothing, the read gives 0).

Fits of `arm7_core` alone (`tools/aica_fits.sh arm7_core "" arm7w "1 2 3" "balanced techarea"`, 5CEBA4F23C8, 100 MHz,
Quartus 25.1 Lite), all with 2 M10K and no DSP block:

| Setting | ALMs | Fmax at 85 C (MHz) | Worst setup slack (ns) |
|---|---|---|---|
| barrel shifter, balanced (seeds 1, 2, 3) | 747 / 750 / 748 | 115.4 / 121.0 / 112.9 | +1.34 / +1.66 / +1.14 |
| barrel shifter, synthesis technique "area" (`techarea`; seeds 1, 2, 3) | 687 / 693 / 689 | 112.0 / 117.3 / 109.6 | +1.07 / +1.34 / +0.87 |
| **one-place shifter**, balanced (seeds 1, 2) | 631 / 632 | 114.0 / 112.3 | +1.08 / +1.10 |
| **one-place shifter**, `techarea` (seeds 1, 2) | 562 / 551 | 113.2 / 110.9 | +1.17 / +0.90 |
| **one-place shifter and the pace counter** (this commit), balanced (seeds 1, 2) | 642 / 641 | 116.7 / 118.6 | +1.29 / +1.27 |
| **one-place shifter and the pace counter** (this commit), `techarea` (seeds 1, 2) | 570 / 576 | 104.3 / 107.7 | +0.41 / +0.71 |

The pace counter costs 8 to 25 ALMs. Its charge goes through a register before the counter: straight from the decode
it was the longest path (95.7-98.1 MHz with the area technique).

The first version of the core (operands selected in the ALU's clock, a shifter of two halves) took 804-814 ALMs at
102-106 MHz. What moved it: the ALU's controls as registers, one incrementer for r15, the shifter as a rotator and a
mask, the loads' offsets and the link values through the ALU. Tried and worse or equal: hand-written shifter stages,
loads through the ALU, other state encodings, mux restructuring off.

The synthesis technique "area" is worth about 60 ALMs on this block. Set for the whole of `dc_top` it gave 160 ALMs
and no closure (docs/soc.md); for the sound block it is meant as an assignment on its instance only. **Not tried
inside `dc_top` yet.**

## 3. Channel engine (`rtl/aica/aica_chan.sv`)

### 3.1 What it is

One engine that steps through the 64 channels each sample: pitch (FNS, octave, pitch LFO), the sample position with
its loop, 16-bit and 8-bit PCM and the 4-bit ADPCM decoder, linear interpolation, the low-pass filter with its
envelope, the amplitude envelope, the amplitude LFO, total level, pan, the direct send and the send to the effects
mixer, the master volume, and the monitor registers of one chosen channel. It is checked sample for sample against a
C++ model written from the notes of section 7 (`sim/aica/aica_model.h`).

### 3.2 The rates of the original, and what was built for them

| | Original | Here |
|---|---|---|
| Clock of the sound block | 22.5792 MHz (512 x 44.1 kHz), from a 33.8688 MHz crystal (Sega's AICA manual) | the system's 100 MHz |
| Clocks a sample | 512 | 2,267 |
| A channel's share | 8 clocks = 2 memory cycles of 4 clocks (128 memory cycles a sample) | about 35 clocks: the same time |
| Sound CPU | about 2.82 MHz, an eighth of the block's clock (not in the manual: the figure of the emulators' drivers) | section 2 |

So the engine is not faster than the original's: it does a channel in the time the original takes, with one adder,
one multiplier and one shifter used in turn, where the original has them side by side.

### 3.3 Shape

* The channel registers (18 words of 16 bits a channel) are nine block RAMs of 32 bits with byte enables
  (`aica_ram4`), written by the bus and read by the engine; the per-channel state (LFO phase, fraction, position,
  the two last samples, the ADPCM step and its copy at the loop start, the two envelopes, the filter's two outputs)
  is eleven more. 20 M10K in all.
* One accumulator `t`, one operand register `yr`, one 27-bit adder between them; one 27 x 19 multiplier with its
  operands and its product in registers (the product is used two states after its operands are loaded); one shifter
  whose count is a register loaded a state earlier. Every stage has a register on each side: the first version had
  the RAM's output, the level's adders, the shifter, the adder and the clamp in one clock and reached 35 MHz.
* The clamps (16 bits for samples, 127..24576 for the ADPCM step) work on `t`, a stage after the adder; they feed the
  RAMs' write data, the multiplier's operand and the outputs.
* The level (envelope + total level + amplitude LFO, as a mantissa and three shift counts for left, right and the
  effects send) and the envelope's rate and step run in registers beside the sequence and are ready when it needs them.
* A channel that is off costs 2 clocks. A PCM channel with the filter costs 30 clocks and the memory's answer, 32
  with the pitch LFO; a second read (the sample before, when the position advanced by more than one) and a loop cost
  up to 6 more. An ADPCM channel costs 12 clocks and a read for each sample its position advances.
* KYONEX is latched and served at the start of the next sample; one written while a pass is running is kept for the
  one after.
* **KYONB is state of the channel, not only a written bit** (2026-12-11). When a voice ends by itself (a sample without a loop
  runs out, or the amplitude envelope reaches its end) the hardware clears the channel's KYONB, as the reference emulator does
  (Flycast `SetAegState(EG_Release)`: `ccd->KYONB = 0`) and as the games' drivers rely on: Sonic Adventure's driver writes the
  KYONB of a channel and, for another voice, a KYONEX that re-keys every channel whose KYONB is set; and to stop a voice it
  reads the register back, sets KYONEX and writes it again. With the bit kept as written, every ended effect voice was keyed on
  again by the next KYONEX of any other channel (the ring / menu sound repeating during the opening movies). KYONB is now a
  bit a channel in two one-bit RAMs (`u_kb`: the engine's reading; `u_kb2`: the register bus's read-back of register 0, bit 14),
  written by the bus (the data's bit 14, on a write of register 0's high byte) and cleared by the engine at the end of a voice
  (`kb_end`: at E1 when `dead`, at CEND, with a second try at NX when the bus had the write port). The model clears bit 14 of its
  register at the same events; `tb_chan` has a directed case (an ended voice is not keyed on again by another channel's KYONEX
  nor by the read-back-and-write of the register).
* The two sums of a sample (23 bits: 64 channels and the mixer's 18 terms of 16 bits cannot pass them) do not start
  from nothing but from the output mixer's sums of the effect outputs and the CD (section 6), taken in the clock in
  which the pass starts. The master volume and the stop at 16 bits come after, on the whole.

### 3.4 Choices where the notes leave one

* The ADPCM decoder's state at the loop start is saved when the position is at LSA and restored at each loop; the
  saved step starts at 127.
* The interpolation's earlier sample is the one kept from the sample before when the position advanced by one, and
  is read from memory (the address before) when it advanced by more.
* The filter's envelope stops exactly on its target (a step past it lands on it), and a level equal to the one before
  moves on at once.
* A pan of 15 steps away from a side gives nothing on that side.

### 3.5 Verification (measured)

* `tools/run_chan.sh 1 10 3000`: 10 seeds of 3,000 samples (200 seeds until the registers' commit, all equal; 10 from
  now on, and the 104 mutations are all caught with those ten), random registers (single-byte writes too), key-on and
  key-off at any time, KYONEX during a pass, a memory that answers after 0 to 3 clocks: every sample of both outputs
  and every effects send equal to the model's. About 31 clocks an active channel on average; the longest sample took
  1,939 of the 2,267 clocks. The mixer's two sums are random at every sample (a third of them 0, +-1 or the ends of
  18 terms) and change to other values in the clock after the engine takes them.
* `tools/arm_mutate.sh tools/chan_mutations.txt`: 104 mutations, all caught. Three were missed on the way (a KYONEX lost
  during a pass, a register's byte enable, a filter level equal to its target): the bench then got single-byte
  writes, KYONEX during a pass and equal filter levels. When the sums were made to start from the mixer's, the
  mutation about their clearing became four about their start (from nothing, one side only, the sides exchanged,
  taken a clock late): the four are caught by all 10 seeds; the other 103 were not run again.
* Not verified: against a real AICA or a recording of one (the model is the notes' reading, with the choices of 3.4);
  register writes that change a playing channel's format in the middle of its turn; the engine with the bus and the
  sound RAM of the system; the sums' 23 bits (no test reaches their ends: the width is by the count above).

### 3.6 Results (measured, the engine alone, 100 MHz constraint, two seeds a mode)

| Version | ALMs | Registers | M10K | DSP | Clock reached (slow corner, 85 C) |
|---|---|---|---|---|---|
| first (one clock from RAM to clamp) | 886-896 area technique, 971-973 balanced | 350 | 46 | 1 | 34-36 MHz |
| registers at every stage | 971-975 area technique, 1,053-1,056 balanced | 513-525 | 20 | 1 | 106-109 MHz area technique, 107-114 MHz balanced: all four fits close |
| the sums start from the mixer's (this one) | 986-1,001 area technique, 1,076-1,081 balanced | 505-519 | 20 | 1 | 104-106 MHz area technique, 110-112 MHz balanced: all four fits close (worst setup slack +0.19 ns) |

The start from the mixer's sums costs 15 to 25 ALMs: the two sums were cleared before (free in a register), and are
loaded now.

**Open, for the integration:** with all 64 channels playing through the filter, 64 x 32 clocks leave about 3 clocks
for each memory read. If the sound RAM (in the shared SDRAM) answers later than that with every channel on, a sample
comes late (the next pass starts at once; none is lost). The options are a read started earlier in the channel's
turn, or the envelope's four states moved into the wait.

## 4. Registers, timers, interrupts, clocks, real-time clock (`rtl/aica/aica_reg.sv`)

### 4.1 What it is

The AICA's registers as the two CPUs see them (at `0x800000` for the ARM7, at `0xA0700000` for the SH-4; the real-time
clock at `0xA0710000`, SH-4 only), the three timers, the interrupt registers of both CPUs, and the two clocks the rest
of the block runs on. One bus with one master at a time: the arbiter between the two CPUs is outside (the top level,
not built).

| Clock | Rate | How |
|---|---|---|
| `cyc`, one pulse for each cycle of the sound CPU | 2.8224 MHz | 100 MHz x 441 / 15625, exact: an accumulator of 15 bits |
| `tick`, one pulse a sample | 44.1 kHz | every 64th `cyc` |

### 4.2 Shape

* **What is written is kept in a block RAM** (4,096 words of 16 bits with byte enables, 8 M10K) and read back from it:
  the channels, the effect levels, the common registers, the DSP's coefficients, addresses and program. Only what the
  hardware here uses is also in registers (the timers, the interrupt registers, the volume, the monitor's channel, the
  DSP's ring, the sound CPU's reset), and only what does not read as written is read from them. After reset the RAM is cleared, one
  word a clock (4,096 clocks, 41 us; a request in that time waits).
* **The bus**: `req` held until `ack`; a write is taken in the request's first clock, the answer comes two clocks
  later, the next request can start the clock after. A write of a channel's register, of an effect level or of a DSP
  register is also a strobe (`ch_we`, `fx_we`, `dsp_we`) for the block that keeps its own copy.
* **Timers**: three counts of 8 bits, each counting once every 2^ctl samples from one shared count of samples, and
  asking for its interrupt when it goes from 0xff to 0.
* **Interrupts**: of the eleven sources, the five that exist here are kept (5: written by a CPU; 6, 7, 8: the timers;
  10: every sample), once for each CPU with its own enables and clears. The sound CPU's line (FIQ) and the line to
  the SH-4's interrupt controller are each "an enabled source is asked for". `0x2d00` reads the highest level among the
  sound CPU's enabled, asked-for sources (their level's three bits are in SCILV0-2; sources 7 and up share bit 7's).
* **The channel monitor** (`0x2810`, `0x2814`): the selected channel's envelope, loop flag and position come from
  the channel engine at the time of the read; reading `0x2810` clears the loop flag there. The amplitude envelope
  reads as the notes give it: its 10 bits up to 0x3bf, anything quieter as 0x1fff.
* **The DSP's ring** (`0x2804`): the delay memory's size (RBL, bits 14-13) and place (RBP, in units of 2 KiB) go to
  the DSP as outputs. Of the place's 12 bits the 10 that reach inside the 2 MiB of sound RAM are kept; the word reads
  back as written, from the RAM.
* **The real-time clock**: 32 bits of seconds, counted from the samples (44,100 a second), set from outside at start
  (the Pocket's time); it can be written only after a 1 to its third register, and the write of the high half ends that.

### 4.3 Choices where the notes leave one

| Case | Here |
|---|---|
| the sound CPU's interrupt line | high while an enabled source is asked for; it falls when the handler clears the source (SCIRE). The write to `0x2d04` is kept and does nothing else |
| several sources asked for | `0x2d00` reads the highest level |
| a source asked for in the clock of its clear | stays asked for |
| a timer written in a sample's clock | has counted first, with the count and the rate it had (and asked, if it was at 0xff) |
| the timers' registers read | as written, not the running count (the notes are not sure the count reads at all; no use of that read by a game is known) |
| the three timers' rates | one count of samples for the three: a timer at 2^n starts at the next sample whose number is a multiple of 2^n |
| `0x2800` read | 0x0010 whatever was written, as the notes say (MONO and MVOL do not read back) |
| the clock's write enable | cleared by the write of the high half |
| KYONEX, DEXE | read 0 |
| the clock in the sound CPU's map (`0x2e00`, `0x2e04`) | not built: it reads what was written there; the SH-4's `0xA0710000` is the one the system uses |
| the AICA's own DMA, MIDI, the external interrupt, interrupt sources 0-4 and 9 | not built: the DMA's registers are kept and read back and nothing moves, the MIDI status reads "nothing received, nothing to send" |
| the DSP's work memories (`0x4000`-`0x7fff`) | read 0 here; the writes go to the DSP's strobe |

### 4.4 Verification (measured)

* The reference is `sim/aica/aica_reg_model.h`, written from the notes of section 7 and the table above, not from the
  RTL: a word for each register and the few rules (what a write sets and clears, what a sample does, what each register
  reads).
* `tools/run_reg.sh 1 10`: 10 seeds of 20 million clocks (about 24,500 requests and 8,821 samples each) of random
  reads and writes over the whole map with any byte enables, a quarter of them started in a sample's own clock (the
  timers and the interrupt registers; half of the timers' writes with one byte enable), the monitor's inputs changing,
  the RAM and every register full of other values before reset (half of the timers one count from their interrupt). In
  every clock: both lines, the reset, the volume, the monitored channel, the DSP's ring, the three strobes, the loop
  flag's clear, the moment of the answer; every read's word; the two clocks against their definitions. All equal.
* The same script runs a directed sequence with the expected values written by hand, without the model. It starts
  with every register at its highest value and checks what reset leaves (volume, mono, ring, monitored channel, both
  lines, no timer asking, a timer counting every sample, its level); then each timer's interrupt at its sample and
  not one before, levels, clears, the second CPU's side, the strobes, the monitor, the clock (no write without the
  enable, the second after 44,100 samples and not one before, the carry into the high half), a request made while
  the RAM is being cleared. It passes, and measures 44,100.0 samples a second of 100 MHz clocks.
* `tools/arm_mutate.sh tools/reg_mutations.txt`: 123 mutations, all caught on the final bench. Five were missed on
  the way and each one was a hole in the bench, not an equivalent mutant: the clearing of the RAM's upper half and of
  its high bytes (the bench wrote its garbage before the RAM's initial block ran, so there was nothing to clear), a
  request taken during the clearing (no request was made that early; the directed sequence now makes one), the ring's
  registers left out of the reset (the simulator starts every register at 0, so a missing reset showed nowhere: the
  bench now fills the registers before reset, and eleven mutations take one register each out of the reset), and the
  timers' counts left out of it (a count that starts anywhere is seen only at its interrupt, 256 samples away at
  most and often masked: half of them now start at 0xff). Two of the reset mutations were then caught by one or two
  seeds only, so the directed sequence was made to start from the highest values.
* Found on the way, by reading the notes again after the first version (written from memory of them): `0x2800`
  read back MONO and MVOL, and the envelope was read three bits higher with no 0x1fff. Both now follow the notes, in
  the RTL, the model and the directed sequence.
* Found on the way, by the requests started in a sample's clock: the RTL and the model disagreed about a timer
  written in that clock (the RTL counted it with the old rate and dropped its interrupt, the model did not count it).
  Neither followed from the notes; the rule of 4.3 is the one with less logic, and both now follow it.
* Not verified: against a real AICA (the choices of 4.3 are readings, not measurements); the block with the two CPUs
  and the arbiter; a whole second in the random runs (the clock's count is in the directed sequence only).

### 4.5 Results (measured, the block alone, 100 MHz constraint, two seeds a mode)

| Fit | ALMs | Registers | M10K | DSP | Fmax 85 C, register to register | Worst setup slack (paths from the bus's ports, with their modelled delays) |
|---|---|---|---|---|---|---|
| balanced (seeds 1, 2) | 346 / 349 | 220 / 220 | 8 | 0 | 141.6 / 128.9 MHz | +1.65 / +1.82 ns |
| synthesis technique "area" (seeds 1, 2) | 323 / 321 | 223 / 220 | 8 | 0 | 128.9 / 134.6 MHz | +2.02 / +1.76 ns |

All four close. Before the DSP's ring was an output (12 registers and their write decode) the same fits gave
339 / 338 and 307 / 309 ALMs.

## 5. Effects DSP (`rtl/aica/aica_dsp.sv`)

### 5.1 What it is

The AICA's effects processor: a program of 128 steps, written by the game's sound driver, runs once a sample. A step
multiplies a 24-bit value by a 13-bit one, adds, and may read or write one word of a delay memory in the sound RAM (a
ring that moves one word a sample: reverb, echo, chorus), a work memory of 128 words, one of 32 input registers and one
of 16 effect outputs. Its inputs are the 16 buses the channels send to (section 3); its outputs go to the output mixer,
each with its level and pan (section 6).

### 5.2 The rates of the original, and what was built for them

| | Original | Here |
|---|---|---|
| Steps | 128 a sample, one every 4 clocks of 22.5792 MHz: one every 17.7 clocks of 100 MHz | a step in 16 clocks; the 128 steps and one more that clears the sends take 2,064 of a sample's 2,267 clocks |
| Multiplier | 24 x 13 bits, once a step | one DSP block, used once in 16 clocks |
| Delay memory | one read or write a step | one request a step; an answer within 15 clocks of its request costs nothing, a later one makes the next step wait (docs/mem.md 4) |

Nothing here is faster than the original: one step at a time, one multiply a step. The 16 clocks of a step are spent
on area instead: every memory of the program is a block RAM read in a phase of its own, and the two conversions of the
delay memory's floating point are multiplications by a power of two in DSP blocks, not barrel shifters.

### 5.3 Shape

* **A step's 16 clocks**: phase 0 reads the instruction and the coefficient; phase 1 the work memory, the input and
  the address it names, and takes the accumulator of the step before, shifted; in phase 2 an input register is written
  (IWT) and the multiplier's inputs are taken; phases 2 and 3 make the memory's address; from phase 4 a memory read or
  write is asked for; at the end of phase 15 everything else changes at once (accumulator, the Y, fraction and address
  registers, work memory, effect output). A step whose memory answer has not come waits in phase 15.
* **Block RAMs** (16 M10K): the program (128 steps of 64 bits), the coefficients and the addresses, one RAM a byte
  because the CPUs write bytes (12); the work memory (128 x 24), the input registers (32 x 24), the effect outputs
  (16 x 16, with a read port for the mixer) and the sends (32 x 20). The program's RAMs are read only in their phase,
  so a write by a CPU in the middle of a step does not change that step.
* **Three DSP blocks**: the step's multiplier; a word read from the delay memory times 2^(11 - exponent) (or 2^8
  with NOFL); the value to write times 2^(its spare sign bits) (or 2^3 with NOFL, and the bits wanted taken from the
  product). The exponent to write is a priority encoder over the top 12 bit pairs.
* **The sends**: two pages of 16 sums. The channel engine's strobe adds a send to its bus in one page (read every
  clock, written back with the send added, stopped at the 20 bits' ends); the program reads the other page, the sums
  of the sample before, and the 129th step clears it. The pages swap at each sample. The engine keeps a bus's number
  steady from the clock before the strobe and leaves 20 clocks and more between two strobes (3 are needed).
* **The delay memory**: the address is MADRS[MASA] + the ring's count (unless TABLE) + the address register (ADREB) + 1
  (NXADR), kept inside the ring's size (RBL) and added to the ring's base (RBP), in words: the sum in one clock, size
  and base in the next, into the register that is the address port. The request stays until the answer; the answer
  is taken whenever it comes.

### 5.4 Choices where the notes leave one

| Case | Here |
|---|---|
| the float of a value with 12 or more spare sign bits (0, -1, small values) | the notes' loop does not end for 0 and -1: here the exponent stops at 12 and the twelfth place does not shift |
| a float with exponent 12 to 15 read | no hidden bit and the scale of 11, so that 0 written comes back 0 (the notes' rule gives 0x400) |
| when a word read reaches an input register (IWT) | from the second step after its read until another read replaces it (the notes: "2 or 3 steps"); its form, float or not, is the NOFL of two steps before the IWT |
| a step with both MWT and MRD | writes only |
| the accumulator | 26 bits, wraps |
| the sends' sums | stop at the 20 bits' ends at every send |
| the ring's count (MDEC_CT) | 0 after reset, one less after each sample's program |
| inputs 0x30-0x3f (the CD's two inputs and 14 with no meaning) | read 0. The CD's audio is needed at the output mixer only; into the DSP it is not built |
| the DSP's memories in the CPUs' map (`0x4000`-`0x45c7`: work memory, inputs, sends, outputs) | not built: writes are ignored, reads give 0 (4.3). They are not cleared by reset either |
| a CPU's write to the program in the middle of a step | takes effect from the next time the step is read |

### 5.5 Verification (measured)

* The reference is `sim/aica/aica_dsp_model.h`, written from the notes of section 7 and the table above, not from the
  RTL: one function call a step, in the notes' order, shifts and compares where the RTL multiplies.
* `tools/run_dsp.sh 1 10`: 10 seeds of 2,000 samples. A random program, coefficients and addresses (all 64 bits of
  each step random; by seed, about three steps in four, three in eight or one in twelve use the delay memory),
  rewritten at random while it runs, a quarter of those writes aimed at the step being done; sends from one every
  third clock to one in some hundreds, some large enough to stop the sums; the sound RAM full of random words,
  answering after 0 to 13 clocks (the most is the seed's: 0, 1, 4, 11 or 13), with answers nobody asked for; the
  ring's size and base changed between samples; the registers
  full of other values before reset. Compared with the model: after every step the accumulator, the Y, fraction and
  address registers, the two memory words and the NOFL history; every memory operation's direction, address and data,
  in order (21,000 to 197,000 a seed); at every sample the work memory, the input registers, the effect outputs (also
  through the mixer's port), both pages of sends and the ring's count. All equal.
* The same script runs a directed program with the expected values written by hand from the notes, without the
  model: a word read with NOFL reaching an input register two steps later and not one, the same word as a float a step
  after that, floats written and read back (0x123400 as 0x111a, 0x123 as 0x6123, 0x91a as 0x591a, 0 as 0x6000 and
  back as 0), the four shifts with the stop and the cut at 24 bits, a negated value, the Y register's two slices, the
  fraction register, the address register and +1 in an address, the ring moving one word down a sample in the delay
  memory and in the work memory, a bus's sum of the sample before and its stop at both ends. It passes.
* `tools/arm_mutate.sh tools/dsp_mutations.txt`: 131 deliberate errors, one at a time (every instruction field, the
  phases, the shifts with their stop and cut, both float conversions, the address and the ring, the sends' pages and
  their stop, the decode of the CPUs' writes, the wait for memory); each has to make the script above fail. All 131
  are caught. Four more were written and taken out as equal to the design: the write conversion's multiplier without
  sign (the bits taken do not depend on it), the shifted value and the address following their sources at every clock
  (the sources do not change while they are used), and the addresses' RAM read at every clock (its word is used only
  in the clock after its phase; the last run still had it: 131 of 132).
* Not verified: against a real AICA or a game's effect program (the choices of 5.4 are readings, not measurements);
  the block with the channel engine, the registers (RBL and RBP are inputs here) and the system's sound RAM; the
  time a memory answer takes in the system. A sample has 203 clocks to spare. Since 2026-11-13 (docs/mem.md 4) a step does not wait for its own answer but the next
  step does: an answer within 15 clocks of its request costs nothing, and each clock more is a clock of the next step's wait (bench: answers up to 22 clocks,
  10 seeds equal). A program that did not end would be cut by the next sample.

### 5.6 Results (measured, the block alone, 100 MHz constraint, two seeds a mode)

| Fit | ALMs | Registers | M10K | DSP | Fmax 85 C, register to register | Worst setup slack (both temperatures, the ports with their modelled delays) |
|---|---|---|---|---|---|---|
| balanced (seeds 1, 2) | 302 / 303 | 217 / 221 | 16 | 3 | 112.8 / 115.7 MHz | +0.75 / +0.76 ns |
| synthesis technique "area" (seeds 1, 2) | 290 / 290 | 228 / 218 | 16 | 3 | 112.9 / 117.5 MHz | +0.92 / +1.28 ns |

All four close. The tightest path is from the program's RAM (NOFL) through the write conversion's multiplier. On the
way (the four fits of each version):

| Version | ALMs | M10K | Worst setup slack | What changed |
|---|---|---|---|---|
| first | 387 to 400 | 8 | +0.88 to +1.18 ns | program, coefficients and addresses in RAMs with byte enables and a read enable: the tools add registers and compares around such a RAM (their warning 276020), 114 ALMs in all |
| one RAM a byte | 285 to 301 | 16 | -1.54 to -1.89 ns | no logic around the RAMs; the paths from the RAMs' outputs, slower than the registers the tools had added, no longer fit |
| registers at the two long paths | 286 to 298 | 16 | -0.58 to -0.76 ns | the shifted accumulator taken in phase 1; the memory address in a register |
| the address in two clocks (this one) | 290 to 303 | 16 | +0.75 to +1.28 ns | the sum, then size and base; the request one clock later |

## 6. Output mixer (`rtl/aica/aica_mix.sv`)

### 6.1 What it is

The last sum before the DAC. Each of the DSP's 16 effect outputs and each of the CD's two channels has a level and a
pan (`0x2000`-`0x2044`: EFSDL in bits 11-8, EFPAN in bits 4-0), which work as a channel's direct level and pan: level
15 leaves the value whole and each step under it halves it, level 0 gives nothing; a pan of `0x01`-`0x0f` halves the
left side once a step, `0x11`-`0x1f` the right, and 15 steps give nothing. The 18 are summed into a left and a right
total, and the channel engine starts its own two sums of the next sample from them (3.3).

### 6.2 The rates of the original, and what was built for them

| | Original | Here |
|---|---|---|
| Terms | 18 values, each to two sides, once a sample | one term and side a clock: 36 clocks, and 4 of pipeline, after the DSP's last step |
| Level and pan | a shift of 0 to 29 places | one DSP block: the value times a power of two, 16 bits of the product |

One sample has 2,267 clocks; the DSP takes 2,064 of them and its waits for memory (5.5), and the mix needs 40 after
that and before the next sample. With a memory operation in every step that still leaves one clock's wait a step, the
same 12 clocks for an answer as before.

### 6.3 Shape

* **The levels and pans**: two block RAMs of 32 words (4 and 5 bits), written by the CPUs' writes of `0x2000`-`0x207f`
  with their byte enables (the level is in the high byte, the pan in the low one) and read by the term's number. The
  registers block keeps the whole words for the CPUs' reads (4.2); these are the copies the mix uses.
* **A term's four clocks**: the level, the pan and the effect output are addressed; the value (the DSP's output, or the
  CD's sample of that clock) and the power of two that level and pan leave are taken; they are multiplied; bits 30-15
  of the product are added to the side's sum. A value with more than 15 places to go has no power of two: it adds
  -1 if it is negative and 0 if not, as the shift would.
* **One adder**: the two sums change places at every addition and the terms come left, right, left, right.
* **When**: the mix starts in the clock after the DSP's `run` falls, and clears both sums in that clock. They are
  whole from the 40th clock after the fall until the next fall. The effect outputs have to stay as they are for the
  first 33 of those clocks (the DSP writes them only while it runs).

### 6.4 Choices where the notes leave one

| Case | Here |
|---|---|
| pan 15 on a side (`0x0f`, `0x1f`) | nothing on that side, as the channels (3.4) |
| a negative value shifted out whole | -1, as an arithmetic shift; the channels' direct mix does the same |
| MONO (`0x2800` bit 15) | the pans do nothing: every term whole (by its level) on both sides |
| words `0x2048`-`0x207f` | no meaning; written into the RAMs' spare words, never read |
| the levels after reset | not cleared here (block RAMs). The top level has to write them at reset, as the DSP's program (to do with `aica_top`) |
| when the effect outputs reach the DAC | a channel's sound through the DSP is heard two samples after its direct sound: one for the sends' page (5.3), one because the mix of a sample's outputs is added to the next sample's channels. The notes give no figure for the original |
| the CD's sample | the one present when its term is taken (the 34th to 37th clock of the mix) |
| the sums' width | 21 bits: 18 values of 16 bits cannot pass it. The stop at 16 bits is the engine's, after its own sums |

### 6.5 Verification (measured)

* The reference is `sim/aica/aica_mix_model.h`, written from the notes of section 7 and the table above: one call a
  term and side, with shifts and compares where the RTL multiplies.
* `tools/run_mix.sh 1 10`: 10 seeds of 5,000 mixes. Levels and pans rewritten at random while the mixes run (one
  clock in five, any byte enables, words 0 to 31, and the bus's other signals moving with no write), MONO and the CD
  changing in the middle of a mix, the effect outputs changing whenever the DSP runs, a mix started as soon as the
  one before allows (the 40th clock) or up to 300 clocks later, the RAMs and the registers full of other values
  before a reset of one clock. Both sums are compared with the model's in every clock outside the 40 of a mix
  (about 250,000 clocks a seed). All equal.
* The same script runs 48 directed mixes with the sums written by hand, without the model: each level and pan alone,
  both ends of the pan, MONO, the lowest and highest values with 14, 16 and 28 places to go, each byte enable alone,
  every effect output alone on one side, the CD's two channels with their own levels and pans, the words that are
  not levels, 18 times the highest and the lowest value, and a reset in the middle of a mix. It passes.
* `tools/arm_mutate.sh tools/mix_mutations.txt`: 75 deliberate errors, one at a time (the start and the number of
  the terms, the pipeline's stages, the rules of level, pan and MONO, the value shifted out whole, the product's bits,
  the CD's terms, the RAMs' addresses and writes, the sums' exchange, width and clear, each register out of the
  reset). All 75 are caught: 73 by the directed mixes, 4 of them by those alone (the sums' width, which random
  values do not reach, and two of the pipeline's stages out of the reset), and the 2 writes without the strobe by
  the 10 seeds alone.
* Found on the way, in the bench: the first run of the mutations counted the directed mixes' failures only, because a
  failing seed's line did not have the word the script looks for, and it caught 69. Two of the six it missed (a
  level or a pan written without the strobe) are what the seeds catch; the other four (the run's history and the
  three stages out of the reset) were hidden by a reset of four clocks with the DSP's run low, which empties the
  pipeline by itself. The bench's reset is now one clock, with the run high in it in the directed sequence and in
  half of the seeds.
* Not verified: against a real AICA (6.4 are readings of the notes, not measurements); the block with the DSP and
  the channel engine (the 40 clocks before the next sample; the engine's side of the hand-over is in 3.5); the CD's samples
  themselves, which come from the GD-ROM (not built).

### 6.6 Results (measured, the block alone, 100 MHz constraint, two seeds a mode)

| Fit | ALMs | Registers | M10K | DSP | Fmax 85 C, register to register | Worst setup slack (both temperatures, the ports with their modelled delays) |
|---|---|---|---|---|---|---|
| balanced (seeds 1, 2) | 84 / 86 | 82 / 80 | 2 | 1 | 127.4 / 127.8 MHz | +1.84 / +1.88 ns |
| synthesis technique "area" (seeds 1, 2) | 85 / 85 | 84 / 82 | 2 | 1 | 136.4 / 133.1 MHz | +2.40 / +2.18 ns |

All four close. The tightest path is from the pans' RAM to the power of two. Of the 85 ALMs of the first "area" fit,
the fitter's report counts 58 as placed and 42 as unavailable, 40 of these for the virtual pins that stand for the
block's ports when it is fitted alone: inside the system the block should cost less than alone (not measured).

## 7. Sources

* Neill Corlett's Yamaha AICA notes (channel registers, envelopes, LFO, filter, ADPCM, common registers, the DSP's
  program format): the main description used for sections 3, 4 and 5.
* KallistiOS's sound driver and its ARM7 start-up code (BSD licence): how software uses the registers and the ARM7 (the
  FIQ handler, the SH-4 to ARM7 hand-over), read for behaviour only.
* Sega's AICA manual (https://segaretro.org/images/d/de/AICA_E.pdf): the 33.8688 MHz crystal, the 22.5792 MHz
  internal clock, the memory cycle of 4 clocks, 128 memory cycles a sample. The sound CPU's rate (about 2.82 MHz) is
  not in it: it is the figure of the emulators' drivers and of the developers' forums.
* The system's technical overview (the clocks: 33.8688 MHz from the GD-ROM unit, 22.5792 MHz in the audio block, the
  25 MHz G2 bus, the 16 Mbit sound memory).
* The ARM7 data sheet and the architecture's description for the CPU's behaviour; the binutils disassembler and
  `qemu-arm` as references in the checks.

No emulator's code was used for the RTL or the simulator.

## 8. The whole block (`rtl/aica/aica_top.sv`)

### 8.1 What it is

The five blocks of sections 2 to 6 with what joins them: one bus for the two CPUs, one port to the sound RAM, and the
clearing of the registers after reset. Outside it stay the sound RAM itself (16-bit words, `ram_*`), the main CPU's
side of the G2 bus (`s_*`, 32 bits, with a select: 0 the registers, 1 the real-time clock, 2 the sound RAM), the
CD's sample and the 44.1 kHz output.

### 8.2 Shape

* **The CPUs' bus.** The sound CPU's memory port and the main CPU's are served one access at a time, in turns when
  both ask. An access is taken into registers in the clock it starts (address, data, byte enables, whose it is), so
  that no path goes from a CPU through the bus into another block's RAM; that clock was already there, so it adds
  none. The sound CPU's addresses from 0x800000 are the registers, the rest the sound RAM.
* **Halves.** The registers are 16 bits: an access with none of the two low bytes is answered with nothing. An access
  to the sound RAM is one or two 16-bit accesses (low half, then high half), only the halves with a byte wanted.
* **The sound RAM's port.** The DSP first, then the channels, take the port in the clock they ask if it is free; the
  CPUs' bus is given it a clock after it asks, when nobody had it or asked for it in that clock, and gives it back
  after every half. An access that has been shown is not taken back or changed until its answer.
* **After reset** the bus writes 0 to 0x0000-0x207f (the channels' registers, the effect levels) and 0x3000-0x3bff
  (the DSP's coefficients, addresses and program), which those blocks keep in RAMs of their own; the registers block
  clears its own. The sound CPU is held in reset by the registers block (0x2c00) until the main CPU lets it go.

### 8.3 Choices and limits

* The DSP's work memories (TEMP, MEMS, EFREG) are block RAMs that reset does not clear and the bus cannot write; the
  channels' LFO counters are not cleared either (reset sets the envelopes to off, and a key-on starts the rest). After
  a reset in the middle of sound, an effect program may see old values for some samples. Power-on gives zeros.
* The channels' pass must end within its sample, and it does (the worst measured in the bench: clock 588 of 2,267
  with 15 channels reading and memory answers within 4 clocks).
* The DSP needs a memory answer within 12 clocks (5.5). In this block alone the wait is the memory's latency plus an
  access in flight: the system's sound RAM must answer in about 5 clocks. **Checked against the SDRAM controller on
  2026-11-13 (docs/mem.md 4): the DSP now keeps its request in registers and the next step waits for the answer, so 15 clocks
  from request to answer cost nothing; the SDRAM (6 on a row hit, 10 or more on a miss) passes the whole-block bench on 10 seeds.**
* A register write takes effect in the clock it reaches its block: one in the middle of the channels' pass or of the
  DSP's steps changes part of that sample. The bench writes the registers the models see between passes only.

### 8.4 Verification (measured)

`sim/aica/tb_top.cpp` (`tools/run_top.sh 1 10`): the block with a sound RAM that answers in 0 to 4 clocks (a random
limit a seed), against the three models of sections 3, 5 and 6 joined as the block joins the RTL (the channels' sends
to the DSP, the DSP's outputs and the CD through the mixer back into the channels' sums, two samples later).

* Before the run every register kept in a block's RAM is filled with other values (the channels with their key bit,
  the effect levels at their highest) and the block is reset in a random clock: the models start empty, so anything
  the clearing leaves is heard. The channels' LFO counters, which reset does not clear, are read from the machine once.
* 4 to 16 channels, the effect levels, the DSP's coefficients, addresses and 116 program steps with a ring in the
  sound RAM are written through the main CPU's port; during the run it changes channel registers (keys too), levels
  and the CD's values between passes, reads registers back, and reads and writes its own part of the sound RAM with
  random byte enables.
* The sound CPU runs a program (`sim/aica/top_prog.S`) loaded through the main CPU's port: word and byte stores and
  loads over 2 KiB of the sound RAM, reads of two registers, and an interrupt handler for the sample interrupt that
  counts them.
* Compared: both outputs and the 16 sends of every sample; the DSP's ring at the end; every word the main CPU reads;
  the sound CPU's words against the same sums done in C; the interrupts counted against the samples; the main CPU's
  interrupt line and the real-time clock in a directed part; and that an access shown to the sound RAM does not
  change before its answer.
* Result: 10 seeds equal, 278 to 285 samples each, 236 to 263 of them with sound, 250 interrupts counted of 250.
* Mutations (`tools/arm_mutate.sh tools/top_mutations.txt`): 20, all caught (byte lanes, halves, the decode of both
  CPUs, the acknowledge, the three parts of the clearing, the lock and the grant of the sound RAM's port, the sound
  CPU's reset and interrupt, the answers of the DSP and the channels).
* In `dc_top` (docs/soc.md 2.5, 4, 6.19): the smoke test's part E and ten mutations of the glue; the system fit with
  the block closes 0 of 4 seeds, with no failing path in the sound block.
* Not verified: the models against a real AICA; a game's sound driver; the block with the real sound RAM (the
  testbench's answers in 0-3 clocks); register writes in the middle of a pass (8.3).

### 8.5 Results (measured, the block alone, 100 MHz constraint, two seeds a mode)

| Fit | ALMs | Registers | M10K | DSP | Fmax 85 C, register to register | Worst setup slack (both temperatures, the ports with their modelled delays) |
|---|---|---|---|---|---|---|
| balanced (seeds 1, 2) | 2,248 / 2,261 | 1,404 / 1,454 | 48 | 5 | 101.0 / 107.1 MHz | +0.015 / +0.661 ns |
| synthesis technique "area" (seeds 1, 2) | 2,113 / 2,116 | 1,434 / 1,432 | 48 | 5 | 105.8 / 103.5 MHz | +0.312 / +0.341 ns |

All four close. The tightest paths: the channels' register RAM to the engine's datapath, the sound CPU's instruction
register to its register address, the clearing state to the registers block. Two earlier versions did not close
(-0.12 to -0.63 ns, then -0.002 to -0.57 ns): the first had the channels' request reach the sound CPU's acknowledge
through the arbiter in one clock, the second had a CPU's address reach the blocks' RAMs through the bus.

## 9. The block in the Pocket's budget (2026-11-15, branch `audio`)

The full block above (2,248-2,261 ALMs balanced) does not fit next to the rest of the console: the whole Pocket core with it
needed 19,124 ALMs (FX = 0 already) against 18,480 (docs/audio-cuts.md). The Pocket builds therefore use `aica_top`
with `FX = 0` (no effects DSP, no output mixer for it) and the macros `AICA_NOFILT` / `AICA_NOLFO` in `aica_chan` (no
low-pass filter and filter envelope, no LFOs). With all three the block is 2,647 ALUTs standalone (3,341 full), about 1,520
ALMs in the whole system (a1 fit, FX = 0 only: ARM7 485, channels 859, registers 211, glue 138). The full block stays the
default of every file and of every bench; `make top_nofx`, `make chan_cut` and `make top_cut` (sim/aica) build the cut
versions against the same models with the cut features switched off in the model (`NOFX`, `NOFILT`, `NOLFO`).

## 10. Area round of 2026-11-29 (branch `area-audio`): -91 ALMs for the Pocket's block, no change of behaviour

Measured the same way as 8.5 (`tools/aica_fits.sh aica_top "FX=0"`, balanced, 100 MHz, `quartus/gpu.sdc`, the macros `AICA_NOFILT`
`AICA_NONOISE` `AICA_NOLFO` as the Pocket build sets them, seeds 1-3): 1,754 / 1,765 / 1,770 ALMs before (mean 1,763), 1,674 / 1,665 /
1,677 after (mean 1,672); worst setup slack over all corners +0.66 / +0.95 / +1.03 ns before, +0.78 / +1.23 / +0.70 ns after. The three changes:

| Change | ALMs (mean of the seeds, standalone) | What it costs |
|---|---|---|
| `arm7_core`: the LDM / STM register list is walked a bit at a time (S_LC counts the list by rotating `ir[15:0]` through 16 places, one clock a bit, charging 1 original cycle for each register of the list; S_LSK shifts the list down past the clear bits; `li` is the register number) instead of a 16-bit popcount, a lowest-bit encoder and a clear-lowest-bit adder; the first register of a store is read after the count pass, before the base is written back, as before | arm7_core 644 -> 601 (3 seeds each; -43) | 16 + up to 16 clocks more for a block transfer (35 clocks of 100 MHz are one original cycle, a block transfer costs at least 3: the pace is unchanged, the cycles charged are the data sheet's, the charge is taken at the start of the transfer so that the fetch sees the whole of it) |
| `aica_chan` with `AICA_NOFILT`: the filter envelope's rate is not selected (`rsel` stays 0), so the rate fields R16 / R17, the filter envelope's state RAM and its register copy go; with `AICA_NOLFO`: the pitch LFO's multiplication (C2's `A_MP` / `B_PW` loads), states C4 / C5 and the shift 17 - pd are left out | aica_top -21 (3 seeds: 1,739 / 1,737 against 1,754 / 1,765; 2 M10K fewer) | none: the outputs are the model's with the same features off; the full build is the same text as before |
| `aica_chan`: the two sums leave through the multiplier (times 1, new `B_ONE`) and the shifter, which now has one source (the product) instead of three (product, left sum, right sum) | -31 (3 seeds: 1,703 -> 1,672) | the end of a sample takes 4 clocks more (FIN0-FIN7 instead of FIN0-FIN3), once a sample; `smp_valid` and the sample values are the same |

Verification: `tools/run_arm.sh 1 10 300` and `11 60 600` (ISS, qemu for the user subset, cycles charged against the data sheet's table, both
memory timings), `tools/run_arm_sys.sh`, `tools/arm_mutate.sh` (126 lines: the ten about the block transfers adapted to the new
registers, seven new: charge, rotation restoring the list, count of r15, the skip step, the next-register step, the last-register test, the first
pass), `tools/run_chan.sh 1 10 3000` on the full build and on `make chan_cut`, `tools/arm_mutate.sh tools/chan_mutations.txt` (112 lines, five new for the
end of a sample; two older patterns, `disdl_0_not_muted` and `send_0_not_muted`, were made to name the full build's branch of the `ifdef`: the first
occurrence of their text is in the cut branch, which the full build does not compile, so they would have tested nothing), `run_top.sh 1 10` on
`make top`, `top_nofx`, `top_cut`, `top_sdr_cut` seeds 1-4, `tools/arm_mutate.sh tools/top_mutations.txt` (20 of 20), `tools/sys_smoke.sh "1 2 3"`.
The cut branches are checked by `make chan_cut` / `top_cut` against the model with the features off, and by three hand-made mutations of the new
NOLFO states (all caught); the mutation scripts build the full block only.
