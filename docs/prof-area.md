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

## 3. The sound lane with `SDR_SB` (the coordinator's question)

`SDR_SB` makes the sound lane's worst latency rise (`tb_sdram`: 48 -> 85 - 93 clocks, mean 11.7 -> 13.1) because the M lane's back-to-back READ commands hold off a sound WRITE (the data bus turn-round).
Does the sound block's budget (2,267 clocks a sample at 100 MHz, the 64 channels share it) tolerate that? Measured with the sound block's own bench on the real controller
(`sim/aica` `make top_sdr_mt`: `aica_sdr.sv` with `MTRAFFIC`, a CPU-like client A that fills runs of consecutive lines, data / instruction fills alternating, with writes, much denser than the
game's: one fill a 30 - 60 clocks where JSR does one a 150) and the cut build of the release (`AICA_NOFILT` ...):

* 24 seeds of 300 samples, plain controller / with the traffic / with the traffic and `SDR_SB`: **24 of 24 equal to the model each time** (the bench fails a run when a sample's channels are not done at the next
  sample), latest channel done at clock 951 / 993 / 969 of 2,267, mean 711 / 709 / 717. A fit of the pass time against the number of channels gives 31.2 clocks a channel with the buffers and 31.8 without.
* `tools/run_chan.sh 1 10 3000` (the cut channel engine, 64 channels in the crowded seeds): 10 of 10 equal, worst pass 1,095 - 1,348 clocks of 2,267; `tools/run_top.sh 1 10` (cut top): 10 of 10 equal;
  `top_sdr_cut` seeds 1-4 equal.

So the buffers do not make the sound block late; the one-fill-in-three they save is not paid for in samples. (The sound lane still waits longer for a *write* behind a burst of reads; the block has only the
ARM7's and the main CPU's writes there. Not measured on hardware.) `SDR_SB` stays a macro, off in every kit of this branch (below).

## 4. What was done in the RTL

* **Bisect switches** for the hardware tests (the SoC agent's kit freezes JSR at the first picture of the flyover; the suspects are `SDR_SB`, the DMA ring, the second read in flight, the `dc_vmem` change): `NODMARING`
  (`dc_sys` instantiates `dc_dma_old`, the engines as in `prof`), `NOBMUX2` (`dc_bmux` takes one read at a time again), `VMEM_OLD` (`dc_vmem`'s extra `clkp` state and its early job request back), and the
  existing `SDR_SB` (off = no stream buffers), `NODIV4`, `NOPREF`, `NOFPUOV`. All of them off: BIOS boot identical in every counter to the `prof` reference of docs/prof-cpu.md (13,499,956 pixel enables, 9,211,540
  with DE, 44,099 audio samples, 526,553 main-CPU accesses to the sound block, 951,860 sound-CPU fetches, 0 chip errors, the same 6 zero reads and 53 dropped writes; section 7).
  `tb_vmem` with `VMEM_OLD` gives the numbers of docs/prof-soc.md 2 again (single beat 22, long write 95, 4-beat read 42).
* **`sh4_fpu_divsqrt` (DIV4) timing**, bit-exact: the special-result decision (NaN, infinity, zero) comes from registered operand classes in the first clock of the run, and the remainder's zero test has a clock of its own
  (`FIN0`): FDIV 16 -> 17 clocks (+0.2 ms of a build phase), a special case one clock later. Two paths of the fits (`rs1_q -> st.FIN` / `spc`, `q -> rem_nz`, -0.37 .. -0.11 ns) are gone.
  80,000 random vectors of `tools/test_fpu.py divsqrt` (flags included): 0 mismatches.
* **`sh4_dcache`**: copies of the MEM-stage address (`ea_c`, `ea_m`, `(* preserve *)`) for the hazard / uncached-word / early-fill compares and for the miss-address registers: the fits' worst path class
  of the module is `ea_q -> st.S_RD / S_WAIT / ms_a` (-0.27 .. -0.67 ns in 6 of 16 seeds). Cycle-identical (regress, 250 random programs with caches). **Not fitted**: the fit launches that would have
  tried it were refused by the permission system (section 8).
* Tools: `tools/prof_fit.sh` takes `AUDIO=1`, `VQM_REUSE`, `MACROS_DROP`, `QSF_EXTRA`; `tools/area_prof.sh` (whole-build synthesis, per entity), `tools/blk_map.sh` (one module in ten seconds),
  `tools/area_paths.sh` (the failing endpoints of a fit grouped by start and end), `tools/area_snap.sh` (a JSR snapshot run and its TA-stream comparison).

Tried and dropped: the G2 DMA through the ring RAM instead of its own 64-bit buffer (`dc_dma`: -63 registers but +20 ALUTs, about -15 ALMs for a change in the sound-RAM upload path: not worth it);
block-level micro-optimisations show ten to twenty ALUTs of noise in `quartus_map`, which is the size of what they find.

## 5. What the fits say (all full audio, tools/nightly.env recipe, the CPU as a balanced netlist, seeds as listed; "LAB" = the fitter stopped for 1,848 LABs)

The device is at its limit before any timing question: **the release's own ALUT count (27,458) needs about 1,848 LABs.** Fits with 1,850 - 1,887 LABs needed do not exist.

| config (macros that differ from the release) | seeds: ALMs, worst slack |
|---|---|
| merged tree, `SDR_SB`, everything on | 8201 / 8202: 18,651 / 18,621, LAB 1,887 |
| ring + `dc_vmem` on, no `SDR_SB`, `NODIV4 NOPREF NOFPUOV` (= release + ring) | 8301 / 8302: 18,330 / 18,280, LAB 1,861 |
| same, FPU as an area netlist (`CPU_FPU_AREA=1`, -218 ALMs in the CPU's synthesis) | 8311: LAB 1,849; 8312: 18,243, -0.714 |
| same as the first, fitter option `ADVANCED_PHYSICAL_OPTIMIZATION OFF` / `OPTIMIZATION_MODE "AGGRESSIVE AREA"` | 8401: LAB 1,850; 8402: 18,274, -0.794 / 8411, 8412: LAB 1,856, 1,857 |
| CPU speed-ups (DIV4, PREF, OVL) + FPU area netlist, no ring, **no `TC_BLK`** | 8501 - 8504: 18,188 / 18,210 / 18,219 / 18,212, -0.794 / -0.464 / -0.569 / -0.800 |
| CPU speed-ups, FPU balanced, no ring, no `TC_BLK` | 8601 - 8604: 18,330 / 18,345 / 18,387 / 18,291, all LAB (1,857 - 1,869) |
| same + ring | 8611, 8612: 18,349 / 18,340, LAB |
| all three CPU speed-ups, ring, FPU area netlist, no `TC_BLK` (DIV4 fixed) | 8701 / 8702: 18,242 / 18,222, -1.304 / -0.447 |
| **ring + OVL only (`NODIV4 NOPREF`), no `SDR_SB`, no `TC_BLK`, `VMEM_OLD`** | 8711 - 8716: 18,225 / 18,216 / LAB / 18,203 / 18,247 / 18,248: -0.538 / **-0.254** / - / -0.477 / -0.681 / -1.685; 8721 / 8722: 18,235 / 18,252: **-0.131** / -0.871 |
| same, `ADVANCED_PHYSICAL_OPTIMIZATION OFF` | 8731 / 8732: 18,133 / 18,110: -1.230 / -0.587 |
| OVL + PREF, no ring, no `TC_BLK` | 8801 / 8802: 18,268 / 18,219: -0.498 / -0.497 |

**No seed closed: there is no kit with audio** (32 fits). The nearest is seed 8721 (-0.131 ns: `m_p0.data -> m.t_val` of the compare unit, `dq_ir -> dq_ir`, the I-cache tags -> `dq_ir`; -0.049 at 0 C):
not clean, not to be installed. The failing paths are the CPU's, always the same families and a different one in each seed (the ALU result and its forwarding -> `m_p0.data` / `m.t_val`, the issue and
fetch queue, the data cache's miss decision, the FPU's `pend` / `go_r`; and in 3 of 16: `gpu_ta`, `isp_tile`, `dc_sdram`'s `q_m`), mostly wire: 6 of the 10 ns of the worst path are interconnect
(`ib0.ill -> shd_a_q`, 7 LUTs on a 40 x 40 LAB spread) at 99 % of the LABs. "Difficulty packing: High" in every report; 2,508 of 18,224 ALMs hold only registers, 333 ALMs are lost to LAB input limits.
The release itself needed 20 seeds at this fill for its +0.112 ns (docs/area.md); 18 later seeds of the same recipe (881 - 898) did not close.

## 6. What is needed, and what the user decides

Every speed-up has a macro, so the hardware bisect is a rebuild with one macro changed. Price list (section 2), per ALUT and per ms:

| item | ALUTs | ms of build phase | notes |
|---|---|---|---|
| DMA ring + 2 reads in flight (`NODMARING NOBMUX2` removes) | +50 (+141 registers) | -8.9 | best by far; **a suspect of the hardware freeze** |
| FP overlap (`NOFPUOV`) | +15 | -0.7 | |
| PREF (`NOPREF`) | +103 | -1.5 | |
| DIV4 (`NODIV4`) | +135 | -1.8 | |
| `SDR_SB` | +167 | -1.1 | audio-safe (section 3); **a suspect of the hardware freeze**; first to go |
| `TC_BLK` (in tools/nightly.env, the texture cache's block buffer) | +132 | 0 for JSR (the render is hidden) | **render time +32 % in a render-bound scene**: Street Fighter III's arcade fight snapshot, 1.46 M -> 1.93 M clocks (14.6 -> 19.3 ms of 16.7 ms: under 60 fps no more, 30 fps at best); SF3 on the Pocket is CPU-bound at 45 - 50 % today |
| FPU as an area netlist | -130 (-12 LABs) | 0 | FPU paths -0.4 .. -0.9 ns in 5 of 6 seeds: a loss in closure |
| `ISP_NOSORT` | -245 | 0 | **no**: windows, logos and sprites are drawn with the translucent layers (the comment in `dc_sys.sv`) |
| `RSCALE` | -77 | 0 | **no**: the 480-line pictures of the 240p core (JSR) |

What it takes (the options for the user):

1. **Release + ring + OVL, `TC_BLK` out** (the "ring + OVL" row): 18,2xx ALMs, fits, seeds -0.13 .. -1.7 ns: a closing seed is a matter of seeds (the release needed 20); expected build phase about 86 ms (82.0 + 1.1 + 1.8 + 1.5 from the single-removal runs of section 2, not run together; `prof` 95.1 ms): the bench's pictures/s
   should stay 10.84 (every removal above kept all 17 pictures' V-blank counts), the mean over scenes falls by about the +5 % of build time. The visible price is `TC_BLK` (SF3 render speed) and, in time, 10 - 20 more seeds
   (about 20 minutes a batch of 6 on this machine).
2. **Hardware-testable without the SoC suspects**: the "OVL + PREF, no ring" row (build phase about 92 - 94 ms, estimated from the single-removal runs; 18,2xx ALMs, -0.50 ns in two seeds) with the same `TC_BLK` price; or DIV4 as well
   with the FPU as an area netlist (-0.46 .. -0.80 ns).
3. Keep `TC_BLK` and every speed-up: needs about -500 ALMs that this tree does not have: the sound block's cuts are the release's, and nothing else in the design is both large and invisible
   (the per-entity table of the fit is in section 9). A visible cut of the sound block (the ARM7 is 410 ALMs, the channels 600) is the user's call, not made here.

## 7. Verification of the changes

* `tools/regress.sh quick` with `FIPR_SER=1` after the DIV4 change and after the data-cache copies: PASS (system tests, 40 + 40 + 40 + 20 random integer programs with caches and waits, 30 + 15 + 15 random FP programs).
* `tools/diff_fp.sh` against `prof-merge` (core alone and core + caches, `+dwait +ilat`, `FPMIX=vf`): 80 + 60 + 40 + 40 programs, dumps identical; `tools/irq_fp.sh` 50 programs x 10 interrupt clocks: nothing changes.
* `tools/test_fpu.py divsqrt` 3 x 30,000 vectors: 0 mismatches.
* JSR snapshot 9, 20 M clocks, TA beats against the merged tree's reference (`tools/area_snap.sh cmp`): 223,153 beats and 39,780 store-queue writes identical (payloads; the clocks differ by the extra divide clock).
* BIOS boot, 100 M clocks, the release macros: all speed-ups off = the counters of docs/prof-cpu.md for `prof`; all on (with `SDR_SB`) the same video and audio counts (60 V-syncs, 44,099 audio samples) and 0 chip errors.
  (A run of the `prof` tree itself in this flow gave other video counts (24.9 M pixel enables): its `sim/soc` build takes other macros; not investigated, the published reference matches.)
* `sim/soc` `make sys` smoke seeds 1-8: PASS with the ring, with the ring and `SDR_SB`, with `NODMARING NOBMUX2`. `sim/mem` `tb_sdram` seeds 1-3 PASS both builds; `tb_vmem` PASS with and without `VMEM_OLD`.
* Sound block: `run_top.sh 1 10` (cut top) 10 of 10, `run_chan.sh 1 10 3000` 10 of 10, `top_sdr_cut` seeds 1-4, and the MTRAFFIC runs of section 3. Nothing in `rtl/aica` was changed.

## 8. What was not done

The fit launches of the last round (the data-cache copies, 6 seeds of the "ring + OVL" configuration) were **refused by the permission system** and not retried, as instructed. The netlist for them is built
(`/tmp/dc-area-vqm-d2/sh4_cpu.vqm`, from commit "sh4_dcache: copies ...", `CPU_MACROS` = nightly's + `NODIV4 NOPREF`); the command is
`AUDIO=1 MACROS_DROP="TC_BLK" MACROS_ADD="VMEM_OLD" VQM_REUSE=<that file> tools/prof_fit.sh <tag> "NODIV4 NOPREF" <seeds>`.

## 9. Where the ALMs are (fit 8101 of the coordinator's no-audio run, ALMs needed per entity)

`sh4_core` 1,920, `gpu_ta` 1,577, `isp_tile` 1,234, `tsp_front` 963 + `tsp_tcache` 860 + `tsp_texel` 414 + `tsp_shade` 487, the FPU 2,279 (`sh4_fpu` 721, FMA 804, divider 308, misc 250, compare 98, trig 98),
`dc_sdram` 590, `dc_g1` 530, `sh4_dcache` 494, `arm7_core` 410 (audio), `gpu_top` own 571, `gpu_olw` 358, `sh4_alu` 336, `gpu_fbread` 303, `dc_dma` 272, `dc_onchip` 265, `sh4_decode` 258, `aica_chan` about 600 more with the
sound block. Registers: 22,560 of which 2,508 ALMs hold only registers; the design is not register bound, the table of docs/gpu-area.md holds.

## 10. Round 2 (2026-12-10): release + DMA ring only, `TC_BLK` kept: the area diet

The user's target: the release + full audio + the DMA ring (+ the second read in flight) only, `TC_BLK` kept, no `SDR_SB` / DIV4 / PREF / FP overlap (`NODIV4 NOPREF NOFPUOV`), `dc_vmem` as before (`VMEM_OLD`).
The coordinator's 8 fits of exactly that (seeds 9101 - 9108, 18,314 - 18,361 ALMs) all stopped on the LAB limit: 1,852 - 1,862 LABs needed of 1,848. Every change below is a macro (default = what it was),
and none removes a feature. Synthesis counts (`tools/blk_map.sh`; the fit's numbers are what count, and the fitter packs a RAM's output register into the M10K, so the registers of `RING_LEAN` are
overstated by the 64 of the ring's output register):

| macro | what | ALUTs | registers |
|---|---|---|---|
| `RING_LEAN` | the ring RAM's own output register (`OREG`) is the port register (no `od`: 64 registers), the G2 DMA's beat goes through slot 0 of the same RAM (no `dbuf`: 64), `m_rd_addr` is the PVR read pointer (no `rsrc`: 21), the end of the transfer is the last beat of the last unit with nothing left to ask for (no `wu`: 20 + a 20-bit decrement). A beat every third clock (12 clocks a unit; the reads' own floor is 16) | `dc_dma` 542 -> 539 | `dc_dma` 574 -> 471 (-169 and +64 packed into the M10K at the fit) |
| `TCB_SHWD` | `tsp_tcache`: the block buffer's write data is the data RAM's write register (`dt_wd`, loaded with every beat of a block read), not a register of its own | -24 | -64 |
| `TCB_N=6` / `TCB4` | six / four blocks in `TC_BLK`'s buffer (eight in the release): the tag compare, the tags, the entry number | -40 / -67 | -34 / -72 |

Whole-build synthesis, full audio, `VMEM_OLD NODIV4 NOPREF NOFPUOV`: registers 23,977 (the target as it is) -> 23,874 (`RING_LEAN`) -> 23,776 (+ `TCB_SHWD` and `TCB_N=6`) or 23,738 (`TCB4`); the ALUT count of a whole build moves +-80 between
runs (27,492 / 27,435 / 27,516 / 27,458 / 27,416), so the saving in logic is read from the blocks (above), and what it is in LABs only a fit says. Most of the registers saved were register-only ALMs (a register fed by a RAM or a
bus, with an enable): two to the ALM, so the estimate is -100 .. -130 ALMs, 10 - 13 LABs, with the coordinator's range of 1,852 - 1,862 becoming about 1,842 - 1,850; the FPU as an area netlist is -12 LABs more (section 5).

**Speed** (`tools/jsr_bench.sh`, `NO_AUDIO=1`, `NODIV4 NOPREF NOFPUOV VMEM_OLD`, 17 pictures): the ring as it is: 10.61 pictures/s, build phase 88.0 ms; `RING_LEAN`: **10.61, 87.9 ms** (no cost; the first picture of snapshot 9
is 95 clocks longer in 10.96 M). `TC_BLK` is a render-time feature, JSR does not see it; the cost is in render-bound scenes (the render time of Street Fighter III's arcade fight snapshot / its menu snapshot, clocks of 10 ns):

| `TC_BLK` buffer | SF3 arcade fight (render) | SF3 menu |
|---|---|---|
| without `TC_BLK` | 19.3 ms | - |
| 4 blocks (`TCB4`) | 17.5 ms | 15.2 ms |
| 6 blocks (`TCB_N=6`) | **15.5 ms** | 14.3 ms |
| 8 blocks (the release) | 14.6 ms | 12.9 ms |

Six blocks keep 83 % of what `TC_BLK` gives and stay under the 16.7 ms of a 60 Hz picture; four do not (the 60 fps ceiling of that scene is lost again).

**Verification**: `make sys` smoke seeds 1 - 8 PASS with `RING_LEAN` (the G2 DMA's data is compared: a mutation that sends the low word twice fails it; one that asserts the sound request a clock early is not caught by that bench, the design waits the two clocks
the output register needs); JSR snapshot 9, the TA's beats identical (176,077 beats and 39,780 store-queue writes) between the ring and `RING_LEAN`; the SF3 menu snapshot after 30 M clocks: **the 8 MB of video memory identical byte for byte**
between the release's `TC_BLK` and `RING_LEAN + TCB_SHWD + TCB_N=6` (and `TCB4 + TCB_SHWD`).

**The fits** (the coordinator launches them): `tools/area_ring_fits.sh <D|A|B|C> <seeds>`, which is `AUDIO=1 MACROS_ADD="VMEM_OLD RING_LEAN TCB_SHWD [TCB_N=6|TCB4]" VQM_REUSE=<the `ra` netlist> tools/prof_fit.sh ring<cfg> "NODIV4 NOPREF NOFPUOV" <seeds>`:
D = `RING_LEAN + TCB_SHWD` (`TC_BLK` exactly as the release), A = D + `TCB_N=6` (best candidate), B = D + `TCB4` (fallback), C = A with the FPU as an area netlist (`/tmp/dc-area-vqm-fa/sh4_cpu.vqm`; -12 LABs, FPU paths close less often).

BIOS boot, 100 M clocks, the release macros + `NODIV4 NOPREF NOFPUOV VMEM_OLD`: the ring as it is and `RING_LEAN + TCB_SHWD + TCB_N=6` give the same result in every counter (last pc `8c0db2a0`, 44,099 audio samples,
13,499,956 pixel enables, 951,860 sound-CPU fetches, 1,372,033 video-memory writes, 0 chip errors), the same as with all the speed-ups off (section 7).
