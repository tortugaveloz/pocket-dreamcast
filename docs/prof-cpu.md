# The CPU side of Jet Set Radio's attract mode (branch `prof-cpu`, 2026-12-09)

Goal (docs/profile-jsr.md): the title flyover of Jet Set Radio (Europe) from 9.2 pictures a second towards 20, on the one 100 MHz clock, **without audio** (`NO_AUDIO=1`), the
CPU's stalls and instruction cost only (the SoC agent owns `dc_dma`, the TA, the SDRAM controller and the GPU). Everything here is **measured** in the RTL simulation of the whole
console (`tools/jsr_bench.sh`: the five Flycast snapshots of the flyover on the Pocket's release configuration, `NO_AUDIO=1`) unless it says otherwise. Clocks are of 10 ns;
"build phase" is the benchmark's continuous figure (`TA_LIST_INIT` to the last list end of the picture), the picture rate is quantised in V-blanks of 16.68 ms.

## 1. Result

| | pictures / s | build phase | (five snapshots, 16 pictures, 50 M clocks each) |
|---|---|---|---|
| `prof` (before) | **9.50** | 95.1 ms | 9.46 / 10.90 / 8.56 / 8.56 / 9.99 per snapshot |
| `prof-cpu`, the commits below | RESULT_RATE | RESULT_BUILD | RESULT_SNAPS |

The rate is a staircase (5, 6, 7 V-blanks a picture = 12.0, 10.0, 8.6 a second): the build phase is the figure to read; a change of 1 ms there is 0.1 M clocks.

## 2. What the profile said once the wait loop was taken out

`tb_snap` now takes the game's wait loops out of its accounting (`+idle=8c227a,8c227b,8c225b`, `IDLE=` of `tools/jsr_bench.sh`; the profile of docs/profile-jsr.md counted them,
which made the front end look 0.3 M clocks worse). The build phase of one picture, 8.65 M clocks (mean of the pictures of snapshots 5, 9, 13), **measured**:

| clocks a picture | | |
|---|---|---|
| issued (3.7 M instructions, 1.07 slots each) | 3.87 M | |
| FP hazards | **2.45 M** (28 %) | 29 % of them behind an exclusive FIPR / FTRV in flight (the quick loads / FLDIs behind it are 20 %), 38 % waiting for an FMA result, 12 % for a load, 11 % for the background divide |
| operand-cache replay | 0.89 M | 43.8 K line fills of 31 clocks |
| instruction buffer empty | 1.10 M | I-fills 0.35 M, replay refill 0.13 M, EX redirects 0.10 M, ISS redirects 0.04 M, **SR / FPSCR writer holding the decode 0.09 M (FSCHG)**, the rest one clock of DQ -> DEC after each of the 333 K redirects |
| load-use, misc | 0.27 M | |

New statistics in `tb_snap` (`FEPIC`, `BRSTAT`, `FPSTAT` with `+define+FPSTAT`, `ISST` issue trace, PREF counters in `PIC2`):

* **Branches** (three pictures of snapshot 9): non-delayed forward BT / BF 352 K, 85 K mispredicted (the one-bit, 64-entry BHT is right 76 %); backward 70 K, 7 K mispredicted;
  **BT/S, BF/S forward 157 K, 101 K taken and predicted not taken**; BT/S, BF/S backward 100 K, 12 K mispredicted; RTS 95 K (predicted at ISS), JMP / JSR 96 K of which **67 K
  (indirect calls through a register loaded just before) redirect from EX**; BRA / BSR 91 K. An EX redirect costs about 3.5 clocks: 83 K a picture = 0.3 M clocks.
* **The vertex loops** (`0x8c235026`, `0x8c296fd8`, `0x8c237646`: `ftrv xmtrx,fv4; fmov @r3+,fr0..; fipr fv12,fv0; fldi1; fdiv; fmul ...`) take about 110 clocks a vertex, 15 K vertices a picture:
  FTRV 26 clocks and FIPR 23 clocks each alone in the FPU, then the divide (29), then the dependent multiplies and adds. The instructions behind FTRV (the four loads of the next vector, the
  `fldi1`) read no register and only wait for it.
* **PREF**: the game issues 64 K `pref @Rn` of cacheable lines a picture (the vertex copy loops: the source lines); 77 % of them find the line in the cache already; the RTL treated every one of
  them as a no-op.

## 3. What was done, with the gain of each (build phase on snapshots 5 / 9 / 13, 36 M clocks, six pictures; before: 98.0 ms, 9.22 pictures / s)

| # | change | macro | build phase | CPU ALMs (synthesis estimate) | note |
|---|---|---|---|---|---|
| 1 | **FDIV two quotient bits an iteration** (`sh4_fpu_divsqrt`): the remainder against D, 2D and 3D at once, 14 iterations, 16 clocks instead of 29; FSQRT unchanged on the first subtractor | `NODIV4` gives the old one back | 96.1 ms (**-1.9**) | +115 | bit-identical (80,000 random vectors of `tools/test_fpu.py divsqrt`, flags included) |
| 2 | **FP loads and FLDIs pass a FIPR / FTRV in flight** (`sh4_fpu` `xv`, `ov_pass`): they read no register and land before the sequencer writes (first write at its 21st clock, measured); not into FVn / FVm, not into the matrix bank | `NOFPUOV` | 95.0 ms (**-1.1**) | +16 | the vector's numbers are kept in `v_trv / v_fvn / v_fvm` (a load in E overwrote the captured micro-op) |
| 3 | **PREF of a cacheable line prefetches it** (`sh4_dcache`: the machinery of the next-line prefetch, with the game's PREF as its trigger; the next-line naming stays off, `NOPF`) | `PREF_PF` | 93.6 ms (**-2.5**, with 1) | + about 50 | needed the fix of section 4 |
| 3b | the next-line prefetch itself (what `NOPF` removed), same fix | no `NOPF` | 93.9 ms (-2.2, with 1) | +49 | **fails timing** (`ea_q -> pf_rdy`, -0.57 ns in a fit): not used |
| 3c | both | | 92.9 ms (-3.2, with 1) | | |
| 4 | I-cache 64 KiB direct mapped | `ICACHE_DM64` | 97.0 ms (-1.0) | +4, **+34 M10K (303 of 308 in the fit)** | not used: the M10K are the device's last |
| 5 | FSCHG does not hold the decode (a copy of SZ that the decode toggles) | `FSCHG_SPEC` | 94.9 ms (-0.1 on 2) | +12 | the 87 K clocks of bubbles go, the FPU stalls behind them stay: dropped (opt-in) |
| 6 | BHT for forward BT/S, BF/S | `BHT_DLY` | 94.9 ms (0.0) | | 100 K fewer mispredictions, 70 K new predicted-taken bubbles: dropped (reverted) |
| 7 | 14 clocks of passing window instead of 8 | `OVW14` | 95.1 ms (0.0) | | dropped |
| 8 | FDIV / FSQRT behind a FIPR / FTRV, WAR refinement | `FPU_OV2` | OV2_RESULT | | OV2_NOTE |

All together (1 + 2 + 3 + 4, the first configuration measured on the five snapshots): **10.31 pictures / s, 89.2 ms**; without the I-cache (4): see section 1.

## 4. A bug the prefetch had (and why it was off)

`sh4_dcache`: a load that misses while a prefetch runs is queued (`dm_v`); its fill starts when the prefetch ends. That path did not clear `pf_invd` / `pf_bad`, so the fill began with the
prefetch's flag "victim already invalidated": the line it replaces was never invalidated, and when the fill was not made valid (a store took the data RAM's port from one of its beats, `lost`)
the beats of the new line sat in the data RAM under the old line's valid tag. Jet Set Radio's stack words then read back as the words of a code line: the exception handler's `fmov fr2,@r2` took a
data address error, the handler re-entered it for ever (snapshots 9 and 13 at 7.4 - 7.8 M clocks; the shadow-memory debug (`PF_DEBUG`, `PF_DEBUG_JSR`) found the second fill of the line with
`lost = 1` and the first `LOAD WRONG` at the stack word). Fixed (3 lines); `tests/asm/cachepf1.S` is the directed test (a PREF, a miss behind it, stores that spoil its fill: it fails
without the fix, `exit = 21`). The next-line prefetch had the same bug; it is also why it had never run on a real game.

## 5. Area, timing, fits

(see section 6 for the table)

## 6. Fits and kits

FITS_TABLE

## 7. Verification

VERIF

## 8. Dropped, and what would be done next

* **The branch side** (`BHT_DLY`, bigger tables, a BTB): the 83 K EX redirects of a picture are 0.3 M clocks, but the three kinds that could be predicted better (forward BT/S taken 34 K, indirect
  JSR 22 K, forward BT/BF 28 K a picture) gain nothing measured or need a target buffer on the fetch path (+150 - 300 ALMs, the I-cache index is already a worst path).
* **FSCHG** (opt-in `FSCHG_SPEC`): measured -0.1 ms.
* **A bypass of the FPR write port into the issue-stage read** (one clock less per dependent FP operation, about 0.15 M): needs the 4 x 32-bit read-port muxes, 130+ ALMs and the critical path.
* **FIPR / FTRV back to back** (the next vector operation starting while the first one's results are in the FMA pipeline, about 10 clocks a vertex = 0.15 M): needs a second sequencer context.
* **Critical-beat-first for the I-cache fill**: about 0.04 M, the next fetch has to wait for the line anyway.
