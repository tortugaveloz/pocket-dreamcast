// Decoder of the incremental 200 MHz SH-4 = the generated stages A / P / B / B2 / G (bu2_dec0: the micro-op registers u0_*) + stage C (a copy of G) in which the hazard compare is finished.
//   Hazard compare in two registered steps (the compare cones of one stage were 3-4 LUT levels): step 1 (inside bu2_dec0, at the entry of G) compares the source indices of the instruction in B2 with the
//   destination indices of the micro-ops ahead (G, C, RR, X, M1, M2: program-order distance j = 1 .. 6) as partial equalities (low 3 bits / high 2 bits + valid + use flag: one LUT of <= 6 inputs each);
//   step 2 (here, at the entry of C) ANDs and ORs them into the wait flags of the micro-op in C:
//     wait (clocks in RR after it enters) = 7 - j for a register written at the end of M5 (j = 1 .. 6), 6 - j for T (written at the end of M4, j = 1 .. 5), 5 - j for a load behind a store (j = 1 .. 4).
//   Flags n6 n5 n4 (producer j = 1: in RR when the micro-op is in C, it does not move while the micro-op waits in C) and s5 .. s1 (producers further ahead: they move on, so the flags shift down while C waits).
module bu2_dec
  import bu2_pkg::*;
(
  input  logic clk, rst,
  input  logic adv_a, adv_b, adv_c, adv_cd, adv_cc,
  input  logic rbk, md,
  input  logic inj_v, input logic [31:0] inj_val, input logic [4:0] inj_idx, output logic inj_ack,
  input  logic flush,
  input  logic [15:0] ir, input logic ir_pt, input logic ir_v, input logic [31:1] ir_pc,
  input  logic d_w0, d_wt, d_st, input logic [4:0] d_w0i,
  input  logic x_w0, x_wt, x_st, input logic [4:0] x_w0i,
  input  logic m1_w0, m1_wt, input logic [4:0] m1_w0i,
  input  logic m2_w0, input logic [4:0] m2_w0i,
  // stage G (the micro-op generation: second micro-ops, exception entry): the core needs these
  output logic u_seq, u_unk, seq_nxo,
  // stage C (what RR reads)
  output logic u_flt, u_trap, u_nsl,
  output logic        u_v,
  output logic [4:0]  u_ra, u_rb, u_rc, u_w0i,
  output logic        u_uc, u_st,
  output logic [1:0]  u_sz,
  output logic        u_ua, u_ub, u_w0, u_bimm, u_wt, u_ld, u_pcimm, u_sec,
  output logic        u_br, u_bt, u_bf, u_dly, u_wpr, u_ind, u_rts,
  output logic [31:0] u_tgt, u_pc4, u_imm,
  output logic [XCW-1:0] u_xc,
  output logic [TSW-1:0] u_ts, output logic u_pt, u_spec,
  output logic        u_n6, u_n5, u_n4, u_s5, u_s4, u_s3, u_s2, u_s1
);
  logic g_v, g_flt, g_trap, g_nsl, g_uc, g_st, g_ua, g_ub, g_w0, g_bimm, g_wt, g_ld, g_pcimm, g_sec, g_br, g_bt, g_bf, g_dly, g_wpr, g_ind, g_rts;
  logic [4:0] g_ra, g_rb, g_rc, g_w0i; logic [1:0] g_sz; logic [31:0] g_tgt, g_pc4, g_imm; logic [XCW-1:0] g_xc; logic [TSW-1:0] g_ts;
  logic g_late, g_rt, g_sq, g_pt, g_spec; logic [2:0][5:0] h_lo, h_hi; logic [4:0] h_t; logic [3:0] h_st; logic h_ov6;
  bu2_dec0 g (.clk, .rst, .adv_a, .adv_b, .adv_c, .adv_cd, .rbk, .md, .inj_v, .inj_val, .inj_idx, .inj_ack, .flush, .ir, .ir_pt, .ir_v, .ir_pc,
              .c_w0(u_w0), .c_wt(u_wt), .c_st(u_st), .c_w0i(u_w0i), .d_w0, .d_wt, .d_st, .d_w0i, .x_w0, .x_wt, .x_st, .x_w0i, .m1_w0, .m1_wt, .m1_w0i, .m2_w0, .m2_w0i,
              .u_flt(g_flt), .u_trap(g_trap), .u_nsl(g_nsl), .u_v(g_v), .u_ra(g_ra), .u_rb(g_rb), .u_w0i(g_w0i), .u_uc(g_uc), .u_st(g_st), .u_sz(g_sz), .u_rc(g_rc),
              .u_ua(g_ua), .u_ub(g_ub), .u_w0(g_w0), .u_late(g_late), .u_bimm(g_bimm), .u_wt(g_wt), .u_rt(g_rt), .u_unk,
              .u_br(g_br), .u_bt(g_bt), .u_bf(g_bf), .u_dly(g_dly), .u_wpr(g_wpr), .u_ind(g_ind), .u_rts(g_rts), .u_tgt(g_tgt), .u_pc4(g_pc4),
              .u_ld(g_ld), .u_pcimm(g_pcimm), .u_seq, .u_sec(g_sec), .seq_nxo, .h_lo, .h_hi, .h_t, .h_st, .h_ov6, .u_imm(g_imm), .u_xc(g_xc), .u_ts(g_ts), .u_pt(g_pt), .u_spec(g_spec));
  // ---- stage C: a copy of G, and the wait flags (step 2 of the hazard compare)
  wire [5:0] anyj;
  genvar k;
  generate for (k = 0; k < 6; k++) begin : g_any
    assign anyj[k] = (h_lo[0][k] & h_hi[0][k]) | (h_lo[1][k] & h_hi[1][k]) | (h_lo[2][k] & h_hi[2][k]);
  end endgenerate
  always_ff @(posedge clk) begin
    if (rst | flush) begin u_v <= 1'b0; u_n6 <= 1'b0; u_n5 <= 1'b0; u_n4 <= 1'b0; u_s5 <= 1'b0; u_s4 <= 1'b0; u_s3 <= 1'b0; u_s2 <= 1'b0; u_s1 <= 1'b0; end
    else if (adv_cc) begin
      u_v <= g_v;
      u_n6 <= anyj[0] | h_ov6; u_n5 <= h_t[0]; u_n4 <= h_st[0];
      u_s5 <= anyj[1]; u_s4 <= anyj[2] | h_t[1]; u_s3 <= anyj[3] | h_t[2] | h_st[1]; u_s2 <= anyj[4] | h_t[3] | h_st[2]; u_s1 <= anyj[5] | h_t[4] | h_st[3];
    end else begin u_s1 <= u_s2; u_s2 <= u_s3; u_s3 <= u_s4; u_s4 <= u_s5; u_s5 <= 1'b0; end       // (C waits: the producers beyond RR move on)
    if (adv_cc) begin
      u_flt <= g_flt; u_trap <= g_trap; u_nsl <= g_nsl; u_ra <= g_ra; u_rb <= g_rb; u_rc <= g_rc; u_w0i <= g_w0i; u_uc <= g_uc; u_st <= g_st; u_sz <= g_sz;
      u_ua <= g_ua; u_ub <= g_ub; u_w0 <= g_w0; u_bimm <= g_bimm; u_wt <= g_wt; u_ld <= g_ld; u_pcimm <= g_pcimm; u_sec <= g_sec;
      u_br <= g_br; u_bt <= g_bt; u_bf <= g_bf; u_dly <= g_dly; u_wpr <= g_wpr; u_ind <= g_ind; u_rts <= g_rts; u_tgt <= g_tgt; u_pc4 <= g_pc4; u_imm <= g_imm; u_xc <= g_xc; u_ts <= g_ts; u_pt <= g_pt; u_spec <= g_spec;
    end
  end
endmodule
