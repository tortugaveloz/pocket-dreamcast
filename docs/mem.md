# Memory controllers (`rtl/mem`, `rtl/soc/dc_sys.sv`)

The Pocket has three memories the console can use: a 64 MiB SDR SDRAM (16 bits, AS4C32M16), two 16 MiB cellular PSRAMs
(16 bits each, address and data multiplexed, 2 dies each) and a 256 KiB SRAM. The console wants 16 MiB of main RAM (64 bits
wide), 8 MiB of video memory (two 32-bit banks) and 2 MiB of sound RAM (16 bits), and the images of the boot ROM and flash.

| Console memory | Pocket memory | Block | Clock |
|---|---|---|---|
| main RAM 16 MiB | SDRAM, banks 0 and 1 | `dc_sdram` lane M | 100 MHz |
| sound RAM 2 MiB | SDRAM, bank 3 | `dc_sdram` lane S | 100 MHz |
| boot ROM 2 MiB, flash 128 KiB, the disc buffer | SDRAM, bank 2 (the "aux" space) | `dc_sdram` lane M | 100 MHz |
| video memory 8 MiB | the two PSRAMs as one memory of 32-bit words | `dc_vmem` (+ `psram.sv`) | 50 MHz, `clk / 2` |

Nothing here is faster than the console's own: the Pocket's memories are narrower. A 64-bit SDRAM at 100 MHz moves 800 MB/s;
the 16-bit one moves 200 MB/s at best (one word a clock), shared by main RAM, sound RAM and the images. The video memory's
chips give at best 200 MB/s (a 32-bit word per 50 MHz clock). So **memory bandwidth, not logic, is what the Pocket takes away**;
the controllers are built to lose as little of it as possible (open rows, no wasted clocks between words).

## 1. `dc_sdram`: the SDRAM at 100 MHz

CL 3, burst length 1, one command and one 16-bit word a clock, no phase-shifted capture clock in the controller (the pads'
registers are in the controller; the SDRAM's own clock and the input capture are the pins' wrapper, section 5).

Two lanes share the command bus, and **each has its own banks**, so that neither closes the other's rows:

* **S, the sound RAM**: aica_top's port (16-bit words, `req` held until `ack`), bank 3, row = address[19:10]. It is served
  first at every choice. Its row opening (PRECHARGE, ACTIVATE) goes out between the words of a stream of lane M, which loses
  one slot for each command; the effects DSP needs an answer in 12 clocks (docs/aica.md 5.5, 8.3).
* **M, everything else**, in 64-bit beats with `sh4_top`'s channel protocol, two clients: **A** the CPU's main RAM and **B**
  the rest (`dc_bmux`: the CPU's reads of the boot ROM, the DMA engines, the loader). A beat is four words, a burst four beats
  (a 32-byte line in one row). B says which space it addresses (`b_*_main`): main RAM (as A) or the aux space.
  Main RAM, byte A: bank {0, A[11]}, row A[23:12], column A[10:1]; aux: bank 2, row A[23:11] (16 MiB).

The command order of a lane is the order of the requests; the lanes never touch the same bank. Rows stay open until another row
of the bank is wanted or a refresh needs the banks closed (every 700 clocks, 7.0 us; the chip wants 7.8 us).

Timing (AS4C32M16SB-7, clocks of 10 ns): tRCD 2, tRP 2, tRAS 5, tRRD 2, tRFC 7, tWR 3 from the WRITE, a WRITE 4 clocks after
a READ (the data bus), mode register 0x030, 200 us of wait. A read's word is on the pads' input 4 clocks after the command is
decided and registered in the 5th (`RL`).

### Verification (`sim/mem/tb_sdram.cpp`, `sim/mem/sdram_chip.h`)

A model of the chip checks, every clock, tRCD, tRP, tRAS, tRC, tRRD, tWR, tRFC, tMRD, a command to a closed bank, REF with a bank
open, PRECHARGE cutting a read short, DQ contention, the refresh interval (800 clocks) and the mode register. Three clients at
random (the sound RAM, the CPU's main RAM, B with main RAM and aux) with the data compared with an array; a client that waits
more than 3,000 clocks is an error. 6 seeds of 200,000 clocks: 0 errors. `tools/mem_mutate.sh`: 10 mutations of the
controller (`tools/mem_mutations.txt`), 10 caught. The sound RAM's latency in that bench (random rows, so almost every access
opens a row): average 9.4 clocks, worst 41 (a refresh behind a burst of the other lane); with the row open it is 6.

## 2. `dc_vmem`: video memory in the PSRAMs

`psram.sv` is MIRLO64's controller (the same two chips, calibrated at reset for the board's latencies; synchronous bursts at the
chips' clock, a word per clock; docs of that file are its header). The chips' clock is 50 MHz here: a PLL output of half the
system clock with the edges together. In front of it:

* **The two views.** The 32-bit view is the memory's own order: byte A of it is word A[22:2] (the read-out of the picture and the
  write-back of the render are in this view, so they are runs of contiguous words: a line of 8 words is one job of 8, the read-out's long
  read 64 words). The 64-bit view's byte offset B is the 32-bit view's byte {B[2], B[22:3], B[1:0]}: its word j (B[22:2]) is the memory's
  word {j[0], j[20:1]}, so **the two words of a beat are 2^20 words apart** (the two banks of the console), and a line of eight words is two
  runs of four, 2^20 apart. A job is one burst of the chips: 8 words (a line of the 32-bit view), 2 (a beat of it), 4 (half a line of the
  64-bit view: two jobs, the low words of its four beats and then the high words) or 1 (half a beat of it: two jobs). (Until 2026-11-29
  the 64-bit view was the memory's own order and the 32-bit view the permuted one: a line of it was a span of 16 words with every other
  word dropped, the long read 128 words; the read-out and the write-back are the traffic that matters, textures and the TA's records
  are in the 64-bit view.)
* **Crossing clocks.** The job is a level held until its answer (clk -> clkp -> clk, one PLL's clocks with the edges together:
  paths of 10 ns); the words wait in two 16-word RAMs (`wram` written by the system side, read by the chips' side as the controller
  pulls them; `rram` the other way).
* **Writes** are posted: a beat is accepted into `wram` (two clocks), a burst's beats are collected and the job goes at its last
  beat. The next access waits for the job.

Assumptions: a write burst is the four beats of one 32-byte line (the beat's place is address bits 4:3); a burst read starts at the
line's beginning (as `sh4_top`'s line fills and `gpu_top`'s requests do). The calibration overwrites words 0x0E-0x15 at power up
(video memory has no contents to keep). If the chips cannot be calibrated they stay asynchronous and the B port is not usable: the
bench demands `cal_ok`.

### Verification (`sim/mem/tb_vmem.sv`, `make vmem`)

The controller and the pads against two behavioural chips with the datasheet's times (`sim/mem/cram_model.sv`: tCW, tAW, tWP, tCBPH,
latencies, bursts over a row), real time, clk 100 MHz and clkp 50 MHz. Reads and writes of both views, single beats and bursts,
byte enables, random over a few lines so that one view reads what the other wrote; the reference is written from the
console's two views, not from the RTL. 0 errors; 10 mutations (`vmem_*` in `tools/mem_mutations.txt`), 10 caught.
Cost (clocks of 100 MHz, `make vmem`): the read-out's long read (32 beats of the 32-bit view) 152 (it was 280 with the other word order); a burst
of four beats of the 32-bit view 54 (70), of the 64-bit view 70 (50); a single beat of the 32-bit view 30 (50), of the 64-bit view 49 (29); a write
is accepted in about 18 and the job goes behind it. **This is slower than the console's video memory by far** (the console answers in a few
clocks); the GPU's texel cache hides some of it.

## 3. `dc_bmux` and `dc_sys`

`dc_sys` is the console around `dc_top`: the SDRAM controller, the ext routing and the peripheral bus (docs/periph.md).
`dc_top` is unchanged but for one port, `ext_rd_a2` (bit 2 of a single read's address).

* ext reads/writes by address: `0x00000000-0x001FFFFF` boot ROM -> aux space at 0 (read only); `0x00200000-0x0021FFFF` flash -> aux
  space at 0x200000 (the image is RAM: writes are kept, not saved); `0x005F6C00-0x005F6CFF` Maple; anything else reads zeros and
  drops writes.
* The **loader** (`ld_*`) writes beats into the aux space or the main RAM (the APF bridge's side); the CPU is held in reset until
  `run` and the SDRAM is up.
* `dc_bmux` joins N masters on client B: reads one at a time (the master is held until the last beat), writes beat by beat,
  the lowest index first (0 the CPU's ext, 1 Maple, 2 the disc, 3 the loader).

### Verification

`tools/sys_smoke.sh` = `tests/soc/smoke.S` on `dc_sys` (`make sys` in `sim/soc`, `-DSYS`): the whole program of the smoke test
(CPU, GPU render checked against the C++ models, sound block, now through the controller and the chip model, with the
boot ROM stub and every image loaded through the loader port) plus parts F (ROM read uncached and through the cache, flash
written and read back) and G (Maple). Seeds 1-8 pass. `SYS=1 tools/soc_mutate.sh`: 10 mutations of the glue (`tools/sys_mutations.txt`),
10 caught; the 10 of Maple are in section 2 of docs/periph.md.

### The loader (`dc_loader`) and the Pocket wrapper (`dc_pocket`)

`dc_loader` takes the APF bridge's 32-bit writes at `clk_74a` (a data slot's contents), crosses to the system clock through a
512-word dual-clock FIFO (`afifo.sv`, MIRLO64's) and gives `dc_sys` one beat a word, with the byte enables of its half.
The window: `bridge_addr[31:25] = 0`; bit 24 = 0 the aux space (boot ROM image at 0, flash image at 0x200000), bit 24 = 1 the main
RAM; bits 23:2 the word. `sim/mem/tb_loader.cpp` (`make loader`): random writes at 74.25 MHz into a sink at 100 MHz with random
ready, the two arrays compared (and writes to other windows ignored); 6 mutations, 6 caught.

`dc_pocket` is `dc_sys` + `dc_vmem` + `dc_loader` + the SDRAM's pins (tri-state, the clock out of a DDR register) + the PSRAMs' wake
counter (150 us); the clocks (clk 100 MHz, clkp = clk / 2 with the edges together, clk_dram = clk with the SDRAM's phase,
clk_74a) are its inputs: they come from the APF stage's PLL, which is not in this repository. `quartus/pocket.sdc`,
`POCKET=1 NO_PARTS=1 tools/soc_fits.sh "1 2 3 4"` fits it.

## 4. The sound RAM on the SDRAM and the AICA

`sim/aica/tb_top.cpp` is the sound block's own bench (docs/aica.md 8.4: every sample's outputs against the three C++ models). Its sound RAM
is a mock that answers after a wait; experiments were added: `LATFIX=n` (every access answered after n clocks), `LATDSP` / `LATCH` / `LATCPU`
(other waits for the DSP, the channels and the CPUs' bus), `LATMIX=n` (n or n+4 at random), and `make top_sdr` (`-DSDR`: the block with its sound RAM
behind `dc_sdram` lane S and the chip model, `sim/aica/aica_sdr.sv`). Each answer is also checked against a plain memory.

**First result (before the change below):** equal up to a fixed answer time of 7 clocks, different from 8; the SDRAM answers in 6 on a row hit
and 10 or more on a miss, and with the DSP's 129 steps and the channels sharing the port nearly every access misses: **all 6 seeds of `top_sdr` differed**
(the memory's words were right; the time was wrong). Experiments that separated the requesters showed that the channels tolerate 20 clocks per access
(15 channels) and the CPUs' bus 8, and that **the effects DSP was the limit**: it held each step until its memory answer (11 clocks after the request),
so a latency over 11 made every step wait (up to 640 clocks of waiting a sample against 160 spare).

**The change** (`rtl/aica/aica_dsp.sv`, 2026-11-13): the request goes into registers of its own (`rq_*`) at phase 4 and the step goes on; the
next step waits at phase 4 for the answer of the one before (`hold`), and the word read moves on there (`mv <= m0_now`). So a read may take **15 clocks**
from its request to its answer without costing a clock (it was 11), and a write too (its address and data no longer change under the request). The
sound block's models are unchanged. Costs: 20 + 16 + 2 flip-flops, one more clock from phase to request.

**Result:** `run_dsp.sh 1 10` equal with answers up to 22 clocks (the bench's list is now 0, 1, 4, 11, 15, 22); `run_top.sh 1 10` equal; **`top_sdr` seeds 1-10 equal**;
`tb_top` with every access at 8 clocks equal for seeds 1, 2, 4, 5, at 10 for three of four, from 12 not (the channels' passes then
run past the sample); 135 of 135 mutations of the DSP caught (17 re-written for the new structure, 4 added, 1 changed because it had become equivalent),
20 of 20 of the whole block.

**What is left on the channel side:** a pass takes longer with the SDRAM (11 channels done by clock 756 against 465 for 16 with a 2-clock memory), because
each channel waits for its read; with 64 channels playing, a pass would not fit its sample (about 64 x (30 + 10)). Games rarely use all 64 with the filter
on; the engine then runs late (the next pass starts at once, none is lost, docs/aica.md 3.6). A read started early in the channel's turn (docs/remaining.md 1)
remains the way to make that case right.

## 5. Not verified / open

* No timing closure of the pads: the SDRAM clock's phase and the input capture (`RL`) are the pins' wrapper's, to be tuned on the
  board; nothing of the memory has been on hardware.
* The sound RAM at 64 playing channels: section 4 (the late passes).
* GPU speed with the real video memory (above).
* The chips' power-up wait (`wake`) comes from a counter in the top level (APF stage).
