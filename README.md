# Pocket Dreamcast

This is a Proof-of-Concept Dreamcast core for the Analogue Pocket.

The main reason I'm releasing this is so it serves as a foundation in case others find it interesting or have ideas to push this further. This core is in an alpha stage.

Please know that most games won't boot, there are issues left and right, and there's lots of work ahead in general for this core. However, the FPGA is at its limit already, so I doubt we'll ever have a properly running Dreamcast core.

**Games for the Pocket core:** a converter page is included that turns Dreamcast `.chd` format into the files the core loads. Please go through this website to do that conversion:

https://tortugaveloz.github.io/pocket-dreamcast/

**VMU core:** `vmucore/` holds a second core, `tortuga.DreamcastVMU`, that is only the Dreamcast's Visual Memory Unit (an LC86 CPU in RTL running the VMU's own firmware, which you supply yourself, with the 48 x 32 LCD, the buzzer and the 128 KB flash). It picks a game with the same `.json` files as the Dreamcast core and shares that game's memory card, `<game>.vmu`. See `docs/vmucore.md`.

## Decisions made to fit in AP

* **One clock, 100 MHz.** The real console's SH-4 runs at 200 MHz, dual-issue. Everything here (core, FPU, caches, store
  queues) is on a single 100 MHz clock; the interfaces to the future peripherals (INTC, BSC, TMU, DMAC, PowerVR2, AICA) are
  plain synchronous ports on that clock (`sh4_top`: interrupts, a read channel, a write channel). docs/area.md has the
  slack per corner and the paths that remain closest.
* **Single issue.** The core that targets 100 MHz is single issue with a 7-stage pipeline.
* **FIPR / FTRV: two settings.** `FIPR_SER = 0` (default): a four-multiplier dot-product unit; `FIPR_SER = 1`: the four products
  run one after the other on the FMA unit (fewer ALMs and DSP blocks, more cycles per FIPR / FTRV). docs/area.md has both.
* **fp64 is fp32.** `FPSCR.PR = 1` instructions convert their operands to single precision, compute in single
  precision and convert back. `docs/fpu.md` lists exactly what is and is not bit-exact.
* **Operand cache is write-through, no write-allocate** (as MIRLO64's data cache): smaller than the SH-4's
  copy-back cache, and RAM that a DMA master or the PowerVR reads is always current. OCBP/OCBWB are no-ops,
  OCBI invalidates, MOVCA.L is a plain store. Details in `docs/cpu.md`.
* **No MMU yet.** Only the `MMUCR.AT = 0` address space is built (U0/P0, P1, P2, P3 masked to 29 bits, P4 with the store queues
  and the cache registers). The UTLB/ITLB is an optional later stage, to be measured separately; a first draft is parked in
  `parked/`.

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
