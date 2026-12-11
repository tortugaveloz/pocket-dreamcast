# Timing closure: shorter logic on the paths that fail (branch `timing`)

Whole-system Pocket fit (AICA_NULL=1, no overlay, baseline extras `router_ns`), seeds 1-6 (later 1-4). Slack = minimum of all
setup / hold / recovery / removal "Worst-case" lines of sta.log (slow 85C, slow 0C, fast 85C, fast 0C). No constraint, clock
or synthesis option was changed.

| round | RTL | slack s1..s6 (ns) | clean |
|---|---|---|---|
| tm0 | 03a9ec8 (baseline) | -0.228 -0.323 -0.028 -0.189 -0.296 -0.096 | 0/6 |
| tm1 | up to 9b26602 | +0.040 -0.559 -0.001 -0.148 +0.047 +0.024 | 3/6 |
| tm2 | + fma compare, x_* enable | +0.093 -0.406 -0.898 -0.084 | 1/4 |
| tm3 | + queue count candidates | -0.143 +0.073 +0.030 -0.184 | 2/4 |

ALMs 17,169-17,213 (tm0) -> 17,222-17,289 (later rounds); LABs 1,842-1,848 in all. The failing set moves with the placement: each
round's worst path is a different class, so a seed is decided by whichever near-critical class the placer leaves worst.

## Changes (each commit says what and why)

- dc_sdram: the four timers load from the registered command (act_q / pre_q / wr_q / rd_q / acta_q), the decisions read the compares
  masked in the clock after a command (e_* = f_* & ~strobe). Cycle for cycle identical (bench counts and latencies equal to the old RTL).
  The decision path no longer ends in the timers and their compares (q_m / st / s_addr_q -> ca / cp / f_ras / f_rp was the worst
  class of the baseline). tRCD=1 cannot be expressed any more: mutations per mask instead.
- sh4_alu / sh4_core: SHAD's sign fill is a registered bit (e.shf); rr_keep is a register; the exception sequence registers load
  while idle; the fetch queue count's candidates are formed apart (dc_i0 / dc_i1 only choose).
- sh4_fpu: tr_on from its own terms; sh4_fpu_fma: C > P for both sources of C, selected afterwards.
- gpu: kill_box compare without adder; fog's exponent sum+1 registered; tsp_shade fin() one adder; tsp_tcache issue pointer's next
  value formed apart.
- dc_top / dc_sys: ROM / flash image flags and the register-read state decided where they are registered. dc_onchip: one-hot TMU channel.

## Not fixed (seen in the reports)

- sh4_dcache sel_ub / ev_q -> raw_ld -> sign extension -> w_p1.data (-0.56 in one seed): ten-odd terms in the load-data OR, then the
  sign select; the wires dominate (5.6 of 10.4 ns).
- gpu_ta r7 -> fx_ov -> fixv -> creg (-0.41): the overflow tests of seven modes on a 57-bit value, then the saturation mux.
- gpu_olw lw[li] -> lp (-0.36); tsp_front cp -> off15 (-0.18); the issue's `stall` -> iss -> qc / rr_i_v (-0.14..-0.18);
  sh4_fpu register-file read -> cmp_tr (-0.18); dc_sys pb_addr (fanout 115) -> rq_oc (-0.14).

## 2026-12-10 (branch `ring-dpad`): the 40 whole-system fits of the original-resolution ring + D-pad kit, and the cycle-identical changes after them

40 fits of `AUDIO=1 MACROS_DROP="TC_BLK RSCALE VID240" MACROS_ADD="VMEM_OLD RING_LEAN"` with `NODIV4 NOPREF NOFPUOV` (seeds 10001 - 10140, 18,174 - 18,277 ALMs) all fitted and none closed: the median worst slack is -0.35 ns, the
closest -0.007 (10121), -0.018 (10021), -0.092, -0.098, -0.103, -0.103, -0.142, -0.145, -0.155. Survey: the worst endpoint of every register (slow 85 C and 0 C, 3000 endpoints a model) of 56 finished fits, grouped by (start, end)
(the classes below; the counts are the seeds, of the 33 whose worst slack is above -0.4, where the class is below zero).

| class (start -> end) | seeds | change |
|---|---|---|
| the pad mapping `dc_padmap` -> `dc_sdram.pf_d` (the Maple data): its setting bits (`synch_3` of the bridge's setting) are merged by the fitter into the TA's shift-register RAM (`shneg5_rtl_0`), so the path started at an M10K (1.6 - 2.7 ns of wire) | 5 of 33 (17 of 56, -0.37) | `core_top`: the mapped pad (`pm_dpad`, `pm_jx`, `pm_jy`) is a register (the pad lags the keys by one clock) |
| the issue cone: `stall` (FPU `pend` / `ser_q`, `ib0.h_*`, `sr_md`, `m.t_we`, `dec_ds`) -> `iss` -> `dec_take` -> `dq_load` -> the enables of `dq_ir` / `dq_pc` / `dq_pz` / `fpc` / `qc` / `shd_a_q` / `dstep` | 12 of 33 (-0.36) | `sh4_core`: `dqds`, the late terms last (below) |
| `w_p*.data` / `e.sal` / `e.va` -> `m_p0.data` / `m.t_val` (forwarding mux, adder or compare, select) | 9 of 33 (-1.0) | the two-group `t_val` of the `dpad` branch ported (the mapper gives the same netlist: no effect in this flow); the rest not changed |
| `ea_c` (the data cache's MEM-stage address) -> `ub_hit` / `conflict` -> `serve` -> `st.*` / `rr_e_v` / `e_kill` / `rr_keep` | 9 of 33 (-0.66) | not changed (see below) |
| the TA's sequencer: `urom` -> `pc` / `wcnt` / `c.post`, `f_cnt` -> `eblk` / `wcnt` / `pc`, `rq_v` / `bcnt` / `c[].wr` -> `ta_ready` -> the input FIFO's `fr`, scratch RAM -> `pa` | 10 of 33 (-0.58) | `gpu_ta` (below); `ta_ready` -> `fr` without an extra clock only partly; the scratch RAM -> `pa` not changed |
| `tsp_front` DSP `cp` -> `base15` / `off15` (the product's 2.6 ns of wire to the adder, then the clamp) | 3 of 33 (-0.5) | not changed: needs a clock (the stage after the DSP) |
| `isp_tile` `s_l` -> `s4_bet` / `s4_gtp`, `dc_sdram` `q_m` -> `pre_q` / `q_d`, `dc_top` `h.poc` -> `h.d` (the write queue head's enable), `tsp_tcache` tag RAM -> `busy` / `mq` | 2-3 each | the `isp_tile` / `dc_sdram` changes of the `dpad` branch ported; the rest not changed |

Changes (cycle for cycle: nothing below moves a clock):

* `sh4_core`, the issue cone. `dqds` (= `dq_v & dec_ds`) is a register of its own, with the same terms as `dec_ds` / `dq_v` (`stall`, `d_go`, `kd`, `boundary` start from it: the first LUT of the 7-seed `dec_ds -> d_go -> stall -> iss -> dec_take -> dq_load` chain is gone).
  `iss = iss_b & ~irq_hold & ~stall`; `dec_take`, `dec_take_nx`, `dq_load_nx` are formed as `~late & (early0 | (early1 & ~irq_hold & ~stall))` with the registered terms (`dtn0`, `dtn1`, `dql0`, `dql1`) formed apart: the redirect, the interrupt's
  hold and the stall - each three LUT levels from registers - now meet in one LUT that is the clock enable of the DEC registers, not in a chain of four (stall -> iss -> dec_take -> t -> dq_load). A `(* keep *)` on the four terms
  was tried and dropped (the post-map slack of `ib0.v -> dq_ir` -0.04 against +1.4, +22 ALUTs more). Post-map static timing of the CPU netlist (no wires: the cells' delay alone; it is a relative figure, one LUT level is 0.5 - 0.6 ns here and 1.2 - 1.8 ns in the fits):
  `fpu.pend -> dq_ir` 1.15 -> 1.61, `ib0.h_tt -> dq_ir` 2.17 -> 2.82, `m.t_we` 1.70 -> 2.34, `ser_q` 1.45 -> 2.10, `sr_md -> dq_ir` 1.29 -> 1.83, `dec_ds -> dq_ir` -0.41 -> `dqds -> dq_ir` +0.60, `m.v -> dq_ir` -1.37 -> +1.63,
  `dq_v` -0.84 -> +1.36, `rr_e_v` -0.57 -> +0.86. Worse in that metric: `dstep -> dq_ir` -0.73 -> -2.33 (`d_last` = the decode of `dq_ir` and the compare with `dstep` is now the longest input of the final LUT; `dstep` is a source in 2 of 56 fits).
  Area: the CPU netlist 8,042 -> 8,075 combinational ALUTs, 4,562 -> 4,563 registers.
* `gpu_ta`: the micro-program ROM carries the kind's compares (`x_wait`, `x_wnz`, `x_wge2`, `x_chk`, `x_emit`, `x_lcem`, `x_lcne`, `x_op`) as extra word bits (the same values the compares of `u0` gave, decided when the ROM is written: `fe` / `pg_done` / `hold` /
  `op0` / `em0` start at the ROM's output register without the compare levels); `wcnz` = `wcnt != 0` as a register; `c_wrp` / `c_xyp` = the OR of the pipeline's stages 2 - 8 `wr` / `xy` flags, registered from stages 1 - 7 (`drained` and `tri_go`, which gate the
  input FIFO's read and every sequencer start, are one LUT of registers, not an eight-input OR); `fc_le16` = `f_cnt <= 16` as a register (`pg_start` of an emit). `gpu_ta` 2,788 -> 2,793 ALUTs, 1,748 -> 1,750 registers, the ROM 18,432 bits in the same two M10K.
* `core_top`: see the table.
* Ported from the `dpad` branch (7456db6; the `sh4_dcache` part was in already): `isp_tile` `ro_take`, `dc_sdram` `m_hit` from per-bank row compares, `sh4_core` `t_val` as two groups.

Not changed: the data cache's `ea_c` compares -> `serve` -> `st` (three levels of 29-bit compares, two of `serve`, three of the state's next value: a restructure of `st` needs the miss machine's state coding, not done here), the ALU's forwarding -> adder / shifter -> `m_p0.data` and the compare unit
-> `t_val` (the mapper rebuilds the same chain of eight LUTs whatever the grouping; it would need the compare unit's byte partials registered in MEM, which moves `t_val`'s consumers), `d_last` as a register (the decode depends on FPSCR.SZ, which can change while the instruction waits in DQ),
the DSP -> `base15` clamp (a clock), the TA's input FIFO read (`tap_ready` -> `fr`, a clock).

Verification (every one against the tree before the changes, `sim/rb_*` = the CPU's simulators built with the ring-dpad recipe's CPU macros `ICACHE_DM32 ICACHE_HASH DCACHE_EF DCACHE32 NOPF BHT1 NODIV4 NOPREF NOFPUOV`):
660 random programs (integer and FP, with `+dwait` / `+ilat` / `+cache`, core and core + caches) and 600 FP programs of the mixes q qi v vi p f (with interrupts at two clocks): the logs (cycles, retired, misses) and the dumps byte-identical;
a deliberate mutation of the late terms (`dq_load_nx` without `~stall`) is caught by all 660; `tools/regress.sh quick` PASS (default macros) and the same suite on the recipe's macros (only `icache2`, which expects the other cache, fails, as in the tree before);
`tb_ta` (`make tan`) seeds 1 - 8 and four other rates: PASS and the same clocks busy; `gputn` `+ta=1` and `+walker=1` seeds 1 - 14: the logs identical (cycles included); `tb_isp` L = 1 and 2 seeds 1 - 8 with `+lat=3` and `+mesh`: identical; `tb_sdram` seeds 1 - 6 at two rates: identical;
`make sys` smoke seeds 1 - 8: PASS (default macros), and with the recipe's whole-system macros the same lines as before the change; BIOS boot, 100 M clocks, the recipe's whole-system macros (`make bios FIPR_SER=1`, the release macros without `TC_BLK` / `RSCALE`, plus `VMEM_OLD RING_LEAN NODIV4 NOPREF NOFPUOV`): the whole log byte-identical to the tree before (last pc `8c0db2a0`, 13,499,956 pixel enables, 9,211,540 with DE, 60 V-syncs, 1,372,033 video-memory writes, 0 SDRAM chip errors).
