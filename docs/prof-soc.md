# The SoC / GPU / memory side of Jet Set Radio's picture rate (branch `prof-soc`, 2026-12-09)

Phase 2 of the campaign of docs/profile-jsr.md, the part of it that is not the SH-4: the PVR DMA -> TA path (G1), the TA's waits (G2), the list-end
interrupt (G3), the CPU's line fills in the SDRAM (G5). Everything is **measured** in the RTL simulation of the whole console (`tools/jsr_bench.sh`, the
five Flycast snapshots of the title flyover, 50 M clocks each, 16-17 pictures, the Pocket's release configuration and `NO_AUDIO=1`; the sound is not
part of the campaign) or says so. The CPU agent's changes are not in this tree.

## 0. The answers

| step | pictures / s | CPU build + lists (the continuous figure) | what it costs |
|---|---|---|---|
| tree `prof`, `NO_AUDIO=1` (the starting point) | **9.50** | 95.1 ms | |
| G1: the PVR DMA through an 8-beat ring (reads overlapped with the writes to the TA) | 10.31 | 89.4 ms | +67 ALUTs, 142 registers, 1 block RAM |
| G1: dc_bmux takes a second DMA read while the first one's data is on its way | **10.61** | 88.0 ms | +3 ALUTs |
| dc_vmem: one clkp state less, a single beat's job asked for at its accept | 10.61 | 87.9 ms (the renders 2-4 % shorter) | 0 |
| G5: stream buffers in dc_sdram (`SDR_SB`, off by default) | 10.73 (before the abort rule) | 86.5 ms | +178 ALUTs, 137 registers, 1 block RAM |
| `TA_DIV4` (the TA's divider two bits a clock) | 10.61 | 87.6 ms | +122 ALUTs |
| TA binning as an engine of its own (`TA_BINOVL`) with the record starting early (`TA_EMDLY`), tried, dropped | 10.61 | 87.5 ms | |

* **The tail of the lists is the video memory's write rate, not the TA's arithmetic and not the DMA** (section 3). After G1 the modifier-volume lists (the TA drops
  them) go at the SDRAM's rate, 18 clocks a 32-byte unit; the opaque list is 82 clocks a unit and the TA writes for 91 % of it: a triangle is one 128-byte
  record (93 clocks a job, the chips' floor 78) and two or three list words (20 clocks each, the floor 18). What is left in the tail is about 13 % of it.
* **The CPU's line fills are 30 clocks of which 26 are the SDRAM's structure** (section 4): hand-over 1, load 1, 16 READ commands (BL 1, a 16-bit bus), the
  command-to-data pipeline 8. What arbitration, row changes, the sound lane, refresh and the timers add is 4.8 clocks a fill (16 %). A stream buffer that
  reads the next line while the memory is idle answers 30-35 % of the fills in 4 clocks.
* G3 (the list-end interrupt earlier) is worth 7 K clocks and is not done (section 5).

## 1. G1: the PVR DMA -> TA path

`dc_dma` read main RAM one 64-bit beat at a time (16 clocks a beat), the TA's input starved at 0.5 byte a clock. The experiment `DMA_BURST` of the profile (a
32-byte unit as one burst, then its four writes) gave -0.44 M clocks. It is replaced here by a design that overlaps the two halves:

* the PVR DMA asks for 32-byte units as bursts of four beats into an **8-beat ring** (`gpu_sdpram`, a block RAM; the beats of the next unit are asked for while the
  beats of this one go out); the writer takes a beat every second clock through an output register (as the TA's own input FIFO does); `res` counts the beats asked
  for, in the ring or at the port, so a unit is asked for only when four are free. The G2 DMA is unchanged (single beats).
* `dc_bmux`: the DMA engines (master 4) may have a second read taken while the first one's data is still on its way back (the data returns in order and to the
  same master), so a unit is 16 clocks of memory and not 16 plus its latency (`ocnt`, the reads in flight).

Per list of snapshot 9's second picture (clocks a 32-byte unit): modifier-volume lists 82 (one beat at a time) -> 35 (`DMA_BURST`) -> 26 (ring) -> **18** (ring and
two reads); the opaque list is the TA's, 82, in all of them. Checked: the TA receives the identical stream (142,692 beats compared of snapshot 9, first picture
and part of the second), the video memory after the first picture is identical byte for byte (`+dump`), `sim/soc` `make sys` smoke seeds 1-8 pass, G2 DMA
(smoke part J) unchanged.

## 2. dc_vmem

Back-to-back jobs on the video memory (`tb_vmem`, new `LAT` lines; clocks of 100 MHz): a single 32-bit beat 22 -> 20, a long write (the TA's triangle record) 95 -> 93,
a 4-beat read 42 -> 40. The merged clkp state and the earlier job request are all the chips' side allows without a second job in flight (section 3).

## 3. G2: what the TA waits for

The profile said the TA waits for video-memory writes (TWAIT 0.39 M, PWAIT 0.26 M, EWAIT 0.10 M clocks a picture). Those state names are the micro-program's own
(waiting for the operations it issued to finish), and **the real limit is the write path**: in the window of the opaque list (snapshot 9, picture 2: 11,204 units,
0.92 M clocks) the TA's write requests wait for the video memory 75 % of the time (`vm_wr_req` without `vm_wr_ready`: 691 K clocks in the first 10 M), and the jobs add up
to the whole window: 6.2 K records x 93 + 15.5 K list words x 20 = 0.89 M clocks.

Tried, and what it showed (all with the TA bench `sim/gpu` `make ta tan`, 600 runs of 8 frames, random ready / valid, **bit exact against ta_model.h**, and the system):

| change | TA alone | whole console |
|---|---|---|
| `TA_DIV4` (existing macro, the divider two bits a clock: the triangle's program 65 -> 52 slots) | -4 % | -0.04 M (CPU's TA back-pressure 409 K -> 376 K), +122 ALUTs: **not taken** |
| `TA_BINOVL`: the tiles' lists are entered by an engine of its own while the next vertex's programs and triangle run (the box copied for it, the clip / list start / list end / next record wait for it) | BIN 159 K -> 0 clocks a picture | the record's start now waits for the engine's writes: EMIT 58 K -> 148 K; **net 0.1 ms: dropped** |
| `TA_EMDLY=n`: the record's program starts n clocks after the triangle's, not when everything has been written (n = 0 passes the bench; an assertion that no record operand is read while its write is on its way never fires) | -8 clocks a triangle | nothing once the video memory is the limit: **dropped** |

What would pay is a second job in flight in `dc_vmem` (a second `wram` bank and a job queue on the chips' side, so that the chips' command of job k + 1 is out when job k's last
word has gone: the handshake of 10-15 clocks between two jobs goes), estimated -15 clocks on the record and -8 on each list word: -0.2 M clocks on the opaque list and
-0.07 M of the CPU's back-pressure. Not done (a clock-crossing rework of the module the whole picture goes through).

## 4. G5: the CPU's line fills

`tb_snap +fillacct=1` (snapshot 9, 24 M clocks, 128,479 burst reads of the main RAM, I and D; where each clock of a fill, from the cache's request to the last beat, goes):

| | clocks a fill |
|---|---|
| request -> accepted by dc_top | 0.98 |
| accepted -> first beat (the cache is released then, `DCACHE_EF`) | 17.0 |
| accepted -> last beat | **29.8** |
| dc_top hand-over | 1.00 |
| dc_sdram not free (the expander busy with a write beat / another operation) | 1.30 |
| the operation loaded | 1.00 |
| READ commands (BL 1: one word, one command) | 16.05 |
| the sound lane has the command bus (the ARM7 polling its RAM) | 0.95 |
| PRECHARGE / ACTIVATE of the lane (row open 43 %, another row 47 %, closed 10 %) | 1.08 |
| refresh | 0.10 |
| timer wait (tRP, tRCD, tRAS, the write -> read turn) | 1.39 |
| command to data (RL, the pads' registers) | 7.90 |

The structure (hand-over + load + 16 words + RL) is 26 clocks; **everything an arbiter can win is 4.8 clocks (16 %), 0.25 M clocks a picture at most**, and the first beat
(what the CPU waits for) has about half of it. The memory is idle most of the time (READ commands are 8.6 % of the clocks), so the lever is not the controller's policy but
what is fetched: the next line of a fill is the next fill 53 % of the time for instruction fills and 30 % for data fills (43 % for one of the last four).

**Stream buffers (`SDR_SB`, in `dc_sdram`, a port `a_rd_kind` from dc_top).** After a fill of line L (or a hit) the controller reads L + 1 into a buffer of its kind (instruction / data;
4 beats each in a block RAM) when the memory is idle; a fill of that line is answered from the buffer in 4 clocks. A write to the line empties it (the CPU's and the DMA engines'
writes are seen where they enter), a demand for the line on its way waits for it, any other request cuts a prefetch short. `sim/mem` `tb_sdram` (random clients, runs of
consecutive lines, writes into them): 8 seeds of 300 K clocks, 0 errors; `make sys` smoke seeds 1-8 pass; snapshot 9: video memory identical, TA stream identical.
Measured on snapshot 9 (24 M clocks): 42-48 K hits of 135 K fills; a fill takes 24.6 + 3.0 waiting clocks against 29.8 + 1.0; instruction fills 30 -> 23.5 clocks outstanding, data fills 31 -> 25.7;
the CPU's data-miss stall 964 K -> 869 K clocks a picture, front end 360 K -> 324 K.

## 5. G3 and G4

* G3: after the last DMA of a picture the last list end follows 7 K clocks later (the sweep that writes an end marker in every tile's list); the game starts the next DMA 750 clocks after
  the last one ended, not after the list end. Raising the interrupt before the sweep would only move 7 K clocks and let a game start its render with the lists unfinished: not done.
* G4 (ISP at two pixels a clock): not touched (the render is hidden behind the build).

## 6. Not done, and the options

* A second job in flight in `dc_vmem` (section 3): -0.2 M clocks on the opaque list, -0.07 M of the CPU's back-pressure.
* The modifier-volume lists (17.4 K units, 0.31 M clocks a picture at the SDRAM's rate) are read by the DMA and dropped by the TA (`GPU_NOMODVOL`): a DMA that read only the
  first and the last unit of a list the TA is dropping would save most of it. It changes the TA's input (a user-clip parameter inside such a list would be missed), so it is a decision
  for the owner, not made here.
* More buffers for `SDR_SB` (4 streams: 44 % instead of 35 % of the fills): about -0.05 M clocks more.

## 7. Verification and the fits

(filled in below)
