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
| ARM7 sound CPU (`arm7_core`) | **built, verified in simulation** (section 2) | 687-693 alone with the area technique, 747-750 balanced (measured, 2.6) | 0 | 2 | multi-cycle, registers of all modes in block RAM |
| 64 channels (address generator, ADPCM, envelopes, LFO, filter, mixer) | not built | 700-1,100 (estimated) | 2-3 | 6-10 | one channel engine, time-multiplexed: 100 MHz / 44.1 kHz = 2,267 clocks a sample, about 35 a channel |
| Registers, timers, interrupts, RTC, the SH-4's side of the bus | not built | 300-500 (estimated) | 0 | 2-4 | channel registers in block RAM |
| Effects DSP (128 steps a sample) | not built | 500-800 (estimated) | 1-2 | 2-3 | reverb and chorus of the games' sound drivers; could be left out of a first version |
| Sound RAM, 2 MiB | - | - | - | - | in the SDRAM, shared with main RAM (docs/gpu.md section 9) |

Order of work: (1) the ARM7 core, (2) the channel engine against a C++ model written from the notes of section 5,
(3) registers, timers, interrupts and the clock, (4) the DSP, (5) the block inside `dc_top`, fitted with the CPU and the
GPU. The Pocket's audio output is 48 kHz I2S: the 44.1 kHz stream is resampled where the block meets the Pocket's
interface, outside this block.

## 2. The ARM7 core (`rtl/aica/arm7_core.sv`)

### 2.1 What it is

The AICA's CPU is an ARM7DI-class core: ARM architecture version 3 in its 32-bit program and data configuration,
little endian, no Thumb, no long multiplies, no halfword loads, no coprocessor. It runs the sound driver each game
loads into sound RAM; the SH-4 holds it in reset while it loads the driver. Its interrupts come from the AICA on the FIQ
line (section 5).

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
* **Shifter**: one rotator to the right and a mask. A shift left by n is a rotation right by 32 - n with the low n
  bits cleared; a shift right clears the high n bits or fills them with the sign. It also does the rotation of an
  unaligned load, the byte of a byte load and of SWPB, and the multiply's shift.
* **Multiply**: shift-and-add, one bit of the multiplier a clock, ending when the rest of the multiplier is zero (no
  DSP block).

Memory port: `m_req` with `m_addr` / `m_we` / `m_byte` / `m_wdata` held until the clock where `m_ack` is high; a read's
word is on `m_rdata` in that clock (always the aligned word: the core takes the byte or rotates the word); a byte store
has the byte in all four lanes; `m_fetch` marks an instruction fetch.

### 2.3 Clocks per instruction (measured in simulation)

| Memory | Clocks an instruction, random programs | At 100 MHz |
|---|---|---|
| answers in the request's clock | 4.3-4.4 | about 23 million instructions a second |
| synchronous RAM (one clock later) | 5.6-5.7 | about 17.5 million |

The original's rate is **not confirmed**. The system's technical overview gives 22.5792 MHz (two thirds of 33.8688 MHz)
as the frequency of the AICA's audio block; secondary sources give other figures for the CPU. An ARM7DI needs about 1.9
clocks an instruction on typical code, which at 22.5792 MHz would be about 12 million instructions a second. The core
here is not slower than that with a one-clock memory; with the sound RAM in the SDRAM the fetch will take longer
(to be measured at integration; a fetch ahead of the execution is the first thing to add if it does not reach). A
divider that holds the core back to the original's rate belongs to the integration too, once the rate is known.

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
| `tools/run_arm.sh 1 300 300` | 300 random bare-metal programs (`tools/gen_arm.py`: every data processing form, shifts, conditions, r15 operands, multiplies, every addressing mode, block transfers, PSR access, SWP, exceptions, mode changes, FIQ and IRQ at random instruction counts): the RTL's registers of every mode and the first 256 KiB of RAM against the simulator's, with a synchronous RAM and with one that answers 0-3 clocks later | see 2.6 |
| the same, `user` kind | 300 user-mode programs run three ways: RTL = simulator = `qemu-arm` | see 2.6 |
| `tools/arm_check_decode.py` | the class of 200,000 instruction words (`arm7_dec`) against the binutils disassembler; the differences accepted are listed in the script with their reasons (section 2.4's first two rows) | see 2.6 |
| `tools/run_arm_sys.sh` | six directed tests (`tests/arm/`) with register values written by hand: the lines high from reset, an IRQ into IRQ mode, FIQ and IRQ together, SWI and undefined traps from user mode, the fixed cases of 2.4 | see 2.6 |
| `tools/arm_mutate.sh` | deliberate bugs (`tools/arm_mutations.txt`), each to be noticed by the test named in its line | see 2.6 |

`qemu-arm` is a second opinion only on the user-mode subset that later ARMs run the same way; exceptions, modes and
interrupts rest on the simulator, the directed tests and the data sheet's text.

### 2.6 Results

Simulation, 2026-11-10, on the core of this commit:

| Check | Result |
|---|---|
| `tools/run_arm.sh 1 300 300` | seeds 1-300, both kinds, both memory timings: all match (the user kind also equal to `qemu-arm`) |
| `tools/arm_check_decode.py` | ARM DECODE PASS (200,000 words; accepted differences: 355 MSR with other bits in its fixed fields, 17,137 compares without S that are neither MRS nor MSR, 941 shifts by register with bit 7 set, all three trap here) |
| `tools/run_arm_sys.sh` | six directed tests pass (`block_banks` added: the registers a block load with S writes, rotations by a register amount of 32 and its multiples) |
| `tools/arm_mutate.sh` | 86 mutations, 86 caught: 73 by the random programs (seeds 1-20), 7 by the directed tests, 6 by the decoder check, each mutation run against the test its line names |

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

| Setting | ALMs (seeds 1, 2, 3) | Fmax at 85 C (MHz) | Worst setup slack (ns) |
|---|---|---|---|
| balanced | 747 / 750 / 748 | 115.4 / 121.0 / 112.9 | +1.34 / +1.66 / +1.14 |
| balanced, synthesis technique "area" (`techarea`) | 687 / 693 / 689 | 112.0 / 117.3 / 109.6 | +1.07 / +1.34 / +0.87 |

The first version of the core (operands selected in the ALU's clock, a shifter of two halves) took 804-814 ALMs at
102-106 MHz. What moved it: the ALU's controls as registers, one incrementer for r15, the shifter as a rotator and a
mask, the loads' offsets and the link values through the ALU. Tried and worse or equal: hand-written shifter stages,
loads through the ALU, other state encodings, mux restructuring off.

The synthesis technique "area" is worth about 60 ALMs on this block. Set for the whole of `dc_top` it gave 160 ALMs
and no closure (docs/soc.md); for the sound block it is meant as an assignment on its instance only. **Not tried
inside `dc_top` yet.**

## 3. Channel engine

Not built. Plan: one engine steps through the 64 channels each sample (about 35 clocks a channel at 100 MHz); the
channel registers and the per-channel state (address, fraction, ADPCM state, envelope levels, LFO phase, filter state)
live in block RAM; key-on (KYONEX) is a sweep over the channels that latches each channel's KYONB.

## 4. Registers, timers, interrupts, real-time clock

Not built. The registers are at `0x800000` for the ARM7 and at `0xA0700000` for the SH-4: 64 channels of 0x80 bytes,
the common registers from `0x2800`, the DSP's from `0x3000`; the real-time clock is at `0xA0710000` for the SH-4.

## 5. Sources

* Neill Corlett's Yamaha AICA notes (channel registers, envelopes, LFO, filter, ADPCM, common registers, the DSP's
  program format): the main description used for sections 3 and 4.
* KallistiOS's sound driver and its ARM7 start-up code (BSD licence): how software uses the registers and the ARM7 (the
  FIQ handler, the SH-4 to ARM7 hand-over), read for behaviour only.
* The system's technical overview (the clocks: 33.8688 MHz from the GD-ROM unit, 22.5792 MHz in the audio block, the
  25 MHz G2 bus, the 16 Mbit sound memory).
* The ARM7 data sheet and the architecture's description for the CPU's behaviour; the binutils disassembler and
  `qemu-arm` as references in the checks.

No emulator's code was used for the RTL or the simulator.
