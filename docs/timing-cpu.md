# Timing of the SH-4 CPU for the complete configuration (branch `timing-cpu`)

Every change here is timing only: the same instruction results at the same clocks. Each one is a separate commit. Post-map figures are from the CPU netlist
(`quartus_map`, then `quartus_sta -post_map`: no wires, so only the level count and the fan-out matter; the carry chains of the adder are left out with a false path
where the logic around them is judged). The slack of the fits is the figure that counts (section "Fits").

Verification of each change: `tools/regress.sh` (full, `FIPR_SER=1`, `VEXTRA="+define+FPUSHARE +define+FPUOV"`), the JSR bench (`tools/jsr_bench.sh`, DEFS `+define+NO_AUDIO +define+FPUSHARE +define+FPUOV`,
SNAPS=9, CYCLES=30000000: CPU build phase 97.8 ms before and after), and for the ALU `tools/alu_eq.sh` (4 M random vectors against the ALU of the revision before, all outputs).

## 1. The fetch queue count: both values of d_last formed apart (4b5b542)

Cone before: `dq_ir -> seq_lastidx -> d_last (dstep == lastidx) -> dc_i0 / dc_i1 -> qn_k / qn_d / qr_k / qr_d -> qc_xy -> qc`. The RTL formed the four candidate sums
apart, but the mapper merged "late ? x - 1 : x" back into one adder whose operand carries d_last: `Add16~0 -> ~2 -> ~3 -> ~9 -> qc~6`, four LUTs behind d_last (family A1 / A2).
After: the candidates are lookups on `qc`, `pzw` and the response's offset (no "- 1" of an expression); the next count is formed for d_last = 0 and for d_last = 1
(`qc_nx_l0`, `qc_nx_l1`: `(* keep *)`, they hold iss, the response flag, qc != 0, pzw) and d_last is the select of the last mux. Behind d_last: `d_ent.sqlast` (the LUT of d_last) and one LUT.
Post-map worst path to `qc`: -4.50 -> -2.06 (8 levels from `dq_ir` -> 5), CPU combinational ALUTs 7,683 -> 7,635, registers unchanged. The VERILATOR check of the candidates (`qc_nx` against `qc - dq_load + enq_n + pzw`) stays.

## 2. The ALU's "other ops" result as one AND-OR (793cb93)

Cone before: `w_p1.data / e.va -> opa mux -> alu|Mux19~0 -> ~2 -> ~7 (the case on the opcode) -> w0d~50 -> ~51 -> ~52 -> m_p0.data` (family C1, 7 LUTs).
After: `fres` is the OR of the operand terms (a & b, a | b, ... one per op) each with a one-hot select `rs_oth & (op == A_x)`, decoded from registers (early); the result selects of the shift and of
the other group (`e.rs[1]`, `e.rs[2]`) enter the ALU and gate `res_shd` / `res_oth`, so `w0d = (rs0 & sum) | shd | oth`. `tools/alu_eq.sh` (new, `sim/alu/tb_alu.sv`): the ALU against the revision before with every output: 4 M vectors, a mutation of the fill mask and one of XTRCT / SWAPW are caught.
Post-map, carry chains left out: worst path to `m_p0.data` 2.355 -> 3.069 (the slowest is now the fill path, 5 LUTs from the register), combinational ALUTs 7,635 -> 7,527 (-108).
Two other forms of the shifter were tried and dropped (a logical shift with the sign fill ORed last through a thermometer mask, hand-written 4-way stages): the mapper's own `>>>` barrel is two LUT levels, the rewrites four.

## 3. byp without x_start (cdb9617)

Seen in the first fits of 1 + 2 (seed 626, -0.505): `x_cnt -> x_busy / x_start decode -> dr_xflush (fo 60) -> byp (fo 38) -> dq_load_nx -> fpc~6 -> fpc`. `byp` (the first halfword of a response goes
straight to DQ) went through `resp_ok`, which includes `~x_start`. Every use of `byp` is where x_start is dealt with by its own term or an earlier branch (`dq_load` has `~x_start`; `dq_load_nx`, `ld_ir`, `ld_pz` are
used in the branches after the `if (x_start)`), so `byp` is formed without it. Same values wherever they are used.

## 4. x_busy and x_fire as registers (35711d0)

`x_busy = (x_cnt != 0)` and `x_fire = (x_cnt == 1)` were decodes (fan-out 21 and 13 in the fits, first hop 1.4 - 1.7 ns) in front of `x_start`, the redirect priority (`tgt_f`, `fe_dg`, `fe_fast_a`) and the issue cone
(`dt_r`, `k0`, `kd`). `x_busy_q <= x_start | (x_cnt == 2)`, `x_fire_q <= (x_cnt == 2)`: +2 registers; a VERILATOR check against `x_cnt`.

## 5. hz_cr a clock ahead (a9d139a)

`stall` contained `hz_cr = |(ib0.crm & (cr_w_e | cr_w_m))`, a 12-bit AND-OR (two LUT levels) behind registers. As `hz_ld_q` / `shd_a_q`: the same value is formed one clock ahead from what ib0, EX and MEM
will hold (`dec_take ? d_ent.crm : ib0.crm` against `iss`-gated `cr_wmask(u)` and the MEM-bound `e.cwm`), the late `dec_take` / `iss` choose. +1 register, a VERILATOR check against the combinational value.

Verification of 3 - 5 (each commit separately, `tools/regress.sh` full with `FIPR_SER=1` and `+define+FPUSHARE +define+FPUOV`): REGRESSION PASS; BIOS boot 8 M clocks: log byte-identical; JSR bench: build phase unchanged.

## Fits

The complete configuration of `tools/nightly.env` (CDDA, TA_SPILL, PADS=4 and its sharing macros; CPU with FPUSHARE FPUOV), seed 626:

| revision | worst setup slack | ALMs |
|---|---|---|
| before the CPU timing commits (8fa9d1a) | -0.157 ns | |
| 4b5b542 + 793cb93 (changes 1 + 2) | -0.505 ns (fpc via byp / x_cnt) | 18,024 |
| + cdb9617, 35711d0, a9d139a (changes 3 - 5) | **+0.053 ns, clean in all 16 analyses** (cpu>cpu +0.174, cpu>rest +0.269) | 18,138 (98 %) |

Later (2026-12-12), with the first-line fix and the SA2 ground fix added (docs/top-line.md, docs/sa2-ground.md), seed 626 no longer closes (a different netlist is a different fit); a sweep of seeds 1300 - 1328 found one clean fit, **seed 1321: +0.071 ns, 18,228 ALMs (99 %)**, the seed of `tools/nightly.env` until the SA2 V-blank fix (docs/sa2-tear.md, gpu_spg) changed the netlist: a new sweep of seeds 1400 - 1463 (64 seeds, median worst slack -0.53 ns, mean -0.54) closed one, **seed 1455: +0.012 ns, 18,112 ALMs (98 %)**, the seed of `tools/nightly.env` now. None of the failing paths of the sweep is in gpu_spg. The sweep's median worst slack is -0.33 ns (29 seeds, one clean): the closure is a lottery of about 1 in 30 even with the CPU timing commits. The five further CPU commits tried in the sweep (A: 16 seeds, none clean, median -0.34) did not help and are not in the tree. The SA2 fix alone (one clock for the three comparisons) was 2 - 4 ns short; it is registered in two clocks (gpu_ta, 07b23fa).

That is the fit of `tools/nightly.env` (2026-12-11, Quartus Prime 25.1; Lite and Standard give identical fits). The ALM count falls by 100 - 500 against the baseline of the same seeds (the AND-OR ALU: -108 ALUTs at map level).
