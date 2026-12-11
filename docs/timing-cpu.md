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
