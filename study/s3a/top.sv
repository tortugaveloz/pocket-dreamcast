// fit harness: the existing ALU + MT unit as the X stage (operands, controls and the result in registers; no forwarding mux in front)
module x_top (
  input  logic clk, input logic [5:0] op_i, input logic [31:0] a_i, b_i, input logic [5:0] adc_i, input logic shn_i, shf_i, input logic [4:0] sha_i, input logic [5:0] rs_i, input logic [15:0] ts_i,
  input  logic t_i, m_i, q_i,
  output logic [31:0] res_o, output logic t_o, m_o, q_o, c_eq_o, c_ge_o, c_str_o, c_tst_o);
  import sh4_pkg::*;
  logic [5:0] op, adc, rs; logic [31:0] a, b; logic shn, shf, t, m, q; logic [4:0] sha; logic [15:0] ts;
  always_ff @(posedge clk) begin op<=op_i; a<=a_i; b<=b_i; adc<=adc_i; shn<=shn_i; shf<=shf_i; sha<=sha_i; rs<=rs_i; ts<=ts_i; t<=t_i; m<=m_i; q<=q_i; end
  logic [31:0] res, rsum, rshd, roth; logic tout, tsum, toth, tc, tv, tdt, td1, mout, qout;
  logic c_eq, c_ge, c_pz, c_pl, c_str, c_tst;
  sh4_alu alu (.op, .a, .b, .c_inv(adc[5]), .c_zero(adc[4]), .c_ones(adc[3]), .c_div(adc[2]), .sh_neg(shn), .sh_sgn(shf), .sh_amt(sha), .c_cin(adc[1:0]), .rs_shd(rs[1]), .rs_oth(rs[2]),
               .t_in(t), .m_in(m), .q_in(q), .res, .res_sum(rsum), .res_shd(rshd), .res_oth(roth), .t_out(tout), .t_sum(tsum), .t_oth(toth), .t_c(tc), .t_v(tv), .t_dt(tdt), .t_d1(td1), .m_out(mout), .q_out(qout));
  sh4_mt mt (.a, .b, .sgn(ts[8] | ts[10]), .strict(ts[9] | ts[10]), .c_eq, .c_ge, .c_pz, .c_pl, .c_str, .c_tst);
  // the result and T select of the execute stage: one-hot AND-OR as in sh4_core
  logic [31:0] r; logic tn;
  always_comb begin
    r  = ({32{rs[0]}} & rsum) | ({32{rs[1]}} & rshd) | ({32{rs[2]}} & roth);
    tn = (ts[0] & tc) | (ts[1] & ~tc) | (ts[2] & tv) | (ts[3] & tdt) | (ts[4] & td1) | (ts[5] & toth) | (ts[6] & c_eq) | (ts[7] & c_ge) | (ts[8] & c_ge) | (ts[9] & c_ge) | (ts[10] & c_ge) | (ts[11] & c_pz) | (ts[12] & c_pl) | (ts[13] & c_str) | (ts[14] & c_tst) | ts[15];
  end
  always_ff @(posedge clk) begin res_o <= r; t_o <= tn; m_o <= mout; q_o <= qout; c_eq_o <= c_eq; c_ge_o <= c_ge; c_str_o <= c_str; c_tst_o <= c_tst; end
endmodule
