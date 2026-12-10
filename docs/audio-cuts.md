# Audio: what was cut to make room for the real sound block (branch `audio`)

Goal of this work: the whole Pocket core with the real sound block (`rtl/aica`, no `AICA_NULL`) fits the 5CEBA4F23C8 and
closes timing (all 16 STA analyses >= 0 in one seed). The owner authorised cuts ("recorte lo que necesite"); every cut is
listed here with what it removes and what a player can see or hear. Nothing runs faster than the original: the sound block's
clock enables are unchanged (22.5792 MHz / 512 = 44.1 kHz samples, the ARM7 at 2.8224 MHz-equivalent), one 100 MHz clock,
no constraint touched, no LogicLock, no synthesis option.

All numbers are **measured** unless marked estimate. "ALUT" is Quartus' synthesis count (`quartus_map`, per entity in
`dreamcast.map.rpt`); the fitter's ALMs are about 0.66 of the ALUTs of a whole-system build (a1 fit: 28,739 ALUT -> 19,124
ALM needed). Whole-system fits are `tools/pocket_build.sh` with the standard extra lines `router_ns.qsf` (router effort,
and the main session's `ISP_NOSORT=1`, which already drops the translucent layers in the baseline the 17,170-ALM null build
is measured in: that is **not** one of the cuts below).

## 1. How the cuts are selected

**Since 2026-12-10 the cuts are the default build:** the macros named in the table (`AICA_NOFILT`, `AICA_NOLFO`, `AICA_NONOISE`, `AUD_HOLD`, `GPU_NOYUV`, `GPU_NOMODVOL`, `ISP_L1`, `GPU_NO888P`, `GPU_NORCACHE`) and the `CUT_*` variables of `tools/pocket_build.sh` are gone; the single macro `NO_CUTS` (docs/macros.md) builds the full blocks (the benches `make chan`, `make top`, `make gput` ... build with it; `make chan_cut`, `make top_cut`, `make gputn` are the default).

| Cut | Switch in the RTL | Pocket build (`tools/pocket_build.sh`, builds without `AICA_NULL`) | Benches build both ways |
|---|---|---|---|
| no effects DSP, no output mixer | `aica_top` parameter `FX` (`dc_top` parameter `AICA_FX`, default 0) | always (the default of `dc_top`) | `make top` (FX=1), `make top_nofx` (FX=0) |
| no low-pass filter, no filter envelope | macro `AICA_NOFILT` in `aica_chan.sv` | `CUT_FILT=0` turns it off | `make chan_cut`, `make top_cut` |
| no pitch / amplitude LFO | macro `AICA_NOLFO` | `CUT_LFO=0` | same |
| no YUV conversion in the texel decoders | `dc_top` parameter `GPU_YUV` = 2 (`gpu_top` `YUV`), macro `GPU_NOYUV` in `dc_sys.sv` | `CUT_YUV=0` | `make tex YUV=2 (only YUV422 texels, format 3, differ: they decode to 0)` |
| no modifier volumes | `gpu_top` / `isp_tile` parameter `MODVOL` = 0, macro `GPU_NOMODVOL` | `CUT_MODVOL=0` | `isp_tile` generate |
| ISP at one pixel a clock | `ISP_L` = 1, macro `ISP_L1` | `CUT_ISPL1=0` | `make isp L=1`, `gpu_top -GL=1` |

The default of every RTL file with no macro is the full design, so the existing benches and the mutation lists test the full
block unchanged; the cut builds have their own bench runs (section 4).

## 2. The cuts

Savings are given in ALUTs of the cut entity alone (`quartus_map`, standalone, balanced: the quick and repeatable measure)
and, where there is one, in the whole system. 1 ALM is about 1.5 ALUT here.

| # | What is removed | Saving | What the player sees or hears |
|---|---|---|---|
| 1 | **The effects DSP and the output mixer for it** (`aica_dsp`, `aica_mix`: the 128-step program, its coefficients, the 16 effect outputs, the reverb ring in the sound RAM; the CD's two inputs, which the Pocket ties to 0 anyway). The channels' sends (`mix_we`) go nowhere. The registers 0x2000-0x207f and 0x3000-0x3bff are still kept and read back as written (the games' drivers write and read them), only nothing runs on them | `aica_top` 3,341 -> 2,902 ALUT (-439), whole core 29,201 -> 28,739 (-462), 4 DSP blocks, 18 M10K | no reverb, chorus or other DSP effect: the dry sound only. Games that route a voice to the DSP only (never to the direct output) are silent for that voice |
| 2 | **The channels' low-pass filter and its envelope** (`AICA_NOFILT`: states F0-F5 and the filter envelope's steps, the two filter-state RAMs, the filter envelope's rate registers read nothing). `aica_reg`'s monitor read of the filter envelope reads 0 | with 3: `aica_chan` 1,471 -> 1,202 ALUT (-269), `aica_top` 2,902 -> 2,647 | every channel sounds as if its filter were off (LPOFF): brighter, with no filter sweeps. Voices that use a low-pass for their tone sound harsher |
| 3 | **The pitch and amplitude LFOs** (`AICA_NOLFO`: the depths read as 0, the LFO phase RAM, its counter and the wave tables go) | (with 2) | no vibrato, tremolo or LFO wah of the music and the effects; the voices play at their plain pitch and level |
| 4 | **YUV conversion in the four texel decoders** (`GPU_YUV` = 2) and, with it, **the YUV converter's work** (`gpu_yuv` becomes `gpu_yuv_stub`: it takes the macroblocks' beats, counts them in TA_YUV_TEX_CNT and raises the end-of-frame interrupt, so a game that waits for the converter does not hang, but nothing is written to video memory) | `tsp_front` 4,263 -> 3,845 ALUT (-418), 8 M10K; the converter 142 -> 25 ALMs (a1 and a5 fits), 4 M10K | video (FMV) textures in YUV422 format decode to 0 (transparent black): the movies are not seen; the sound of the movie and the game flow go on. All other texture formats are unchanged (bench `tb_tex`: only format 3 differs) |
| 5 | **Modifier volumes** (`ISP_MODVOL` = 0: the volumes' triangles are dropped at the ISP's input, the parity and shadow buffers go) | `isp_tile` 2,249 -> 2,139 ALUT (-110) | no cheap shadows (character and object shadows drawn with modifier volumes) |
| 6 | **The ISP at one pixel a clock** (`ISP_L` = 1; it was 2) | `isp_tile` 2,129 -> 1,669 ALUT (-460), standalone, no autosort, no volumes | the rasteriser takes about twice as many clocks for a large triangle (bench: whole `gpu_top` runs take 31-39 % more clocks, 127,430 -> 166,842 and 216,917 -> 302,343 for seeds 1; small triangles are limited by the setup and change little); the picture is the same, the frame rate falls in scenes with much overdraw |


Cuts already in the baseline the main session measures (`router_ns.qsf`'s `ISP_NOSORT=1`: no translucent or punch-through
layers) are not mine and are not counted here.

| 8 | **888 packed read-out** (`GPU_NO888P`: four pixels in three words; a frame buffer set to that mode is shown as 0888) | `gpu_fbread` 389 -> 350 ALUT (-26 ALMs) | pictures in the 24-bit packed mode are wrong; 0555, 565 and 0888 are unchanged (Sonic uses 565) |
| 9 | **Noise voices** (`AICA_NONOISE`: the noise bit is read as 0) | `aica_chan` 1,202 -> 1,189 ALUT | a channel set to noise plays the sound memory's data instead; explosions, wind and hi-hats made with the noise generator are silent or wrong |
| 10 | **The 44.1 -> 48 kHz resampler holds the newest sample** (`AUD_HOLD`) | `dc_resamp` 193 -> 67 ALUT (-84 ALMs) | no interpolation: every ninth or tenth sample is repeated, the images of that are audible as a slight roughness in high frequencies |

(8-10 are switched by `CUT_888P`, `CUT_NOISE`, `CUT_HOLD`; the benches that compare with a model of the full behaviour, `tb_resamp` and the packed
mode of `tb_video`, run on the default build.)

### Tried and not taken

* **The sound CPU answered a clock later, from a register** (`ed04a7c`, reverted in `18121dd`): the SDRAM's word reached the
  ARM7's register file in the clock of the answer (-0.27 ns in one fit, round a6). The fix costs about 25 ALMs and in round a7 two
  of four seeds then needed 1,851 LABs against 1,848 (the other two: -0.43 and -0.46 ns). The design is at the device's limit, so the
  RTL went back to the one of a5 / a6.
* **The CPU without static branch prediction** (`BP = 0`, -194 ALUT): the core does not run correctly with it (the regression
  fails): not a usable option.
* The AICA's ADPCM, the interpolation and the envelopes: needed by almost every game's music and effects.
* `dc_g1`: CD_SCD (-45 ALUT), reading GDSTARD / GDLEND (-79 ALUT): the BIOS and the games read them; no BIOS bench here to prove
  they are not needed, so they stay.
* Per-instance synthesis technique: ignored by this Quartus (docs/soc.md 6.20).

## 3. Whole-system fits (`tools/pocket_build.sh`, no `AICA_NULL`, `router_ns.qsf`, one 100 MHz clock, no constraint touched)

Slack = the minimum of all 16 "Worst-case setup / hold / recovery / removal slack" lines of `project/sta.log` (slow 85 C and
0 C, fast 85 C and 0 C). A seed closes when that minimum is >= 0. Builds: `$SCRATCH/pocket_<tag>_s<seed>/`.

| Round | RTL (commit) | Seeds | ALMs | LABs | M10K | DSP | Worst slack (ns) |
|---|---|---|---|---|---|---|---|
| a1 | `2d0df39` (FX = 0 only) | 1-4 | 19,113-19,149 (103-104 %) | 1,932-1,939 needed of 1,848 | 235 (report) | 59 | does not fit |
| a2 | - | - | - | - | - | - | stopped in synthesis (a syntax error of mine in `isp_tile`); no data |
| a3 | `5c781b6` (+ no filter, no LFO, YUV = 2, no volumes, ISP at L = 1) | 1-4 | 18,328-18,375 (99 %) | 1,849-1,857 needed | - | 59 | does not fit (1 to 9 LABs over) |
| a4 | - | - | - | - | - | - | all four builds died: I edited `pocket_build.sh` while they ran; no data |
| a5 | `c31287f` (+ the YUV stub) | 1-4 | 18,231 / 18,218 / 18,256 / 18,241 | 1,847 / 1,847 / 1,846 / 1,848 | 205 | 59 | **-0.154 / -0.091 / -0.916 / -0.721** |
| a6 | same RTL | 5-8 | 18,270 / 18,265 / 18,263 / 18,254 | 1,848 / 1,848 / 1,847 / 1,848 | 205 | 59 | **-0.144 / -0.051 / -0.389 / -0.272** |
| a7 | `ed04a7c` (a5 + the sound CPU answered from a register, +33 registers) | 9-12 | 18,289 / 18,269 / 18,210 / 18,258 | 1,851 (no fit) / 1,848 / 1,847 / 1,851 (no fit) | 205 | 59 | no fit / -0.432 / -0.461 / no fit |
| a8 | `18121dd` (= a5's RTL again) | 13-16 | 18,267 / 18,239 / 18,242 / 18,251 | 1,848 / 1,847 / 1,847 / 1,848 | 205 | 59 | **-0.370 / -0.519 / -0.226 / -0.364** |

**No seed closed.** 12 seeds fitted and have a full `sta.log`; the best is a6 seed 6 (`pocket_a6_s6/`): setup -0.051 ns (slow 85 C),
+0.090 (slow 0 C), hold +0.29 / +0.11, recovery and removal positive, 99 % of the ALMs and 100 % of the LABs. It must not go on the SD
card. In every near-miss seed the failing endpoints are in the console, not in the sound block (a6: `sh4_core` `rr_keep` -> `qc`,
`sh4_dcache` -> `rd_uses_reg`, `dc_g1` `gd_lend` -> `g`, the flash chip's `rs_t` -> `fl.*`, `gpu_top` `rd_own` -> `h.be`, one path
of the sound block: `aica_top` `c_addr` -> `aica_reg` `rdata`, -0.056, and one from the SDRAM's input register into the ARM7's
register file, -0.27, seed 8): the classes docs/timing.md lists as not fixed.

Per module, ALMs of the fitter (seed 1 of a1 and of a5; `dc_top` is the CPU + GPU + sound block):

| Entity | a1 (FX = 0 only) | a5 (all the cuts) | The block alone, balanced, full (docs/aica.md 8.5) |
|---|---|---|---|
| `aica_chan` (channels) | 859 | 648 | 1,076-1,081 |
| `arm7_core` | 485 | 453 | 641-642 |
| `aica_reg` | 211 | 207 | 346-349 |
| `aica_top`'s own glue (bus, arbiter) | 138 | 147 | - |
| **`aica_top`** | **1,693** | **1,455** | 2,248-2,261 (with the DSP and the mixer: 2,121 in the system) |
| `isp_tile` | 1,373 | 1,045 | |
| `tsp_front` (with the texel cache) | 2,569 | 2,404 | |
| `gpu_yuv` / `gpu_yuv_stub` | 142 | 25 | |
| `gpu_top` | 7,605 | 6,860 | |
| `dc_top` | 15,310 | 14,487 | |
| whole `apf_top` | 19,076 | 18,231 | |

The whole core with `AICA_NULL` (the main session's null build, same `router_ns.qsf`) is 17,170-17,290 ALMs: the real sound block
costs about **+1,000 ALMs net** after these cuts (+1,850 with only the effects DSP cut), and the 99 % ALM / 100 % LAB point is where the fitter
runs out of room: round a3 (18,330-18,375) did not fit at all, round a7 lost two seeds to LABs for +25 ALMs.

## 4. Tests

After each change (all of them on this tree; `tools/soc_check.sh quick` once at the end):

* the sound block, default (full) build: `tools/run_top.sh 1 10` (10 seeds equal), `run_chan.sh 1 10 3000`, `run_reg.sh 1 10`,
  `run_dsp.sh 1 10`, `run_mix.sh 1 10`, `make top_sdr` seeds 1-4 (the sound RAM behind the SDRAM controller): all equal;
* the cut builds against the same models with the cut features switched off in them: `make top_nofx`, `make chan_cut`, `make top_cut`
  (seeds 1-10 equal);
* mutations: `top_mutations.txt` 20 of 20 caught (one pattern adapted for the sweep's end), `chan_mutations.txt` all 107 caught on the full
  build (the cut macros sit in `ifdef` regions the full build keeps); the CPU's and the ARM7's are untouched;
* the GPU: `tb_isp` at L = 1, 2 and 4 (seeds 1-10, plain and `+chase=1`), `tb_gpu` `+ta=1` and `+walker=1` at L = 2 (default) and
  with `-GL=1`, and with `-GYUV=2 -GL=1 -DYUV2` (the stub's counts and interrupts checked), `tb_tex` with `YUV=2` (only YUV422
  texels differ), the two `gpu_mutations.txt` lines that touch the changed text (both caught);
* `tools/sys_smoke.sh "1 2 3"` (smoke part E exercises the sound block through the real bus): PASS, after every RTL change;
  `tools/regress.sh quick` both FIPR_SER (the CPU is untouched): PASS; `sim/mem` `make resamp` (the 44.1 -> 48 kHz resampler): PASS;
* `tools/mut_patterns.py`: five patterns not found (`dcache_no_write_through`, `vmem_last_beat`, `vmem_line_length`,
  `sys_flash_wr_base`, `g1_dma_length`) are the same on the base commit `fbc7d6e`: not from this work.

(`tools/sys_smoke.sh 1 2 3` as three arguments runs seed 1 only; the seeds are one quoted argument.)

## 5. What is wired and what is not verified in the audio path

* Wired end to end: `aica_top` (`smp_valid`, `out_l`, `out_r`: the channels' two sums, 44,100 Hz exactly: 100 MHz x 441 / 15,625 /
  64) -> `dc_top` `aud_*` -> `dc_resamp` (linear interpolation to 48 kHz, bench passes) -> MIRLO64's audio FIFO and I2S (`audio.sv`,
  `sound_i2s.sv`), which `core_top` starts once 256 samples are queued. The sound RAM is in the SDRAM (`snd_*` -> `dc_sdram`).
* Not verified: anything on the board (no bitstream was installed and none of these builds is clean); a game's sound driver (the
  tests are the models' and the smoke test's); the resampler's constants assume 2,267 clocks a sample (44,111 Hz), the block makes
  2,267.57 (0.025 % apart: the interpolation phase saturates, inaudible); the open item of docs/aica.md 3.6 and docs/remaining.md 1:
  with the sound RAM on the SDRAM every channel waits about 10 clocks for its sample, so a pass of more than about 50 busy
  channels no longer fits the 2,267 clocks of a sample (a sample would come late); typical music uses fewer.

## 6. Second phase: shortening the paths that fail (rounds b1-b5)

The first phase ended with 12 seeds that fitted and none that closed; the failing paths were the console's. This phase merges
`aica` (the drive's status after a command; later the default of the Pocket build ISP: L = 2 with the translucent layers) and
takes the paths one class at a time, each fix a separate commit, each checked against the module's bench and mutations, the
smoke test (`tools/sys_smoke.sh "1 2 3"`) and, for the CPU, `tools/regress.sh quick` with both FIPR_SER. The failing endpoints of
each round were read with `quartus_sta` on the kept fit databases (`report_timing -npaths 600 -nworst 1`, slow 85 C and 0 C).

| Class (worst slack seen) | Fix | Commit subject |
|---|---|---|
| `dcache` / `rd_busy` -> `rd_uses_reg` (-0.25 .. -0.68, three seeds of four) | the register read gets a state of its own (`R_PVR0`): the flag is decided from registers alone, one clock more for a PVR register read | dc_top: the register read gets a state of its own |
| `dc_g1` `gd_lend` -> `g` (-0.12) | the compare with the DMA length is registered, read in the second clock of `G_DB` | dc_g1: the compare ... is registered |
| `rs_t` / `xs` -> `fl.*` (-0.08 .. -0.44) | the identity read's exit takes `xs == X_IDLE` (the same value as `ext_rd_ready` there) | dc_sys, dc_onchip, dc_hstore, dc_dma |
| `pbw_a` -> `pctra`, `pbr_a` -> `rq_hr`, `pbr_h` -> `g1.intrq` (-0.79 .. -0.17) | the peripheral bus' reads decode from the read register, the writes from the write register (the muxed `pb_addr` was in front of both) | same, and dc_sys: the GD-ROM unit's strobes |
| `isp_tile` `cst` / `issuing` -> `m0_a1` (-0.10) | `k` is 0 whenever nothing is issued: the first product step needs no select on `start` | isp_tile: k is 0 |
| front end `F_MREQ`, `fbread room_l`, `olw cmd_v` -> `dc_top.rs` / `olw st` (-0.3 .. -0.84) | the read channel keeps its choice of source in a register and presents that source's own live request; only the walker's request can be taken back | gpu_top: the read channel ... |
| `ib0.pb` / `e.pw1` -> `stall` -> `iss` -> `qc`, `dq_*`, `fpc` (-0.25 .. -1.3) | the load-use hazard is a register decided a clock ahead (a simulation check compares it with the direct compare every clock); the parts of the other hazards that depend on the micro-op alone are formed at decode | sh4_core (two commits) |
| `dc_sdram` `s_addr_q` -> `wr_q` / `pre_q` / `open` (-0.28) | the sound lane's row compare is a register formed from the next values | dc_sdram: the sound lane's row compare |
| `dc_sdram` `dq_q` -> the sound CPU's register file, instruction register, the channels (-0.27 .. -0.96) | the sound block's answer and word leave `dc_sdram` through registers of their own: a sound access takes a clock more | dc_sdram: the sound block's answer |
| `arm7_core` pre-read of the registers from the SDRAM's word | the registers an instruction names are read in `S_PD` from the instruction register | arm7_core |
| `aica_top` `c_addr` -> `aica_reg` `rdata` (-0.06) | the read word is selected from address flags registered in the request's first clock | aica_reg |

Not touched: `gpu_ta` `r7` -> `fixv` -> `creg` / `sr_wd` (the microcode's result stage, a write one stage later would change the
sequencer's hazards), the texel cache's tag RAM -> hit -> `rd`, `fp` and `fma` internal paths, `icache` tags -> `dq_ir` (the
bypass of the first halfword; removing it costs a clock on every fetch after a redirect), the audio FIFO's gray-code crossing
(the framework's `dcfifo`, -0.40 in one seed).

Round results (same seeds 1-4 each round; **b1-b4 were built with `ISP_NOSORT=1` in `router_ns.qsf`, that is without the translucent and
punch-through layers, which the user has since removed from the baseline: they are references for the path work only**):

| Round | What | ALMs | Worst slack per seed (ns) |
|---|---|---|---|
| b1 | merge of `aica` only | - | -0.305 / -1.308 / -0.789 / -0.471 |
| b2 | + register read, g1 compare, bus ports, `k`, read channel, load-use register | 18,239 / 18,240 / 18,221 / 18,240 | -0.839 / -0.757 / -0.505 / -0.302 |
| b3 | + walker-only withdraw | 18,236 / 18,221 / 18,219 / 18,247 | -0.279 / -0.045 / -0.400 / -0.401 |
| b4 | + decode-time hazard flags, sound lane row compare, ARM pre-read in S_PD, `aica_reg` flags (1,848 / 1,845 / 1,848 / 1,847 LABs) | 18,197 / 18,221 / 18,241 / 18,238 | -0.957 / -0.187 / **+0.005 (seed 3: all 16 analyses >= 0, with `ISP_NOSORT`)** / -0.410 |

Rounds with the ISP as the Pocket build now has it (no `ISP_NOSORT`: translucent and punch-through layers kept; ISP at L = 1, my cut 6,
against the default L = 2):

| Round | RTL | ALMs | LABs needed (device 1,848) | Result |
|---|---|---|---|---|
| b5 (seeds 1-4) | HEAD after the merge of `aica` | 18,366 / 18,312 / 18,341 / 18,350 | 1,859 / 1,849 / 1,852 / 1,857 | does not fit |
| b6 (seeds 5-8) | same | 18,348 / 18,298 / 18,359 / 18,374 | 1,854 / 1,849 / 1,854 / 1,856 | does not fit |

The layers cost about +165 ALMs at L = 1 (measured by synthesis: `gpu_top` 11,188 -> 11,454 ALUT with `AUTOSORT`); at L = 2 with the layers
it would be another +440. With them the design is 50-130 ALMs above the point where the fitter still finds room (the fits of rounds a5-a8
and b2-b4, 18,200-18,260 ALMs, all had 1,845-1,848 LABs). **The one clean seed of this work is b4 seed 3 (worst of the 16 analyses +0.005 ns,
18,241 ALMs, 1,848 LABs), built with `ISP_NOSORT`: it is not a build that shows a game.** What is left to fit the layers, measured: the
G2 DMA channel (`dc_dma` 510 -> 325 ALUT without it, but games that load the sound RAM by DMA would stop), the registered row compare and read
ports added here cost about 40 ALMs together; smaller candidates (noise voices -13 ALUT, the 888 read-out, the sample-and-hold resampler
-65 ALMs with audible images, `MUL` in the ARM7 -37 ALMs) do not reach the 130 needed together without a visible loss.

### Third phase: the layers kept, cuts 8-10, more paths (rounds c1-c4; L = 1 with autosort, no `ISP_NOSORT`)

Cuts 8-10 (888 packed read-out, noise voices, the sample-and-hold resampler) took about 120 ALMs off the design of b5/b6 and every seed fits again.
More paths were shortened: the head of the write queue carries its address class (`dc_top` / `dc_sys`), SHAD / SHLD's hazard flag is decoded from the opcode,
the code-book address of the texel cache is an 8-bit add and a select, the ARM7's condition is registered in `S_PD`.

| Round | Seeds | ALMs | Worst slack (ns) | What failed (examples) |
|---|---|---|---|---|
| c1 (cuts 8-10) | 1-4 | 18,242 / 18,241 / 18,269 / 18,277 | -0.145 / -0.298 / -0.440 / -0.348 | ISP candidate RAM -> `s4_bet`, `ib0.h_shd`, `h.t` -> `h.a`, FPU `lv` -> `fma in1` |
| c2 (+ write-queue class, flat SHAD flag) | 1-4 | 18,294 / 18,318 / 18,286 / 18,2xx | seeds 1-3 do not fit (1,851-1,852 LABs); seed 4 -0.280 | texel cache data RAM -> `w4` |
| c3 (+ code-book add) | 1-4 | 18,252 / 18,259 / 18,233 / 18,277 | -0.842 / -0.507 / -0.657 / -0.361 | ARM7 `ir` -> `rb`, `rs_t` -> `out_d`, `e.v` -> `qc`, front end -> walker |
| c4 (+ ARM7 condition register) | 5-8 | 18,243 / 18,236 / 18,234 / 18,211 | -0.347 / -0.689 / -0.189 / -0.203 | not analysed (no round left) |

**No seed with the layers has closed.** The difference of +-40 ALMs from one RTL change to the next (register duplication, placement) is as large as the margin
to the LAB limit: c2's three failures to fit came with a 40-ALM rise that no entity of the fit report explains. The only clean seed of the work stays b4 seed 3
(with `ISP_NOSORT`).

### Fourth phase: CPU and GPU paths, seeds 9 onwards (rounds d1-d5; layers kept, L = 1)

Each round uses seeds not used before. Fixes of this phase (each a commit with its bench and mutations): the return register of `dc_top` selects with
one-hot flags of the read's target (`rt1`); the walker waits for its buffer before it asks, so no source takes a request back (`gpu_olw`, `gpu_top`);
the write queue's head target as one-hot flags (`h.t1`) with its address class; the read's address class likewise (`rs_pc`); the GD-ROM unit's opcode
as one-hot flags; the texel cache's K3 format as one-hot flags.

| Round | RTL | Seeds | ALMs | Worst slack (ns) |
|---|---|---|---|---|
| d1 | HEAD of phase 3 (c4) | 9-12 | 18,200 / 18,254 / 18,225 / 18,245 | -0.557 / -0.142 / -0.278 / -0.545 |
| d2 | + `rt1`, walker waits for its buffer | 13-16 | 18,207 / 18,225 / 18,227 / 18,228 | -0.341 / -0.345 / -0.435 / -0.509 |
| d3 | + `h.t1`, GD-ROM opcode flags | 17-20 | 18,168 / 18,224 / 18,196 / 18,203 | -0.344 / -0.106 / -0.584 / -0.289 |
| d4 | + read class (`rs_pc`), tcache K3 flags | 21-24 | 18,193 / 18,129 / 18,226 / 18,183 | -0.323 / -0.226 / -0.310 / -0.275 |
| d5 | + RAM/EXT/VRAM requests on `rt1`, `rd_own` flags | 25-28 | 18,167 / 18,154 / 18,181 / 18,159 | -0.398 / -0.129 / -0.325 / -0.113 |

No seed with layers closed in this phase (worst slack between -0.106 and -0.584 ns, 5 to 63 failing endpoints; every seed fits, 18,129-18,254 ALMs). The remaining classes change from seed to seed: the CPU issue cone (`e.v`, `ib0.pb` -> `qc`), the FPU (`fma`), the texel cache tag -> `rd`, the shading pipeline `s6_p` -> `s7_col`, the write queue -> multiplier enable, the sound lane of the SDRAM controller.

### Fifth phase: rounds d6 and d7, the first clean seeds with the layers

Fixes of this phase (each its own commit, with its tests): the SHAD / SHLD hazard flag is the second micro-op's only (the flat decode had also
stalled the first micro-op, A_SHPRE; the simulation check now covers sequenced micro-ops), the same hazard's compares against MEM's load port and
EX's write port are registers made a clock ahead (`ib0.pb -> qc`), `tsp_shade.fin()` is an 8-bit add with the carry `p[7]` (`s6_p -> s7_col`), the
read's address is decoded for each of the CPU's two sources apart and the decoded fields selected by the arbiter's grant (`rd_busy -> rt1`),
`h_v` (the write queue's head valid) and the memories' read requests (`rs == R_REQ && target`) are registers of their own. Each has a simulation
check where it replaces a combinational value; the test `tests/asm/shad_haz.S` covers the shift amount produced just before a SHAD / SHLD.

| Round | RTL | Seeds | ALMs | Worst slack (ns) |
|---|---|---|---|---|
| d6 | + `tsp_shade.fin`, SHAD hazard flag fix and registers | 29-32 | 18,164 / 18,175 / 18,184 / 18,228 | -0.416 / -0.574 / -0.022 / -0.454 |
| d7 | + split read decode, `h_v`, read request registers | 33-36 | 18,171 / 18,170 / 18,211 / 18,165 | **+0.100** / **+0.072** / -0.392 / -0.078 |

Seeds 33 and 34 of d7 close all 16 analyses (setup +0.124 / +0.096, hold +0.100 / +0.072, recovery, removal and pulse width positive) with the
real sound block, the layers (L = 1 with the autosort, no ISP_NOSORT) and every cut that is on by default in `tools/pocket_build.sh`:
`AICA_NOFILT`, `AICA_NONOISE`, `AICA_NOLFO` (no filter, no noise voices, no LFO), `GPU_NO888P`, `AUD_HOLD` (the resampler holds the newest sample),
`GPU_NOYUV`, `ISP_L1` (one pixel a clock) and `GPU_NOMODVOL` (no modifier volumes). The router options of the rounds (`ROUTER_TIMING_OPTIMIZATION_LEVEL
MAXIMUM`, `ROUTER_EFFORT_MULTIPLIER 3.0`) were on. RTL: branch `audio` at 2445da4.

Clean seeds (kept): `pocket_d7_s33` and `pocket_d7_s34` in the scratch area of the audio work (`.../scratchpad/audio/`), each with
`project/output_files/dreamcast.rbf`, `dreamcast.fit.summary` and `project/sta.log`.

