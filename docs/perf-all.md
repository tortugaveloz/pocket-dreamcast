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
