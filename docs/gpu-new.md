# GPU, from scratch and one slice at a time (branch `gpu-new`, started 2026-12-15)

Goal (user, 2026-12-15): re-implement the Dreamcast GPU of the Pocket core (PowerVR CLX2-style: TA, ISP, TSP, texture cache, frame buffer, video) **from scratch and incrementally**, the way the 200 MHz CPU was
built (`docs/cpu-200mhz-incremental.md` of branch `cpu200-bu`: log tables, acceptance rule, seed lottery, lock-step verification), and later merge it with the new 200 MHz CPU in the SoC.
Binding decisions: **(1) clock 100 MHz** (the GPU's current one; no 200 MHz design now); **(2) minimum area, with performance equal or better than the current GPU** on the same scenes (never below);
**(3) design from an inventory, implement item by item, every step verified and measured for area and closure before the next; the v0.2 GPU in `rtl/gpu/*` is the functional reference (golden) and the baseline for area, closure and performance.**
The new GPU is a drop-in replacement of `gpu_top` (same ports and semantics; any interface change is listed and minimal). Local commits only, nothing pushed or published; the other worktrees, the SD card and the Pocket are not touched.

Files of the campaign: `docs/gpu-new.md` (this file), `rtl/gpun/` (the new modules: a file of the same name as one of `rtl/gpu/` replaces it in every build, a new name is added), `sim/gpun/` (benches), `tools/gpu_*.sh|py`
(fit harness and reports), `tools/gpun_*.sh` (benches), `study/gpu-new/<tag>/` (fit results, worst paths, fit reports). Log lines of the night: `~/night-log.md`, prefix `(gpu-new)`.

## 1. Method and tools (what a step is)

* **Reference**: `rtl/gpu/*` at origin/main b0568400 (= v0.2 shipping state). The **shipping configuration** is the one `dc_sys` / `dc_top` / `dc_pocket` instantiate (`tools/gpu_cfg.env`):
  `gpu_top #(L=1, AUTOSORT=1, MODVOL=0, YUV=2, VLONG=1, VFD=1024, VURG=768, VXSH=4, TAF=64, AXSH=1, INTERIM=0)` with the macro `TA_SPILL` of `tools/nightly.env` (the other GPU macros, `NO_CUTS TC_BLK ISP_HOLD VGA480 RGB480I`, are off:
  the ISP does one pixel a clock, no modifier volumes, no YUV in the texel decoders (the YUV converter is a stub that only counts and interrupts), no 24-bit packed write-back / read-out, no ISP record cache; 240p drawing at half size).
  Everything below is measured in that configuration unless it says otherwise.
* **Fit harness** (`tools/gpu_fit.sh`, `gpun_fits.sh`, `gpu_summary.sh`, `gpu_wrap.py`, after `tools/bu2_fit.sh`): the GPU (or any block, `GPU_TOP=`) behind a wrapper with a register on every input and in front of every output (`gpu_top_h`; virtual pins), Cyclone V 5CEBA4F23C8 -8, Quartus Standard 25.1,
  clock 10.0 ns, a fresh copy of the sources per seed, 8 seeds a batch, the work area deleted afterwards. Per seed: ALM / M10K / DSP / registers, setup slack of the four corners, worst hold, minimum pulse width, the 3000 worst paths of both slow corners, the fit report.
  Two flows: `he` (default; HIGH PERFORMANCE EFFORT, physical synthesis, `OPTIMIZE_HOLD_TIMING "ALL PATHS"`: the CPU campaign's) and `soc` (`GPU_MODE=soc`: the SoC project's settings: BALANCED, technique AREA, placement effort 4, combo logic for area, no physical synthesis for speed).
  **A seed closes** when setup >= 0 in all four corners AND hold >= 0 AND minimum pulse >= 0 (`tools/gpu_summary.sh`). The wrapper's registers (about 430 port bits: ~200 ALMs) are in every number: compare only within the harness.
  The harness drops the observation outputs `dbg_g vid_uf vid_ufs rend_busy` (`GPU_UNUSED`): `dc_top` uses them only with OBS / DBG_OVERLAY, so the SoC's fit prunes their logic; counted, they would add ~110 ALMs (first fit, `study/gpu-new/base_obs_b0`: 7,590 against 7,430).
* **Golden benches**: (a) `sim/gpun/tb_gframe.cpp` (`make -C sim/gpun frame RTL=ref|new`, `tools/gpun_run.sh ref|new`): a captured picture (`tb_snap +cap=` files: video memory at STARTRENDER, PVR registers, the TA stream the game sent) replayed on the GPU alone with the Pocket's
  video-memory timing (`gpu_top` + `dc_vram_arb` + `dc_vmem` + two timed PSRAM models), the shipping parameters; prints the clocks of the TA phase and of the render and **dumps the 8 MiB video memory after the TA and after the render**: the new GPU must give byte-identical dumps
  (records, object lists, frame buffer) and not more clocks. `RTL=new` builds the reference with the files of `rtl/gpun` laid over it (a slice is a drop-in module). (b) per-slice **lock-step benches** against the v0.2 module itself, renamed `*_ref` (`sim/gpun/vcmp_top.sv`, `tb_vcmp.cpp` for the video chain):
  the same inputs, every output compared on every clock. (c) the older block benches in `sim/gpu` (`tb_isp`, `tb_ta`, `tb_tsp`, `tb_front`, `tb_tcache`, ...) against the C++ models.
  Captured pictures used (copied to `/tmp/pocket-dreamcast/gpun_caps`, from `~/dc-capture`): Jet Set Radio `jsrcap9`, `jsrcap13`; Sonic Adventure 2 City Escape `c31` and the ground picture `g54`; ChuChu Rocket `big_cap93`, `big_chu2_cap60`, `big_chu2_cap88`, `big_chu2_cap98` (the last two with the overflow pool in use).
  There is no captured Sonic Adventure 1, Crazy Taxi or SF3 picture in the repository's tool chain: `~/dc-capture` has Flycast snapshots (`s1`, `s2`, `m1`, `m2`: `vram.bin`, `regs.bin`, ... ; `sf3*`, `sonic*` are disc images) but not the TA streams the `.pic1.ta` files need, and `tb_snap` (the SoC bench) has to run the game to make them: open item, not done in session 2.
  **Gate with the render's chaos** (session 2): any change of the memory traffic's timing (an earlier write-back beat, a shorter ISP row) moves the render clocks of a picture by up to +-0.3 % (the interleaving of reads and writes in the PSRAM changes), in both directions, with no change in the work done. `tools/gpun_cmp.sh` therefore gates on (1) the video memory after the TA and after the render byte-identical, (2) the sum of the renders of the eight pictures within +0.1 %, no picture more than +0.5 % slower, (3) the TA phase sum not larger (`GPUN_TOL`, `GPUN_TOTTOL`, `GPUN_TATOL`), and prints the percentages. A strict "no picture may be even one clock slower" is not satisfiable by any slice that touches the traffic.
  New tools (session 2): `tools/gpun_map.sh <tag> [overlay dir]` (quartus_map only, one seed, 1 minute: ALUTs and registers by block, the deterministic measure; `tools/gpu_maphier.py`), `tools/gpu_blockmean.py <tag> ...` (mean ALM / ALUT / registers of every block over the seeds of several fit tags, side by side), `tools/gpun_lock.sh <module>` + `tools/gpun_lockgen.py` (lock-step bench generator: the new module against the v0.2 one renamed `_ref`, random inputs, every output every clock; for any module with plain ports), `tools/gpun_fits.sh` batches of 4 (user rule: at most 10 fits on the machine, 5 of them mine) and `GPU_GN=<dir>` (frozen overlay directory: fits of one state while the tree moves on), `GPU_MAPONLY=1` in `gpu_fit.sh`, `sim/gpun/isp_stat.inc` (rasteriser statistics).
* **Acceptance per slice** (the CPU campaign's, adapted): closure >= 25 % of 16 seeds at 10 ns standalone (guideline; the final floor is 10 %); no ALM regression beyond the slice's planned scope; **exact** against the golden; performance (clocks of the TA phase and of the render on the pictures above) never above the reference's;
  trend rule: two consecutive slices at <= 10 % closure -> restructure before adding more.

## 2. The current GPU (the v0.2 baseline)

### 2.1 Architecture and blocks

`gpu_top` (765 lines) = registers + glue around nine blocks, one 100 MHz clock (`rtl/gpu`, 5,570 lines in all):

| block | file (lines) | what it does | ports / memory traffic |
|---|---|---|---|
| registers + glue | `gpu_top` (765) | PVR register file (512 x 32 read-back RAM in an M10K, ~45 live registers), palette / fog table writes forwarded to `tsp_front`, command buffer `cb` (384 bit) between walker and ISP, **tile sequencer** (tag / 1/w read-out of the ISP's finished pass, `tw_*` / `fe_*` registers to the TSP, pass queue, punch-through / translucent loops), **write-back** (colour buffer read, 16 / 32-bit packing, clip, 16-beat queue in M10K, bursts of four to FB_W_SOF1/2), the TA's input FIFO (`TAF` = 64 beats), **read-channel arbiter** (video / front end / walker), **write-channel arbiter** (write-back / TA / YUV), adaptive extra V-blank lines (AXSH) and the SPG_STATUS line-0 hacks | register port (`reg_we/re/addr[10:0]/wdata/rdata`), TA port (`ta_valid/ready/area/data/last`), read channel (`vm_rd_*`, 64-bit beats, bursts of 4, `vm_rd_long` = 12 or 32 beats), write channel (`vm_wr_*`), 7 interrupt lines, video (`vid_*`) |
| `gpu_ta` + `gpu_ta_pkg` (973 + 336) | tile accelerator | parses the TA parameter stream (32-byte parameters, 64-bit beats) into this design's **private records** (128 bytes: ISP part 32, TSP part 96) and **object lists** (per tile and list type, object pointer blocks), with the original's allocation rules (TA_OL_BASE / ISP_BASE / limits / ALLOC_CTRL / NEXT_OPB / list init / continue, grow up or down), the ChuChu shared pool and the `TA_SPILL` overflow pool in PSRAM; one sequential datapath (micro-program in a 256-word ROM, 27 x 27 multiplier, 56-bit accumulator, normaliser / shifter / saturation, serial divider, 8 stages) | in: TA beats; out: write channel (records as 16-beat bursts, list words single) |
| `gpu_olw` (299) | object-list walker | STARTRENDER: walks the region array (type 1 and 2), the five lists of each tile (opaque, [volume], punch-through layers, translucent autosort layers), reads the ISP record of each triangle (the record cache `RCACHE` is off), the background plane, multi-pass bits, pre-sort | read channel; commands and record beats to `cb` / the ISP |
| `isp_tile` (704) | image synthesis processor | per triangle-tile pair: setup on two 21 x 22 multipliers (2 DSP), edges + depth plane (depth kept modulo 2^35), rasteriser at L = 1 pixel a clock (row skip), 4-stage pipeline (edge signs / depth, leading zeros, float, compare + write), depth buffer + tag sets + candidate sets (autosort) in M10K with stamp-based clearing, compare modes, depth write disable, punch-through layers (TSP alpha test answers), pre-sort; modifier volumes absent (`MODVOL=0`) | commands in; per pass `done_*`; tag / 1/w read port for the sequencer |
| `tsp_front` (565) + `tsp_tcache` (504) + `tsp_texel` (240) | TSP front end | parameter cache (8 records x 12 beats, tags in registers, one small RAM per beat), perspective-correct barycentrics from the ISP's 1/w (512-entry reciprocal table + one interpolation), U/V and 8 colour channels, per-pixel mip level (K + 2 log2 w, SA2 ground fix), table / vertex fog (128-entry table), texel addressing for a 2 x 2 quad per clock (twiddle F(u)+G(v) trick, VQ, palette, stride, wrap / clamp / flip, sizes 1-1024), **4 KB two-way texel cache** (four texels a clock from two true-dual-port copies, replay on miss, fill engine, VQ code-book cache, 4-port palette RAM 1024 x 32) and four texel decoders (1555 / 565 / 4444 / palette / VQ / bump = opaque white; YUV conversion cut) | read channel (parameter records 12 beats, texture lines 4 beats, code book single beats) |
| `tsp_shade` (364) | TSP back end | 13 stages, one pixel a clock: bilinear filter, texture / shading instruction (decal, modulate, decal-alpha, modulate-alpha), offset colour, fog, alpha test (punch-through), 8 x 8 blend modes, two 32 x 32 x 32 colour buffers (M10K), write-back port with 0555 / 565 / 4444 / 1555 / 0888 / 8888 packing and 4 x 4 dither; control in delay lines in block RAM | pixels in, packed pixels out |
| `gpu_video` = `gpu_spg` + `gpu_fbread` (67 + 210 + 289) | sync generator and read-out | SPG: 27 / 13.5 MHz pixel enable from the 100 MHz clock, counters, blanking, syncs, 480i / 480p / 240p timings, interlace half lines, V / H-blank interrupts and SPG_STATUS, **the CPU-facing second frame with extra lines** (XSH / AXSH); read-out: 1024-beat FIFO (M10K) fed by long reads, unpack 0555 / 565 / 0888, line / pixel double, border, **line concealment** (a line not complete in the FIFO repeats the last line), `pic_de` window | read channel (urgent when the FIFO runs low); `vid_*` |
| `gpu_yuv` (152) / `gpu_yuv_stub` | YUV420 -> 422 converter of the TA's YUV area | the **stub** is built in the shipping GPU (counts macroblocks, raises `irq_yuv`); the real converter (+158 ALMs, +4 M10K) is the `YUV` != 2 build | write channel |
| `gpu_sdpram`, `gpu_tdpram`, `gpu_delay` | RAM wrappers | inferred M10K / MLAB | |

Memory traffic (docs/gpu-perf.md, measured on the Pocket's video-memory timing): the read channel is shared one request at a time (front end > walker; the read-out first when its FIFO is under 3/4); the TA writes records as one 16-beat job (`vm_wr_long`) and list words as single beats; the write-back writes a tile in bursts of four.
The ISP, walker and TSP front end are latency-bound (each access of the PSRAM video memory is 30-70 clocks); the render time of a picture is the sum of ISP busy (about 60 %), walker reads (13-23 %) and TSP-front misses (14 %) (docs/gpu-perf.md 4).

### 2.2 Area of the shipping GPU (harness, `he`, seed 1, `study/gpu-new/base_he_b0/fit_s1.rpt`, `tools/gpu_hier.py`)

| block | ALM (incl. children) | own | ALUT | registers | M10K | DSP |
|---|---|---|---|---|---|---|
| `gpu_top` total (without the wrapper's ~270 ALMs) | **7,159** | 456 (glue) | 11,782 | 10,743 | **146** | **52** |
| `gpu_ta` | 1,953 | 1,953 | 3,165 | 2,268 | 17 | 2 |
| `tsp_front` | 2,311 | 820 | 3,713 | 3,550 | 65 | 23 |
|   `tsp_tcache` (with 4 decoders of ~64 each) | 1,009 | 753 | 1,545 | 1,619 | 33 | 0 |
|   `tsp_texel` | 460 | 460 | 711 | 549 | 0 | 2 |
| `isp_tile` (L = 1) | 1,172 | 1,172 | 1,887 | 1,531 | 30 | 2 |
| `tsp_shade` | 511 | 494 | 982 | 761 | 14 | 23 |
| `gpu_video` (`gpu_fbread` 339, `gpu_spg` 142 in the first fit) | 447 | | 764 | 804 | 10 | 0 |
| `gpu_olw` | 277 | 277 | 466 | 452 | 2 | 1 |
| `gpu_yuv_stub` | 31 | 31 | 63 | 47 | 0 | 0 |

Harness totals over 16 seeds (`base_he`): **ALM 7,443 (7,430-7,477), 146 M10K, 52 DSP, 11,142 registers**. The design is register-heavy (10.7 k flip-flops for 7.2 k ALMs): many ALMs hold registers only.

**What each function costs** (feature ablations of the shipping configuration, one seed, `he` flow, `tools/gpu_abl.sh`, `tools/gpu_abltab.sh`; difference to the same seed of the baseline, 7,430 ALMs; **the one-seed noise is about +-25 ALMs**, so differences below ~40 are not significant):

| change | ALM | M10K | DSP | what it says |
|---|---|---|---|---|
| `NO_CUTS` (everything the v0.2 core cut: ISP L = 2, modifier volumes, YUV in the decoders, 888 packed, record cache) | **+1,411** | +23 | 0 | the cuts are worth 19 % of the GPU |
| `YUV` = 3 (YUV conversion in the four texel decoders, 8 M10K of tables) | +543 | +12 | 0 | the biggest single feature that is cut (FMV colours) |
| `L` = 2 (ISP two pixels a clock) | +526 | +2 | 0 | |
| `MODVOL` = 1 (modifier volumes: ISP buffers, TA, walker) | +275 | +4 | 0 | shadows (SA2, JSR characters): cut |
| `ISP_HOLD` (macro; the ISP reads the command buffer in place, +0.8 .. 6.4 % render clocks) | +75 (one seed; the documented -95 is not seen) | 0 | 0 | not a saving in this flow |
| `TAF` = 0 (no TA input FIFO) | +67 (noise) | -2 | 0 | the FIFO's logic is small, its two M10K are all it costs |
| `VFD` = 256 (read-out FIFO 256 deep, not 1024) | -12 | **-5** | 0 | the 1024-deep FIFO costs M10K, not ALMs |
| no `TA_SPILL` | +6 (0) | 0 | 0 | the overflow pool is free in area |
| `AUTOSORT` = 0 (translucent autosort) | -66 | **-14** | 0 | much cheaper than the 669 ALMs of the L = 4 design |
| tie the shadow input of `tsp_shade` to 0 when `MODVOL` = 0 (experiment) | 0 | 0 | 0 | the dead shadow path is already pruned: nothing to gain |

**What the TA and the TSP spend** (functions taken out, wrong results, area attribution only; `tools/gpu_ta_abl.py`, `tools/gpu_front_abl.py`):

| function removed | ALM | DSP | |
|---|---|---|---|
| TA record **emit** (the 15-source beat multiplexer `eb` with the arithmetic that only feeds it: 25-bit differences, 9-bit colour differences, masks, bias, pixel clamps) | **-382** | 0 | the biggest single function of the TA (20 % of it) |
| TA barrel shifter / normaliser shift (57-bit, 113-bit wide intermediate) | -170 | 0 | |
| TA level constant K unit (`lm*`, `kbase*`, `ks*`, compare tree) | -106 | 0 | |
| TA leading-zero count (`lsc`) | -54 | 0 | |
| TA bounding-box clip compares (`kill_box`) | -31 | 0 | |
| TA saturation / fixed-point limits (`fixv`) | -25 | 0 | |
| TA serial divider output | -18 | 0 | (the divider's registers stay: counted as used) |
| TSP front per-pixel mip level (`lod`, level clamp) | -130 | 0 | |
| TSP front colour interpolation (8 channels, 27 x 27 products) | +24 (noise) | **-8** | DSP only |
| TSP front table fog | +9 (noise) | -2 | |
| ISP row skip taken out (`SKIP` = 0: no saved first sample of the row, 140 flip-flops) | -33 | 0 | costs 15-23 % of the render time (docs/gpu-perf.md section 5): not a saving |
| write-back `wb_pix` | -29 | 0 | |
| (the command buffer `cb` taken out of the ISP's inputs removes the ISP's whole setup cone: -745, not a measure of the buffer) | | | |


### 2.3 Closure and critical paths (16 seeds, 10.0 ns, harness)

| flow (16 seeds, 10.0 ns) | ALM mean (range) | M10K / DSP | closed (setup, hold, pulse, all corners) | worst setup mean | worst hold |
|---|---|---|---|---|---|
| `he` (HIGH PERFORMANCE EFFORT, physical synthesis) `base_he` | 7,443 (7,430-7,477) | 146 / 52 | **12 of 16 (75 %)**: setup >= 0 in 15 (s12 -0.253), hold < 0 in 4 (-0.003 .. -0.010) | +0.73 ns | -0.010 |
| `soc` (the SoC project's settings: BALANCED, AREA, no physical synthesis) `base_soc` | 7,176 (7,156-7,197) | 144 / 52 | **13 of 16 (81 %)**: setup >= 0 in all 16 (+0.05 .. +0.81), hold < 0 in 3 (-0.014 .. -0.029) | +0.41 ns | -0.029 |
| the same as `he`, with the observation outputs kept (`base_obs`, 8 seeds) | 7,590 | 146 / 52 | 7 of 8 | +0.64 ns | -0.012 |

The GPU alone closes 100 MHz with margin: the CPU campaign's bar (>= 25 %, final floor 10 %) is met several times over, so **at 100 MHz the closure is not what limits the GPU: the area is.** (The hold misses are a few picoseconds in the fast corner; `OPTIMIZE_HOLD_TIMING "ALL PATHS"` is on in `he`.)
Where the critical paths are (`tools/gpu_pathblocks.py base_he`, paths within 1 ns of zero over 16 seeds, slow 0 C): **`gpu_ta` -> `gpu_ta` 76 of 83** (the worst path of 13 of the 16 seeds: the scratch RAM's read-out (`u_sra`, `PORT_B_WRITE_ENABLE_REG`, unregistered M10K output) -> the 27-bit pre-adder `pa` / `pb`),
`tsp_front` 4 (texel cache `busy`), `isp_tile` 3 (`w_e` -> `re_q`, the row-end flag). In the `soc` flow the TA is again first (272 of 331 paths within 1 ns), then `tsp_front` (49) and `gpu_video` (10). Block by block alone (`tools/gpu_blocks.sh`, seed 1, he, registers at the ports):

| block alone (seed 1, he, ports registered) | ALM | M10K | DSP | registers | worst setup (ns) | worst hold |
|---|---|---|---|---|---|---|
| `gpu_ta` | 2,177 | 17 | 2 | 2,657 | **+0.68** (the block that limits the clock: ~107 MHz) | +0.139 |
| `tsp_front` | 2,661 | 65 | 23 | 4,068 | +1.69 | +0.018 |
| `isp_tile` | 1,443 | 31 | 2 | ~2,000 | +2.92 | +0.128 |
| `tsp_shade` | 729 | 14 | 23 | 1,233 | +2.32 | +0.075 |
| `gpu_olw` | 506 | 2 | 1 | 964 | +3.68 | +0.060 |
| `gpu_video` | 581 (8 seeds) | 10 | 0 | 1,132 | +3.05 | +0.072 |

(The ALM figures include 100-350 ALMs of port registers: the wide interfaces of the blocks, 300-600 bits. Inside `gpu_top` the blocks are 1,953 / 2,311 / 1,172 / 511 / 277 / 447.) Everything but the TA could run at 150 MHz or more.



### 2.4 Performance of the reference (clocks, `tools/gpun_run.sh ref`, shipping parameters, Pocket video-memory timing, no CPU)

| picture | game | TA phase (clocks) | TA drain | render (clocks) | render (ms) | late pixels |
|---|---|---|---|---|---|---|
| jsrcap9 | Jet Set Radio | 1,474,954 | 1,316 | 3,183,592 | 31.8 | 0 |
| jsrcap13 | Jet Set Radio | 1,319,405 | 2,260 | 5,533,301 | 55.3 | 0 |
| c31 | Sonic Adventure 2, City Escape | 1,362,884 | 1,156 | 3,110,000 | 31.1 | 0 |
| g54 | Sonic Adventure 2, ground picture | 1,297,784 | 1,156 | 2,522,364 | 25.2 | 0 |
| big_cap93 | ChuChu Rocket | 971,818 | 9,209 | 3,847,531 | 38.5 | 0 |
| big_chu2_cap60 | ChuChu Rocket | 1,067,297 | 9,108 | 4,021,519 | 40.2 | 0 |
| big_chu2_cap88 | ChuChu Rocket (overflow pool) | 1,070,066 | 9,105 | 3,907,361 | 39.1 | 0 |
| big_chu2_cap98 | ChuChu Rocket (overflow pool) | 777,393 | 9,232 | 3,515,135 | 35.2 | 0 |

"TA phase" = the TA stream fed as fast as the TA takes it (the CPU never does that: the TA's share of the CPU's frame time is 3-5 %, docs/gpu-perf.md), "render" = STARTRENDER to the render-done interrupt. These numbers are the gate: **a new GPU may not have larger values on any of them.**
(Crazy Taxi, SF3 and Sonic Adventure 1 pictures: not captured yet, see section 1.)

## 3. Inventory: the list of items, ordered by dependency

Legend for **use**: **A** = needed by the games that matter here (ChuChu Rocket, Sonic Adventure 1 / 2, Jet Set Radio, Crazy Taxi, Street Fighter III 3rd Strike, ...: every title of the Pocket core's list), **B** = used by some of them / by popular titles, **C** = rare.
"Status" = in the shipping v0.2 GPU. Source of the use column: docs/gpu.md section 3 (the design's own analysis of what games need), docs/chuchu.md, docs/sa2*.md, docs/profile-jsr.md, the captured pictures; **estimated** where no capture exists.

**R. Registers and glue** (`gpu_top`)

| # | item | use | status |
|---|---|---|---|
| R1 | PVR register file: 0x000-0x7FF read back what was written, ID 0x17FD11DB / REVISION 0x11 constants, SPG_STATUS live | A | built (M10K + ~45 live registers) |
| R2 | palette RAM 1024 x 32 (PAL_RAM_CTRL formats), fog table 128 x 16 (0x200-0x3FC), TEXT_CONTROL stride | A (palette), B (fog table) | built in `tsp_front` |
| R3 | interrupt lines: render done, five list ends, V-blank in / out, H-blank (modes 0 / 1 / 2), YUV done | A | built (SPG, TA, write-back, YUV stub) |
| R4 | TA input FIFO (`TAF` = 64 beats): the CPU's store queues are not held while the TA writes a record | A (performance of the CPU phase) | built |
| R5 | STARTRENDER sequencing, `rend_busy`, render-done at the last tile's last write | A | built |
| R6 | read-channel arbiter (read-out urgent / front end / walker), write-channel arbiter (write-back / TA / YUV, owner changes between bursts) | A | built |
| R7 | AXSH: extra V-blank lines only after a frame that polls SPG_STATUS (Sonic's movie player), SPG_STATUS line-0 hack (`L0W`, off) | B (Sonic Adventure movies) | built (AXSH on) |

**T. Tile accelerator** (`gpu_ta`)

| # | item | use | status |
|---|---|---|---|
| T1 | parameter decode: control word (types end-of-list / user clip / object-list set / polygon / sprite / vertex), list opening by the first global parameter, list types 0-4, end-of-list closes + interrupt, TA_LIST_INIT / LIST_CONT | A | built |
| T2 | global parameters: ISP word (depth compare, cull, depth write disable), TSP + texture words, face colours (intensity, 64-byte form with offset colour), shadow / two-volume flags (parsed for length) | A | built (two-volume second set ignored) |
| T3 | vertex formats: packed / float / intensity colour, with or without texture, float or 16-bit UV, offset colour, sprite vertex (4 corners), 17 of the 18 vertex types | A | built |
| T4 | strip assembly (3 slots, parity, end-of-strip), sprites to two triangles, triangle with a non-number / huge vertex dropped (SA2 sky dome) | A | built |
| T5 | float to fixed conversions, orientation culling, degenerate culling, `FPU_CULL_VAL` "small" culling not done | A (culling), C (small) | built |
| T6 | per-triangle setup: edge bias (top-left rule), block-fixed 1/w plane for the ISP (`ze`, `z0`, `dzx`, `dzy`: determinant, reciprocal by a serial divider), TSP planes A / B / C (barycentric weights, per-triangle exponent) | A | built |
| T7 | mip level constant K (min over the three vertices of the largest of four partial derivatives: SA2 ground fix) | A (SA2), B | built |
| T8 | colour / offset colour deltas, UV deltas, U0 / V0 masked into the texture's period (wrap, flip, clamp) | A | built |
| T9 | bounding box in tiles, tile clip, user clip (inside / outside), 240p half-size drawing (`rs_x`, `rs_y`) | A | built |
| T10 | record writer (128-byte records, 16-beat bursts) and object-list binning (OPB blocks of 8 / 16 / 32 words per list type, list-major layout, grow up / down, TA_NEXT_OPB, void entries for volumes) | A | built |
| T11 | memory pools: game's pool, **shared pool** of records and lists (ChuChu), **TA_SPILL** overflow pool in PSRAM (4 MiB a picture) | A (ChuChu stage 8 and others) | built |
| T12 | modifier-volume triangles (opaque / translucent volume lists), cheap shadow | B (character shadows in SA2, JSR) | **cut** in shipping (`MODVOL=0`: lists swallowed, nothing written) |
| T13 | YUV area: TA_YUV_TEX_* macroblock converter, direct-texture area (0x11000000) | B (FMV: Sofdec in many games; JSR / SA1 intro movies) | **stub** (counts + interrupt); direct-texture area dropped |

**O. Object-list walker** (`gpu_olw`)

| # | item | use | status |
|---|---|---|---|
| O1 | region array walk: type 1 and 2 entries, per-tile control word (no write-back, pre-sort, depth kept, last), list pointers | A | built |
| O2 | object-list read (32-byte blocks, links, end markers), ISP record fetch | A | built (no record cache) |
| O3 | background plane at STARTRENDER (ISP_BACKGND_T / D, PARAM_BASE) | A | built |
| O4 | multi-pass per tile (bits 30 / 28), pre-sorted translucency, punch-through layer loop, translucent autosort layer loop | A (PT, translucent), B (multi-pass: KOS writes it every frame) | built |
| O5 | modifier-volume list walk | B | cut (MODVOL = 0) |

**I. ISP** (`isp_tile`)

| # | item | use | status |
|---|---|---|---|
| I1 | per-triangle-tile setup (box, edge values and steps, depth plane), top-left bias, depth modulo 2^35 | A | built |
| I2 | rasteriser (L = 1, row skip) | A | built |
| I3 | depth buffer + tag sets + 1/w in the tag sets, stamp-based clear, background depth | A | built |
| I4 | compare modes (8), depth write disable | A | built |
| I5 | translucent **autosort** (candidate sets, layer passes, `done_more`) | A | built |
| I6 | pre-sorted translucency | B | built |
| I7 | punch-through (layers nearest first, TSP alpha answers) | A (fences, foliage, text) | built |
| I8 | modifier volumes (parity buffers, shadow buffers), intensity shadow | B | cut |
| I9 | depth kept across passes | C | built |

**S. Tile sequencer** (glue): S1 pass queue (two tag sets), S2 tag / 1/w read-out and pixel hand-over to the TSP, S3 start conditions (translucent and punch-through layers start on an empty TSP, first pass of a render invalidates the caches), S4 tile end / write-back start. Use A, built.

**F. TSP front end**

| # | item | use | status |
|---|---|---|---|
| F1 | parameter cache (8 records), record fetch | A | built |
| F2 | perspective-correct barycentrics (reciprocal table, interpolation) | A | built |
| F3 | U / V interpolation, wrap / clamp / flip | A | built |
| F4 | Gouraud colours, base + offset, perspective-correct | A | built |
| F5 | per-pixel mip level; mipmap offsets; trilinear | A (mipmaps), C (trilinear: **deferred**, bilinear on the nearest level) | mip built, trilinear not |
| F6 | texel addressing: twiddled / stride / row-major, sizes 8-1024 (1-1024), 16 / 8 / 4-bit palette, **VQ** with code book | A | built |
| F7 | texel cache 4 KB 2-way, replay, fill engine, code-book cache | A | built |
| F8 | texel decoders: ARGB1555 / RGB565 / ARGB4444, palette (4 formats), VQ; **YUV422** | A; B (YUV: FMV) | built; YUV **cut** (wrong colours); bump = opaque white |
| F9 | per-pixel fog (table), vertex fog, FOG_DENSITY, fog colours | A (Sonic, Crazy Taxi) | built |
| F10 | background plane pixels (no tag in the opaque pass) | A | built |

**B. TSP back end** (`tsp_shade`): B1 bilinear filter, B2 texture / shading instruction (4 modes, ignore texture alpha, use alpha), B3 offset colour, B4 fog blend, B5 alpha test (punch-through), B6 blend (8 x 8 factors, A), B7 two colour buffers, B8 intensity shadow (cut with the volumes), B9 secondary accumulation buffer (**deferred**, C). Built except B8 / B9.

**W. Write-back**: W1 tile read, 0555 / 565 / 4444 / 1555 / 0888 / 8888 packing, K value, alpha threshold, dither (A); W2 FB_X/Y_CLIP; W3 FB_W_SOF1/2 + LINESTRIDE, field select; W4 render to texture (64-bit view); W5 24-bit packed (cut), scaler / flicker filter (deferred, C).

**V. Video**: V1 SPG: 480i / 480p / 240p timings, interlace half lines, SPG_STATUS, V / H-blank interrupts; V2 CPU-facing frame with extra lines (XSH 4 / AXSH, Sonic Adventure movie loop) (B); V3 read-out: FB_R_* formats 0555 / 565 / 0888, line double, pixel double, field modes, border colour; V4 FIFO + long reads + urgency + line concealment; V5 RGB cable / 240p specifics: half-size read-out (`rs_x`, `rs_y`), `pic_de`, black first line (docs/top-line.md); V6 888 packed (cut).

**Y. YUV converter** (stub in shipping: see T13). **M. Memory interface**: the ports of section 2.1 (unchanged).

### Where the area goes and what the performance depends on

* Area (7.2 k ALMs): TSP front end 32 % (texel cache + 4 decoders 14 %, texel addressing 6 %, the rest 12 %), TA 27 %, ISP 16 %, TSP back end 7 %, video 6 %, glue 6 %, walker 4 %. Registers dominate: 10.7 k flip-flops.
* Performance: ISP busy ~60 % of the render (the rasteriser visits every sample of a triangle's row box at 1 pixel a clock, 31-42 % of them covered), the walker's record reads (44-77 clocks each through the PSRAM) 13-23 %, TSP-front waits for texture lines 14 %; the TA ingest is 3-5 % of the CPU phase.
  The **render time on these pictures is latency-bound** (memory latency of one access is 30-70 clocks), so a smaller design with the same access pattern keeps it; a design that changes the request pattern (fewer or hidden reads) can improve it.

## 4. Slices (log)

**How to read the numbers.** The ALM figure of a whole-GPU fit has two noise terms: the seed (+-10 ALMs) and, larger, **the netlist** (a change in one block moves the packing of the others: the same unchanged `gpu_ta` is 1,953 ALMs in one netlist and 1,987 in the next).
A slice smaller than ~50 ALMs is therefore invisible in the whole-GPU ALM mean; the deterministic measures are the block's own ALUTs and registers in the fit report (`tools/gpu_hier.py`) and the block fitted alone (`tools/gpu_fit.sh` with `GPU_TOP`). Every slice row gives both.

| slice | what | block alone (harness, 8 seeds): ALM / regs / ALUT | whole GPU (`he`, 16 seeds): ALM / regs / closed | exact vs golden | performance | status |
|---|---|---|---|---|---|---|
| 0 | the reference (`base_he`, `vid_ref`) | gpu_video 581 / 1,132 / 793 | 7,443 / 11,142 / 12 of 16 | -- | section 2.4 | measured |
| V1 | `gpu_fbread` rewritten (rtl/gpun/gpu_fbread.sv): FIFO written at the push (no 68-bit staging register), readable count derived from the count (no `avail` counter), beats-left counter instead of the end address (no 21-bit register, no 20-bit compare / subtract), line step as an 11-bit register, observation snapshot (`dbg_uf`) removed (port reads 0) | **548** (-33, -6 %) / **1,022** (-110) / 746 (-47); in the GPU: video 447 -> 435, ALUT -34, registers -81 | 7,482 (+39: the other blocks' packing, noise) / **11,054 (-88)** / 15 of 16 | **lock-step equal on every output on every clock**: `tools/gpun_vcmp.sh 40 80` = 6 parameter sets (POL, FD / URG, LONG, XSH) x 40 seeds x fast / slow memories, 480 runs, 0 mismatches (mutations of the beats-left compare and of the line counter are caught); `tools/gpun_cmp.sh`: 8 pictures, video memory after the TA and after the render byte-identical; video output hash of `g54` (374,078 pixels of two fields) identical | TA phase and render clocks **identical to the clock** on the 8 pictures | done, local commit |
| G1 | `gpu_top` glue (rtl/gpun/gpu_top.sv + gpu_sdpram_be.sv): the `fe_*` stage behind `tw_*` removed (the front end's own stage 1 registers the pixel: the tag word's register feeds it, `want` / `pix_go` decide, a pixel not wanted is dropped at once), the write-back queue's RAM written straight from the TSP's pixels (72-bit word = 8 lanes of {byte enable, byte} with the M10K's byte enables, no `acc` / `acc_e` / `bq_wd` registers, no 24-bit packed mode), FOG_DENSITY normalised at the write (no 16-bit register) | glue (map, one seed): ALUT 733 -> 735, registers **1,363 -> 1,154 (-209)**; fits, glue own ALM (16 seeds): `soc` 450 -> 426 (-24), `he` 457 -> 510 (+53: the HP flow's physical synthesis, see below) | `soc` (with V1): **7,176 -> 7,150 (-26)**, closed 13 -> 14 of 16; `he`: 7,443 -> 7,542 (+99), closed 12 -> 15 | memory after the TA and after the render byte-identical on 8 pictures | TA identical; render total +0.03 % (chaos, c31 +0.26 %, jsrcap13 -0.01 %) | done, commit 4ce42801. Registers dropped by 15 % of the glue's but its ALUTs did not change: in the area flow that is -24 ALM, in the HP flow the removed registers freed nothing and the fit added ALUTs (+145 over the GPU, `he` runs duplicate registers to meet 10 ns): the SoC uses the `soc` settings, so G1 counts as a small win there and is noise in `he` |
| D4 | `isp_tile` **row rejection** (rtl/gpun/isp_tile.sv; the user's D4 "row start", redone): a row whose right end (the box's last column) is outside an edge whose step in x is not negative has no covered sample (the edge value there is negative and only grows to the left), so the row is left at its first clock instead of being walked to the end. The setup issues three more products (the edges at the box's right end, k = 5-7 of the same two multipliers, +3 clocks of setup), the walker keeps the right-end values (`rr_e`, stepped by the row step like `rs_e`) and the registered flag `rej_q` joins `skip_row`. **Why not the start at the previous row's first covered sample** (the original D4): counted on the pictures (`sim/gpun/isp_stat.inc`): 38-50 % of the samples the walker visits are in rows with no covered sample (g54: 742,518 samples, 330,414 covered; 272,225 of the others in empty rows, 135,000 in the heads of non-empty rows, tails 5,000); a start at the previous row's first covered sample (exact with two chains from the leftmost vertex's row) saves only 25,000 of them (3 %), the right-end test takes 262,129 (35 %): empty rows are the waste | ISP (map): ALUT 1,885 -> 1,983 (+98), registers 1,639 -> 1,812 (+173); fits (16 seeds, ISP own+below ALM): `soc` 1,192 -> 1,159, `he` 1,191 -> 1,148: the extra logic is not visible in the fit's ALMs (packing, +-40) | `soc` (G1 + D4): 7,150 -> **7,111**, closed 9 of 16 (setup >= 0 in 14; hold misses of -0.01..-0.04 ns in `tsp_texel` -> `tsp_tcache` RAM data pins decide the rest, blocks D4 does not touch); `he`: 7,542 -> 7,393, 9 of 16 | image-identical on 8 pictures (video memory after the render byte-identical); `tb_isp` against the C++ model: 8 seeds x 3 sizes (+ sparse, chase, mesh) PASS | **render clocks: c31 -9.40 %, g54 -7.15 %, jsrcap9 -7.59 %, jsrcap13 -3.54 %, ChuChu -0.8..-1.3 %; sum of the 8 pictures -3.60 %** (29,640,803 -> 28,573,731); TA unchanged | done, commit 5881697f. The estimate of the 10-20 % was too high because the ISP is busy only 29-41 % of the render (g54: 681,000 of 2,342,000 clocks; the rest waits for the walker's record reads, the TSP front end and the write-back): a rasteriser that is faster than this is limited by the traffic around it |
| K1 | `gpu_ta` level constant K: the three vertices' constants made one after the other by one chain (exponent sum, base, sum with the vertex's maximum, clamp) a vertex a clock from KFIN on instead of three chains in parallel; the compare tree and K's register as before, seven clocks later than before but eleven before the record's beat 8 reads it (a simulation check asserts the chain is idle at beat 8) | TA (map): ALUT 3,102 -> 3,040 (-62), registers 1,907 -> 1,885 (-22) | `soc` (G1 + D4 + K1): **7,111 -> 7,060** (7,176 at the start: **-116, -1.6 %**), closed 6 of 16 (setup >= 0 in 13; 3 seeds -0.17..-0.31 in the TA / hold misses -0.07 in the TSP's RAM data pins); `he`: 7,393 -> **7,368** (-75 against v0.2), closed 14 of 16 | TA output byte-identical on 8 pictures; `tb_ta` against the model: MODVOL = 0 and spill builds, 6 seeds each PASS | TA clocks identical (9,341,601), render unchanged | done, commit ac5a07f6 |
| S2 | `tsp_shade`: the lerp's operand A (19 bits a channel) replaced by the 8-bit `a` and one -f per stage (a + nf + p[15:8] + p[7]; lock-step exact against the v0.2 module, 10 seeds x 20,000 clocks, mutations caught) | map: ALUT 968 -> 981, registers 1,529 -> 1,537 | -- | exact | -- | **rejected, not committed**: Quartus had already pruned the 11 high bits of A (only bits 15:8 of A + p reach the result), so the registers and the adder it removes are the same 8 bits; the three-input add maps worse |
| -- | tried and dropped in session 2 (map-only, TA): one 56-bit adder for the accumulator's four modes (+22 ALUT: the separate chains with a final mux are better), `lsc` as a tree of groups of 8 (-18 ALUT: not kept, below the noise) | | | | | |

V1 is small on purpose (it is the slice that proved the method): the read-out was already tight. What it showed: the lock-step bench needs mid-run register writes and slow memories to catch differences (a registered `l_step` that the first version turned combinational
changed the address one clock after a `FB_R_SIZE` write: caught by seed 13 of the matrix); Verilator accepted a signal driven from two `always_ff` blocks that Quartus rejects ("multiple constant drivers"): **every slice must pass a Quartus map before its bench result counts**
(`tools/gpun_fits.sh`'s first step does).

## 5. STATUS AND NEXT

**Where it stands (2026-12-15, end of session 2).** Slices done and committed (local, author tortuga, nothing pushed): V1 (video read-out), G1 (glue), D4 (ISP row rejection), K1 (TA level constant); S2 (TSP back end) tried and rejected. User decisions of 2026-12-15: D1 yes (private record format may change; golden = frame buffer / image), D2 yes (TA +10 %), D3 (ISP at two pixels a clock, parameter `ISP_L`) after the area slices have paid for it, D4 yes now. The cut features YUV and modifier volumes stay out.

**Totals against the v0.2 GPU (harness, 16 seeds, 10 ns; `tools/gpu_blockmean.py`):**

| state | `soc` flow ALM (closed) | `he` flow ALM (closed) | registers (`soc`) | render clocks, 8 pictures | TA phase clocks |
|---|---|---|---|---|---|
| v0.2 (base) | 7,176 (13/16) | 7,443 (12/16) | 10,706 | 29,640,803 | 9,341,601 |
| + V1 + G1 | 7,150 (14/16) | 7,542 (15/16) | 10,467 | +0.03 % | same |
| + D4 | 7,111 (9/16) | 7,393 (9/16) | 10,678 | **-3.60 %** | same |
| + K1 (now) | **7,060 (6/16)** | 7,368 (14/16) | 10,645 | -3.60 % | same |

**-116 ALM (-1.6 %) in the SoC's flow with the render 3.6 % shorter (9 % on SA2 City Escape / JSR, 1 % on ChuChu) and the TA phase identical; 13 of the 16 seeds have setup >= 0 (the TA's scratch RAM -> `pa` path, as before), the closure count falls because of hold misses of 0.01-0.07 ns on the TSP front end's texel address -> texel cache RAM data pins (blocks no slice has touched; `OPTIMIZE_HOLD_TIMING` is not in the `soc` flow)**: above the 25 % guideline, but it is the number to watch (trend rule: restructure if two slices in a row are at <= 10 %). The `he` flow is +-100 ALM noisy from netlist to netlist (G1 +99, D4 -149): do not read single slices from it. The ALM figures are from the whole-GPU harness (ports registered, ~270 ALMs of wrapper in every number).
**This is far short of the ~480 ALM (43 LABs) the 200 MHz CPU needs**: the v0.2 GPU is tight (section 5 of session 1) and what is left is spread over many functions of 20-60 ALM each. What was learned about where it is NOT:
* The registers do not cost much in the `soc` flow: 209 registers out of the glue gave -24 ALM; the added 173 registers of D4's right-end values gave nothing visible. ALUTs (map) are the better predictor, and only logic removed counts.
* A function moved from parallel to serial pays only when each item is large against the multiplexers that share it (K1: three 14-bit adder chains and clamps, -62 ALUT; the bounding-box compares, the accumulator's four modes, the shifter's passes are not: tried or estimated, the muxes eat it).
* The lerp operand A of the back end was already 8 bits (Quartus prunes the rest): S2 has nothing to take.

**Decisions / questions for the user:**
* D3 (ISP L = 2): not started: the slices have paid -116 ALM in the SoC's flow, the L = 2 option was +526 in the ablation of the cut features. A design that shares the edge evaluators would still duplicate stages S2-S4 (leading zeros, float, compares, the buffers' write: ~500 ALM); it cannot be "well below +526" without a different depth pipeline. Expected gain (from D4's transfer: of the ISP clocks removed by D4, 73 % showed up in the render): L = 2 halves the ~470,000 samples of g54 / 695,000 of c31 that remain, so about -6..-8 % render on SA2 and JSR scenes, 1-2 % on ChuChu (where the ISP is not the limit). **For ~+500 ALM that is not a trade for a SoC that is 480 ALM over; recommended: keep `ISP_L` = 1** (the parameter route is unchanged: `L` of `isp_tile` / `gpu_top` still exists in the v0.2 code that rtl/gpun keeps; nothing of it was touched). The cheaper performance lever is outside the ISP: the render is 60-70 % ISP-idle (waiting for the walker's record reads), a walker that reads the next record while the ISP works (ISP_HOLD showed what a change of the hand-over does: -4.5 % c31 but +3.5 % jsrcap13, so it is not free).
* D1/D2 (format and TA speed freed): the one TA function with a large upper bound, the record emit (-382 ALM upper bound), turned out not to be a candidate for a cheap rewrite: its 15-source multiplexer is the beat layout the TSP front end reads (12 beats of 36-64 bits); the arithmetic in front of it is only ~110 ALM (two 25-bit differences, four 9-bit differences, two 25-bit masks and selects, two pixel clamps). Moving it into the datapath (the pre-adders `pa` / `pb` are idle during EMIT) needs one more stage of the beat's registers, which costs what it saves. A re-layout of the record that makes every beat two whole scratch words would shrink the multiplexer to 2-3 sources but is a rewrite of the TA's micro-program, the TSP front end's beat read and the walker's cb together (~1 week), for an expected -150..-250 ALM: **decision needed whether that is worth it**.
* The next-biggest identified functions (ALM, upper bounds from the ablations): TA shifter 170 (a log shifter of 57 bits: no cheaper form found), TSP mip level 130 (mostly the two 26-bit barrel shifts by the level in stage 9), texel cache + decoders 1,009, texel addressing 460 (2 DSP). None has a cheap exact rewrite; each needs the 8-picture memory comparison and a bench of its own.
* Pictures: Sonic Adventure 1 / Crazy Taxi / SF3 captures are still missing (see section 1); with D1 used (a changed record format) the comparison would be the frame buffer region of the dump only (the pictures all keep the byte-exact compare now).

**Next steps, if the campaign goes on (in the order I would take them):**
1. Make the pictures: run Sonic Adventure 1, Crazy Taxi and SF3 in `tb_snap` and capture `.pic1` files (extends the gate).
2. Walker prefetch (the render is 60-70 % ISP idle): read the next record while the ISP is busy (O1); measure the render, then decide on D3.
3. TSP front end: the mip level shifts (-60 .. -130) and the texel address path, one slice each, lock-step against `tsp_front_ref` where the interface stays.
4. The TA record re-layout above (if D1's freedom is wanted for area).
5. Hold margins on the TSP front end -> texel cache RAM data pins (a register stage or `no_rw_check`): the closure count in the `soc` flow is dominated by 0.01-0.07 ns hold misses there.

**How to resume.**
* Environment: `. tools/gpu_cfg.env` (shipping parameters, macro TA_SPILL, unused observation outputs); Quartus 25.1 at `~/altera_std`, `LM_LICENSE_FILE=~/LR-217485_License.dat`; Verilator `~/local/usr/bin/verilator`.
* Fits: `GPU_OVERLAY=1 tools/gpun_fits.sh <tag> 16` (16 seeds, batches of 8, waits for the machine; `GPU_MODE=soc` for the SoC flow; `GPU_TOP=<block> GPU_PARAMS=...` for a block alone) then `tools/gpu_summary.sh <tag>`; `tools/gpu_hier.py study/gpu-new/<tag>_b0/fit_s1.rpt <depth>` for the per-block table; `tools/gpu_pathblocks.py <tag>` for the critical paths by block; `tools/gpu_abl.sh`, `tools/gpu_src_abl.sh`, `tools/gpu_ta_abl.py`, `tools/gpu_front_abl.py`, `tools/gpu_abltab.sh` for ablations.
* Benches: `make -C sim/gpun frame RTL=ref` and `RTL=new` then `tools/gpun_run.sh ref|new` and `tools/gpun_cmp.sh` (the eight pictures in `/tmp/pocket-dreamcast/gpun_caps`: copy from `~/dc-capture` if /tmp was cleaned: `sa2/c31.pic1.*`, `sa2/ground/g54.pic1.*`, `chuchu/*cap*.pic1.*`, and `/tmp/chu_run/{jsrcap9,jsrcap13,big_*}.pic1.*` if still there); `tools/gpun_vcmp.sh` for the video lock-step.
* New slice recipe: copy the module to `rtl/gpun/<same name>.sv` (or write it new), keep the ports, build `sim/gpun` with `RTL=new` (the overlay), compare; add a lock-step bench against `*_ref` when the module is cycle-exact; map it with Quartus (`gpun_fits.sh` does) because Verilator accepts multiple drivers; fit 16 seeds in both flows; add the row to section 4.
* Pitfalls met: `pgrep -f` / `ps | grep` patterns that appear in the shell command that runs them kill that shell (use bracket patterns in script files); the old `tools/gpu_fits.sh` is the block-fit tool of docs/gpu-area.md (this campaign's batch script is `tools/gpun_fits.sh`); `sim/gpu/tb_video.cpp` fails on the unchanged v0.2 RTL (its model has no line concealment): it is not a golden.

