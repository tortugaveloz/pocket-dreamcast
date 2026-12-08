# The Analogue Pocket (APF) stage: what is there and what is not

**Not built: the core's top level** (`core_top.sv`, the PLL, the bridge's command block, the interaction menu, the I2S audio,
the video clocking, `core.json` and the other files of a Pocket core's package). `rtl/soc/dc_pocket.sv` is the console as it
meets the board's chips, and it is what a `core_top` would instantiate. This page is the contract between the two.

## What `dc_pocket` needs from the top level

| Input | What | Notes |
|---|---|---|
| `clk` | 100 MHz, the console's one clock | PLL from `clk_74a` (74.25 MHz): the ratio 400/297 is not an integer; the fractional PLL has to be checked |
| `clkp` | `clk / 2`, rising edges together with `clk` | the PSRAMs' controller; `psram.sv` is calibrated at reset for the board's latencies |
| `clk_dram` | `clk` with the SDRAM's phase | MIRLO64's SDRAM clock was `sys2x` shifted a quarter; for 100 MHz the phase has to be found on the board, and the input capture (`RL` in `dc_sdram`, the pins' fast input register assignments) with it |
| `clk_74a`, `bridge_wr/addr/wr_data` | the bridge's writes | `dc_loader`: window `bridge_addr[31:25] = 0`; slot 0 -> address 0 (boot ROM image, 2 MiB), a second slot at 0x200000 (flash image) |
| `bridge_rd`, `bridge_rd_data` | the bridge's reads | `dc_loader`, the same window: the word at each `bridge_rd`'s address is read, `bridge_rd_data` is the last word read (the memory card's image at 0x220000 and the flash image at 0x200000, read back on quit; docs/vmu.md) |
| `slots_done` | every data slot is loaded | the bridge's "all slots complete" (clk_74a); the CPU is held until then and until the loader is idle |
| `rst_n`, `man_rst_n` | resets | `rst_n` also resets the controllers |
| `pad_*` | the controller on port A | buttons in the console's order (1 = pressed: C B A Start Up Down Left Right Z Y X D and the second d-pad), triggers, sticks 0x80 centred. APF's `cont1_key` bits (A B X Y L1 R1 L2 R2 L3 R3 Select Start d-pad) and the sticks map to them in the top level |
| `rtc_set`, `rtc_val`, `cd_l/r` | the clock, CD audio | the Pocket has a real-time clock via the bridge; tie to 0 otherwise. `cd_l/r` stay tied to 0: with the macro `CDDA` the disc's audio tracks are played by the drive itself (`dc_g1`, `aica_cdmix`; docs/cdda.md), not through these pins |

| Output | What | Notes |
|---|---|---|
| `vid_ce`, `vid_hs/vs/de`, `vid_rgb`, `vid_field`, `vid_il` | 640x480 (VGA timings), the pixel enable is 27/100 of `clk` (3 or 4 clocks apart) | The Pocket wants a pixel clock: either a PLL clock at the pixel rate with a small line FIFO from this domain, or `video_rgb_clock` pulsed from `vid_ce`. Which the Pocket's scaler accepts is **not known**; to be tried on the board (`video.json` scaler modes) |
| `aud_valid`, `aud_l/r` | 44.1 kHz, 16 bits | the Pocket's I2S is 48 kHz: a **44.1 -> 48 kHz resampler is not built** |

## Verified so far (simulation only, no board)

* `dc_sdram`, `dc_vmem`, `dc_loader`, `dc_bmux`, `dc_sys`, `dc_maple`, `dc_onchip`: docs/mem.md, docs/periph.md.
* `dc_pocket` lints and fits (docs/soc.md 6.22).
* Nothing has run on the Pocket. The SDRAM's clock phase and capture, the PSRAM calibration at 50 MHz, the PLL's ratio, the
  video clocking and the bridge are all untested. (The MIRLO64 core's own board experience covers the PSRAM controller and the
  SDRAM pins at other clocks.)
