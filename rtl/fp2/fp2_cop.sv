// The FPU coprocessor of the 200 MHz SH-4 wrapper (docs/cpu-200mhz-incremental.md, "The FPU"): the same function as rtl/bu2/bu2_fpw.sv (the golden version with the 100 MHz FPU), cut into registered stages:
//   FIFO -> hd (head register) -> D1 (opcode decode: operation, registers, SZ expansion) -> D2 (issue class, flags, FPR read indices) -> issue (fp2_fpu, hazards / calendar)
// Commands: cw_* (the core's command port, in program order: an FP instruction, the data of LDS Rm,FPUL / FPSCR, the loaded word of an FMOV load, the command of an FMOV store: F_ST), sw_* (the data of the FMOV stores,
// in the order of their commands: the wrapper pairs them with the write buffer entries), fx_* (an uncached load of the window: STS FPUL / FPSCR, or an FP operation executed by the read, answered with {exception, ~T}).
// All in program order; the fx requests wait until everything in front has executed.
module fp2_cop (
  input  logic        clk, rst_in,
  input  logic        cw_v, input logic [15:0] cw_ir, input logic [31:0] cw_d, output logic cw_ready,
  output logic        sw_have, output logic [31:0] sw_data, input logic sw_ack,
  input  logic        fx_v, input logic [15:0] fx_ir, output logic fx_have, (* dont_merge, preserve *) output logic fx_havew, output logic [31:0] fx_data,
  output logic        fpe_v
);
  import sh4_pkg::*;
  import sh4_fp_pkg::*;
  `include "fp2_funcs.svh"
  (* dont_merge, preserve *) logic rst_p; (* dont_merge, preserve *) logic [3:0] rstv; initial begin rstv = 4'hF; rst_p = 1'b1; end always_ff @(posedge clk) begin rstv <= {4{rst_in}}; rst_p <= rst_in; end      // (the coprocessor's own copies of the reset: rstv spread over the uses of the front end, rst_p for the unit)
  // ---------------------------------------------------------------- command FIFO and its head register
  localparam int FD = 16;
  // (MLAB: an M10K here has a minimum period of 5.555 ns in this mode, the clock-enabled read)
  (* ramstyle = "MLAB, no_rw_check" *) logic [15:0] q_ir [0:FD-1]; (* ramstyle = "MLAB, no_rw_check" *) logic [31:0] q_d [0:FD-1]; logic [4:0] q_n; logic [3:0] q_w, q_r;
  logic        ipush_pre, hb_take, hd_mv; logic fx_exec, fx_ex2, pe_r, qt_r; logic fx_arm;
  wire         q_empty = (q_n == 5'd0);
  // input stage: a command accepted (credit register rdy_r: the FIFO has room for two more than the stage holds) or an FP instruction executed by a read is pushed one clock later (ci_p, from registers)
  logic        rdy_r, ci_p, ipush_r, fx_isf_q; logic [15:0] ci_ir, fx_ir_q; logic [31:0] ci_d;
  assign cw_ready = rdy_r;       // (the core replays a command that finds rdy_r low in M3; up to five commands are in flight behind the count: FD = 16)
  wire         push_pre = cw_v | ipush_pre;                  // (the core has taken the credit decision (rdy_r, a clock or more ago): a command that arrives is always taken)
  always_ff @(posedge clk) begin
    rdy_r <= (q_n < 5'd10) & ~rstv[0]; ci_p <= push_pre & ~rstv[0]; ipush_r <= ipush_pre & ~rstv[0];
    ci_ir <= cw_ir; ci_d <= cw_d; fx_ir_q <= fx_ir; fx_isf_q <= (fx_ir[15:12] == 4'hF);
  end
  logic        hd_v; logic [15:0] hd_ir; logic [31:0] hd_d;
  // the FIFO -> head -> HB transfers are two-phase (the decision is a register, the act a clock later): nothing else can change what the decision looked at in between
  logic        pop_arm, mv_arm, hd_v1;
  wire         mv_d = hd_v & hd_v1 & ~hb_v & ~mv_arm;
  always_ff @(posedge clk) begin
    // the head register may be refilled in the clock its entry moves on (pop and move act together: the decode registers behind it hold the entry), so the loop is three clocks
    pop_arm <= ~q_empty & ~pop_arm & (~hd_v | mv_d) & ~rstv[0];
    hd_v1   <= hd_v & ~q_pop & ~rstv[0];                                       // (the head has held its entry for a clock)
    mv_arm  <= mv_d & ~rstv[0];
  end
  wire         q_pop = pop_arm;
  always_ff @(posedge clk) begin
    if (ci_p) begin q_ir[q_w] <= ipush_r ? fx_ir_q : ci_ir; q_d[q_w] <= ci_d; end         // (the data of an executed-by-read command is not used)
    if (rstv[0]) begin q_n <= 5'd0; q_w <= 4'd0; q_r <= 4'd0; hd_v <= 1'b0; end
    else begin
      if (ci_p) q_w <= q_w + 4'd1;
      q_n <= q_n + {4'b0, ci_p} - {4'b0, q_pop};
      if (q_pop) begin hd_v <= 1'b1; hd_ir <= q_ir[q_r]; hd_d <= q_d[q_r]; q_r <= q_r + 4'd1; end
      else if (hd_mv) hd_v <= 1'b0;
    end
  end
  // ---------------------------------------------------------------- the FPU and its state tracked in program order (a_sz, a_pr: the decode of the commands behind an FPSCR write / FSCHG must see the new SZ / PR)
  logic [4:0]  d2_fop;
  logic        e_v, i_iss, g_v; (* dont_merge, preserve *) logic g_v2; logic [4:0] g_fop, g_fn, g_fm; logic [1:0] g_fvn, g_fvm, g_cls, g_kind, g_fmaop; logic g_ftrc, g_x, g_sf, g_sm, g_ov; (* dont_merge, preserve *) logic g_xc, g_xm;
  logic        pser, hz, fpu_busy, fpul_busy, fpu_tpend, t_we, t_val, ser_needed, fexc_v, exc_ack_r;
  logic [31:0] st_data, fpul_o, fpscr_o, cw_data, exc_pc;
  logic        ld_v; logic [4:0] ld_fn; logic [31:0] ld_data;
  logic        fpul_wr, fpscr_wr;
  logic        i_cq, i_cp, i_cx, i_cd, i_cb, i_wn, i_wu, i_uf; logic [3:0] i_wsh; logic [15:0] i_hm; logic i_ov; logic [1:0] i_vx, i_fvn, i_fvm; logic [4:0] i_fn, i_fm; logic [19:0] i_ri;
  fp2_fpu fpu (.clk, .rst(rst_p), .flush(1'b0),
    .go(g_v), .go2(g_v2), .g_fop, .g_fn, .g_fm, .g_fvn, .g_fvm, .g_pc(32'd0), .kill(1'b0), .kill_rp(1'b0), .g_cls, .g_kind, .g_fmaop, .g_ftrc, .g_x, .g_xc, .g_xm, .g_sf, .g_sm, .g_ov, .pser_o(pser),
    .i_fop(d2_fop), .i_cq, .i_cp, .i_cx, .i_cd, .i_cb, .i_wn, .i_wu, .i_uf, .i_wsh, .i_hm, .i_ov, .i_vx, .i_fvn, .i_fvm, .i_fn, .i_fm, .i_iss, .hz, .dbg_hz(), .i_ri,
    .st_data, .ld_v, .ld_fn, .ld_data, .fpul_wr, .fpscr_wr, .cw_data, .fpul_o, .fpscr_o,
    .busy(fpu_busy), .fpul_busy(fpul_busy), .tpend(fpu_tpend), .t_we, .t_val, .ser_needed, .exc_v(fexc_v), .exc_pc, .exc_ack(exc_ack_r), .dbg_f(), .dbg_xf());
  assign fpe_v = fexc_v;
  logic a_sz, a_pr; logic cmp_t; logic [1:0] mu;
  // ---------------------------------------------------------------- D1: the opcode of the head: the operation, the register numbers (SZ = 1: FMOV pairs), the kind of command
  function automatic logic [4:0] fop_of(input logic [15:0] ir);
    case (ir[3:0])
      4'h0: fop_of = F_ADD;  4'h1: fop_of = F_SUB;  4'h2: fop_of = F_MUL;  4'h3: fop_of = F_DIV;  4'h4: fop_of = F_CMPEQ;  4'h5: fop_of = F_CMPGT;
      4'h6, 4'h8, 4'h9: fop_of = F_LD;  4'h7, 4'hA, 4'hB: fop_of = F_ST;  4'hC: fop_of = F_MOV;  4'hE: fop_of = F_MAC;
      4'hD: case (ir[7:4])
        4'h0: fop_of = F_STS;  4'h1: fop_of = F_LDS;  4'h2: fop_of = F_FLOAT;  4'h3: fop_of = F_FTRC;  4'h4: fop_of = F_NEG;  4'h5: fop_of = F_ABS;  4'h6: fop_of = F_SQRT;  4'h7: fop_of = F_SRRA;
        4'h8: fop_of = F_LDI0; 4'h9: fop_of = F_LDI1; 4'hA: fop_of = F_CNVSD; 4'hB: fop_of = F_CNVDS; 4'hE: fop_of = F_IPR;
        4'hF: fop_of = (ir[11:8] == 4'b0011) ? F_SCHG : (ir[11:8] == 4'b1011) ? F_RCHG : (ir[9:8] == 2'b01) ? F_TRV : !ir[8] ? F_SCA : F_NONE;
        default: fop_of = F_NONE;
      endcase
      default: fop_of = F_NONE;
    endcase
  endfunction
  wire         hi_w  = ~hd_ir[15];                                         // the high word of an FMOV load with SZ = 1
  wire  [15:0] fir   = hi_w ? {1'b1, hd_ir[14:0]} : hd_ir;
  wire         is_f  = (fir[15:12] == 4'hF);
  wire         is_lds = (hd_ir[15:12] == 4'h4);
  wire  [4:0]  fop0  = fop_of(fir);
  wire         fm_ld = is_f & ((fir[3:0] == 4'h6) | (fir[3:0] == 4'h8) | (fir[3:0] == 4'h9));
  wire         fm_rr = is_f & (fir[3:0] == 4'hC);
  logic        d1_v, d1_mu, d1_two; logic [4:0] d1_fop, d1_fnu, d1_fmu; logic [1:0] d1_fvn, d1_fvm; logic [31:0] d1_d; logic d1_ctl; logic [15:0] d1_ir;
  logic        d2_v; logic d2_take, ctl_go; logic d1_f;
  wire         d1_free = ~d1_v;
  wire         ctl_idle;                                                     // everything in front of a control register command has executed
  // a control register command (LDS ...,FPUL / FPSCR): kept in D1 until the FPU is quiet, then executed
  // HB: the head's decode in registers (the FIFO's RAM output is slow: only the opcode decode sits behind it)
  logic        hb_v, hb_ok, hb_hiw, hb_isf, hb_islds, hb_fmld, hb_fmst, hb_fmrr, hb_ir5, hb_sel8; logic [15:0] hb_fir; logic [4:0] hb_fop; logic [31:0] hb_d;
  // the head's decode in two register stages, formed every clock from the head register (valid two clocks after the head was loaded: the move to HB is armed a clock after the load, see mv_arm)
  // stage A: the decodes of the three nibbles apart; stage B: their combination
  logic        ha_isf, ha_islds, ha_fmld, ha_fmst, ha_fmrr, ha_ir5, ha_hiw, ha_nd, ha_f1, ha_lo_ok, ha_d_ok, ha_g_ok, ha_sel8; logic [15:0] ha_fir; logic [4:0] ha_lo, ha_d, ha_g;
  logic        hdd_ok, hdd_hiw, hdd_isf, hdd_islds, hdd_fmld, hdd_fmst, hdd_fmrr, hdd_ir5, hdd_sel8; logic [15:0] hdd_fir; logic [4:0] hdd_fop;
  always_ff @(posedge clk) begin
    ha_fir <= fir; ha_isf <= (hd_ir[14:12] == 3'b111); ha_islds <= is_lds; ha_fmld <= is_f & ((fir[3:0] == 4'h6) | (fir[3:0] == 4'h8) | (fir[3:0] == 4'h9)); ha_fmst <= is_f & ((fir[3:0] == 4'h7) | (fir[3:0] == 4'hA) | (fir[3:0] == 4'hB)); ha_fmrr <= is_f & (fir[3:0] == 4'hC); ha_hiw <= hi_w; ha_ir5 <= hd_ir[5];
    ha_nd <= (fir[3:0] == 4'hD); ha_f1 <= (fir[7:4] == 4'hF);
    ha_lo <= (fir[3:0] == 4'hD) ? F_NONE : fop_of({4'hF, 8'h00, fir[3:0]});                  ha_lo_ok <= (fir[3:0] != 4'hD) & (fop_of({4'hF, 8'h00, fir[3:0]}) != F_NONE);
    ha_d  <= (fir[7:4] == 4'hF) ? F_NONE : fop_of({4'hF, 4'h0, fir[7:4], 4'hD});             ha_d_ok <= (fir[7:4] != 4'hF) & (fop_of({4'hF, 4'h0, fir[7:4], 4'hD}) != F_NONE);
    ha_g  <= fop_of({4'hF, fir[11:8], 4'hF, 4'hD});                                           ha_g_ok <= (fop_of({4'hF, fir[11:8], 4'hF, 4'hD}) != F_NONE);
    ha_sel8 <= (fir[3:0] == 4'hD) & ((fir[7:4] == 4'h1) | (fir[7:4] == 4'h3) | (fir[7:4] == 4'hB));
    hdd_fir <= ha_fir; hdd_isf <= ha_isf; hdd_islds <= ha_islds; hdd_fmld <= ha_fmld; hdd_fmst <= ha_fmst; hdd_fmrr <= ha_fmrr; hdd_hiw <= ha_hiw; hdd_ir5 <= ha_ir5;
    hdd_fop <= ha_nd ? (ha_f1 ? ha_g : ha_d) : ha_lo;
    hdd_ok  <= (ha_isf & (ha_nd ? (ha_f1 ? ha_g_ok : ha_d_ok) : ha_lo_ok)) | ha_islds;
    hdd_sel8 <= ha_sel8;
  end
  assign hd_mv   = mv_arm;
  always_ff @(posedge clk) begin
    if (rstv[1]) hb_v <= 1'b0;
    else if (hd_mv) hb_v <= 1'b1;
    else if (hb_take) hb_v <= 1'b0;
    if (hd_mv) begin hb_fir <= hdd_fir; hb_fop <= hdd_fop; hb_isf <= hdd_isf; hb_islds <= hdd_islds; hb_fmld <= hdd_fmld; hb_fmst <= hdd_fmst; hb_fmrr <= hdd_fmrr; hb_hiw <= hdd_hiw; hb_ir5 <= hdd_ir5; hb_d <= hd_d; hb_ok <= hdd_ok; hb_sel8 <= hdd_sel8;
                    end
  end
                                                                                  // (hb_ok: anything else is dropped)
  assign hb_take = hb_v & d1_free;
  logic [4:0] fn0, fm0;
  always_comb begin
    fn0 = {1'b0, hb_fir[11:8]}; fm0 = {1'b0, hb_fir[7:4]};
    if (hb_sel8) fm0 = {1'b0, hb_fir[11:8]};
    if (hb_fmld & a_sz) fn0 = {hb_fir[8], hb_fir[11:9], 1'b0} | {4'd0, hb_hiw};
    if (hb_fmrr & a_sz) begin fn0 = {hb_fir[8], hb_fir[11:9], 1'b0}; fm0 = {hb_fir[4], hb_fir[7:5], 1'b0}; end
    if (hb_fmst & a_sz) fm0 = {hb_fir[4], hb_fir[7:5], 1'b0} | {4'd0, hb_hiw};      // (the command of an FMOV store: the register pair, the high word has bit 15 of the opcode clear)
  end
  // the class, flags and kinds of the operation, decoded when D1 is loaded (the D1 -> D2 transfer is then a mux of registers)
  uop_t u0; always_comb begin u0 = '0; u0.fp = 1'b1; u0.fop = hb_fop; end
  logic [2:0] h_fc, h_ws; logic h_rn, h_rm, h_r0, h_wn, h_ru, h_wu, h_mac;
  always_comb begin h_fc = fp_class(u0); {h_rn, h_rm, h_r0, h_wn, h_ru, h_wu, h_ws, h_mac} = fp_flags(u0); if (fp2_pkg::FP_SHARE && (hb_fop == F_FLOAT || hb_fop == F_FTRC)) h_ws = 3'd3; end       // (FLOAT / FTRC on the FMA unit: the write slot of FADD)
  wire h_dbl = a_pr & (hb_fop == F_ADD || hb_fop == F_SUB || hb_fop == F_MUL || hb_fop == F_DIV || hb_fop == F_SQRT || hb_fop == F_CMPEQ || hb_fop == F_CMPGT || hb_fop == F_FTRC || hb_fop == F_CNVDS);
  logic [2:0] d1_fc; logic [9:0] d1_fl; logic d1_isst, d1_dbl, d1_vec, d1_fma, d1_flt, d1_ov, d1_trv;
  logic d1_vn, d1_cn;
  always_comb begin
    d1_vn = d1_v; d1_cn = d1_ctl;
    if (hb_take) begin d1_vn = hb_ok; d1_cn = hb_islds; end
    else if (d1_v & d2_take) begin if (d1_two & ~d1_mu) d1_vn = 1'b1; else d1_vn = 1'b0; end
    else if (d1_v & d1_ctl & ctl_go) d1_vn = 1'b0;
  end
  always_ff @(posedge clk) begin
    d1_f <= d1_vn & ~d1_cn & ~rstv[1];
    if (rstv[1]) begin d1_v <= 1'b0; a_sz <= 1'b0; a_pr <= 1'b0; d1_mu <= 1'b0; end
    else begin
      if (hb_take) begin
        d1_v <= hb_ok; d1_ir <= hb_fir; d1_d <= hb_d; d1_ctl <= hb_islds; d1_fop <= hb_fop; d1_fnu <= fn0; d1_fmu <= fm0; d1_fvn <= hb_fir[11:10]; d1_fvm <= hb_fir[9:8];
        d1_two <= hb_fmrr & a_sz; d1_mu <= 1'b0;
        d1_fc <= h_fc; d1_fl <= {h_rn, h_rm, h_r0, h_wn, h_ru, h_wu, h_ws, h_mac}; d1_isst <= (hb_fop == F_ST); d1_dbl <= h_dbl; d1_vec <= (hb_fop == F_IPR) | (hb_fop == F_TRV); d1_trv <= (hb_fop == F_TRV);
        d1_fma <= (hb_fop == F_ADD) | (hb_fop == F_SUB) | (hb_fop == F_MUL) | (hb_fop == F_MAC) | (fp2_pkg::FP_SHARE & ((hb_fop == F_FLOAT) | (hb_fop == F_FTRC))); d1_flt <= ~fp2_pkg::FP_SHARE & ((hb_fop == F_FLOAT) | (hb_fop == F_FTRC));
        d1_ov <= (hb_fop == F_LD) | (hb_fop == F_LDI0) | (hb_fop == F_LDI1);
        if (hb_isf & (hb_fop == F_SCHG)) a_sz <= ~a_sz;
        if (hb_islds & hb_ir5) begin a_sz <= hb_d[20]; a_pr <= hb_d[19]; end             // (LDS Rm,FPSCR / LDS.L @Rm+,FPSCR: the new modes for everything behind it)
      end else if (d1_v & d2_take) begin
        if (d1_two & ~d1_mu) begin d1_mu <= 1'b1; d1_fnu <= d1_fnu | 5'd1; d1_fmu <= d1_fmu | 5'd1; end else d1_v <= 1'b0;                  // (the second micro-op of FMOV DRm,DRn follows)
      end else if (d1_v & d1_ctl & ctl_go) d1_v <= 1'b0;
    end
  end
  // d1_f is a register (the valid and not-control flags of D1 as they become), the take of D2 is one AND of registers
  // the register numbers of the second micro-op of an FMOV register move with SZ = 1
  wire [4:0]   d1_fn_u = d1_fnu, d1_fm_u = d1_fmu;                           // (registers: the second micro-op of FMOV DRm,DRn sets bit 0 when it is started: below)
  // ---------------------------------------------------------------- D2: class, flags, FPR read indices
  logic [2:0] c_fc; logic rn_, rm_, r0_, wn_, ru_, wu_, mac_; logic [2:0] ws_;
  uop_t u1; always_comb begin u1 = '0; u1.fp = 1'b1; u1.fop = d1_fop; end
  always_comb begin
    c_fc = fp_class(u1);
    {rn_, rm_, r0_, wn_, ru_, wu_, ws_, mac_} = fp_flags(u1);
  end
  wire        fop_dbl1 = a_pr & (d1_fop == F_ADD || d1_fop == F_SUB || d1_fop == F_MUL || d1_fop == F_DIV || d1_fop == F_SQRT || d1_fop == F_CMPEQ || d1_fop == F_CMPGT || d1_fop == F_FTRC || d1_fop == F_CNVDS);
  wire        fop_vec1 = (d1_fop == F_IPR) | (d1_fop == F_TRV);
  logic [4:0] d2_fn, d2_fm; logic [1:0] d2_fvn, d2_fvm; logic [31:0] d2_d; logic [2:0] d2_fc; logic d2_rn, d2_rm, d2_r0, d2_wn, d2_ru, d2_wu, d2_mac; logic [2:0] d2_ws; logic [19:0] d2_ri;
  logic d2_fma, d2_flt; logic d2_ov; logic [1:0] d2_vx; logic d2_old;                  // d2_old: D2 has held the micro-op for a clock (the scoreboard look-up of the FPU is registered)
  // two-phase hand-offs (the decision is a register; the act, a clock later, is one AND of registers: nothing else can take D2 in between)
  logic d2_ld; logic d2_chg;                                                 // the issue register holds an FRCHG / FSCHG
  always_ff @(posedge clk) d2_chg <= (d2_fop == F_SCHG) | (d2_fop == F_RCHG);
  logic d2_cq, d2_cp, d2_cx, d2_cd, d2_cb, d2_uf; logic [3:0] d2_wsh; logic [15:0] d2_hm;                 // the issue register's class, write slot and hazard mask in the forms the FPU's issue decision wants
  function automatic logic [15:0] hmask(input logic rn, input logic rm, input logic r0, input logic [3:0] fn, input logic [3:0] fm);
    for (int k = 0; k < 16; k++) hmask[k] = (rn & (fn == 4'(k))) | (rm & (fm == 4'(k))) | (r0 & (k == 0));
  endfunction
  wire i_isx_c = d2_cx | d2_cd | d2_cb | (d2_cp & pser);
  always_ff @(posedge clk) d2_ld <= d1_f & (~d2_v | (i_iss & ~i_isx_c)) & ~d2_ld & ~rstv[1];       // (D2 is refilled in the clock after an issue of a quick / pipelined operation; an exclusive operation keeps its operands for the clocks behind its start)
  assign d2_take = d2_ld;                                                    // (d2_ld was formed with D2 empty and only this load fills it)
  always_ff @(posedge clk) begin
    d2_old <= d2_v & ~(d2_take | i_iss);
    if (rstv[1]) d2_v <= 1'b0;
    else if (d2_take) begin
      d2_v <= 1'b1;
      begin
        d2_fop <= d1_fop; d2_fn <= d1_fn_u; d2_fm <= d1_fm_u; d2_fvn <= d1_fvn; d2_fvm <= d1_fvm; d2_d <= d1_d;
        d2_fc <= d1_fc; {d2_rn, d2_rm, d2_r0, d2_wn, d2_ru, d2_wu, d2_ws, d2_mac} <= d1_fl;
        d2_ri <= fp_ri(d1_isst, d1_dbl, d1_vec, d1_fl[0], d1_fn_u, d1_fm_u, d1_fvn);
        d2_cq <= (d1_fc == 3'd1); d2_cp <= (d1_fc == 3'd2); d2_cx <= (d1_fc == 3'd3) | ((d1_fc == 3'd5) & pser); d2_cb <= (d1_fc == 3'd5) & ~pser; d2_cd <= (d1_fc == 3'd4); d2_uf <= d1_fl[5] | d1_fl[4]; d2_wsh <= {d1_fl[3:1] == 3'd4, d1_fl[3:1] == 3'd3, d1_fl[3:1] == 3'd2, d1_fl[3:1] == 3'd1};
        d2_hm <= hmask(d1_fl[9] | d1_fl[6], d1_fl[8], d1_fl[7], d1_fn_u[3:0], d1_fm_u[3:0]);
        d2_fma <= d1_fma; d2_flt <= d1_flt;
        d2_ov <= d1_ov; d2_vx <= {d1_trv, d1_vec};
      end
    end else if (i_iss) d2_v <= 1'b0;
  end
  // the issue interface: D2 holds the micro-op until the FPU takes it
  assign i_cq = d2_cq; assign i_cp = d2_cp; assign i_cx = d2_cx; assign i_cd = d2_cd; assign i_cb = d2_cb; assign i_wn = d2_wn; assign i_wu = d2_wu; assign i_uf = d2_uf; assign i_wsh = d2_wsh; assign i_hm = d2_hm;
  assign i_ov = d2_ov; assign i_vx = d2_vx; assign i_fvn = d2_fvn; assign i_fvm = d2_fvm; assign i_fn = d2_fn; assign i_fm = d2_fm; assign i_ri = d2_ri;
  logic [1:0] blk; logic blk_z;                                              // clocks without issue after an FRCHG / FSCHG / FPSCR write (the bank select and the modes reach the FPU); blk_z: blk == 0, a register
  assign i_iss = d2_old & ~hz & blk_z;                                       // (d2_old implies d2_v)
  // ---------------------------------------------------------------- issue -> E (the issue bundle one clock later), the load data, the control register writes
  logic [31:0] ld_dd [0:1]; logic [4:0] ld_fd [0:1]; logic ld_vv [0:1];
  logic [2:0] qq;                                                              // clocks without activity (settling of the FPU's busy / T results)
  wire        pipe_empty = ~hd_v & ~hb_v & ~d1_v & ~d2_v & q_empty & ~ci_p;
  // all_q: pipe_empty and fpu_quiet of the clock before (registers), valid unless a command was pushed since (ci_p): commands arrive in program order, none can arrive between a store / read request and its execution
  always_ff @(posedge clk) begin pe_r <= pipe_empty; qt_r <= fpu_quiet; end
  wire all_q = pe_r & qt_r & ~ci_p & ~e_v;
  logic       busy_q;  always_ff @(posedge clk) busy_q <= fpu_busy;                      // (the FPU's busy is a wide OR: registered; qq >= 3 means it was clear for three clocks anyway)
  wire        fpu_quiet = ~e_v & ~busy_q & ~fpu_tpend & ~t_we & blk_z & qq[2];
  assign ctl_idle = qt_r & ~e_v & ~d2_v;
  logic ctl_arm;
  always_ff @(posedge clk) ctl_arm <= d1_v & d1_ctl & ctl_idle & ~ctl_arm & ~rstv[1];
  assign ctl_go   = ctl_arm & d1_v;
  // the control register writes reach the FPU one clock later (registers: the write enable and its data come straight from flops; the issue waits blk clocks)
  logic fpul_wr_i, fpscr_wr_i;
  always_ff @(posedge clk) begin fpul_wr <= ctl_go & ~d1_ir[5] & ~rstv[2]; fpscr_wr <= ctl_go & d1_ir[5] & ~rstv[2]; cw_data <= d1_d; end
  assign fpul_wr_i = ctl_go & ~d1_ir[5];  assign fpscr_wr_i = ctl_go & d1_ir[5];
  always_ff @(posedge clk) begin
    e_v <= i_iss & ~rstv[2];
    g_v <= i_iss & ~rstv[2]; g_v2 <= i_iss & ~rstv[2];
    g_fop <= d2_fop; g_fn <= d2_fn; g_fm <= d2_fm; g_fvn <= d2_fvn; g_fvm <= d2_fvm;
    g_cls <= d2_cb ? 2'd3 : (d2_fc == 3'd2) ? (pser ? 2'd0 : 2'd2) : (d2_fc == 3'd1) ? 2'd1 : 2'd0;
    g_kind <= d2_fma ? 2'd1 : d2_flt ? 2'd2 : 2'd0;
    g_fmaop <= (d2_fop == F_ADD || (fp2_pkg::FP_SHARE && d2_fop == F_FTRC)) ? 2'd0 : (d2_fop == F_SUB) ? 2'd1 : (d2_fop == F_MUL) ? 2'd2 : 2'd3;
    g_ftrc <= (d2_fop == F_FTRC);
    g_x <= i_iss & ~((d2_fc == 3'd1) | ((d2_fc == 3'd2) & ~pser)); g_xc <= 1'b0; g_xm <= 1'b0;
    g_sf <= (d2_fc == 3'd2) & ~pser & d2_fma;
    g_sm <= (d2_fc == 3'd2) & ~pser & d2_flt;
    g_ov <= d2_ov;
    ld_vv[0] <= i_iss & (d2_fop == F_LD) & ~rstv[2]; ld_fd[0] <= d2_fn; ld_dd[0] <= d2_d;
    ld_vv[1] <= ld_vv[0]; ld_fd[1] <= ld_fd[0]; ld_dd[1] <= ld_dd[0];
    blk_z <= ~rstv[2] & ~((i_iss & d2_chg) | fpscr_wr_i) & (blk[1] == 1'b0);
    if (rstv[3]) begin blk <= 2'd0; qq <= 3'd0; end
    else begin
      if (blk != 2'd0) blk <= blk - 2'd1;
      if (i_iss & d2_chg) blk <= 2'd3;
      if (fpscr_wr_i) blk <= 2'd3;
      if (e_v | busy_q | fpu_tpend | t_we | d2_v | ctl_go | fpscr_wr | fpul_wr) qq <= 3'd0;
      else if (qq != 3'd7) qq <= qq + 3'd1;
    end
  end
  assign ld_v = ld_vv[1]; assign ld_fn = ld_fd[1]; assign ld_data = ld_dd[1];
  // ---------------------------------------------------------------- T of FCMP
  always_ff @(posedge clk) begin if (t_we) cmp_t <= t_val; end
  // ---------------------------------------------------------------- the data of the FMOV stores: an F_ST in the command stream reads FRm when it issues (E: st_data); the value goes into the data FIFO, which the wrapper
  // pops in the order of the stores (the write buffer entry of the same STFP waits for it).  At most the write buffer's entries + the wrapper's two stages are outstanding: eight entries cannot overflow.
  (* ramstyle = "logic" *) logic [31:0] sd_m [0:7]; logic [2:0] sd_w, sd_r; logic [3:0] sd_n; logic iss_st_q, sd_ld;
  logic sw_ack_q; always_ff @(posedge clk) sw_ack_q <= sw_ack & ~rstv[3];                  // (the wrapper's acknowledge is a combinational decision: one register before it reaches the state machine; the wrapper cannot present the next store before sw_have is clear again)
  always_ff @(posedge clk) begin
    iss_st_q <= i_iss & (d2_fop == F_ST) & ~rstv[3];
    if (iss_st_q) begin sd_m[sd_w] <= st_data; sd_w <= sd_w + 3'd1; end
    sd_ld <= ~sw_have & ~sd_ld & ~sw_ack_q & (sd_n != 4'd0) & ~rstv[3];                          // (two-phase: the decision is a register, the load of the output register a clock later)
    if (rstv[3]) begin sd_w <= 3'd0; sd_r <= 3'd0; sd_n <= 4'd0; sw_have <= 1'b0; end
    else begin
      sd_n <= sd_n + {3'b0, iss_st_q} - {3'b0, sd_ld};
      if (sd_ld) begin sw_data <= sd_m[sd_r]; sd_r <= sd_r + 3'd1; sw_have <= 1'b1; end
      else if (sw_ack_q) sw_have <= 1'b0;
    end
  end
  // FCMP without exceptions possible: the operation is pushed behind the commands in front of it at once (the FIFO keeps the order, the scoreboard the operands) and answered when it has written T
  logic fx_v1, fx_cw; wire fx_fast = fx_v & (fx_ir[15:12] == 4'hF) & (fx_ir[3:1] == 3'b010) & ~ser_needed;      // (fx_ir is a register of the wrapper that changes with fx_v)
  always_ff @(posedge clk) fx_v1 <= fx_v & ~rstv[3];
  wire fcw_go = fx_fast & ~fx_have & ~fx_exec & ~fx_cw & ~fx_arm & ~ci_p & ~rstv[3];
  // STS FPUL,Rn only needs FPUL to be stable (nothing in front of it that writes it): it does not wait for the FPU to be quiet
  logic fb_q; always_ff @(posedge clk) fb_q <= fpul_busy;
  wire fpul_ok = pe_r & ~fpul_busy & ~fb_q & ~ci_p & ~e_v & ~fx_isf_q & ~fx_ir_q[5];
  always_ff @(posedge clk) fx_arm <= fx_v & fx_v1 & (all_q | fpul_ok) & ~fx_have & ~fx_exec & ~fx_arm & ~fx_fast & ~fx_cw & ~rstv[3];
  wire fx_go = fx_arm & pe_r & ~ci_p;
  assign ipush_pre = (fx_go & fx_isf_q) | fcw_go;
  always_ff @(posedge clk) begin
    fx_have <= 1'b0; fx_havew <= 1'b0; exc_ack_r <= 1'b0;
    if (rstv[3]) fx_exec <= 1'b0;
    if (ipush_pre & ~fcw_go) fx_exec <= 1'b1;
    if (rstv[3]) fx_cw <= 1'b0; else begin if (fcw_go) fx_cw <= 1'b1; if (fx_cw & t_we) begin fx_cw <= 1'b0; fx_have <= 1'b1; fx_havew <= 1'b1; end end
    fx_ex2 <= fx_exec & ~fx_have & ~rstv[3];                                          // (two clocks after the push: the compare of the registered flags below sees the pipeline with the operation in it)
    if (fx_ex2 & pe_r & qt_r & ~d2_v) begin
      fx_exec <= 1'b0; fx_ex2 <= 1'b0; fx_have <= 1'b1; fx_havew <= 1'b1; exc_ack_r <= fexc_v;
    end
    if (fx_go & ~fx_isf_q) begin
      fx_have <= 1'b1; fx_havew <= 1'b1;
    end
    // fx_data is only read in the clock of fx_have: it takes its value every clock, the select is the register fx_arm (a pulse that never coincides with fx_ex2: the exception result case is the default)
    fx_data <= fx_arm ? (fx_ir_q[5] ? fpscr_o : fpul_o) : fx_cw ? {31'd0, ~t_val} : {30'd0, fexc_v, ~cmp_t};
  end
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rstv[0] && ci_p && q_n >= 5'd16 && !q_pop) $error("fp2_cop: command FIFO overflow");
`endif
`ifdef BU2_FPCDBG
  integer dcy = 0; always @(posedge clk) begin dcy <= dcy + 1;
    if (cw_v) $display("COP %0d cw_v rdy_r=%b rstv0=%b", dcy, rdy_r, rstv[0]);
    if (ci_p) $display("COP %0d push ir=%04x q_n=%0d", dcy, ipush_r ? fx_ir_q : ci_ir, q_n);
    if (q_pop) $display("COP %0d pop ir=%04x", dcy, q_ir[q_r]);
    if (hd_mv) $display("COP %0d hd->hb ir=%04x fop=%0d ok=%b", dcy, hd_ir, hdd_fop, hdd_ok);
    if (hb_take) $display("COP %0d hb->d1 fop=%0d ok=%b", dcy, hb_fop, hb_ok);
    if (d2_take) $display("COP %0d d1->d2 fop=%0d", dcy, d1_fop);
    if (i_iss) $display("COP %0d ISS fop=%0d fn=%0d fm=%0d", dcy, d2_fop, d2_fn, d2_fm);
    if (iss_st_q) $display("COP %0d sd push data=%08x", dcy, st_data);
    if (sd_ld) $display("COP %0d sd load n=%0d", dcy, sd_n);
    if (fx_v & ~fx_arm) $display("COP %0d fx_v ir=%04x all_q=%b", dcy, fx_ir, all_q);
    if (fx_arm) $display("COP %0d fx_arm", dcy);
    if (fx_have) $display("COP %0d fx_have data=%08x", dcy, fx_data);
  end
`endif
endmodule
