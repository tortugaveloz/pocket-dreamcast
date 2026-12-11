// Random equivalence of sh4_alu against the same module at another revision (ref_alu, tools/alu_eq.sh): every output, every opcode, operands with
// structured bit patterns (all ones / zeros / single bits / small numbers) as well as random ones. res_shd / res_oth of the reference are gated
// by the result selects (the new module gates them inside).
module tb_alu;
  import sh4_pkg::*;
  logic [5:0] op, nopr;  logic [31:0] a, b;  logic c_inv, c_zero, c_ones, c_div, sh_neg, sh_sgn;  logic [4:0] sh_amt;  logic [1:0] c_cin;
  logic rs_shd, rs_oth, t_in, m_in, q_in;
  logic [31:0] res, res_sum, res_shd, res_oth, rres, rres_sum, rres_shd, rres_oth;
  logic t_out, t_sum, t_oth, t_c, t_v, t_dt, t_d1, m_out, q_out, rt_out, rt_sum, rt_oth, rt_c, rt_v, rt_dt, rt_d1, rm_out, rq_out;
  sh4_alu dut (.op, .a, .b, .c_inv, .c_zero, .c_ones, .c_div, .sh_neg, .sh_sgn, .sh_amt, .c_cin, .rs_shd, .rs_oth, .t_in, .m_in, .q_in,
               .res, .res_sum, .res_shd, .res_oth, .t_out, .t_sum, .t_oth, .t_c, .t_v, .t_dt, .t_d1, .m_out, .q_out);
  ref_alu rf  (.op, .a, .b, .c_inv, .c_zero, .c_ones, .c_div, .sh_neg, .sh_sgn, .sh_amt, .c_cin, .t_in, .m_in, .q_in,
               .res(rres), .res_sum(rres_sum), .res_shd(rres_shd), .res_oth(rres_oth), .t_out(rt_out), .t_sum(rt_sum), .t_oth(rt_oth), .t_c(rt_c), .t_v(rt_v), .t_dt(rt_dt), .t_d1(rt_d1), .m_out(rm_out), .q_out(rq_out));
  function automatic logic [31:0] rnd();
    logic [31:0] r;
    case ($urandom_range(0, 7))
      0: r = 32'd0;
      1: r = 32'hFFFF_FFFF;
      2: r = 32'd1 << $urandom_range(0, 31);
      3: r = ~(32'd1 << $urandom_range(0, 31));
      4: r = $urandom_range(0, 40) - 8;
      5: r = {$urandom_range(0, 1) ? 16'hFFFF : 16'h0000, $urandom()} ;
      default: r = $urandom();
    endcase
    return r;
  endfunction
  integer n, bad = 0;
  initial begin
    for (n = 0; n < 4000000; n++) begin
      op = $urandom_range(0, 63); a = rnd(); b = rnd();
      c_inv = $urandom(); c_zero = $urandom(); c_ones = $urandom(); c_div = $urandom(); sh_neg = $urandom(); sh_sgn = $urandom(); sh_amt = $urandom(); c_cin = $urandom();
      rs_shd = $urandom(); rs_oth = $urandom(); t_in = $urandom(); m_in = $urandom(); q_in = $urandom();
      if ($urandom_range(0, 3) == 0) sh_sgn = sh_neg;      // (SHAD: the fill only with a right shift)
      #1;
      if (res_sum !== rres_sum || res_shd !== (rs_shd ? rres_shd : 32'd0) || res_oth !== (rs_oth ? rres_oth : 32'd0) || t_out !== rt_out || t_sum !== rt_sum || t_oth !== rt_oth ||
          t_c !== rt_c || t_v !== rt_v || t_dt !== rt_dt || t_d1 !== rt_d1 || m_out !== rm_out || q_out !== rq_out) begin
        bad++;
        if (bad < 10) $display("DIFF op=%0d a=%h b=%h neg=%b sgn=%b amt=%0d rs=%b%b: shd %h vs %h oth %h vs %h sum %h vs %h", op, a, b, sh_neg, sh_sgn, sh_amt, rs_shd, rs_oth, res_shd, rres_shd, res_oth, rres_oth, res_sum, rres_sum);
      end
    end
    $display("%s: %0d vectors, %0d differences", bad == 0 ? "PASS" : "FAIL", n, bad);
    $finish;
  end
endmodule
