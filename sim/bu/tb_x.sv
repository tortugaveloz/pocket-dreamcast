// random equivalence of bu_x (hand-structured 200 MHz execute stage) against the repo's sh4_alu, for the single-cycle operations
module tb_x;
  import sh4_pkg::*;
  logic clk = 0;
  logic [5:0] op; logic [31:0] a, b; logic t, m, q;
  logic [31:0] res_r, rsum, rshd, roth; logic tout, tsum, toth, tc, tv, tdt, td1, mout, qout;
  logic [5:0] adc;
  assign adc = adder_ctl(op);
  sh4_alu ref_alu (.op, .a, .b, .c_inv(adc[5]), .c_zero(adc[4]), .c_ones(adc[3]), .c_div(adc[2]), .sh_neg(1'b0), .sh_sgn(1'b0), .sh_amt(5'd0), .c_cin(adc[1:0]), .rs_shd(1'b0), .rs_oth(1'b1),
                   .t_in(t), .m_in(m), .q_in(q), .res(res_r), .res_sum(rsum), .res_shd(rshd), .res_oth(roth), .t_out(tout), .t_sum(tsum), .t_oth(toth), .t_c(tc), .t_v(tv), .t_dt(tdt), .t_d1(td1), .m_out(mout), .q_out(qout));
  logic c_add, c_inv, c_zero, c_cin1, c_cint, c_cinnt, c_and, c_or, c_xor, c_not, c_mov; logic [12:0] c_sh; logic [7:0] c_pm;
  logic [31:0] xres; logic xtc, xtv, xteq;
  bu_x dut (.clk, .a, .b, .t_in(t), .c_add, .c_div(1'b0), .c_sgn(1'b0), .m_in(1'b0), .q_in(1'b0), .c_shpre(1'b0), .c_inv, .c_zero, .c_cin1, .c_cint, .c_cinnt, .c_and, .c_or, .c_xor, .c_not, .c_mov, .c_sh, .c_pm, .res(xres), .t_c(xtc), .t_v(xtv), .t_eq(xteq), .t_dt(), .t_str(), .t_tst(), .t_az(), .o_a31(), .o_a0(), .o_b31());
  always_comb begin
    c_add = 0; c_inv = 0; c_zero = 0; c_cin1 = 0; c_cint = 0; c_cinnt = 0; c_and = 0; c_or = 0; c_xor = 0; c_not = 0; c_mov = 0; c_sh = 0; c_pm = 0;
    case (op)
      A_ADD, A_ADDV, A_DT: c_add = 1;
      A_ADDC: begin c_add = 1; c_cint = 1; end
      A_SUB, A_SUBV: begin c_add = 1; c_inv = 1; c_cin1 = 1; end
      A_SUBC: begin c_add = 1; c_inv = 1; c_cinnt = 1; end
      A_NEG: begin c_add = 1; c_inv = 1; c_zero = 1; c_cin1 = 1; end
      A_NEGC: begin c_add = 1; c_inv = 1; c_zero = 1; c_cinnt = 1; end
      A_AND: c_and = 1; A_OR: c_or = 1; A_XOR: c_xor = 1; A_NOT: c_not = 1; A_MOV: c_mov = 1;
      A_SHLL: c_sh[0] = 1; A_SHLR: c_sh[1] = 1; A_SHAR: c_sh[2] = 1; A_ROTL: c_sh[3] = 1; A_ROTR: c_sh[4] = 1; A_ROTCL: c_sh[5] = 1; A_ROTCR: c_sh[6] = 1;
      A_SHLL2: c_sh[7] = 1; A_SHLR2: c_sh[8] = 1; A_SHLL8: c_sh[9] = 1; A_SHLR8: c_sh[10] = 1; A_SHLL16: c_sh[11] = 1; A_SHLR16: c_sh[12] = 1;
      A_EXTSB: c_pm[0] = 1; A_EXTSW: c_pm[1] = 1; A_EXTUB: c_pm[2] = 1; A_EXTUW: c_pm[3] = 1; A_SWAPB: c_pm[4] = 1; A_SWAPW: c_pm[5] = 1; A_XTRCT: c_pm[6] = 1; A_MOVT: c_pm[7] = 1;
      default: ;
    endcase
  end
  localparam int NOPS = 36;
  logic [5:0] oplist [NOPS] = '{A_ADD, A_ADDC, A_ADDV, A_SUB, A_SUBC, A_SUBV, A_NEG, A_NEGC, A_AND, A_OR, A_XOR, A_NOT, A_MOV, A_EXTSB, A_EXTSW, A_EXTUB, A_EXTUW, A_SWAPB, A_SWAPW, A_XTRCT, A_MOVT,
                                A_SHLL, A_SHLR, A_SHAR, A_ROTL, A_ROTR, A_ROTCL, A_ROTCR, A_SHLL2, A_SHLR2, A_SHLL8, A_SHLR8, A_SHLL16, A_SHLR16, A_DT, A_ADD};
  int errs = 0, n = 0;
  logic has_t; logic tx;
  initial begin
    for (int i = 0; i < 400000; i++) begin
      op = oplist[$urandom % NOPS]; a = $urandom; b = $urandom; t = $urandom; m = $urandom; q = $urandom;
      case ($urandom % 6) 0: a = 32'hFFFFFFFF; 1: a = 32'h7FFFFFFF; 2: b = 32'h80000000; 3: b = a; default: ; endcase
      if (op == A_DT) b = 32'hFFFFFFFF;
      #1; clk = 1; #1; clk = 0; #1;
      n++;
      if (xres !== (op inside {A_ADD, A_ADDC, A_ADDV, A_SUB, A_SUBC, A_SUBV, A_NEG, A_NEGC, A_DT} ? rsum : roth)) begin
        errs++; if (errs < 8) $display("op %0d a=%h b=%h t=%b: got %h want %h", op, a, b, t, xres, (op inside {A_ADD, A_ADDC, A_ADDV, A_SUB, A_SUBC, A_SUBV, A_NEG, A_NEGC, A_DT}) ? rsum : roth);
      end
      // flags of the adder group
      has_t = 1; tx = 0;
      case (op)
        A_ADDC: tx = xtc; A_SUBC, A_NEGC: tx = ~xtc; A_ADDV, A_SUBV: tx = xtv; default: has_t = 0;
      endcase
      if (has_t && tx !== tsum) begin errs++; if (errs < 8) $display("op %0d a=%h b=%h t=%b: T got %b want %b", op, a, b, t, tx, tsum); end
    end
    $display("%s: %0d vectors, %0d errors", errs == 0 ? "PASS" : "FAIL", n, errs);
    $finish;
  end
endmodule
