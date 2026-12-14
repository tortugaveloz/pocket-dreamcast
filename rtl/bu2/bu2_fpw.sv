// The FPU of the incremental 200 MHz SH-4 as a coprocessor of the wrapper (docs/cpu-200mhz-incremental.md, "The FPU").
//   Commands arrive in program order from three channels of the core that are already in order and flow-controlled:
//     cw_*  a store to the magic window 0xE3FC0000 | (opcode << 2) (an FP instruction without integer result, or the data of LDS Rm,FPUL / FPSCR and of an FMOV load):
//           queued, executed in order. cw_ir[15] = 0 marks the high word of an FMOV load with SZ = 1.
//     sw_*  the write buffer entry of an FMOV FRm,@Rn (size 3, data[31] = 1: sw_info = {h, m}): the data of the register is delivered when the FPU has executed everything in front
//     fx_*  an uncached load of the window (STS FPUL / FPSCR, the T of FCMP): answered when the FPU has executed everything in front
//   This first version (phase A) drives the 100 MHz FPU (sh4_fpu) with the issue protocol of sh4_core: one command per clock when its hazard logic allows it; its timing is not the 200 MHz one.
module bu2_fpw #(parameter int FIPR_SER = 1, parameter bit FP2 = 1'b0) (
  input  logic        clk, rst,
  input  logic        cw_v, input logic [15:0] cw_ir, input logic [31:0] cw_d, output logic cw_ready,
  input  logic        sw_v, input logic [7:0] sw_info, output logic sw_have, output logic [31:0] sw_data, input logic sw_ack,
  input  logic        fx_v, input logic [15:0] fx_ir, output logic fx_have, output logic [31:0] fx_data,
  output logic        fpe_v                                                        // an FPU exception is pending (not delivered yet in this version)
);
  import sh4_pkg::*;
  import sh4_fp_pkg::*;
  uop_t cu;
  // ---------------------------------------------------------------- command FIFO
  localparam int FD = 8;
  logic [15:0] q_ir [0:FD-1]; logic [31:0] q_d [0:FD-1]; logic [3:0] q_n; logic [2:0] q_w, q_r;
  wire  q_empty = (q_n == 4'd0);
  assign cw_ready = (q_n < 4'd6);
  logic        pop, ipush; logic fx_exec;
  always_ff @(posedge clk) begin
    if (rst) begin q_n <= 4'd0; q_w <= 3'd0; q_r <= 3'd0; end
    else begin
      if (ipush) begin q_ir[q_w] <= fx_ir; q_d[q_w] <= 32'd0; q_w <= q_w + 3'd1; end
      else if (cw_v & cw_ready) begin q_ir[q_w] <= cw_ir; q_d[q_w] <= cw_d; q_w <= q_w + 3'd1; end
      if (pop) q_r <= q_r + 3'd1;
      q_n <= q_n + {3'b0, (cw_v & cw_ready) | ipush} - {3'b0, pop};
    end
  end
  wire [15:0] h_ir = q_ir[q_r]; wire [31:0] h_d = q_d[q_r];
  // ---------------------------------------------------------------- the FPU
  logic        e_v; logic i_iss;
  logic        g_v; logic [4:0] g_fop, g_fn, g_fm; logic [1:0] g_fvn, g_fvm, g_cls, g_kind, g_fmaop; logic g_ftrc, g_x, g_sf, g_sm, g_ov;
  logic        pser, hz, fpu_busy, fpu_tpend, t_we, t_val, ser_needed, fexc_v;
  logic [31:0] st_data, fpul_o, fpscr_o, cw_data, exc_pc;
  logic        ld_v; logic [4:0] ld_fn; logic [31:0] ld_data;
  logic        fpul_wr, fpscr_wr; logic exc_ack_r;
  logic [2:0]  i_cls; logic i_rn, i_rm, i_r0, i_wn, i_ru, i_wu; logic [2:0] i_ws; logic i_ov; logic [1:0] i_vx, i_fvn, i_fvm; logic [4:0] i_fn, i_fm; logic [19:0] i_ri;
  logic [15:0] i_hm_w; always_comb for (int k = 0; k < 16; k++) i_hm_w[k] = ((i_rn | i_wn) & (i_fn[3:0] == 4'(k))) | (i_rm & (i_fm[3:0] == 4'(k))) | (i_r0 & (k == 0));   // (the 200 MHz FPU's hazard mask; the golden adapter is not timing-equivalent any more, see the docs)
  generate if (FP2) begin : g_fp2
      fp2_fpu #(.FIPR_SER(FIPR_SER)) fpu (.clk, .rst, .flush(1'b0),
    .go(g_v), .go2(g_v), .g_fop, .g_fn, .g_fm, .g_fvn, .g_fvm, .g_pc(32'd0), .kill(1'b0), .kill_rp(1'b0), .g_cls, .g_kind, .g_fmaop, .g_ftrc, .g_x, .g_xc(g_x), .g_xm(g_x), .g_sf, .g_sm, .g_ov, .pser_o(pser),
    .i_fop(cu.fop), .i_cq(i_cls == 3'd1), .i_cp(i_cls == 3'd2), .i_cx((i_cls == 3'd3) | (i_cls == 3'd5)), .i_cd(i_cls == 3'd4), .i_wn, .i_wu, .i_uf(i_ru | i_wu), .i_wsh({i_ws == 3'd4, i_ws == 3'd3, i_ws == 3'd2, i_ws == 3'd1}), .i_hm(i_hm_w), .i_ov, .i_vx, .i_fvn, .i_fvm, .i_fn, .i_fm, .i_iss, .hz, .dbg_hz(), .i_ri,
    .st_data, .ld_v, .ld_fn, .ld_data, .fpul_wr, .fpscr_wr, .cw_data, .fpul_o, .fpscr_o,
    .busy(fpu_busy), .tpend(fpu_tpend), .t_we, .t_val, .ser_needed, .exc_v(fexc_v), .exc_pc, .exc_ack(exc_ack_r), .dbg_f(), .dbg_xf());
  end else begin : g_fp1
      sh4_fpu #(.FIPR_SER(FIPR_SER)) fpu (.clk, .rst, .flush(1'b0),
    .go(g_v), .g_fop, .g_fn, .g_fm, .g_fvn, .g_fvm, .g_pc(32'd0), .kill(1'b0), .kill_rp(1'b0), .g_cls, .g_kind, .g_fmaop, .g_ftrc, .g_x, .g_sf, .g_sm, .g_ov, .pser_o(pser),
    .i_cls, .i_rn, .i_rm, .i_r0, .i_wn, .i_ru, .i_wu, .i_ws, .i_ov, .i_vx, .i_fvn, .i_fvm, .i_fn, .i_fm, .i_iss, .hz, .dbg_hz(), .i_ri,
    .st_data, .ld_v, .ld_fn, .ld_data, .fpul_wr, .fpscr_wr, .cw_data, .fpul_o, .fpscr_o,
    .busy(fpu_busy), .tpend(fpu_tpend), .t_we, .t_val, .ser_needed, .exc_v(fexc_v), .exc_pc, .exc_ack(exc_ack_r), .dbg_f(), .dbg_xf());
  end endgenerate
  assign fpe_v = fexc_v;
  // ---------------------------------------------------------------- state tracked in program order (the decode of the commands behind an FPSCR write must see the new SZ / PR)
  logic a_sz, a_pr; logic cmp_t; logic [1:0] hold; logic [1:0] mu;
  // ---------------------------------------------------------------- the current micro-op: the head of the FIFO (one or two micro-ops), or the pseudo micro-op of a register read
  logic        sy_rd;                                                   // a register read for a store (F_ST) is issued now
  logic [4:0]  sy_fm;
  wire         hi_w  = ~h_ir[15];
  wire  [15:0] fir   = hi_w ? {1'b1, h_ir[14:0]} : h_ir;
  uop_t        up_d; uop_t us_d; logic seq_last_d; logic [31:0] rel_d;
  sh4_decode dec (.ir(fir), .pc(32'd0), .big_endian(1'b0), .up(up_d), .seq_step(3'd0), .us(us_d), .seq_last(seq_last_d), .rel(rel_d));
  wire  is_f   = (fir[15:12] == 4'hF);
  wire  is_lds = (h_ir[15:12] == 4'h4);                              // LDS Rm,FPUL / FPSCR and the .L forms: write the control register with h_d
  wire  fm_ld  = is_f & ((fir[3:0] == 4'h6) | (fir[3:0] == 4'h8) | (fir[3:0] == 4'h9));
  wire  fm_rr  = is_f & (fir[3:0] == 4'hC);
  logic [4:0] fn_e, fm_e;
  always_comb begin
    cu = up_d; fn_e = up_d.fn; fm_e = up_d.fm;
    if (fm_ld & a_sz) fn_e = {fir[8], fir[11:9], 1'b0} | {4'd0, hi_w};
    if (fm_rr & a_sz) begin fn_e = {fir[8], fir[11:9], 1'b0} | {4'd0, mu[0]}; fm_e = {fir[4], fir[7:5], 1'b0} | {4'd0, mu[0]}; end
    if (sy_rd) begin cu = '0; cu.fp = 1'b1; cu.fop = F_ST; fm_e = sy_fm; fn_e = 5'd0; end
    cu.fn = fn_e; cu.fm = fm_e;
  end
  wire        two_mu  = fm_rr & a_sz;                                  // FMOV DRm,DRn: two micro-ops
  wire        h_valid = ~q_empty & ~sy_rd & ~hold[1] & ~hold[0] & is_f;
  logic [2:0] c_fc; logic rn_, rm_, r0_, wn_, ru_, wu_, mac_; logic [2:0] ws_;
  always_comb begin
    c_fc = fp_class(cu);
    {rn_, rm_, r0_, wn_, ru_, wu_, ws_, mac_} = fp_flags(cu);
  end
  wire        fop_dbl = a_pr & (cu.fop == F_ADD || cu.fop == F_SUB || cu.fop == F_MUL || cu.fop == F_DIV || cu.fop == F_SQRT || cu.fop == F_CMPEQ || cu.fop == F_CMPGT || cu.fop == F_FTRC || cu.fop == F_CNVDS);
  wire        fop_vec = (cu.fop == F_IPR) | (cu.fop == F_TRV);
  wire        fma_op  = (cu.fop == F_ADD) | (cu.fop == F_SUB) | (cu.fop == F_MUL) | (cu.fop == F_MAC);
  wire        flt_op  = (cu.fop == F_FLOAT) | (cu.fop == F_FTRC);
  assign i_cls = c_fc; assign i_rn = rn_; assign i_rm = rm_; assign i_r0 = r0_; assign i_wn = wn_; assign i_ru = ru_; assign i_wu = wu_; assign i_ws = ws_;
  assign i_ov = (cu.fop == F_LD) | (cu.fop == F_LDI0) | (cu.fop == F_LDI1);
  assign i_vx = {cu.fop == F_TRV, fop_vec};
  assign i_fvn = cu.fvn; assign i_fvm = cu.fvm; assign i_fn = fn_e; assign i_fm = fm_e;
  assign i_ri = fp_ri(cu.fop == F_ST, fop_dbl, fop_vec, mac_, fn_e, fm_e, cu.fvn);
  logic [19:0] sig_q; wire [19:0] sig = {h_valid, cu.fop, fn_e, fm_e, mu[0], sy_rd};
  always_ff @(posedge clk) sig_q <= sig;
  wire        iss_c = (h_valid | sy_rd) & (sig_q == sig) & ~hz;                                // (the micro-op has been presented for a clock: the scoreboard look-up of fp2_fpu is registered)                                    // the micro-op is issued in this clock
  assign i_iss = iss_c;
  // pop the FIFO when its last micro-op issues, or when a control register command / a no-op is done
  logic       c_done;                                                          // a control-register command of the head executes now
  logic [2:0] qq;                                                              // clocks without activity (settling of the FPU's busy / T results)
  wire        q_sync = ~e_v & ~fpu_busy & ~fpu_tpend & ~t_we & ~sy_rd & ~hold[1] & ~hold[0] & (qq >= 3'd3);
  always_ff @(posedge clk) begin
    if (rst) qq <= 3'd0;
    else if (e_v | fpu_busy | fpu_tpend | t_we | sy_rd | i_iss | fpscr_wr | fpul_wr) qq <= 3'd0;
    else if (qq != 3'd7) qq <= qq + 3'd1;
  end
  assign fpul_wr  = c_done & (h_ir[5] == 1'b0);
  assign fpscr_wr = c_done & (h_ir[5] == 1'b1);
  assign cw_data  = h_d;
  assign c_done   = is_lds & ~q_empty & ~sy_rd & ~hold[1] & ~hold[0] & ~e_v & ~fpu_busy & (qq >= 3'd3);
  assign pop      = (h_valid & i_iss & (~two_mu | mu[0])) | c_done | (~q_empty & ~is_lds & ~is_f);
  // ---------------------------------------------------------------- issue -> E: the micro-op's fields one clock later (the core's issue bundle)
  logic [31:0] ld_dd [0:1]; logic [4:0] ld_fd [0:1]; logic ld_vv [0:1];
  always_ff @(posedge clk) begin
    e_v <= i_iss & ~rst;
    g_v <= i_iss & ~rst;
    g_fop <= cu.fop; g_fn <= fn_e; g_fm <= fm_e; g_fvn <= cu.fvn; g_fvm <= cu.fvm;
    g_cls <= (c_fc == 3'd2) ? (pser ? 2'd0 : 2'd2) : (c_fc == 3'd1) ? 2'd1 : 2'd0;
    g_kind <= fma_op ? 2'd1 : flt_op ? 2'd2 : 2'd0;
    g_fmaop <= (cu.fop == F_ADD) ? 2'd0 : (cu.fop == F_SUB) ? 2'd1 : (cu.fop == F_MUL) ? 2'd2 : 2'd3;
    g_ftrc <= (cu.fop == F_FTRC);
    g_x <= i_iss & ~((c_fc == 3'd1) | ((c_fc == 3'd2) & ~pser));
    g_sf <= (c_fc == 3'd2) & ~pser & fma_op;
    g_sm <= (c_fc == 3'd2) & ~pser & flt_op;
    g_ov <= i_ov;
    // FP load: the data lands two clocks after the issue (ld_v), the register name is the operand of the micro-op
    ld_vv[0] <= i_iss & (cu.fop == F_LD) & ~rst; ld_fd[0] <= fn_e; ld_dd[0] <= h_d;
    ld_vv[1] <= ld_vv[0]; ld_fd[1] <= ld_fd[0]; ld_dd[1] <= ld_dd[0];
  end
  assign ld_v = ld_vv[1]; assign ld_fn = ld_fd[1]; assign ld_data = ld_dd[1];
  // micro-op counter of the two-micro-op commands, the hold after an FPSCR write
  always_ff @(posedge clk) begin
    if (rst) begin mu <= 2'd0; hold <= 2'd0; a_sz <= 1'b0; a_pr <= 1'b0; end
    else begin
      if (h_valid & i_iss) mu <= (two_mu & ~mu[0]) ? 2'd1 : 2'd0;
      if (hold != 2'd0) hold <= hold - 2'd1;
      if (h_valid & i_iss & (cu.fop == F_SCHG)) a_sz <= ~a_sz;
      if (h_valid & i_iss & ((cu.fop == F_SCHG) | (cu.fop == F_RCHG))) hold <= 2'd3;       // the toggle reaches the register file's bank select three clocks after the issue: the next command reads with the new bank
      if (fpscr_wr) begin a_sz <= h_d[20]; a_pr <= h_d[19]; hold <= 2'd2; end
    end
  end
  // ---------------------------------------------------------------- T of FCMP
  always_ff @(posedge clk) begin if (t_we) cmp_t <= t_val; end
  // ---------------------------------------------------------------- register read for a store (F_ST), and the reads of the control registers
  typedef enum logic [2:0] {S_IDLE, S_ISS, S_E, S_HAVE} sy_t;
  sy_t sy; logic sw_started;
  logic [4:0] sw_fm;
  always_comb begin
    if (a_sz) sw_fm = {sw_info[0], sw_info[3:1], 1'b0} | {4'd0, sw_info[4]};
    else      sw_fm = {1'b0, sw_info[3:0]};
  end
  assign sy_rd = (sy == S_ISS);
  assign sy_fm = sw_fm;
  always_ff @(posedge clk) begin
    if (rst) begin sy <= S_IDLE; sw_have <= 1'b0; end
    else begin
      case (sy)
        S_IDLE: if (sw_v & ~sw_have & q_empty & q_sync) sy <= S_ISS;
        S_ISS:  if (~hz) sy <= S_E;           // issued (i_iss = ~hz here)
        S_E:    begin sw_data <= st_data; sw_have <= 1'b1; sy <= S_HAVE; end   // E stage: qr[0] holds FR[fm]
        S_HAVE: if (sw_ack) begin sw_have <= 1'b0; sy <= S_IDLE; end
        default: sy <= S_IDLE;
      endcase
    end
  end
  // reads (uncached loads of the window)
  wire fx_go  = fx_v & q_empty & q_sync & ~sy_rd & (sy == S_IDLE) & ~fx_have & ~fx_exec;
  assign ipush = fx_go & (fx_ir[15:12] == 4'hF);                                 // an FP operation read as a command: it executes, then the read is answered with {exception, ~T}
  always_ff @(posedge clk) begin
    fx_have <= 1'b0; exc_ack_r <= 1'b0;
    if (rst) fx_exec <= 1'b0;
    if (ipush) fx_exec <= 1'b1;
    if (fx_exec & q_empty & q_sync) begin          // executed
      fx_exec <= 1'b0; fx_have <= 1'b1; fx_data <= {30'd0, fexc_v, ~cmp_t}; exc_ack_r <= fexc_v;
    end
    if (fx_go & (fx_ir[15:12] != 4'hF)) begin       // STS FPUL / FPSCR (and the .L forms): the register
      fx_have <= 1'b1;
      fx_data <= fx_ir[5] ? fpscr_o : fpul_o;
    end
  end
`ifdef BU2_FPDBG
 `ifdef BU2_FP2
  `define FPU_H g_fp2.fpu
 `else
  `define FPU_H g_fp1.fpu
 `endif
  integer cy = 0; always @(posedge clk) begin cy <= cy + 1;
    if (cw_v & cw_ready) $display("FPW %0d CMD ir=%04x d=%08x", cy, cw_ir, cw_d);
    if (i_iss) $display("FPW %0d ISS fop=%0d fn=%0d fm=%0d cls=%0d sy_rd=%b pend=%08x ws=%0d pser=%b", cy, cu.fop, fn_e, fm_e, c_fc, sy_rd, `FPU_H.pend, ws_, pser);
    if (ld_v) $display("FPW %0d LD fn=%0d data=%08x", cy, ld_fn, ld_data);
    if (`FPU_H.we) $display("FPW %0d FPRW %0d <= %08x", cy, `FPU_H.wi, `FPU_H.wd);
    if (sw_have & ~sw_ack) ; 
    if (sy == S_E) $display("FPW %0d SW info=%02x data=%08x fm=%0d qr0=%08x ra0=%0d q0=%08x", cy, sw_info, st_data, sw_fm, `FPU_H.qr[0], `FPU_H.ra[0], `FPU_H.q[0]);
    if (i_iss) $display("FPW %0d   i_ri=%05x ra0=%0d q0=%08x g_x=%b", cy, i_ri, `FPU_H.ra[0], `FPU_H.q[0], g_x);
    if (fx_have) $display("FPW %0d FX ir=%04x data=%08x", cy, fx_ir, fx_data);
    if (fpul_wr | fpscr_wr) $display("FPW %0d CTL %b%b data=%08x", cy, fpul_wr, fpscr_wr, h_d);
  end
`endif
endmodule
