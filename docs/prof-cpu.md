# The CPU side of Jet Set Radio's attract mode (branch `prof-cpu`, 2026-12-09)

Goal (docs/profile-jsr.md): the title flyover of Jet Set Radio (Europe) from 9.2 pictures a second towards 20, on the one 100 MHz clock, **without audio** (`NO_AUDIO=1`), by the CPU's
stalls and instruction cost only (the SoC agent owns `dc_dma`, the TA, the SDRAM controller and the GPU). Everything here is **measured** in the RTL simulation of the whole console
(`tools/jsr_bench.sh`: the five Flycast snapshots of the flyover on the Pocket's release configuration, `NO_AUDIO=1`) unless it says otherwise. Clocks are of 10 ns; the "build phase" is the
benchmark's continuous figure (`TA_LIST_INIT` to the last list end of the picture), the picture rate is quantised in V-blanks of 16.68 ms (5, 6, 7 V-blanks = 12.0, 10.0, 8.6 a second).

## 1. Result

| | pictures / s | build phase | wait to the V-blank | per snapshot (guest 55 / 65 / 75 / 85 / 95 s) |
|---|---|---|---|---|
| `prof` (before) | **9.50** | 95.1 ms | 9.7 ms | 9.46 / 10.90 / 8.56 / 8.56 / 9.99 |
| `prof-cpu` (this branch, section 3: 1 + 2 + 3) | **10.31** | **90.1 ms** (-5.0 ms, -5.3 %) | 6.4 ms | 9.99 / 11.99 / 9.46 / 9.99 / 9.99 |

`tools/jsr_bench.sh` with `NO_AUDIO=1` (16 pictures, 50 M clocks a snapshot). The picture is 0.5 M clocks shorter in the CPU's build; with the SoC agent's tail (-0.44 M for the DMA burst) the two
add. **The CPU alone does not reach 12 a second** (5 V-blanks needs -16 % of the build + tail, -24 % in the heavy scenes: the build is -5 % here): the stalls that are left are the FP unit's own
latencies (FTRV 26, FIPR 23, FMA 9, the divide 16 clocks in a chain per vertex), and the work that would take them down is beyond +300 ALMs (section 7).

## 2. What the profile said once the wait loop was taken out

`tb_snap` now leaves the game's wait loops out of its issue-slot accounting (`+idle=8c227a,8c227b,8c225b`, the `IDLE=` variable of `tools/jsr_bench.sh`; docs/profile-jsr.md counted them, which made
the front end look 0.3 M clocks worse). The build phase of one picture, 8.65 M clocks (pictures of snapshots 5, 9, 13), **measured**:

| clocks a picture | | |
|---|---|---|
| issued (3.7 M instructions, 1.07 slots each) | 3.87 M | |
| FP hazards | **2.45 M** (28 %) | 30 % of them behind an exclusive FIPR / FTRV in flight (the loads and FLDIs behind it are 20 %), 38 % waiting for an FMA result, 12 % for a load, 11 % for the background divide |
| operand-cache replay | 0.89 M | 43.8 K line fills of 31 clocks |
| instruction buffer empty | 1.10 M | I-fills 0.35 M, replay refill 0.13 M, EX redirects 0.10 M, ISS redirects 0.04 M, **the decode held by an SR / FPSCR writer 0.09 M (all FSCHG)**, the rest one clock of DQ -> DEC after each of the 330 K redirects |
| load-use, misc | 0.27 M | |

New statistics in `tb_snap` (all printed per picture or at the end of the run): `FEPIC` (the clocks the issue register is empty, by what the front end waits for, and the redirects by kind),
`BRSTAT` (every executed branch by delay slot / direction / outcome / prediction), `FPSTAT` (`+define+FPSTAT` and `SNAPCF="-CFLAGS -DFPSTAT"`: the FP hazard clocks by the stalled operation and by
what it waits for), `ISST=<pc> ISSN=<n> ISSC=<cycle>` (the issue clock of the next n instructions after that pc), `PIC2` with the PREFs.

* **Branches** (three pictures of snapshot 9): non-delayed forward BT / BF 352 K, 85 K mispredicted (the one-bit, 64-entry BHT is right 76 %); backward 70 K, 7 K mispredicted;
  **BT/S, BF/S forward 157 K, 101 K taken and predicted not taken**; BT/S, BF/S backward 100 K, 12 K mispredicted; RTS 95 K (predicted at ISS), JMP / JSR 96 K of which **67 K (indirect calls
  through a register loaded just before) redirect from EX**; BRA / BSR 91 K. An EX redirect costs about 3.5 clocks: 83 K a picture = 0.3 M clocks.
* **The vertex loops** (`0x8c235026`, `0x8c296fd8`, `0x8c237646`: `ftrv xmtrx,fv4; fmov @r3+,fr0..; fipr fv12,fv0; fldi1; fdiv; fmul ...`) take about 110 clocks a vertex, 15 K vertices a picture:
  FTRV 26 clocks and FIPR 23 clocks each alone in the FPU, then the divide (29), then the dependent multiplies and adds. The four loads of the next vector behind FTRV read no register and only waited for it.
* **PREF**: the game issues 58 - 64 K `pref @Rn` of cacheable lines a picture (the vertex copy loops: the source lines); 77 % of them find the line in the cache already; the RTL treated every one as a no-op.

## 3. What was done (build phase on snapshots 5 / 9 / 13, 36 M clocks, six pictures; before: 98.0 ms, 9.22 pictures / s)

Every change is a macro (the default is the release), measured one at a time against the one before; the CPU's ALMs are the synthesis estimate of `tools/cpu_vqm.sh` (ALUTs: +160 for 1).

| # | change | macro | build phase | CPU ALMs | note |
|---|---|---|---|---|---|
| 1 | **FDIV two quotient bits an iteration** (`sh4_fpu_divsqrt`): the remainder against D, 2D and 3D by three subtractors at once, 14 iterations, 16 clocks instead of 29; FSQRT stays one bit on the first | `NODIV4` gives the old divider back | 96.1 ms (**-1.9**) | +115 | bit-identical (80,000 random vectors of `tools/test_fpu.py divsqrt`, flags included) |
| 2 | **FP loads and FLDIs pass a FIPR / FTRV in flight** (`sh4_fpu` `xv`, `ov_pass`): they read no register and land before the sequencer writes (its first write is at the 21st clock, measured); not into FVn / FVm, not into the matrix bank, not with exceptions enabled | `NOFPUOV`, only with `FIPR_SER = 1` | 95.0 ms (**-1.1**) | +16 | the vector's numbers are kept in `v_trv / v_fvn / v_fvm` (a load in E overwrote the captured micro-op) |
| 3 | **PREF of a cacheable main-RAM line prefetches it** (`sh4_dcache`: the machinery of the next-line prefetch with the game's PREF as the trigger; the next-line naming stays off, `NOPF`) | `NOPREF` | 93.6 ms (**-2.5**, with 1) | +50 | needed the fix of section 4; 5 % of a build phase |
| | all three (the five-snapshot run of section 1) | | 90.1 ms vs 95.1 | | |
| 3b | the next-line prefetch itself (what `NOPF` removes), same fix | no `NOPF` | 93.9 ms (-2.2, with 1) | +49 | **fails timing** (`ea_q -> pf_rdy`, -0.57 ns in one fit); with 3 together 92.9 ms: not used |
| 4 | instruction cache 64 KiB direct mapped | `ICACHE_DM64` | 97.0 ms (-1.0) | +4 | **+33 M10K: 303 of 308 in the fit** (270 without): not used, the M10K are the device's last |
| 5 | FSCHG does not hold the decode (a copy `sz_d` of SZ that the decode toggles, resynchronised after every flush) | `FSCHG_SPEC` (off) | 94.9 ms (-0.1 on 2) | +12 | the 87 K clocks of bubbles go, the FPU hazards behind them stay: not worth the decode path |
| 6 | BHT for forward BT/S, BF/S | (removed) | 94.9 ms (0.0) | | 100 K fewer mispredictions, 70 K new predicted-taken bubbles: nothing |
| 7 | a load / FLDI may pass a FIPR for 14 clocks instead of 8 | `OVW14` | 95.1 ms (0.0) | | nothing |
| 8 | FDIV / FSQRT issue behind a FIPR / FTRV (operands on ports 2 / 3, result held until the sequencer has read its last operand, a FIPR's FVn / FVm elements free once read) | `FPU_OV2` (off) | 94.6 ms (-0.4 on 2) | +30 | the loop is bound by the fcmp / branch / fmul / fmac chain after the FIPR, not by the divide: passes 700 random programs; not worth its logic on `hz` |

Per picture the three together are 0.5 M clocks (the build phase is 5 % shorter); the pictures that were 7 V-blanks and become 6 are snapshot 9's second and third and all of snapshot 11's (116.8 -> 100.1 ms), and snapshot 7 is 5 V-blanks (83.4 ms) in all four pictures (11.99 a second).

## 4. A bug the prefetch had (and why it was off)

`sh4_dcache`: a load that misses while a prefetch runs is queued (`dm_v`); its fill starts when the prefetch ends. That path did not clear `pf_invd` / `pf_bad`, so the fill began with the
prefetch's "victim already invalidated": the line it replaces was never invalidated, and when the fill was not made valid (a store took the data RAM's port from one of its beats: `lost`) the
beats of the new line stayed in the data RAM under the old line's valid tag. Jet Set Radio's stack words then read back as the words of a code line, the `fmov fr2,@r2` after the interrupt return
took a data address error (`EXPEVT 0x100`, `TEA = 0x8c2770e2`, an odd halfword pointer) and the exception handler re-entered it for ever (snapshots 9 and 13 at 7.4 - 7.8 M clocks; the
shadow-memory debug (`PF_DEBUG`, `PF_DEBUG_JSR`) found the second fill of the line with `lost = 1` and the first `LOAD WRONG` at the stack word). Fixed (two lines); `tests/asm/cachepf1.S` is the
directed test (a PREF, a miss behind it, stores that spoil its fill: it ends with `exit = 21` without the fix). The next-line prefetch had the same bug; random programs with `+cache` (300 seeds)
had never reached it.

## 5. Area

CPU alone (`tools/cpu_vqm.sh`, synthesis estimate): **5,907 -> 6,087 ALMs (+180), 8,045 -> 8,261 ALUTs (+216)**: DIV4 +115, FPU overlap +16, the PREF trigger about +50. The whole design
(`MAP_ONLY`, the release recipe + `NO_AUDIO=1`) went 26,645 -> 26,708 combinational ALUTs (the synthesis of the rest moves a little between runs). Whole system in the fits of section 6:
**17,414 - 17,522 ALMs (94 - 95 %)**, M10K 270 of 308 (88 %). The budget of +300 ALMs is not used up; the +33 M10K of the 64 KiB I-cache is what was refused.

## 6. Fits (`tools/prof_fit.sh`: `tools/nightly.env` + `NO_AUDIO=1`, the CPU as the netlist of `tools/cpu_vqm.sh`, `pocket_batch.sh`, router effort as the release)

| round | configuration | seed: ALMs, worst setup slack of the 16 analyses | what failed |
|---|---|---|---|
| pcf1 | 1 + 2 + 3b (next-line prefetch) + 4 (64 KiB I-cache) + 5 | 7101: 17,997, -0.147; 7102: 17,556, -0.449; 7103: 17,972, -0.623 | GPU (`tsp_texel`, `rs_y`); CPU core `w_p1.data -> m.t_val` and `dq_v -> dq_ir`; **`ea_q -> pf_rdy`** of the next-line prefetch (-0.57): 3b dropped |
| pcf2 | 1 + 2 + 3 + 4 | 7201: 17,444, -0.375; 7202: 17,414, -0.090; 7203: 17,439, -0.645 | GPU TA (`r7 -> sr_wd`, `ta_list_cont -> g_taf.fr`) twice; once `ea_q -> dm_a` (-0.09, fixed in RTL: `dm_a` follows the load in MEM without the tag compare in its enable) |
| pcf4 | 1 + 2 + 3 (**the release**: DM32, 270 M10K) | 7202: 17,522, -0.776; 7401: 17,465, -0.131; 7402: 17,485, -3.709 | CPU `pw2_a -> st.S_WAIT` (-0.44, the store-conflict compare in front of the miss start, old logic), FPU `m.v -> pend` (-0.13, old logic); GPU `tsp_front` (-3.7, a bad placement) |

**No seed closed: there is no kit.** (Nine seeds, the rule of the campaign: no kit counts unless the worst setup slack is >= 0.) The CPU paths that fail are the ones the CPU already had at the edge
(docs/cpu-perf.md: the release itself needed a sweep, seed 841); none of them is on logic of this branch except `ea_q -> dm_a`, which is fixed. A fourth round of three seeds (the same netlist, `tools/pocket_batch.sh` on it) was refused by the permission system and **not retried**; it is the next step (or the SoC agent's GPU fixes, which carry
most of the failing paths).

## 7. Verification

* `tools/regress.sh quick` with `FIPR_SER=1` and with `FIPR_SER=0`: pass (system tests incl. the new `cachepf1`, 40 + 40 + 40 + 20 random integer programs with caches and waits, 30 + 15 + 15 random FP, directed FP).
* `tools/diff_fp.sh` against the tree before the changes (`FPMIX=vf` the new mix of FIPR / FTRV among loads, FLDIs, divides and every other FP operation, `qf`, `pf`): about 1,500 programs (the release and the `FPU_OV2` variant) plain,
  with `+dwait +ilat`, with `+cache`: the dumps are identical; `tools/irq_fp.sh` (`FPMIX=vi`, `qi`) 70 programs x 10 interrupt clocks: the interrupt changes nothing. Mutations: dropping the group check of
  the overlap, or its read-time check (`FPU_OV2`), is caught (`diff_fp` DIFFERENT); the overlap's window is asserted in the RTL (a load landing in a clock of the sequencer's write stops the run).
* Random programs with `+cache` on the release's cache (`DCACHE32`, `DCACHE_EF`, `NOPF`): 250 integer + 60 FP seeds; the directed cache tests pass.
* **TA beat stream** (`+talog`) of the first two pictures of snapshots 5, 9 and 13, `prof` against `prof-cpu`: identical beat by beat (snapshot 9: 273,432 beats; 13: 250,544 beats).
* **BIOS boot** (`sim/soc` `make bios`, the release macros, 100 M clocks, `FIPR_SER=1`): `prof` and `prof-cpu` give **the same result in every counter**: last pc `8c0db2a0` (the disc-wait loop), 44,099 audio samples,
  13,499,956 pixel enables (9,211,540 with DE), 60 V-syncs, 526,553 main-CPU accesses to the sound block, 951,860 sound-CPU fetches, 1,354,730 video-memory writes, 0 SDRAM chip errors, the same 6 zero reads
  and 53 dropped writes (the BIOS's code up to there has no FDIV, FIPR / FTRV or PREF of cacheable data, so the pure-timing changes leave it cycle for cycle the same).
* `PF_DEBUG` (shadow memory) found the bug of section 4; `+define+FPSTAT` and the tb statistics are simulation only.

## 8. What to test on the Pocket

A kit does not exist (section 6). When the coordinator has one from the merged tree: Jet Set Radio (the title, left alone: `tools/fps_from_capture.py --thr 1.0` on 32 s of the 60 Hz output;
expected +0.8 a second from this branch alone, 9.2 -> about 10.0), then **Sonic Adventure** (first hardware run of the PREF prefetch, the divider and the FIPR / FTRV overlap: look for flicker in
the vertex output, a wrong normal or a hang in a scene change) and the BIOS boot; Street Fighter III and Ikaruga use the same FPU code.

## 9. Dropped, and what would be done next

* **The branch side**: the 83 K EX redirects a picture are 0.3 M clocks, but the three kinds that could be predicted better (forward BT/S taken 34 K, indirect JSR 22 K, forward BT/BF 28 K a picture)
  gained nothing measured (6) or need a target buffer on the fetch path (+150 - 300 ALMs, and the I-cache index is already a worst path).
* **FIPR / FTRV back to back** (the next vector operation starting while the first one's results are still in the FMA pipeline, about 10 clocks a vertex = 0.15 M): needs a second sequencer context.
* **A bypass of the FPR write port into the issue-stage read** (one clock less per dependent FP operation, about 0.15 M): four 32-bit muxes on the read ports (130+ ALMs) on the critical path.
* **A dot-product unit** (`FIPR_SER = 0`, +900 ALMs) would take FTRV to 15 and FIPR to 12 clocks: -0.3 M, out of budget.
* **Critical-beat-first for the I-cache fill**: about 0.04 M, the next fetch has to wait for the line anyway.
* 20 a second is not reachable (docs/profile-jsr.md 4.5); with the SoC agent's tail the build phase would have to drop another 10 ms for 12 a second.
