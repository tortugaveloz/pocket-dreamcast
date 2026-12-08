# pocket-dreamcast

**Games for the Pocket core:** the converter page turns a Dreamcast `.chd` into the files the core loads, in your browser, nothing uploaded: https://tortugaveloz.github.io/pocket-dreamcast/ (source in `web/`, notes in [docs/web.md](docs/web.md)).

A Sega Dreamcast for the Analogue Pocket's Cyclone V (5CEBA4F23C8: 18,480 ALMs, 66 DSP blocks, about 3.1 Mbit of
M10K), written in SystemVerilog: so far the CPU (an SH-4, SH7091 class) and the GPU (the PowerVR2 of the Holly chip),
both on **one 100 MHz clock**, with **no double-precision hardware** (the FPU computes PR=1 operations in single
precision, as MIRLO64's VR4300 does for the N64). The rest of the console (the SH-4's peripherals, Holly's system
side, AICA, GD-ROM, Maple, the memory controllers, the Pocket's own interface) is not built yet.

Status:

* **CPU** (branch `main`): with caches it closes 100 MHz in all corners standalone: 5524 ALMs, 4 DSP, 26 M10K with
  FIPR / FTRV on the FMA unit, 6529 ALMs, 8 DSP, 28 M10K with the dot-product unit (3/3 seeds each); the integer side
  alone is 3544 ALMs. Numbers: [docs/area.md](docs/area.md). Microarchitecture: [docs/cpu.md](docs/cpu.md).
  How it is verified: [docs/verification.md](docs/verification.md).
* **GPU** (branch `gpu`): tile accelerator, object-list walker, ISP (4 pixels per clock), TSP with texel cache, write-back
  in all pack modes, sync generator and frame-buffer read-out. Not built yet: punch-through list, modifier volumes, fog,
  background plane, scaler. Design: [docs/gpu.md](docs/gpu.md). Measured blocks: [docs/gpu-area.md](docs/gpu-area.md).
* **CPU + GPU** (branch `soc`, `rtl/soc/dc_top.sv`): 14,356 / 14,360 ALMs (78 % of the device), 50 DSP, 166 M10K with
  FIPR / FTRV serial; closes 100 MHz on both seeds measured, by a small margin (+0.05 ns on the worse one).
  [docs/soc.md](docs/soc.md) has the measurements and what limits them.

## Decisions

* **One clock, 100 MHz.** The real console's SH-4 runs at 200 MHz, dual-issue. Everything here (core, FPU, caches, store
  queues) is on a single 100 MHz clock; the interfaces to the future peripherals (INTC, BSC, TMU, DMAC, PowerVR2, AICA) are
  plain synchronous ports on that clock (`sh4_top`: interrupts, a read channel, a write channel). docs/area.md has the
  slack per corner and the paths that remain closest.
* **Single issue.** The first version had optional dual issue; it cost +32 % logic and 2 ns of critical path for 0-12 % fewer
  cycles on the benchmark loops (docs/cpu.md, 1.3). The core that targets 100 MHz is single issue with a 7-stage pipeline.
* **FIPR / FTRV: two settings.** `FIPR_SER = 0` (default): a four-multiplier dot-product unit; `FIPR_SER = 1`: the four products
  run one after the other on the FMA unit (fewer ALMs and DSP blocks, more cycles per FIPR / FTRV). docs/area.md has both.
* **Little endian.** The Dreamcast runs the SH-4 little endian; big-endian support is only built with `BE = 1` (not verified).
* **fp64 is fp32.** `FPSCR.PR = 1` instructions convert their operands to single precision, compute in single
  precision and convert back. `docs/fpu.md` lists exactly what is and is not bit-exact.
* **Operand cache is write-through, no write-allocate** (as MIRLO64's data cache): smaller than the SH-4's
  copy-back cache, and RAM that a DMA master or the PowerVR reads is always current. OCBP/OCBWB are no-ops,
  OCBI invalidates, MOVCA.L is a plain store. Details in `docs/cpu.md`.
* **No MMU yet.** Only the `MMUCR.AT = 0` address space is built (U0/P0, P1, P2, P3 masked to 29 bits, P4 with the store queues
  and the cache registers). The UTLB/ITLB is an optional later stage, to be measured separately; a first draft is parked in
  `parked/`.
* **Clean room.** Written from the Hitachi SH7750 Programming Manual (ADE-602-156B) and Hardware Manual only.
  See "Prior art looked at" below.

## Layout

```
rtl/        SystemVerilog sources (sh4_*.sv): core, FPU units, caches (sh4_mem.sv), top level
sim/        Verilator testbenches: tb_core.cpp (core alone, toy cache), tb_top.cpp (core + caches + bus memory), sim/fpu, sim/decode
tests/asm/  assembly tests (directed, self-checking system tests, random-test epilogue)
tests/bench kernels used for the CPI figures (bench_fp: FPU kernels)
tools/      assembler wrapper, random program generators, ISS, FP model, qemu/ISS/RTL comparison, mutation checks, Quartus flow
quartus/    constraints for the standalone compiles (core.sdc, top.sdc, clk_only.sdc)
docs/       cpu.md, fpu.md, area.md, verification.md; gpu.md and gpu-area.md (the PowerVR2: design, measured blocks); soc.md (CPU + GPU combined)
rtl/gpu/    the PowerVR2 (gpu_top.sv and its blocks); sim/gpu its Verilator tests against C++ models
rtl/soc/    dc_top: the CPU and the GPU on one clock with the glue (docs/soc.md); sim/soc its Verilator smoke test (tests/soc)
parked/     the unfinished MMU draft (not part of the build)
```

## Building and running

Tools are taken from `$HOME/local` (extracted .deb packages: Verilator 5.020, `sh4-linux-gnu-*` binutils/gcc 13,
`qemu-sh4` 8.2.2) and Quartus Prime Standard 25.1; `. tools/env.sh` sets the paths.

```
. tools/env.sh
(cd sim && make)                          # sim/build_s (core alone) and sim/build_t (core + caches + bus)
tools/run_rand.sh 1 200 30 +dwait=35 +ilat=3          # random programs: ISS and qemu reference vs the core (replays on misses)
SIM=sim/build_t/Vsh4_top tools/run_rand.sh 1 200 30 +cache +dwait=30 +ilat=3     # the same on core + caches
tools/run_sys.sh tests/asm/*.S            # self-checking system tests (cache1.S needs SIM=sim/build_t/Vsh4_top)
tools/regress.sh [quick]                  # all of the simulation checks; FIPR_SER=1 tools/regress.sh: the serial FIPR build
tools/run_fp.sh 1 100 60                  # random FP programs vs qemu
python3 tools/test_fpu.py fma             # an FPU unit against the model (fma, divsqrt, misc, dot); python3 tools/test_fp_dir.py
tools/bench.sh                            # cycles per iteration of the kernels in tests/bench
tools/mutate.sh                           # deliberate RTL bugs; the tests must notice
python3 tools/check_decode.py sim/decode/decode_dump.txt   # decoder vs binutils over all 65536 opcodes
```

Area and timing (standalone compile, virtual pins, 100 MHz clock, three seeds each; `tools/final_fits.sh` runs all of the
configurations of docs/area.md, `tools/qfit.sh` one configuration):

```
SDC=$PWD/quartus/top.sdc tools/fit_batch.sh T sh4_top "" t1 3     # core + caches, seeds 1-3, balanced and area-optimised
tools/fit_table.py T_t1                                           # mean and range over seeds
tools/entity_table.py <fit dir>                                   # area per block
tools/sta_ends.sh <fit dir>                                       # worst slack per endpoint group
tools/gpu_fits.sh isp_tile "L=4 AUTOSORT=1" isp_L4A1             # a GPU block (rtl/gpu, quartus/gpu.sdc), seeds 1-2
```

### Nightly builds

Every night at 00:00 (Europe/Madrid) the default branch is built with the fit recorded in `tools/nightly.env` (the seed is not searched for) and, if that compile closes timing in every analysis, published as an artifact of the [Nightly workflow](https://github.com/tortugaveloz/pocket-dreamcast/actions/workflows/nightly.yml), kept for two weeks: a zip to unpack onto the SD card's root, like a release. `tools/nightly.sh` is that build, and it can be run by hand (it needs Quartus and `QUARTUS_BIN`). It can also be run by hand on any branch (Actions > Nightly > Run workflow). When the sources change so that the recorded seed no longer closes, the nightly fails and a seed sweep (`tools/pocket_batch.sh`) is due; the seed that closes goes into `tools/nightly.env`. The workflow uses Quartus Prime Lite 23.1 in a container, the recorded fit was measured with Standard 25.1. A nightly is the tree of that day: it has not been tried on a Pocket the way a release has.

## Prior art looked at

* The SH-2 core under `pocket_saturn_core/src/fpga/rtl/SH` (from Saturn_MiSTer, no licence file upstream): only
  skimmed for how an SH-2 pipeline is split into files. Nothing was copied.
* J-Core (the SH-2 "J2" and its decoder-in-microcode approach): known by description only; not read, not used.
* MIRLO64's `rtl/mips/mips_core.sv` and `fpu_n64.sv` and `docs/mips.md` (same author): the fp64-as-fp32 rule and the
  write-through data cache with a store FIFO are taken from there as ideas, not as code.
* qemu's `target/sh4`: used as an executable reference only (and found wrong in places; see verification.md).

## License

Pocket Dreamcast is released under the [Apache License 2.0](LICENSE). The third-party material it includes keeps its own license: see [NOTICE](NOTICE).

Dreamcast is a trademark of SEGA. This project is not affiliated with or endorsed by SEGA or Analogue.

This development is AI assisted.
