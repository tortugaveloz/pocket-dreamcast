// fit harness: registers around bu_rr (all inputs and outputs registered)
module rr_top (
  input  logic clk, rst, flush, d_v, input logic [4:0] d_ra, d_rb, d_rr, input logic d_ua, d_ub, d_ur, d_w0, input logic [4:0] d_w0i, input logic d_w1, input logic [4:0] d_w1i,
  input  logic [31:0] d_imm, input logic d_bimm, n_v, input logic [4:0] n_ra, n_rb, n_rr, input logic n_ua, n_ub, n_ur,
  input  logic [31:0] m1_r, m2_r, input logic wb_we0, input logic [4:0] wb_wi0, input logic [31:0] wb_wd0, input logic wb_we1, input logic [4:0] wb_wi1, input logic [31:0] wb_wd1,
  output logic stall_q, x_v, output logic [31:0] opa, opb, opr, output logic x_w0, output logic [4:0] x_w0i, output logic x_w1, output logic [4:0] x_w1i);
  logic r_rst, r_flush, r_d_v, r_d_ua, r_d_ub, r_d_ur, r_d_w0, r_d_w1, r_d_bimm, r_n_v, r_n_ua, r_n_ub, r_n_ur, r_we0, r_we1;
  logic [4:0] r_d_ra, r_d_rb, r_d_rr, r_d_w0i, r_d_w1i, r_n_ra, r_n_rb, r_n_rr, r_wi0, r_wi1; logic [31:0] r_imm, r_m1, r_m2, r_wd0, r_wd1;
  always_ff @(posedge clk) begin
    r_rst<=rst; r_flush<=flush; r_d_v<=d_v; r_d_ra<=d_ra; r_d_rb<=d_rb; r_d_rr<=d_rr; r_d_ua<=d_ua; r_d_ub<=d_ub; r_d_ur<=d_ur; r_d_w0<=d_w0; r_d_w0i<=d_w0i; r_d_w1<=d_w1; r_d_w1i<=d_w1i;
    r_imm<=d_imm; r_d_bimm<=d_bimm; r_n_v<=n_v; r_n_ra<=n_ra; r_n_rb<=n_rb; r_n_rr<=n_rr; r_n_ua<=n_ua; r_n_ub<=n_ub; r_n_ur<=n_ur; r_m1<=m1_r; r_m2<=m2_r;
    r_we0<=wb_we0; r_wi0<=wb_wi0; r_wd0<=wb_wd0; r_we1<=wb_we1; r_wi1<=wb_wi1; r_wd1<=wb_wd1;
  end
  logic o_st, o_xv; logic [31:0] o_a, o_b, o_r; logic o_w0, o_w1; logic [4:0] o_i0, o_i1;
  bu_rr u (.clk, .rst(r_rst), .flush(r_flush), .d_v(r_d_v), .d_ra(r_d_ra), .d_rb(r_d_rb), .d_rr(r_d_rr), .d_ua(r_d_ua), .d_ub(r_d_ub), .d_ur(r_d_ur), .d_w0(r_d_w0), .d_w0i(r_d_w0i), .d_w1(r_d_w1), .d_w1i(r_d_w1i),
    .d_imm(r_imm), .d_bimm(r_d_bimm), .n_v(r_n_v), .n_ra(r_n_ra), .n_rb(r_n_rb), .n_rr(r_n_rr), .n_ua(r_n_ua), .n_ub(r_n_ub), .n_ur(r_n_ur), .m1_r(r_m1), .m2_r(r_m2),
    .wb_we0(r_we0), .wb_wi0(r_wi0), .wb_wd0(r_wd0), .wb_we1(r_we1), .wb_wi1(r_wi1), .wb_wd1(r_wd1),
    .stall_q(o_st), .x_v(o_xv), .opa(o_a), .opb(o_b), .opr(o_r), .x_w0(o_w0), .x_w0i(o_i0), .x_w1(o_w1), .x_w1i(o_i1));
  always_ff @(posedge clk) begin stall_q<=o_st; x_v<=o_xv; opa<=o_a; opb<=o_b; opr<=o_r; x_w0<=o_w0; x_w0i<=o_i0; x_w1<=o_w1; x_w1i<=o_i1; end
endmodule
