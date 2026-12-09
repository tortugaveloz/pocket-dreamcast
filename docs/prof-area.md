# Full audio on top of the merged speed-ups (branch `prof-area`, 2026-12-09)

Goal (coordinator, from tortuga): the merged tree `prof-merge` (CPU side `prof-cpu` + SoC side `prof-soc`, built without audio: 10.84 pictures/s in the JSR bench, build phase 82.0 ms)
with the release's sound block (no `NO_AUDIO`; cuts `AICA_NOFILT` / `AICA_NONOISE` / `AUD_HOLD` / `AICA_NOLFO` as `tools/nightly.env`) must fit the 5CEBA4 and close timing at the one 100 MHz clock,
losing as little speed as possible. No CPU clock increase. All figures below are measured unless the text says estimate.

## 1. Where the merged tree stands with the sound back

Whole-system fits, `tools/prof_fit.sh` (the release recipe of `tools/nightly.env`, the CPU as the netlist of `tools/cpu_vqm.sh`, router effort as the release), `AUDIO=1`:

| tree | combinational ALUTs (synthesis) | fit |
|---|---|---|
| release (`prof`, full audio) | 27,458 | seed 841: 18,272 ALMs, +0.112 ns (the kit of v0.1) |
| merged, full audio, `SDR_SB` (au1) | 27,838 | seeds 8201 / 8202: **18,651 / 18,621 ALMs (101 %), 1,887 LABs needed of 1,848: does not fit** |
| merged, no audio, `SDR_SB` (mg1, the coordinator's) | 26,736 | 18,012 - 18,081 ALMs, -0.32 .. -0.52 ns |

The sound block is **+1,102 ALUTs, about +630 ALMs** (`aica_chan` 979, `dc_resamp` 67, `aica_reg` +21, glue). The fitter's LAB count, not the ALM figure, is what stops a fit: at 99 % of the ALMs the
LAB packing needs 1,849 - 1,887 LABs. Even the release's own ALUT count is on the edge (below).

## 2. What each speed-up costs, in area and in picture rate

Synthesis of the whole build, full audio, one macro changed (`tools/area_prof.sh`; a build from the sources, so the CPU's entities show), against the merged tree with `SDR_SB`; the bench is
`tools/jsr_bench.sh` (five snapshots, 50 M clocks each, `NO_AUDIO=1`, build phase = the continuous figure; all of them 10.84 pictures/s except where it says otherwise):

| speed-up (macro that removes it) | ALUTs | build phase without it | pictures/s without it |
|---|---|---|---|
| everything on (the merged tree) | 27,838 | 82.0 ms | 10.84 |
| FDIV two bits a clock (`NODIV4`) | -135 | 83.8 (+1.8) | 10.84 |
| FP loads pass FIPR / FTRV (`NOFPUOV`) | -15 | 82.7 (+0.7) | 10.84 |
| PREF prefetch (`NOPREF`) | -103 | 83.5 (+1.5) | 10.84 |
| SDRAM stream buffers (`SDR_SB` off) | -167 | 83.1 (+1.1) | 10.84 |
| `SDR_SB` and `NODIV4` | -302 | 84.8 (+2.8) | 10.84 |
| DMA ring and the second read in flight (`NODMARING NOBMUX2`) | about -50 ALUTs, -141 registers | 90.9 (+8.9) | **10.31** |

The 17 pictures of the bench keep their V-blank counts when `SDR_SB` and `NODIV4` go, so the bench rate does not move; the build phase does (+3.4 %), and over a wider set of scenes the mean
rate falls by about that much (a picture's time is quantised in 16.7 ms steps, its mean over scenes is not). The ring is by far the best speed per area.
