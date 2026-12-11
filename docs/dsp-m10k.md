# Moving logic from ALMs to the spare DSP blocks and M10K RAMs (branch `dsp-m10k`, 2026-12-11)

Goal: 300-500 ALMs of headroom on the 5CEBA4 (fit of `night-final`: 18,103-18,220 ALMs, DSP 59 / 66, M10K 283 / 308, block memory bits 1.66 M of
3.15 M) by putting logic into the 7 free DSP blocks and 25 free M10K. All numbers are synthesis (`tools/area_map.sh` of the whole Pocket build as
released, or `tools/blk_map.sh <entity>`, the area technique, balanced mode), compared with the same recipe on the base. "ALMs" is the synthesis's
`Estimate of Logic utilization (ALMs needed)`; the fit differs from it by a few percent, never in the sign of a change this size.

## Result in one line

One change is worth committing: the object-list walker's list block in a block RAM, **-92 ALMs (whole build, synthesis), 2 M10K, no DSP**.
Everything else that was measured saves 0 to 68 ALMs per 2-3 DSP or M10K and most of it needs an extra pipeline stage to meet 100 MHz:
about 20-25 ALMs a DSP block at best. With 7 DSP the whole DSP route is worth about 150 ALMs and a pipeline stage in the FPU / texture front end, not
the 300-500 that the fit needs. The remaining ALMs are in logic that is neither a multiplier, nor a table, nor an indexed array (below, "Where the
ALMs are").

## Candidates

Base for the whole-build numbers: `night-final` 54d3529, `tools/area_map.sh base`: 27,446 ALUTs, 23,488 registers, 18,748 ALMs (synthesis estimate),
59 DSP, 1,660,012 block memory bits. ALM figures of a single entity are `blk_map.sh` (its ports as virtual pins; the entity's own number, not additive to
the whole build's: packing differs).

| # | Entity | What | ALMs saved (synthesis) | DSP | M10K | Latency | Risk | Status |
|---|---|---|---|---|---|---|---|---|
| 1 | `gpu_olw` | the list block `lw[8]` x 32 (256 flip-flops and an 8:1 x 32 read mux) in a block RAM (4 x 50 bits used), read a clock ahead from the next `li` | **-92** whole build (ALUTs -100, registers -198); entity 555 -> 493 | 0 | +2 | none, except +1 clock when the walker enters a block at its entry 6 or 7 (state `W_LRD`; the last beat is written at the edge where the first read of that block is taken) | read address `li_n` is a function of `st`, `vm_ready`, `lq_e` (the RAM's own output) and `cmd_v`: one more path into the RAM's address register | **committed** (`gpu_olw: the list block in a block RAM`) |
| 2 | `tsp_front` | `U9 >>> lvl9`, `V9 >>> lvl9` (two 26-bit arithmetic shifts by 0..10) as `U9 * one-hot` in two DSP blocks | -46 (3172 -> 3126) | +2 | 0 | 0 if the DSP is on the combinational path of stage 9 (U9 register -> multiplier -> `sat16` / `wrapped` -> `tsp_texel`'s `u0`): a multiplier is 3 ns where the mux levels are 1.5 | high: needs a registered product = one more stage in the front end (delay lines, `vs[]`, `sl[]`, ...) | not committed |
| 3 | `sh4_fpu_fma` | R4's right shift of the addend (`ssh = s52 >> d3`, sticky from the shifted-out bits) as a coarse 8:1 shift plus a fine shift by one-hot multiplication, 3 slices of 18 x 8 | -68 (834 -> 766) | +3 | 0 | needs the DSP inputs registered: one more FMA stage for every FP operation | high (R4 is already a 100 MHz path) | not committed |
| 4 | `tsp_front` | the mip offset `ti_mip` (3 adders of 23 bits and `tri4`) and the level's masks `um9` / `uc9` as one 512 x 26 ROM (dual read port, 2 M10K), address from stage 8 | -13 (3172 -> 3159) | 0 | +2 | none | low | rejected: 6 ALMs an M10K |
| 5 | `gpu_ta` | the E3 accumulator (`acc +- prod`, `|acc|`: three adders and a select) as one adder with the operand inverted | **+66** (1978 -> 2044) | 0 | 0 | none | | rejected: the dynamic pre-logic does not fit the ALM's adder inputs; Quartus' own mapping is better |
| 6 | `gpu_ta` | the same as a DSP accumulator (`acc <= acc +- pa * pb`, load by a select) | -2 | 0 | 0 | -1 stage (the `prod` register) | | rejected: Quartus (25.1 Lite) does not infer an accumulator for a 27 x 27 product |
| 7 | `isp_tile` | `m2_s = p1 + p2 + add` fused with the two products (chain adder) | 0 (2544 ALUTs both ways) | 0 | 0 | | | rejected: no chain-out is inferred; the three-input add stays in ALMs |
| 8 | `sh4_fpu_fma` | R5's `eff ? ll - ss : ll + ss` as one adder `ll + (ss ^ eff) + eff` | **+9** | 0 | 0 | | | rejected: Quartus already shares what can be shared |
| 9 | `gpu_ta` | E5's shifter as `$signed({fill, shx}) >>> sh` instead of the 113-bit logical shift | -8 | 0 | 0 | none | none | too small to be worth a commit |
| 10 | `sh4_fpu` | the FPR file (4 ports x 32 x 32, MLAB: about 20 ALMs a port) in M10K | est. 4 x 20 | 0 | +4 | `qr` is the registered, held read: with a RAM in front of it every FP read takes a clock more (the RAM's own output cannot be held without re-reading) | high | not attempted |
| 11 | `sh4_regfile` | the integer register file (3 ports x 2 x 32 x 32 MLAB) in M10K | est. 3 x 40 | 0 | +6 | the file is read asynchronously in the issue stage; the read address would have to be known a clock earlier | very high (CPU critical path) | not attempted |
| 12 | `gpu_olw` | `rw[8]` (the region entry's words, 150 registers, five reads at `ro + k`) | est. < 50 | 0 | +1..2 | prefetch states (a few clocks a tile) | medium | not attempted: the words are used by five different states, two of them in one clock (`no_trn`, `no_pt`), so every word's needed bits would be registers anyway; the write-side muxes replace the read-side ones |
| 13 | `gpu_top` | `cb[6]` (the ISP's command buffer, 231 registers) | | | | | | rejected: the ISP reads every field in one clock at `tri_acc` |
| 14 | `gpu_ta` | the 26-bit restoring divider (about 110 registers + 60 ALUTs) as a reciprocal table + DSP multiplications | est. 50-80 | 2 | 2 | several | | rejected: must be bit-exact against `ta_model.h`; not worth the risk for what it saves |

## What the measurements say

* **DSP.** The 59 blocks are 36 x "Independent 27x27", 14 x "Two independent 18x18", 1 x "Sum of two 18x18", 8 x "Independent 9x9" (one
  multiplier in each). Every real multiplier of the design is already in a DSP (`sh4_mul`, FMA, ISP setup, TSP interpolation and shading, TA, AICA channel,
  the two constants in `dc_g1` / `dc_discfeed`). What is left to put in a DSP is barrel shifters (a shift by a one-hot multiplication), and the DSP is on
  the combinational path then: at 100 MHz it needs its inputs registered (one stage more), which is a latency change in the FPU or the texture front end.
  A shifter's saving is about 1.5-2 ALUTs a bit for the three finest levels: 20-25 ALMs a DSP block.
* **M10K.** The tables the build still has in logic are tiny (`ti_mip`, `um9` / `uc9`, `dadj`, `mask2`): a table is worth about 6 ALMs an M10K
  (candidate 4). The block RAM that pays is the one that replaces a **wide register array with a wide read mux**: candidate 1 is 46 ALMs an M10K. There is
  no other array like it left that is read through one port: the arrays that remain in registers (`stag`, `ml` / `ce` / `mw`, `cb`, `ro_*` / `w_*` /
  `p0_*` of the ISP, `m_nrm` / `m_err`, `q_h`) are read in parallel by compares, by the next stage, or by the CPU's fetch.
* **Quartus** shares add / subtract and maps `a * b + c * d` of 27 bits and the accumulators by itself or not at all; restructuring the arithmetic
  by hand (5, 8) came out worse.
* The synthesis report counts (whole build): ALUTs 27,446, registers 23,488. In the fit, **2,513 ALMs hold registers only** (no LUT): they are the
  registers whose D is another register (no logic in front): in the synthesized netlist (`quartus_cdb dreamcast --vqm=...` after `area_map.sh`, the D
  input's driver of every `dffeas`), 1,926 flip-flops are fed by a flip-flop and 4,458 by a flip-flop with an enable. That is where the remaining area
  is, not in multipliers or tables (groups below).

## Where the ALMs are (registers fed by registers, synthesis netlist, whole build)

Largest groups of flip-flops whose D input is a flip-flop (no logic): they cost half an ALM each when nothing shares their ALM.

| Registers | Where | What |
|---|---|---|
| 231 | `gpu_top` `cb[]` | the command buffer between walker and ISP (needed: read in parallel) |
| 150 | `gpu_olw` `rw[]` | the region entry |
| 144 | `tsp_front` `stag[]` | the slots' tags (the compare is in parallel) |
| 128 + 96 | `isp_tile` `p0_meta` / `ro_meta` | the triangle's depth plane, held in P0 and again in RO |
| 63 x 4, 60 x 2 | `isp_tile` `w_edx` / `w_edy` / `ro_ea` / `ro_eb`, `p0_x` / `p0_y` | edge steps, held in P0, RO and W |
| 80 + 72 | `tsp_tcache` `ce[]` / `ml[]` | the misses' details (four texels) |

The ISP's triangle setup keeps its data in three layers of flip-flops (P0: the command's fields; RO: the setup's results, "built in place and the next
triangle's products start when the walker has taken it"; W: the walker's running values and steps): about 1,000 flip-flops in `isp_tile` are copies fed
by registers. Whether a layer can go without costing ISP throughput is for the ISP's owner to judge; it is not a DSP / M10K change and was not tried.

M10K that could be given back for another use (no ALM change, only M10K): the 12 beat RAMs of `tsp_front` (8 deep, 21 M10K for 643 bits of width: merging the beats that
share a read address saves about 4), nine 64-deep `aica_ram`s with the same read address (9 M10K -> 4 with one RAM and byte enables), the `gpu_delay`s
(one M10K each, 16 deep).

## Verification of candidate 1

* `sim/gpu`: `make gput gputn`; seeds 1-16, `+walker=1` and `+ta=1`: every verdict equal to the base's (the bench's own flaky "video: underflow" seeds 5 and 9
  fail in both; "0 bytes differ" everywhere), the bench's cycle counts with `+ta=1` identical to the clock (the TA's lists start at entry 0); with `+walker=1` the
  bench's own lists start in the middle of a block and the +1 clock moves its random memory phases (counts differ by up to a few percent either way).
* `tools/area_map.sh`: 27,446 -> 27,346 ALUTs, 23,488 -> 23,290 registers, 18,748 -> 18,656 ALMs (estimate), block memory bits +200, DSP 59.

JSR snapshot bench (`tools/jsr_bench.sh`, snapshots 7 and 9, 30 M clocks each, base 54d3529 against a7ef71e): **identical**. Every one of the 88 + 73
event lines of the two logs (V-blanks, list ends, DMAs, STARTRENDER, RENDERDONE, "render took") is at the same clock; JSR attract 11.24 pictures/s,
CPU build phase 84.7 ms, render 31 / 32 ms in both. (The TA's lists start at entry 0 of their blocks, so the extra `W_LRD` clock never occurs there.)

Not run: `tools/regress.sh` (the CPU is untouched), Quartus fits (not allowed in this task: the orchestrator's). The timing risk of candidate 1 is one new
path into the RAM's address register; the RAM's output feeds only the list entry's decode as `lw[li]` did.
