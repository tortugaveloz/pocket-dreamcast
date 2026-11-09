# pocket-dreamcast

An SH-4 (SH7091 class, the Sega Dreamcast's CPU) written in SystemVerilog for the Analogue Pocket's
Cyclone V (5CEBA4F23C8: 18,480 ALMs, 66 DSP blocks, about 3.1 Mbit of M10K).

The first deliverable is the CPU alone, with an honest area number: what an SH-4 costs on this chip when the
whole system runs from **one 100 MHz clock**, with **no double-precision hardware** (the FPU computes
PR=1 operations in single precision, as MIRLO64's VR4300 does for the N64).

Status and numbers: [docs/area.md](docs/area.md). Microarchitecture: [docs/cpu.md](docs/cpu.md).
How it is verified: [docs/verification.md](docs/verification.md).

## Decisions

* **One clock, 100 MHz.** The real console's SH-4 runs at 200 MHz, dual-issue. Everything here (core, FPU, MMU,
  caches, store queues) is on a single 100 MHz clock; the interfaces to the future peripherals (INTC, BSC, TMU,
  DMAC, PowerVR2, AICA) are plain synchronous ports on that clock.
* **fp64 is fp32.** `FPSCR.PR = 1` instructions convert their operands to single precision, compute in single
  precision and convert back. `docs/fpu.md` lists exactly what is and is not bit-exact.
* **Operand cache is write-through, no write-allocate** (as MIRLO64's data cache): smaller than the SH-4's
  copy-back cache, and RAM that a DMA master or the PowerVR reads is always current. OCBP/OCBWB are no-ops,
  OCBI invalidates, MOVCA.L is a plain store. Details in `docs/cpu.md`.
* **Clean room.** Written from the Hitachi SH7750 Programming Manual (ADE-602-156B) and Hardware Manual only.
  See "Prior art looked at" below.

## Layout

```
rtl/        SystemVerilog sources (sh4_*.sv)
sim/        Verilator testbench (tb_core.cpp, Makefile) and the decoder dump bench
tests/asm/  assembly tests (directed, self-checking system tests, random-test epilogue)
tests/bench kernels used for the CPI figures
tools/      assembler wrapper, random program generator, ISS, qemu/ISS/RTL comparison, mutation checks, Quartus flow
quartus/    constraints for the standalone compiles
docs/       cpu.md, area.md, verification.md, fpu.md ...
```

## Building and running

Tools are taken from `$HOME/local` (extracted .deb packages: Verilator 5.020, `sh4-linux-gnu-*` binutils/gcc 13,
`qemu-sh4` 8.2.2) and Quartus Prime Standard 25.1; `. tools/env.sh` sets the paths.

```
. tools/env.sh
(cd sim && make)                          # sim/build_s (single issue) and sim/build_d (dual issue)
tools/run_rand.sh 1 200 30                # 200 random programs: ISS and qemu reference vs both RTL builds
tools/run_sys.sh tests/asm/sys1.S tests/asm/irq1.S tests/asm/irq2.S tests/asm/irq3.S   # self-checking system tests
tools/run_cmp.sh tests/asm/mac3.S         # one directed test against the references
tools/bench.sh                            # cycles per iteration of the kernels in tests/bench
tools/mutate.sh                           # deliberate RTL bugs; the tests must notice
python3 tools/check_decode.py sim/decode/decode_dump.txt   # decoder vs binutils over all 65536 opcodes
```

Area and timing (standalone compile of the CPU, virtual pins, 100 MHz clock, three seeds):

```
tools/fit_batch.sh A sh4_core "DUAL=1" dual    # seeds 1-3, balanced and area-optimised
tools/fit_table.py A_                          # mean and range over seeds
tools/entity_table.py <fit dir>                # area per block
```

## Prior art looked at

* The SH-2 core under `pocket_saturn_core/src/fpga/rtl/SH` (from Saturn_MiSTer, no licence file upstream): only
  skimmed for how an SH-2 pipeline is split into files. Nothing was copied.
* J-Core (the SH-2 "J2" and its decoder-in-microcode approach): known by description only; not read, not used.
* MIRLO64's `rtl/mips/mips_core.sv` and `fpu_n64.sv` and `docs/mips.md` (same author): the fp64-as-fp32 rule and the
  write-through data cache with a store FIFO are taken from there as ideas, not as code.
* qemu's `target/sh4`: used as an executable reference only (and found wrong in places; see verification.md).
