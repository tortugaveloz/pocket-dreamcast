# The rewritten GPU in the shipping SoC, and a seed sweep (branch `gpu-soc`, 2026-12-15)

User order (2026-12-15): integrate the GPU work of `gpu-new` into the SoC and sweep seeds; as soon as one seed closes, report it. The sweep was stopped by the user after 26 seeds of the final GPU
("one closing seed is enough": 5 of 26 closed; seeds 3127-3129 were running and were killed, they are not in the table).

## 1. What is integrated

* `rtl/gpu/{gpu_fbread,gpu_ta,gpu_top,isp_tile,gpu_sdpram_be,tsp_front,tsp_tcache}.sv` are the files of branch `gpu-new` **c00846e9** (copied from `rtl/gpun/`, which is kept as it is so that a later `gpu-new` can be copied the same way).
  Ports of every module are those of v0.2 (checked: the module headers are identical but for the new parameter `NL` of `tsp_tcache`, default 2, macro `TC_NL`); the macros of the shipping SoC (`TA_SPILL`, `CDDA`, `PADS*`, `TRIG_BIN`, `FPUSHARE`, `FPUOV`) are honoured as before
  (the `ifdef` sets of the old and new files are the same, apart from `NO_CUTS`, which `gpu_top` no longer has: it is not a shipping macro). **`TC_BLK` stays off, `NL` is the default 2.**
* `gpu_sdpram_be.sv` is a new file: `pocket_build.sh` takes `rtl/gpu/*.sv`, so the project needs no list; the Verilator list `GPU` of `sim/soc/Makefile` got it.
* The first integration (commit dc329740, the snapshot **c7a5618b**: only the five files, no `tsp_*`) was measured first; the final one is 39354a93.
* Tools: `tools/gpusoc_sweep.sh` (the sweep driver), `tools/gpusoc_table.py` (the tables below).

## 2. Simulation, old (v0.2) GPU against the new one, whole SoC (`sim/soc` `make snap`, macros `TA_SPILL CDDA`, `tools/jsr_bench.sh`, 50 M clocks; ChuChu 30 M)

| | v0.2 GPU | c7a5618b | c00846e9 (final) |
|---|---|---|---|
| JSR attract, snapshots 5 / 9 / 13, pictures a second | 9.99 / 9.46 / 10.42 (mean 9.99) | same | **same** (9.99; the rate is the CPU build phase, 90.2 ms, and the V-blank grid) |
| JSR render, snapshot 5 (4 pictures), clocks | 4.33 / 4.48 / 4.54 / 4.49 M | -7.2 .. -8.8 % | **-5.8 .. -7.6 %** |
| JSR render, snapshot 9 (first picture 3,325,708) | 3.33 / 3.43 / 3.58 / 3.69 M | -6.4 .. -7.1 % | **-5.1 .. -5.9 %** (3,129,890) |
| JSR render, snapshot 13 | 5.75 / 5.73 / 5.65 / 5.69 M | -2.8 .. -3.5 % | **-1.9 .. -2.2 %** |
| ChuChu stage 1 (snap60), pictures a second | 19.99 | 19.99 | **19.99** (render 4.70 M -> 4.68 M, -0.35 .. -0.53 %) |
| video memory (whole 8 MiB) | | | **byte-identical**: JSR snapshot 9 after the first picture (14 M clocks), ChuChu snap60 after the first picture (8.3 M clocks), BIOS 60 M clocks (the BIOS sim does not draw: 0 video-memory reads / writes, only the CPU / SoC side) |

(The final GPU is a little slower than the c7a5618b snapshot on JSR: the narrower texel cache, NL = 2; it is faster than v0.2 everywhere.) The picture rate does not change because JSR and ChuChu are CPU-bound, the render runs behind the next picture's build.
`tools/soc_smoke.sh` (NO_CUTS + VGA480 build) fails with **both** GPUs in the same way (22,023 / 35,043 bytes differ, the same cycle counts): a stale test, not a regression. Raw logs: `study/gpu-soc/sim/` (events of every run).

## 3. Area (whole SoC, the release fit of `tools/nightly.env`, harness-free)

| GPU | seeds | ALM (mean, range) | M10K | DSP |
|---|---|---|---|---|
| v0.2 (baseline, seed 1321 / 1455) | | 18,227 / 18,112 (98-99 %) | 288-290 | 59 |
| c7a5618b | 18 | 18,203 (18,142 - 18,245) | 290 | 59 |
| **c00846e9 (final)** | 26 | **17,552 (17,513 - 17,598), 95 %** | **280** | 59 |

The final GPU saves about **650 ALM** in the whole SoC against the v0.2 fits (the harness said 484 for the GPU alone; the whole-SoC gain is larger, the fit settings differ).

## 4. The sweep (the project's own flow)

`tools/gpusoc_sweep.sh`: CPU as the mapped netlist of `tools/cpu_vqm.sh` (macros `FPUSHARE FPUOV`), `tools/pocket_build.sh` with `MACROS` and `QSF_LINES` of `tools/nightly.env` (`CDDA TA_SPILL PADS=4 PADS_SHARE PADS_PULL PADS_A TRIG_BIN`, `OPTIMIZATION_TECHNIQUE AREA`)
and the router options of `tools/pocket_batch.sh` (`ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM`, `ROUTER_EFFORT_MULTIPLIER 3.0`), Quartus 25.1 Standard. A seed **closes** when the 16 analyses (setup, hold, recovery, removal, minimum pulse width in slow 85C / slow 0C / fast 85C / fast 0C) are all >= 0.
4 fits at a time (fewer when the machine was full); one fit takes 20-30 minutes.

**Results: closure of the final GPU 5 of 26 (19 %): seeds 3107, 3109, 3110, 3114, 3122** (the snapshot c7a5618b: 0 of 18, mean worst slack -0.46 ns; the v0.2 build closed about 1 seed in 30 with the sources of the day).
The final GPU's mean worst slack is -0.21 ns (median -0.22). Seeds 3127, 3128, 3129 were running when the sweep was stopped: **stopped, not finished** (no result; 3101-3126 are all the seeds that ran to the end).

| closing seed | ALM | worst setup | worst hold | min pulse | where |
|---|---|---|---|---|---|
| 3107 | 17,585 | +0.117 (slow 0C) | +0.114 (fast 0C) | +0.500 | `/tmp/pocket-dreamcast/gpusoc_keep/h_s3107`, kit `kit_h_s3107`; also `~/pocket-kits/gpusoc_s3107_{fit,kit}` |
| 3109 | 17,522 | +0.139 | +0.020 | +0.500 | `h_s3109`, `kit_h_s3109`; `~/pocket-kits/gpusoc_s3109_*` |
| 3110 | 17,573 | +0.077 | +0.121 | +0.500 | `h_s3110`, `kit_h_s3110`; `~/pocket-kits/gpusoc_s3110_*` |
| 3114 | 17,550 | +0.030 | +0.037 | +0.500 | `h_s3114`, `kit_h_s3114`; `~/pocket-kits/gpusoc_s3114_*` |
| 3122 | 17,532 | +0.009 | +0.076 | +0.500 | `h_s3122`, `kit_h_s3122` (not in `~/pocket-kits`) |

Every closing seed's `output_files` (`dreamcast.rbf`, `.sof`, fit / sta / map reports), `sta.log`, `fit.log`, `syn.log`, `dreamcast.qsf` are in `/tmp/pocket-dreamcast/gpusoc_keep/h_s<seed>/`; the kit directories (`tools/pocket_kit.sh`, `dreamcast.rev`) are `kit_h_s<seed>` next to them. Nothing was put on the SD card.
Per-seed reports (sta.log, fit / map / sta summaries) of every seed: `study/gpu-soc/sweep_final/seeds/s<seed>/` and `study/gpu-soc/sweep_snapshot/seeds/` (snapshot); the tables as tsv: `study/gpu-soc/sweep_final/summary.tsv`.
The best margin is seed 3107 (+0.114 ns over all analyses); the sources of every fit are commit 39354a93 (RTL unchanged afterwards).

**Reproduce the best seed** (from a checkout of branch `gpu-soc` at 39354a93 or a descendant with the same RTL):
```
. tools/env.sh; set -a; . tools/nightly.env; set +a
DC_SCRATCH=/tmp/x/vqm tools/cpu_vqm.sh /tmp/x/vqm/sh4_cpu.vqm          # CPU_MACROS from nightly.env
CPU_VQM=/tmp/x/vqm/sh4_cpu.vqm DC_SCRATCH=/tmp/x tools/gpusoc_sweep.sh h 1 3107
# the same by hand: CPU_VQM=... EXTRA_QSF=<router.qsf> MACROS="$MACROS" tools/pocket_build.sh 3107 h
```

### 4.1 Final GPU, seeds 3101-3126 (c00846e9)

| seed | ALM | M10K | DSP | regs | setup slow85 | setup slow0 | hold min (4 corners) | min pulse | worst of all | closed |
|---|---|---|---|---|---|---|---|---|---|---|
| 3101 | 17513 | 280 | 59 | 21785 | -0.454 | -0.403 | +0.096 | +0.500 | -0.454 | no |
| 3102 | 17526 | 280 | 59 | 21860 | +0.129 | -0.129 | +0.118 | +0.500 | -0.129 | no |
| 3103 | 17559 | 280 | 59 | 21790 | -0.412 | -0.306 | +0.023 | +0.500 | -0.412 | no |
| 3104 | 17535 | 280 | 59 | 21881 | -0.196 | -0.001 | +0.048 | +0.500 | -0.196 | no |
| 3105 | 17598 | 280 | 59 | 21595 | -0.462 | -0.406 | +0.019 | +0.500 | -0.462 | no |
| 3106 | 17523 | 280 | 59 | 21838 | -0.247 | -0.132 | +0.100 | +0.500 | -0.247 | no |
| 3107 | 17585 | 280 | 59 | 21878 | +0.196 | +0.117 | +0.114 | +0.500 | +0.114 | **yes** |
| 3108 | 17566 | 280 | 59 | 21860 | -0.084 | -0.312 | +0.100 | +0.500 | -0.312 | no |
| 3109 | 17522 | 280 | 59 | 21863 | +0.197 | +0.139 | +0.020 | +0.500 | +0.020 | **yes** |
| 3110 | 17573 | 280 | 59 | 21868 | +0.142 | +0.077 | +0.121 | +0.500 | +0.077 | **yes** |
| 3111 | 17533 | 280 | 59 | 21905 | -0.238 | -0.240 | +0.023 | +0.500 | -0.240 | no |
| 3112 | 17589 | 280 | 59 | 21838 | -0.345 | -0.115 | +0.022 | +0.500 | -0.345 | no |
| 3113 | 17572 | 280 | 59 | 21539 | -0.245 | -0.069 | +0.121 | +0.500 | -0.245 | no |
| 3114 | 17550 | 280 | 59 | 21869 | +0.030 | +0.036 | +0.037 | +0.500 | +0.030 | **yes** |
| 3115 | 17535 | 280 | 59 | 21915 | -0.493 | -0.560 | +0.079 | +0.500 | -0.560 | no |
| 3116 | 17548 | 280 | 59 | 21902 | +0.197 | -0.004 | +0.113 | +0.500 | -0.004 | no |
| 3117 | 17575 | 280 | 59 | 21480 | -0.264 | -0.374 | +0.073 | +0.500 | -0.374 | no |
| 3118 | 17554 | 280 | 59 | 21903 | -0.516 | -0.265 | +0.095 | +0.500 | -0.516 | no |
| 3119 | 17544 | 280 | 59 | 21919 | -0.381 | -0.001 | +0.021 | +0.500 | -0.381 | no |
| 3120 | 17514 | 280 | 59 | 21867 | -0.309 | -0.231 | +0.019 | +0.500 | -0.309 | no |
| 3121 | 17584 | 280 | 59 | 21846 | +0.171 | +0.082 | -0.023 | +0.500 | -0.023 | no |
| 3122 | 17532 | 280 | 59 | 21888 | +0.093 | +0.009 | +0.076 | +0.500 | +0.009 | **yes** |
| 3123 | 17555 | 280 | 59 | 21850 | -0.105 | -0.090 | +0.068 | +0.500 | -0.105 | no |
| 3124 | 17568 | 280 | 59 | 21561 | -0.191 | -0.197 | +0.022 | +0.500 | -0.197 | no |
| 3125 | 17541 | 280 | 59 | 21845 | -0.058 | -0.158 | +0.117 | +0.500 | -0.158 | no |
| 3126 | 17564 | 280 | 59 | 21573 | -0.084 | -0.153 | +0.119 | +0.500 | -0.153 | no |

26 seeds, 5 closed (19.2 %); ALM mean 17552 (min 17513, max 17598); worst slack mean -0.214, median -0.218, best +0.114, sd 0.189


### 4.2 Snapshot c7a5618b, seeds 3001-3018 (stopped when the final GPU arrived)

| seed | ALM | M10K | DSP | regs | setup slow85 | setup slow0 | hold min (4 corners) | min pulse | worst of all | closed |
|---|---|---|---|---|---|---|---|---|---|---|
| 3001 | 18214 | 290 | 59 | 22006 | -0.541 | -0.543 | +0.101 | +0.500 | -0.543 | no |
| 3002 | 18189 | 290 | 59 | 22021 | -0.374 | -0.425 | +0.016 | +0.500 | -0.425 | no |
| 3003 | 18191 | 290 | 59 | 22008 | -0.126 | -0.419 | +0.121 | +0.500 | -0.419 | no |
| 3004 | 18193 | 290 | 59 | 21940 | -0.596 | -0.594 | +0.026 | +0.500 | -0.596 | no |
| 3005 | 18206 | 290 | 59 | 21955 | -0.477 | -0.566 | +0.110 | +0.500 | -0.566 | no |
| 3006 | 18205 | 290 | 59 | 22027 | -0.294 | -0.409 | +0.031 | +0.500 | -0.409 | no |
| 3007 | 18194 | 290 | 59 | 22055 | -0.297 | -0.137 | +0.100 | +0.500 | -0.297 | no |
| 3008 | 18142 | 290 | 59 | 22044 | -0.609 | -0.117 | +0.060 | +0.500 | -0.609 | no |
| 3009 | 18189 | 290 | 59 | 21973 | -0.448 | -0.260 | +0.046 | +0.500 | -0.448 | no |
| 3010 | 18214 | 290 | 59 | 22032 | -0.599 | -0.829 | +0.069 | +0.500 | -0.829 | no |
| 3011 | 18206 | 290 | 59 | 22033 | -0.080 | +0.078 | +0.059 | +0.500 | -0.080 | no |
| 3012 | 18229 | 290 | 59 | 22006 | -0.336 | +0.046 | +0.100 | +0.500 | -0.336 | no |
| 3013 | 18181 | 290 | 59 | 22022 | -0.411 | -0.538 | +0.006 | +0.500 | -0.538 | no |
| 3014 | 18188 | 290 | 59 | 22037 | -0.294 | -0.259 | +0.104 | +0.500 | -0.294 | no |
| 3015 | 18245 | 290 | 59 | 22035 | -0.191 | -0.291 | +0.049 | +0.500 | -0.291 | no |
| 3016 | 18198 | 290 | 59 | 22069 | -0.511 | -0.070 | +0.114 | +0.500 | -0.511 | no |
| 3017 | 18225 | 290 | 59 | 21977 | -0.491 | -0.523 | +0.121 | +0.500 | -0.523 | no |
| 3018 | 18243 | 290 | 59 | 22010 | -0.451 | -0.491 | +0.065 | +0.500 | -0.491 | no |

18 seeds, 0 closed (0.0 %); ALM mean 18203 (min 18142, max 18245); worst slack mean -0.456, median -0.470, best -0.080, sd 0.159


Columns: setup of the two slow corners, the worst hold and the worst minimum pulse over the four corners; the fast corners' setup slack is always above +4.4 ns.

## 5. Notes

* A fit in this flow is a lottery with a spread of 0.19 ns (sd) around -0.2 ns; the GPU's critical paths are not the limit here (the TA's scratch RAM path is the block's own limit, alone it closes 100 MHz with +0.7 ns).
* Machine rules were kept: at most 4 fits of this work at a time, fewer when the machine had 10 distinct fits (the sweep driver counts the work areas by the cwd of the `quartus_*` processes and ignores deleted ones).
