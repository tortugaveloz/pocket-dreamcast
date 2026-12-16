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
  input  logic adv_a, adv_b, adv_c, adv_cn, adv_cd, adv_cc,
  input  logic rbk, md, fd, fsz, fser,
  input  logic flush,
  input  logic [15:0] ir, irf, irg, irh, ir1, ir2, ir3, input logic ir_pt, input logic ir_pk, input logic ir_v, input logic [31:1] ir_pc,
  input  logic d_w0, d_wt, d_st, input logic [4:0] d_w0i,
  input  logic x_w0, x_wt, x_st, input logic [4:0] x_w0i,
  input  logic m1_w0, m1_wt, m2_wt, input logic [4:0] m1_w0i,
  input  logic m2_w0, input logic [4:0] m2_w0i,
  // stage G (the micro-op generation: second micro-ops, exception entry): the core needs these
  output logic u_seq, u_seqc, u_unk, seq_nxo,
  // stage C (what RR reads)
  output logic u_flt, u_trap, u_nsl, u_fd, output logic [4:0] u_fi,
  output logic        u_v,
  output logic [4:0]  u_ra, u_rb, u_rc, u_w0i,
  output logic        u_uc, u_st,
  output logic [1:0]  u_sz,
  output logic        u_ua, u_ub, u_w0, u_bimm, u_wt, u_ld, u_pcimm, u_sec,
  output logic        u_br, u_bt, u_bf, u_dly, u_wpr, u_ind, u_rts, u_brf,
  output logic [31:0] u_tgt, u_pc4, u_imm, u_immg,
  output logic [XCW-1:0] u_xc,
  output logic [TSW-1:0] u_ts, output logic u_pt, u_pk, u_spec,
  output logic        u_n6, u_n5, u_n4, u_s5, u_s4, u_s3, u_s2, u_s1, u_n2, u_x1,
  // operand bypass: the class flags of the producers in RR, X, M1, M2 (valid and bypassable / valid and a load); the position of the youngest bypassable producer of each source (k = 1 .. 6 = the stage it
  // will be in when this micro-op is in RR for the first time: X, M1, M2, M3, M4, M5); u_inh: the second micro-op of a pointer update inherits the state of its first (shifted); the class flags of the micro-op in C
  input  logic        d_ws, d_wl, x_ws, x_wl, m1_ws, m1_wl, m2_ws, m2_wl,
  output logic [5:0]  u_sa, u_sb, u_sc, output logic u_inh, output logic u_cws, u_cwl
);
  (* dont_merge, preserve *) logic [1:0] rstv = {2{1'b1}}; always_ff @(posedge clk) rstv <= {2{rst}};      // bu2_rstsplit.py: 2 private copies of the reset for the uses of this module (fan-out)
  logic g_nbp, g_ws, g_wl, g_inh;
  logic g_fd; logic [4:0] g_fi; logic fs_act, fs_actb, fs_actc; logic [FSCW-1:0] fs_code; logic [15:0] fs_fir; logic [4:0] fs_ra, fs_rb, fs_rc, fs_fi; logic [1:0] fs_sz; logic fs_bimm; logic [31:0] fs_imm; logic [XCW-1:0] fs_xc; logic [TSW-1:0] fs_ts;
  bu2_fsdec fsd (.u_fir(fs_fir), .rbk, .code(fs_code), .ra(fs_ra), .rb(fs_rb), .rc(fs_rc), .fi(fs_fi), .sz(fs_sz), .bimm(fs_bimm), .imm(fs_imm), .xc(fs_xc), .ts(fs_ts));   // (the fields of the micro-ops 2 .. N of an FP instruction) logic g_v, g_flt, g_trap, g_nsl, g_uc, g_st, g_ua, g_ub, g_w0, g_bimm, g_wt, g_ld, g_pcimm, g_sec, g_br, g_bt, g_bf, g_dly, g_wpr, g_ind, g_rts;
  logic [4:0] g_ra, g_rb, g_rc, g_w0i; logic [1:0] g_sz; logic [31:0] g_tgt, g_pc4, g_imm; logic [XCW-1:0] g_xc; logic [TSW-1:0] g_ts;
  logic g_brf; logic g_late, g_rt, g_sq, g_pt, g_pk, g_spec; logic [2:0][5:0] h_lo, h_hm, h_hs, h_hl; logic [4:0] h_t; logic [5:0] h_q; logic [3:0] h_st; logic h_ov6;
  bu2_dec0 g (.clk, .rst, .adv_a, .adv_b, .adv_c, .adv_cn, .adv_cd, .rbk, .md, .fd, .fsz, .fser, .flush, .ir, .irf, .irg, .irh, .ir1, .ir2, .ir3, .ir_pt, .ir_pk, .ir_v, .ir_pc,
              .c_w0(u_w0), .c_wt(u_wt), .c_st(u_st), .c_w0i(u_w0i), .d_w0, .d_wt, .d_st, .d_w0i, .x_w0, .x_wt, .x_st, .x_w0i, .m1_w0, .m1_wt, .m1_w0i, .m2_w0, .m2_wt, .m2_w0i,
              .fs_act, .fs_actb, .fs_actc, .fs_code, .fs_fir, .u_flt(g_flt), .u_trap(g_trap), .u_nsl(g_nsl), .u_fd(g_fd), .u_fi(g_fi), .u_v(g_v), .u_ra(g_ra), .u_rb(g_rb), .u_w0i(g_w0i), .u_uc(g_uc), .u_st(g_st), .u_sz(g_sz), .u_rc(g_rc),
              .u_ua(g_ua), .u_ub(g_ub), .u_w0(g_w0), .u_late(g_late), .u_bimm(g_bimm), .u_wt(g_wt), .u_rt(g_rt), .u_unk,
              .u_br(g_br), .u_bt(g_bt), .u_bf(g_bf), .u_dly(g_dly), .u_wpr(g_wpr), .u_ind(g_ind), .u_rts(g_rts), .u_brf(g_brf), .u_tgt(g_tgt), .u_pc4(g_pc4),
              .u_ld(g_ld), .u_pcimm(g_pcimm), .u_seq, .u_seqc, .u_sec(g_sec), .seq_nxo, .h_lo, .h_hm, .h_hs, .h_hl, .h_t, .h_q, .h_st, .h_ov6, .u_imm(g_imm), .u_xc(g_xc), .u_ts(g_ts), .u_pt(g_pt), .u_pk(g_pk), .u_spec(g_spec), .u_nbp(g_nbp), .u_ws(g_ws), .u_wl(g_wl), .u_inh(g_inh), .c_ws(u_cws), .c_wl(u_cwl), .d_ws, .d_wl, .x_ws, .x_wl, .m1_ws, .m1_wl, .m2_ws, .m2_wl);
  // ---- stage C: a copy of G, the wait flags and the bypass positions (step 2 of the hazard compare)
  //   Per source x (a, b, c) and producer j (0 .. 5: C, RR, X, M1, M2, M3 ahead): mm = any match, ms = the match is bypassable (class A or L producer, consumer reads the operand registers), ml = class L.
  //   The youngest matching producer wins (priority over j): if it is bypassable its position is registered as a one-hot vector (u_sa / u_sb / u_sc), otherwise the register file is read.
  //   Waits (clocks in RR after entering): the register file is written at the end of M5 (class N: 7 - j); a class A result is read from the M2 register (wait 2 for j = 1, 1 for j = 2), a class L result in M4 (5 - j).
  wire [5:0] mm0 = h_lo[0] & h_hm[0], mm1 = h_lo[1] & h_hm[1], mm2 = h_lo[2] & h_hm[2];
  wire [5:0] ms0 = h_lo[0] & h_hs[0], ms1 = h_lo[1] & h_hs[1], ms2 = h_lo[2] & h_hs[2];
  wire [5:0] ml0 = h_lo[0] & h_hl[0], ml1 = h_lo[1] & h_hl[1], ml2 = h_lo[2] & h_hl[2];
  wire [5:0] sa_d, sb_d, sc_dd;
  genvar k;
  generate for (k = 0; k < 6; k++) begin : g_pri
    if (k == 0) begin : g0 assign sa_d[0] = ms0[0]; assign sb_d[0] = ms1[0]; assign sc_dd[0] = ms2[0]; end
    else begin : gk
      assign sa_d[k] = ms0[k] & ~(|mm0[k-1:0]);
      assign sb_d[k] = ms1[k] & ~(|mm1[k-1:0]);
      assign sc_dd[k] = ms2[k] & ~(|mm2[k-1:0]);
    end
  end endgenerate
  wire [5:0] nn = (mm0 & ~ms0) | (mm1 & ~ms1) | (mm2 & ~ms2);    // class N matches (wait for the register file)
  wire [5:0] ll = ml0 | ml1 | ml2;                                // class L matches
  wire a0 = (ms0[0] & ~ml0[0]) | (ms1[0] & ~ml1[0]) | (ms2[0] & ~ml2[0]);       // a class A producer directly ahead (wait 2: its result is read from M2)
  wire a1 = (ms0[1] & ~ml0[1]) | (ms1[1] & ~ml1[1]) | (ms2[1] & ~ml2[1]);       // a class A producer two ahead (wait 1)
`ifdef BYP2
  // BYP2 (docs/soc200.md section 9): EMULATION of the dependency cost of a two-stage operand bypass (one more stage between RR and X: every producer's result is one clock later in the sources).
  // Every wait of a dependent consumer is one clock longer (bu2_rr), and the two positions that were read without a wait now wait one clock: a class A producer three ahead (m2_r) and a class L producer five ahead (w4).
  wire x1_d = (ms0[2] & ~ml0[2] & ~(|mm0[1:0])) | (ms1[2] & ~ml1[2] & ~(|mm1[1:0])) | (ms2[2] & ~ml2[2] & ~(|mm2[1:0]))
            | (ml0[4] & ~(|mm0[3:0])) | (ml1[4] & ~(|mm1[3:0])) | (ml2[4] & ~(|mm2[3:0]));
`else
  wire x1_d = 1'b0;
`endif
  always_ff @(posedge clk) begin
    if (rstv[0] | flush) begin u_v <= 1'b0; u_n6 <= 1'b0; u_n5 <= 1'b0; u_n4 <= 1'b0; u_s5 <= 1'b0; u_s4 <= 1'b0; u_s3 <= 1'b0; u_s2 <= 1'b0; u_s1 <= 1'b0; u_n2 <= 1'b0; u_x1 <= 1'b0; u_sa <= '0; u_sb <= '0; u_sc <= '0; u_inh <= 1'b0; u_cws <= 1'b0; u_cwl <= 1'b0; end
    else if (adv_cc) begin
      u_v <= g_v;
`ifdef BYP2_SLOW
      u_n6 <= nn[0] | h_ov6 | h_q[0]; u_n5 <= h_t[0] | h_q[1] | ll[0]; u_n4 <= h_st[0]; u_n2 <= a0; u_x1 <= 1'b0; u_sa <= sa_d;
`else
      u_n6 <= nn[0] | h_ov6 | h_q[0]; u_n5 <= h_t[0] | h_q[1]; u_n4 <= ll[0] | h_st[0]; u_n2 <= a0; u_x1 <= x1_d; u_sa <= sa_d;
`endif u_sb <= sb_d; u_sc <= sc_dd; u_inh <= g_inh; u_cws <= g_ws; u_cwl <= g_wl;
`ifdef BYP2_SLOW
      u_s5 <= nn[1]; u_s4 <= nn[2] | h_t[1] | h_q[2] | ll[1]; u_s3 <= nn[3] | ll[2] | h_t[2] | h_q[3] | h_st[1]; u_s2 <= nn[4] | ll[3] | h_t[3] | h_q[4] | h_st[2]; u_s1 <= nn[5] | ll[4] | a1 | h_t[4] | h_q[5] | h_st[3];
`else
      u_s5 <= nn[1]; u_s4 <= nn[2] | h_t[1] | h_q[2]; u_s3 <= nn[3] | ll[1] | h_t[2] | h_q[3] | h_st[1]; u_s2 <= nn[4] | ll[2] | h_t[3] | h_q[4] | h_st[2]; u_s1 <= nn[5] | ll[3] | a1 | h_t[4] | h_q[5] | h_st[3];
`endif
    end else begin       // (C waits: the producers beyond RR move on; the one in RR stays)
      u_x1 <= 1'b0; u_s1 <= u_s2; u_s2 <= u_s3; u_s3 <= u_s4; u_s4 <= u_s5; u_s5 <= 1'b0;
      u_sa <= {u_sa[4:1], 1'b0, u_sa[0]}; u_sb <= {u_sb[4:1], 1'b0, u_sb[0]}; u_sc <= {u_sc[4:1], 1'b0, u_sc[0]};
    end
    if (adv_cc) begin
      u_fd <= g_fd; u_fi <= fs_act ? fs_fi : g_fi; u_flt <= g_flt; u_trap <= g_trap; u_nsl <= g_nsl; u_ra <= fs_actb ? fs_ra : g_ra; u_rb <= fs_actc ? fs_rb : g_rb; u_rc <= fs_act ? fs_rc : g_rc; u_w0i <= g_w0i; u_uc <= g_uc; u_st <= g_st; u_sz <= fs_actb ? fs_sz : g_sz;
      u_ua <= g_ua; u_ub <= g_ub; u_w0 <= g_w0; u_bimm <= fs_actc ? fs_bimm : g_bimm; u_wt <= g_wt; u_ld <= g_ld; u_pcimm <= g_pcimm; u_sec <= g_sec;
      u_br <= g_br; u_bt <= g_bt; u_bf <= g_bf; u_dly <= g_dly; u_wpr <= g_wpr; u_ind <= g_ind; u_rts <= g_rts; u_brf <= g_brf; u_tgt <= g_tgt; u_pc4 <= g_pc4; u_imm <= fs_act ? fs_imm : g_imm; u_immg <= (fs_actb ? fs_imm : (g_imm & {32{g_bimm}})) | (g_tgt & {32{g_pcimm}}); /* (bu2_fsdec gives imm = 0 whenever bimm = 0: the FP steps need no gating) */ u_xc <= fs_actc ? fs_xc : g_xc; u_ts <= fs_act ? fs_ts : g_ts; u_pt <= g_pt; u_pk <= g_pk; u_spec <= g_spec;
    end
  end
endmodule
