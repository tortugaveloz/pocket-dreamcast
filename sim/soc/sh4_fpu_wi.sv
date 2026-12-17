// What-if FPU (macro WI_FPU, simulation only, docs/fps15.md 'FPU'): the interface of sh4_fpu, a table-driven timing model.
//
// Every FP micro-op is computed at its issue cycle (cycle 0) from the register values by host arithmetic (DPI, sim/soc/fpwi.cpp: not bit-exact with the
// units, flags ignored) and its results land in the FPR file after the latency of its class (an in-flight table, one entry per result register).
// A younger micro-op issues when the registers it reads or writes have no landing ahead (a reader may issue the cycle the result lands with +wi_fwd=1,
// the value is then taken from the write data).  Optionally the current FPU's restrictions are reproduced to calibrate the model against the RTL
// (exclusive FIPR / FTRV / FSCA, a divide / square root that waits for an idle FPU, FPUL transfers that drain, PR = 1 arithmetic exclusive,
// one write port).  Loads keep the core's timing (the data lands the clock after ld_v).
//
// Parameters are plusargs (defaults = the current FPU): the issue-to-dependent-issue distances in clocks
//   +wi_q=3 (FMOV FNEG FABS FLDI FLDS FSTS)  +wi_fma=9 (FADD FSUB FMUL FMAC FLOAT FTRC)  +wi_cmp=2 (FCMP -> T)  +wi_ipr=23 +wi_trv=23 (first row; rows 1 clock apart: +wi_trvg=1)
//   +wi_div=16 +wi_sqrt=15 +wi_srra=31 +wi_misc=12 (FSCA, FCNVSD, FCNVDS)  +wi_divocc=<div latency>  (the divider takes a new operation after this many clocks)
//   +wi_ipr_occ=<ipr> / +wi_trv_occ=<trv + 3>  (the dot unit takes the next FIPR / FTRV after this many clocks)
//   +wi_xipr=1 +wi_xtrv=1 (exclusive)  +wi_xdiv=1 (a divide waits for idle FPU, then runs in the background)  +wi_xfpul=1  +wi_xpr=1  +wi_ovpass=1 (loads / FLDI pass FIPR / FTRV)
//   +wi_fwd=0  +wi_wp1=1 (one write port: the calendar)  +wi_ldq=0 (quick results need no calendar slot)
module sh4_fpu_wi #(
  parameter bit FIPR_SER = 1'b0,
  parameter bit IDEAL = 1'b0         // every latency 2, nothing exclusive, no write port limit: the checker's instance (WI_CHECK)
) (
  input  logic        clk,
  input  logic        rst,
  input  logic        flush,
  input  logic        go,
  input  logic [4:0]  g_fop,
  input  logic [4:0]  g_fn,
  input  logic [4:0]  g_fm,
  input  logic [1:0]  g_fvn,
  input  logic [1:0]  g_fvm,
  input  logic [31:0] g_pc,
  input  logic        kill,
  input  logic [1:0]  g_cls, g_kind, g_fmaop,
  input  logic        g_ftrc,
  input  logic        g_x, g_sf, g_sm,
  input  logic        g_ov,
  output logic        pser_o,
  input  logic        kill_rp,
  input  logic [2:0]  i_cls,
  input  logic        i_ov,
  input  logic [1:0]  i_vx,
  input  logic [1:0]  i_fvn, i_fvm,
  input  logic        i_rn, i_rm, i_r0, i_wn, i_ru, i_wu,
  input  logic [2:0]  i_ws,
  input  logic [4:0]  i_fn, i_fm,
  input  logic [4:0]  i_fop,
  input  logic        i_v,                // the issue register holds an instruction (statistics only)
  input  logic        i_iss,
  output logic        hz,
  output logic [3:0]  dbg_hz,
  input  logic [19:0] i_ri,
  output logic [31:0] st_data,
  input  logic        ld_v,
  input  logic [4:0]  ld_fn,
  input  logic [31:0] ld_data,
  input  logic        fpul_wr,
  input  logic        fpscr_wr,
  input  logic [31:0] cw_data,
  output logic [31:0] fpul_o,
  output logic [31:0] fpscr_o,
  output logic        busy,
  output logic        tpend,
  output logic        t_we,
  output logic        t_val,
  output logic        ser_needed,
  output logic        exc_v,
  output logic [31:0] exc_pc,
  input  logic        exc_ack,
  output logic [10:0] dbg_f,
  output logic [87:0] dbg_xf
);
  import sh4_pkg::*;
  import "DPI-C" function int unsigned wi_f(input int unsigned op, input int unsigned a, input int unsigned b, input int unsigned c, input int unsigned rm);
  import "DPI-C" function int unsigned wi_dot(input int unsigned a0, input int unsigned a1, input int unsigned a2, input int unsigned a3,
                                              input int unsigned b0, input int unsigned b1, input int unsigned b2, input int unsigned b3, input int unsigned rm);
  import "DPI-C" function int unsigned wi_sca(input int unsigned ang, input int unsigned sel);
  import "DPI-C" function longint unsigned wi_dop(input int unsigned op, input longint unsigned a, input longint unsigned b, input int unsigned rm);
  import "DPI-C" function int unsigned wi_dtrc(input longint unsigned b, input int unsigned rm);
  import "DPI-C" function longint unsigned wi_dfloat(input int unsigned fpul, input int unsigned rm);
  import "DPI-C" function int unsigned wi_cnvds(input longint unsigned b, input int unsigned rm);
  import "DPI-C" function longint unsigned wi_cnvsd(input int unsigned a);
  import "DPI-C" function int unsigned wi_dcmp(input int unsigned gt, input longint unsigned a, input longint unsigned b);
  import "DPI-C" function int unsigned wi_cmp(input int unsigned gt, input int unsigned a, input int unsigned b);

  // ---------------------------------------------------------------- parameters (plusargs)
  int p_ovall, p_stk, p_mul, p_add, p_flt, p_ld, p_q, p_fma, p_cmp, p_ipr, p_trv, p_trvg, p_div, p_sqrt, p_srra, p_misc, p_divocc, p_ipr_occ, p_trv_occ;
  int p_xipr, p_xtrv, p_xdiv, p_xfpul, p_xpr, p_ovpass, p_fwd, p_wp1, p_ldq, p_xmisc;
  int p_fwdm;                                        // forwarding mask: 1 quick results, 2 pipelined (FMA unit) results, 4 long results (FIPR FTRV FDIV FSCA ...), 8 FP loads; +wi_fwd=1 means all (15)
  initial begin
    if (!$value$plusargs("wi_q=%d", p_q)) p_q = 3;
    if (!$value$plusargs("wi_fma=%d", p_fma)) p_fma = 9;
    if (!$value$plusargs("wi_flt=%d", p_flt)) p_flt = p_fma;
    if (!$value$plusargs("wi_ovall=%d", p_ovall)) p_ovall = 0;                   // 1: quick operations and FP stores also pass a FIPR / FTRV in flight (registers that do not conflict, a sequencer read port of their own)
    if (!$value$plusargs("wi_stk=%d", p_stk)) p_stk = 0;                         // 1: an FP store reads its data in E (one clock after the issue), not at the issue
    if (!$value$plusargs("wi_mul=%d", p_mul)) p_mul = p_fma;
    if (!$value$plusargs("wi_add=%d", p_add)) p_add = p_fma;
    if (!$value$plusargs("wi_cmp=%d", p_cmp)) p_cmp = 2;
    if (!$value$plusargs("wi_ipr=%d", p_ipr)) p_ipr = 22;
    if (!$value$plusargs("wi_trv=%d", p_trv)) p_trv = 22;
    if (!$value$plusargs("wi_trvg=%d", p_trvg)) p_trvg = 1;
    if (!$value$plusargs("wi_div=%d", p_div)) p_div = 20;
    if (!$value$plusargs("wi_sqrt=%d", p_sqrt)) p_sqrt = 33;
    if (!$value$plusargs("wi_srra=%d", p_srra)) p_srra = 52;
    if (!$value$plusargs("wi_misc=%d", p_misc)) p_misc = 12;
    if (!$value$plusargs("wi_divocc=%d", p_divocc)) p_divocc = p_div;
    if (!$value$plusargs("wi_ipr_occ=%d", p_ipr_occ)) p_ipr_occ = p_ipr;
    if (!$value$plusargs("wi_trv_occ=%d", p_trv_occ)) p_trv_occ = p_trv + 3;
    if (!$value$plusargs("wi_xipr=%d", p_xipr)) p_xipr = 1;
    if (!$value$plusargs("wi_xtrv=%d", p_xtrv)) p_xtrv = 1;
    if (!$value$plusargs("wi_xdiv=%d", p_xdiv)) p_xdiv = 1;
    if (!$value$plusargs("wi_xfpul=%d", p_xfpul)) p_xfpul = 1;
    if (!$value$plusargs("wi_xpr=%d", p_xpr)) p_xpr = 1;
    if (!$value$plusargs("wi_xmisc=%d", p_xmisc)) p_xmisc = 1;
    if (!$value$plusargs("wi_ovpass=%d", p_ovpass)) p_ovpass = 1;
    if (!$value$plusargs("wi_fwd=%d", p_fwd)) p_fwd = 0;
    p_fwdm = (p_fwd == 1) ? 15 : p_fwd;
    if ($value$plusargs("wi_fwdm=%d", p_fwdm)) p_fwd = 2;
    if (!$value$plusargs("wi_wp1=%d", p_wp1)) p_wp1 = 1;
    if (!$value$plusargs("wi_ldq=%d", p_ldq)) p_ldq = 0;
    if (IDEAL) begin
      p_q = 2; p_fma = 2; p_flt = 2; p_mul = 2; p_add = 2; p_cmp = 2; p_ipr = 2; p_trv = 2; p_trvg = 1; p_div = 2; p_sqrt = 2; p_srra = 2; p_misc = 2; p_divocc = 1; p_ipr_occ = 1; p_trv_occ = 1;
      p_xipr = 0; p_xtrv = 0; p_xdiv = 0; p_xfpul = 0; p_xpr = 0; p_xmisc = 0; p_wp1 = 0; p_fwd = 1; p_fwdm = 15; p_stk = 1; p_ovall = 0;
    end
  end

  // ---------------------------------------------------------------- architectural state
  logic fr, sz, pr, dn; logic [4:0] enable, flagr; logic [5:0] cause; logic [1:0] rm;
  logic [31:0] fpul;
  assign fpscr_o = {10'd0, fr, sz, pr, dn, cause, enable, flagr, rm};
  assign fpul_o  = fpul;
  assign ser_needed = 1'b0;
  assign pser_o = 1'b0;
  assign exc_v = 1'b0;  assign exc_pc = 32'd0;
  assign dbg_f = 11'd0; assign dbg_xf = 88'd0;
  function automatic logic [4:0] phys(input logic [4:0] f, input logic frb);  phys = {f[4] ^ frb, f[3:0]};  endfunction

  localparam int N = 40;                           // in-flight results
  logic [32*32-1:0] fpr_p;
  // in-flight table
  logic [N-1:0] e_v; logic [N*6-1:0] e_cnt_p; logic [N*3-1:0] e_age_p; logic [N*2-1:0] e_kind_p; logic [N*5-1:0] e_idx_p; logic [N*2-1:0] e_fc_p; logic [N*32-1:0] e_d_p;   // kind 0 FPR, 1 FPUL, 2 T
  logic [N-1:0] e_land, e_cancel;
  logic [5:0] e_cnt [N]; logic [2:0] e_age [N]; logic [1:0] e_kind [N]; logic [4:0] e_idx [N]; logic [1:0] e_fc [N]; logic [31:0] e_d [N]; logic [31:0] fpr [32];
  always_comb begin
    for (int k = 0; k < N; k++) begin e_cnt[k] = e_cnt_p[k*6 +: 6]; e_age[k] = e_age_p[k*3 +: 3]; e_kind[k] = e_kind_p[k*2 +: 2]; e_idx[k] = e_idx_p[k*5 +: 5]; e_fc[k] = e_fc_p[k*2 +: 2]; e_d[k] = e_d_p[k*32 +: 32]; end
    for (int r = 0; r < 32; r++) fpr[r] = fpr_p[r*32 +: 32];
  end
  logic        go_r, kill_r; logic [4:0] c_fop;
  always_ff @(posedge clk) begin go_r <= go & ~rst; kill_r <= kill; if (go) c_fop <= g_fop; end
  always_comb for (int k = 0; k < N; k++) begin
    e_cancel[k] = e_v[k] & (((e_age[k] == 3'd1) & (kill | ~go)) | ((e_age[k] == 3'd2) & kill) | ((e_age[k] == 3'd3) & kill_rp));
    e_land[k]   = e_v[k] & (e_cnt[k] == 6'd0) & ~e_cancel[k];
  end
  // loads: data lands the clock after ld_v
  logic        ldw_v; logic [4:0] ldw_i; logic [31:0] ldw_d;
  logic [31:0] pend_ld;                            // FP loads in flight
  logic        s1v, s2v, s3v; logic [4:0] s1i, s2i, s3i;
  // landing per register
  logic [31:0] lw_v, lw_f; logic [31:0] lw_d [32];
  logic        fpul_land; logic [31:0] fpul_ld;  logic t_land, t_ld;
  always_comb begin
    lw_v = 32'd0; lw_f = 32'd0; for (int r = 0; r < 32; r++) lw_d[r] = 32'd0;
    fpul_land = 1'b0; fpul_ld = 32'd0; t_land = 1'b0; t_ld = 1'b0;
    for (int k = 0; k < N; k++) if (e_land[k]) begin
      if (e_kind[k] == 2'd0) begin lw_v[e_idx[k]] = 1'b1; lw_d[e_idx[k]] = e_d[k]; lw_f[e_idx[k]] = (p_fwdm >> e_fc[k]) & 1; end
      else if (e_kind[k] == 2'd1) begin fpul_land = 1'b1; fpul_ld = e_d[k]; end
      else begin t_land = 1'b1; t_ld = e_d[k][0]; end
    end
    if (ldw_v) begin lw_v[ldw_i] = 1'b1; lw_d[ldw_i] = ldw_d; lw_f[ldw_i] = (p_fwdm >> 3) & 1; end
  end
  logic [31:0] cur [32];                           // register values seen by a reader in this cycle (a landing write forwarded)
  always_comb for (int r = 0; r < 32; r++) cur[r] = lw_f[r] ? lw_d[r] : fpr[r];
  assign t_we = t_land; assign t_val = t_ld;
  logic [31:0] fpul_c;                              // FPUL as a reader of this cycle sees it (a landing write forwarded)
  assign fpul_c = (fpul_land & (p_fwdm != 0)) ? fpul_ld : fpul;

  // ---------------------------------------------------------------- pending registers
  logic [31:0] pm, pms;                            // FPRs with a write ahead (not landing this cycle when forwarding); pms: the same for an FP store's data (read in E: a write landing next cycle does not count)
  logic [63:0] ld_age;                             // clocks since the pending load of each register issued (saturating at 3)
  logic        pu; logic pu_l, s1ul, s2ul, s3ul;   // FPUL with a write ahead (pu_l: an LDS Rm,FPUL that is an FP-class micro-op: its write lands at the commit, fpul_wr)
  logic [5:0]  tpn;                                // T writes ahead
  always_comb begin
    pm = pend_ld; pu = pu_l; tpn = 6'd0;
    pms = pend_ld; for (int r = 0; r < 32; r++) if (pend_ld[r] && ld_age[2*r +: 2] >= 2'd1) pms[r] = 1'b0;
    if (((p_fwdm >> 3) & 1) && ldw_v) pm[ldw_i] = 1'b0;                  // (forwarding: a reader may issue in the cycle the load data lands: cur[] has it)
    for (int k = 0; k < N; k++) if (e_v[k] & ~(((p_fwdm >> e_fc[k]) & 1) & (e_cnt[k] == 6'd0))) begin
      if (e_kind[k] == 2'd0) pm[e_idx[k]] = 1'b1;
      else if (e_kind[k] == 2'd1) pu = 1'b1;
    end
    for (int k = 0; k < N; k++) if (e_v[k] & (e_cnt[k] > 6'd1) & (e_kind[k] == 2'd0)) pms[e_idx[k]] = 1'b1;
    for (int k = 0; k < N; k++) if (e_v[k] & e_kind[k] == 2'd2 & e_cnt[k] != 6'd0) tpn = tpn + 6'd1;
  end
  assign tpend = (tpn != 6'd0);
  logic any_inf; always_comb begin any_inf = 1'b0; for (int k = 0; k < N; k++) any_inf |= e_v[k]; end
  logic idle_all; assign idle_all = ~any_inf & ~(|pend_ld) & ~ldw_v;

  // ---------------------------------------------------------------- the issue stage
  logic [4:0] i_phn, i_phm, i_ph0;
  assign i_phn = phys(i_fn, fr);  assign i_phm = phys(i_fm, fr);  assign i_ph0 = phys(5'd0, fr);
  logic [31:0] vmask;                              // the registers a FIPR / FTRV reads (and FTRV writes)
  logic [31:0] fvn_m, fvm_m, xf_m;
  always_comb begin
    fvn_m = 32'hF << {fr, i_fvn, 2'b00};
    fvm_m = 32'hF << {fr, i_fvm, 2'b00};
    xf_m  = 32'hFFFF << (fr ? 5'd0 : 5'd16);
  end
  wire i_vec = (i_cls != 3'd0) & ((i_fop == F_IPR) | (i_fop == F_TRV));
  wire i_isipr = (i_fop == F_IPR), i_istrv = (i_fop == F_TRV);
  wire i_dbl = pr & (i_fop == F_ADD || i_fop == F_SUB || i_fop == F_MUL || i_fop == F_DIV || i_fop == F_SQRT || i_fop == F_FTRC || i_fop == F_CNVDS || i_fop == F_FLOAT || i_fop == F_CMPEQ || i_fop == F_CMPGT || i_fop == F_SRRA);

  // class of the micro-op
  logic i_fp, i_excl, i_drain, i_div;
  always_comb begin
    i_fp = (i_cls != 3'd0);
    i_excl = 1'b0; i_drain = 1'b0; i_div = 1'b0;
    case (i_fop)
      F_IPR: i_excl = (p_xipr != 0);
      F_TRV: i_excl = (p_xtrv != 0);
      F_DIV, F_SQRT: begin i_div = 1'b1; i_excl = (p_xdiv != 0) ? 1'b0 : 1'b0; i_drain = (p_xdiv != 0); end
      F_SRRA, F_SCA, F_CNVSD, F_CNVDS: i_excl = (p_xmisc != 0);
      F_ADD, F_SUB, F_MUL, F_MAC, F_FLOAT, F_FTRC, F_CMPEQ, F_CMPGT: i_excl = pr & (p_xpr != 0);
      F_NONE: begin
        if (i_cls == 3'd3) i_drain = 1'b1;                               // FPSCR transfer
        if (i_cls == 3'd4) i_drain = ((i_ru | i_wu) ? (p_xfpul != 0) : 1'b1);
      end
      default: ;
    endcase
    if (i_fop != F_NONE && i_cls == 3'd3 && !i_excl && i_fop != F_IPR && i_fop != F_TRV) i_excl = 1'b1;
    if (i_fop == F_DIV || i_fop == F_SQRT) begin i_excl = pr & (p_xpr != 0); end
  end
  // latency (issue-to-dependent-issue) of the first result and the number of results
  int  l_first, l_n, l_gap;
  always_comb begin
    l_first = p_fma; l_n = 1; l_gap = 1;
    case (i_fop)
      F_MOV, F_NEG, F_ABS, F_LDI0, F_LDI1, F_STS, F_LDS: l_first = p_q;
      F_ADD, F_SUB: l_first = p_add;
      F_MUL: l_first = p_mul;
      F_MAC: l_first = p_fma;
      F_FLOAT, F_FTRC: l_first = p_flt;
      F_CMPEQ, F_CMPGT: l_first = p_cmp;
      F_IPR: l_first = p_ipr;
      F_TRV: begin l_first = p_trv; l_n = 4; l_gap = p_trvg; end
      F_DIV: l_first = p_div;
      F_SQRT: l_first = p_sqrt;
      F_SRRA: l_first = p_srra;
      F_SCA: begin l_first = p_misc; l_n = 2; end
      F_CNVSD: begin l_first = p_misc; l_n = 2; end
      F_CNVDS: l_first = p_misc;
      default: l_first = p_q;
    endcase
    if (i_dbl && i_fop != F_FTRC && i_fop != F_CMPEQ && i_fop != F_CMPGT && i_fop != F_SRRA) l_n = 2;
  end

  // exclusive in flight
  logic        xb; logic [6:0] xb_cnt;
  logic        xv; logic xv_trv; logic [1:0] xv_gn, xv_gm; logic [4:0] xv_age;
  logic        ov_pass;
  wire [4:0] ov_src = (i_fop == F_NEG || i_fop == F_ABS) ? i_phn : i_phm;
  wire ov_quick = (p_ovall != 0) & xv & (xv_age <= 5'd18) & (i_cls == 3'd1) & ((i_fop == F_MOV) | (i_fop == F_NEG) | (i_fop == F_ABS) | (i_fop == F_ST) | (i_fop == F_LD) | (i_fop == F_LDI0) | (i_fop == F_LDI1)) &
                  ~(i_wn & ((i_phn[4] ^ fr) | (i_phn[3:2] == xv_gn) | (~xv_trv & (i_phn[3:2] == xv_gm)))) &
                  ~((i_rm | i_rn) & ~(ov_src[4] ^ fr) & (ov_src[3:2] == xv_gn));
  assign ov_pass = ov_quick | ((p_ovpass != 0) & i_ov & xv & (xv_age <= 5'd8) &
                   ~((i_phn[4] ^ fr) | (i_phn[3:2] == xv_gn) | (~xv_trv & (i_phn[3:2] == xv_gm))));
  logic [6:0] div_busy, dot_busy;                   // clocks until the divider / the dot unit take a new operation
  logic [47:0] cal;                                 // write port calendar: cal[k] = used k clocks from now
  logic        bg_iss_q;

  logic hz_r, hz_u, hz_c, hz_v, hz_s;
  logic [31:0] vm_need;
  logic [5:0] wl [4];                               // landing slots (clocks from issue) of the op's results
  always_comb begin
    vm_need = 32'd0;
    if (i_isipr) vm_need = fvn_m | fvm_m;
    if (i_istrv) vm_need = fvn_m | xf_m;
    hz_r = ((i_rn | i_wn) & pm[i_phn]) | (i_rm & ((p_stk != 0 && i_fop == F_ST) ? pms[i_phm] : pm[i_phm])) | (i_r0 & pm[i_ph0]);
    if (i_vec) hz_r = |(vm_need & pm);
    hz_u = (i_ru | i_wu) & pu;
    // loads in flight: the same checks through pm (pend_ld is in pm)
    hz_s = 1'b0;
    if (i_fop == F_DIV || i_fop == F_SQRT || i_fop == F_SRRA) hz_s = (div_busy != 7'd0);
    if (i_isipr) hz_s = (dot_busy != 7'd0);
    if (i_istrv) hz_s = (dot_busy != 7'd0);
    // write port: the slots this op's results would land in
    hz_c = 1'b0;
    if (p_wp1 != 0 && i_fp && (i_wn || i_wu) && i_fop != F_LD) begin
      for (int r = 0; r < 4; r++) if (r < l_n && !(i_fop inside {F_MOV, F_NEG, F_ABS, F_LDI0, F_LDI1, F_STS, F_LDS} && p_ldq != 0))
        hz_c |= cal[(l_first - 1) + r * l_gap];
    end
    if (p_wp1 != 0 && i_fop == F_LD) hz_c = cal[3];
  end
  logic needidle;
  assign needidle = i_drain | i_excl;
  assign hz = i_fp & ( (xb & ~ov_pass) | bg_iss_q | (needidle & ~idle_all) | hz_r | hz_u | hz_c | hz_s );
  assign dbg_hz = {hz_c & i_fp, (hz_r | hz_u) & i_fp, needidle & ~idle_all & i_fp, xb & i_fp};
  logic i_fire; assign i_fire = i_iss & ~kill & i_fp;

  // ---------------------------------------------------------------- reads at issue
  function automatic logic [31:0] rdp(input logic [4:0] idx5);   // idx5: an FR number as in i_ri (bank bit 4 = the other bank), made physical
    rdp = cur[phys(idx5, fr)];
  endfunction
  logic [31:0] q0, q1, q2, q3;
  always_comb begin
    q0 = rdp(i_ri[4:0]); q1 = rdp(i_ri[9:5]); q2 = rdp(i_ri[14:10]); q3 = rdp(i_ri[19:15]);
  end
  logic [31:0] st_q; logic [4:0] st_ix;
  always_ff @(posedge clk) begin st_q <= q0; st_ix <= i_phm; end
  assign st_data = (p_stk != 0) ? (lw_v[st_ix] ? lw_d[st_ix] : fpr[st_ix]) : st_q;     // (p_stk: read in E, a result landing in this cycle forwarded)

  // the computation (clocked: once per issue)
  logic [2:0] al_age; logic [1:0] al_fc; logic [N-1:0] al_used; logic sca_s1, sca_s2; logic [4:0] sca_i, sca_i2; int sca_w, sca_w2;
  logic [4:0] sh_fop [32]; logic [31:0] sh_q0 [32], sh_q1 [32], sh_q2 [32], sh_q3 [32]; logic [31:0] sh_pc [32]; logic [4:0] sh_fop_u; logic [31:0] sh_q1_u, sh_q0_u;
  logic [4:0] i_fn_q;
  always_ff @(posedge clk) begin
    if (rst) begin
      fr <= 1'b0; sz <= 1'b0; pr <= 1'b0; dn <= 1'b1; cause <= 6'd0; enable <= 5'd0; flagr <= 5'd0; rm <= 2'b01; fpul <= 32'd0;
      e_v <= '0; e_cnt_p <= '0; e_age_p <= '0;
      pend_ld <= 32'd0; ld_age <= 64'd0; s1v <= 1'b0; s2v <= 1'b0; s3v <= 1'b0; ldw_v <= 1'b0;
      sca_s1 <= 1'b0; sca_s2 <= 1'b0; pu_l <= 1'b0; s1ul <= 1'b0; s2ul <= 1'b0; s3ul <= 1'b0; xb <= 1'b0; xb_cnt <= 7'd0; xv <= 1'b0; xv_age <= 5'd0; div_busy <= 7'd0; dot_busy <= 7'd0; cal <= 48'd0; bg_iss_q <= 1'b0;
      fpr_p <= '0;
    end else begin
      // ---- aging, landing
      for (int k = 0; k < N; k++) if (e_v[k]) begin
        if (e_cnt[k] != 6'd0) e_cnt_p[k*6 +: 6] <= e_cnt[k] - 6'd1;
        if (e_age[k] != 3'd4) e_age_p[k*3 +: 3] <= e_age[k] + 3'd1;
        if (e_land[k] | e_cancel[k]) e_v[k] <= 1'b0;
      end
      for (int r = 0; r < 32; r++) if (lw_v[r]) fpr_p[r*32 +: 32] <= lw_d[r];
      // an LDS Rm,FPUL issued as an FP-class micro-op (quick class, writes FPUL at its commit): FPUL is pending until fpul_wr (the real FPU's pend_u)
      s1ul <= i_fire & (i_fop == F_NONE) & (i_cls == 3'd1) & i_wu; s2ul <= s1ul; s3ul <= s2ul;
      pu_l <= (pu_l | (i_fire & (i_fop == F_NONE) & (i_cls == 3'd1) & i_wu)) & ~(fpul_wr | (s1ul & (kill | ~go)) | (s2ul & kill) | (s3ul & kill_rp));
      if (fpul_wr) fpul <= cw_data;
      else if (fpul_land) fpul <= fpul_ld;
      ldw_v <= ld_v; ldw_i <= phys(ld_fn, fr); ldw_d <= ld_data;
      // ---- loads in flight: set at issue, cleared by the data, by a flush of the issue's first three clocks
      s1v <= 1'b0;
      if (ldw_v) pend_ld[ldw_i] <= 1'b0;
      s2v <= s1v; s2i <= s1i; s3v <= s2v; s3i <= s2i;
      if (s1v & (kill | ~go)) pend_ld[s1i] <= 1'b0;
      if (s2v & kill) pend_ld[s2i] <= 1'b0;
      if (s3v & kill_rp) pend_ld[s3i] <= 1'b0;
      for (int r = 0; r < 32; r++) if (pend_ld[r] && ld_age[2*r +: 2] != 2'd3) ld_age[2*r +: 2] <= ld_age[2*r +: 2] + 2'd1;
      if (i_fire && i_fop == F_LD && i_wn) begin pend_ld[i_phn] <= 1'b1; s1v <= 1'b1; s1i <= i_phn; ld_age[2*i_phn +: 2] <= 2'd0; end
      // ---- calendar, unit occupancy, exclusive
      cal <= {1'b0, cal[47:1]};
      if (div_busy != 7'd0) div_busy <= div_busy - 7'd1;
      if (dot_busy != 7'd0) dot_busy <= dot_busy - 7'd1;
      bg_iss_q <= i_fire & i_div & ~i_excl & (p_xdiv != 0);
      if (xb_cnt != 7'd0) xb_cnt <= xb_cnt - 7'd1;
      if (xb && xb_cnt == 7'd0) xb <= 1'b0;
      if (xv_age != 5'd31) xv_age <= xv_age + 5'd1;
      if (xv && xb_cnt == 7'd0) xv <= 1'b0;
      // ---- FRCHG / FSCHG: after E
      if (go_r & ~kill_r) begin
        if (c_fop == F_RCHG) fr <= ~fr;
        if (c_fop == F_SCHG) sz <= ~sz;
      end
      if (fpscr_wr) begin
        fr <= cw_data[21]; sz <= cw_data[20]; pr <= cw_data[19]; dn <= cw_data[18]; cause <= cw_data[17:12];
        enable <= cw_data[11:7]; flagr <= cw_data[6:2]; rm <= cw_data[1:0];
      end
      // ---- FSCA staged: s1 = in E, s2 = the start (FPUL read), results allocated with their landing unchanged
      sca_s1 <= 1'b0; sca_s2 <= sca_s1 & ~(kill | ~go); sca_i2 <= sca_i; sca_w2 <= sca_w;
      al_used = '0;
      al_age = 3'd1; al_fc = 2'd2;
      if (sca_s2 & ~kill) begin
        al_age = 3'd4;
        alloc_one(sca_i2, 2'd0, wi_sca(fpul_c[15:0], 0), sca_w2 - 2);
        alloc_one(sca_i2 + 5'd1, 2'd0, wi_sca(fpul_c[15:0], 1), sca_w2 - 1);
        al_age = 3'd1;
      end
      // ---- the issue
`ifdef WI_DBG
      if (i_fire) $display("WI %0t issue fop=%0d fn=%0d fm=%0d q0=%h q1=%h q2=%h q3=%h fpul=%h fr=%b sz=%b", $time, i_fop, i_fn, i_fm, q0, q1, q2, q3, fpul, fr, sz);
      if (ldw_v) $display("WI %0t load lands r%0d = %h", $time, ldw_i, ldw_d);
      for (int k = 0; k < N; k++) begin
        if (e_land[k] && e_kind[k] == 2'd0) $display("WI %0t land r%0d = %h", $time, e_idx[k], e_d[k]);
        if (e_cancel[k]) $display("WI %0t CANCEL r%0d kind %0d age %0d kill=%b go=%b rp=%b", $time, e_idx[k], e_kind[k], e_age[k], kill, go, kill_rp);
      end
      if (i_v && hz && i_fp) $display("WI %0t hz fop=%0d", $time, i_fop);
`endif
      if (i_fire) begin
        logic [31:0] r32; logic [63:0] r64; int w; int cnt0; logic [4:0] pn, pm1; logic [3:0] used;
        pn = i_phn; w = (l_first - 1 < 1) ? 1 : (l_first - 1);
        case (i_fop)
          F_MOV, F_NEG, F_ABS, F_LDI0, F_LDI1, F_STS, F_LDS: al_fc = 2'd0;
          F_ADD, F_SUB, F_MUL, F_MAC, F_FLOAT, F_FTRC, F_CMPEQ, F_CMPGT: al_fc = 2'd1;
          default: al_fc = 2'd2;
        endcase
        // compute and allocate
        for (int r2 = 0; r2 < 32; r2++) begin sh_fop[r2] <= i_fop; sh_q0[r2] <= q0; sh_q1[r2] <= q1; sh_q2[r2] <= q2; sh_q3[r2] <= q3; end
        case (i_fop)
          F_ADD, F_SUB, F_MUL, F_MAC, F_DIV, F_SQRT, F_SRRA, F_FLOAT, F_FTRC, F_MOV, F_NEG, F_ABS, F_LDI0, F_LDI1, F_STS, F_LDS: begin
            if (i_dbl) begin
              case (i_fop)
                F_FTRC: begin r32 = wi_dtrc({q1, q2}, rm[0]); alloc_one(1, 2'd1, r32, w); end
                F_FLOAT: begin r64 = wi_dfloat(fpul_c, rm[0]); alloc_pair(pn, r64, w); end
                default: begin
                  r64 = wi_dop(i_fop, {q0, q1}, {q2, q3}, rm[0]); alloc_pair({i_phn[4:1], 1'b0}, r64, w);
                end
              endcase
            end else begin
              case (i_fop)
                F_ADD, F_SUB, F_MUL, F_DIV: r32 = wi_f(i_fop, q0, q1, 0, rm[0]);
                F_MAC: r32 = wi_f(i_fop, q2, q1, q0, rm[0]);
                F_SQRT, F_SRRA: r32 = wi_f(i_fop, q0, 0, 0, rm[0]);
                F_FLOAT: r32 = wi_f(F_FLOAT, fpul_c, 0, 0, rm[0]);
                F_FTRC: r32 = wi_f(F_FTRC, 0, q1, 0, rm[0]);
                F_MOV: r32 = q1;
                F_NEG: r32 = {~q0[31], q0[30:0]};
                F_ABS: r32 = {1'b0, q0[30:0]};
                F_LDI0: r32 = 32'd0;
                F_LDI1: r32 = 32'h3F800000;
                F_STS: r32 = fpul_c;
                F_LDS: r32 = q1;
                default: r32 = 32'd0;
              endcase
              if (i_fop == F_FTRC || i_fop == F_LDS) alloc_one(1, 2'd1, r32, w);
              else alloc_one(pn, 2'd0, r32, w);
            end
          end
          F_CMPEQ, F_CMPGT: begin
            r32 = i_dbl ? wi_dcmp((i_fop == F_CMPGT) ? 1 : 0, {q0, q1}, {q2, q3}) : wi_cmp((i_fop == F_CMPGT) ? 1 : 0, q0, q1);
            alloc_one(0, 2'd2, r32, (p_cmp < 2) ? 2 : p_cmp);      // (T is read in E: a branch may issue in the cycle the write lands)
          end
          F_IPR: begin
            r32 = wi_dot(q0, q1, q2, q3, cur[phys({1'b0, i_fvm, 2'd0}, fr)], cur[phys({1'b0, i_fvm, 2'd1}, fr)], cur[phys({1'b0, i_fvm, 2'd2}, fr)], cur[phys({1'b0, i_fvm, 2'd3}, fr)], rm[0]);
            alloc_one(phys({1'b0, i_fvn, 2'd3}, fr), 2'd0, r32, w);
          end
          F_TRV: begin
            for (int r = 0; r < 4; r++) begin
              r32 = wi_dot(cur[phys({1'b1, 2'd0, 2'(r)}, fr)], cur[phys({1'b1, 2'd1, 2'(r)}, fr)], cur[phys({1'b1, 2'd2, 2'(r)}, fr)], cur[phys({1'b1, 2'd3, 2'(r)}, fr)], q0, q1, q2, q3, rm[0]);
              alloc_one(phys({1'b0, i_fvn, 2'(r)}, fr), 2'd0, r32, w + r * l_gap);
            end
          end
          F_SCA: begin                       // FSCA reads FPUL when its unit starts (two clocks after the issue: an LDS just before it has written it); the results are allocated then
            sca_s1 <= 1'b1; sca_i <= phys({i_fn[4:1], 1'b0}, fr); sca_w <= w;
          end
          F_CNVSD: begin
            r64 = wi_cnvsd(fpul_c); alloc_pair(phys({i_fn[4:1], 1'b0}, fr), r64, w);
          end
          F_CNVDS: begin
            alloc_one(1, 2'd1, wi_cnvds({q2, q3}, rm[0]), w);
          end
          default: ;
        endcase
        // exclusive / unit bookkeeping
        if (i_div) div_busy <= 7'(p_divocc);
        if (i_isipr) dot_busy <= 7'(p_ipr_occ);
        if (i_istrv) dot_busy <= 7'(p_trv_occ);
        if (i_excl) begin
          xb <= 1'b1;
          // until the last result has landed
          xb_cnt <= 7'(w + ((i_fop == F_TRV) ? 3 * l_gap : (l_n > 1) ? 1 : 0) - 1);
          if (i_isipr || i_istrv) begin xv <= 1'b1; xv_trv <= i_istrv; xv_gn <= i_fvn; xv_gm <= i_fvm; xv_age <= 5'd0; end
        end
        // write port
        if (p_wp1 != 0 && i_fop == F_LD) cal[2] <= 1'b1;
        else if (p_wp1 != 0 && (i_wn || i_wu) && !(p_ldq != 0 && i_fop inside {F_MOV, F_NEG, F_ABS, F_LDI0, F_LDI1, F_STS, F_LDS})) begin
          for (int r = 0; r < 4; r++) if (r < l_n) cal[(l_first - 1) + r * l_gap - 1] <= 1'b1;
        end
      end
    end
  end

  // ---------------------------------------------------------------- statistics: the clocks an FP micro-op waits in the issue stage, by reason, producer and consumer class (printed every 2.5 M clocks)
  logic [63:0] cyc_q; logic [63:0] st_n [8][10][9];
  logic [3:0] prod_cls [32]; logic [3:0] pu_cls;
  initial begin for (int a = 0; a < 8; a++) for (int b = 0; b < 10; b++) for (int c = 0; c < 9; c++) st_n[a][b][c] = 64'd0; for (int r = 0; r < 32; r++) prod_cls[r] = 4'd0; pu_cls = 4'd0; end
  function automatic logic [3:0] pcls(input logic [4:0] f);
    case (f)
      F_LD: pcls = 4'd1;
      F_MOV, F_NEG, F_ABS, F_LDI0, F_LDI1, F_STS, F_LDS: pcls = 4'd2;
      F_ADD, F_SUB, F_MUL: pcls = 4'd3;
      F_MAC: pcls = 4'd4;
      F_FLOAT, F_FTRC: pcls = 4'd5;
      F_DIV, F_SQRT, F_SRRA: pcls = 4'd6;
      F_IPR: pcls = 4'd7;
      F_TRV: pcls = 4'd8;
      F_CMPEQ, F_CMPGT: pcls = 4'd9;
      default: pcls = 4'd0;
    endcase
  endfunction
  function automatic logic [3:0] ccls(input logic [4:0] f);
    case (f)
      F_ST: ccls = 4'd0;
      F_MOV, F_NEG, F_ABS, F_LDI0, F_LDI1, F_STS, F_LDS: ccls = 4'd1;
      F_ADD, F_SUB, F_MUL, F_MAC: ccls = 4'd2;
      F_DIV, F_SQRT, F_SRRA: ccls = 4'd3;
      F_CMPEQ, F_CMPGT: ccls = 4'd4;
      F_FLOAT, F_FTRC: ccls = 4'd5;
      F_IPR, F_TRV: ccls = 4'd6;
      F_LD: ccls = 4'd7;
      default: ccls = 4'd8;
    endcase
  endfunction
  logic [3:0] hz_p; logic [2:0] hz_rs;
  always_comb begin
    hz_p = 4'd0; hz_rs = 3'd0;
    if (xb & ~ov_pass) hz_rs = 3'd0;
    else if (bg_iss_q) hz_rs = 3'd1;
    else if (needidle & ~idle_all) begin hz_rs = 3'd2; end
    else if (hz_r) begin
      hz_rs = 3'd3;
      if ((i_rn | i_wn) & pm[i_phn]) hz_p = prod_cls[i_phn];
      else if (i_rm & pm[i_phm]) hz_p = prod_cls[i_phm];
      else if (i_r0 & pm[i_ph0]) hz_p = prod_cls[i_ph0];
      else for (int r = 0; r < 32; r++) if (vm_need[r] & pm[r]) hz_p = prod_cls[r];
    end
    else if (hz_u) begin hz_rs = 3'd4; hz_p = pu_cls; end
    else if (hz_c) hz_rs = 3'd5;
    else if (hz_s) hz_rs = 3'd6;
  end
  always_ff @(posedge clk) begin
    cyc_q <= rst ? 64'd0 : cyc_q + 64'd1;
    if (i_fire) begin
      if (i_wn && i_fop != F_IPR && i_fop != F_TRV) prod_cls[i_phn] <= pcls(i_fop);
      if (i_fop == F_IPR) prod_cls[phys({1'b0, i_fvn, 2'd3}, fr)] <= pcls(i_fop);
      if (i_fop == F_TRV) for (int r = 0; r < 4; r++) prod_cls[phys({1'b0, i_fvn, 2'(r)}, fr)] <= pcls(i_fop);
      if (i_wu) pu_cls <= pcls(i_fop);
    end
    if (i_v && i_fp && hz) st_n[hz_rs][hz_p][ccls(i_fop)] <= st_n[hz_rs][hz_p][ccls(i_fop)] + 64'd1;
    if (!rst && (cyc_q % 64'd2500000) == 64'd0 && cyc_q != 64'd0) begin
      for (int a = 0; a < 7; a++) for (int b = 0; b < 10; b++) for (int c = 0; c < 9; c++) if (st_n[a][b][c] != 64'd0)
        $display("WISTALL %0d rs=%0d prod=%0d cons=%0d n=%0d", cyc_q, a, b, c, st_n[a][b][c]);
    end
  end
  assign busy = any_inf | (|pend_ld) | xb | go | go_r | ldw_v;

  // allocation helpers: the first free table slot (the tasks run inside the clocked block; al_used keeps the slots taken in this clock)
  task automatic alloc_one(input logic [4:0] idx, input logic [1:0] kind, input logic [31:0] data, input int w);
    logic done;
    done = 1'b0;
    for (int k = 0; k < N; k++) if (!done && !al_used[k] && (!e_v[k] || e_land[k] || e_cancel[k])) begin
      e_v[k] <= 1'b1; e_cnt_p[k*6 +: 6] <= 6'((w < 1 ? 1 : w) - 1); e_age_p[k*3 +: 3] <= al_age; e_kind_p[k*2 +: 2] <= kind; e_idx_p[k*5 +: 5] <= idx; e_fc_p[k*2 +: 2] <= al_fc; e_d_p[k*32 +: 32] <= data;
      al_used[k] = 1'b1; done = 1'b1;
    end
  endtask
  task automatic alloc_pair(input logic [4:0] idx0, input logic [63:0] data, input int w);
    alloc_one({idx0[4:1], 1'b0}, 2'd0, data[63:32], w);
    alloc_one({idx0[4:1], 1'b1}, 2'd0, data[31:0], w + 1);
  endtask
endmodule
