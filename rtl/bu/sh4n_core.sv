// Bottom-up 200 MHz SH-4 integer core (step 3): a rigid in-order pipeline, one micro-op per clock, no stall signal that is not a register.
//   IF (bu_ifq: C0 C1 C2 C3) -> D1 (halfword / sequence step) -> decode (sh4_decode, the existing combinational decoder) -> D2 -> RR (hazards, register read, bypass)
//   -> X (ALU / AGU / branch target) -> M1 (memory request, T / M / Q / control register / multiplier start) -> M2 (load data, register write port 1)
//   -> M3 (register write port 0).
// Not built here: exceptions, interrupts, SR writes other than T/M/Q/S, the FPU, the MMU, P4 registers (the data port is ideal: no miss).
module sh4n_core
  import sh4_pkg::*;
#(parameter int ISETB = 8) (
  input  logic        clk, rst,
  output logic        rd_req, output logic [28:0] rd_addr, input logic rd_ready, rd_valid, input logic [63:0] rd_data, input logic rd_last,
  output logic        dr_req, dr_st, output logic [31:0] dr_addr, output logic [1:0] dr_size, input logic [31:0] dr_data,
  output logic        dw_req, output logic [31:0] dw_addr, dw_data, output logic [3:0] dw_be, output logic [2:0] dw_op,
  output logic [1:0]  ret_n,
  output logic [31:0] trc_pc
`ifdef BU_DBG
  , output logic dbg_w0, dbg_w1, dbg_ret, dbg_last, output logic [4:0] dbg_i0, dbg_i1, output logic [31:0] dbg_d0, dbg_d1, dbg_sn0, dbg_sn1, dbg_snr
`endif
);
  localparam logic BANK = 1'b1;                    // SR.RB & SR.MD after reset
  function automatic logic [4:0] phys(input logic [5:0] r, input logic bank);
    logic b;
    b = r[5] ? ~bank : bank;
    if (r[4])      phys = 5'd24 + {4'd0, r[0]};
    else if (r[3]) phys = 5'd16 + {2'd0, r[2:0]};
    else           phys = {1'b0, b, r[2:0]};
  endfunction
  function automatic logic seq_of(input logic [15:0] x);
    case (x[15:12])
      4'h0:    seq_of = (x[3:0] == 4'hF);
      4'h4:    seq_of = (x[3:0] == 4'h2) | (x[3:0] == 4'h3) | (x[3:0] == 4'h6) | (x[3:0] == 4'h7) | (x[3:0] == 4'hB && x[7:4] == 4'h1) | (x[3:0] == 4'hC) | (x[3:0] == 4'hD) | (x[3:0] == 4'hF);
      4'hC:    seq_of = (x[11:10] == 2'b11);
      default: seq_of = 1'b0;
    endcase
  endfunction
  function automatic logic [2:0] seq_lastidx(input logic [15:0] x);
    case (x[15:12])
      4'h0:    seq_lastidx = 3'd4;
      4'h4:    seq_lastidx = (x[3:0] == 4'hF) ? 3'd4 : (x[3:0] == 4'hB) ? 3'd3 : 3'd1;
      4'hC:    seq_lastidx = (x[9:8] == 2'b00) ? 3'd1 : 3'd2;
      default: seq_lastidx = 3'd1;
    endcase
  endfunction
  function automatic logic is_mem(input uop_t u); is_mem = u.is_ld | u.is_st | (u.mop != MO_NONE); endfunction
  function automatic logic is_late(input uop_t u); is_late = u.is_alu & (u.aop == A_SHAD || u.aop == A_SHLD); endfunction
  function automatic logic cw_of(input uop_t u);   // changes control state that a later micro-op reads at RR / X (cr, S, the multiplier)
    cw_of = u.crw | u.wpr | u.sets | u.clrs | (u.mulk != MU_NONE);
  endfunction
  function automatic logic crd_of(input uop_t u);  // reads that state
    crd_of = u.crr | ((u.is_ld | u.is_st) & (u.am == AM_GBRD || u.am == AM_GBR0)) | (u.br & u.bk == B_RTS) | u.mac_rd | (u.mulk != MU_NONE) | u.crw;
  endfunction
  function automatic logic td_of(input uop_t u);   // reads T / M / Q / S
    td_of = u.rd_t | (u.br & (u.bk == B_BT || u.bk == B_BF)) | (u.is_alu & u.aop == A_DIV1) | (u.mulk != MU_NONE);
  endfunction
  function automatic logic tw_of(input uop_t u);  tw_of = u.wr_t | u.wr_mq | u.sets | u.clrs; endfunction
  // operand selects of the RR stage, one-hot and prepared a clock ahead (D2 -> RR transfer)
  typedef struct packed {
    logic a_av, a_gbr, a_imm, a_pr, a_spc;
    logic r_rv, r_imm, r_size, r_pc4;
    logic s_imm, s_rv, s_bv;
    logic b_imm, b_rv, b_bv, b_cr, b_size, b_ones;
  } sel_t;
  function automatic sel_t mksel(input uop_t u);
    sel_t r; logic mem; logic [1:0] agb;
    r = '0; mem = u.is_ld | u.is_st | (u.mop != MO_NONE);
    agb = (u.am == AM_GBRD || u.am == AM_GBR0) ? 2'd1 : (u.am == AM_ABS) ? 2'd2 : 2'd0;
    r.a_av = (agb == 2'd0); r.a_gbr = (agb == 2'd1);
    if (mem) case (u.am)
      AM_R0, AM_GBR0: r.r_rv = 1'b1;
      AM_DISP, AM_GBRD, AM_ABS: r.r_imm = 1'b1;
      AM_PRE: r.r_size = 1'b1;
      default: ;
    endcase
    r.s_imm = u.b_imm; r.s_rv = ~u.b_imm & u.sd_r0; r.s_bv = ~u.b_imm & ~u.sd_r0;
    r.b_imm = u.b_imm; r.b_rv = ~u.b_imm & u.sd_r0; r.b_bv = ~u.b_imm & ~u.sd_r0;
    if (u.crr) begin r.b_imm = 0; r.b_rv = 0; r.b_bv = 0; r.b_cr = 1; end
    if (mem && u.am == AM_PRE) begin r.b_imm = 0; r.b_rv = 0; r.b_bv = 0; r.b_cr = 0; r.b_size = 1; end
    if (u.is_alu && u.aop == A_DT) begin r.b_imm = 0; r.b_rv = 0; r.b_bv = 0; r.b_ones = 1; end
    if (u.br) begin
      r.r_rv = 0; r.r_imm = 0; r.r_size = 0; r.r_pc4 = (u.bk == B_BRAF || u.bk == B_BSRF);
      r.a_av = 0; r.a_gbr = 0;
      case (u.bk)
        B_JMP, B_JSR, B_BRAF, B_BSRF, B_TRAPA: r.a_av = 1;
        B_RTS: r.a_pr = 1;
        B_RTE: r.a_spc = 1;
        default: r.a_imm = 1;
      endcase
    end
    mksel = r;
  endfunction

  // ======================================================================= IF
  logic        redir_v; logic [31:0] redir_pc;
  logic        dq_v, dq_pop; logic [15:0] dq_ir; logic [31:0] dq_pc;
  bu_ifq #(.ISETB(ISETB)) u_if (.clk, .rst, .redir_v, .redir_pc, .dq_v, .dq_ir, .dq_pc, .dq_pop, .rd_req, .rd_addr, .rd_ready, .rd_valid, .rd_data, .rd_last);

  // ======================================================================= D1 / decode / D2
  logic stall_q;                                   // RR waits: everything upstream holds
  logic        d1_v; logic [15:0] d1_ir; logic [31:0] d1_pc; logic [2:0] d1_step;
  wire         d1_seq  = seq_of(d1_ir);
  wire         d1_last = ~d1_seq | (d1_step == seq_lastidx(d1_ir));
  wire         d1_free = ~d1_v | (~stall_q & d1_last);
  assign       dq_pop  = d1_free;
  always_ff @(posedge clk) begin
    if (rst | redir_v) d1_v <= 1'b0;
    else if (d1_free) begin d1_v <= dq_v; end
    if (d1_free) begin d1_ir <= dq_ir; d1_pc <= dq_pc; d1_step <= 3'd0; end
    else if (!stall_q) d1_step <= d1_step + 3'd1;
  end
  uop_t dp, dsu; logic dsl; logic [31:0] d_rel;
  sh4_decode dec (.ir(d1_ir), .pc(d1_pc), .big_endian(1'b0), .up(dp), .seq_step(d1_step), .us(dsu), .seq_last(dsl), .rel(d_rel));
  uop_t du; assign du = d1_seq ? dsu : dp;
  // delay slot tracking: the uops that leave D1 after a delayed branch up to the end of the next instruction
  logic ds_next;
  wire  d1_go = d1_v & ~stall_q;                   // the uop in D1 moves to D2 this clock
  always_ff @(posedge clk) begin
    if (rst) ds_next <= 1'b0;
    else if (redir_v) ds_next <= 1'b0;
    else if (d1_go) begin
      if (du.br & du.dly) ds_next <= 1'b1;
      else if (d1_last)   ds_next <= 1'b0;
    end
  end
  // D2
  logic n_v, n_isds, n_last; uop_t n_u; logic [31:0] n_pc, n_pc4; logic [4:0] n_pa, n_pb, n_pr, n_pw0, n_pw1;
  always_ff @(posedge clk) begin
    if (rst | redir_v) n_v <= 1'b0; else if (!stall_q) n_v <= d1_v;
    if (!stall_q) begin
      n_u <= du; n_pc <= d1_pc; n_pc4 <= d1_pc + 32'd4; n_isds <= ds_next; n_last <= d1_last;
      n_pa <= phys(du.ra, BANK); n_pb <= phys(du.rb, BANK); n_pr <= phys(6'd0, BANK); n_pw0 <= phys(du.wd0, BANK); n_pw1 <= phys(du.wd1, BANK);
    end
  end
  // RR input register (the micro-op in RR)
  logic d_v, d_isds, d_last; sel_t d_sel; uop_t d_u; logic [31:0] d_pc, d_pc4; logic [4:0] d_pa, d_pb, d_pr, d_pw0, d_pw1;
  always_ff @(posedge clk) begin
    if (rst | redir_v) d_v <= 1'b0; else if (!stall_q) d_v <= n_v;
    if (!stall_q) begin
      d_u <= n_u; d_sel <= mksel(n_u); d_pc <= n_pc; d_pc4 <= n_pc4; d_isds <= n_isds; d_last <= n_last;
      d_pa <= n_pa; d_pb <= n_pb; d_pr <= n_pr; d_pw0 <= n_pw0; d_pw1 <= n_pw1;
    end
  end

  // ======================================================================= RR: scoreboard, hazards a clock ahead, register read, bypass
  logic x_v; uop_t x_u;                            // (X stage register file below)
  // in-flight destinations: X, M1, M2, M3: {early write, late write, load write} and indices
  logic [3:0] sb_w0, sb_wl, sb_w1; logic [4:0] sb_i0 [4]; logic [4:0] sb_i1 [4];   // index 0 = X, 1 = M1, 2 = M2, 3 = M3
  logic [3:0] sb_cw, sb_tw;                         // control-state / T writers (only X matters: they update at the end of M1)
  wire  issue = d_v & ~stall_q;
  wire  d_w0 = d_u.wr0, d_wl = d_u.wr0 & is_late(d_u), d_w1 = d_u.wr1;
  always_ff @(posedge clk) begin
    if (rst | redir_v) begin sb_w0 <= '0; sb_wl <= '0; sb_w1 <= '0; sb_cw <= '0; sb_tw <= '0; end
    else begin
      sb_w0 <= {sb_w0[2:0], issue & d_w0 & ~is_late(d_u)}; sb_wl <= {sb_wl[2:0], issue & d_wl}; sb_w1 <= {sb_w1[2:0], issue & d_w1};
      sb_cw <= {sb_cw[2:0], issue & cw_of(d_u)}; sb_tw <= {sb_tw[2:0], issue & tw_of(d_u)};
    end
    sb_i0[0] <= d_pw0; sb_i1[0] <= d_pw1;
    for (int k = 1; k < 4; k++) begin sb_i0[k] <= sb_i0[k-1]; sb_i1[k] <= sb_i1[k-1]; end
  end
  // hazard of a candidate: its sources against the scoreboard of the next clock. Next-clock stage 0 (X') is the micro-op in RR when it issues, stage 1 is X, 2 is M1, 3 is M2.
  //   X': any destination; M1': late or load; M2': load; M3': none (the write has happened or is bypassed)
  function automatic logic hz_one(input logic [4:0] r,
                                  input logic x0, x1, input logic [4:0] xi0, xi1,           // X': (w0|wl) and w1 with indices
                                  input logic m1l, m1w1, input logic [4:0] m1i0, m1i1,      // M1' : late, load
                                  input logic m2l, m2w1, input logic [4:0] m2i0, m2i1);     // M2' : late, load
    hz_one = (x0 & (r == xi0)) | (x1 & (r == xi1)) | (m1l & (r == m1i0)) | (m1w1 & (r == m1i1)) | (m2l & (r == m2i0)) | (m2w1 & (r == m2i1));
  endfunction
  logic hz_hold, hz_new, stall_nx;
  wire  n_ua = n_u.use_a, n_ub = n_u.use_b, n_ur = n_u.use_r0;
  wire  d_ua = d_u.use_a, d_ub = d_u.use_b, d_ur = d_u.use_r0;
  wire  d_wany0 = d_v & d_u.wr0, d_wany1 = d_v & d_u.wr1;
  wire  dn_cw = d_v & cw_of(d_u), dn_tw = d_v & tw_of(d_u);
  always_comb begin
    // d held: X' is empty, M1' = X (sb[0]), M2' = M1 (sb[1])
    hz_hold = (d_ua & hz_one(d_pa, 1'b0, 1'b0, 5'd0, 5'd0, sb_wl[0], sb_w1[0], sb_i0[0], sb_i1[0], sb_wl[1], sb_w1[1], sb_i0[1], sb_i1[1]))
            | (d_ub & hz_one(d_pb, 1'b0, 1'b0, 5'd0, 5'd0, sb_wl[0], sb_w1[0], sb_i0[0], sb_i1[0], sb_wl[1], sb_w1[1], sb_i0[1], sb_i1[1]))
            | (d_ur & hz_one(d_pr, 1'b0, 1'b0, 5'd0, 5'd0, sb_wl[0], sb_w1[0], sb_i0[0], sb_i1[0], sb_wl[1], sb_w1[1], sb_i0[1], sb_i1[1]))
            | (crd_of(d_u) & sb_cw[0]);
    // d issues: X' = d
    hz_new  = (n_ua & hz_one(n_pa, d_wany0, d_wany1, d_pw0, d_pw1, sb_wl[0], sb_w1[0], sb_i0[0], sb_i1[0], sb_wl[1], sb_w1[1], sb_i0[1], sb_i1[1]))
            | (n_ub & hz_one(n_pb, d_wany0, d_wany1, d_pw0, d_pw1, sb_wl[0], sb_w1[0], sb_i0[0], sb_i1[0], sb_wl[1], sb_w1[1], sb_i0[1], sb_i1[1]))
            | (n_ur & hz_one(n_pr, d_wany0, d_wany1, d_pw0, d_pw1, sb_wl[0], sb_w1[0], sb_i0[0], sb_i1[0], sb_wl[1], sb_w1[1], sb_i0[1], sb_i1[1]))
            | (crd_of(n_u) & (dn_cw | sb_cw[0])) | (td_of(n_u) & dn_tw);
    stall_nx = stall_q ? (d_v & (hz_hold | mulb_hold)) : (n_v & (hz_new | mulb_new));
  end
  // multiplier busy: a counter set when a multiplier micro-op issues; micro-ops that touch MACH / MACL or start a multiply wait while it counts
  logic [3:0] mulc; logic mulb_hold, mulb_new;
  wire d_mulop = d_v & ((d_u.mulk != MU_NONE) | d_u.mac_rd), n_mulop = (n_u.mulk != MU_NONE) | n_u.mac_rd;
  always_comb begin
    mulb_hold = ((d_u.mulk != MU_NONE) | d_u.mac_rd | d_u.crw & (d_u.cr == CR_MACH || d_u.cr == CR_MACL)) & (mulc > 4'd1);
    mulb_new  = (n_mulop | n_u.crw & (n_u.cr == CR_MACH || n_u.cr == CR_MACL)) & ((mulc > 4'd1) | (d_v & d_u.mulk != MU_NONE));
  end
  always_ff @(posedge clk) begin
    if (rst | redir_v) mulc <= 4'd0;
    else if (issue & d_v & (d_u.mulk != MU_NONE)) mulc <= 4'd9;
    else if (mulc != 4'd0) mulc <= mulc - 4'd1;
  end
  // bypass selects of the candidate of the next clock: 0 register file, 1 M1 result, 2 M2 result, 3 M3 result (early or late writes)
  logic [1:0] sa_q, sb_q, sr_q;
  function automatic logic [1:0] bsel(input logic [4:0] r, input logic m1w, input logic [4:0] m1i, input logic m2w, input logic [4:0] m2i, input logic m3w, input logic [4:0] m3i);
    bsel = (m1w & (r == m1i)) ? 2'd1 : (m2w & (r == m2i)) ? 2'd2 : (m3w & (r == m3i)) ? 2'd3 : 2'd0;
  endfunction
  // next clock: M1' = X (sb[0]), M2' = M1 (sb[1]), M3' = M2 (sb[2]); only early writes (w0) are bypassed from M1', early and late from M2' and M3'
  logic [1:0] sa_h, sb_h, sr_h, sa_n2, sb_n2, sr_n2;
  always_comb begin
    sa_h  = bsel(d_pa, sb_w0[0], sb_i0[0], sb_w0[1], sb_i0[1], sb_w0[2] | sb_wl[2], sb_i0[2]);
    sb_h  = bsel(d_pb, sb_w0[0], sb_i0[0], sb_w0[1], sb_i0[1], sb_w0[2] | sb_wl[2], sb_i0[2]);
    sr_h  = bsel(d_pr, sb_w0[0], sb_i0[0], sb_w0[1], sb_i0[1], sb_w0[2] | sb_wl[2], sb_i0[2]);
    sa_n2 = bsel(n_pa, sb_w0[0], sb_i0[0], sb_w0[1], sb_i0[1], sb_w0[2] | sb_wl[2], sb_i0[2]);
    sb_n2 = bsel(n_pb, sb_w0[0], sb_i0[0], sb_w0[1], sb_i0[1], sb_w0[2] | sb_wl[2], sb_i0[2]);
    sr_n2 = bsel(n_pr, sb_w0[0], sb_i0[0], sb_w0[1], sb_i0[1], sb_w0[2] | sb_wl[2], sb_i0[2]);
  end
  always_ff @(posedge clk) begin
    sa_q <= stall_q ? sa_h : sa_n2; sb_q <= stall_q ? sb_h : sb_n2; sr_q <= stall_q ? sr_h : sr_n2;
    if (rst | redir_v) stall_q <= 1'b0; else stall_q <= stall_nx;
  end
  // register file
  logic [95:0] rf_q;
  logic        w0_we, w1_we; logic [4:0] w0_wi, w1_wi; logic [31:0] w0_wd, w1_wd;
  sh4_regfile #(.NR(3)) rf (.clk, .rd_idx({d_pr, d_pb, d_pa}), .rd_data(rf_q), .ls_ext(3'b000), .ls(3'b000), .lvt_nx(), .we0(w0_we), .wi0(w0_wi), .wd0(w0_wd), .we1(w1_we), .wi1(w1_wi), .wd1(w1_wd));
  logic [31:0] m1_r, m2_r, m3_r;
  wire [31:0] av = (sa_q == 2'd1) ? m1_r : (sa_q == 2'd2) ? m2_r : (sa_q == 2'd3) ? m3_r : rf_q[31:0];
  wire [31:0] bv = (sb_q == 2'd1) ? m1_r : (sb_q == 2'd2) ? m2_r : (sb_q == 2'd3) ? m3_r : rf_q[63:32];
  wire [31:0] rv = (sr_q == 2'd1) ? m1_r : (sr_q == 2'd2) ? m2_r : (sr_q == 2'd3) ? m3_r : rf_q[95:64];
  // control registers (architectural, updated at the end of M1)
  logic [31:0] gbr, vbr, ssr, spc, sgr, dbr, pr_r, mach, macl; logic sr_t, sr_m, sr_q_, sr_s;
  logic [31:0] cr_val;
  always_comb begin
    case (d_u.cr)
      CR_GBR: cr_val = gbr; CR_VBR: cr_val = vbr; CR_SSR: cr_val = ssr; CR_SPC: cr_val = spc; CR_SGR: cr_val = sgr; CR_DBR: cr_val = dbr;
      CR_MACH: cr_val = mach; CR_MACL: cr_val = macl; CR_PR: cr_val = pr_r;
      CR_SR: cr_val = {1'b0, 1'b1, 1'b1, 1'b1, 20'd0, sr_m, sr_q_, 4'hF, 2'b00, sr_s, sr_t} & 32'h7FFFFFFF | 32'h700000F0;
      default: cr_val = 32'd0;
    endcase
  end
  // operand arrangement (as in sh4_core's issue stage)
  wire        mem_d   = is_mem(d_u);
  wire [1:0]  agb     = (d_u.am == AM_GBRD || d_u.am == AM_GBR0) ? 2'd1 : (d_u.am == AM_ABS) ? 2'd2 : 2'd0;
  wire [31:0] sizem   = (d_u.sz == 2'd0) ? 32'hFFFFFFFF : (d_u.sz == 2'd1) ? 32'hFFFFFFFE : 32'hFFFFFFFC;
  logic [31:0] xa_n, xr_n, xb_n, xs_n; logic [5:0] aop_n;
  always_comb begin
    xa_n = ({32{d_sel.a_av}} & av) | ({32{d_sel.a_gbr}} & gbr) | ({32{d_sel.a_imm}} & d_u.imm) | ({32{d_sel.a_pr}} & pr_r) | ({32{d_sel.a_spc}} & spc);
    xr_n = ({32{d_sel.r_rv}} & rv) | ({32{d_sel.r_imm}} & d_u.imm) | ({32{d_sel.r_size}} & sizem) | ({32{d_sel.r_pc4}} & d_pc4);
    xs_n = ({32{d_sel.s_imm}} & d_u.imm) | ({32{d_sel.s_rv}} & rv) | ({32{d_sel.s_bv}} & bv);
    xb_n = ({32{d_sel.b_imm}} & d_u.imm) | ({32{d_sel.b_rv}} & rv) | ({32{d_sel.b_bv}} & bv) | ({32{d_sel.b_cr}} & cr_val) | ({32{d_sel.b_size}} & sizem) | {32{d_sel.b_ones}};
    aop_n = d_u.aop;
    if (d_u.crr) aop_n = A_MOV;
    if (mem_d && d_u.am == AM_PRE) aop_n = A_ADD;
  end
  // one-hot control of the X stage (from the micro-op)
  typedef struct packed {
    logic add, inv, zero, cin1, cint, cinnt, div, sgn, shpre, andd, orr, xorr, nott, mov;
    logic [12:0] sh; logic [7:0] pm;
  } xc_t;
  xc_t xc_n;
  always_comb begin
    xc_n = '0;
    if (d_u.is_alu | mem_d) begin
      case (aop_n)
        A_ADD, A_ADDV, A_DT: xc_n.add = 1;
        A_ADDC:  begin xc_n.add = 1; xc_n.cint = 1; end
        A_SUB, A_SUBV: begin xc_n.add = 1; xc_n.inv = 1; xc_n.cin1 = 1; end
        A_SUBC:  begin xc_n.add = 1; xc_n.inv = 1; xc_n.cinnt = 1; end
        A_NEG:   begin xc_n.add = 1; xc_n.inv = 1; xc_n.zero = 1; xc_n.cin1 = 1; end
        A_NEGC:  begin xc_n.add = 1; xc_n.inv = 1; xc_n.zero = 1; xc_n.cinnt = 1; end
        A_DIV1:  begin xc_n.add = 1; xc_n.div = 1; end
        A_AND: xc_n.andd = 1; A_OR: xc_n.orr = 1; A_XOR: xc_n.xorr = 1; A_NOT: xc_n.nott = 1; A_MOV: xc_n.mov = 1;
        A_SHLL: xc_n.sh[0] = 1; A_SHLR: xc_n.sh[1] = 1; A_SHAR: xc_n.sh[2] = 1; A_ROTL: xc_n.sh[3] = 1; A_ROTR: xc_n.sh[4] = 1; A_ROTCL: xc_n.sh[5] = 1; A_ROTCR: xc_n.sh[6] = 1;
        A_SHLL2: xc_n.sh[7] = 1; A_SHLR2: xc_n.sh[8] = 1; A_SHLL8: xc_n.sh[9] = 1; A_SHLR8: xc_n.sh[10] = 1; A_SHLL16: xc_n.sh[11] = 1; A_SHLR16: xc_n.sh[12] = 1;
        A_EXTSB: xc_n.pm[0] = 1; A_EXTSW: xc_n.pm[1] = 1; A_EXTUB: xc_n.pm[2] = 1; A_EXTUW: xc_n.pm[3] = 1; A_SWAPB: xc_n.pm[4] = 1; A_SWAPW: xc_n.pm[5] = 1; A_XTRCT: xc_n.pm[6] = 1; A_MOVT: xc_n.pm[7] = 1;
        A_SHPRE: xc_n.shpre = 1;
        default: ;
      endcase
      if (d_u.aop == A_DT) ;                     // (DT: the decoder supplies -1 as the immediate)
    end else begin
      // compares: a - b through the adder; the result is not written
      case (d_u.aop)
        M_HS: begin xc_n.inv = 1; xc_n.cin1 = 1; end
        M_GE: begin xc_n.inv = 1; xc_n.cin1 = 1; xc_n.sgn = 1; end
        M_HI: begin xc_n.inv = 1; end
        M_GT: begin xc_n.inv = 1; xc_n.sgn = 1; end
        default: ;
      endcase
    end
    if (mem_d && d_u.am == AM_PRE) xc_n.add = 1;
    if (d_u.crr) xc_n.mov = 1;
  end
  // T select one-hot, M1 stage
  logic [15:0] ts_n;
  always_comb begin
    ts_n = 16'd0;
    if (d_u.is_alu) case (d_u.aop)
      A_ADDC: ts_n[0] = 1; A_SUBC, A_NEGC: ts_n[1] = 1; A_ADDV, A_SUBV: ts_n[2] = 1; A_DT: ts_n[3] = 1; A_DIV1: ts_n[4] = 1; default: ts_n[5] = 1;
    endcase else case (d_u.aop)
      M_EQ: ts_n[6] = 1; M_HS: ts_n[7] = 1; M_GE: ts_n[8] = 1; M_HI: ts_n[9] = 1; M_GT: ts_n[10] = 1; M_PZ: ts_n[11] = 1; M_PL: ts_n[12] = 1; M_STR: ts_n[13] = 1; M_TST: ts_n[14] = 1; M_SETT: ts_n[15] = 1;
      default: ;
    endcase
  end

  // ======================================================================= X
  logic [31:0] xa, xb, xr, xs, x_pc, x_pc4; logic x_isds, x_last; xc_t xc; logic [15:0] x_ts; logic [4:0] x_pw0, x_pw1; logic x_late;
  logic x_wr0, x_wr1;
  always_ff @(posedge clk) begin
    x_v <= issue & ~redir_v & ~rst;
    xa <= xa_n; xb <= xb_n; xr <= xr_n; xs <= xs_n; xc <= xc_n; x_ts <= ts_n; x_u <= d_u; x_u.aop <= aop_n; x_pc <= d_pc; x_pc4 <= d_pc4; x_isds <= d_isds; x_last <= d_last;
    x_pw0 <= d_pw0; x_pw1 <= d_pw1; x_late <= is_late(d_u);
  end
  logic [31:0] xres; logic t_c, t_v, t_eq, t_dt, t_str, t_tst, t_az, o_a31, o_a0, o_b31;
  bu_x alu (.clk, .a(xa), .b(xb), .t_in(sr_t), .c_add(xc.add), .c_inv(xc.inv), .c_zero(xc.zero), .c_cin1(xc.cin1), .c_cint(xc.cint), .c_cinnt(xc.cinnt), .c_div(xc.div), .c_sgn(xc.sgn), .m_in(sr_m), .q_in(sr_q_), .c_shpre(xc.shpre),
            .c_and(xc.andd), .c_or(xc.orr), .c_xor(xc.xorr), .c_not(xc.nott), .c_mov(xc.mov), .c_sh(xc.sh), .c_pm(xc.pm), .res(m1_r), .t_c, .t_v, .t_eq, .t_dt, .t_str, .t_tst, .t_az, .o_a31, .o_a0, .o_b31);
  wire [31:0] ea = xa + xr;
  // branch resolution: the target is ea; BT / BF read T (the T hazard keeps the writer out of M1)
  wire br_x     = x_v & ~redir_v & x_u.br & (x_u.bk != B_TRAPA) & (x_u.bk != B_RTE);
  wire br_taken = (x_u.bk == B_BT) ? sr_t : (x_u.bk == B_BF) ? ~sr_t : 1'b1;
  logic        arm_q, fire_q_unused; logic [31:0] tgt_q;
  wire         fire_now  = br_x & br_taken & ~x_u.dly;                         // a branch without a delay slot redirects at once
  wire         fire_slot = x_v & ~redir_v & x_isds & x_last & arm_q;           // the last micro-op of the slot of a taken delayed branch
  always_ff @(posedge clk) begin
    if (rst) begin redir_v <= 1'b0; arm_q <= 1'b0; end
    else begin
      redir_v <= fire_now | fire_slot;
      if (fire_slot | fire_now) arm_q <= 1'b0;
      if (br_x & br_taken & x_u.dly) arm_q <= 1'b1;
    end
    if (fire_slot) redir_pc <= tgt_q; else redir_pc <= ea;
    if (br_x & x_u.dly) tgt_q <= ea;
  end

  // ======================================================================= M1
  logic m1_v, m1_isds; logic [31:0] m1_pc, m2_pc, m3_pc; uop_t m1_u; logic [31:0] m1_ea, m1_xa, m1_xs, m1_pc4; logic [4:0] m1_pw0, m1_pw1; logic [15:0] m1_ts; logic m1_late, m1_last;
  logic m1_tc, m1_tv, m1_teq, m1_tdt, m1_tstr, m1_ttst, m1_taz, m1_a31, m1_a0, m1_b31; logic [31:0] m1_shv, m1_shb;
  always_ff @(posedge clk) begin
    m1_v <= x_v & ~redir_v & ~rst;
    m1_u <= x_u; m1_ea <= ea; m1_xa <= xa; m1_xs <= xs; m1_pc4 <= x_pc4; m1_pw0 <= x_pw0; m1_pw1 <= x_pw1; m1_ts <= x_ts; m1_late <= x_late; m1_last <= x_last;
    m1_shb <= xb; m1_pc <= x_pc;
  end
  // flags are registered inside bu_x at the end of X: they are the M1 stage's t_c ... o_b31
  logic [15:0] m1_tsv;
  // T select
  logic t_nxt, d1t, q_nxt, m_nxt, t_oth;
  wire  div_sub = (sr_q_ == sr_m);
  always_comb begin
    q_nxt = (o_a31 == sr_m) ? (div_sub ? ~t_c : t_c) : (div_sub ? t_c : ~t_c);
    d1t   = (q_nxt == sr_m);
    t_oth = m1_u.is_alu ? (((m1_u.aop == A_SHLL || m1_u.aop == A_ROTL || m1_u.aop == A_ROTCL) & o_a31) |
                           ((m1_u.aop == A_SHLR || m1_u.aop == A_SHAR || m1_u.aop == A_ROTR || m1_u.aop == A_ROTCR) & o_a0) |
                           (m1_u.aop == A_DIV0S & (o_a31 ^ o_b31)) |
                           (!(m1_u.aop == A_SHLL || m1_u.aop == A_ROTL || m1_u.aop == A_ROTCL || m1_u.aop == A_SHLR || m1_u.aop == A_SHAR || m1_u.aop == A_ROTR || m1_u.aop == A_ROTCR || m1_u.aop == A_DIV0S || m1_u.aop == A_DIV0U) & sr_t)) : 1'b0;
    t_nxt = (m1_ts[0] & t_c) | (m1_ts[1] & ~t_c) | (m1_ts[2] & t_v) | (m1_ts[3] & t_dt) | (m1_ts[4] & d1t) | (m1_ts[5] & t_oth) | (m1_ts[6] & t_eq) |
            ((m1_ts[7] | m1_ts[8] | m1_ts[9] | m1_ts[10]) & t_c) | (m1_ts[11] & ~o_a31) | (m1_ts[12] & ~o_a31 & ~t_az) | (m1_ts[13] & t_str) | (m1_ts[14] & t_tst) | m1_ts[15];
  end
  wire m1_ok = m1_v;
  logic mul_wr_h, mul_wr_l;
  always_ff @(posedge clk) begin
    if (rst) begin sr_t <= 1'b0; sr_m <= 1'b0; sr_q_ <= 1'b0; sr_s <= 1'b0; end
    else if (m1_ok) begin
      if (m1_u.wr_t) sr_t <= t_nxt;
      if (m1_u.wr_mq) begin
        if (m1_u.aop == A_DIV0S) begin sr_q_ <= o_a31; sr_m <= o_b31; end
        else if (m1_u.aop == A_DIV0U) begin sr_q_ <= 1'b0; sr_m <= 1'b0; end
        else if (m1_u.aop == A_DIV1) sr_q_ <= q_nxt;
      end
      if (m1_u.sets) sr_s <= 1'b1;
      if (m1_u.clrs) sr_s <= 1'b0;
      if (m1_u.crw) case (m1_u.cr)
        CR_GBR: gbr <= m1_xa; CR_VBR: vbr <= m1_xa; CR_SSR: ssr <= m1_xa; CR_SPC: spc <= m1_xa; CR_SGR: sgr <= m1_xa; CR_DBR: dbr <= m1_xa; CR_PR: pr_r <= m1_xa;
        default: ;
      endcase
      if (m1_u.wpr) pr_r <= m1_pc4;
    end
  end
  assign mul_wr_h = m1_ok & m1_u.crw & (m1_u.cr == CR_MACH);
  assign mul_wr_l = m1_ok & m1_u.crw & (m1_u.cr == CR_MACL);
  logic mul_busy;
  sh4_mul mulu (.clk, .rst, .start(m1_ok & (m1_u.mulk != MU_NONE)), .kind(m1_u.mulk), .a(m1_xa), .b(m1_xs), .sbit(sr_s), .wr_h(mul_wr_h), .wr_l(mul_wr_l), .wdata(m1_xa), .mach, .macl, .busy(mul_busy));
  // memory port (ideal data memory: the data comes back in the next clock)
  wire m1_mem = m1_ok & (m1_u.is_ld | m1_u.is_st);
  assign dr_req  = m1_mem;
  assign dr_st   = ~m1_u.is_ld;
  assign dr_addr = m1_ea;
  assign dr_size = m1_u.sz;
  logic [31:0] st_data; logic [3:0] st_be;
  always_comb begin
    case (m1_u.sz)
      2'd0:    begin st_data = {4{m1_xs[7:0]}};  st_be = 4'b0001 << m1_ea[1:0]; end
      2'd1:    begin st_data = {2{m1_xs[15:0]}}; st_be = m1_ea[1] ? 4'b1100 : 4'b0011; end
      default: begin st_data = m1_xs;            st_be = 4'b1111; end
    endcase
  end
  assign dw_req  = m1_ok & m1_u.is_st;
  assign dw_addr = m1_ea;
  assign dw_data = st_data;
  assign dw_be   = st_be;
  assign dw_op   = 3'd0;
  // the shifter of SHAD / SHLD in two stages (late result, ready at the end of M2): M1 shifts by 8 * amt[4:3], M2 by amt[2:0], the one-bit step of the right shift by 32 - n,
  // and the reversal of a left shift. The operand is a (already reversed by SHPRE for a left shift), the amount is b.
  logic m2_v;
  logic [32:0] m2_t1; logic [2:0] m2_amt; logic m2_neg, m2_late;
  logic [32:0] t1_n;
  always_comb begin
    logic neg, fill; logic [4:0] amt;
    neg  = m1_shb[31]; amt = neg ? ~m1_shb[4:0] : m1_shb[4:0]; fill = neg & (m1_u.aop == A_SHAD) & m1_xa[31];
    t1_n = $signed({fill, m1_xa}) >>> {amt[4:3], 3'b000};
  end
  logic [31:0] sh_res;
  always_comb begin
    logic signed [32:0] sx1, sx; logic [31:0] rout;
    sx1  = $signed(m2_t1) >>> m2_amt;
    sx   = m2_neg ? (sx1 >>> 1) : sx1;
    rout = sx[31:0];
    for (int i = 0; i < 32; i++) sh_res[i] = m2_neg ? rout[i] : rout[31 - i];
  end
  always_ff @(posedge clk) begin
    m2_t1 <= t1_n; m2_amt <= m1_shb[31] ? ~m1_shb[2:0] : m1_shb[2:0]; m2_neg <= m1_shb[31]; m2_late <= m1_late;
    m2_r <= m1_r;
    m3_r <= m2_late ? sh_res : m2_r;
  end

  // ======================================================================= M2 / M3
  logic m2_ld, m2_w0, m2_w1; logic [4:0] m2_pw0, m2_pw1; logic [1:0] m2_sz; logic m2_sx; logic [1:0] m2_ea; logic m2_last;
  logic m3_v, m3_w0; logic [4:0] m3_pw0; logic m3_last;
  always_ff @(posedge clk) begin
    m2_v <= m1_ok; m2_ld <= m1_ok & m1_u.is_ld; m2_w0 <= m1_ok & m1_u.wr0; m2_w1 <= m1_ok & m1_u.wr1; m2_pw0 <= m1_pw0; m2_pw1 <= m1_pw1;
    m2_sz <= m1_u.sz; m2_sx <= m1_u.sx; m2_ea <= m1_ea[1:0]; m2_last <= m1_last;
    m2_pc <= m1_pc; m3_pc <= m2_pc; m3_v <= m2_v; m3_w0 <= m2_w0; m3_pw0 <= m2_pw0; m3_last <= m2_last;
  end
  logic [31:0] ld_val; logic [7:0] lbyte; logic [15:0] lhalf;
  always_comb begin
    lbyte = dr_data[8*m2_ea +: 8]; lhalf = m2_ea[1] ? dr_data[31:16] : dr_data[15:0];
    case (m2_sz)
      2'd0:    ld_val = {{24{m2_sx & lbyte[7]}}, lbyte};
      2'd1:    ld_val = {{16{m2_sx & lhalf[15]}}, lhalf};
      default: ld_val = dr_data;
    endcase
  end
  assign w0_we = m3_w0; assign w0_wi = m3_pw0; assign w0_wd = m3_r;
  assign w1_we = m2_w1; assign w1_wi = m2_pw1; assign w1_wd = ld_val;
  assign ret_n = {1'b0, m3_v & m3_last};
  assign trc_pc = m3_pc;
`ifdef BU_DBG
  logic [31:0] sn_q, x_sn, m1_sn, m2_sn, m3_sn;
  always_ff @(posedge clk) begin
    if (rst) sn_q <= 32'd0; else if (issue & ~redir_v) sn_q <= sn_q + 32'd1;
    x_sn <= sn_q; m1_sn <= x_sn; m2_sn <= m1_sn; m3_sn <= m2_sn;
  end
  assign dbg_w0 = w0_we; assign dbg_i0 = w0_wi; assign dbg_d0 = w0_wd; assign dbg_sn0 = m3_sn;
  assign dbg_w1 = w1_we; assign dbg_i1 = w1_wi; assign dbg_d1 = w1_wd; assign dbg_sn1 = m2_sn;
  assign dbg_ret = m3_v; assign dbg_last = m3_last; assign dbg_snr = m3_sn;
`endif
endmodule
