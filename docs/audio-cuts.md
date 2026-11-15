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
