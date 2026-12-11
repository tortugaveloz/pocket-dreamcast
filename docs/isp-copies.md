# The ISP's copies of one triangle's data (branch `isp-copies`, 2026-12-11)

Goal: fewer flip-flops (and the ALMs that hold only registers) in `isp_tile`, with bit-exact pictures. In the fit, 2,513 ALMs hold registers only; a triangle's data was held
in four layers: the command buffer (`gpu_top` `cb`, 231 bits), P0 (a copy of the command's fields and the setup's working registers), RO (the setup's results:
edge steps, depth plane, tag, box, edge and depth values) and W (the walker's running values and steps, a copy of RO taken at `ro_take`).

## Result in one line

Five commits with no cost beyond 13 instead of 9 clocks of setup in a triangle-tile pair: **`isp_tile` 1,695 -> 1,507 ALMs (synthesis, `blk_map.sh`), registers 2,319 -> 1,857;
whole build (`area_map.sh`) 18,618 -> 18,590 ALMs (estimate), registers 23,291 -> 22,838**, render clocks +0.04 .. +0.81% on five test pictures. One more, optional macro
`ISP_HOLD` (off): `isp_tile` 1,412 ALMs, whole build 18,541, registers 22,583, render clocks +0.8 .. +6.4%.

How to read the ALM figures: the whole-build estimate counts a register as free when it can sit in an ALM that has logic, so it hardly sees the register-only ALMs that are the
point here (the ALUT count of a whole build moves +-80 between runs, docs/prof-area.md); `isp_tile` alone (virtual pins) is the better ruler for ALMs saved by registers; only a fit says what
the LABs do. The registers fed by registers that went (-453 registers in the whole build, -462 in `isp_tile`) are mostly register-only ALMs, two to the ALM.

## Commits (on night-full2 0e7e921)

`isp_tile` alone, Pocket parameters (`tools/blk_map.sh isp_tile L=1 MODVOL=0`, area technique, ALMs "needed" estimate), one synthesis at a time:

| Commit | What | ALMs | ALUTs | Registers | Clocks | Status |
|---|---|---|---|---|---|---|
| base | night-full2 | 1,695 | 1,826 | 2,319 | | |
| `a3990f4` | the edges' steps (`a`, `b`) written to `ro_ea` / `ro_eb` straight from the setup's subtractors in the clock that feeds the multipliers; `m1_ea .. m2_eb` (2 x 2 x 21 flip-flops that carried the same numbers beside the multiplier pipeline) go | 1,646 (-49) | 1,827 | 2,235 (-84) | 0 | commit |
| `3ddac01` | the depth's low-half sum waits in `ro_z` (35 bits; `(low + (high << 17)) >> 4 = low >> 4 + (high << 13)`, the low 4 bits were never used) instead of a 45-bit `zlo` | 1,630 (-16) | 1,833 | 2,200 (-35) | 0 | commit |
| `38ff829` | edge functions in 32 bits (`EE`) instead of 35: the first sample is saturated at +-2^30 and a walk over a 32 x 32 tile adds less than 2^30 (31 columns and 31 rows of steps of under 2^24, as `a = ya - yb` is 21 bits and the step is `a * 16`), so a saturated value keeps its sign and the sign is all that is ever read; `isp_model.h` and docs/gpu.md say 2^30 | 1,611 (-19) | 1,801 | 2,173 (-27) | 0 | commit |
| `7893568` | P0 keeps the triangle until the walker takes it; W's steps (the 6 differences, one subtractor each, which also feed the multipliers' operand muxes), depth plane, tag, cmp, zwd, box, and mv are loaded from P0 at `ro_take`. RO holds only the 3 edge and 1 depth values. `ro_ea .. ro_meta`, `ro_seg*`, `ro_by*`, `ro_mv`, `ro_busy` go | 1,543 (-68) | 1,874 | 1,923 (-250) | +4 clocks to a pair's setup (13 from P0 to RO instead of 9): see below | commit |
| `a87c330` | the third addend of the products (the edge's bias, z0 << 4) is chosen from P0 in the adder's own stage instead of going through `m0_add` / `m1_add` (2 x 38 flip-flops); needs P0 kept (previous commit) | 1,507 (-36) | 1,838 | 1,857 (-66) | 0 | commit, new path: P0 / `m1_k` -> 1 LUT -> 45-bit 3-input adder -> `m2_s` |
| `09e382d` | **macro `ISP_HOLD`, off**: `gpu_top`'s command buffer is P0 (`isp_tile` `HOLD`, `HOLDT`): the vertices, bias, depth plane and tag are read from `cb` and the walker's registers until the take, and `gpu_olw` does not start the next record's read (nor `gpu_top` take an interim burst) before `p0_idle` | 1,412 (-95) | 1,837 | 1,598 (-259) | the next record's read, 20-30 clocks, no longer overlaps the setup: see below | optional (macro) |

Whole build (`tools/area_map.sh`, the Pocket build as released, synthesis only, one at a time):

| Tree | ALMs (estimate) | ALUTs | Registers |
|---|---|---|---|
| night-full2 0e7e921 | 18,618 | 27,295 | 23,291 |
| HEAD, no macro (= `a87c330`) | 18,590 (-28) | 27,349 (+54) | 22,838 (-453) |
| HEAD with `ISP_HOLD` | 18,541 (-77) | 27,345 (+50) | 22,583 (-708) |

`isp_tile`'s own ALUTs are +56 (the six steps' subtractors and the third addend's select against the muxed operands and the register copies they replace); no other entity moved by more than the run-to-run noise.

## Verification (the same recipe for every commit)

* **Pictures** (`sim/soc` `tb_frame`, the Pocket's GPU parameters `-GISP_L=1 -GMODVOL=0 -GYUV=2`, the whole 8 MiB of video memory compared with the base's, not just the picture):
  0 bytes differ on ChuChu stage 1 (snapshot 88) and stage 8 (snapshot 25), Sonic Adventure 2 City Escape (`~/dc-capture/sa2/c31`), JSR (`cap13`) and Street Fighter III (a
  snapshot of the scratchpad's earlier capture), for the stack up to `38ff829`, for HEAD without the macro and for HEAD with `ISP_HOLD`.
  `tools/spill_check.sh` (TA_SPILL, three replays each), run on HEAD without the macro and on the tree with HOLD always on: ChuChu stage 1 (snapshot 88): 370 pixels of 76,800 differ from the no-limit picture without TA_SPILL,
  0 with it; stage 8 (snapshot 25): 36,617 without, 0 with. The same figures in both runs.
* **Render clocks** (frame bench, clocks of one picture; the ISP is busy 10 - 42% of a render, the TSP is what a picture waits for):

| Picture | base | `a3990f4` .. `38ff829`, `a87c330` | HEAD (no macro) | with `ISP_HOLD` | triangle-tile pairs |
|---|---|---|---|---|---|
| ChuChu stage 1 | 3,918,115 | 3,918,115 (0) | 3,919,691 (+0.04%) | 3,997,613 (+2.03%) | 8,522 |
| ChuChu stage 8 | 2,262,871 | 2,262,871 (0) | 2,264,851 (+0.09%) | 2,344,923 (+3.63%) | 7,322 |
| SA2 City Escape | 2,992,387 | 2,992,387 (0) | 3,016,491 (+0.81%) | 3,136,177 (+4.81%) | 11,590 |
| JSR (cap13) | 5,483,257 | 5,483,257 (0) | 5,519,141 (+0.65%) | 5,833,415 (+6.39%) | 34,619 |
| SF3 | 1,927,202 | 1,927,202 (0) | 1,929,836 (+0.14%) | 1,941,984 (+0.77%) | 4,166 |

  A pair costs +0.2 .. +2.1 clocks with the setup kept in P0 (the first triangle's setup is hidden behind the previous walk unless the walk is under about 13 clocks) and a further 2.9 .. 10.9 with `ISP_HOLD`
  (the next record's read, 20-30 clocks, now starts at the take). JSR attract is CPU-bound (84.7 ms build phase against a render of 31-32 ms); the pictures that could feel it are the render-bound ones
  (SA2, ChuChu stage 8).
* **Benches** (`sim/gpu`, `make gput gputn gpu isp`): `gput` / `gputn`, seeds 1-16, `+walker=1` and `+ta=1` (64 runs): every run "0 bytes differ"; the verdicts that FAIL are the bench's own
  "video: underflow" ones (in the base too, 8 of 64, they move with the timing). The commits with no clock cost give bench lines identical to the base's *including
  cycles and memory reads* (`a3990f4` .. `38ff829` against the base, `a87c330` against `7893568`). HEAD without the macro: identical to `a87c330`; with `ISP_HOLD`: identical to the commit before it was a macro.
  `gpu` (interim ISP commands): 16 seeds, 0 bytes differ. `tb_isp` (the ISP against the model; L = 2 and 4, 9 option sets x 12 seeds: `+mesh`, `+chase`, `+vols`, `+lat`, `+size=3000`, ...; and `+size=8000`, 20000, 30000 x 6 seeds for the saturation):
  all 168 RTL runs and all 36 saturation runs PASS in every variant (the 48 `+mesh` runs print the model's own check only); the cycle counts of the commits without clock cost are the base's. A mutation (the walker's `p0_idle` wait taken out) makes `gput` fail with 98 .. 14,684 bytes differing: the benches see a broken HOLD contract.
* **JSR snapshot bench** (`tools/jsr_bench.sh`, snapshots 7 and 9, 30 M clocks, whole console, the Pocket's configuration): JSR attract 11.24 pictures/s, CPU build phase 84.7 ms, 3 pictures,
  periods 83.4 / 83.4 / 100.1 ms in the base, in HEAD without the macro and with `ISP_HOLD`: the picture rate and the build phase do not move. The clocks of the events do (the render is a little longer, the CPU's
  next picture is not waited for): "render took" (clocks, snapshot 7: three pictures; snapshot 9: two) base 3,061,080 / 3,115,268 / 3,139,596 and 3,156,890 / 3,272,043; HEAD without the macro 3,078,498 / 3,136,328 / 3,166,898
  and 3,177,930 / 3,296,874 (+0.57 .. +0.87%); with `ISP_HOLD` 3,212,208 / 3,268,813 / 3,281,450 and 3,369,546 / 3,503,088 (+4.5 .. +7.1%; the render is 32-34 ms against 31-32 ms, still under the CPU's 85 ms).
* **Not run**: Quartus fits (the orchestrator's), `tools/regress.sh` (the CPU is untouched), SF3's 240p build.

## Timing risk (no fit: reasoned)

* `a3990f4`, `3ddac01`, `38ff829`: no new path. `ro_ea` / `ro_eb` are loaded from the same subtractors as `m0_a1` / `m0_a2` (fan-out 2); `ro_z` has an adder where `zlo` had one; the edge arithmetic is 3 bits shorter.
* `7893568`: W's step registers' D is a 21-bit subtraction from P0 (was a register copy); their enable is `ro_take`, the late signal that already enabled ~240 registers, so the enable path is the same
  and the data path is one subtractor (about 2 ns) behind P0's registers. `p0_v` gets `ro_take` in its enable. `start` loses `ro_busy` (one input less). The hazard / row-end predictors read `bseg0 ..` (P0's) instead of `ro_seg0 ..`: same depth.
  The skip-row path (`w_edx[24]` sign and `w_e` sign -> `skip_row` -> `w_adv` -> `ro_take`) is untouched: `w_edx` stays a register.
* `a87c330`: P0 / `m1_k` -> select -> the 45-bit three-input adder -> `m2_s`: one LUT more on the addend's side (the products arrive from the DSP output registers a little later than a P0 register);
  the carry chain is the long part of that stage. If the fit shows it, revert this commit alone (+76 registers, no clock change).
* `ISP_HOLD`: `cb`'s registers (gpu_top, 231 + the walker's tag registers) now feed the comparators, the subtractors and the DSP operand muxes directly: more fan-out per register, and placement of `cb` between the
  walker and the ISP. No logic level is added.

## Candidates not taken

| Candidate | ALMs | Clocks | Why not |
|---|---|---|---|
| Ping-pong slots for RO / W (a pointer instead of the copy at `ro_take`) | 0 | 0 | both slots are live while a triangle walks and the next is built: the same 2 x (126 + 104) flip-flops, plus a 2:1 read mux per bit (absorbed in the walker's adders but not in `skip_row`'s sign tests) |
| W reads P0 for the whole walk (no copy of the plane and tag; the next triangle waits in `cb`) | est. -50 | +9 .. 13 per pair, always | the setup is no longer hidden behind any walk; worse ratio than `ISP_HOLD` |
| RO's edge and depth values written straight to W's row-start registers (`rs_e`, `rs_z` are RO's) | est. -65 | +9 per pair | the products of the next triangle could only start when the walker has finished |
| Depth in 34 bits (`EW`) | -6 registers | 0 | not provably exact: a triangle with a clamped slope (dzx under 1 pixel wide) can leave [0, 2^33] on a covered pixel, and the clamp reads bits 34 / 33 |
| Row-start registers `rs_e`, `rs_z` (131 flip-flops) replaced by `w_e - n * edx + edy` | est. -60 | 0 | a 5 x 25-bit product on the walker's next-row path (a DSP in front of `w_e`), and the skip makes `n` vary |
| Tag / ze / cmp pipeline (`s1_tag` .. `s4_tag`, 96 flip-flops) as the previous triangle's tag plus a select bit a stage (a take is at least 13 clocks apart, S1 .. S4 hold at most two triangles) | net 0 | 0 | 24 flip-flops for the previous tag and a 24-bit mux in front of S3 cancel the 48 flip-flops saved |
| Box registers `bsx`, `bsy`, `bseg*`, `bby*` in place in `ix0 .. iy1` | net 0 | 0 | each of the 64 flip-flops needs a 2:1 select for the clamp; Quartus already merges `bseg0` with `bsx`'s bits |
| `cb` (231 bits) in M10K | -90 for 8 M10K | 0 | the record's beats land at bit offset 48 + 64 k of the buffer (not on a RAM word boundary), the reads need all 231 bits in one clock (8 M10K for a 256-bit port, 11 ALMs an M10K); not tried |
| M10K for `ro_e`, `ro_z`, `p0_meta` | | | a single entry of 130 - 230 bits written once and read in parallel: 4 - 6 M10K each for under 65 ALMs; same objection |
| the same trick (hold, no copy) for `gpu_olw`'s `rw[]` and `tsp_front`'s `stag[]` | | | not looked at: `rw` is read by five states, two in one clock; `stag` is compared in parallel (docs/dsp-m10k.md 12) |

## What to merge

All five commits without the macro (`a3990f4` .. `a87c330`) are 0 clocks (four of them) or +0.04 .. +0.81% render clocks (one) for -188 ALMs in `isp_tile` and -453 registers. If the fit shows `a87c330`'s adder as a worst
path, drop that commit only. `ISP_HOLD` stays off: -95 ALMs more for up to +6.4% render clocks.
