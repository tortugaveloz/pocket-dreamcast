# The SoC / GPU / memory side of Jet Set Radio's picture rate (branch `prof-soc`, 2026-12-09)

Phase 2 of the campaign of docs/profile-jsr.md, the part of it that is not the SH-4: the PVR DMA -> TA path (G1), the TA's waits (G2), the list-end
interrupt (G3), the CPU's line fills in the SDRAM (G5). Everything is **measured** in the RTL simulation of the whole console (`tools/jsr_bench.sh`, the
five Flycast snapshots of the title flyover, 50 M clocks each, 16-17 pictures, the Pocket's release configuration with `NO_AUDIO=1`: the sound is not part of the
campaign) or says it is not. The CPU agent's changes are not in this tree. "Build + lists" is the figure `jsr_report.py` calls the CPU build phase (LISTINIT to the last
list end: the continuous one to compare, the picture rate is quantised in V-blanks).

## 0. The answers

| step | pictures / s | build + lists | area (synthesis, NO_AUDIO) |
|---|---|---|---|
| tree `prof`, `NO_AUDIO=1` (the starting point) | **9.50** | 95.1 ms | |
| G1: the PVR DMA through an 8-beat ring (reads overlapped with the writes to the TA) | 10.31 | 89.4 ms | +67 ALUTs, +142 registers, 1 block RAM |
| G1: dc_bmux takes a second DMA read while the first one's data is on its way | 10.61 | 88.0 ms | +3 ALUTs |
| dc_vmem: one clkp state less, a single beat's job asked for at its accept | 10.61 | 87.9 ms (the renders 2-4 % shorter) | 0 |
| G5: stream buffers in dc_sdram (`SDR_SB`) | **10.84** | **86.1 ms** | +178 ALUTs, +137 registers, 1 block RAM |

Together **9.50 -> 10.84 pictures a second (+14 %), -9.0 ms (-0.9 M clocks) of CPU build + lists** (per snapshot, V-blanks of the pictures: 5: 7 6 6 -> 6 6 6; 7: 6 5 5 6 -> 5 5 5 5;
9: 7 7 7 -> 6 6 6; 11: 7 7 7 -> 6 6 6; 13: 6 6 6 -> 5 5 5 5). The pictures at 6 V-blanks (snapshots 5, 9, 11) are 0.65, 1.0 and 1.1 M clocks of CPU + lists from the step to 5 (12 a second); snapshots 7 and 13 are at 5 already. What the CPU
agent takes off adds to this tree's.

* **What the tail of the lists is made of** (section 3): the modifier-volume lists (which the TA drops) now go at the SDRAM's rate, 18 clocks a 32-byte unit; the opaque list is 82
  clocks a unit and **the video memory's write rate is the limit** (a triangle is one 128-byte record, 93 clocks a job where the chips' floor is 78, and two or three list words, 20 clocks a job
  against a floor of 18). That is also why the CPU waits 0.56 M clocks a picture for the TA's input (6 % of the picture, it was 0.13 M before the DMA got faster and the CPU too).
* **The CPU's line fills are 30 clocks of which 26 are the structure of the SDRAM** (section 4): hand-over 1, load 1, 16 READ commands (burst length 1 on a 16-bit bus), the
  command-to-data pipeline 8. What arbitration, row changes, the sound lane, refresh and the timers add is 4.8 clocks a fill (16 %). The stream buffers (35 % of the fills answered in 4 clocks)
  take a fill from 30.2 / 30.9 clocks (instruction / data) to 25.4 / 25.0.
* G3 (the list-end interrupt earlier) is worth 7 K clocks and is not done; G4 not touched (section 5).
* **Kit** `~/pocket-bitstreams/dreamcast-profsoc-sb-s921`: everything above with `SDR_SB=1`, `NO_AUDIO=1` and the release recipe (tools/nightly.env), seed 921, worst slack **+0.070 ns**
  (16 analyses), 17,953 ALMs (97 %), 1,653,815 block memory bits, 58 DSP. No sound. Not on the Pocket.

## 1. G1: the PVR DMA -> TA path

`dc_dma` read main RAM one 64-bit beat at a time (16 clocks a beat), the TA's input starved at 0.5 byte a clock. The experiment `DMA_BURST` of the profile (a 32-byte unit as one burst, then
its four writes) gave -0.44 M clocks. It is replaced by a design that overlaps the two halves:

* the PVR DMA asks for 32-byte units as bursts of four beats into an **8-beat ring** (`gpu_sdpram`, a block RAM; the beats of the next unit are asked for while the beats of this one go
  out); the writer takes a beat every second clock through an output register (as the TA's own input FIFO does); `res` counts the beats asked for, in the ring or at the port, so a unit is
  asked for only when four are free. The G2 DMA is unchanged (single beats, its own states).
* `dc_bmux`: the DMA engines (master 4) may have a second read taken while the first one's data is still on its way back (the data returns in order and to the same master): a unit is 16
  clocks of the memory and not 16 plus its latency (`ocnt`, the reads in flight).

Per list (snapshot 9, second picture; clocks a 32-byte unit): modifier-volume lists 82 (one beat at a time) -> 35 (`DMA_BURST`) -> 26 (ring) -> **18** (ring and two reads); the opaque list is the
TA's, 82, in all of them. Checked: the TA receives the identical stream (142,692 beats compared of snapshot 9, the whole first picture and part of the second), the video memory after the first
picture is identical byte for byte (`+dump`, 8 MB), `sim/soc` `make sys` smoke seeds 1-8 pass (its part J is both DMAs), the BIOS counters of section 6.

## 2. dc_vmem

Back-to-back jobs on the video memory (`tb_vmem`, new `LAT` lines; clocks of 100 MHz): a single 32-bit beat 22 -> 20, a long write (the TA's triangle record) 95 -> 93, a 4-beat read 42 -> 40.
The merged clkp state and the earlier job request are all the chips' side allows without a second job in flight (section 3).

## 3. G2: what the TA waits for

The profile said the TA waits for video-memory writes (TWAIT 0.39 M, PWAIT 0.26 M, EWAIT 0.10 M clocks a picture). Those state names are the micro-program's own (waiting for the operations it
issued), and **the real limit is the write path**: in the window of the opaque list (snapshot 9, picture 2: 11,204 units, 0.92 M clocks) the TA's write requests wait for the video memory 75 % of the
time, and the jobs add up to the whole window: 6.2 K records x 93 + 15.5 K list words x 20 = 0.89 M clocks. (`tb_vmem`: a long write 93 clocks, the chips' floor 5 + 32 words + 2 = 39 clkp = 78; a
single beat 20, floor 18.)

Tried (all with the TA bench `sim/gpu` `make ta tan`, 600 runs of 8 frames, random ready / valid, **bit exact against ta_model.h**, and the whole console):

| change | TA alone | whole console |
|---|---|---|
| `TA_DIV4` (existing macro, the divider two bits a clock: the triangle's program 65 -> 52 slots) | -4 % | -0.04 M clocks (the CPU's TA back-pressure 409 K -> 376 K), +122 ALUTs: **not taken** |
| `TA_BINOVL`: the tiles' lists are entered by an engine of its own while the next vertex's programs and triangle run (the box copied for it; a global parameter, a list's start or end, and the next record wait for it) | the BIN state 159 K -> 0 clocks a picture | the next record's start now waits for the engine's writes (EMIT 58 K -> 148 K): **net 0.1 ms, dropped** |
| `TA_EMDLY=n`: the record's program starts n clocks after the triangle's program, not when everything it wrote has been written (n = 0 passes the bench; an assertion that no record operand is read while its write is on its way never fires) | -8 clocks a triangle | nothing once the video memory is the limit: **dropped** |

(`docs/prof-soc-ta-binovl-emdly.patch` is the last two, against `rtl/gpu/gpu_ta.sv` of this tree.) What would pay is a **second job in flight in `dc_vmem`**: a second `wram` bank and a job queue on
the chips' side, so that the command of job k + 1 is out when job k's last word has gone (the handshake of 10-15 clocks between two jobs, which the chips' own gap of 4 would hide). Estimated
-15 clocks on the record, -8 on each list word: **-0.2 M clocks on the opaque list and about -0.1 M of the CPU's back-pressure**. Not done: it is a clock-crossing rework of the module every picture
goes through. A deeper TA input FIFO does not hide the CPU's waiting (`GPU_TAF` 64 -> 512 beats, experiment: 10.84 pictures/s, build + lists 86.0 ms against 86.1): it is the TA's rate, not a burst.

## 4. G5: the CPU's line fills

`tb_snap +fillacct=1` (snapshot 9, 24 M clocks, 128,479 burst reads of the main RAM, I and D, of the `prof` tree; where each clock of a fill, from the cache's request to the last beat, goes):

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

The structure (hand-over + load + 16 words + RL) is 26 clocks; **everything an arbiter can win is 4.8 clocks (16 %), at most 0.25 M clocks a picture**, and the first beat (what the CPU waits for)
has about half of it. The memory is idle most of the time (READ commands are 8.6 % of the clocks), so the lever is not the controller's policy but what is fetched: the next line of a fill is the
next fill 53 % of the time for instruction fills and 30 % for data fills (43 % for one of the last four). The data cache's miss to its replayed load (the CPU agent's) is the other half of the
stall: 19.6 clocks a fill against the 17 of the first beat.

**Stream buffers (`SDR_SB`, in `dc_sdram`, a port `a_rd_kind` from dc_top).** After a fill of line L (or a hit) the controller reads L + 1 into a buffer of its kind (instruction / data; 4 beats
each in a block RAM) when the memory is idle; a fill of that line is answered from the buffer in 4 clocks. A write to the line empties it (the CPU's and the DMA engines', seen where they
enter, a clock after they were accepted: client A must not ask for a read within two clocks of a write it has had taken, which `dc_top`'s write queue guarantees), a demand for the line on its way waits for it,
any other request cuts a prefetch short (the first version let a demand wait for a whole prefetch: 3 clocks a fill lost). Measured on snapshot 9 (24 M clocks): 42 K hits of 135 K fills; whole
benchmark: instruction fills 30.2 -> 25.4 clocks outstanding, data fills 30.9 -> 25.0 (10 K and 44 K fills a picture), the CPU's data-miss stall 964 K -> 869 K clocks a picture, front end 360 K -> 324 K.
Costs: +178 ALUTs, 137 registers, one block RAM; the sound lane's worst latency rises (tb_sdram 58 -> 78 clocks, mean 11.7 -> 12.8): **use it only without the sound block's DSP (`NO_AUDIO`)**.
Checks: `tb_sdram` (words known from the start, runs of consecutive lines, writes into them, bursts that start mid-line, a quiet B client; 8 seeds of 300 K clocks with and without the buffers: 0 errors),
`make sys` smoke seeds 1-8, snapshot 9's video memory and TA stream identical (above), `tools/mem_mutations.txt` `sb_*`: 7 mutations, 3 caught (no snoop, beat order, valid before all four beats), the
other four only change how often a buffer hits (the data stays right).

## 5. G3 and G4

* G3: after the last DMA of a picture the last list end follows 7 K clocks later (the sweep that writes an end marker in every tile's list); the game starts the next DMA 750 clocks after the
  last one ended, not after the list end. Raising the interrupt before the sweep would only move 7 K clocks and let a game start its render with the lists unfinished: not done.
* G4 (ISP at two pixels a clock): not touched (the render is hidden behind the build).

## 6. Verification

* `tools/regress.sh quick`: PASS (twice, the CPU is not changed). `make sys` smoke seeds 1-8: PASS (default, `SDR_SB`). `sim/mem`: `tb_sdram` 8 seeds PASS (both builds), `tb_vmem` PASS, `tb_loader` PASS;
  `tb_bringup` and `tb_discfeed` fail on the `prof` tree as they do here (they need their image / disc arguments), `dc_discfeed` is not touched. `sim/gpu` `make ta tan` (600 runs): PASS for the dropped TA
  changes, `gpu_ta` is unchanged in the tree.
* The TA stream (`+talog`, 142,692 beats) and the video memory after the first picture of snapshot 9 (`+dump`, 8 MB): byte for byte identical with the `prof` tree, with the ring, `dc_vmem` and `SDR_SB` in.
* BIOS boot (`make bios`, 250 M clocks): BIOS_PLACEHOLDER
* `tools/mem_mutations.txt`: seven `sb_*` mutations added.

## 7. Fits (tools/nightly.env + `NO_AUDIO=1`, router effort as `tools/pocket_batch.sh`, the CPU as the netlist of `tools/cpu_vqm.sh`, 12 fits, at most 3 at once)

| configuration | seeds | ALMs | worst of the 16 analyses |
|---|---|---|---|
| ring + two reads + dc_vmem (no `SDR_SB`) | 901 902 903 904 | 17,348 - 17,388 | -0.509, -0.308, -0.405, -0.355: the failing paths are the CPU netlist's (the I-cache tags' write enable, `dq_v` -> `a_addr`, `shd_a_q`, the FPU's state) and the ISP's |
| + `SDR_SB` (first version) | 905 906 | 17,420, 17,398 | -0.365 (FPU, TA), -0.299 (the write queue's head -> `sb_v`, fixed: the snoop a clock later) |
| + the snoop registered | 911 912 913 | 17,499 - 17,545 | -0.572, -0.119, -0.391 (912: `sb_ln` -> `sb_v`, -0.12 ns: the line compare and the decision registered) |
| + the bookkeeping a clock after the request | 921 922 923 | 17,953, 17,502, 17,489 | **+0.070**, -0.424, -0.304 |

Kit `dreamcast-profsoc-sb-s921` is seed 921 of the last row. The non-`SDR_SB` build has no clean seed (4 of 4 failed, in the CPU's paths: the merge with the CPU agent's tree has its own fits).

## 8. Not done, and the options

* A second job in flight in `dc_vmem` (section 3): about -0.3 M clocks in all.
* The modifier-volume lists (17.4 K units, 0.31 M clocks a picture at the SDRAM's rate) are read by the DMA and dropped by the TA (`GPU_NOMODVOL`): a DMA that read only the first and the last unit of a list
  the TA is dropping would save most of it. It changes the TA's input (a user-clip parameter inside such a list would be missed), so it is a decision for the owner, not made here.
* More buffers for `SDR_SB` (four streams: 44 % instead of 35 % of the fills): about -0.05 M clocks more. The data cache's replay after a fill (19.6 clocks stalled for 17 to the first beat) is the CPU agent's.
