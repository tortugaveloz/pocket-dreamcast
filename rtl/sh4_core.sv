// SH-4 integer core (stage A): 5-stage in-order pipeline F-D-E-M-S, optionally dual-issue with the
// pairing rules of Table 8.2 of the SH7750 programming manual (MT/EX/BR/LS/FE/CO groups).
//
//  F  : fetch queue of 64-bit windows (4 halfwords), refilled while D consumes 1 or 2 per cycle
//  D  : decode, hazard check, issue (1 or 2), register read, static prediction (BRA/BSR, backward BT/BF)
//  E  : operand forwarding, ALU / compare units / address generation / branch resolution
//  M  : data access (load data returns here), exception detection, state commit
//  S  : register-file write-back
module sh4_core
  import sh4_pkg::*;
#(
  parameter bit DUAL = 1'b1,     // 0: single-issue, 1: dual-issue
  parameter bit BP   = 1'b1      // static prediction at D
) (
  input  logic        clk,
  input  logic        rst_n,          // power-on reset (active low)
  input  logic        man_rst_n,      // manual reset (active low)
  input  logic        big_endian,

  // instruction port: 64-bit aligned window, any latency, answered in order, tag echoed
  output logic        if_req,
  output logic [31:0] if_addr,
  output logic [2:0]  if_tag,
  input  logic        if_ready,
  input  logic        if_rvalid,
  input  logic [63:0] if_rdata,
  input  logic [2:0]  if_rtag,

  // data read: request in the E stage, data on dr_data in the M stage of the same instruction
  output logic        dr_req,
  output logic [31:0] dr_addr,
  output logic [1:0]  dr_size,
  input  logic [31:0] dr_data,
  input  logic        d_wait,         // the M-stage access cannot complete this cycle

  // data write and cache maintenance: presented in the M stage
  output logic        dw_req,
  output logic [31:0] dw_addr,
  output logic [31:0] dw_data,
  output logic [3:0]  dw_be,
  output logic [2:0]  dw_op,          // 0 store, 1 OCBI, 2 PREF

  // interrupt interface (INTC side)
  input  logic        irq_req,
  input  logic [3:0]  irq_lvl,
  input  logic [11:0] irq_code,
  input  logic        nmi_req,
  input  logic        nmi_bl_en,      // accept NMI while SR.BL = 1
  output logic        irq_ack,
  output logic        irq_ack_nmi,
  output logic        sleeping,

  // observation
  output logic [1:0]  ret_n,          // instructions completed this cycle
  output logic [31:0] dbg_pc,
  output logic [1:0]  trc_v,          // instruction slots completing (incl. micro-ops) this cycle
  output logic [31:0] trc_pc0,
  output logic [31:0] trc_pc1
);

  // =====================================================================================
  //  helpers
  // =====================================================================================
  function automatic logic [4:0] phys(input logic [5:0] r, input logic bank);
    logic b;
    b = r[5] ? ~bank : bank;
    if (r[4])      phys = 5'd24 + {4'd0, r[0]};
    else if (r[3]) phys = 5'd16 + {2'd0, r[2:0]};
    else           phys = {1'b0, b, r[2:0]};
  endfunction

  function automatic logic [15:0] bswap16(input logic [15:0] x); bswap16 = {x[7:0], x[15:8]}; endfunction
  function automatic logic [31:0] bswap32(input logic [31:0] x); bswap32 = {x[7:0], x[15:8], x[23:16], x[31:24]}; endfunction

  function automatic logic [11:0] cr_wmask(input uop_t u);
    logic [11:0] mk;
    mk = 12'd0;
    if (u.crw) mk = mk | (12'd1 << u.cr);
    if (u.wpr) mk = mk | (12'd1 << CR_PR);
    if (u.br && u.bk == B_RTE) mk = mk | (12'd1 << CR_SR);
    if (u.clrs | u.sets) mk = mk | (12'd1 << CR_SR);
    cr_wmask = mk;
  endfunction
  function automatic logic [11:0] cr_rmask(input uop_t u);
    logic [11:0] mk;
    mk = 12'd0;
    if (u.crr) mk = mk | (12'd1 << u.cr);
    if ((u.is_ld | u.is_st) && (u.am == AM_GBRD || u.am == AM_GBR0)) mk = mk | (12'd1 << CR_GBR);
    if (u.br && u.bk == B_RTS) mk = mk | (12'd1 << CR_PR);
    if (u.br && u.bk == B_RTE) mk = mk | (12'd1 << CR_SPC) | (12'd1 << CR_SSR);
    if (u.fp && (u.fop == F_FLOAT || u.fop == F_CNVSD || u.fop == F_STS)) mk = mk | (12'd1 << CR_FPUL);
    cr_rmask = mk;
  endfunction
  function automatic logic srw_of(input uop_t u);
    srw_of = (u.crw && u.cr == CR_SR) | u.clrs | u.sets | (u.br && u.bk == B_RTE) | u.sleep
           | (u.crw && u.cr == CR_FPSCR) | (u.fp && (u.fop == F_RCHG || u.fop == F_SCHG));
  endfunction
  function automatic logic is_memop(input uop_t u);
    is_memop = u.is_ld | u.is_st | (u.mop != MO_NONE);
  endfunction

  // =====================================================================================
  //  state declarations
  // =====================================================================================
  logic        rst_any;
  assign rst_any = ~rst_n | ~man_rst_n;

  logic        sr_md, sr_rb, sr_bl, sr_fd, sr_m, sr_q, sr_s, sr_t;
  logic [3:0]  sr_imask;
  logic [31:0] gbr, vbr, ssr, spc, sgr, dbr, pr_r;
  logic [31:0] reg_tra, reg_expevt, reg_intevt, reg_tea;
  logic        bk;
  assign bk = sr_md & sr_rb;
  logic [31:0] mach, macl;
  logic [31:0] sr_val;
  assign sr_val = {1'b0, sr_md, sr_rb, sr_bl, 12'd0, sr_fd, 5'd0, sr_m, sr_q, sr_imask, 2'd0, sr_s, sr_t};

  logic        frz, adv;
  logic        pipe_empty;
  logic        x_start, x_fire;
  logic [31:0] x_tgt;
  logic        x_busy;

  localparam int FQ = 16;
  logic [28:0] fa;
  logic [1:0]  f_off;
  logic        f_halt, pz_pend;
  logic [2:0]  f_infl, f_stale, f_infl_n;     // requests in flight; responses still to be dropped after a redirect
  logic [15:0] q_h  [FQ];
  logic        q_pz [FQ];
  logic [3:0]  qh, qt;
  logic [4:0]  qc;
  logic [31:0] d_pc;
  logic        ds_pend, ds_wait;
  logic [31:0] pc_after_ds;
  logic        sq_act;
  logic [2:0]  sq_step;

  ebun_t e [2];
  logic  e_kill;          // the bundle in E was issued in the cycle of a redirect: wrong path
  mbun_t m [2];
  port_t m_p [2];
  port_t s_p [2];
  logic  m_pslot [2];

  // =====================================================================================
  //  D stage: decode
  // =====================================================================================
  logic [15:0] ir0, ir1;
  logic        pz0, pz1;
  assign ir0 = q_h[qh];
  assign ir1 = q_h[qh + 4'd1];
  assign pz0 = q_pz[qh];
  assign pz1 = q_pz[qh + 4'd1];
  logic v0, v1, v2;
  assign v0 = (qc >= 5'd1);
  assign v1 = (qc >= 5'd2) & ~pz0;
  assign v2 = (qc >= 5'd3) & ~pz0 & ~pz1;

  uop_t u0p, u0s, u1p, u1s_unused;
  logic sq_last0, sq_last1_unused;
  sh4_decode dec0 (.ir(ir0), .pc(d_pc),         .big_endian(big_endian), .up(u0p), .seq_step(sq_act ? sq_step : 3'd0), .us(u0s), .seq_last(sq_last0));
  sh4_decode dec1 (.ir(ir1), .pc(d_pc + 32'd2), .big_endian(big_endian), .up(u1p), .seq_step(3'd0),                    .us(u1s_unused), .seq_last(sq_last1_unused));

  logic       isds0, isds1;
  logic       e0_ill, e0_fpu, e0_slot, e0_exc;
  logic [11:0] e0_code;
  logic       e1_ill, e1_fpu, e1_slot, e1_exc;
  uop_t       u0, u1;
  logic       u0_is_seq;

  assign isds0   = ds_pend;
  assign e0_ill  = u0p.ill | (u0p.priv & ~sr_md);
  assign e0_fpu  = u0p.fpu & sr_fd;
  assign e0_slot = isds0 & u0p.noslot;
  assign e0_exc  = ~sq_act & (pz0 | e0_ill | e0_fpu | e0_slot);
  assign e0_code = pz0 ? EX_ADERR_R :
                   (e0_ill | e0_slot) ? (isds0 ? EX_SLOTILL : EX_ILLEGAL) :
                   (isds0 ? EX_SLOTFPU : EX_FPUDIS);

  logic fp_sz;       // FPSCR.SZ (from the FPU)
  assign u0_is_seq = sq_act | ((u0p.seq | (u0p.fmov2 & fp_sz)) & ~e0_exc);
  assign u0 = u0_is_seq ? u0s : u0p;

  assign isds1  = u0.dly;
  assign e1_ill = u1p.ill | (u1p.priv & ~sr_md);
  assign e1_fpu = u1p.fpu & sr_fd;
  assign e1_slot= isds1 & u1p.noslot;
  assign e1_exc = e1_ill | e1_fpu | e1_slot;
  assign u1 = u1p;

  logic [4:0] pa0, pb0, pw00, pw01, pr0_i;
  logic [4:0] pa1, pb1, pw10, pw11;
  assign pa0  = phys(u0.ra, bk);  assign pb0  = phys(u0.rb, bk);
  assign pw00 = phys(u0.wd0, bk); assign pw01 = phys(u0.wd1, bk);
  assign pa1  = phys(u1.ra, bk);  assign pb1  = phys(u1.rb, bk);
  assign pw10 = phys(u1.wd0, bk); assign pw11 = phys(u1.wd1, bk);
  assign pr0_i= phys(6'd0, bk);

  // ---- hazards against what is in E and M
  logic [11:0] cr_w_e, cr_w_m, cr_r_u0, cr_r_u1, cr_w_u0, cr_w_u1;
  logic        srw_e, srw_m, rte_in_flight, mulk_in_e;
  assign cr_w_u0 = cr_wmask(u0);  assign cr_r_u0 = cr_rmask(u0);
  assign cr_w_u1 = cr_wmask(u1);  assign cr_r_u1 = cr_rmask(u1);

  always_comb begin
    cr_w_e = 12'd0; cr_w_m = 12'd0; srw_e = 1'b0; srw_m = 1'b0; rte_in_flight = 1'b0; mulk_in_e = 1'b0;
    for (int k = 0; k < 2; k++) begin
      if (e[k].v) begin
        cr_w_e = cr_w_e | cr_wmask(e[k].u);
        srw_e  = srw_e | srw_of(e[k].u);
        if (e[k].u.br && e[k].u.bk == B_RTE) rte_in_flight = 1'b1;
        if (e[k].u.mulk != MU_NONE) mulk_in_e = 1'b1;
      end
      if (m[k].v) begin
        cr_w_m = cr_w_m | (m[k].cw ? (12'd1 << m[k].cr) : 12'd0) | (m[k].wpr ? (12'd1 << CR_PR) : 12'd0)
                 | ((m[k].rte | m[k].sets | m[k].clrs) ? (12'd1 << CR_SR) : 12'd0);
        srw_m  = srw_m | m[k].srw | m[k].sleep;
        if (m[k].rte) rte_in_flight = 1'b1;
      end
    end
  end

  logic [4:0] ldE_idx [2];
  logic       ldE_en  [2];
  always_comb begin
    for (int k = 0; k < 2; k++) begin
      ldE_en[k]  = e[k].v & e[k].u.wr1 & ~e[k].exc;
      ldE_idx[k] = e[k].pw1;
    end
  end
  function automatic logic reads_ld(input uop_t u, input logic [4:0] pa, pb, pr0, input logic en, input logic [4:0] idx);
    reads_ld = en & ((u.use_a && pa == idx) | (u.use_b && pb == idx) | (u.use_r0 && pr0 == idx));
  endfunction

  logic mul_busy;
  logic hz_ld0, hz_cr0, hz_mac0, hz_ld1, hz_cr1, hz_mac1, blk_sr, hz0, hz1;
  // ---- FPU: one FP-class instruction at a time; T is busy while an FCMP is in flight
  logic fpu_busy, fpu_tpend, fpu_ser, fp_ser_act, fp_hz0, fp_hz1;
  logic e_fplong, m_fplong, e_fcmp, e_fp;
  always_comb begin
    e_fplong = 1'b0; m_fplong = 1'b0; e_fcmp = 1'b0; e_fp = 1'b0;
    for (int k = 0; k < 2; k++) begin
      if (e[k].v && !e[k].exc && (e[k].u.fe || e[k].u.fpl)) e_fplong = 1'b1;
      if (e[k].v && !e[k].exc && e[k].u.fp) e_fp = 1'b1;
      if (m[k].v && m[k].fpl) m_fplong = 1'b1;
      if (e[k].v && !e[k].exc && (e[k].u.fop == F_CMPEQ || e[k].u.fop == F_CMPGT)) e_fcmp = 1'b1;
    end
  end
  function automatic logic touches_t(input uop_t u);
    touches_t = u.rd_t | u.wr_t | u.wr_mq | (u.crr && u.cr == CR_SR) | (u.crw && u.cr == CR_SR);
  endfunction
  always_comb begin
    hz_ld0 = 1'b0; hz_ld1 = 1'b0;
    for (int k = 0; k < 2; k++) begin
      hz_ld0 = hz_ld0 | reads_ld(u0, pa0, pb0, pr0_i, ldE_en[k], ldE_idx[k]);
      hz_ld1 = hz_ld1 | reads_ld(u1, pa1, pb1, pr0_i, ldE_en[k], ldE_idx[k]);
    end
    hz_cr0  = |(cr_r_u0 & (cr_w_e | cr_w_m));
    hz_cr1  = |(cr_r_u1 & (cr_w_e | cr_w_m));
    // MAC registers: readers and writers other than the multiplier's own pipeline wait for it to drain;
    // anything that touches them waits for an LDS to MACH/MACL still in E or M
    hz_mac0 = (u0.mac_rd & (u0.mulk == MU_NONE || u0.mulk == MU_CLR) & (mul_busy | mulk_in_e))
              | ((u0.mac_rd | (u0.mulk != MU_NONE)) & (cr_w_e[CR_MACH] | cr_w_e[CR_MACL] | cr_w_m[CR_MACH] | cr_w_m[CR_MACL]));
    hz_mac1 = (u1.mac_rd & (u1.mulk == MU_NONE || u1.mulk == MU_CLR) & (mul_busy | mulk_in_e))
              | ((u1.mac_rd | (u1.mulk != MU_NONE)) & (cr_w_e[CR_MACH] | cr_w_e[CR_MACL] | cr_w_m[CR_MACH] | cr_w_m[CR_MACL]));
    blk_sr  = srw_e | srw_m;
    hz0 = hz_ld0 | hz_cr0 | hz_mac0;
    hz1 = hz_ld1 | hz_cr1 | hz_mac1;
    // the FPU takes one FP-class instruction at a time; T-touching instructions wait for an FCMP; a computation
    // that can raise an FPU exception waits for the pipe to drain (exceptions stay precise)
    fp_hz0 = (u0.fp & (fpu_busy | e_fp | m_fplong | (u0.fe & fpu_ser & ~pipe_empty)))
           | (touches_t(u0) & (fpu_tpend | e_fcmp));
    fp_hz1 = (touches_t(u1) & (fpu_tpend | e_fcmp));
  end

  // ---- issue
  logic        irq_hold, sleep_q;
  logic [1:0]  rst_cnt;
  logic        hold;
  logic        need_ds0, rte_block, stall0, issue0, pair;
  logic        re_v;                      // E-stage redirect (declared here, driven below)
  logic        ds_after_e;

  assign need_ds0  = u0.br & u0.dly & ~e0_exc;
  assign rte_block = ds_pend & rte_in_flight;
  assign hold      = frz | x_busy | irq_hold | sleep_q | (rst_cnt != 2'd0) | fp_ser_act;
  assign stall0    = blk_sr | rte_block | (~e0_exc & (hz0 | fp_hz0)) | (need_ds0 & ~v1);
  // an E-stage redirect kills D's issue unless the head is the delay slot of the redirecting branch
  assign issue0    = v0 & ~hold & ~stall0;

  logic grp_ok, wc_ok, raw_ok, waw_ok, tdep_ok, crdep_ok, pred0, pred1, need_ds1_ok;
  logic [1:0] wcnt;
  assign grp_ok = (u0.grp != G_CO) & (u1.grp != G_CO) & ((u0.grp != u1.grp) | (u0.grp == G_MT));
  assign wcnt   = {1'b0, u0.wr0} + {1'b0, u0.wr1} + {1'b0, u1.wr0} + {1'b0, u1.wr1};
  assign wc_ok  = (wcnt <= 2'd2);
  always_comb begin
    logic r;
    r = 1'b0;
    if (u0.wr0) r = r | (u1.use_a && pa1 == pw00) | (u1.use_b && pb1 == pw00) | (u1.use_r0 && pr0_i == pw00);
    if (u0.wr1) r = r | (u1.use_a && pa1 == pw01) | (u1.use_b && pb1 == pw01) | (u1.use_r0 && pr0_i == pw01);
    raw_ok = ~r;
    r = 1'b0;
    if (u0.wr0 && u1.wr0 && pw00 == pw10) r = 1'b1;
    if (u0.wr0 && u1.wr1 && pw00 == pw11) r = 1'b1;
    if (u0.wr1 && u1.wr0 && pw01 == pw10) r = 1'b1;
    if (u0.wr1 && u1.wr1 && pw01 == pw11) r = 1'b1;
    waw_ok = ~r;
    tdep_ok  = ~((u0.wr_t | u0.wr_mq) & (u1.rd_t | (u1.is_alu && u1.aop == A_DIV1)));
    crdep_ok = ~(|(cr_w_u0 & cr_r_u1)) & ~(|(cr_w_u0 & cr_w_u1));
  end
  assign pred0 = BP & u0.br & ~e0_exc & (u0.bk == B_BRA || u0.bk == B_BSR ||
                 ((u0.bk == B_BT || u0.bk == B_BF) && (u0.imm < d_pc)));
  assign pred1 = BP & u1.br & (u1.bk == B_BRA || u1.bk == B_BSR ||
                 ((u1.bk == B_BT || u1.bk == B_BF) && (u1.imm < (d_pc + 32'd2))));
  assign need_ds1_ok = ~(u1.br & u1.dly) | v2;

  assign pair = DUAL & issue0 & v1 & ~pz1 & ~sq_act & ~u0p.seq & ~u1p.seq & ~ds_pend & ~e0_exc & ~e1_exc
                & grp_ok & wc_ok & raw_ok & waw_ok & tdep_ok & crdep_ok & ~hz1 & ~fp_hz1 & need_ds1_ok
                & ~u1p.fp & ~(u0p.fmov2 & fp_sz) & ~((u0.fop == F_CMPEQ || u0.fop == F_CMPGT) & touches_t(u1))
                & ~(pred0 & ~u0.dly);

  // ---- what leaves D
  logic head_issued;     // the head queue entry is consumed (last micro-op of the instruction)
  logic [1:0] nb;
  logic br0_iss, br1_iss, rd_v;
  logic [31:0] rd_tgt;
  logic ds_in_group, br_dly_iss, ds_after_d;
  assign head_issued = issue0 & (~u0_is_seq | sq_last0);
  assign nb = ~head_issued ? 2'd0 : pair ? 2'd2 : 2'd1;
  assign br0_iss = issue0 & u0.br & ~e0_exc & ~u0_is_seq;
  assign br1_iss = pair & u1.br;
  assign rd_v    = (br0_iss & pred0) | (br1_iss & pred1);
  assign rd_tgt  = (br0_iss & pred0) ? u0.imm : u1.imm;
  assign br_dly_iss  = (br0_iss & u0.dly) | (br1_iss & u1.dly);
  assign ds_in_group = br0_iss & u0.dly & pair;
  assign ds_after_d  = rd_v & br_dly_iss & ~ds_in_group;

  // ---- register file read in D (with S-stage bypass), ports: pa0 pb0 r0 pa1 pb1 r15
  logic [29:0]  rd_idx_f;
  logic [191:0] rd_q_f;
  logic [31:0]  bva0, bvb0, bvr, bva1, bvb1, r15_rf;
  assign rd_idx_f = {5'd23, pb1, pa1, pr0_i, pb0, pa0};
  sh4_regfile #(.NR(6)) rf (
    .clk(clk), .rd_idx(rd_idx_f), .rd_data(rd_q_f),
    .we0(s_p[0].en), .wi0(s_p[0].idx), .wd0(s_p[0].data),
    .we1(s_p[1].en), .wi1(s_p[1].idx), .wd1(s_p[1].data)
  );
  sh4_byp byp_a0 (.idx(pa0),   .rfv(rd_q_f[0*32 +: 32]), .s0(s_p[0]), .s1(s_p[1]), .q(bva0));
  sh4_byp byp_b0 (.idx(pb0),   .rfv(rd_q_f[1*32 +: 32]), .s0(s_p[0]), .s1(s_p[1]), .q(bvb0));
  sh4_byp byp_r0 (.idx(pr0_i), .rfv(rd_q_f[2*32 +: 32]), .s0(s_p[0]), .s1(s_p[1]), .q(bvr));
  sh4_byp byp_a1 (.idx(pa1),   .rfv(rd_q_f[3*32 +: 32]), .s0(s_p[0]), .s1(s_p[1]), .q(bva1));
  sh4_byp byp_b1 (.idx(pb1),   .rfv(rd_q_f[4*32 +: 32]), .s0(s_p[0]), .s1(s_p[1]), .q(bvb1));
  assign r15_rf = rd_q_f[5*32 +: 32];

  // ---- bundles entering E
  ebun_t e_n [2];
  always_comb begin
    e_n[0] = '0; e_n[1] = '0;
    if (issue0) begin
      e_n[0].v    = 1'b1;
      e_n[0].u    = e0_exc ? '0 : u0;
      e_n[0].pc   = d_pc;
      e_n[0].isds = ds_pend;
      e_n[0].last = ~u0_is_seq | sq_last0;
      e_n[0].exc  = e0_exc;
      e_n[0].ecode= e0_code;
      e_n[0].pred = pred0;
      e_n[0].pa = pa0; e_n[0].pb = pb0; e_n[0].pr = pr0_i; e_n[0].pw0 = pw00; e_n[0].pw1 = pw01;
      e_n[0].va = bva0; e_n[0].vb = bvb0; e_n[0].vr = bvr;
    end
    if (pair) begin
      e_n[1].v    = 1'b1;
      e_n[1].u    = u1;
      e_n[1].pc   = d_pc + 32'd2;
      e_n[1].isds = u0.dly;
      e_n[1].last = 1'b1;
      e_n[1].pred = pred1;
      e_n[1].pa = pa1; e_n[1].pb = pb1; e_n[1].pr = pr0_i; e_n[1].pw0 = pw10; e_n[1].pw1 = pw11;
      e_n[1].va = bva1; e_n[1].vb = bvb1; e_n[1].vr = bvr;
    end
  end

  // =====================================================================================
  //  E stage
  // =====================================================================================
  genvar k;
  logic [31:0] fva [2];
  logic [31:0] fvb [2];
  logic [31:0] fvr [2];
  generate
    for (k = 0; k < 2; k++) begin : g_fwd
      sh4_fwd f_a (.idx(e[k].pa), .rfv(e[k].va), .m0(m_p[0]), .m1(m_p[1]), .s0(s_p[0]), .s1(s_p[1]), .q(fva[k]));
      sh4_fwd f_b (.idx(e[k].pb), .rfv(e[k].vb), .m0(m_p[0]), .m1(m_p[1]), .s0(s_p[0]), .s1(s_p[1]), .q(fvb[k]));
      sh4_fwd f_r (.idx(e[k].pr), .rfv(e[k].vr), .m0(m_p[0]), .m1(m_p[1]), .s0(s_p[0]), .s1(s_p[1]), .q(fvr[k]));
    end
  endgenerate

  // T / M / Q as seen by the instructions in E (an older instruction in M may be about to change them)
  logic t_f, m_f, q_f;
  always_comb begin
    t_f = sr_t; m_f = sr_m; q_f = sr_q;
    for (int k = 0; k < 2; k++) begin
      if (m[k].v && m[k].t_we)  t_f = m[k].t_val;
      if (m[k].v && m[k].mq_we) begin m_f = m[k].m_val; q_f = m[k].q_val; end
    end
  end

  logic ekill1;                 // slot 1 squashed by a mispredicted / taken branch in slot 0
  logic [1:0] ev;               // slot valid in E after kills
  logic [1:0] evr;
  assign evr[0] = e[0].v & ~e_kill;
  assign evr[1] = e[1].v & ~e_kill;
  assign ev[0] = evr[0];
  assign ev[1] = evr[1] & ~ekill1;

  // ---- ALU (EX group), shared by the two slots
  logic        alu_slot;
  logic [31:0] alu_a, alu_b, alu_res;
  logic        alu_t, alu_m, alu_q;
  uop_t        alu_u;
  assign alu_slot = ~(ev[0] & e[0].u.is_alu);
  assign alu_u    = alu_slot ? e[1].u : e[0].u;
  assign alu_a    = alu_slot ? fva[1] : fva[0];
  assign alu_b    = alu_u.b_imm ? alu_u.imm : (alu_slot ? fvb[1] : fvb[0]);
  sh4_alu alu (.op(alu_u.aop), .a(alu_a), .b(alu_b), .t_in(t_f), .m_in(m_f), .q_in(q_f),
               .res(alu_res), .t_out(alu_t), .m_out(alu_m), .q_out(alu_q));

  // ---- MT units, one per slot
  logic [31:0] mt_res [2];
  logic        mt_t   [2];
  generate
    for (k = 0; k < 2; k++) begin : g_mt
      sh4_mt mt (.op(e[k].u.aop), .a(fva[k]), .b(e[k].u.b_imm ? e[k].u.imm : fvb[k]), .res(mt_res[k]), .t_out(mt_t[k]));
    end
  endgenerate

  // ---- address generation, shared
  logic        ls_slot;
  uop_t        ls_u;
  logic [31:0] ls_base, ls_idx, ls_ea, ls_ptr, ls_sd, ls_szb;
  logic        ls_v, ls_aerr, ls_user_viol, ls_mem_int;
  assign ls_slot = ~(ev[0] & is_memop(e[0].u));
  assign ls_u    = ls_slot ? e[1].u : e[0].u;
  assign ls_v    = ls_slot ? (ev[1] & is_memop(e[1].u)) : ev[0];
  assign ls_szb  = (ls_u.sz == 2'd0) ? 32'd1 : (ls_u.sz == 2'd1) ? 32'd2 : 32'd4;
  always_comb begin
    ls_base = (ls_u.am == AM_GBRD || ls_u.am == AM_GBR0) ? gbr : (ls_u.am == AM_ABS) ? 32'd0 : (ls_slot ? fva[1] : fva[0]);
    ls_idx  = (ls_u.am == AM_R0) ? ((ls_slot ? fvr[1] : fvr[0]) + ls_u.imm) :
              (ls_u.am == AM_GBR0) ? (ls_slot ? fvr[1] : fvr[0]) :
              (ls_u.am == AM_DISP || ls_u.am == AM_GBRD || ls_u.am == AM_ABS) ? ls_u.imm : 32'd0;
    if (ls_u.am == AM_PRE) ls_ea = ls_base - ls_szb;
    else                   ls_ea = ls_base + ls_idx;
    ls_ptr  = (ls_u.am == AM_PRE) ? ls_ea : (ls_base + ls_szb);
    ls_sd   = ls_u.fps ? fpu_st_data : ls_u.sd_r0 ? (ls_slot ? fvr[1] : fvr[0]) : (ls_slot ? fvb[1] : fvb[0]);
    ls_user_viol = ~sr_md & ls_ea[31] & (ls_ea[31:26] != 6'b111000);
    ls_aerr = ls_v & (((ls_u.is_ld | ls_u.is_st) & ((ls_u.sz == 2'd1 && ls_ea[0]) || (ls_u.sz == 2'd2 && ls_ea[1:0] != 2'b00)))
                      | ((ls_u.is_ld | ls_u.is_st | ls_u.mop == MO_OCBI | ls_u.mop == MO_PREF) & ls_user_viol));
    ls_mem_int = (ls_ea[31:16] == 16'hFF00);
  end

  // store data lanes
  logic [31:0] st_data_l;
  logic [3:0]  st_be_l;
  always_comb begin
    case (ls_u.sz)
      2'd0: begin st_data_l = {4{ls_sd[7:0]}}; st_be_l = 4'b0001 << ls_ea[1:0]; end
      2'd1: begin st_data_l = big_endian ? {2{bswap16(ls_sd[15:0])}} : {2{ls_sd[15:0]}};
                  st_be_l = ls_ea[1] ? 4'b1100 : 4'b0011; end
      default: begin st_data_l = big_endian ? bswap32(ls_sd) : ls_sd; st_be_l = 4'b1111; end
    endcase
  end

  // ---- control register read
  logic [31:0] cr_val [2];
  generate
    for (k = 0; k < 2; k++) begin : g_crv
      always_comb begin
        case (e[k].u.cr)
          CR_SR:   cr_val[k] = {sr_val[31:10], m_f, q_f, sr_val[7:1], t_f};
          CR_GBR:  cr_val[k] = gbr;
          CR_VBR:  cr_val[k] = vbr;
          CR_SSR:  cr_val[k] = ssr;
          CR_SPC:  cr_val[k] = spc;
          CR_SGR:  cr_val[k] = sgr;
          CR_DBR:  cr_val[k] = dbr;
          CR_MACH: cr_val[k] = mach;
          CR_MACL: cr_val[k] = macl;
          CR_PR:   cr_val[k] = pr_r;
          CR_FPUL: cr_val[k] = fpul_o;
          CR_FPSCR:cr_val[k] = fpscr_o;
          default: cr_val[k] = 32'd0;
        endcase
      end
    end
  endgenerate

  // ---- branch resolution
  logic        br_slot, br_v, br_taken, br_jump, br_redir;
  uop_t        br_u;
  logic [31:0] br_pc, br_tgt_act, br_fall, br_a;
  logic        br_pred;
  assign br_slot = ~(evr[0] & e[0].u.br);
  assign br_u    = br_slot ? e[1].u : e[0].u;
  assign br_pc   = br_slot ? e[1].pc : e[0].pc;
  assign br_a    = br_slot ? fva[1] : fva[0];
  assign br_pred = br_slot ? e[1].pred : e[0].pred;
  assign br_v    = br_slot ? (evr[1] & e[1].u.br) : evr[0];
  assign br_jump = (br_u.bk == B_JMP) | (br_u.bk == B_JSR) | (br_u.bk == B_RTS) | (br_u.bk == B_BRAF) | (br_u.bk == B_BSRF) | (br_u.bk == B_RTE);
  always_comb begin
    case (br_u.bk)
      B_BT:    br_taken = t_f;
      B_BF:    br_taken = ~t_f;
      default: br_taken = 1'b1;
    endcase
    case (br_u.bk)
      B_JMP, B_JSR:   br_tgt_act = br_a;
      B_RTS:          br_tgt_act = pr_r;
      B_RTE:          br_tgt_act = spc;
      B_BRAF, B_BSRF: br_tgt_act = br_a + br_pc + 32'd4;
      default:        br_tgt_act = br_u.imm;
    endcase
    br_fall = br_pc + (br_u.dly ? 32'd4 : 32'd2);
  end
  logic        is_cond;
  assign is_cond  = (br_u.bk == B_BT) | (br_u.bk == B_BF);
  assign br_redir = br_v & br_u.br & (br_u.bk != B_TRAPA) & (br_jump | (is_cond & (br_taken != br_pred)));
  logic [31:0] re_tgt;
  assign re_v   = adv & ~x_start & br_redir;
  assign re_tgt = br_taken ? br_tgt_act : br_fall;
  assign ekill1 = re_v & ~br_slot & ~e[0].u.dly;       // wrong-path instruction paired behind a non-delayed branch
  assign ds_after_e = ds_pend & ~head_issued & br_u.dly;

  // ---- multiplier
  logic        mul_start;
  logic [3:0]  mul_kind;
  logic [31:0] mul_a, mul_b;
  logic        mul_wr_h, mul_wr_l;
  logic [31:0] mul_wd;
  logic        mul_slot;
  assign mul_slot  = ~(ev[0] & (e[0].u.mulk != MU_NONE));
  assign mul_kind  = mul_slot ? e[1].u.mulk : e[0].u.mulk;
  assign mul_a     = mul_slot ? fva[1] : fva[0];
  assign mul_b     = mul_slot ? fvb[1] : fvb[0];
  assign mul_start = adv & ~x_start & (mul_kind != MU_NONE) & (mul_slot ? ev[1] : ev[0]);
  sh4_mul mulu (.clk(clk), .rst(rst_any), .start(mul_start), .kind(mul_kind), .a(mul_a), .b(mul_b), .sbit(sr_s),
                .wr_h(mul_wr_h), .wr_l(mul_wr_l), .wdata(mul_wd), .mach(mach), .macl(macl), .busy(mul_busy));

  // ---- FPU
  logic        fp_go, fpu_st_en;
  logic [31:0] fpu_st_data, fpul_o, fpscr_o, fpu_exc_pc, fpu_cw_data;
  logic        fpu_ld_v; logic [4:0] fpu_ld_fn;
  logic        fpul_wr, fpscr_wr, fpu_t_we, fpu_t_val, fpu_exc_v, fpu_exc_ack;
  assign fp_go = ev[0] & e[0].u.fp & adv & ~x_start;
  always_comb begin
    fpu_ld_v = 1'b0; fpu_ld_fn = 5'd0; fpul_wr = 1'b0; fpscr_wr = 1'b0; fpu_cw_data = 32'd0;
    for (int k = 0; k < 2; k++) begin
      if (adv && ok[k] && m[k].fpl) begin fpu_ld_v = 1'b1; fpu_ld_fn = m[k].fn5; end
      if (adv && ok[k] && m[k].cw && m[k].cr == CR_FPUL)  begin fpul_wr  = 1'b1; fpu_cw_data = m[k].wdat; end
      if (adv && ok[k] && m[k].cw && m[k].cr == CR_FPSCR) begin fpscr_wr = 1'b1; fpu_cw_data = m[k].wdat; end
    end
  end
  sh4_fpu fpu (.clk(clk), .rst(rst_any), .flush(x_start),
               .go(fp_go), .g_fop(e[0].u.fop), .g_fn(e[0].u.fn), .g_fm(e[0].u.fm), .g_fvn(e[0].u.fvn), .g_fvm(e[0].u.fvm), .g_pc(e[0].pc),
               .st_data(fpu_st_data), .ld_v(fpu_ld_v), .ld_fn(fpu_ld_fn), .ld_data(ld_val),
               .fpul_wr(fpul_wr), .fpscr_wr(fpscr_wr), .cw_data(fpu_cw_data), .fpul_o(fpul_o), .fpscr_o(fpscr_o),
               .busy(fpu_busy), .tpend(fpu_tpend), .t_we(fpu_t_we), .t_val(fpu_t_val), .ser_needed(fpu_ser),
               .exc_v(fpu_exc_v), .exc_pc(fpu_exc_pc), .exc_ack(fpu_exc_ack));
  assign fp_sz = fpscr_o[20];
  logic fp_isds;
  always_ff @(posedge clk) if (fp_go) fp_isds <= e[0].isds;

  // ---- memory requests (read: E stage)
  logic ld_req_ok;
  assign ld_req_ok = ls_v & ls_u.is_ld & ~ls_aerr & ~ls_mem_int & ~x_start;
  assign dr_req  = ld_req_ok;
  assign dr_addr = ls_ea;
  assign dr_size = ls_u.sz;

  // ---- result ports
  logic        c_en  [4];
  logic [4:0]  c_idx [4];
  logic [31:0] c_dat [4];
  logic        c_ld  [4];
  logic        c_sl  [4];
  port_t       mp_n [2];
  logic        mpslot_n [2];
  always_comb begin
    for (int k = 0; k < 2; k++) begin
      logic [31:0] w0d;
      logic is_alu_k;
      is_alu_k = (alu_slot == (k == 1));
      if (is_memop(e[k].u))     w0d = ls_ptr;
      else if (e[k].u.is_alu)   w0d = alu_res;
      else if (e[k].u.is_mt)    w0d = mt_res[k];
      else if (e[k].u.crr)      w0d = cr_val[k];
      else                      w0d = 32'd0;
      // note: the pointer update belongs to the slot that owns the AGU
      c_en[2*k]    = ev[k] & e[k].u.wr0;
      c_idx[2*k]   = e[k].pw0;
      c_dat[2*k]   = w0d;
      c_ld[2*k]    = 1'b0;
      c_sl[2*k]    = (k == 1);
      c_en[2*k+1]  = ev[k] & e[k].u.wr1;
      c_idx[2*k+1] = e[k].pw1;
      c_dat[2*k+1] = 32'd0;
      c_ld[2*k+1]  = 1'b1;
      c_sl[2*k+1]  = (k == 1);
    end
    mp_n[0] = '0; mp_n[1] = '0; mpslot_n[0] = 1'b0; mpslot_n[1] = 1'b0;
    begin
      int n;
      n = 0;
      for (int c = 0; c < 4; c++) begin
        if (c_en[c]) begin
          if (n == 0) begin mp_n[0] = '{en: 1'b1, ld: c_ld[c], idx: c_idx[c], data: c_dat[c]}; mpslot_n[0] = c_sl[c]; n = 1; end
          else if (n == 1) begin mp_n[1] = '{en: 1'b1, ld: c_ld[c], idx: c_idx[c], data: c_dat[c]}; mpslot_n[1] = c_sl[c]; n = 2; end
        end
      end
    end
  end

  // ---- M bundles
  mbun_t m_n [2];
  always_comb begin
    for (int k = 0; k < 2; k++) begin
      uop_t u;
      logic memk, aerr_k;
      u = e[k].u;
      memk = (ls_slot == (k == 1)) & is_memop(u);
      aerr_k = memk & ls_aerr;
      m_n[k] = '0;
      m_n[k].v     = ev[k] & ~x_start;
      m_n[k].pc    = e[k].pc;
      m_n[k].isds  = e[k].isds;
      m_n[k].last  = e[k].last;
      m_n[k].exc   = e[k].exc | aerr_k;
      m_n[k].ecode = e[k].exc ? e[k].ecode : (u.is_st ? EX_ADERR_W : EX_ADERR_R);
      m_n[k].ea    = e[k].exc ? e[k].pc : ls_ea;
      m_n[k].trapa = u.trapa;
      m_n[k].tra   = u.tra;
      m_n[k].st    = memk & (u.is_st | u.mop == MO_OCBI | u.mop == MO_PREF);
      m_n[k].wdat    = u.crw ? fva[k] : st_data_l;
      m_n[k].st_be   = st_be_l;
      m_n[k].st_op   = u.is_st ? 3'd0 : (u.mop == MO_OCBI ? 3'd1 : 3'd2);
      m_n[k].mem_int = memk & ls_mem_int;
      m_n[k].ld      = memk & u.is_ld;
      m_n[k].ld_sz   = u.sz;
      m_n[k].ld_sx   = u.sx;
      m_n[k].fpl     = memk & u.fpl;
      m_n[k].fn5     = u.fn;
      m_n[k].t_we    = u.wr_t;
      m_n[k].t_val   = (alu_slot == (k == 1)) & u.is_alu ? alu_t : mt_t[k];
      m_n[k].mq_we   = u.wr_mq;
      m_n[k].m_val   = alu_m;
      m_n[k].q_val   = alu_q;
      m_n[k].cw      = u.crw;
      m_n[k].cr      = u.cr;
      m_n[k].wpr     = u.wpr;
      m_n[k].rte     = u.br & (u.bk == B_RTE);
      m_n[k].sets    = u.sets;
      m_n[k].clrs    = u.clrs;
      m_n[k].sleep   = u.sleep;
      m_n[k].ldtlb   = u.ldtlb;
      m_n[k].srw     = srw_of(u);
    end
  end

  // =====================================================================================
  //  M stage
  // =====================================================================================
  logic        ex_any [2];
  logic [1:0]  ok;
  logic        take0, take1;
  assign ex_any[0] = m[0].exc | m[0].trapa;
  assign ex_any[1] = m[1].exc | m[1].trapa;
  assign take0 = m[0].v & ex_any[0];
  assign take1 = m[1].v & ex_any[1] & ~take0 & ~(m[0].v & ex_any[0]);
  assign ok[0] = m[0].v & ~ex_any[0];
  assign ok[1] = m[1].v & ~ex_any[1] & ~(m[0].v & ex_any[0]);

  // d_wait: the memory system cannot take the load request in E or complete the access in M this cycle
  logic e_has_ld;
  assign e_has_ld = (evr[0] & e[0].u.is_ld) | (evr[1] & e[1].u.is_ld);
  assign frz = d_wait & (e_has_ld | (ok[0] & (m[0].ld | m[0].st) & ~m[0].mem_int) | (ok[1] & (m[1].ld | m[1].st) & ~m[1].mem_int));
  assign adv = ~frz;

  // on-chip control registers visible at 0xFF00_00xx (stage A: TEA, TRA, EXPEVT, INTEVT)
  logic [31:0] int_rdata;
  logic [31:0] mq_addr;
  logic        ld_slot_m;
  assign ld_slot_m = ~m[0].ld;
  assign mq_addr   = ld_slot_m ? m[1].ea : m[0].ea;
  always_comb begin
    case (mq_addr[7:2])
      6'h03:   int_rdata = reg_tea;        // 0xFF00000C
      6'h08:   int_rdata = reg_tra;        // 0xFF000020
      6'h09:   int_rdata = reg_expevt;     // 0xFF000024
      6'h0A:   int_rdata = reg_intevt;     // 0xFF000028
      default: int_rdata = 32'd0;
    endcase
  end

  // load data alignment
  logic [31:0] raw_ld, ld_val;
  logic [1:0]  ld_sz_m;
  logic        ld_sx_m, ld_int_m;
  always_comb begin
    ld_sz_m  = ld_slot_m ? m[1].ld_sz : m[0].ld_sz;
    ld_sx_m  = ld_slot_m ? m[1].ld_sx : m[0].ld_sx;
    ld_int_m = ld_slot_m ? m[1].mem_int : m[0].mem_int;
    raw_ld   = ld_int_m ? int_rdata : dr_data;
    case (ld_sz_m)
      2'd0: begin
        logic [7:0] b;
        b = raw_ld >> {mq_addr[1:0], 3'b000};
        ld_val = ld_sx_m ? {{24{b[7]}}, b} : {24'd0, b};
      end
      2'd1: begin
        logic [15:0] h;
        h = mq_addr[1] ? raw_ld[31:16] : raw_ld[15:0];
        if (big_endian) h = bswap16(h);
        ld_val = ld_sx_m ? {{16{h[15]}}, h} : {16'd0, h};
      end
      default: ld_val = big_endian ? bswap32(raw_ld) : raw_ld;
    endcase
  end

  // stores / maintenance presented to the memory system
  logic stw;
  assign stw     = ~(ok[0] & m[0].st & ~m[0].mem_int);
  assign dw_req  = (ok[0] & m[0].st & ~m[0].mem_int) | (ok[1] & m[1].st & ~m[1].mem_int);
  assign dw_addr = stw ? m[1].ea : m[0].ea;
  assign dw_data = stw ? m[1].wdat : m[0].wdat;
  assign dw_be   = stw ? m[1].st_be   : m[0].st_be;
  assign dw_op   = stw ? m[1].st_op   : m[0].st_op;

  // ports into S
  port_t sp_n [2];
  always_comb begin
    for (int j = 0; j < 2; j++) begin
      sp_n[j].en   = m_p[j].en & ok[m_pslot[j] ? 1 : 0];
      sp_n[j].ld   = 1'b0;
      sp_n[j].idx  = m_p[j].idx;
      sp_n[j].data = m_p[j].ld ? ld_val : m_p[j].data;
    end
  end

  // MACH / MACL moves
  logic [1:0] mac_w;
  always_comb begin
    mac_w = 2'b00; mul_wd = 32'd0;
    for (int k = 0; k < 2; k++)
      if (adv && ok[k] && m[k].cw) begin
        if (m[k].cr == CR_MACH) begin mac_w[1] = 1'b1; mul_wd = m[k].wdat; end
        if (m[k].cr == CR_MACL) begin mac_w[0] = 1'b1; mul_wd = m[k].wdat; end
      end
  end
  assign mul_wr_h = mac_w[1];
  assign mul_wr_l = mac_w[0];

  assign ret_n  = adv ? ({1'b0, ok[0] & m[0].last} + {1'b0, ok[1] & m[1].last}) : 2'd0;
  assign dbg_pc = d_pc;
  assign trc_v  = adv ? ok : 2'b00;
  assign trc_pc0 = m[0].pc;
  assign trc_pc1 = m[1].pc;

  // =====================================================================================
  //  exceptions and interrupts
  // =====================================================================================
  logic [1:0]  x_cnt;
  logic [1:0]  x_kind;            // 0 general exception, 1 interrupt, 2 reset because of an exception with BL = 1
  logic [11:0] x_code;
  logic [31:0] x_spcv, x_teav, x_offv;
  logic        x_has_tea, x_is_trapa, x_is_nmi;
  logic [7:0]  x_tra;
  logic        lvl_ok, irq_ok, irq_go, mexc, fpx_go;
  assign x_busy = (x_cnt != 2'd0);
  assign pipe_empty = ~e[0].v & ~e[1].v & ~m[0].v & ~m[1].v & ~s_p[0].en & ~s_p[1].en;
  assign lvl_ok = irq_req & (irq_lvl > sr_imask);
  assign irq_ok = sleep_q ? (nmi_req | lvl_ok) : ((nmi_req & (~sr_bl | nmi_bl_en)) | (lvl_ok & ~sr_bl));
  assign irq_hold = irq_ok & ~ds_pend & ~sq_act & ~ds_wait & ~x_busy;
  assign irq_go   = irq_hold & pipe_empty;
  assign mexc     = take0 | take1;
  assign fpx_go   = fpu_exc_v & ~x_busy & pipe_empty & ~mexc;
  assign fpu_exc_ack = x_start & fpx_go;
  assign x_start  = adv & ~x_busy & (mexc | fpx_go | irq_go);
  assign x_fire   = (x_cnt == 2'd1) & adv;
  assign sleeping = sleep_q;

  logic [31:0] x_vec;
  assign x_vec = (x_kind == 2'd2) ? 32'hA000_0000 : (vbr + x_offv);
  assign x_tgt = x_vec;
  assign irq_ack     = x_fire & (x_kind == 2'd1);
  assign irq_ack_nmi = x_fire & (x_kind == 2'd1) & x_is_nmi;

  // =====================================================================================
  //  fetch queue control
  // =====================================================================================
  logic        fe_redir, keep_n, tgt_fault, credit, iaerr_seq, pz_seq, resp_ok;
  logic [31:0] tgt_f;
  logic [3:0]  qh_n;
  logic [2:0]  off_r, enq_n;
  logic        pzw;
  logic [15:0] hw [4];
  assign fe_redir  = x_fire | re_v | rd_v;
  assign tgt_f     = x_fire ? x_tgt : re_v ? re_tgt : rd_tgt;
  assign keep_n    = x_fire ? 1'b0 : re_v ? ds_after_e : ds_after_d;
  assign tgt_fault = ~x_fire & (tgt_f[0] | (~sr_md & tgt_f[31]));
  assign credit    = ({1'b0, qc} + {1'b0, f_infl, 2'b00} + 6'd4) <= 6'd16;
  assign iaerr_seq = ~sr_md & fa[28];
  assign pz_seq    = ~f_halt & credit & iaerr_seq & (f_infl == 3'd0);   // (a redirect in the same cycle wins in the always_ff)
  // The request depends on registered state only; a request issued in the cycle of a redirect carries the
  // old epoch tag and its response is dropped.
  assign if_req    = ~f_halt & credit & ~iaerr_seq;
  assign if_addr   = {fa, 3'b000};
  assign if_tag    = {1'b0, f_off};
  assign resp_ok   = if_rvalid & (f_stale == 3'd0) & ~x_start;
  assign f_infl_n  = f_infl + {2'b00, (if_req & if_ready)} - {2'b00, if_rvalid};
  assign off_r     = {1'b0, if_rtag[1:0]};
  assign enq_n     = resp_ok ? (3'd4 - off_r) : 3'd0;
  assign qh_n      = qh + {2'b00, nb};
  assign pzw       = pz_pend | pz_seq;
  always_comb begin
    for (int j = 0; j < 4; j++)
      hw[j] = big_endian ? bswap16(if_rdata[16*j +: 16]) : if_rdata[16*j +: 16];
  end

  // =====================================================================================
  //  sequential state
  // =====================================================================================
  always_ff @(posedge clk) begin
    // ------------------------------------------------------------------ reset
    if (rst_any) begin
      for (int k = 0; k < 2; k++) begin
        e[k] <= '0; m[k] <= '0; m_p[k] <= '0; s_p[k] <= '0; m_pslot[k] <= 1'b0;
      end
      sr_md <= 1'b1; sr_rb <= 1'b1; sr_bl <= 1'b1; sr_fd <= 1'b0; sr_imask <= 4'hF;
      sr_m <= 1'b0; sr_q <= 1'b0; sr_s <= 1'b0; sr_t <= 1'b0;
      vbr <= 32'd0;
      reg_expevt <= rst_n ? 32'h20 : 32'h0;
      fa <= 29'(32'hA000_0000 >> 3); f_off <= 2'd0; f_halt <= 1'b0; f_infl <= 3'd0; f_stale <= 3'd0;
      qh <= 4'd0; qt <= 4'd0; qc <= 5'd0;
      d_pc <= 32'hA000_0000;
      ds_pend <= 1'b0; ds_wait <= 1'b0; sq_act <= 1'b0; sq_step <= 3'd0;
      sleep_q <= 1'b0; x_cnt <= 2'd0; rst_cnt <= 2'd0; e_kill <= 1'b0; pz_pend <= 1'b0; fp_ser_act <= 1'b0;
    end else begin
      // ------------------------------------------------------------------ E / M / S registers
      if (adv) begin
        for (int k = 0; k < 2; k++) begin
          e[k]   <= x_start ? '0 : e_n[k];
          m[k]   <= m_n[k];
          m_p[k] <= mp_n[k];
          m_pslot[k] <= mpslot_n[k];
          s_p[k] <= sp_n[k];
        end
        if (x_start) begin
          // younger instructions are discarded: nothing moves into M, older ones in M finish
          for (int k = 0; k < 2; k++) begin m[k] <= '0; m_p[k] <= '0; end
        end
      end

      // ------------------------------------------------------------------ commit (M stage)
      if (adv) begin
        for (int k = 0; k < 2; k++) begin
          if (ok[k]) begin
            if (m[k].t_we) sr_t <= m[k].t_val;
            if (m[k].mq_we) begin sr_m <= m[k].m_val; sr_q <= m[k].q_val; end
            if (m[k].clrs) sr_s <= 1'b0;
            if (m[k].sets) sr_s <= 1'b1;
            if (m[k].wpr)  pr_r <= (m[k].pc + 32'd4);
            if (m[k].rte) begin
              sr_md <= ssr[30]; sr_rb <= ssr[29]; sr_bl <= ssr[28]; sr_fd <= ssr[15];
              sr_m <= ssr[9]; sr_q <= ssr[8]; sr_imask <= ssr[7:4]; sr_s <= ssr[1]; sr_t <= ssr[0];
            end
            if (m[k].cw) begin
              case (m[k].cr)
                CR_SR: begin
                  sr_md <= m[k].wdat[30]; sr_rb <= m[k].wdat[29]; sr_bl <= m[k].wdat[28];
                  sr_fd <= m[k].wdat[15]; sr_m <= m[k].wdat[9]; sr_q <= m[k].wdat[8];
                  sr_imask <= m[k].wdat[7:4]; sr_s <= m[k].wdat[1]; sr_t <= m[k].wdat[0];
                end
                CR_GBR: gbr <= m[k].wdat;
                CR_VBR: vbr <= m[k].wdat;
                CR_SSR: ssr <= m[k].wdat;
                CR_SPC: spc <= m[k].wdat;
                CR_DBR: dbr <= m[k].wdat;
                CR_PR:  pr_r <= m[k].wdat;
                default: ;
              endcase
            end
            if (m[k].sleep) sleep_q <= 1'b1;
            // on-chip register writes
            if (m[k].st && m[k].mem_int) begin
              case (m[k].ea[7:2])
                6'h03: reg_tea    <= m[k].wdat;
                6'h08: reg_tra    <= m[k].wdat;
                6'h09: reg_expevt <= m[k].wdat;
                6'h0A: reg_intevt <= m[k].wdat;
                default: ;
              endcase
            end
          end
        end
      end

      // ------------------------------------------------------------------ exception sequence
      if (x_start) begin
        x_cnt <= 2'd2;
        sleep_q <= 1'b0;
        if (mexc) begin
          logic [31:0] pc_x; logic [11:0] code_x; logic is_tr; logic [7:0] tra_x; logic isds_x; logic [31:0] tea_x;
          pc_x   = take0 ? m[0].pc : m[1].pc;
          code_x = take0 ? m[0].ecode : m[1].ecode;
          is_tr  = take0 ? m[0].trapa : m[1].trapa;
          tra_x  = take0 ? m[0].tra : m[1].tra;
          isds_x = take0 ? m[0].isds : m[1].isds;
          tea_x  = take0 ? m[0].ea : m[1].ea;
          x_kind <= sr_bl ? 2'd2 : 2'd0;
          x_code <= is_tr ? EX_TRAPA : code_x;
          x_is_trapa <= is_tr; x_tra <= tra_x;
          x_spcv <= is_tr ? (pc_x + 32'd2) : isds_x ? (pc_x - 32'd2) : pc_x;
          x_has_tea <= ~is_tr & (code_x == EX_ADERR_R || code_x == EX_ADERR_W);
          x_teav <= tea_x;
          x_offv <= 32'h100;
          x_is_nmi <= 1'b0;
        end else if (fpx_go) begin
          x_kind <= sr_bl ? 2'd2 : 2'd0;
          x_code <= EX_FPU; x_is_trapa <= 1'b0; x_tra <= 8'd0; x_has_tea <= 1'b0; x_teav <= 32'd0; x_offv <= 32'h100; x_is_nmi <= 1'b0;
          x_spcv <= fp_isds ? (fpu_exc_pc - 32'd2) : fpu_exc_pc;
        end else begin
          x_kind <= 2'd1;
          x_is_nmi <= nmi_req & (~sr_bl | nmi_bl_en);
          x_code <= (nmi_req & (~sr_bl | nmi_bl_en) | (sleep_q & nmi_req)) ? EX_NMI : irq_code;
          x_is_nmi <= nmi_req;
          x_spcv <= d_pc;
          x_has_tea <= 1'b0; x_is_trapa <= 1'b0; x_tra <= 8'd0; x_teav <= 32'd0;
          x_offv <= 32'h600;
        end
      end else if (x_busy && adv) begin
        x_cnt <= x_cnt - 2'd1;
      end
      if (x_fire) begin
        case (x_kind)
          2'd0, 2'd1: begin
            spc <= x_spcv; ssr <= sr_val; sgr <= r15_rf;
            if (x_kind == 2'd0) reg_expevt <= {20'd0, x_code}; else reg_intevt <= {20'd0, x_code};
            if (x_has_tea) reg_tea <= x_teav;
            if (x_is_trapa) reg_tra <= {22'd0, x_tra, 2'b00};
            sr_md <= 1'b1; sr_rb <= 1'b1; sr_bl <= 1'b1;
          end
          default: begin   // exception while SR.BL = 1: manual reset state
            reg_expevt <= 32'h20;
            sr_md <= 1'b1; sr_rb <= 1'b1; sr_bl <= 1'b1; sr_fd <= 1'b0; sr_imask <= 4'hF; vbr <= 32'd0;
          end
        endcase
      end

      // ------------------------------------------------------------------ decode-side state
      if (adv) e_kill <= re_v & ~ds_pend & ~x_start;
      if (x_start || x_fire) begin
        ds_pend <= 1'b0; ds_wait <= 1'b0; sq_act <= 1'b0; sq_step <= 3'd0;
      end else begin
        if (re_v && !ds_pend) begin
          sq_act <= 1'b0; sq_step <= 3'd0;           // whatever D issued in this cycle is wrong path (killed in E)
        end else if (issue0 && u0_is_seq) begin
          if (sq_last0) begin sq_act <= 1'b0; sq_step <= 3'd0; end
          else begin sq_act <= 1'b1; sq_step <= sq_act ? sq_step + 3'd1 : 3'd1; end
        end
        if (re_v)                              ds_pend <= ds_after_e;
        else if (br_dly_iss && !ds_in_group)   ds_pend <= 1'b1;
        else if (head_issued)                  ds_pend <= 1'b0;
        if (fe_redir && keep_n) begin ds_wait <= 1'b1; pc_after_ds <= tgt_f; end
        else if (head_issued && ds_wait) ds_wait <= 1'b0;
      end

      if (fpu_t_we) sr_t <= fpu_t_val;
      if (issue0 && u0.fe && fpu_ser && !e0_exc) fp_ser_act <= 1'b1;
      else if (!fpu_busy && !e_fplong && !m_fplong) fp_ser_act <= 1'b0;

      // d_pc
      if (x_fire)          d_pc <= x_tgt;
      else if (x_start)    d_pc <= d_pc;
      else if (fe_redir)   d_pc <= keep_n ? (d_pc + {29'd0, nb, 1'b0}) : tgt_f;
      else if (head_issued && ds_wait) d_pc <= pc_after_ds;
      else                 d_pc <= d_pc + {29'd0, nb, 1'b0};

      // ------------------------------------------------------------------ fetch unit
      f_infl <= f_infl_n;
      if (x_start || (fe_redir && !x_fire)) f_stale <= f_infl_n;            // everything in flight belongs to the old stream
      else if (if_rvalid && f_stale != 3'd0) f_stale <= f_stale - 3'd1;
      if (x_start) begin
        f_halt <= 1'b1; pz_pend <= 1'b0;
        qc <= 5'd0; qt <= qh; qh <= qh;
      end else begin
        if (fe_redir) begin
          f_halt <= tgt_fault; pz_pend <= tgt_fault;      // a fault on the target is queued next cycle as a poisoned entry
          fa <= tgt_f[31:3]; f_off <= tgt_f[2:1];
          qh <= qh_n;
          qc <= {4'd0, keep_n};
          qt <= qh_n + {3'b000, keep_n};
        end else begin
          if (if_req && if_ready) begin fa <= fa + 29'd1; f_off <= 2'd0; end
          qh <= qh_n;
          qc <= qc - {3'b000, nb} + {2'b00, enq_n} + {4'd0, pzw};
          qt <= qt + {1'b0, enq_n} + {3'b000, pzw};
          if (pz_pend) pz_pend <= 1'b0;
          if (pz_seq) f_halt <= 1'b1;
        end
        // queue writes do not depend on the redirect decision: after a redirect they land beyond the new tail
        if (resp_ok) begin
          for (int j = 0; j < 4; j++)
            if (j >= off_r) begin
              q_h[qt + 4'(j) - 4'(off_r)]  <= hw[j];
              q_pz[qt + 4'(j) - 4'(off_r)] <= 1'b0;
            end
        end
        if (pzw) begin q_h[qt] <= 16'd0; q_pz[qt] <= 1'b1; end
      end
    end
  end

endmodule
