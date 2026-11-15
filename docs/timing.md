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
