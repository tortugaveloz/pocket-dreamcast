# Design of the remaining elements

State at 2026-11-13 (commit of this page): built and simulated are the CPU, the GPU, the sound block, the SDRAM / PSRAM
controllers, the loader, Maple with a controller, the TMU / INTC / SCIF and the register stores (docs/mem.md,
docs/periph.md). This page designs what is **not** built, in the order that decides whether a game can run, with the interface to
what exists, a cost estimate (ALMs from the blocks measured so far; they are estimates), the test plan in the project's method
(an independent model or a plain reference, mutations <= 10 a block, seeds <= 10 for a block) and what is not known.
Sources are public only; where one is missing the item says so.

| # | Element | Blocks a game? | ALMs (est.) | M10K | Section |
|---|---|---|---|---|---|
| 1 | Sound RAM latency (channels' read-ahead; the DSP part is done) | only with many channels | +100..200 | 0 | 1 |
| 2 | PVR DMA + SH-4 DMAC channel 2 (main RAM -> the tile accelerator) | most games feed the TA this way | 250..350 | 0 | 2 |
| 3 | G2 DMA (main RAM -> sound RAM) and the G2 FIFO status | sound upload | 120..200 | 0 | 3 |
| 4 | GD-ROM / G1 | yes: no disc, no game | 350..500 (+1 M10K) | 1 | 4 |
| 5 | 44.1 -> 48 kHz resampler | no (wrong pitch without it) | 60..120 | 1 | 5 |
| 6 | The APF top level (PLL, bridge, menu, video and audio out) | yes | 250..400 | 4..8 | 6 |
| 7 | Area and timing budget | -- | needs about -1,000 | | 7 |

## 1. Sound RAM latency: done for the DSP, open for the channels

Done 2026-11-13 (docs/mem.md 4): the effects DSP keeps its request in registers and the next step waits for the answer, so the SDRAM-backed sound RAM
passes the whole-block bench on 10 seeds. **Open**: with many channels playing, each waits for its own read (about 10 clocks on the SDRAM) and
a pass of 64 would not fit its sample. The design for it, if a game needs it: start the read of channel c+1 while channel c finishes (the address
of its sample is a function of its own state RAM, a second read port; the one-word buffer tagged with the channel; invalidated by a write to its
address), which hides one channel's time (about 30 clocks). Test: `tb_top` with `LATFIX` up to 20 and `top_sdr`, with the channel count raised to 40
in the bench. Not started: no game has been measured to need it.

## 2. PVR DMA and the SH-4's DMAC channel 2

Games send command lists to the tile accelerator by DMA (KallistiOS `pvr_dma_transfer`, `kernel/arch/dreamcast/hardware/pvr/pvr_dma.c`,
read 2026-11-13): the SH-4 DMAC channel 2 is set up for an **external-request memory-to-device** burst of 32-byte units from the
source (SAR2 = physical main RAM address, DMATCR2 = count, CHCR2), then Holly's PVR DMA registers get the destination, the length and the
start:

| Holly register | Address | KOS name | Use |
|---|---|---|---|
| destination | `0x005F6800` | `PVR_STATE` (offset 0) | the address in the system bus the data goes to: `0x10000000 | offset` = TA polygon FIFO, `0x10800000` = YUV, `0x11000000` = texture memory 64-bit, `0x13000000` = 32-bit; or video memory direct (`0x04000000`/`0x05000000`) |
| length | `0x005F6804` | `PVR_LEN` | bytes (KOS writes `count`) |
| start / busy | `0x005F6808` | `PVR_DST` | write 1 to start; reads non-zero while a DMA is in progress (KOS checks it before starting) |
| LMMODE0/1 | `0x005F6884/88` | | already in `dc_sb` |

The completion is ISTNRM bit 19 (`ASIC_EVT_PVR_DMA` 0x0013); the SH-4 side raises DMTE2 (INTEVT 0x680, level from IPRC) and sets CHCR2.TE.
Not in the sources read: SH-4 DMAC register bits (CHCR: DE, TE, IE, the unit sizes), DMAOR; the SH7750 hardware manual (public)
has them. **Design**: a block `dc_pvrdma` (in `dc_sys`) that owns Holly's three registers and the DMAC channel 2 registers
(moved out of the store-only RAM of `dc_onchip`, a decode on `blk == 4`), with one engine:

1. start when `PVR_DST` = 1 written, `CHCR2.DE` and `DMAOR.DME` set; reads `PVR_LEN` bytes from `SAR2` (main RAM, 32-byte beats of four
   64-bit words) through a `dc_bmux` master (index 2 -> one more: NM = 5), one read request per line;
2. writes each beat to the destination: `dc_top` gets a **second write source** `dma_wr_*` into its write queue (round robin with the CPU
   at line granularity, `ta_last` at the end of every 32 bytes as for a store-queue burst). The destination decode (`dec()`) is the CPU's
   own, so TA / YUV / video memory areas work unchanged. This is the one change inside `dc_top` (the queue entry gains a source bit
   only for the ready routing; the queue itself is as now);
3. at the end: `SAR2 += len`, DMATCR2 = 0, CHCR2.TE = 1, ISTNRM bit 19, DMTE2 if CHCR2.IE (a second interrupt source in `dc_onchip`, level
   IPRC[11:8], INTEVT 0x680).

**Cost**: engine ~150 ALMs + the registers ~60 + the write-queue port ~50 + bmux ~20. **Test plan**: a smoke part that sets up a list of TA
packets in main RAM and sends it by DMA (the render must equal the store-queue version already in `smoke.S`: the checker is the same
frame buffer comparison), a DMA to video memory in both views against the direct writes, the busy bit and the interrupt bits; an
independent C++ model of "n bytes from A to B in 32-byte units"; mutations: unit count, destination increment, bit 19, DE/DME gating,
TE/IE, the round-robin, the last flag.

## 3. G2: DMA to the sound RAM, the FIFO status

Software loads sound programs and samples either by PIO (the CPU writes the sound RAM; today supported at 32-bit accesses through P2, with
the G2 FIFO status polled at `0x005F688C` (`SB_G2_FIFO`: KOS `spu_memload` waits on it; **not** among the registers read so far, the
public sources to fetch are KallistiOS `kernel/arch/dreamcast/hardware/spu.c` and `include/dc/g2bus.h`)) or by the G2 DMA channel 0
(`SB_ADSTAG` 0x005F7800 ... , completion `ASIC_EVT_SPU_DMA` = ISTNRM bit 15). **Design** (to be completed once those two files are read): the
FIFO status is a constant "empty" (our writes are accepted at once, `s_ack`); the DMA engine is the same state machine as section 2 with
the destination `snd_*` via `aica_top`'s main-CPU port (32-bit words, one at a time, 4 clocks each at best) and the G2 interrupt bit.
Cost ~120 ALMs (sharing section 2's engine would save about half: one engine, two register sets).

## 4. GD-ROM and the G1 bus

**Blocked on a source** (docs/periph.md 3): the packet protocol is not in the public documents read. What can be designed now is everything
around the protocol, so that the missing part is a single state machine behind a fixed interface:

```
 CPU --ext--> g1_regs (0x005F7018, 0x005F7080..9C ATA block; 0x005F7404..18 GD-DMA; 0x005F74B8 GDAPRO; 0x005F7490..A4 timing)
                |  PIO data FIFO (16-bit, 2 x 2352 bytes: the drive's buffer)       ISTEXT bit 0 (command), ISTNRM bit 14 (DMA end),
                v  packet: 12 bytes in                                              ISTERR bits 12, 13 (DMA errors)
             gd_cmd  <-- the part that needs the protocol: packet decode, status/error/interrupt-reason, TOC, REQ_STAT...
                |  disc_rd_req(lba, count) / disc_rd_data (2048-byte sectors, or 2352 raw)
                v
             disc source: the SDRAM aux space ring buffer ("disc buffer"), filled by the APF bridge
 GD-DMA engine: ATA data -> main RAM through a dc_bmux master (as section 2, direction to memory), 32-byte aligned, SB_GDAPRO range check
```

* **ATA block and DMA registers**: from KallistiOS `g1ata.c` / `g1ata.h` (read 2026-11-13): addresses, status bits (ERR 0x01, DRQ 0x08, DSC
  0x10, DF 0x20, DRDY 0x40, BSY 0x80), device select (master 0x00, slave 0xB0: only the master exists), the DMA sequence (address 0x5F7404 [32-byte aligned,
  physical], length 0x5F7408, direction 0x5F740C [1 = to memory], enable 0x5F7414, start/status 0x5F7418), GDAPRO unlock `0x8843xxxx`
  with the range in the low bits (`0x8843407F` system memory only). Reading the status register (0x5F709C) acknowledges the drive interrupt.
* **Disc supply**: the Pocket's bridge can read a file on the SD into the core on request (`target_dataslot_read` in the APF command interface,
  `core_bridge_cmd`): the core asks for a byte range of the disc image's data slot and receives writes through the same `bridge_wr` path as the
  loader, into a ring of 64 sectors (128 KiB) in the aux space; `gd_cmd` waits for `disc_ready(lba)`. The disc image format is a decision (a flat
  2048-byte-sector image per track + a small table of contents file in a second data slot is the cheapest: no container parsing in hardware).
  **The first real image** (2026-11-13, the owner's copy of a retail disc, a redump-style cue/bin set, kept outside the repository): three tracks,
  `Track 1` MODE1/2352 = 14,564 raw sectors (34,254,528 bytes; the single-density area, ISO 9660 at sector 16, volume `SONIC_ADV`), `Track 2`
  audio (2,500,176 bytes = 1,063 sectors), `Track 3` MODE1/2352 (1,185,760,800 bytes = 504,150 sectors; the high-density area, which a GD-ROM
  starts at LBA 45000). The first 16 sectors' user data (offset 16 of a raw sector, 2,048 bytes) is IP.BIN: `SEGA SEGAKATANA`, maker `SEGA ENTERPRISES`,
  `GD-ROM1/1`, area `U`, boot file `1ST_READ.BIN`. So the disc source must serve **raw 2352-byte sectors** (the drive's modes return 2048 of user data, 2336, or
  all 2352: KallistiOS's `cdrom_change_datatype`) from a flat file of sector-ordered tracks, with the table of contents built from the cue (track
  start sectors; the high-density track's offset is not in the cue and comes from the GD-ROM layout). A 1.2 GB image is 1.2 GB on the SD, read on demand through the
  bridge; nothing of it fits in the core's memories (the SDRAM's 64 MiB hold the ring only).
  **Built (2026-11-13/14)**: `rtl/soc/dc_discfeed.sv` asks the bridge for each sector with `target_dataslot_read` (data slot 2, `deferload`, file name
  `dc_disc.dcimg` in the platform's common folder) and the data comes back through the loader into the ring; the image is a flat file made by
  `tools/make_disc_image.py` from the cue sheet: a 4 KiB information block (TOCs, type, sessions), then raw sector LBA at 0x1000 + 2352 * LBA (the gap to
  the high-density area at LBA 45000 is zeros). Bench `sim/mem/tb_discfeed.cpp` (`make discfeed`, 8 mutations in `tools/mem_mutations.txt`),
  `tools/test_disc_image.py`. A command for all the sectors of a request (up to 64, split at the ring's wrap; the ring is contiguous, 2352 bytes a slot, like the file), repeated up to three times on an error. (The first version made a command a sector with a stride of 4096: the BIOS restarted the drive's initialisation after the first read, 7 sectors, and gave the disc up: too slow for its timeout.)
  **Not yet run on the board.**
  **Redump dumps as they are (2026-12-06)**: the core's first data slot is now "Game", an instance JSON (`tools/make_disc_json.py <cue>`): it
  names the dump's .bin files (data slots 2-16, one a track, `deferload`) and carries the disc's layout as memory writes (a track table at bridge
  address 0x05000000: the file's first LBA, area, audio or data, INDEX 01, sectors). `dc_discfeed` takes the table from the bridge's writes,
  makes the information block from it (the words `make_disc_image.py` writes, given to the loader as if the bridge had written them) and
  reads each sector from its track's file. JSON in `/Assets/dreamcast/tortuga.Dreamcast/`, the .bin files in `/Assets/dreamcast/common/<game>/`.
  The .dcimg slot is gone (a dump's high-density track is the whole area, 1.19 GB, so a dump takes what the disc's two areas take).
  Latency: an SD read of 64 sectors is in the milliseconds; the console's drive seeks in tens of ms, so software cannot tell.
* **The gap**: with the protocol known, `gd_cmd` is about 300 lines (command decode, 10 byte-count/interrupt-reason sequences, TOC from the table
  file, REQ_STAT/REQ_SES/CD_INFO canned from it); with only the BIOS system calls (KallistiOS) one could instead **replace the BIOS's GD
  syscalls** (high-level emulation), which needs a BIOS replacement: out of scope.

**Cost** without `gd_cmd`: registers 60, PIO FIFO (1 M10K), DMA engine shared with section 2 (+40), ring control 60: about 200 ALMs; `gd_cmd` +150..300.
**Test plan**: register-level directed tests from the sources (status bits, the DMA sequence moves N sectors from a model drive to RAM, the interrupt
bits); the drive model is a C++ class in the testbench, written from the packet documentation once supplied (so it is independent of the RTL); mutations on the
DMA length/alignment/direction and the interrupt bits.

## 5. 44.1 -> 48 kHz

`aud_valid` pulses at 44.1 kHz (a counter in `aica_reg`: 100 MHz / 2267 = 44,111.2 Hz, +0.025 %); the Pocket's I2S wants 48 kHz.
**Design**: linear interpolation with a fractional phase accumulator in the 100 MHz domain: `phase += 44,111.2/48,000` per output sample
(a 24-bit accumulator with the increment 2^24 x 44,111.2 / 48,000, computed once), two registers for the last two input samples, the output
`a + (b - a) * frac` with a 16 x 8-bit multiplier (one DSP block, 2 per side) => ~60 ALMs. Output pulse at 48 kHz from the same accumulator
(48 kHz = 100 MHz / 2083.33: a second accumulator). The I2S serialiser of `sound_i2s.sv` / `audio.sv` (MIRLO64's, MIT) takes the 48 kHz samples.
A better filter (8-tap polyphase, 2 DSP + 1 M10K of coefficients) is a later option: linear interpolation attenuates 20 kHz by ~3 dB and aliases
slightly (inaudible for game audio). **Test plan**: a sine sweep through the RTL against a double-precision reference (spectrum compared), exact
sample count over 10 s, DC and full-scale inputs (no overflow), mutations on the increment, the interpolation weight, the clamp.

## 6. The APF top level

Files of a Pocket core (all but the SoC are the framework's and MIRLO64's, MIT, already in `/home/dcampora/projects/MIRLO64-clean`):

| File | Source | Dreamcast change |
|---|---|---|
| `platform/pocket/*` (`apf_top.v`, bridge peripherals) | Analogue's framework | none |
| `core_bridge_cmd.v`, `data_loader.sv` (-> our `dc_loader`), `sound_i2s.sv`, `audio.sv`, `sync_fifo.sv`, `debug_key.v`, `chip_id` | MIRLO64 (MIT, from openfpga-litex) | `data_loader` replaced by `dc_loader`; data slots: 0 = boot ROM (2 MiB) at `bridge_addr` 0, 1 = flash (128 KiB) at 0x200000, 2 = disc (section 4) |
| `core_top.sv` | new, ~250 lines | the pin list (copied), tie-offs, the PLL, the clock crossings listed below, `dc_pocket`, the audio and video back ends |
| `mf_pllbase` | new `altera_pll` | ref 74.25 MHz; out0 100.000 MHz (the system), out1 50.000 MHz (PSRAMs, **phase-aligned with out0**), out2 100 MHz with a phase shift to find on the board (SDRAM clock, start at -3 ns), out3 27 MHz (video). The fractional PLL gives 100.000 within ppm from 74.25 |
| `core.json`, `data.json`, `interact.json`, `video.json`, `audio.json`, `input.json`, `variants.json`, icon | new | slots above; menu: reset, region, video mode (VGA 640x480 / 480i), controller mapping; `video.json` scaler for 640x480 |

* **Controller**: APF `cont1_key[15:0]` (dpad, A, B, X, Y, L1, R1, L2, R2, L3, R3, select, start) and `cont1_joy`/`cont1_trig`: Dreamcast A <- Pocket B, B <- A, X <- Y, Y <- X (physical layout),
  Start <- Start, triggers: L2/R2 digital 0 or 255 (`cont1_trig` when the controller has analog triggers), sticks 0x80 +- joy. The mapping is a table in the top
  (`pad_*` of `dc_pocket`), synchronised to the 100 MHz clock.
  **Stick and D-pad settings** (`interact.json`, as the Mirlo 64 core's; `rtl/soc/dc_padmap.sv`, bench `sim/pad`): *Stick* (the Dreamcast's analog stick) is the D-pad keys, the left stick, the
  right stick (default) or none; *D-pad* is none, the D-pad keys (default), the left or the right stick (past 64 of 127 from the centre). The Pocket writes them at 0x10000100 / 0x10000104
  (`core_top.sv`). The stick bytes are believed only of a dock pad of type 3 (with analog), or of type 2 unless they are all 0x00 or 0xFF; with a stick chosen, any other pad (the Pocket's own controls,
  which send bytes that do not decode) and a stick inside its dead zone (12) give the D-pad keys as the stick, as Mirlo 64 does.
* **Video**: `vid_ce` is 27/100 of the system clock (3 or 4 clocks apart): the Pocket needs a pixel clock. Two crossings are possible: (a) a 4-entry async FIFO
  from (clk 100, `vid_ce`) to the 27 MHz PLL clock (both clocks derive from the same reference, so the rates match on average and the FIFO never over- or underflows
  once started; on a rare underflow repeat the last pixel), or (b) pulse `video_rgb_clock` from `vid_ce`; (a) is the safe one, (b) needs the board to
  say whether the scaler tolerates it. 480i shows the two fields (`vid_field`, `vid_il`): the Pocket needs "last field" on every field (memory: pocket-interlace).
* **Sound**: section 5. **Save/RTC**: the AICA's RTC is set by the bridge from the Pocket's clock (`rtc_set` once at start); the flash image is written back
  by a bridge read at "save" time (the flash write path exists: `dc_sys` keeps writes) -- the data slot as a save file, using the framework's save hooks.
* **Reset and start**: `slots_done` from `core_bridge_cmd`'s "all slots complete"; `dc_pocket` holds the CPU until the loader is idle.
* **Constraints** (`core_constraints.sdc`): the SDRAM pins' input/output delays and the DDR clock (MIRLO64's, retuned for 100 MHz), the PSRAM pins (as `psram.sv`'s
  header), false paths between `clk_74a`, the 100/50 MHz and the 27 MHz domains. `FAST_OUTPUT_REGISTER` / `FAST_INPUT_REGISTER` on the SDRAM and PSRAM pins (MIRLO64's `.qsf`).

**Test plan**: a Quartus compile of `core_top` (area/timing, the first fit that has the real pins); simulation of the clock-crossing blocks (FIFO of the video, `dc_loader`
exists); on the board: boot ROM load, the SDRAM's phase sweep, the PSRAM calibration result (`cal_ok`), then software. Nothing here can be verified without the board.

## 7. Area and timing budget

Measured (docs/soc.md 6.23): `dc_pocket` 17,190-17,264 ALMs (93 %), 99 % of the LABs, 0 of 4 seeds close (-0.27..-0.46 ns). The practical ceiling is about
18,000 ALMs. The elements above add (estimates): PVR/G2 DMA 370..550, GD-ROM 200..500, AICA read-ahead 100..200, resampler 60..120, APF glue 250..400
= **980..1,770 ALMs** => **18,200..19,000**: over the ceiling by 200..1,000.

Cuts that do not touch performance, in the order of cost-benefit (all except the first two are *new* proposals; none is a modifier-volume or a DSP-effects cut):

| Cut | ALMs | Notes |
|---|---|---|
| `dc_sys` glue: 462 own ALMs is more than its job (an FSM, three 64-bit muxes, the pb mux): make the ext data path a single 32-bit lane + the byte select; the 64-bit mux of `bm_rd_data/pbq/0` goes | 150..250 | no behaviour change |
| `dc_sdram`: 543 ALMs + 1 M10K; the per-bank row compare and the 4 x 13-bit rows are registers (52) + the `row` bypass; the tag pipeline; a smaller write prefetch register (the 64-bit `pf_d` + `q_d` double buffer to one) | 80..150 | write throughput of a burst drops by one clock per beat |
| `dc_onchip`: the register stores in 4 M10K are 291 ALMs mostly for TMU (3 x 32-bit counters + reloads = 192 flops + 3 decrementers); share one decrementer by time-multiplexing the three channels over the prescaler ticks (the fastest tick is every 8 clocks: three updates fit) | 60..100 | no behaviour change for ticks >= 3 clocks apart |
| `dc_maple`: 228 ALMs, 381 registers: the 29-word device-info ROM as a function is logic; as a 32 x 32 ROM it is one MLAB | 40..70 | |
| Autosort layers off (docs/soc.md 6.20) | 282 (+16 M10K) | needs a new fragment-stream path: **not recommended** |
| `dc_loader` FIFO 512 words -> 64 (the memory takes a word in ~5 clocks; the bridge's burst needs a few words of buffering) | 0 ALMs, -3 M10K | |
| Share one DMA engine (sections 2, 3, 4) | already counted | |

Realistically **-400 ALMs (first four)** brings 18,200..19,000 to 17,800..18,600: at the edge. Closure is a separate problem: with the LABs at 99 % the fitter has no
room, and 0 of 4 seeds close today. Real options for timing: (a) a cut of ALMs beyond the list (the owner's call: the vetoed cuts were modifier volumes and the effects DSP);
(b) lowering the system clock for the whole console to 90 MHz (the Fmax at 85 C is 98-101 MHz on all four seeds): everything keeps its relative pace *except* the console's
original rates (the CPU at 200 MHz is already not matched; the AICA and the video use enables), so 90 MHz only changes the performance relative to a real console by 10 %;
(c) deleting nothing and accepting 1-in-4 closure. This is the decision the project needs next; the design above does not depend on it.

## Order of work (proposal)

1. AICA read-ahead (section 1): without it the sound is wrong, and it is verified by an existing bench.
2. The area cuts of section 7 (four, non-functional), then a fit: the budget becomes known before the DMAs go in.
3. PVR DMA + DMAC channel 2 (section 2): needed by the games that use DMA for the TA.
4. G2 DMA and the FIFO status (section 3, after reading `spu.c`/`g2bus.h`), resampler (section 5).
5. `core_top` and the APF files (section 6), a first board run with only the boot ROM loaded: the board validates the memory, the PLL and the video before the disc.
6. GD-ROM (section 4) when its protocol source is settled.

## 7b. The area campaign of 2026-11-13 (the whole Pocket project: `tools/pocket_build.sh`, `pocket/`)

**Where the project stands** (the real project, MIRLO's qsf replaced by `BALANCED`, seed 1; a fit that does not fit still reports
what it would need): `apf_top` 18,940 ALMs (102 %), 20,637 registers, **1,913 LABs against the device's 1,848**. By entity:
`dc_top` (CPU + GPU + AICA) 15,625; the rest of `dc_sys` 2,175 (`dc_g1` 558, `dc_sdram` 490, `dc_onchip` 336, `dc_vmem` 326 +
`psram` 170, `dc_dma` 243, `dc_vram_arb` 241, `dc_maple` 228, `dc_hstore`, `dc_bmux`, glue); `dc_pocket` 290; `core_top` 480
(`core_bridge_cmd` 161, `dc_resamp` 113, the audio FIFO and I2S, the video FIFO); the framework's `apf_top` 230
(`io_pad_controller` 122, ...). **The ceiling for a design that closes timing is about 18,000 ALMs** (the AICA-less build below
closes at 90 %); the console needs **-950 ALMs**, or -700 to merely fit.

**Done**: `dc_dma` one beat at a time and its registers cut to the defined bits (-60); `dc_g1` shares its beat register, keeps the
window as a count, no minutes/seconds/frames form (-10, no measurable change); TMU through one shared decrementer (0: no change,
kept); the row registers of `dc_sdram` by a case (timing), the command register in front of the SDRAM pads (+40 registers, timing).

**Measured, not taken**:

| Experiment (whole project, seed 1) | ALMs | LABs | Verdict |
|---|---|---|---|
| baseline | 18,940 | 1,913 | does not fit |
| `AUTO_SHIFT_REGISTER_RECOGNITION ALWAYS` + `ALLOW_ANY_SHIFT_REGISTER_SIZE_FOR_RECOGNITION` | 19,022 (+82) | 1,924 | worse |
| `OPTIMIZATION_TECHNIQUE AREA` (whole design: the per-instance setting is ignored) | **18,611 (-329)** | 1,884 | **still does not fit, and costs timing**: the AICA-less build goes from "closes on about one seed in four" (worst slack -0.2..-0.65 ns, one clean seed) to -0.57..-1.0 ns on four of four |
| both | 18,660 | 1,887 | worse than AREA alone |

**The remaining candidates, with their cost** (none is taken yet):

| Cut | ALMs | Cost |
|---|---|---|
| Translucent autosort layers (`ISP_AUTOSORT = 0`, **and the punch-through layers with them**: the candidate buffers serve both) | -282 and -16 M10K measured, more in the sequencer | translucency and punch-through must be redone as one pass a triangle in the list's order (no depth peeling): a walker, ISP and sequencer change with new reference models; sorted-by-depth translucency is lost |
| TSP: palette and YUV bilinear at half rate, fog table only, offset colour flat | -300..-500 (estimate) | slower than the original on those textures; visible loss |
| Peripherals rewritten smaller (`dc_g1`, `dc_onchip`'s TMU in a RAM, `dc_maple`'s device-info ROM, `dc_resamp`) | -300 (estimate) | work, no visible loss; each one re-verified |
| AICA out (the debug build `AICA_NULL`: `rtl/aica/aica_null.sv`) | -2,300 | no sound; fits and closes (90 %) |

**Debug builds** (`tools/pocket_build.sh` env): `AICA_NULL=1` the console without the sound block (sound RAM as plain memory, registers read 0);
`DBG_OVERLAY=1` the CPU's observation outputs on, a raster of its own until the PVR's video is 27 MHz (after reset the PVR runs at
13.5 MHz and the Pocket's scaler leaves its old picture), and squares over the picture: the PC and the interrupt status (taken once a
frame) and the count of instructions retired (`rtl/soc/dc_overlay.sv`, bench `make overlay`). `BRINGUP=<bios>` builds `dc_bringup`
instead (the board's first test, docs/apf.md).
