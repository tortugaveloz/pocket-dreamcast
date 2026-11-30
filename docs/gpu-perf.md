# What limits Sonic Adventure's picture rate on the Pocket (branch `gpu-perf`)

**Answer.** In busy scenes (Chaos 0 gameplay) the picture rate is limited by the **GPU's render time, not the CPU's**: the first pictures of the heavy scene render in 160 ms (CPU phase 140 ms), take
9 V-blanks (168.7 ms = 5.9 pictures/s) and the CPU waits 13 - 22 ms for the render at every picture. That is the board's 6.0 - 6.3 pictures/s, and the reason a 21 % cut of the CPU's cycles changed nothing.
In cutscenes, and in the lighter pictures of the same scene (render 80 ms), the CPU is the limit (phase 140 - 155 ms = 8 - 9 V-blanks). Fixed here: the render is 15 - 23 % shorter (ISP row skip, `dc_vmem` hand-out, walker record cache).
In the simulation of the whole console that moves the heavy pictures from 168.7 ms to 150 ms (+12.5 %), but the CPU is the limit right behind it: over six pictures of the scene 156.2 -> 153.1 ms (6.40 -> 6.53/s, **+2 %**), because most of them are
CPU-limited at 150 ms. The two kits have to be combined: the CPU phase and the render each have to fall under the next V-blank step (18.75 ms); with a CPU kit of -20 % the heavy scene would be at 131 ms (7.6/s, estimated), and the combination does not fit the device yet (section 7).

On the real Pocket Sonic Adventure (USA Rev A) shows about 6.2 pictures a second (160 ms a picture, the console's 30 a second at 25 %), and a 21 % cut of the CPU's cycles
on Sonic's busy code (docs/cpu-perf.md of `cpu-pipe`) did not move it. This file says where the 160 ms go. Everything is labelled **measured** (RTL
simulation of the whole console, section 1), **derived** (arithmetic on measured numbers) or **estimated**. The Pocket itself was not used.

## 1. Method

A picture rate cannot be read off a CPU model, so the whole machine is run: a snapshot of Sonic Adventure running in Flycast is loaded into the RTL of the whole
console (`dc_sys`: SH-4 with caches, Holly's registers, the TA, the GPU, the sound block, the SDRAM controller with its chip model, the real boot ROM and flash image,
the disc feed) and the video memory is **`dc_vmem` on two timed models of the PSRAMs** (`sim/mem/cram_model.sv`, the datasheet's timings, 50 MHz), i.e. the Pocket's
memory system clock for clock. The game then runs by itself: the vertex loops, the store queues, the TA, the vertical-blank interrupts, the render, the frame
limiter.

* `tools/flycast_snap.patch` (on top of `tools/flycast_trace.patch`) + `tools/flycast_snap.sh`: Flycast (interpreter, real BIOS and flash) plays Sonic by keystrokes (Start
  every 4 s, then the up key held) and at the first `TA_LIST_INIT` after chosen times writes `snapN/`: the CPU's registers, the 16 MB of main RAM (dirty data-cache lines
  merged), the 8 MB of video memory, the 2 MB of sound RAM, and the PowerVR's, Holly's and the CPU's on-chip registers. The moment is a frame's start (the TA is idle, the list is
  about to be opened), and a log of every interrupt, list start, render start and the TA bytes of each picture (`EV` lines) gives the console's own frame structure.
* `tools/snap_stub.py` makes the boot code of one snapshot: the boot ROM's reset vector jumps into an unused part of the flash image; the code writes the register list, the
  on-chip registers (QACR, TMU, INTC, DMAOR = 0x8201 which the BIOS sets), `TA_LIST_INIT`, releases the sound CPU, restores both register banks, both FPU banks and FPSCR and
  ends with RTE into the game.
* `sim/soc/snap_top.sv`, `tb_snap.cpp` (`make snap`, Verilator `--timing`, about 60,000 clocks a second): loads the images, runs, and counts every clock into the buckets of
  section 2; one `PIC` line per picture. `tools/snap_report.py` prints them. Facts the restore needed (each found by a game that did not proceed): the disc must be present
  (otherwise Sonic reboots through the BIOS), the render the game started just before the snapshot is not in the video memory in this GPU's format so its end interrupt
  is raised by the bench 7.5 ms after the start as Flycast does, DMAOR (the DMA of the translucent list never started without it).
* `sim/soc/frame_top.sv`, `tb_frame.cpp` (`make frame`): one captured picture (`tb_snap +cap=`: the video memory at its STARTRENDER, the register file, the stream of TA beats) replayed on
  `gpu_top` + `dc_vram_arb` + `dc_vmem` + the PSRAM models alone: the clocks of the TA ingest and of the render by stage.


## 2. The console's own frame (Flycast, measured; `EV` lines of `tools/flycast_snap.patch`)

Sonic Adventure renders 30 pictures a second (every second V-blank) and the cycle is the same in the opening cutscene and in Chaos 0:

* V-blank A (59.94 Hz): the V-blank handler swaps `FB_R_SOF`, writes `STARTRENDER` for the picture the CPU has just finished and `TA_LIST_INIT` for the next one (all within 0.05 ms of the V-blank).
* The CPU then builds the next picture: 300-620 KB of TA parameters through the store queues (16,000 blocks of 32 bytes in a busy scene), 1.6-3.1 M instructions outside the frame-wait loops
  (docs/cpu-perf.md of `cpu-pipe`); the opaque list is sent by store queues, the translucent list by channel-2 DMA (`DMAOR` and Holly's `SB_C2D*`).
* The render of the previous picture finishes during that time (the render-done interrupt); V-blank B: the list ends (opaque, translucent, punch-through) and the CPU waits (the loops at
  `0x8c642058` / `0x8c0517xx` count V-blanks) until V-blank A.
* So a picture is **two V-blanks** on the console (33.4 ms), CPU busy for 16.7 ms of it, and the next `STARTRENDER` can only be written at a V-blank once the render of the previous picture has ended.

On the Pocket the V-blank is the console's with one eighth more lines (`gpu_spg` XSH = 3): a field is 18.75 ms (53.3 Hz). **A picture takes a whole number of V-blanks of 18.75 ms**: 2 (37.5 ms, 26.7 pictures/s) at best.

## 3. The per-picture budget (measured in the RTL simulation, 10 ns clocks)

Five snapshots, each run for 4-6 pictures (steady state shown; `tools/snap_report.py`). CPU phase = the clocks the SH-4 spends outside the frame-wait loops between two `STARTRENDER`s;
render = `STARTRENDER` to render-done of the same picture (the GPU renders picture k while the CPU builds picture k+1).

| scene (Flycast time) | picture period | pictures/s | CPU phase | GPU render | CPU waits for the GPU | CPU waits for the V-blank | what limits |
|---|---|---|---|---|---|---|---|
| Chaos 0, gameplay, heavy (160 s) | 168.7 ms = 9 V-blanks | **5.9** | 139.6 ms | **159 - 161 ms** | 13 - 22 ms | 7.5 - 9.6 ms | **the render** |
| Chaos 0, gameplay (150 s) | 93.7 ms = 5 | 10.7 | 73 ms | **78 - 80 ms** | 0 - 7 ms | 11 - 15 ms | **the render** (CPU 73 ms is close) |
| Chaos 0 cutscene (110 s) | 112.5 ms = 6 | 8.9 | 89 ms (+4 waiting for the TA) | 57 ms | 0 | 10 - 19 ms | the CPU |
| Chaos 0 cutscene (130 s) | 93.7 - 112.5 ms | 8.9 - 10.7 | 90 ms | 59 ms | 0 | 10 - 19 ms | the CPU |
| Sonic close-up cutscene (90 s) | 37.5 ms = 2 | 26.7 | < 30 ms | 16 - 26 ms | | | neither (the V-blank pair) |

**The simulated heavy gameplay scene reproduces the Pocket: 5.9 pictures/s against the 6.0 - 6.3 measured on the board** (160 ms a picture), and the lighter scenes the 7 - 9 seen in cutscenes.

The CPU phase of the heavy scene (139.6 ms; 4.77 M instructions, 2.9 clocks each) is: executing 32.0 ms, FPU stalls 41.6, data-memory stalls (cache refills, uncached accesses) 18.0, front end (instruction
refills, redirects) 20.2, other pipeline stalls 21.7, store waits and TA back-pressure 6.1 ms (4 %). It overlaps the render of the previous picture.
Per picture, the heavy scene's GPU render of 161 ms is: ISP busy 9.1 M clocks (57 %), TSP front end 7.1 M (44 %), TSP 1.4 M (9 %), write-back 0.8 M (5 %) (the stages overlap).

### Reading the table: what limits and why the CPU kit did not help

Picture period = max(CPU phase, GPU render) rounded up to whole V-blanks (plus a few ms of synchronisation). In the heavy gameplay scene the render (161 ms) is **longer than the CPU phase (140 ms)**: the CPU waits
13 - 22 ms for the GPU at every `STARTRENDER`, so **a 21 % cut of the CPU's cycles (to about 110 ms) cannot change the picture rate there: the measured result of the pipelined-FPU kit**. In the cutscenes the
CPU is the limit and the GPU has slack (57 ms): there the CPU cut helps.

Hypotheses of the task, one by one:

1. *The GPU render time*: **yes** (above). 57 - 161 ms a picture, from `gpu_top` + the Pocket's memory, no other load.
2. *The TA path*: no. Replayed alone on the Pocket's video memory the TA takes 105 clocks a 32-byte parameter (`tb_frame`: 8,000 parameters in 8.3 ms, 11.7 ms for the busiest cutscene picture), and the CPU loses
   3.1 - 5.4 ms a picture (3 - 4 %) to its back-pressure (`TA-beat-stall`) and 0.4 - 6 ms waiting in the frame loops for it to drain.
3. *Contention*: the video read-out takes 11 - 13 % of the video-memory read channel while a picture renders (no late pixel in the replays: `vid_uf` = 0); the CPU does not use the video memory in these frames.
   The CPU's own memory (the SDRAM, shared with the sound block) costs it 11 - 18 ms a picture of data-memory stalls and 12 - 20 ms of front-end stalls (not analysed further: that is the CPU kits' ground).
4. *Frame pacing*: the picture period is a multiple of 18.75 ms; the CPU idles 4 - 19 ms a picture for the next V-blank (`wait-other`). It is a rounding of the larger of the two phases, not a limit of its own.
5. *7 - 8 against 5 - 6 pictures/s*: the render time. Cutscene pictures render in 55 - 59 ms and the CPU phase (89 ms) is the limit: 6 V-blanks; heavy gameplay renders in 160 ms: 9.

## 4. Where the render's time goes (`tb_frame`, one picture on the GPU alone, mode 2)

| picture | render | ISP busy | ISP idle while the walker reads | ISP idle, TSP busy | triangle-tile pairs, passes (translucent / punch-through / opaque) | read channel: front end / walker / read-out |
|---|---|---|---|---|---|---|
| gameplay (150 s) | 76.3 ms | 5.15 M (67.5 %) | 1.04 M (13.7 %) | 1.03 M (13.6 %) | 20,500; 1,030 / 300 / 300 | 0.96 M / 1.28 M / 0.84 M |
| cutscene (110 s) | 55.4 ms | 1.96 M (35 %) | 1.61 M (29 %) | 1.56 M (28 %) | 17,000; 435 / 300 / 300 | 1.55 M / 1.07 M / 0.61 M |
| heavy gameplay (160 s) | 152.2 ms | 9.03 M (59 %) | 3.46 M (23 %) | 2.30 M (15 %) | 54,446; 1,202 / 300 / 300 | 3.74 M / 3.25 M / 1.67 M |

* The ISP walks the **bounding box of each triangle in each tile** at 2 pixels a clock. `tools/isp_waste.py` on the captured pictures: only **42 % / 31 % / 37 %** of the box's segments hold a covered pixel (a triangle's pixels in a row are
  contiguous, so a row-limited walk would visit exactly those): the rest of the ISP's time is spent on pixels outside the triangle.
* The walker reads one 32-byte ISP record per triangle-tile pair, one at a time, at 44 - 77 clocks each (`dc_vmem` is 30 - 70 clocks an access: docs/mem.md); every translucent layer walks the list again.
  An LRU cache of the records would hit 25 / 9 / 17 % with 16 entries and 64 / 34 / 43 % (two ways, 64 sets: gameplay / cutscene / heavy) with 128 (`tools/olw_stats.py`, `tools/olw_cache.py`).

## 5. What was changed, and what it gives

Three changes, each behind a parameter (`SKIP`, `RCACHE`; `dc_vmem`'s is not optional), chosen because the render is the limit and its time is memory latency (every access of the video memory is 30 - 70 clocks)
plus the ISP's wasted pixels. Render time of one captured picture on the GPU alone (`tb_frame`, mode 2, Pocket memory timing, no CPU):

| picture | before | `dc_vmem`: beats out as the words arrive, request dropped early | + ISP row skip | + walker record cache | change |
|---|---|---|---|---|---|
| gameplay (150 s) | 76.3 ms | 74.4 ms | 67.2 ms | **63.4 ms** | **-16.9 %** |
| cutscene (110 s) | 55.4 ms | 52.2 ms | 48.9 ms | **47.5 ms** | **-14.3 %** |
| heavy gameplay (160 s) | 152.2 ms | | 126.1 ms | **117.4 ms** | **-22.9 %** |

* **`dc_vmem`** (rtl/mem/dc_vmem.sv): every burst read of the 32-bit view (the walker's record and list reads, the TSP front end's parameter records, the read-out's long reads) now hands its beats out as their words arrive, as the long read
  did (4-beat read 54 -> 42 clocks in `tb_vmem`), and the job's request falls as soon as the chips' side reports the end of the job. The 64-bit view's bursts (textures) were tried the same way: no gain (the second job's words
  arrive at the rate the beats leave) and dropped. No area (a flag and a state).
* **ISP row skip** (rtl/gpu/isp_tile.sv, `SKIP`): the rasteriser walked the whole bounding box of a triangle in a tile, left to right and back (serpentine). Every row is now walked left to right from a saved first sample and left as soon as
  the segment at hand is outside an edge whose step in x is negative: from there on that edge is negative and the rest of the row, outside, is not walked (the segment is not even offered to the pipeline). The test is two sign bits per
  edge; the saved first sample costs 4 x 35 flip-flops. tb_isp (random triangles, which are large): busy clocks a pair **130.8 -> 103.3** (seed 1), results identical to the model in every seed; on the captured pictures the ISP's busy
  time goes 5.15 -> 4.28 M clocks (gameplay), 1.96 -> 1.47 M (cutscene). What is left on the table: the part of a row *before* the first covered segment (tools/isp_waste.py: the rows' boxes are 31 - 42 % of the bounding box): a row
  walker that starts at the previous row's first segment would take most of it.
* **Walker record cache** (rtl/gpu/gpu_olw.sv, `RCACHE`): 128 ISP records, two ways, 64 sets (4 KB of block RAM in four blocks, tags in two small RAMs), swept at `STARTRENDER` (64 clocks); a hit replays the record's four beats from block
  RAM in 8 clocks instead of a 44 - 77 clock read. The walker's read channel time falls from 1.04 M to 0.36 M clocks in the gameplay picture.

### The whole console with the changes (`tb_snap`, same snapshots, same clock-for-clock memory model)

| scene | picture periods before | after | renders before | after | CPU phase |
|---|---|---|---|---|---|
| heavy gameplay (160 s), 6 pictures | 168.7, 168.7, 150, 150, 150, 150 ms: mean 156.2 ms (**6.40/s**) | 150, 168.7, 150, 150, 150, 150 ms: mean 153.1 ms (**6.53/s**, +2 %) | 161, 159, 113, 81, 75, 82 ms | **125, 121, 90, 67, 63, 68 ms** | 140 - 155 ms |
| gameplay (150 s), 5 pictures | 93.7 ms (5 V-blanks, 10.7/s) | 93.7 ms: the CPU phase (73 ms) just misses 4 V-blanks (75 ms) | 78 - 80 ms | **64 - 66 ms** | 73 ms |
| cutscene (110 s), 4 pictures | 112.5 ms (6, 8.9/s) | 112.5 ms: the CPU is the limit | 57 ms | **49 ms** | 89 ms |

The CPU is now the limit in all three (the first two pictures of the heavy scene aside, where the render was). With the pipelined-FPU CPU (-21 % cycles, to about 110 / 58 / 70 ms) each drops a step or more (estimated: the CPU kit's saving on these
exact frames was not run): the heavy scene to 131 ms (7.6/s), the 150 s scene 93.7 -> 75 ms (13.3/s), the cutscene 112.5 -> 75 - 93.7 ms.

## 6. Verification

* `tools/regress.sh quick` (FIPR_SER = 1) passes with the `sh4_core` fix (below).
* `dc_vmem`: `make vmem` (tb_vmem: random reads and writes of both views against a reference through the timed chip models): PASS; two new mutations (`vmem_burst_flag_all`, `vmem_burst_c_long_all`) caught; a third (the word
  count one short) is equivalent (the second word arrives within the two clocks the read takes) and was dropped.
* `isp_tile`: tb_isp (the model of the arithmetic, autosort, punch-through, volumes, mesh coverage) L = 2 and L = 4, seeds 1 - 6, plain and `+chase=1`, `+mesh`: PASS, 0 errors (the visiting order of the pixels does not matter: each pixel's
  compare and update are independent). Three new mutations (the sign test, an edge, the saved depth) caught.
* `gpu_olw`: tb_gpu with the walker (`+walker=1`), as built (`+ta=1`) and the interim commands, seeds 1 - 30: the frame bytes equal the model in every run (the cache returns what a read returns; the second render of every test checks
  the sweep). Four new mutations (sweep, beat order, the way of a hit, a tag bit) caught; two first tries were equivalent mutants and were replaced.
* **tb_gpu's video check** ("underflow while rendering": the read-out's pixels while a render writes tiles back, memory model with random latency and no arbiter) already fails in some runs of the unchanged GPU:
  `+walker=1` seeds 13, 27, 30, `+ta=1` seeds 17, 26 of 30, interim seeds 13, 18 of 24. With the changes: walker 8, 24, 27, 30, TA 17, 26, interim 2, 13, 18. In every failing run all bytes of the frame equal the model; it is the
  bench's read-out margin, which moves with the render's timing. On the real memory (`tb_frame`: `dc_vram_arb` and `dc_vmem`) the read-out has **no late pixel** in any replayed picture, before or after (`vid_uf` = 0, five pictures).
* **Real pictures**: the render of two captured pictures of Sonic Adventure (the 150 s scene, a close-up of Sonic by a police car; the 110 s cutscene) by the final RTL leaves all 8 MB of the video memory **byte-identical** to the unchanged
  GPU's (`cmp` of the `tb_frame +png=` dumps), with no late pixel of the read-out (`tools/fb_png.py` shows the picture).
* `tools/sys_smoke.sh` (dc_sys, 6 seeds) and `tools/soc_smoke.sh` (dc_top, seeds 1 - 3): PASS.
* A fix found on the way (commit 04e9cd3, the same as `cpu-pipe`'s fb34a47): the 16-bit slice compare of the on-chip register page (`FF00xxxx`) lost a carry for `MOV.L Rm,@-Rn` from `FF000040` (Sonic's QACR0 / QACR1
  set-up); test `tests/asm/creg_predec.S`. The simulation check of the core stopped the bench on it.

## 7. Whole-system fits (tools/pocket_batch.sh, Pocket pins and PLLs, 100 MHz)

Reference (task statement): the `sound` baseline is about 17,550 ALMs, the best CPU kit (`cpu-pipe`, seed 49002) 18,131. The two fit rounds of this branch:

| tag | RTL | seed | ALMs | worst slack of the 16 analyses |
|---|---|---|---|---|
| gp1 | ISP row skip + `dc_vmem` (no record cache) | 1 | 17,936 (97 %) | **+0.105 ns, clean: kit `dreamcast-gp1-s1`** |
| gp1 | | 2 | 17,608 | -0.193 |
| gp2 | all three | 1 | 18,124 | -0.010 (hold, 0 C fast model) |
| gp2 | | 2 | 18,174 | -0.168 |
| gp2 | | 3 | 18,173 | -0.290 |
| gp2 | | 4 | 18,119 | -0.060 |
| gp2 | | 5 | 18,145 | -0.498 |
| gp2 | | 6 | 18,115 (98 %) | **+0.084 ns, clean: kit `dreamcast-gp2-s6`** |

Both kits are in `~/pocket-bitstreams` (not on the SD card, not tested on the Pocket); 225 of 308 M10K, 57 of 66 DSP. The seeds' spread in ALMs (17.6 - 18.2 k) is the placer's. **The changes cost about 400 - 560 ALMs on the baseline
(seed 1: +386 without the cache): the combination with the CPU kit (18,131) would be about 18,700 and does not fit as it is**: the row skip's saved first sample (140 flip-flops) and the cache (about 190 ALMs, 6 M10K) would have to be paid
for elsewhere (the cache is the cheaper to drop: `RCACHE = 0`, 5 % of the render).


## 8. Not measured, estimated, left

* The Pocket itself was not used. The simulation reproduces its picture rate for the heavy scene (5.9 against 6.0 - 6.3) but it is one snapshot of each scene (guest times 90 - 160 s of one Flycast run) and its CPU starts with cold caches
  (the first picture of each run is longer and not used); the sound block restarts from the snapshot's RAM (its ARM is released from reset) and may not behave exactly as it did.
* The CPU's share of the 140 ms was taken from the RTL (stall buckets of `tb_snap`), not from a model; the buckets are exclusive but not every stall of "rest" is classified.
* Not done: a row walker that starts a row at the previous row's first covered segment (the other half of the ISP's waste: 31 - 42 % of the box is covered, the row skip removes the tails), bigger parameter and texture caches
  in the TSP front end (the front end is 44 % busy in the heavy picture), a second job in flight in `dc_vmem` (the chips' latency, 16 clocks of 42, remains).
* The TA is not a limit (105 clocks a 32-byte parameter alone, 3 - 5 % of the CPU's time in back-pressure); no change made.
* Flycast's render-done time is a fixed 7.5 ms; the bench raises the end of the snapshot's render itself.
