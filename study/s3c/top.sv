module x1_top (input logic clk, input logic [31:0] a_i, b_i, input logic t_i, input logic [35:0] c_i, output logic [31:0] res_o, output logic tc_o, tv_o, teq_o);
  logic [31:0] a, b; logic t; logic [35:0] c;
  always_ff @(posedge clk) begin a<=a_i; b<=b_i; t<=t_i; c<=c_i; end
  logic [31:0] res; logic tc, tv, teq;
  bu_x u (.clk, .a, .b, .t_in(t), .c_add(c[0]), .c_inv(c[1]), .c_zero(c[2]), .c_cin1(c[3]), .c_cint(c[4]), .c_cinnt(c[5]), .c_and(c[6]), .c_or(c[7]), .c_xor(c[8]), .c_not(c[9]), .c_mov(c[10]), .c_sh(c[23:11]), .c_pm(c[35:28]), .res, .t_c(tc), .t_v(tv), .t_eq(teq));
  always_ff @(posedge clk) begin res_o<=res; tc_o<=tc; tv_o<=tv; teq_o<=teq; end
endmodule
