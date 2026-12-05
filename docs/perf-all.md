# Sonic Adventure's Chaos 0 fight: the picture rate on the Pocket (branch `all`, 2026-11-30 / 12-01)

Goal set by the owner: 15 pictures a second in the boss fight, with the sound. This file is the log of the round: what was measured, what was
changed, what each change gave on the Pocket.

## 1. How it is measured

* **On the Pocket** (`play.py` of the session scratchpad, the rig of `tools/rig/`): the kit's bitstream is installed, the core boots Sonic Adventure,
  Start is pressed every 8 s until the boss fight's yellow HUD shows, the pause is left, then three recordings of 32 s of the HDMI output at 60 Hz
  (`tools/fps_from_capture.py --thr 1.0`, changes one refresh apart merged into one picture) and the HDMI audio's level (RMS per second) during
  the first. Sonic stands still: Chaos hits him (dips of 0-2 pictures for 2 s in every recording) and after a few minutes the game is over
  (a still screen: not a hang).
* **In simulation** (`sim/soc` `make snap`, `tb_snap.cpp`, docs/gpu-perf.md 1): two Flycast snapshots of the fight (460 s and 520 s of the console's
  time, `~/dc-capture/s2/snap4`, `snap6`) on the whole console with the Pocket's video-memory timing. A picture takes a whole number of V-blanks
  (18.75 ms with the extra lines of `VID_XSH = 3`): 5 V-blanks = 10.7 pictures a second, 6 = 8.9. `tb_snap` prints per picture the CPU's time by
  cause (`PIC`), the 'rest' by the issue stage's reason (`RESTPIC`), the TA's states (`TAPIC`), the FPU's stalls by reason (`FPUPIC`, `XOPPIC`).

## 2. Results on the Pocket (boss fight, mean of three recordings, sound on)

| kit | RTL | pictures / s |
|---|---|---|
| `sound` base (vmb-s80003) | | 5.8 |
| pm2-s6 | pipelined FPU + GPU render changes (`perf-merge`) | 6.7 |
| all-t3s5 | + CPU memory side (`cpu-merge`), timing fixes, `ICACHE_DM16` | 7.2 |
| all-tf3 | + `GPU_TAF` (the TA's input FIFO) | 7.5 |
| all-tq4 | + the TA's single-word queue | 9.0 (peaks 15) |
| all-bg3 | + FDIV / FSQRT in the background | 9.3 |

## 3. The changes

* **Timing closure of the merged CPU with the sound block** (0 of 18 seeds clean before): the FMA's special-operand summary made in R2
  (`sh4_fpu_fma`), a single-precision compare of its own for the pipelined FCMP's T, the peripheral register read as a two-clock path
  (`core_constraints.sdc`), FPU area (one subtractor for FDIV / FSQRT, FSCA's results from its last registers), and **`ICACHE_DM16`**: a
  direct-mapped 16 KiB instruction cache in place of 2 x 8 KiB (the way select into the fetch queue was the worst path in three seeds of six).
  With these, about one seed in three closes.
* **`GPU_TAF`**: a 64-beat FIFO in front of the TA's polygon input; the PVR register writes wait until it is empty (TA_LIST_INIT / CONT keep their order).
* **The TA's single-word queue** (`gpu_ta`): list entries, links and ends go through a queue of 16 in front of the video-memory port, so binning does
  not wait for each word (it did, about 0.4 M clocks a picture); the list's end interrupt waits for the queue to empty. Binning also no longer
  waits for the triangle's record bursts to drain. The record FIFO holds two records (each beat with its address).
* **FDIV / FSQRT in the background** (`sh4_fpu`, class 5): with PR = 0, DN = 1 and no enable bit, a divide or square root marks its destination in
  the scoreboard and the FPU goes on with younger independent operations; the result takes the register file's port in a clock no other result
  does (any pipelined result, FTRC's to FPUL too: a bug found by the random programs), one clock without FP issue after it (the operands held in
  `qr` for the divider's start).
* **`ICACHE_DM32`** (in test): direct mapped, 32 KiB: front end 1.05 -> 0.88 M clocks a picture in the snapshots.
* **`SPG_ADAPT`** (option, off): the extra V-blank lines only after a frame that polls SPG_STATUS (the movie player); see 5.

## 4. Where the time goes now (snapshot 520 s, a picture of 5 V-blanks = 9.37 M clocks)

CPU: executing 2.8 M, FPU stalls 1.4 M (of them 0.9 M behind an exclusive operation: FTRV 0.36, FIPR 0.12, FDIV 0.30 before the background
divide), data misses 1.3 M, front end 0.9-1.05 M, the TA's final drain 0.5 M, the shadow of other stalls ('issued, not retired') 1.4 M.
Render 83-85 ms. The CPU fits 5 V-blanks of 18.75 ms with 0.2-0.5 M clocks to spare.

## 5. What 15 pictures a second needs

* With the extra lines (18.75 ms): 4 V-blanks = 13.3 / s at most; 15 is not reachable as a steady rate.
* With the console's frame (16.7 ms): 4 V-blanks = 15 / s needs the CPU and the render under about 65 ms (now about 88 and 84); 5 V-blanks = 12 / s
  needs the CPU under about 83 ms (6 % faster). The console's frame stops Sonic's movie start on the Pocket (a frame-sync loop on SPG_STATUS that
  this CPU misses; the line-0 latch `SPG_L0W` did not help); `SPG_ADAPT` gives the extra lines only while a program polls, which leaves the fight
  on the console's frame.
* Bounds measured on 2026-12-05 (snapshot 6, EF + long write): 15 / s needs every picture under 6.67 M clocks (4 V-blanks of the console's
  frame); now the CPU + TA span is up to 8.64 M and the render up to 7.9 M. The render alone gets there with the ISP at two pixels a clock (picture 2:
  7.64 -> 5.97 M, with the walker's record cache 5.62 M; the cut `ISP_L1` saved about 300 ALMs). The CPU does not: the dot-product unit
  (`FIPR_SER = 0`, about +900 ALMs) gives only -3 % (8.64 -> 8.40 M); its time is the FMA's 9-clock dependent latency (0.85 M a picture),
  instruction-buffer starvation (2.3 M issue slots) and data misses (1.0 M), i.e. a single-issue core at 100 MHz against the original's
  dual-issue 200 MHz. With the sound block the device has no room for either.

## 6. Round of 2026-12-04 (simulation and fits only, no Pocket)

Measured on the two snapshots (`tb_snap`, `ISP_L1 GPU_NOMODVOL GPU_NOYUV GPU_NORCACHE NOPF ICACHE_DM32 GPU_TAF ICACHE_HASH`), a picture's CPU + TA
span (clocks of the picture less the wait for the V-blank) and the render:

| change | snapshot 4 span | snapshot 6 span | render (s6) | area (synthesis ALUTs) | fits |
|---|---|---|---|---|---|
| base (12-beat parameter read, `ICACHE_HASH`) | 8.18-8.55 M | 8.97-9.09 M | 8.0 M | | kit `pf-s5` clean |
| + `DCACHE_EF` (early fill, f951d78) | 7.82-8.21 M | 8.67-8.82 M | 8.0 M | +106 (D-cache 448 -> 579) | 0 of 16 seeds (6 do not fit) |
| + the TA's record as one long write (1940fb6) | 7.75-8.14 M | 8.53-8.67 M | 7.84-7.90 M | +40 | with EF: 3 of 4 do not fit, one -0.159 |

* **The TA's tail.** After the last list's end (LISTEND 1) the CPU waits about 0.5 M clocks for the TA (the translucent list sent by DMA). In that
  window the render is over, and the TA lost 84 K clocks waiting to write its records: four write jobs of the PSRAMs (each one's start-up) per
  record. With the record as one job of 32 words: the TA alone on a captured picture 1.08 -> 0.88 M clocks, the CPU's wait for it 0.51 -> 0.43 M.
  What is left of the tail is the TA's own micro-program (TWAIT 150 K, PWAIT 52 K, BIN 38 K in the tail's window): speeding it up costs area
  (docs/gpu-area.md, TA options).
* **`VID_XSHN=4`** (1/16 extra V-blank lines instead of 1/8: a V-blank every 17.7 ms instead of 18.75): with EF and the long write, every picture
  of both snapshots takes 5 V-blanks = 88.5 ms (**11.3 pictures a second**, against 10.7 with 1/8), the largest span 8.69 M of the 8.85 M allowed.
  Risk: the extra lines were added for Sonic's movie start (its frame-sync loop on SPG_STATUS); Flycast with the CPU 2x slower passed with 1/16
  (memory note of 2026-11-16) and this CPU is faster than it was then, but it has to be checked on the Pocket (the movie start, the title).
* Tried and dropped: the FMA's C > P as one compare of the selected operands (synthesis +16 ALUTs: Quartus had already shared the four
  compares); the user clip / list-direction cuts of the TA (Sonic sets TA_ALLOC_CTRL bit 20: its lists grow downwards).

## 7. Round of 2026-12-05 (simulation and fits only, no Pocket)

**The TA's own time** (`tb_frame +mode=1` on the captured picture 2 of snapshot 6, the TA alone; the new TA-states line):
877.7 K clocks, of it per triangle (6,364): parameter input 25, the vertex programs 19, the drain before the triangle 8, the triangle's program 49,
the record 16, binning 15. Changes (1797931), the video memory identical after each:

| change | TA alone |
|---|---|
| before | 877.7 K |
| the next vertex parameter taken while the triangle before it is binned; the triangle starts when no vertex x / y is on its way | 829.1 K |
| a vertex's programs back to back | 823.3 K |
| binning 3 clocks a tile instead of 5 | 818.1 K |
| the triangle program reads A1 A2 B1 B2 in the order they are written | **808.6 K** |
| `TA_DIV4` (off: the divider two bits a clock, about +30 ALMs) | 774.5 K |

In the system the CPU's wait for the TA drops about half as much (0.40 -> 0.37 M a picture in snapshot 6): the TA works on the lists the DMA
sends at the end of the picture, and only that part is waited for. Without the early fill snapshot 6 still has one picture of three at 8.90 M
(6 V-blanks); with it every picture of both snapshots is at 5 V-blanks of 17.7 ms (the largest 8.64 M).

**Area** for the early fill (synthesis ALUTs, against the build with EF and the long write of section 6):

| change | ALUTs | registers |
|---|---|---|
| `dc_maple`: the device info as a ROM in block RAM, the condition from the pad as the beat goes out, the parameter word as a flag (35d0074) | -198 in all (the write data path through `dc_bmux` / `dc_sdram` is simpler) | -59 |
| `gpu_spg`: one generator, the CPU's frame with the extra lines as a second vertical count (6654ceb) | +1 (Quartus had already merged the two copies' registers) | -10 |
| D-cache: the early fill's spoil tests by the index only (c3441f3) | -12 | -15 |
| the TA's changes | +13 | +20 |

With them EF + the long write + `VID_XSHN=4` fits (18,227-18,266 ALMs on seeds 31-34, where 3 of 4 did not fit before), but none of eight
seeds closes (31-38: -0.43, -0.60, -0.40, -0.25, -0.37, -0.89, -0.58, -0.12 ns). The failing paths are spread (the device is 99 % full); the
ones that come back in several seeds: `dc_sdram`'s command choice (the main lane's bank and row compare -> the WRITE / ACTIVATE registers, and
`ref_due` -> `open`), the I-cache's miss address -> `dc_top`'s VRAM request, `dc_top`'s `rd_uses_reg` -> `h_v`, the CPU's issue (`ib0` -> `qc`),
the ISP's `w_y` -> `w_ze`, and in one seed the TA's list -> its record beat select (a19ef5b registers `texon` / `offon`).
With a19ef5b, seeds 41-44: +0.017, -0.330, **+0.030**, -0.944 ns. **Kit `dreamcast-all-efc-s43`** (EF + the long write + `VID_XSHN=4` + the TA's
changes; clean +0.030): in simulation every picture of both snapshots at 5 V-blanks of 17.7 ms (11.3 pictures a second). Not yet on the Pocket:
the movie start (XSH=4) and the fight's rate are to be checked there.

### 7.1 Towards 12 pictures a second (same day)

| change | snapshot 6, pictures 1-3 (CPU + TA span) | snapshot 4 |
|---|---|---|
| EF + long write + the TA's changes (kit efc-s43) | 8.49 / 8.64 / 8.20 M | 7.74-8.39 M |
| + the replayed instruction fetched again at once (3f4aef7, always on) | 8.41 / 8.56 / 8.02 M | 7.67-8.31 M |
| + `DCACHE32` (32 KiB direct-mapped operand cache, +17 M10K, cbe52f2 / 5c38bd2) | **7.97 / 8.22 / 7.46 M** | **7.40-8.03 M** |

Every picture is then under 8.34 M = 5 V-blanks of the console's own frame (16.7 ms). With `SPG_ADAPT` (the extra lines only while a program
polls SPG_STATUS, as the movie player does) the fight runs on the console's frame: in both snapshots every picture takes exactly 5 V-blanks,
**12.0 pictures a second** (10.7 before this round). Fits: `DCACHE32` with XSH 4 (seeds 51-54) -0.36 .. -0.09 ns; with `SPG_ADAPT` too
(55-58) **seed 55 clean +0.034: kit `dreamcast-all-d32a-s55`**. On the Pocket it must be checked that Sonic's movie start still works with
`SPG_ADAPT` (it never ran there), then the fight's rate.
