# Keeping the CPU's placement between fits (branch cpu-keep, 2026-12-11)

Question: can the timing closure of the complete Pocket core (18,0xx - 18,3xx of 18,480 ALMs, one 100 MHz clock) be made less of a seed lottery by reusing the
CPU's placement and routing of a fit that closed? Tried with Quartus Standard 25.1 (`~/altera_std`, licence `~/LR-217485_License.dat`) on the tree of `night-full3`
(CPU = `tools/cpu_vqm.sh` netlist with `FPUSHARE FPUOV`; macros `CDDA TA_SPILL PADS=4 PADS_SHARE PADS_PULL PADS_A TRIG_BIN ISP_HOLD`; `OPTIMIZATION_TECHNIQUE AREA`, router x3).

## Result in one paragraph

No. Preserving the CPU works technically (post-fit partition, the CPU's internal paths are bit-identical in every seed) but it makes the rest of the design
fit worse: 0 of 7 seeds with the CPU preserved reach -0.05 (worst -0.27 .. -1.24) against 2 of 6 clean seeds (+0.10, +0.05) of the same configuration without partitions.
With the complete configuration (`CDDA`) the partitioned design does not even pass the fitter's LAB check (needs 1,853 - 1,856 LABs, the device has 1,848).
The cheaper variants (back-annotated placement of the CPU, LogicLock region, Standard-only fitter options, physical synthesis, per-entity technique) do not help either,
and the Standard edition gives exactly the same fit as Lite for the same settings. What does move the closure probability is the area: see "What the numbers say".

## 1. Standard against Lite: identical

Seed 504 of the complete configuration (`tools/prof_fit.sh`, `MACROS_ADD="CDDA TA_SPILL PADS=4 PADS_SHARE PADS_PULL PADS_A TRIG_BIN ISP_HOLD"`, `VQM_REUSE` = the nightly's `/tmp/dc-night-vqm-o1/sh4_cpu.vqm`):
Lite 18,079 ALMs, worst setup -0.077; Standard 18,079 ALMs, worst setup -0.077, the same four slack numbers of the four analyses (-0.077 / +0.096 / +4.847 / +5.389) and the same failing paths.
Use either edition for seed sweeps. A project compiled by Lite cannot be opened by the Standard tools and the other way round for `quartus_sta -t` (the db is not compatible): use the edition that fitted.

## 2. Design partition with the CPU preserved (Standard only)

Mechanics (all in this branch):

* The CPU (`dc_top:u_top|sh4_cpu:u_cpu`, the VQM) is a partition: `tools/cpu_keep_part.qsf` (instance `ic|u_dc|u_sys|u_top|u_cpu`, netlist type SOURCE for the first fit, `PARTITION_FITTER_PRESERVATION_LEVEL PLACEMENT_AND_ROUTING`).
  With partitions `quartus_cdb dreamcast --merge` must run before `quartus_fit` (`tools/pocket_build.sh` does it with `PARTITIONS=1`; error 11761 otherwise).
* Parent fit: `PARTITIONS=1 EXTRA_QSF=<router.qsf + tools/cpu_keep_part.qsf> tools/pocket_build.sh <seed> <tag>` (Standard `QUARTUS_BIN`). Its CPU placement is what is kept.
* Child fits: `tools/cpu_keep_reuse.sh <parent>/project <new dir> <seed>`: copies the parent (`cp -a`: the post-fit netlist is ignored with the warning 35010 "older than the synthesis netlist" if the
  time stamps are changed), sets the CPU partition to POST_FIT, new SEED, merge, fit, sta. The fit report then says `cpu: 100.00 % (13270 / 13270) Placement and Routing, Post-Fit`.
* `tools/cpu_keep_slack.tcl` (`quartus_sta -t` in the project directory) splits the worst setup slack (85 C and 0 C slow models) into cpu>cpu, cpu>rest, rest>cpu, rest>rest.
* An exported `.qxp` (`tools/cpu_keep_alone.sh`: the CPU alone, HIGH PERFORMANCE effort + physical synthesis, exported with routing; imported with `QXP_FILE`, `CPU_QXP=` in `tools/pocket_build.sh`)
  works as a flow, but (a) the CPU's SystemVerilog sources cannot be exported at all (error 142031, packages: only the VQM netlist can), (b) the CPU alone is spread over 725 LABs
  (5,809 ALMs, 8 ALMs per LAB) against ~570 LABs inside a full fit, and the full design then needs 1,941 LABs (1,848 exist): not usable. The CPU alone does reach +0.21 .. +0.48 ns at 10 ns
  (7 ns request: +0.44, 8 ns: -1.79 / -1.52 / -1.69, 9 ns: -0.64; so about +0.2 .. +0.5), a little better than the dense in-design CPU.

What it does:

| configuration (no `CDDA`, 18.0k ALMs) | seed | ALMs | worst setup | cpu>cpu 85C / 0C | cpu>rest | rest>rest 85C / 0C |
|---|---|---|---|---|---|---|
| parent (partition, source) | 701 | 18,128 | -0.389 | +0.220 / +0.167 | +0.616 | -0.389 / -0.330 |
| CPU preserved | 702 | 18,480 (see below) | -0.294 | +0.220 / +0.167 | +0.212 | -0.294 / -0.063 |
| CPU preserved | 703 | 18,480 | -0.734 | +0.215 / +0.167 | -0.734 | -0.199 / -0.148 |
| CPU preserved | 704 | 18,480 | -1.241 | +0.220 / +0.167 | -1.106 | -1.241 / -0.916 |
| CPU preserved | 705 | 18,480 | -0.529 | +0.220 / +0.165 | -0.413 | -0.529 / -0.217 |
| CPU preserved | 706 | 18,480 | -0.789 | +0.220 / +0.167 | +0.391 | -0.706 / -0.789 |
| CPU preserved | 707 | 18,480 | -0.266 | +0.220 / +0.167 | -0.239 | -0.266 / -0.232 |
| no partition (baseline) | 711 | 18,070 | -0.574 | -0.574 / -0.571 | +1.088 | -0.036 / -0.133 |
| no partition | 712 | 18,017 | -0.567 | +0.209 / +0.252 | +0.142 | -0.567 / -0.196 |
| no partition | 713 | 17,999 | -0.104 | -0.056 / -0.104 | +1.034 | +0.171 / +0.238 |
| no partition | 714 | 18,044 | **+0.102** | +0.223 / +0.268 | +0.109 | +0.102 / +0.187 |
| no partition | 715 | 17,827 | **+0.054** | +0.117 / +0.124 | +0.598 | +0.109 / +0.054 |
| no partition | 716 | 18,043 | -0.628 | -0.628 / -0.474 | +1.004 | +0.083 / -0.004 |

* The CPU's internal paths do not change between seeds (+0.220 / +0.167 in all six children, one at +0.215): the preservation is real, and a parent with a good CPU (+0.22 here, found at the first
  partitioned seed) gives that to every child.
* The cost is the rest of the design. A preserved post-fit partition keeps its LABs whole: the CPU is counted with 6,577 ALMs against ~5,550 in a dense fit, the report shows 18,480 of 18,480
  ALMs and 1,847 of 1,848 LABs, "estimate of ALMs unavailable" 1,145. The rest then has to be placed in what is left and fails worse than without the partition (rest>rest down to -1.24, and the
  CPU's outputs into the rest, e.g. the icache `a_addr` -> `rq_vram`, fail as well: cpu>rest down to -1.1). 0 of 7 against 2 of 6.
* Without any preservation, the partition boundary alone costs LABs: the complete configuration (`CDDA`) with the CPU as a plain SOURCE partition stops in the fitter's pre-check, seeds 507 / 801 / 802:
  "requires 1,853 / 1,856 / 1,853 LABs, the device has 1,848" (about 50 - 80 ALMs of room missing). The same configuration without `CDDA` (about the same ALMs) does pass (seed 701).
  So with the present area the flow only runs when the design is about 1 % smaller than the complete configuration.

## 3. Cheaper variants (Lite and Standard)

* **Back-annotated placement of the CPU** (`quartus_cdb dreamcast --back_annotate=lc` on a fit whose CPU was good: seed 507, cpu>cpu +0.072 / +0.148; `set_location_assignment` lines of the CPU only, 55,793 lines;
  works in Lite, the `lab` demotion type does not exist): the fitter refuses 96 assignments of registers merged into RAM / MLAB / DSP (`~I` nodes; `tools` loop removes them and refits). Registers + RAMs + DSPs only:
  "requires 1,888 LABs" (does not fit). All CPU cells (ALM level): fits with 18,480 ALMs reported (100 %), CPU slack -0.114 / -0.333 (not reproduced: the routing changes with the neighbours), rest>rest -0.351. Worse than free placement.
* **LogicLock region** (floating, auto size, the CPU instance only: `LL_ENABLED ON`, `LL_AUTO_SIZE ON`, `LL_STATE FLOATING`, `LL_MEMBER_OF` on `ic|u_dc|u_sys|u_top|u_cpu`; accepted, area unchanged): seed 711 -0.574 -> -0.039 (18,046 ALMs, cpu>cpu -0.039 / +0.122), seed 713 -0.104 -> -0.463 (18,017 ALMs, cpu>cpu -0.389 / -0.463). A different draw of the lottery, not a shift of it (mean worst slack -0.25 against -0.34 over the two seeds); the CPU-alone study (`docs/cpu-200mhz.md` of branch cpu200) found no gain either.
* **Fitter effort** (Standard): `PLACEMENT_EFFORT_MULTIPLIER 10`, `ROUTER_EFFORT_MULTIPLIER 10` at seed 504: 18,079 ALMs, worst -0.281 against -0.077 at x4 / x3 (noise, not a gain; `quartus/effort.qsf`'s options
  belong to the N64 project, the Dreamcast project has `ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM` / `ROUTER_EFFORT_MULTIPLIER 3.0` from `tools/pocket_batch.sh` and `PLACEMENT_EFFORT_MULTIPLIER 4.0` in its qsf, in both editions).
* **Physical synthesis** (`PHYSICAL_SYNTHESIS_COMBO_LOGIC` + `REGISTER_DUPLICATION` + `REGISTER_RETIMING`): the fitter stops, 1,895 LABs required (+47 LABs). Retiming alone: 1,863 LABs. Not usable at this fill.
* **Per-entity `OPTIMIZATION_TECHNIQUE SPEED`** on `u_maple`, `u_sdram`, `tsp_front`: the fit is bit-identical to the baseline (18,079 ALMs, -0.077): not applied at the placement of the netlist (nothing to gain here).
* **Design Space Explorer II** (`quartus_dse`, in both editions): it only automates seed and preset sweeps of full compilations, which this repository does with `tools/pocket_batch.sh`; it needs the same number of fits, so it was not run.

## What the numbers say

* In the complete configuration the failures are two independent lotteries: in the nine seeds p500 - p509 of the night run the CPU's internal paths close in 2 (p507, p508; p504 and p506 miss by 0.08 / 0.02),
  the rest of the design (dc_maple -> dc_sdram, tsp_front, ...) in 2 (p503, p504), never both. Preserving the CPU would turn that into one lottery only if the rest were as easy to place around it, which it is not (above).
* The area is the lever. Same CPU netlist, same options, without `CDDA` (17,827 - 18,070 ALMs): 2 clean seeds in 6 (+0.10 at 18,044, +0.05 at 17,827), and 5 of 6 within 0.6 ns. With `CDDA`
  (18,079 - 18,130, nine seeds): none within 0.07, as the earlier 100+ seeds. A few tens of ALMs make that difference; the tools to find them are in `docs/area.md`.
* The CPU netlist itself is at its limit at 10 ns (CPU alone 9.4 - 9.6 ns, `docs/cpu-200mhz.md`), so a CPU placement is only ever good by +0.1 .. +0.5 ns.

## How the orchestrator should use it

Do not use the partition flow for the release fits at this fill. If the design gets ~1 % smaller (the partitioned fit passes the LAB check below ~18,000 ALMs) the recipe above is the way to try it,
but a preserved CPU needs the rest to have slack to spare. For the seeds: pick them by area, keep `tools/pocket_batch.sh` as it is, use `tools/cpu_keep_slack.tcl` on a finished (Lite or Standard) project
to see which half failed (`quartus_sta -t` of the edition that fitted).
