// The T bit of the incremental 200 MHz SH-4, in two stages after X: the writer's flags are registered at the end of X (bu2_x); M1: every term "select & flag" of the 12 T sources
// (ts = one-hot class from decode) is formed into one of 7 registers (<= 6 inputs each); M2: OR of the 7 registers updates T (at the end of M2: T is visible from M3 on, a reader
// that needs T waits for that, see bu2_rr). T is written at the END OF M4 (the same stage as the register file): the micro-ops behind a load that missed are squashed
// in the clock after the miss was seen, and a T write of a squashed micro-op must not happen).
module bu2_tflag
  import bu2_pkg::*;
#(parameter bit RESET_MD = 1'b1, parameter bit RESET_RB = 1'b0, parameter bit RESET_BL = 1'b0) (
  input  logic        clk, rst,
  input  logic        x_wt, input logic [TSW-1:0] x_ts,           // the micro-op in X writes T / how (registered at the end of RR)
  input  logic        t_c, o_ax31, o_bx31, o_a31, o_a0, alo1,     // flags registered at the end of X
  input  logic [3:0]  eqb, tstb, azb,
  input  logic        s31,                                        // res_s[31] of the micro-op in M1 (registered)
  input  logic        lm4,                                        // the load in M4 missed (it is replayed): an SR write from its data (LDC.L @Rm+,SR) is cancelled
  input  logic        fv4, exc_set,                               // a faulting micro-op is in M4 (its writes are cancelled); an exception is taken: MD = RB = BL = 1
  input  logic [31:0] m4_data,                                    // the result of the micro-op in M4 (SR written from a register / a load)
  input  logic [31:0] m4_sd,                                      // the store data of the micro-op in M4 (FPSCR written by a magic store: the SZ bit)
  output logic        fsz, fser,                                     // FPSCR.SZ as the decoder needs it (FMOV with SZ = 1: two micro-ops); written by FPSCR stores (class 21) and FSCHG (class 22) at the end of M4, serializing
  output logic        rbk, md, fd, bl, s_o, output logic [3:0] imask, output logic [31:0] sr_img,   // SR bits: rbk = MD & RB
  input  logic        sl3,                                                // the micro-op in M3 is the last micro-op of a delay slot: its serialization is an event of the branch logic of RR (bu2_rr: ser_sl)
  input  logic        ser_dyn,                                            // a serializing micro-op found by its address (CCR write with OCI / ICI), in M3
  output logic        m4_ser, m3_ser,                                     // the micro-op in M4 serializes (SR write): the core squashes and refetches behind it
  input  logic        x_qs,                                       // Rn[31] of DIV1 (registered at RR)
  output logic        sr_q, sr_m,                                 // Q and M (SR bits 8 and 9)
  (* preserve *) output logic sr_t, output logic sr_tb,                            // T, and a copy for the branch logic (fewer loads on the nets that reach the redirect)
  input  logic        sq,                                         // squash: the micro-ops behind a load that missed are cancelled
  output logic        m1_wt_o, m2_wt_o, m3_wt_o                   // a T writer is in M1 / M2 / M3 (for the decoder's hazard flags)
);
  (* dont_merge, preserve *) logic [2:0] rstv = {3{1'b1}}; always_ff @(posedge clk) rstv <= {3{rst}};      // bu2_rstsplit.py: 3 private copies of the reset for the uses of this module (fan-out)
  (* dont_merge, preserve *) logic sr_tb_r;
  (* preserve *) logic r_rbk; wire md_n = exc_set | (wsr3 & ~sq & ~fv4 & ~lm4 ? m4_data[30] : r_md); wire rb_n = exc_set | (wsr3 & ~sq & ~fv4 & ~lm4 ? m4_data[29] : r_rb);
  logic r_md, r_rb, r_bl, r_fd, r_s; logic [3:0] r_im; logic r_fsz, r_fser, wfp1, wfp2, wfp3, wfs1, wfs2, wfs3; logic m1_ser, wsr1, wsr2, wsr3, wcs1, wcs2, wcs3, wss1, wss2, wss3, tk1, tk2, tk3, ser1, ser2, ser3;
  logic td13b, m3_14, o_qs, qn1, mn1, wq1, wm1, td13, m2_14, qn2, mn2, qn3, mn3, wq2, wq3, wm2, wm3;
  logic m1_wt, m2_wt, m3_wt, m4_wt; logic tn, tn2; logic [TSW-1:0] m1_ts; logic [7:0] q;
  wire  tv = (o_ax31 == o_bx31) & (s31 != o_ax31);
  always_ff @(posedge clk) begin
    if (rstv[0]) begin m1_wt <= 1'b0; m2_wt <= 1'b0; m3_wt <= 1'b0; m4_wt <= 1'b0; end else begin m1_wt <= x_wt; m2_wt <= m1_wt; m3_wt <= m2_wt; m4_wt <= m3_wt; end
    tn <= |q; tn2 <= tn | td13b | (m3_14 & ~(qn2 ^ sr_m)); td13b <= td13; m3_14 <= m2_14;
    o_qs <= x_qs;
    // Q / M (DIV0U, DIV0S, DIV1): computed in M1 / M2, written at the end of M4 with T
    qn1 <= (m1_ts[13] & o_ax31) | (m1_ts[14] & (o_qs ^ t_c ^ ~sr_q)); mn1 <= m1_ts[13] & o_bx31;
    wq1 <= m1_ts[12] | m1_ts[13] | m1_ts[14]; wm1 <= m1_ts[12] | m1_ts[13]; td13 <= m1_ts[13] & (o_ax31 ^ o_bx31); m2_14 <= m1_ts[14];
    qn2 <= qn1; mn2 <= mn1; qn3 <= qn2; mn3 <= mn2;
    if (rstv[0]) begin wq2 <= 1'b0; wq3 <= 1'b0; wm2 <= 1'b0; wm3 <= 1'b0; end
    else begin wq2 <= wq1 & m2_wt; wq3 <= wq2; wm2 <= wm1 & m2_wt; wm3 <= wm2; end                   // (valid in M3 / M4; squashed with the T chain)
    if (rstv[0]) begin sr_q <= 1'b0; sr_m <= 1'b0; end else begin if (wq3 & ~sq & ~fv4) sr_q <= qn3; if (wm3 & ~sq & ~fv4) sr_m <= mn3; if (wsr3 & ~sq & ~fv4 & ~lm4) begin sr_q <= m4_data[8]; sr_m <= m4_data[9]; end end
    m1_ts <= x_ts;
    // SR (MD RB BL FD IMASK S): written at the end of M4 from the result (LDC Rm,SR / LDC.L @Rm+,SR), CLRS / SETS; the chains are the T chain's (valid in M2 / M3 / M4)
    wfp1 <= m1_ts[21]; wfs1 <= m1_ts[22]; wsr1 <= m1_ts[15]; wcs1 <= m1_ts[16]; wss1 <= m1_ts[17]; tk1 <= m1_ts[19]; m1_ser <= x_ts[18]; ser1 <= m1_ser;
    if (rstv[1]) begin wfp2 <= 1'b0; wfp3 <= 1'b0; wfs2 <= 1'b0; wfs3 <= 1'b0; end else begin wfp2 <= wfp1 & m2_wt; wfp3 <= wfp2; wfs2 <= wfs1 & m2_wt; wfs3 <= wfs2; end
    if (rstv[1]) begin wsr2 <= 1'b0; wsr3 <= 1'b0; wcs2 <= 1'b0; wcs3 <= 1'b0; wss2 <= 1'b0; wss3 <= 1'b0; tk2 <= 1'b0; tk3 <= 1'b0; ser2 <= 1'b0; ser3 <= 1'b0; end
    else begin wsr2 <= wsr1 & m2_wt; wsr3 <= wsr2; wcs2 <= wcs1 & m2_wt; wcs3 <= wcs2; wss2 <= wss1 & m2_wt; wss3 <= wss2; tk2 <= tk1 & m2_wt; tk3 <= tk2; ser2 <= ser1; ser3 <= (ser2 & ~sl3) | ser_dyn; end
    r_rbk <= rstv[1] ? 1'b0 : (md_n & rb_n);
    if (exc_set) begin r_md <= 1'b1; r_rb <= 1'b1; r_bl <= 1'b1; end
    if (rstv[2]) begin r_md <= RESET_MD; r_rb <= RESET_RB; r_bl <= RESET_BL; r_fd <= 1'b0; r_im <= 4'hF; r_s <= 1'b0; r_fsz <= 1'b0; r_fser <= 1'b0; end
    else if (~sq & ~fv4) begin
      if (wsr3 & ~lm4) begin r_md <= m4_data[30]; r_rb <= m4_data[29]; r_bl <= m4_data[28]; r_fd <= m4_data[15]; r_im <= m4_data[7:4]; r_s <= m4_data[1]; end
      if (wfp3) begin r_fsz <= m4_data[20]; r_fser <= ~m4_data[18] | (|m4_data[11:7]); end
      if (wfs3) r_fsz <= ~r_fsz;
      if (wcs3) r_s <= 1'b0;
      if (wss3) r_s <= 1'b1;
    end
    q[0] <= (m1_ts[0] & t_c) | (m1_ts[1] & ~t_c) | (m1_ts[4] & o_a0);
    q[1] <= (m1_ts[5] & o_a31) | (m1_ts[7] & ~o_a31) | m1_ts[11];
    q[2] <= m1_ts[2] & tv;
    q[3] <= (m1_ts[6] & (&eqb)) | (m1_ts[9] & (|eqb));
    q[4] <= m1_ts[10] & (&tstb);
    q[5] <= m1_ts[8] & ~o_a31 & ~(&azb);
    q[6] <= m1_ts[3] & azb[3] & azb[2] & azb[1] & alo1;
    q[7] <= m1_ts[20] & azb[3] & azb[2] & azb[1] & azb[0];                            // TAS.B: T = (the loaded byte == 0)
    if (rstv[2]) begin sr_t <= 1'b0; sr_tb_r <= 1'b0; end else if (m4_wt & ~sq & ~tk3 & ~fv4 & ~(wsr3 & lm4)) begin sr_t <= wsr3 ? m4_data[0] : tn2; sr_tb_r <= wsr3 ? m4_data[0] : tn2; end
  end
`ifdef BU2_TOPDBG
  integer cyc4 = 0; always @(posedge clk) begin cyc4 <= cyc4 + 1; if (wfp3 | wfs3) $display("TFLAG %0d fp write wfp3=%b wfs3=%b sd=%08x sq=%b fv4=%b fsz=%b fser=%b", cyc4, wfp3, wfs3, m4_sd, sq, fv4, r_fsz, r_fser); end
`endif
  assign fsz = r_fsz; assign fser = r_fser;
  assign sr_tb = sr_tb_r; assign rbk = r_rbk; assign md = r_md; assign fd = r_fd; assign bl = r_bl; assign s_o = r_s; assign imask = r_im; assign m4_ser = ser3; assign m3_ser = ser2 | ser_dyn;
  assign sr_img = {1'b0, r_md, r_rb, r_bl, 12'd0, r_fd, 5'd0, sr_m, sr_q, r_im, 2'd0, r_s, sr_t};
  assign m1_wt_o = m1_wt; assign m2_wt_o = m2_wt; assign m3_wt_o = m3_wt;
endmodule
