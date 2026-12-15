// Incremental 200 MHz SH-4 integer core. Step 2: fetch (bu2_ifq) -> decode A (match lines) -> decode B (control registers) -> RR (bu2_rr) -> X (bu2_x) -> M1 -> M2 (register write).
// No branches, no memory, no T bit yet: straight-line code of MOV #imm / MOV / ADD / SUB / AND / OR / XOR / NOT / NOP.
module bu2_core
  import bu2_pkg::*;
#(parameter int ISETB = 8, parameter logic [31:0] RESET_PC = 32'hA0000000, parameter bit RESET_MD = 1'b1, parameter bit RESET_RB = 1'b0, parameter bit RESET_BL = 1'b0) (
  input  logic        clk, rst,
  output logic        rd_req, output logic [28:0] rd_addr, input logic rd_ready, rd_valid, input logic [63:0] rd_data, input logic rd_last,
  output logic        wb_we, output logic [4:0] wb_wi, output logic [31:0] wb_wd,
  output logic        dd_req, dd_single, output logic [31:0] dd_addr, input logic dd_ready, dd_valid, input logic [31:0] dd_data, input logic dd_last,        // data cache line fill bus (8 words)
  output logic        wr_req, output logic [31:0] wr_addr, wr_data, output logic [1:0] wr_size, input logic wr_ready, input logic halt,       // write bus; halt: simulation only (stop issuing) (write buffer)
  input  logic        irq_req, nmi_req, input logic [3:0] irq_lvl, input logic [11:0] irq_code, output logic irq_ack,       // interrupts (level, INTEVT code): taken at an instruction boundary when SR.BL = 0 and level > IMASK (NMI: always)
  output logic        u_unk_o, sleeping, input logic ext_v, ext_all, input logic [8:0] ext_idx, output logic ext_ack, input logic oc_flip, output logic isw_busy_o, input logic sn_v, input logic [23:0] sn_a,       // data cache invalidate requests from the bus side
  
  output logic [11:0] o_expevt, o_intevt, output logic [7:0] o_tra, output logic [31:0] o_tea,       // the exception registers of the P4 window (read by the bus side)
  output logic        fpc_v, output logic [15:0] fpc_ir, output logic [31:0] fpc_d, input logic fpc_rdy       // the FPU command port (commands in program order: FP operations, LDS ...,FPUL / FPSCR, the loaded word of an FMOV load, the command of an FMOV store); fpc_rdy: the coprocessor's FIFO has room for more
`ifdef BU2_DBG
  , output logic dbg_ret, output logic [31:0] dbg_pc, output logic dbg_redir, output logic [31:0] dbg_rpc, dbg_pr0, output logic [31:0] dbg_sn_r, dbg_sn_w, output logic [31:0] dbg_a, dbg_b, dbg_u, output logic [5:0] dbg_fl
`endif
);
  // reset: registered copies, one per block (the reset input of a block has 100+ loads)
  (* dont_merge, preserve *) logic [3:0] rst_c;
  always_ff @(posedge clk) rst_c <= {4{rst}};
  logic [4:0]  redir_vv; logic [31:0] redir_pc;                 // from RR (taken branches)
  logic        wb_vbr; logic        br_ev; logic [31:0] m4_wdq; logic u_spec; logic        u_pt, u_pk, dq_v, dq_pt, dq_pk, bt_we, bt_v; logic [2:0] bt_kind; logic ptq_pop; logic [30:0] ptq_hd; logic [31:1] bt_pc, bt_tgt; logic [15:0] dq_ir, dq_irf, dq_irg, dq_irh, dq_ir1, dq_ir2, dq_ir3; logic [31:0] dq_pc;
  logic        stall_q; logic [8:0] stall_c; logic ep_i, ic_flip, isw_busy;
  bu2_ifq #(.ISETB(ISETB), .RESET_PC(RESET_PC)) u_if (.clk, .rst(rst_c[0]), .redir_vv, .redir_pc, .dq_v, .dq_pt, .dq_pk, .dq_ir, .dq_irf, .dq_irg, .dq_irh, .dq_ir1, .dq_ir2, .dq_ir3, .dq_pc, .bt_we, .bt_v, .bt_kind, .bt_pc, .bt_tgt, .ptq_pop, .ptq_hd, .dq_pop(~stall_c[0]), .sn_v, .sn_a, .ep_i, .ic_flip, .isw_busy, .rd_req, .rd_addr, .rd_ready, .rd_valid, .rd_data, .rd_last);
  logic u_n6, u_n5, u_n4, u_s5, u_s4, u_s3, u_s2, u_s1, u_n2, u_inh, u_cws, u_cwl, d_ws, d_wl, x_ws, x_wl, m1_ws, m1_wl, m2_ws, m2_wl; logic [5:0] u_sa, u_sb, u_sc; logic [31:0] m4_wd;
  logic        u_v, u_ua, u_ub, u_w0, u_late, u_bimm, u_wt, u_rt, u_unk, u_adja, u_adjb, u_m1a, u_m1b, u_pw5, u_pw4, u_pw3, u_rw4, u_rw3, u_rw2, u_rw1, u_ld, u_pcimm, u_seq, u_seqc, u_sec, seq_nxo, d_ld, x_w0, x_ld, x_ldv, d_w0, d_wt, sr_t, d_st, sr_tb, u_m2a, u_m2b, u_m3a, u_m3b, u_m2c, u_m3c, m1_w0, m1_ldf, u_br, u_bt, u_bf, u_dly, u_wpr, u_ind, u_rts, u_brf, u_uc, u_st, u_adjc, u_m1c; logic [31:0] u_tgt, u_pc4, u_immg; logic [1:0] u_sz; logic [4:0] u_rc; logic [4:0] d_w0i, x_w0i, m1_w0i, m2_w0i; logic m2_w0; logic [31:0] m3_r_o, m4_nx; logic [13:0] m3_ri_w, m4_nxi; logic [31:0] m3_rB_w, m4_nxB; logic [4:0] u_ra, u_rb, u_w0i; logic [31:0] u_imm; logic [XCW-1:0] u_xc; logic [bu2_pkg::TSW-1:0] u_ts;
  bu2_dec dec (.rbk(sr_rbk), .md(sr_md), .fd(sr_fd), .fsz(fp_sz), .fser(fp_ser), .u_flt, .u_trap, .u_nsl, .clk, .rst(rst_c[1]), .adv_a(~stall_c[1]), .adv_b(~stall_c[1]), .adv_c(~stall_c[2]), .adv_cn(~stall_c[8]), .adv_cd(~stall_c[6]), .adv_cc(~stall_c[7]), .flush(flush_dec), .ir(dq_ir), .irf(dq_irf), .irg(dq_irg), .irh(dq_irh), .ir1(dq_ir1), .ir2(dq_ir2), .ir3(dq_ir3), .ir_pt(dq_pt), .ir_pk(dq_pk), .ir_v(dq_v), .ir_pc(dq_pc[31:1]), .*);
  assign u_unk_o = u_unk;
  logic        x_st; logic [1:0] x_sz; logic [31:0] opc; logic dc_m4_hw;
  logic        x_v, x_cin; logic [31:0] opa_o, opb_o, opa_h, opa_p, opb_p; logic [31:0] opa, opb, m1_r, m1_s, m1_o, m1_sb, m1_ob, m1_hb, m1_pb; logic m1_add; logic [XCW-1:0] x_xc;
  logic        t_c, o_ax31, o_bx31, o_a31, o_a0, alo1; logic [3:0] eqb, tstb, azb; logic [31:0] m1_h, m1_p;
  logic [31:0] mul_lo, mul_hi; logic [1:0] mul_sl, mul_sh;
  logic m3_isl; logic sr_q, sr_m, x_qs, flush_dec, sr_rbk, sr_md, sr_fd, sr_bl, sr_s, m4_ser, m3_ser, m4_fv, u_flt, u_trap, u_nsl, u_fd, fp_sz, fp_ser; logic [4:0] u_fi; logic [7:0] m3_t8; logic [3:0] m4_fc; logic ae_r, ae_w, irq_ok; logic [31:0] tea, vec6_q; logic [11:0] intevt; logic [7:0] m4_t8; logic [31:0] vec_q, m4_rpc2_c, inj_val, m4_rpc; logic [4:0] inj_idx; logic [31:0] vbr_q; logic [3:0] sr_im; logic [31:0] sr_img;
  (* dont_merge, preserve *) logic [3:0] hold_q;       // the front end holds (four copies: the stall cones)
  bu2_rr rr (.u_seq_i(u_seq), .m4_hw(dc_m4_hw), .sr_s_i(sr_s), .inj_we, .inj_wi, .inj_wd, .u_pt, .u_pk, .u_brf, .ptq_hd, .ptq_pop_o(ptq_pop), .bt_kind_o(bt_kind), .u_spec, .br_ev, .m4_wdq, .bt_we_o(bt_we), .bt_v_o(bt_v), .bt_pc_o(bt_pc), .bt_tgt_o(bt_tgt), .irq_ok, .vec6_q, .ae_r, .ae_w, .opa_o, .opb_o, .opa_h, .opa_p, .opb_p, .sr_img, .m4_ser, .m3_ser, .u_flt, .u_trap, .u_nsl, .vec_q, .m4_fv, .m3_isl_o(m3_isl), .m4_fc, .u_imm8((u_xc[XC_FPS] | u_xc[XC_FPL]) ? {3'b000, u_fi} : u_imm[7:0]), .u_fd, .m3_t8_o(m3_t8), .m4_t8, .m4_rpc2_o(m4_rpc2_c), .sr_q, .sr_m, .x_qs, .mul_lo, .mul_hi, .mul_sl, .mul_sh, .sqr(miss_c[4]), .sqv(miss_c[5]), .sqb(miss_c[6]), .halt, .x_ia, .x_ib, .ldc_i(ldc_o[1]), .hit_i(hit_o), .sq, .sqp(miss_c[3:0]), .sqx, .u_pc(rc_pc), .m4_rpc_o(m4_rpc), .seq_nx(seq_nxo), .u_uc, .u_st, .u_sz, .u_rc, .x_st, .x_sz, .opc, .clk, .rst(rst_c[2]), .flush_dec, .redir_vv, .redir_pc, .u_br, .u_bt, .u_bf, .u_dly, .u_wpr, .u_ind, .u_rts, .u_tgt, .u_pc4, .hold(hold_q), .stall_q, .stall_c, .u_v, .u_ua, .u_ub, .u_w0, .u_bimm, .u_n6, .u_n5, .u_n4, .u_s5, .u_s4, .u_s3, .u_s2, .u_s1, .u_ld, .u_pcimm, .u_sec, .u_wt, .u_ts, .d_w0_o(d_w0), .d_wt_o(d_wt), .d_ld_o(d_ld), .x_w0_o(x_w0), .x_ld_o(x_ld), .x_w0i_o(x_w0i), .m1_w0_o(m1_w0), .m1_ld_o(m1_ldf), .m1_w0i_o(m1_w0i), .x_ldv, .d_st_o(d_st), .m2_w0_o(m2_w0), .m2_w0i_o(m2_w0i), .m3_r_o, .m4_nx, .m4_nxi, .m4_nxB, .m3_rB_o(m3_rB_w), .m3_ri_o(m3_ri_w), .fill8_r, .fill16_r, .d_w0i_o(d_w0i), .sr_t, .sr_tb, .x_wt, .x_ts, .u_ra, .u_rb, .u_w0i, .u_imm, .u_immg, .u_xc, .m1_s, .m1_o, .m1_h, .m1_p, .m1_sb, .m1_ob, .m1_hb, .m1_pb, .m1_add, .m1_r, .x_v, .opa, .opb, .x_cin, .x_xc, .wb_we, .wb_wi, .wb_wd, .wb_vbr, .m4_wd, .u_n2, .u_inh, .u_cws, .u_cwl, .u_sa, .u_sb, .u_sc, .d_ws_o(d_ws), .d_wl_o(d_wl), .x_ws_o(x_ws), .x_wl_o(x_wl), .m1_ws_o(m1_ws), .m1_wl_o(m1_wl), .m2_ws_o(m2_ws), .m2_wl_o(m2_wl));
  logic x_wt, m1_wt, m2_wt, m3_wt; logic [bu2_pkg::TSW-1:0] x_ts;
  bu2_tflag #(.RESET_MD(RESET_MD), .RESET_RB(RESET_RB), .RESET_BL(RESET_BL)) tf (.m4_sd(m4_wdq), .fsz(fp_sz), .fser(fp_ser), .lm4(ldc_o[1] & ~hit_o), .fv4(m4_fv), .exc_set(exc_ev),.m4_data(m4_wd), .rbk(sr_rbk), .md(sr_md), .fd(sr_fd), .bl(sr_bl), .s_o(sr_s), .imask(sr_im), .sr_img, .m4_ser, .m3_ser, .sl3(m3_isl), .ser_dyn(m2_ccrx), .x_qs, .sr_q, .sr_m, .clk, .rst(rst_c[3]), .x_wt, .x_ts, .t_c, .o_ax31, .o_bx31, .o_a31, .o_a0, .alo1, .eqb, .tstb, .azb, .s31(m1_s[31]), .sr_t, .sr_tb, .sq(sqk[1]), .m1_wt_o(m1_wt), .m2_wt_o(m2_wt), .m3_wt_o(m3_wt));
  bu2_x  alu (.sr_img, .clk, .a(opa), .b(opb), .ao(opa_o), .bo(opb_o), .ah(opa_h), .ap(opa_p), .bp(opb_p), .cin(x_cin), .t_in(sr_t), .xc(x_xc), .res_s(m1_s), .res_o(m1_o), .res_h(m1_h), .res_p(m1_p), .res_sb(m1_sb), .res_ob(m1_ob), .res_hb(m1_hb), .res_pb(m1_pb), .*);
  // loads: the data cache (bu2_dc): index adders on the operand registers of X, the aligned word is merged into the result pipeline in M3 (write at the end of M4)
  logic fill8_r, fill16_r, m4_st_o;
  logic [4:0][13:0] x_ia, x_ib;
  logic wb_full, wb_empty, wbf_nx, st_blk, st_cmd, st_nowb, st_ldf, m3_cmdonly, m3_cmd; logic [15:0] st_ir;
  logic [2:0] m3_missc; logic m2_ccrx, m3_oci, m4_oci, m3_ici, m4_ici; logic m3_miss, st_busy, miss_q, sq; (* dont_merge, preserve *) logic [3:0] sqx; logic [2:0] sqw_cnt; logic wend; logic hit_o; logic [1:0] ldc_o; logic [31:0] m4_addr; logic f_dwe, f_twe, dc_busy; logic [3:0] f_dwe_c; logic [11:0] f_dwa; logic [31:0] f_dwd; logic [8:0] f_twa; logic [16:0] f_twd;
  logic st_v, st_cop, oc_ev, ev2, slp, m4_sl, m1_st, miss_inv, miss_uc, m4_uc, uc_done, tok_clr; logic [11:0] uc_i; logic [31:0] st_addr, st_data; logic [1:0] st_size;
  (* dont_merge, preserve *) logic [6:0] miss_c;                                   // copies of miss_q (squash: about 60 loads): [0] RR, [1] RR flags / redirect, [2] cache + T, [3] fill
  wire [3:0] sqk = miss_c[3:0] | sqx | {4{br_ev}};      // the kill window (the consumers' LUTs absorb the OR)
  wire ser_ev = m4_ser & ~sqk[0];                                                  // a serializing micro-op (SR write) is in M4: squash behind it, refetch at the next instruction
  // exceptions: a faulting micro-op in M4 (illegal / privileged instruction, TRAPA, illegal in a delay slot): squash behind it like behind a load that missed, set SR (MD RB BL),
  // refetch at VBR + 0x100 and enter SPC / SSR through two synthetic micro-ops (decoder injection) once the front is flushed
  wire exc_ev = m4_fv & ~sqk[0];
  logic [3:0] fcq; logic [7:0] t8q;
  // (private enable cones of the 32-bit capture registers SPC / SSR: each with its own copy of the kill window)
  (* keep *) wire exc_spc = ~sqk[1] & m4_fv;
  (* keep *) wire exc_ssr = m4_fv & ~sqk[2];
  logic [4:0] vlo, vlo6; logic [19:0] vup, vup1; logic [7:0] vrest; logic [11:0] expevt; logic [7:0] tra; logic [31:0] spc_cap, ssr_cap; logic [3:0] inj_c; logic inj_s3, inj_s2; logic inj_we; logic [4:0] inj_wi; logic [31:0] inj_wd; logic exc_q;
  logic nmi_q; logic [11:0] irqc_q;
  (* keep *) wire [3:0] spc_s1, spc_s2;      // one private select cone per byte of spc_cap (32 loads on one LUT output were a critical net)
  assign spc_s1[0] = (m4_fc == 4'd3) | ((m4_fc == 4'd6) & m4_sl); assign spc_s1[1] = ((m4_fc == 4'd6) & m4_sl) | (m4_fc == 4'd3); assign spc_s1[2] = (m4_sl & (m4_fc == 4'd6)) | (m4_fc == 4'd3); assign spc_s1[3] = (m4_fc == 4'd3) | (m4_sl & (m4_fc == 4'd6));
  assign spc_s2[0] = (m4_fc == 4'd7); assign spc_s2[1] = (4'd7 == m4_fc); assign spc_s2[2] = (m4_fc[2:0] == 3'd7) & ~m4_fc[3]; assign spc_s2[3] = ~m4_fc[3] & (&m4_fc[2:0]);
  always_ff @(posedge clk) begin
    vlo <= {1'b0, vbr_q[11:8]} + 5'd1; vlo6 <= {1'b0, vbr_q[11:8]} + 5'd6; vup <= vbr_q[31:12]; vup1 <= vbr_q[31:12] + 20'd1; vrest <= vbr_q[7:0];
    vec_q <= {vlo[4] ? vup1 : vup, vlo[3:0], vrest}; vec6_q <= {vlo6[4] ? vup1 : vup, vlo6[3:0], vrest};      // (VBR + 0x100 / + 0x600 in registered steps: VBR changes rarely, an exception follows a write by many clocks)
    irq_ok <= ~sr_bl & ((irq_req & (irq_lvl > sr_im)) | nmi_req);      // (a register: the decision of the instruction that issues next)
    irq_ack <= exc_ev & (m4_fc == 4'd6);
    exc_q <= exc_ev;
    if (wb_vbr) vbr_q <= wb_wd;
    if (exc_q) begin if (fcq != 4'd6) expevt <= (fcq == 4'd8) ? 12'h800 : (fcq == 4'd9) ? 12'h820 : (fcq == 4'd10) ? 12'h120 : (fcq == 4'd1) ? 12'h180 : (fcq == 4'd2) ? 12'h1A0 : ((fcq == 3'd4) | (fcq == 3'd7)) ? 12'h0E0 : (fcq == 3'd5) ? 12'h100 : 12'h160; if (fcq == 3'd6) intevt <= nmi_q ? 12'h1C0 : irqc_q; end      // (EXPEVT / INTEVT one clock after the event from registered copies, like TEA / TRA: the event cone is not an enable of 24 more flops)
    fcq <= m4_fc; t8q <= m4_t8; nmi_q <= nmi_req; irqc_q <= irq_code;
    if (exc_q & ~fcq[3] & fcq[2] & ~(fcq[1] & ~fcq[0])) tea <= m5_addr;                    // (TEA and TRA one clock later from registered copies: the event cone is not an enable of 40 flops)
    if (exc_q & (fcq == 4'd3)) tra <= t8q;
    for (int g = 0; g < 4; g++) if (exc_spc) spc_cap[8*g +: 8] <= spc_s1[g] ? m4_rpc2_c[8*g +: 8] : spc_s2[g] ? m4_addr[8*g +: 8] : m4_rpc[8*g +: 8];
    if (exc_ssr) ssr_cap <= sr_img;
    if (rst_c[0]) begin vbr_q <= 32'd0; inj_c <= 4'd0; expevt <= 12'h020; end
    else begin
      if (exc_q) inj_c <= 4'd8; else if (inj_c != 4'd0) inj_c <= inj_c - 4'd1;       // (SPC and SSR are written into the register file by the exception FSM when the pipeline is drained: no micro-ops are injected)
    end
    inj_s3 <= (inj_c == 4'd4) & ~exc_q & ~rst_c[0]; inj_s2 <= inj_s3 & ~exc_q & ~rst_c[0];           // (inj_c == 3 / == 2 as registers: the counter is deterministic)
    inj_we <= inj_s3 | inj_s2; inj_wi <= inj_s3 ? 5'd30 : 5'd29; inj_wd <= inj_s3 ? spc_cap : ssr_cap;
  end
  assign sleeping = slp;
  // data cache epoch: a CCR write with OCI (found by its address in M1, serializing like an SR write: the micro-ops behind it are refetched) flips the epoch at M4; oc_inv (from outside) flips it at once.
  // The lines of the old epoch are invalid; the sweep (ext request to the fill FSM) clears them before the next flip can happen (a second flip replays its CCR write until then)
  logic ep_d, swp_p, ext_ack_f, ext_v_c, ext_all_c, flip_dq, icflip_q; wire ic_flip_d = m4_ici & ~sqk[0] & ~m4_fv; assign isw_busy_o = isw_busy;
  always_ff @(posedge clk) begin icflip_q <= ic_flip_d | oc_flip; if (rst_c[3]) ep_i <= 1'b0; else if (icflip_q) ep_i <= ~ep_i; end       // (the flips are registered: the cones of the kill window do not reach the sweep counters; the refetch behind the serializing store is later than the flip)
  assign ic_flip = icflip_q; wire flip_d = m4_oci & ~sqk[0] & ~m4_fv;
  always_ff @(posedge clk) begin
    if (rst_c[3]) begin ep_d <= 1'b0; swp_p <= 1'b0; end
    else begin
      flip_dq <= flip_d | oc_flip;
      if (flip_dq) ep_d <= ~ep_d;
      if (flip_dq) swp_p <= 1'b1; else if (ext_ack_f) swp_p <= 1'b0;
    end
  end
`ifdef BU2_TOPDBG
  logic md_d; integer cyc2 = 0; always @(posedge clk) begin cyc2 <= cyc2 + 1; if (flip_d | oc_flip) $display("FLIP %0d flip_d=%b oc_flip=%b ep_d=%b", cyc2, flip_d, oc_flip, ep_d); if (m3_oci) $display("M3OCI %0d", cyc2); md_d <= sr_md; if (md_d != sr_md) $display("MD %0d -> %b ser=%b exc=%b", cyc2, sr_md, m4_ser, exc_ev); if (m5_ret) $display("RET %0d %h", cyc2, m5_pc); if (br_ev) $display("BREV %0d", cyc2); if (miss_d[0]) $display("MISS %0d ld=%b", cyc2, m3_missc[0]); if (rr.x_ind) $display("XIND %0d opa=%08x opb=%08x", cyc2, opa, opb); if (wb_we & (wb_wi == 5'd29)) $display("WB29 %0d %08x", cyc2, wb_wd); if (inj_we) $display("INJ %0d wi=%0d wd=%08x", cyc2, inj_wi, inj_wd); if (tf.wsr3) $display("WSR3 %0d data=%08x sq=%b fv=%b", cyc2, m4_wd, sq, m4_fv); if (exc_ev) $display("EXC %0d fc=%0d addr=%08x", cyc2, m4_fc, m4_addr); if (dc.m1_ld & dc.m1_addr_in[31]) $display("LD31 %0d md=%b a=%08x ae=%b", cyc2, sr_md, dc.m1_addr_in, dc.ae); if (dc.ae_r | dc.ae_w) $display("AE %0d r=%b w=%b md=%b a=%08x", cyc2, dc.ae_r, dc.ae_w, sr_md, dc.m1_addr_in); if (ser_ev) $display("SER %0d", cyc2); end
`endif
  assign ext_v_c = ext_v | swp_p; assign ext_all_c = ext_all | swp_p; assign ext_ack = ext_ack_f; wire sw_busy = swp_p | dc_busy | isw_busy;
  assign o_expevt = expevt; assign o_intevt = intevt; assign o_tra = tra; assign o_tea = tea;
  wire st_rep = st_v & st_blk & ~sqk[0];                                                 // a store of M4 finds the write buffer full: replayed like a missing load
  (* keep *) wire [6:0] miss_d;                        // one private cone per copy (see bu2_rr: sc_d): a load that missed (ldc & ~hit) or another event (store replay, SR write, fault), not in the kill window
  wire eo = (st_v & st_blk) | m4_ser | m4_fv | br_ev | ev2;
  assign miss_d[0] = ((ldc_o[0] & ~hit_o) | eo) & ~(miss_c[0] | sqx[0]) & ~rst;
  assign miss_d[1] = ((ldc_o[0] & ~hit_o) | eo) & ~(miss_c[1] | sqx[1]) & ~rst;
  assign miss_d[2] = ((ldc_o[1] & ~hit_o) | eo) & ~(miss_c[2] | sqx[2]) & ~rst;
  assign miss_d[3] = ((ldc_o[1] & ~hit_o) | eo) & ~(miss_c[3] | sqx[3]) & ~rst;
  assign miss_d[4] = ((ldc_o[0] & ~hit_o) | eo) & ~(miss_c[0] | sqx[0]) & ~rst;
  assign miss_d[5] = ((ldc_o[1] & ~hit_o) | eo) & ~(miss_c[1] | sqx[1]) & ~rst;
  assign miss_d[6] = ((ldc_o[1] & ~hit_o) | eo) & ~(miss_c[2] | sqx[2]) & ~rst;
  always_ff @(posedge clk) miss_c <= miss_d;
  // the kill window: the micro-ops behind the one that was squashed (at most 5 clocks of them reach M4 after the event) are dropped at the commit gates of M4 (register file write staging, T / SR, the store push,
  // the array write, the cache miss / fault events); nothing before M5 has an effect, so no distributed clear is needed. In 5 clocks after the event nothing else can have arrived (the front is refetched).
  // The window is the pulse (miss_c, in the clock after the event) and four more clocks (sqx).
  always_ff @(posedge clk) begin
    if (rst) begin sqw_cnt <= 3'd0; wend <= 1'b0; sqx <= 4'b0; end
    else begin
      if (miss_c[0]) sqw_cnt <= 3'd3; else if (sqw_cnt != 3'd0) sqw_cnt <= sqw_cnt - 3'd1;
      wend <= (sqw_cnt == 3'd1);
      sqx <= miss_c[3:0] | (sqx & ~{4{wend}});
    end
  end
  assign miss_q = miss_c[3]; assign sq = miss_c[0];
  bu2_dc dc (.m4_hw(dc_m4_hw), .x_fps(x_xc[XC_FPS]), .m3_t8(m3_t8), .md(sr_md), .ae_r, .ae_w, .fv4(m4_fv), .mul_lo, .mul_hi, .mul_sl, .mul_sh, .clk, .rst(rst_c[3]), .wb_full(st_blk), .x_fpk(x_xc[XC_FPK]), .x_fpl(x_xc[XC_FPL]), .st_cmd, .st_nowb, .st_ldf, .st_ir, .m3_cmdonly, .m3_cmd, .sq(sqk[2]), .x_ld(x_ldv), .x_st, .x_cop(x_xc[XC_COP]), .ep_d, .sw_busy, .m2_ccrx, .m3_oci, .m4_oci, .m3_ici, .m4_ici, .uc_done, .tok_clr, .uc_i, .m4_uc, .oc_ev, .ev2, .slp, .m4_sl, .irq_ok, .x_ia, .x_ib, .x_wdata(opc), .x_size(x_sz), .m1_addr_in(m1_s), .m3_r(m3_r_o), .m4_nx, .m3_ri(m3_ri_w), .m3_rB(m3_rB_w), .m4_nxB, .m4_nxi, .fill8_r, .fill16_r,
             .f_dwe, .f_dwe_c, .f_dwa, .f_dwd, .f_twe, .f_twa, .f_twd, .m3_miss, .m3_missc, .hit_o, .ldc_o, .m4_st_busy(st_busy), .m4_st_o, .m4_wd_o(m4_wdq), .m4_addr_o(m4_addr), .st_v, .st_cop, .m1_st_o(m1_st), .st_addr, .st_data, .st_size, .fl_act, .fl_busy(fl_bsy), .fl_line, .fl_nv, .fh_o, .fl_dirty, .fl_ast);
  logic fl_act, h_acc, fh_o, fl_dirty, fl_bsy, fl_ast, wr_hold; logic [23:0] fl_line; logic [3:0] fl_nv, h_sent; logic [2:0] h_kw;
  logic miss_qr; logic [31:0] m5_addr; always_ff @(posedge clk) begin miss_qr <= (m3_missc[2] | oc_ev) & ~sqk[3] & ~m4_fv & ~rst; miss_inv <= oc_ev; miss_uc <= m4_uc; m5_addr <= m4_addr; end       // (the line fill starts one clock after the miss was seen: registers into the fill FSM)
  bu2_dfill fill (.clk, .rst(rst_c[3]), .miss_q(miss_qr), .miss_inv, .miss_uc, .dd_single, .uc_done, .tok_clr, .uc_i, .miss_addr(m5_addr), .st_v(st_v & ~sqk[3] & ~st_nowb), .st_addr, .wb_empty, .store_busy_nx(m4_st_o), .dd_req, .dd_addr, .dd_ready, .dd_valid, .dd_data, .dd_last,
                  .f_dwe, .f_dwe_c, .f_dwa, .f_dwd, .f_twe, .f_twa, .f_twd, .ep_in(ep_d), .ext_v(ext_v_c), .ext_all(ext_all_c), .ext_idx, .ext_ack(ext_ack_f), .busy(dc_busy), .fl_act, .fl_line, .fl_nv, .fl_dirty, .fl_bsy, .fl_ast, .wr_hold, .h_acc, .h_kw, .h_sent);
  // the command port: a command of M4 (not squashed, not faulting, accepted) is registered (M5) and goes to the coprocessor; an FMOV load (LDFP) that missed is dropped there (its replay sends it again).
  // st_blk: the store / command of M4 cannot be accepted (the write buffer is full, or the coprocessor's FIFO is not ready), a register formed in M3 from the buffer's next state and the command flags
  // the front end holds while the line fill that the replayed load waits for is running (the load issues when its word has been handed to the array: it reads the array in the clock the word is written or later)
  logic [2:0] hkw; logic [7:0] hto;
  always_ff @(posedge clk) begin
    if (rst_c[3]) begin hold_q <= 4'b0; hto <= 8'd0; end
    else if (h_acc) begin hold_q <= 4'b1111; hkw <= h_kw; hto <= 8'd0; end
    else if (hold_q[0]) begin hto <= hto + 8'd1; if ((h_sent > {1'b0, hkw}) | ~dc_busy | (&hto)) hold_q <= 4'b0; end
  end
  logic fpc_v1, fpc_ldq, fpc_missq;
  always_ff @(posedge clk) begin
    st_blk <= ~rst & ((~m3_cmdonly & wbf_nx) | (m3_cmd & ~fpc_rdy));
    fpc_v1 <= ~rst & st_v & st_cmd & ~sqk[3] & ~st_blk & ~m4_fv; fpc_ldq <= st_ldf; fpc_missq <= ~hit_o & ~fh_o; fpc_ir <= st_ir; fpc_d <= st_data;
  end
  assign fpc_v = fpc_v1 & ~(fpc_ldq & fpc_missq);
  bu2_wb wbuf (.clk, .rst(rst_c[3]), .push(st_v & ~sqk[3] & ~st_blk & ~m4_fv & ~st_cop & ~st_nowb), .p_addr(st_addr), .p_data(st_data), .p_size(st_size), .full(wb_full), .full_nx(wbf_nx), .empty(wb_empty), .wr_hold, .wr_req, .wr_addr, .wr_data, .wr_size, .wr_ready);     // write-through: every store goes to memory through the write buffer (M4)
  // the pc of the micro-ops (for the replay of a load that missed): the decoder's pc chain, then RR keeps one per stage
  logic [31:0] ra_pc, rp_pc, rb_pc, rb2_pc, ru_pc, rc_pc;
  always_ff @(posedge clk) begin
    if (~stall_c[1]) begin ra_pc <= dq_pc; rp_pc <= ra_pc; rb_pc <= rp_pc; rb2_pc <= rb_pc; end
    if (~stall_c[2] & ~u_seqc) ru_pc <= rb2_pc;
    if (~stall_c[7]) rc_pc <= ru_pc;
  end
`ifdef BU2_DBG
  // retire trace: the pc of the micro-op travels with it
  logic [31:0] c_pc; logic c_s1; logic [31:0] a_pc, p_pc, b_pc, b2_pc, u_pc, d_pc, x_pc, m1_pc, m2_pc, m3_pc, m4_pc; logic m1_vv, m2_vv, m3_vv, m4_vv; logic d_s1, x_s1, m1_s1, m2_s1, m3_s1, m4_s1; logic [31:0] sn_c, x_sn, m1_sn, m2_sn, m3_sn, m4_sn;
  always_ff @(posedge clk) begin
    if (~stall_c[1]) begin a_pc <= dq_pc; p_pc <= a_pc; b_pc <= p_pc; b2_pc <= b_pc; end
    if (~stall_c[2] & ~u_seqc) u_pc <= b2_pc;
    if (~stall_c[7]) c_pc <= u_pc;
    if (~stall_c[3]) d_pc <= c_pc;
    x_pc <= d_pc; m1_pc <= x_pc;
    if (~stall_c[7]) c_s1 <= u_seq;
    if (~stall_c[3]) d_s1 <= c_s1; x_s1 <= d_s1; m1_s1 <= x_s1; m2_s1 <= m1_s1; m3_s1 <= m2_s1; m4_s1 <= m3_s1;
    m1_vv <= x_v; m2_vv <= m1_vv; m2_pc <= m1_pc; m3_vv <= m2_vv; m3_pc <= m2_pc; m4_vv <= m3_vv; m4_pc <= m3_pc;
    if (rst) sn_c <= 32'd0; else if (x_v) sn_c <= sn_c + 32'd1;
    m1_sn <= sn_c; m2_sn <= m1_sn; m3_sn <= m2_sn; m4_sn <= m3_sn;
  end
  assign dbg_a = a_pc; assign dbg_b = b_pc; assign dbg_u = u_pc; assign dbg_fl = {u_seq, u_v, stall_c[1], stall_c[2], dec.g.b_v, dec.g.a_v};
  logic m5_ret; logic [31:0] m5_pc, m5_sn;      // (the register file is written at the end of M5: the retire trace is one clock later)
  always_ff @(posedge clk) begin m5_ret <= m4_vv & ~m4_s1 & ~sqk[3] & ~m3_miss & ~st_rep & ~m4_fv & ~ev2; m5_pc <= m4_pc; m5_sn <= m4_sn; end
`ifdef BU2_EVT
  integer cy = 0; always @(posedge clk) begin cy <= cy + 1;
    if (miss_d[0]) $display("EVT %0d ld=%b st_rep=%b ser=%b exc=%b m4pc=%h", cy, m3_missc[0], st_rep, ser_ev, exc_ev, m4_pc);
    if (m5_ret) $display("RET %0d %h", cy, m5_pc);
    if (redir_vv[0]) $display("RED %0d %h", cy, redir_pc);
    if (bt_we) $display("BTW %0d pc=%h tgt=%h v=%b", cy, {bt_pc, 1'b0}, {bt_tgt, 1'b0}, bt_v);
    if (dq_pt & dq_v) $display("DQPT %0d pc=%h", cy, dq_pc);
  end
`endif
  assign dbg_ret = m5_ret; assign dbg_pc = m5_pc; assign dbg_sn_r = m5_sn; assign dbg_sn_w = m5_sn; assign dbg_redir = redir_vv[0]; assign dbg_rpc = redir_pc;
`endif
endmodule
