// Register read / issue stage of the incremental 200 MHz SH-4 (ALU class only: the only wait is the dependent instruction directly behind its producer, one clock).
//   u_*  : the micro-op in decode stage B (the candidate that moves into RR when RR does not stall); d_* : the micro-op in RR.
//   One bypass source: the result register m1_r (the producer is in M1). Results are written to the register file at the END of M1 (data m1_r), so a producer older than that is read from
//   the register file; a producer directly in front (in X when the consumer is in RR) makes the consumer wait one clock.
//   Flags (registers, one clock ahead): f0 = wait (stall_q), f1 = take m1_r, frf = take the register file. Both come from the decoder at the entry of stage B (registered compares of the
//   source fields in stage A with the destinations in stage B (adjacent: f0) and in RR (two in front: f1)).  While RR waits the producer moves on: f1 <= f0.
//   Each operand is ONE LUT level behind its flag registers: opa = f1 & m1 | frf & rfa; opb = f1 & m1 | frf & rfb | imm.
module bu2_rr
  import bu2_pkg::*;
(
  input  logic        clk, rst,
  output logic        flush_dec,                  // the decoder's flush: the redirect, one clock later (a register: wrong-path micro-ops are only gated at the RR issue in the clock of the redirect)
  input  logic        halt,                       // (simulation) stop issuing: the micro-ops in flight complete, the write buffer drains
  input  logic        u_seq_i,                    // the micro-op in decode stage G is followed by another micro-op of its instruction
  input  logic        m4_hw, sr_s_i,              // MAC.W / MAC.L: the load in M4 is a halfword; SR.S
  input  logic        ldc_i, hit_i,               // the load flag and the tag compare result of M4: the load in M4 missed when ldc_i & ~hit_i (its register file write is cancelled)
  input  logic        sqr, sqv, sqb,                   // copies of sq for the redirect register and the redirect valid copies
  input  logic        sq,                         // a load missed (a one-clock pulse, register): state of the branch logic is cleared, RR does not issue in this clock
  input  logic [3:0]  sqp, sqx,                   // the kill window (registers): the pulse of the squash and the 4 clocks after it; the micro-ops behind the one that was squashed are dropped at the commit gates of M4 (nothing before M5 has an effect)
  input  logic [3:0]  hold,                       // a line fill that a load waits for is running: the front end holds (the replayed load issues when its word is in the array)
  output logic        stall_q,
  output logic [8:0]  stall_c,                    // copies of stall_q (enables of the stages in front and of d_*, one copy per group of ~50-100 loads)
  // candidate (decode stage B)
  input  logic        u_br, u_bt, u_bf, u_dly, u_wpr, u_ind, u_rts, u_brf, input logic [31:0] u_tgt, u_pc4,
  output logic [4:0]  redir_vv, output logic [31:0] redir_pc,                       // (registered a second time: the fetch redirects one clock after the RR decision)          // the redirect of the fetch (three copies of one register)
  input  logic        u_uc, u_st, input logic [1:0] u_sz, input logic [4:0] u_rc,
  output logic        x_st, output logic [1:0] x_sz, output logic [31:0] opc, output logic [4:0][13:0] x_ia, x_ib,
  input  logic        seq_nx,                     // the front waits one clock: the decoder re-emits the instruction in stage C (second micro-op)
  input  logic [31:0] sr_img, input logic m4_ser, m3_ser,           // SR image (STC.L SR); a serializing micro-op is in M4: the replay pc is the next instruction
  input  logic u_flt, u_trap, u_nsl, u_fd, input logic [7:0] u_imm8, input logic [31:0] vec_q,    // faults of the micro-op in stage C (illegal / privileged, TRAPA, illegal in a delay slot); TRAPA number; the exception vector (VBR + 0x100)
  input logic ae_r, ae_w, irq_ok, input logic [31:0] vec6_q, output logic m4_fv, output logic m3_isl_o, output logic [3:0] m4_fc, output logic [7:0] m3_t8_o, output logic [7:0] m4_t8, output logic [31:0] m4_rpc2_o,   // a faulting micro-op is in M4: code, TRAPA number; its pc + 2
  input  logic [31:0] u_pc, output logic [31:0] m4_rpc_o,        // pc of the micro-op in stage C; the replay pc of the micro-op in M4 (a register one stage behind)
  input  logic        inj_we, input logic [4:0] inj_wi, input logic [31:0] inj_wd,       // the exception FSM writes SPC / SSR into the register file (pipeline drained)
  input  logic        u_pt, u_pk,                 // the micro-op ends a taken segment that the branch target buffer predicted; u_pk: the prediction is an indirect target (queued by the fetch)
  input  logic [30:0] ptq_hd, output logic ptq_pop_o, output logic [2:0] bt_kind_o,   // the queue of predicted indirect targets (head), its pop; the kind bits {call, ret, indirect} for the training of the branch target buffer
  input  logic        u_spec,                     // a conditional delayed branch: its slot ends a predicted taken segment (the branch is assumed taken)
  output logic        br_ev,                      // a conditional branch was predicted wrongly: squash behind it (at M4 for BT / BF, at the slot's M4 for BT/S / BF/S), refetch at the right pc
  input  logic [31:0] m4_wdq,                     // the store data chain of M4 (a conditional branch carries its target in it)
  output logic        bt_we_o, bt_v_o, output logic [31:1] bt_pc_o, bt_tgt_o,   // training of the branch target buffer
  input  logic        u_v, u_ua, u_ub, u_w0, u_wt, u_bimm, u_n6, u_n5, u_n4, u_s5, u_s4, u_s3, u_s2, u_s1, u_ld, u_pcimm, u_sec,
  input  logic        u_n2, u_x1, u_inh, u_cws, u_cwl, input logic [5:0] u_sa, u_sb, u_sc,       // operand bypass: wait one clock for a class A producer directly ahead, the positions of the youngest bypassable producers of the sources a / b / c, the class flags of the micro-op in C
  output logic        d_ws_o, d_wl_o, x_ws_o, x_wl_o, m1_ws_o, m1_wl_o, m2_ws_o, m2_wl_o,         // the class flags of the producers in RR, X, M1, M2 (valid and bypassable / a load)
  input  logic [TSW-1:0] u_ts,
  output logic        d_w0_o, d_wt_o, d_ld_o, x_w0_o, x_ld_o, m1_w0_o, m1_ld_o, output logic [4:0] d_w0i_o, x_w0i_o, m1_w0i_o,
  output logic        x_ldv,                                  // load in X
  output logic        d_st_o, m2_w0_o, output logic [4:0] m2_w0i_o, output logic [31:0] m3_r_o, input logic [31:0] m4_nx, input logic [13:0] m4_nxi, output logic [13:0] m3_ri_o, input logic fill8_r, fill16_r,   // the data cache merges the aligned load word into the value for M4
  input  logic        sr_t, sr_tb,                 // T (bu2_tflag), a copy for the branch logic
  output logic        x_wt, output logic [TSW-1:0] x_ts,
  input  logic [4:0]  u_ra, u_rb, u_w0i,
  input  logic [31:0] u_imm, u_immg,
  input  logic [XCW-1:0] u_xc,
  // result of the micro-op in M1
  input  logic [31:0] m1_s, m1_o, m1_h, m1_p, m1_sb, m1_ob, m1_hb, m1_pb,   // adder / logic / shift / permutation results of the micro-op in M1 (the groups that are not selected are 0; the producer's type selects adder or not)
  output logic        m1_add,                 // the micro-op in M1 is an adder result
  output logic [31:0] m1_r,
  // X stage inputs
  output logic        x_v,
  input logic sr_q, sr_m, output logic x_qs,      // Q and M (DIV1); x_qs: Rn[31] of DIV1 (the bit shifted out at RR)
  (* preserve *) output logic [31:0] opa, opb, output logic [31:0] opa_o, opb_o, opa_h, opa_p, opb_p, (* preserve *) output logic x_cin,
  output logic [XCW-1:0] x_xc,
  // register file write (end of M1)
  output logic [31:0] mul_lo, mul_hi, output logic [1:0] mul_sl, mul_sh,   // the multiplier (bu2_mulu): results for M3
  output logic        wb_we, output logic [4:0] wb_wi, output logic [31:0] wb_wd, output logic wb_vbr, output logic [31:0] m4_wd     // register file write (end of M5), the value of the micro-op in M4 (SR write)
);
  (* dont_merge, preserve *) logic [5:0] rstv = {6{1'b1}}; always_ff @(posedge clk) rstv <= {6{rst}};      // bu2_rstsplit.py: 6 private copies of the reset for the uses of this module (fan-out)
  // ---- RR stage registers (enable: no stall)
  logic        d_pt, d_pk, d_spec;
  logic        d_br, d_wpr, d_ind, d_rts, d_brf, d_nbt, d_nbf, d_dun, d_dbt, d_dbf; logic [31:0] d_tgt, d_pc4;     // d_nbt / d_nbf: BT / BF without slot; d_dun: BRA BSR RTS; d_dbt / d_dbf: BT/S BF/S
  logic        d_ws, d_wl; logic c_seq, d_seq, slot_cont; logic mac_tok;         // mac_tok: LD1 of the MAC in progress has delivered its data (bu2_mulu): a replay of the instruction skips LD1
  logic        d_v, d_w0, d_wt, d_ubq, d_uaq, d_ucq, d_ld, d_sec; logic [4:0] d_w0i; logic [TSW-1:0] d_ts; (* dont_merge, preserve *) logic [RF_NS-1:0][4:0] d_rac, d_rbc, d_rcc; logic d_st; logic [1:0] d_sz; logic [31:0] d_immg; logic [XCW-1:0] d_xc;   // (read indices: four copies each; the immediate is gated by bimm)
  // ---- scoreboard: destinations issued 1 / 2 clocks ago (X, M1)
  (* dont_merge, preserve *) logic [4:0] d_w0ic, sx_ic, s1_ic, s2_ic;     // copies of the destination indices for the decoder's compares
  logic        sx_ws, sx_wl, s1_ws, s1_wl, s2_ws, s2_wl;
  assign d_ws_o = d_ws; assign d_wl_o = d_wl; assign x_ws_o = sx_ws; assign x_wl_o = sx_wl; assign m1_ws_o = s1_ws; assign m1_wl_o = s1_wl; assign m2_ws_o = s2_ws; assign m2_wl_o = s2_wl;
  logic        sx_w, s1_w, s2_w, s3_w, s4_w, sxl, s1l, s2l; logic [4:0] sx_i, s1_i, s2_i, s3_i, s4_i;   // every writer is written to the register file at the end of M4 (program order, one port)
  (* dont_merge, preserve *) logic [8:0] sc; (* dont_merge, preserve *) logic [3:0] sc_s;      // sc_s: a private copy of the stall for the operand bypass state
  assign stall_c = sc;
  logic br_q;                                                                 // the branch event is raised (registered decision of M4): the micro-ops that issue in this clock are behind the branch and wrong
  wire         issue = d_v & ~stall_q & ~flush_i & ~flush_x & ~sq;        // (a flushed micro-op in RR has no effect)
  always_ff @(posedge clk) begin
    if (rstv[0]) begin sx_ws <= 1'b0; sx_wl <= 1'b0; s1_ws <= 1'b0; s1_wl <= 1'b0; s2_ws <= 1'b0; s2_wl <= 1'b0; end else begin sx_ws <= issue & d_ws; sx_wl <= issue & d_wl; s1_ws <= sx_ws; s1_wl <= sx_wl; s2_ws <= s1_ws; s2_wl <= s1_wl; end
    if (rstv[0]) begin sx_w <= 1'b0; s1_w <= 1'b0; s2_w <= 1'b0; s3_w <= 1'b0; s4_w <= 1'b0; sxl <= 1'b0; s1l <= 1'b0; s2l <= 1'b0; end
    else begin sx_w <= issue & d_w0; sxl <= issue & d_ld; s1_w <= sx_w; s1l <= sxl; s2_w <= s1_w; s2l <= s1l; s3_w <= s2_w; s4_w <= s3_w; end
    sx_i <= d_w0i; s1_i <= sx_i; s2_i <= s1_i; s3_i <= s2_i; s4_i <= s3_i; sx_ic <= d_w0i; s1_ic <= sx_i; s2_ic <= s1_i;
  end
  assign x_w0_o = sx_w; assign x_ld_o = sxl; assign x_w0i_o = sx_ic; assign x_ldv = sxl; assign m1_w0_o = s1_w; assign m1_ld_o = s1l; assign m1_w0i_o = s1_ic;
  // ---- fresh hazard flags of the candidate (it enters RR at the end of this clock when ~stall_q): producers at RR time are d (in X: stall), X (in M1: bypass)
  function automatic logic eq5(input logic [4:0] a, input logic [4:0] b); eq5 = ((a[2:0] == b[2:0]) & (a[4:3] == b[4:3])); endfunction
  assign d_w0_o = d_w0; assign d_wt_o = d_wt; assign d_ld_o = d_ld; assign d_w0i_o = d_w0ic;
  logic d_flt, d_trap, d_nsl, d_fd; logic [7:0] d_t8; logic [3:0] x_fc, m1_fc, m2_fc, m3_fc; logic m2_f1, m2_aer, m2_aew; logic m1_fe, x_fpc, m3_fnz; logic [7:0] x_t8, m1_t8, m2_t8, m3_t8; logic m1_fv, m2_fv, m3_fv;
  logic [2:0] rem_q;                                      // clocks to wait after this one
  // every source is read from the register file (written at the end of M3): a consumer waits until its producer has been written. No bypass network (yet).
  logic rem_nz;                                           // rem_q != 0 as a register (no compare in the stall cone)
`ifdef BYP2
  wire  any_w = u_n6 | u_n5 | u_n4 | u_s5 | u_s4 | u_s3 | u_s2 | u_s1 | u_n2 | u_x1;       // (BYP2: every wait one clock longer, see bu2_decw)
  wire  u_n2e = u_n2 | u_x1 | u_s1;
`else
  wire  any_w = u_n6 | u_n5 | u_n4 | u_s5 | u_s4 | u_s3 | u_s2 | u_s1 | u_n2;
  wire  u_n2e = u_n2;
`endif
  wire  stall_nx = stall_q ? (rem_nz | (hold[3] & d_v)) : (any_w | (hold[3] & u_v));        // (the wait flags are registers of stage C: the hazard compare was finished at its entry)
  (* keep *) wire [8:0] sc_d;                                // one private copy of the cone per stall copy (a shared cone puts its output far from some of its flops)
  assign sc_d[0] = (stall_q ? (rem_nz | (hold[0] & d_v)) : ((hold[0] & u_v) | (u_n2e | (u_n6 | u_n5) | (u_n4 | u_s5) | (u_s4 | u_s3 | u_s2 | u_s1)))) | seq_nx;
  assign sc_d[1] = (stall_q ? (rem_nz | (hold[0] & d_v)) : ((hold[0] & u_v) | (u_n2e | (u_s1 | u_s2) | (u_s3 | u_s4) | (u_s5 | u_n4 | u_n5 | u_n6)))) | seq_nx;
  assign sc_d[2] = (stall_q ? (rem_nz | (hold[0] & d_v)) : ((hold[0] & u_v) | (u_n2e | (u_s2 | u_s3) | (u_s4 | u_s5) | (u_n4 | u_n5 | u_n6 | u_s1))));
  assign sc_d[3] = (stall_q ? (rem_nz | (hold[1] & d_v)) : ((hold[1] & u_v) | (u_n2e | (u_s3 | u_s4) | (u_s5 | u_n4) | (u_n5 | u_n6 | u_s1 | u_s2))));
  assign sc_d[4] = (stall_q ? (rem_nz | (hold[1] & d_v)) : ((hold[1] & u_v) | (u_n2e | (u_s4 | u_s5) | (u_n4 | u_n5) | (u_n6 | u_s1 | u_s2 | u_s3))));
  assign sc_d[5] = (stall_q ? (rem_nz | (hold[1] & d_v)) : ((hold[1] & u_v) | (u_n2e | (u_s5 | u_n4) | (u_n5 | u_n6) | (u_s1 | u_s2 | u_s3 | u_s4))));
  assign sc_d[6] = (stall_q ? (rem_nz | (hold[1] & d_v)) : ((hold[1] & u_v) | (u_n2e | (u_n4 | u_n5) | (u_n6 | u_s1) | (u_s2 | u_s3 | u_s4 | u_s5))));
  (* keep *) wire [3:0] sc_ds;
  assign sc_ds[0] = (stall_q ? (rem_nz | (hold[2] & d_v)) : ((hold[2] & u_v) | (u_n2e | (u_n6 | u_s1) | (u_s2 | u_s3) | (u_s4 | u_s5 | u_n4 | u_n5))));
  assign sc_ds[1] = (stall_q ? (rem_nz | (hold[2] & d_v)) : ((hold[2] & u_v) | ((u_n2e | u_n5) | (u_s2 | u_s1) | (u_s3 | u_s4 | u_s5 | u_n4 | u_n6))));
  assign sc_ds[2] = (stall_q ? (rem_nz | (hold[2] & d_v)) : ((hold[2] & u_v) | ((u_s5 | u_n6) | (u_n2e | u_s3) | (u_s1 | u_s2 | u_s4 | u_n4 | u_n5))));
  assign sc_ds[3] = (stall_q ? (rem_nz | (hold[2] & d_v)) : ((hold[2] & u_v) | ((u_s4 | u_n5) | (u_s2 | u_s3) | (u_n2e | u_s1 | u_s5 | u_n4 | u_n6))));
  assign sc_d[8] = (stall_q ? (rem_nz | (hold[3] & d_v)) : ((hold[3] & u_v) | (u_n2e | (u_s2 | u_s1) | (u_n6 | u_s3) | (u_n5 | u_s4 | u_s5 | u_n4))));      // (the private copy of sc[2] for the sequencer's own look at the stall: its decision is part of the cone)
  assign sc_d[7] = (stall_q ? (rem_nz | (hold[3] & d_v)) : ((hold[3] & u_v) | (u_n2e | (u_n5 | u_n6) | (u_s1 | u_s2) | (u_s3 | u_s4 | u_s5 | u_n4))));
  always_ff @(posedge clk) begin
    if (rstv[0]) begin stall_q <= 1'b0; sc <= 9'b0; sc_s <= 4'b0; rem_q <= 3'd0; rem_nz <= 1'b0; end       // (a flush does not clear the stall state: a stale wait of at most 6 clocks ends by itself before the refetched code arrives)
    else begin stall_q <= stall_nx; sc <= sc_d; sc_s <= sc_ds; 
`ifdef BYP2
      rem_q <= stall_q ? (rem_q - {2'b0, rem_nz}) : (u_n6 ? 3'd6 : (u_n5 | u_s5) ? 3'd5 : (u_n4 | u_s4) ? 3'd4 : u_s3 ? 3'd3 : (u_s2 | u_n2) ? 3'd2 : u_s1 ? 3'd1 : 3'd0);
      rem_nz <= stall_q ? (rem_q > 3'd1) : (u_n6 | u_n5 | u_n4 | u_s5 | u_s4 | u_s3 | u_s2 | u_n2 | u_s1); end
`else
      rem_q <= stall_q ? (rem_q - {2'b0, rem_nz}) : (u_n6 ? 3'd5 : (u_n5 | u_s5) ? 3'd4 : (u_n4 | u_s4) ? 3'd3 : u_s3 ? 3'd2 : (u_s2 | u_n2) ? 3'd1 : 3'd0);
      rem_nz <= stall_q ? (rem_q > 3'd1) : (u_n6 | u_n5 | u_n4 | u_s5 | u_s4 | u_s3 | u_s2 | u_n2); end
`endif
  end
  always_ff @(posedge clk) begin
    if (~stall_c[3]) begin d_pt <= u_pt; d_pk <= u_pk; d_spec <= u_spec; end
    if (~stall_c[7]) c_seq <= u_seq_i; if (~stall_c[3]) d_seq <= c_seq;
    if (~stall_c[3]) begin d_flt <= u_flt; d_trap <= u_trap; d_nsl <= u_nsl; d_fd <= u_fd; d_t8 <= u_imm8; for (int k = 0; k < RF_NS; k++) begin d_rac[k] <= u_ra; d_rbc[k] <= u_rb; d_rcc[k] <= u_rc; end d_ubq <= u_ub; d_uaq <= u_ua; d_ucq <= u_uc; d_st <= u_st; d_sz <= u_sz; d_w0i <= u_w0i; d_w0ic <= u_w0i; end
    if (~stall_c[4]) d_immg <= u_immg;    // (u_immg: the operand-select merge of the immediate / pc-relative target, formed in the decoder's stage C)
    if (~stall_c[5]) begin d_xc <= u_xc; d_xc[XC_MA1] <= u_xc[XC_MA1] & ~mac_tok; end
    if (rstv[0] | flush) begin d_v <= 1'b0; d_w0 <= 1'b0; d_wt <= 1'b0; d_ld <= 1'b0; d_ws <= 1'b0; d_wl <= 1'b0; end
    else if (~stall_c[3]) begin d_v <= u_v; d_w0 <= u_w0; d_ws <= u_cws; d_wl <= u_cwl; d_wt <= u_wt; d_ld <= u_ld & ~(u_xc[XC_MA1] & mac_tok); d_sec <= u_sec; end      // (LD1 of a MAC that is replayed after the miss of LD2: its data is held in the multiplier unit, the load is not repeated)
    if (~stall_c[5]) begin d_ts <= u_ts; d_tgt <= u_tgt; d_pc4 <= u_pc4; end
    if (rstv[0] | flush) d_br <= 1'b0; else if (~stall_c[3]) d_br <= u_br & u_v;
    if (~stall_c[3]) begin d_nbt <= u_bt & ~u_dly; d_nbf <= u_bf & ~u_dly; d_dun <= u_dly & ~u_ind & ~u_bt & ~u_bf; d_dbt <= u_bt & u_dly; d_dbf <= u_bf & u_dly; d_wpr <= u_wpr; d_ind <= u_ind; d_rts <= u_rts; d_brf <= u_brf; end
  end
  logic [31:0] shres;
  bu2_shd shd (.clk, .ra(rfa_q), .rb(rfb_q), .c_shad(d_xc[XC_SHAD]), .c_shld(d_xc[XC_SHLD]), .res(shres));       // SHAD / SHLD: valid in M2
  (* keep *) wire [3:0] mgo;
  assign mgo[0] = (d_xc[XC_MUL] | d_xc[XC_MULH]) & d_v & ~stall_q & ~flush_i & ~flush_x; assign mgo[1] = d_v & (d_xc[XC_MULH] | d_xc[XC_MUL]) & ~stall_q & ~flush_x & ~flush_i; assign mgo[2] = ~stall_q & d_v & ~flush_i & (d_xc[XC_MUL] | d_xc[XC_MULH]) & ~flush_x; assign mgo[3] = ~flush_x & ~flush_i & (d_xc[XC_MULH] | d_xc[XC_MUL]) & d_v & ~stall_q;
  assign opa_o = opa; assign opb_o = opb; assign opa_h = opa; assign opa_p = opa; assign opb_p = opb;
  // ---- register file: read at the RR indices, one write port at the end of M1
  logic [31:0] rfa_q, rfb_q, rfc_q;
  (* dont_merge, preserve *) logic [2:0][13:0] iar, ibr; assign x_ia = {iar[2], iar[1], iar[1], iar[0], iar[0]}; assign x_ib = {ibr[2], ibr[1], ibr[1], ibr[0], ibr[0]};
  // ---- branches: a relative one (and RTS) is resolved at RR (T is final there: the T hazard has waited), a register-indirect one (JMP / JSR) at X (its target is operand a).
  //      A taken branch without delay slot redirects at once; one with a delay slot redirects when the slot issues. The redirect is a register (three copies): the micro-ops behind
  //      the branch (and behind its slot) are killed by it (flush) in the clock after.
  logic m1_ai; logic slot_pend, x_ind, x_brf, xb1, bsel; logic [31:0] redir_pc_m;      // BRAF / BSRF: the target (the adder of X, valid in M1) is captured in redir_pc_m; bsel: the pending target is there
  // conditional relative branches do not wait for T: they are speculated in the direction of the prediction (taken = the branch target buffer predicted it: d_pt on BT / BF, d_spec on BT/S / BF/S) and verified at M4,
  // where T is final (br_ev: a wrong direction squashes behind the branch / its slot and refetches the right path)
  wire  cb_nd   = d_nbt | d_nbf, cb_d = d_dbt | d_dbf;
  wire  fire_g  = slot_pend | x_ind;                                                                  // the slot of a (assumed) taken delayed branch is next (BRA / BSR taken always)
  // the redirect of a delay slot is decided at the LAST micro-op of the slot instruction (d_seq: another one follows): the flush behind it must not drop the remaining micro-ops of the slot (MAC.L / MAC.W, FMOV with SZ = 1, pointer updates);
  // a single micro-op slot behaves as before; slot_cont: the first micro-op of a multi-micro-op slot has issued
  wire  fire0   = d_v & ~stall_q & ~flush_i & ~flush_x & ~d_seq & (d_sec ? slot_cont : fire_g);   // (without sq / halt: in a squash clock rvc is set anyway, `sqv`)      // (issue already excludes a squashed clock)   // (the PR write of BSR / JSR sits between the branch and its slot: it is not the slot)
  // the branch target buffer: a micro-op with d_pt ends a segment the fetch has already redirected. A relative branch that is taken (the slot of a taken delayed one, or the taken BT / BF itself) confirms it: no redirect.
  // Anything else with d_pt (not taken, not a branch context: a stale / aliased entry) redirects to the instruction behind it (d_pcn) and invalidates the entry; a taken relative branch without d_pt redirects to its target and trains the entry.
  logic slot_rel;                                                       // the slot of a taken RELATIVE delayed branch is next (not JMP / JSR / RTS)
  wire  rel_ctx = cb_nd | slot_rel;
  // an indirect branch (JMP / JSR / RTS) is predicted by the fetch with the target of the branch target buffer or the return address stack, which it queues (ptq): the slot (d_pt & d_pk) pops it, the actual target (operand a of the branch in X)
  // is compared with it in registered steps and a mismatch raises an event at M4 (refetch at the actual target). ictv: a verification can start (none in flight); otherwise the slot redirects as for an unpredicted branch.
  logic ictx, ictv;                                              // the slot of an indirect branch is next; ... and a verification can take it
  wire  vfy     = fire0 & d_pt & d_pk & ictv & ~sq;        // (not in a squash clock: the check chain is not cleared by a squash, a slot that is dropped there would raise its event 5 clocks later, behind the kill window, and redirect the fetch to the target of a squashed branch)                            // the slot of a verified indirect branch issues
  wire  fire    = fire0 & ~(d_pt & ~d_pk & rel_ctx) & ~(d_pt & d_pk & ictv);       // taken branch (relative or indirect) the fetch did not predict (or a prediction that cannot be checked)
  wire  fire_ft = d_v & ~stall_q & ~flush_i & ~flush_x & ~d_seq & d_pt & ~rel_ctx & ~ictx;      // (at the LAST micro-op of the instruction: the redirect must not drop the micro-ops of a multi-micro-op instruction; they all carry the prediction flags)
  (* dont_merge, preserve *) logic [3:0] rvc; (* dont_merge, preserve *) logic [1:0] rvx;     // rvc[2:0]: fetch; rvc[3]: the same-clock copy for the RR issue; rvx: the delayed flush (decoder / RR registers)
  wire flush_i = rvc[3], flush_x = rvx[1]; assign flush_dec = rvx[0];
  wire flush = flush_x;
  (* dont_merge, preserve *) logic [4:0] rvf; logic [31:0] redir_pc_q;
  logic ftq; logic [31:0] pcnq, d_pcn;
  (* keep *) wire [4:0] rvf_d; assign rvf_d[0] = ~rstv[0] & rvc[3]; assign rvf_d[1] = rstv[1] | rvc[3]; assign rvf_d[2] = rvc[3] & ~rstv[1]; assign rvf_d[3] = ~rstv[1] & rvc[3]; assign rvf_d[4] = rvc[3] & ~rstv[1];   // (rvf[1], the kill of the fetch FIFO, is also set by the reset: its clear needs no extra reset term; private LUTs)
  always_ff @(posedge clk) begin rvf <= rvf_d; ftq <= fire_ft; pcnq <= d_pcn; redir_pc <= ftq ? pcnq : bsel ? redir_pc_m : redir_pc_q; if (xb1) redir_pc_m <= m1_s; end        // (a fall-through redirect: the pc of the micro-op + 2, registered with the decision)
  assign redir_vv = rvf;
  always_ff @(posedge clk) begin
    if (rstv[1]) begin rvc <= 4'b0000; rvx <= 2'b00; slot_cont <= 1'b0; slot_pend <= 1'b0; x_ind <= 1'b0; slot_rel <= 1'b0; ictx <= 1'b0; ictv <= 1'b0; end
    else begin
      rvc <= {4{fire | fire_ft | sqv}}; rvx <= {2{rvc[3]}};
      if (fire0 | flush | sq) slot_pend <= 1'b0; else if (issue & ((d_dun) | (cb_d & d_spec)) | x_ind) slot_pend <= 1'b1;
      if (fire0 | flush | sq) slot_cont <= 1'b0; else if (issue & ~d_sec & fire_g & d_seq) slot_cont <= 1'b1;
      // (an indirect branch that issues in the clock of a branch event (br_q) is on the wrong path: no redirect from it)
      x_ind <= issue & d_br & d_ind & ~sq & ~br_q; x_brf <= issue & d_br & d_brf & ~sq; xb1 <= x_brf; if (rvc[3] | flush | sq) bsel <= 1'b0; else if (x_brf) bsel <= 1'b1;
      if (fire0 | flush | sq) begin ictx <= 1'b0; ictv <= 1'b0; end else if (issue & d_br & d_ind) begin ictx <= 1'b1; ictv <= ~busyb[tg] & ~d_brf; end
      if (fire0 | flush | sq) slot_rel <= 1'b0; else if (issue & ((d_dun) | (cb_d & d_spec))) slot_rel <= 1'b1;
    end
    if (sqr) redir_pc_q <= rp5; else if (d_br & ~d_ind) redir_pc_q <= d_tgt; else if (x_ind) redir_pc_q <= opa;      // (loaded for every relative branch in RR, taken or not: only used when it fires)
  end
  // ---- training of the branch target buffer (registered): a taken relative branch that was not predicted writes its entry (key: the pc of this micro-op, the target); a wrong / stale prediction invalidates it
  // ---- verification of the predicted indirect branches: the actual target (operand a of the branch in X) is captured in one of two buffers (ia0 / ia1, alternating), the predicted one (head of the queue) is compared with it in
  //      registered steps (select, 11 chunk compares, 2 partial ANDs, the result); the slot carries the check down the pipe and a mismatch raises the event of M4 (refetch at the actual target, the entry of the branch target
  //      buffer is retrained with it). A buffer is busy from the check of its slot to the event (6 clocks): a branch whose buffer is busy is not verified (its slot redirects as for an unpredicted branch).
  logic [30:0] ia0, ia1, ia_c, pt_h; logic tg, tgs; logic [1:0] busyb; logic [4:0] ibt0, ibt1; logic [3:0] sk; logic [2:0] x_kd, m1_kd, m2_kd, m3_kd, m4_kd; logic [10:0] ic1; logic [1:0] ic2; logic okq;
  logic iv1, iv2, iv3, iv4, x_ick, m1_ick, m2_ick, m3_ick, m4_ick, ptq_pop_q, ptq_pop_q2, tgv, x_tb, m1_tb, m2_tb, m3_tb, m4_tb;
  (* keep *) wire [3:0] xiv0_d, xiv1_d; (* dont_merge, preserve *) logic [3:0] xiv0, xiv1;
  wire  iv_n = issue & d_br & d_ind & ~sq & ~busyb[tg] & ~d_brf;       // = the next value of (x_ind & ictv)
  assign xiv0_d[0] = iv_n & ~tg; assign xiv0_d[1] = ~tg & iv_n; assign xiv0_d[2] = iv_n & ~tg & ~d_brf; assign xiv0_d[3] = ~d_brf & ~tg & iv_n;
  assign xiv1_d[0] = iv_n & tg;  assign xiv1_d[1] = tg & iv_n;  assign xiv1_d[2] = iv_n & tg & ~d_brf;  assign xiv1_d[3] = ~d_brf & tg & iv_n;
  always_ff @(posedge clk) begin xiv0 <= xiv0_d; xiv1 <= xiv1_d; end
  wire  tgi = x_ind ? tg : tgs;                                        // the buffer of the branch whose slot is in RR (its x_ind clock loads tgs at the end)
  wire  vfy0 = vfy & ~tgi & ~rstv[1], vfy1 = vfy & tgi & ~rstv[2];
  always_ff @(posedge clk) begin
    if (xiv0[0]) ia0[7:0] <= opa[8:1]; if (xiv0[1]) ia0[15:8] <= opa[16:9]; if (xiv0[2]) ia0[23:16] <= opa[24:17]; if (xiv0[3]) ia0[30:24] <= opa[31:25];       // (the buffer of the verified branch captures its target: registered enables, one private cone per byte)
    if (xiv1[0]) ia1[7:0] <= opa[8:1]; if (xiv1[1]) ia1[15:8] <= opa[16:9]; if (xiv1[2]) ia1[23:16] <= opa[24:17]; if (xiv1[3]) ia1[30:24] <= opa[31:25];
    if (x_ind & ictv) begin tgs <= tg; tg <= ~tg; end
    pt_h <= ptq_hd; ptq_pop_q <= vfy & ~rstv[2]; ptq_pop_q2 <= ptq_pop_q;
    if (issue & ~d_sec & (d_br | cb_nd | cb_d)) sk <= d_br ? {d_brf, d_wpr, d_rts, d_ind} : 4'b0000;
    // s: vfy; s+1: select the buffer; s+2: chunk compares; s+3: partial ANDs; s+4: result (okq visible from s+5 = M4 of the slot)
    iv1 <= vfy & ~rstv[2]; tgv <= tgi; ia_c <= tgv ? ia1 : ia0;
    for (int g = 0; g < 10; g++) ic1[g] <= (ia_c[3*g +: 3] == pt_h[3*g +: 3]);
    ic1[10] <= (ia_c[30] == pt_h[30]);
    ic2[0] <= &ic1[5:0]; ic2[1] <= &ic1[10:6];
    iv2 <= iv1; iv3 <= iv2; iv4 <= iv3; if (iv4) okq <= ic2[0] & ic2[1];
    x_ick <= vfy & ~rstv[2]; m1_ick <= x_ick; m2_ick <= m1_ick; m3_ick <= m2_ick; m4_ick <= m3_ick;
    x_tb <= tgi; m1_tb <= x_tb; m2_tb <= m1_tb; m3_tb <= m2_tb; m4_tb <= m3_tb;
    x_kd <= sk[2:0]; m1_kd <= x_kd; m2_kd <= m1_kd; m3_kd <= m2_kd; m4_kd <= m3_kd;
    ibt0 <= {ibt0[3:0], vfy0}; ibt1 <= {ibt1[3:0], vfy1}; busyb <= {vfy1 | (|ibt1), vfy0 | (|ibt0)};
    if (rstv[2]) begin tg <= 1'b0; tgs <= 1'b0; end
  end
  assign ptq_pop_o = ptq_pop_q2;
  logic ind_ev; always_ff @(posedge clk) ind_ev <= m3_ick & ~(ic2[0] & ic2[1]) & ~rstv[2];       // (the result of the check, one clock ahead of M4: a register)
`ifdef BU2_EVT
  integer cyr = 0; always @(posedge clk) begin cyr <= cyr + 1; if (issue & (d_br | cb_nd | cb_d | d_pt | slot_pend | slot_cont | x_ind)) $display("RRI %0d pc=%h d_br=%b dly=%b spec=%b pt=%b pk=%b sec=%b seq=%b pend=%b cont=%b rel=%b fire0=%b fire=%b fireft=%b", cyr, d_pc, d_br, d_dun | cb_d, d_spec, d_pt, d_pk, d_sec, d_seq, slot_pend, slot_cont, slot_rel, fire0, fire, fire_ft); if (vfy) $display("VFY %0d pc=%h tg=%b tgs=%b x_ind=%b pt=%h ia0=%h ia1=%h", cyr, d_pc, tg, tgs, x_ind, {ptq_hd,1'b0}, {ia0,1'b0}, {ia1,1'b0}); if (iv4) $display("OKQ %0d ok=%b", cyr, ic2[0] & ic2[1]); if (ind_ev & nsq) $display("INDEV %0d", cyr); if (fire & ictx) $display("FIREIND %0d pc=%h d_pt=%b d_pk=%b ictv=%b x_brf=%b xb1=%b", cyr, d_pc, d_pt, d_pk, ictv, x_brf, xb1); if (issue & d_br) $display("BRISSUE %0d pc=%h ind=%b brf=%b wpr=%b", cyr, d_pc, d_ind, d_brf, d_wpr); end
`endif
  // ---- the replay pc: the pc of the micro-op, or the pc of its delayed branch when it is the delay slot (a replay re-executes the branch)
  logic [31:0] d_pc, bpc_q, x_rpc, m1_rpc, m2_rpc, m3_rpc, m4_rpc, m5_rpc, m4_rpc2, rp5, m4_ft, m4_epc;
  logic [31:0] fvec;
  logic slot_any;                                                     // the next micro-op is a delay slot (of a taken or a not taken delayed branch)
  always_ff @(posedge clk) begin
    if (rstv[3] | sq | flush) slot_any <= 1'b0;
    else if (issue & ~d_sec) slot_any <= (d_dun | d_dbt | d_dbf | (d_br & d_ind));       // (an indirect branch too: its slot may wait in RR for longer than the clock of x_ind)
  end
  wire  slot_is = ~d_sec & (slot_any | x_ind);
  logic sl_ins;                                                      // the instruction whose micro-op issued last (not a second micro-op) was a delay slot: its later micro-ops replay / fault at the branch's pc too
  always_ff @(posedge clk) begin if (rstv[3] | sq | flush) sl_ins <= 1'b0; else if (issue & ~d_sec) sl_ins <= slot_any | x_ind; end
  (* keep *) wire [3:0] slot_isw; assign slot_isw[0] = d_sec ? sl_ins : (slot_any | x_ind); assign slot_isw[1] = d_sec ? sl_ins : (x_ind | slot_any); assign slot_isw[2] = d_sec ? sl_ins : (x_ind | slot_any); assign slot_isw[3] = d_sec ? sl_ins : (slot_any | x_ind);      // (private copies for the replay pc select: 8 bits each)
  // ---- the refetch behind a serializing micro-op (SR.S write, SZ / FPSCR write: it squashes the instructions behind it and refetches at the next instruction) that is the last micro-op of a DELAY SLOT: the next instruction is
  //      the target of the branch (the pc of the micro-op is the branch's, m4_rpc2 would be the slot again: it ran twice and the code behind the RTS ran, docs/soc-cpu200.md 4.2). snx_q = the pc the stream continues at behind
  //      the slot as the fetch follows it (the branch's target when the slot of a taken branch is next, else the pc behind the slot), captured in the clock after the slot's first micro-op issued (the target registers of the
  //      branch are final then) unless an older serializing micro-op is in flight (snx_lock: until it has been used, 12 clocks at most); a mispredicted conditional delayed branch raises its event at the slot's M4 and refetches
  //      at the right path behind this refetch.
  logic [31:0] snx_q; logic snx_pend, snx_tk, snx_lock; logic [3:0] snx_cnt;
  wire  slot_f = issue & ~d_sec & (slot_any | x_ind);
  always_ff @(posedge clk) begin
    snx_pend <= slot_f & ~snx_lock & ~rstv[3]; snx_tk <= fire_g;
    if (snx_pend) snx_q <= snx_tk ? (xb1 ? m1_s : bsel ? redir_pc_m : redir_pc_q) : (bpc_q + 32'd4);
    if (rstv[3] | sq | br_q | m4_ser) snx_lock <= 1'b0; else if (issue & d_ts[18]) snx_lock <= 1'b1; else if (snx_cnt == 4'd1) snx_lock <= 1'b0;
    if (rstv[3]) snx_cnt <= 4'd0; else if (issue & d_ts[18]) snx_cnt <= 4'd12; else if (snx_cnt != 4'd0) snx_cnt <= snx_cnt - 4'd1;
  end
  always_ff @(posedge clk) begin
    if (~stall_c[5]) begin d_pc <= u_pc; d_pcn <= u_pc + 32'd2; end
    if (d_br & ~sqb) bpc_q <= d_pc;
    for (int q = 0; q < 4; q++) x_rpc[8*q +: 8] <= slot_isw[q] ? bpc_q[8*q +: 8] : d_pc[8*q +: 8]; m1_rpc <= x_rpc; m2_rpc <= m1_rpc; m3_rpc <= m2_rpc; m4_rpc <= m3_rpc; m5_rpc <= m4_rpc; m4_rpc2 <= m3_rpc + 32'd2;
    fvec <= (m3_fc == 4'd6) ? vec6_q : vec_q;                   // (the exception vector of the micro-op that will be in M4: a register)
    m4_ft <= m3_isl ? m3_rpc + 32'd4 : m3_rpc + 32'd2; m4_epc <= m3_isl ? m3_rpc + 32'd2 : m3_rpc;      // (the pc behind the last micro-op of the segment, the pc of that micro-op: the slot is one behind its branch)
    rp5 <= ({32{qA}} & br_tgaq) | ({32{qB}} & br_tgbq) | ({32{qF}} & br_ftq) | ({32{qV}} & fvec) | ({32{qS}} & m4_rpc2) | ({32{qSL}} & snx_q) | ({32{qD}} & m4_rpc) | ({32{qI0}} & {ia0, 1'b0}) | ({32{qI1}} & {ia1, 1'b0});                          // the pc the fetch goes to behind a squash: the vector, the next instruction (SR write) or the micro-op itself (a load that missed)
  end
  assign m3_isl_o = m3_isl; assign m3_t8_o = m3_t8; assign m4_rpc_o = m4_rpc; assign m4_rpc2_o = m4_rpc2;
  // ---- verification of the conditional branches at M4 (T is final there: every older T writer has written it)
  (* preserve *) logic m4_cb, m4_cbt, m4_spec, m4_dly;     // (not retimed backward into the T logic: the event cone `ev_nd` was the worst family of the last fit sets)
  logic x_cb, x_cbt, x_spec, x_dly, x_isl, m1_cb, m1_cbt, m1_spec, m1_dly, m1_isl, m2_cb, m2_cbt, m2_spec, m2_dly, m2_isl, m3_cb, m3_cbt, m3_spec, m3_dly, m3_isl, m4_isl;
  always_ff @(posedge clk) begin
    x_cb <= issue & (cb_nd | cb_d); x_cbt <= d_nbt | d_dbt; x_spec <= cb_nd ? d_pt : d_spec; x_dly <= cb_d; x_isl <= issue & ~d_seq & (d_sec ? sl_ins : (slot_any | x_ind));       // (the slot's event / pc: its LAST micro-op)
    m1_cb <= x_cb; m1_cbt <= x_cbt; m1_spec <= x_spec; m1_dly <= x_dly; m1_isl <= x_isl;
    m2_cb <= m1_cb; m2_cbt <= m1_cbt; m2_spec <= m1_spec; m2_dly <= m1_dly; m2_isl <= m1_isl;
    m3_cb <= m2_cb; m3_cbt <= m2_cbt; m3_spec <= m2_spec; m3_dly <= m2_dly; m3_isl <= m2_isl;
    m4_cb <= m3_cb; m4_cbt <= m3_cbt; m4_spec <= m3_spec; m4_dly <= m3_dly; m4_isl <= m3_isl;
  end
  wire  nsq     = ~sqp[0] & ~sqx[0];
  wire  m4_tk   = m4_cbt ? sr_t : ~sr_t;                                          // the branch is taken
  wire  m4_mis  = m4_cb & (m4_tk ^ m4_spec);                                      // ... against what was assumed
  logic pend_mis, pend_spec; logic [31:0] pend_tgt;
  wire  ev_nd   = m4_mis & ~m4_dly, slot_ev = pend_mis & m4_isl;
  wire  br_c0   = (ev_nd | slot_ev | ind_ev) & nsq;                                        // the decision of M4, registered: the event is raised one clock later (br_ev), the micro-ops behind are dropped from that clock on (the caller adds br_ev to the kill window)
  logic br_tgq, br_ndq, br_iq0, br_iq1, qA, qB, qF, qI0, qI1; (* dont_merge, preserve *) logic [3:0] ts1, ts0;      // the select code of t1_ta, one copy per ten bits (a registered priority select instead of a LUT with 31 loads)
  // a serializing micro-op that is the last micro-op of a delay slot is handled like a branch event (the event of the slot's M4: it must not preempt a mispredict / indirect-target event of its own branch, which shares that clock):
  // ser_sl = it is in M4 (a register), the event raises br_q (the kill window of the micro-ops behind it), qSL selects snx_q (the stream's next pc) when no other event decides the path
  logic ser_slq; wire ser_sl = ser_slq & nsq;
  always_ff @(posedge clk) ser_slq <= m3_ser & m3_isl & ~fvn & ~rstv[3];
  wire fvn = ~sqp[0] & ~sqx[0] & ~br_q & m3_fnz; (* dont_merge, preserve *) logic qV, qS, qSL, qD; logic [31:0] br_ftq, br_tgaq, br_tgbq, br_epcq; logic br_spq;      // qV qS qD: one-hot selects of rp5 (registers: the vector, the next instruction, the micro-op itself)
  always_ff @(posedge clk) begin
    br_q <= (br_c0 | ser_sl) & ~rstv[3]; br_tgq <= ev_nd ? ~m4_spec : ~pend_spec; br_ndq <= ev_nd;
    qA <= br_c0 & ~rstv[3] & ev_nd & ~m4_spec; qB <= br_c0 & ~rstv[3] & ~ev_nd & ~ind_ev & ~pend_spec; qF <= br_c0 & ~rstv[3] & ~ind_ev & (ev_nd ? m4_spec : pend_spec); qI0 <= br_c0 & ~rstv[4] & ind_ev & ~m4_tb; qI1 <= br_c0 & ~rstv[4] & ind_ev & m4_tb; br_iq0 <= br_c0 & ~rstv[4] & ind_ev & ~m4_tb; br_iq1 <= br_c0 & ~rstv[4] & ind_ev & m4_tb; for (int g = 0; g < 4; g++) begin ts1[g] <= ~(br_c0 & ~rstv[4] & ind_ev); ts0[g] <= ~(br_c0 & ~rstv[4] & ind_ev & ~m4_tb) & ((br_c0 & ~rstv[4] & ind_ev & m4_tb) | ~ev_nd); end qV <= fvn & ~br_c0 & ~ser_sl; qS <= m3_ser & ~m3_isl & ~fvn & ~br_c0 & ~ser_sl; qSL <= ser_sl & ~br_c0 & ~rstv[3]; qD <= ~br_c0 & ~fvn & ~m3_ser & ~ser_sl; br_ftq <= m4_ft; br_tgaq <= m4_wdq; br_tgbq <= pend_tgt; br_epcq <= m4_epc; br_spq <= ~ind_ev & (ev_nd ? m4_spec : pend_spec);       // (both target candidates are registered: the select, which depends on T, comes a clock later)
  end
  logic t1_we, t1_v, t1_sb; logic [2:0] t1_k; logic [31:1] t1_pc, t1_ta, t1_tb;       // (two registered steps: the candidates first, the select a clock later)
  always_ff @(posedge clk) begin
    t1_we <= ~rstv[4] & ((~sq & ((fire & (rel_ctx | (ictx & ~sk[3]))) | fire_ft)) | (br_q & ~qSL)); t1_v <= br_q ? ~br_spq : ~fire_ft; t1_sb <= br_q; t1_pc <= br_q ? br_epcq[31:1] : d_pc[31:1];
    for (int j = 0; j < 31; j++) t1_ta[j+1] <= ts1[j/8] ? (ts0[j/8] ? br_tgbq[j+1] : br_tgaq[j+1]) : (ts0[j/8] ? ia1[j] : ia0[j]); t1_tb <= slot_rel ? redir_pc_q[31:1] : ictx ? (x_ind ? opa[31:1] : redir_pc_q[31:1]) : d_tgt[31:1];
    t1_k <= br_q ? m4_kd : cb_nd ? 3'b000 : sk[2:0];
    bt_we_o <= t1_we & ~rstv[4]; bt_v_o <= t1_v; bt_pc_o <= t1_pc; bt_tgt_o <= t1_sb ? t1_ta : t1_tb; bt_kind_o <= t1_k;
  end
  wire  br_evl  = br_q;
  assign br_ev  = br_q;
  always_ff @(posedge clk) begin
    if (rstv[5] | sq | slot_ev) pend_mis <= 1'b0;
    else if (m4_mis & m4_dly & nsq) pend_mis <= 1'b1;                 // (a delayed branch: the slot is the last micro-op of the segment, the squash is raised there)
    if (~pend_mis) begin pend_spec <= m4_spec; pend_tgt <= m4_wdq; end    // (free: takes the values of M4 in every clock; they stay once the flag is set)
  end
  // ---- faults: the code is formed from the RR registers in the clock the micro-op issues (2 = illegal in a delay slot, 1 = illegal / privileged, 3 = TRAPA); the micro-op travels
  //      with it and is taken at M4 (its own commits are cancelled there, the ones behind it are squashed like behind a load that missed)
  wire [3:0] fcode = (d_fd & slot_is) ? 4'd9 : d_fd ? 4'd8 : (slot_is & (d_flt | d_nsl | d_trap)) ? 4'd2 : d_flt ? 4'd1 : d_trap ? 4'd3 : (irq_ok & ~slot_is) ? 4'd6 : 4'd0;       // 8 / 9: FPU disable (0x800 / 0x820 in a delay slot), 10: FPU exception       // 6: an interrupt is taken instead of this micro-op (it is executed again after the RTE)
  always_ff @(posedge clk) begin
    x_fc <= (issue & ~d_sec) ? fcode : 4'd0; x_t8 <= d_t8; x_fpc <= issue & d_xc[XC_FPC]; m1_fe <= x_fpc & opa[1];
    // (fault code 7: instruction address error = an indirect branch to an odd address; the branch is the faulting micro-op, SPC = TEA = the target)
    m1_fc <= x_fc; m1_ai <= x_ind & ~x_brf & opa[0]; m2_fc <= (m1_fc != 4'd0) ? m1_fc : m1_ai ? 4'd7 : m1_fe ? 4'd10 : 4'd0; m2_f1 <= (m1_fc != 4'd0); m2_aer <= ae_r; m2_aew <= ae_w;      // (the address error is registered here and takes its place in the priority one stage later)
    m3_fc <= m2_f1 ? m2_fc : m2_aer ? 4'd4 : m2_aew ? 4'd5 : m2_fc; m3_fnz <= (m2_fc != 4'd0) | m2_aer | m2_aew; m4_fc <= m3_fc; m1_t8 <= x_t8; m2_t8 <= m1_t8; m3_t8 <= m2_t8; m4_t8 <= m3_t8;
    m4_fv <= ~sqp[0] & ~sqx[0] & ~br_q & m3_fnz;
  end
  // ---- T: x_wt / x_ts go to bu2_tflag (select and update in M1)
  always_ff @(posedge clk) begin
    if (rstv[5] | flush) x_wt <= 1'b0; else x_wt <= d_wt & issue;
    x_ts <= {d_ts[22:19], d_ts[18] & issue, d_ts[17:15], d_ts[14:0]};       // (only the serializing flag is not qualified by the T writer flag later)
  end
  always_ff @(posedge clk) m1_add <= x_xc[XC_ADD];
  wire [31:0] m1_x = m1_o | m1_h | m1_p;
  assign m1_r = m1_add ? m1_s : m1_x;                // (the register file write data)
  logic [31:0] m2_r, m3_r, m4_r;
  wire  sxs8 = fill8_r, sxs16 = fill16_r;                             // the sign fill of a byte / half load (registers of the data cache)
  wire [31:0] wd4 = {m4_r[31:16] | {16{sxs16}}, m4_r[15:8] | {8{sxs8}}, m4_r[7:0]};
  always_ff @(posedge clk) begin m2_r <= m1_r; m3_r <= m2_r | shres; m4_r <= m4_nx; end        // (M3: the data cache merges the aligned load word into the value for M4)
  assign m3_r_o = m3_r; assign m3_ri_o = m3_ri; assign d_st_o = d_st; assign m2_w0_o = s2_w; assign m2_w0i_o = s2_ic;
  // the register file is written at the end of M5: the write (enable, index, data) is staged in registers at the end of M4 (the cancel terms of M4 -- squash, fault, load that missed -- are folded in
  // there, two LUT levels; the 96 write-enable pins of the MLABs then come from registers: four copies)
  (* keep *) wire [3:0] wf_d; assign wf_d[0] = s4_w & ~sqp[0] & ~sqx[0] & ~br_q & ~m4_fv & ~(ldc_i & ~hit_i); assign wf_d[1] = ~(ldc_i & ~hit_i) & s4_w & ~m4_fv & ~sqp[1] & ~sqx[1] & ~br_q; assign wf_d[2] = ~m4_fv & ~(ldc_i & ~hit_i) & ~sqp[2] & ~sqx[2] & s4_w & ~br_q; assign wf_d[3] = ~sqp[3] & ~sqx[3] & ~m4_fv & s4_w & ~(ldc_i & ~hit_i) & ~br_q;
  (* keep *) wire [1:0][4:0] wf_wi_d; assign wf_wi_d[0] = inj_we ? inj_wi : s4_i; assign wf_wi_d[1] = ~inj_we ? s4_i : inj_wi;
  (* dont_merge, preserve *) logic [1:0] wf_we; (* dont_merge, preserve *) logic [1:0][4:0] wf_wi; logic [31:0] wf_wd;
  wire [13:0] wd4i = {m4_ri[13:8] | {6{sxs8}}, m4_ri[7:0]};
  wire [13:0] wf_wd_nxi = inj_we ? inj_wd[13:0] : (wd4i | ({14{mul_sl[0]}} & mul_lo[13:0]) | ({14{mul_sh[0]}} & mul_hi[13:0]));
  wire [31:0] wf_wd_nx = inj_we ? inj_wd : {wd4[31:16] | ({16{mul_sl[1]}} & mul_lo[31:16]) | ({16{mul_sh[1]}} & mul_hi[31:16]), wd4[15:0] | ({16{mul_sl[0]}} & mul_lo[15:0]) | ({16{mul_sh[0]}} & mul_hi[15:0])};
  always_ff @(posedge clk) begin wf_we <= rstv[5] ? 2'b0 : (wf_d | {2{inj_we}}); for (int k = 0; k < 2; k++) wf_wi[k] <= wf_wi_d[k];
    wf_wd <= wf_wd_nx; end       // (the multiplier result joins here: the ALU result of a MUL micro-op is zero)
  // ---- operand bypass: the operands come from the register file (a producer written at the end of M5 or older) or from the result register of the youngest bypassable producer that is still in the pipeline:
  //      d_sa / d_sb / d_sc: one-hot position k = 1 .. 6 (X, M1, M2, M3, M4, M5) of that producer in the clock the micro-op issues (they shift one stage in every clock the micro-op waits in RR), d_sr*: read the register file.
  //      The selects the operand multiplexers use are registers (two copies, one per half word), the adder / other split of the M1 result is formed with them (the add flag of the producer in X);
  //      every operand bit is two LUT levels behind the result registers: three terms (M1; M2 M3 M4; M5 + immediate / DIV shift), then the final OR with the register file term.
  logic [5:0] d_sa, d_sb, d_sc; logic d_srfa, d_srfb, d_srfc, d_sdv;
  (* dont_merge, preserve *) logic [3:0] sa2, sa3, sa4, sa5, sra, sdv, sb2, sb3, sb4, sb5, srb, sc2, sc3, sc4, sc5, src;      // four copies, one per byte of the operand
  wire [5:0] sh_a = {d_sa[4:0], 1'b0}, sh_b = {d_sb[4:0], 1'b0}, sh_c = {d_sc[4:0], 1'b0};
  wire hold_a = sc_s[0], hold_b = sc_s[1], hold_c = sc_s[2], hold_i = sc_s[3];
  (* keep *) wire [5:0] nsa = (hold_a | u_inh) ? sh_a : u_sa;
  (* keep *) wire [5:0] nsb = hold_b ? sh_b : u_sb;
  (* keep *) wire [5:0] nsc = hold_c ? sh_c : u_sc;
  (* keep *) wire nra = (hold_a | u_inh) ? (d_srfa | d_sa[5]) : (u_ua & ~(|u_sa));
  (* keep *) wire nrb = hold_b ? (d_srfb | d_sb[5]) : (u_ub & ~(|u_sb));
  (* keep *) wire nrc = hold_c ? (d_srfc | d_sc[5]) : (u_uc & ~(|u_sc));
  // private cones for the two half-word copies (a LUT that feeds two registers leaves one of them with the slow `asdata` input, tools/bu2_pack.py)
  (* keep *) wire [5:2] nsa_h0, nsa_h1, nsa_h2, nsa_h3, nsb_h0, nsb_h1, nsb_h2, nsb_h3, nsc_h0, nsc_h1, nsc_h2, nsc_h3; (* keep *) wire nra_h0, nra_h1, nra_h2, nra_h3, nrb_h0, nrb_h1, nrb_h2, nrb_h3, nrc_h0, nrc_h1, nrc_h2, nrc_h3, ndv_h0, ndv_h1, ndv_h2, ndv_h3;
  assign nsa_h0 = (hold_a | u_inh) ? sh_a[5:2] : u_sa[5:2];   assign nsa_h1 = (u_inh | hold_a) ? sh_a[5:2] : u_sa[5:2];
  assign nsb_h0 = hold_b ? sh_b[5:2] : u_sb[5:2];             assign nsb_h1 = ~hold_b ? u_sb[5:2] : sh_b[5:2];
  assign nsc_h0 = hold_c ? sh_c[5:2] : u_sc[5:2];             assign nsc_h1 = ~hold_c ? u_sc[5:2] : sh_c[5:2];
  assign nra_h0 = (hold_a | u_inh) ? (d_srfa | d_sa[5]) : (u_ua & ~(|u_sa));   assign nra_h1 = (u_inh | hold_a) ? (d_sa[5] | d_srfa) : (~(|u_sa) & u_ua);
  assign nrb_h0 = hold_b ? (d_srfb | d_sb[5]) : (u_ub & ~(|u_sb));             assign nrb_h1 = ~hold_b ? (~(|u_sb) & u_ub) : (d_sb[5] | d_srfb);
  assign nrc_h0 = hold_c ? (d_srfc | d_sc[5]) : (u_uc & ~(|u_sc));             assign nrc_h1 = ~hold_c ? (~(|u_sc) & u_uc) : (d_sc[5] | d_srfc);
  assign nsa_h2 = (hold_a | u_inh) ? sh_a[5:2] : u_sa[5:2];   assign nsa_h3 = (u_inh | hold_a) ? sh_a[5:2] : u_sa[5:2];
  assign nsb_h2 = hold_b ? sh_b[5:2] : u_sb[5:2];             assign nsb_h3 = ~hold_b ? u_sb[5:2] : sh_b[5:2];
  assign nsc_h2 = hold_c ? sh_c[5:2] : u_sc[5:2];             assign nsc_h3 = ~hold_c ? u_sc[5:2] : sh_c[5:2];
  assign nra_h2 = (hold_a | u_inh) ? (d_srfa | d_sa[5]) : (u_ua & ~(|u_sa));   assign nra_h3 = (u_inh | hold_a) ? (d_sa[5] | d_srfa) : (~(|u_sa) & u_ua);
  assign nrb_h2 = hold_b ? (d_srfb | d_sb[5]) : (u_ub & ~(|u_sb));             assign nrb_h3 = ~hold_b ? (~(|u_sb) & u_ub) : (d_sb[5] | d_srfb);
  assign nrc_h2 = hold_c ? (d_srfc | d_sc[5]) : (u_uc & ~(|u_sc));             assign nrc_h3 = ~hold_c ? (~(|u_sc) & u_uc) : (d_sc[5] | d_srfc);
  (* keep *) wire ndv = hold_a ? d_sdv : u_xc[XC_DIV];
  assign ndv_h0 = hold_a ? d_sdv : u_xc[XC_DIV];  assign ndv_h1 = ~hold_a ? u_xc[XC_DIV] : d_sdv;  assign ndv_h2 = hold_a ? d_sdv : u_xc[XC_DIV];  assign ndv_h3 = ~hold_a ? u_xc[XC_DIV] : d_sdv;
  wire xadd = x_xc[XC_ADD];
  always_ff @(posedge clk) begin
    d_sa <= nsa; d_sb <= nsb; d_sc <= nsc; d_srfa <= nra; d_srfb <= nrb; d_srfc <= nrc; d_sdv <= ndv;
    sa2 <= {nsa_h3[2], nsa_h2[2], nsa_h1[2], nsa_h0[2]}; sa3 <= {nsa_h3[3], nsa_h2[3], nsa_h1[3], nsa_h0[3]}; sa4 <= {nsa_h3[4], nsa_h2[4], nsa_h1[4], nsa_h0[4]}; sa5 <= {nsa_h3[5], nsa_h2[5], nsa_h1[5], nsa_h0[5]}; sra <= {nra_h3, nra_h2, nra_h1, nra_h0}; sdv <= {ndv_h3, ndv_h2, ndv_h1, ndv_h0};
    sb2 <= {nsb_h3[2], nsb_h2[2], nsb_h1[2], nsb_h0[2]}; sb3 <= {nsb_h3[3], nsb_h2[3], nsb_h1[3], nsb_h0[3]}; sb4 <= {nsb_h3[4], nsb_h2[4], nsb_h1[4], nsb_h0[4]}; sb5 <= {nsb_h3[5], nsb_h2[5], nsb_h1[5], nsb_h0[5]}; srb <= {nrb_h3, nrb_h2, nrb_h1, nrb_h0};
    sc2 <= {nsc_h3[2], nsc_h2[2], nsc_h1[2], nsc_h0[2]}; sc3 <= {nsc_h3[3], nsc_h2[3], nsc_h1[3], nsc_h0[3]}; sc4 <= {nsc_h3[4], nsc_h2[4], nsc_h1[4], nsc_h0[4]}; sc5 <= {nsc_h3[5], nsc_h2[5], nsc_h1[5], nsc_h0[5]}; src <= {nrc_h3, nrc_h2, nrc_h1, nrc_h0};
  end
  (* keep *) wire [31:0] t1a, t2a, t1b, t2b, t1c, t2c;
  // DIV1 subtracts when Q == M: a register per half word (and one for the carry in), formed one clock ahead from Q / M (the decoder makes a DIV1 wait one clock longer for them)
  (* keep *) wire [2:0] dsb_d; (* dont_merge, preserve *) logic [2:0] dsb;
  assign dsb_d[0] = ndv_h0 & ~(sr_q ^ sr_m); assign dsb_d[1] = ~(sr_m ^ sr_q) & ndv_h1; assign dsb_d[2] = ndv & (sr_q ~^ sr_m);
  always_ff @(posedge clk) dsb <= rstv[5] ? 3'b000 : dsb_d;
  wire [31:0] dsv = {{16{dsb[1]}}, {16{dsb[0]}}};
  wire [31:0] fl4 = {{16{sxs16}}, {8{sxs8}}, 8'd0};        // the sign fill of a byte / half load in M4 (a register of the data cache)
  wire [31:0] w4 = m4_r;                                   // (class L producers are long loads: no sign fill)
  logic [31:0] d_tgc;       // the target of a conditional branch (it travels down the store data chain), registered at the entry of RR
  always_ff @(posedge clk) if (~stall_c[3]) d_tgc <= u_tgt & {32{(u_bt | u_bf) & u_v}};
  wire [31:0] cdat = ({32{d_xc[XC_CSR]}} & sr_img);
  // the cache index copies (iar / ibr) have their own island: copies of the result registers, selects and the immediate (the operand copies of the data cache sit next to its RAM, far from the ALU)
  (* dont_merge, preserve *) logic [13:0] m2_ri, m3_ri, m4_ri, wf_wdi, d_immi;
  wire [5:2] nsai = (hold_i | u_inh) ? sh_a[5:2] : u_sa[5:2];
  wire [5:2] nsbi = hold_i ? sh_b[5:2] : u_sb[5:2];
  (* keep *) wire [1:0] nrai, nrbi;      // private cones for the two index-copy registers
  assign nrai[0] = (u_inh | hold_a) ? (d_sa[5] | d_srfa) : (u_ua & ~(|u_sa)); assign nrai[1] = (hold_a | u_inh) ? (d_srfa | d_sa[5]) : (~(|u_sa) & u_ua);
  assign nrbi[0] = hold_b ? (d_sb[5] | d_srfb) : (~(|u_sb) & u_ub); assign nrbi[1] = ~hold_b ? (u_ub & ~(|u_sb)) : (d_srfb | d_sb[5]);
  (* dont_merge, preserve *) logic [5:2] sai, sbi; (* dont_merge, preserve *) logic [1:0] srai, srbi;      // the register-file terms of the index copies (the operand selects sra / srb have 24 loads)
  always_ff @(posedge clk) begin
    m2_ri <= m1_r[13:0]; m3_ri <= m2_ri | shres[13:0]; m4_ri <= m4_nxi; wf_wdi <= wf_wd_nxi;       // (every copy has a private LUT cone, fed by the copies: a LUT that feeds two registers puts one of them on the ALM's asdata input, +1.5 ns)
    sai <= nsai; sbi <= nsbi; srai <= nrai; srbi <= nrbi;
    if (~stall_c[4]) d_immi <= u_immg[13:0];
  end
  wire [13:0] t1ai = (m2_ri & {14{sai[2]}}) | (m3_ri & {14{sai[3]}}), t2ai = (m4_ri & {14{sai[4]}}) | (wf_wdi & {14{sai[5]}});
  wire [13:0] t1bi = (m2_ri & {14{sbi[2]}}) | (m3_ri & {14{sbi[3]}}) | d_immi, t2bi = (m4_ri & {14{sbi[4]}}) | (wf_wdi & {14{sbi[5]}});
  // a private last LUT per register copy: two registers on one LUT make the second one take its data through the `asdata` input of its ALM (about +1 ns, tools/bu2_pack.py)
  (* keep *) wire [2:0][13:0] iar_d, ibr_d;
  wire [13:0] rfai = rfa_q[13:0] & {{6{srai[1]}}, {8{srai[0]}}}, rfbi = rfb_q[13:0] & {{6{srbi[1]}}, {8{srbi[0]}}};
`ifdef BYP2_MOCK
 `ifdef BYP2_MOCK_ONE
  (* dont_merge, preserve *) logic [13:0] prei_a, prei_b;
  always_ff @(posedge clk) begin prei_a <= (m3_ri & {14{sai[3]}}) | (m4_ri & {14{sai[4]}}) | (wf_wdi & {14{sai[5]}}); prei_b <= (m3_ri & {14{sbi[3]}}) | (m4_ri & {14{sbi[4]}}) | (wf_wdi & {14{sbi[5]}}); end
  wire [13:0] t0ai = (m2_ri & {14{sai[2]}}) | prei_a, t0bi = (m2_ri & {14{sbi[2]}}) | d_immi | prei_b;
  assign iar_d[0] = rfai | t0ai;  assign iar_d[1] = t0ai | rfai;  assign iar_d[2] = rfai | t0ai;
  assign ibr_d[0] = rfbi | t0bi;  assign ibr_d[1] = t0bi | rfbi;  assign ibr_d[2] = rfbi | t0bi;
 `else
  assign iar_d[0] = rfai;  assign iar_d[1] = rfai;  assign iar_d[2] = rfai;
  assign ibr_d[0] = rfbi | d_immi;  assign ibr_d[1] = d_immi | rfbi;  assign ibr_d[2] = rfbi | d_immi;
 `endif
`else
  assign iar_d[0] = rfai | t1ai | t2ai;  assign iar_d[1] = t2ai | rfai | t1ai;  assign iar_d[2] = t1ai | t2ai | rfai;
  assign ibr_d[0] = rfbi | t1bi | t2bi;  assign ibr_d[1] = t2bi | rfbi | t1bi;  assign ibr_d[2] = t1bi | t2bi | rfbi;
`endif
  genvar bi;
  generate for (bi = 0; bi < 32; bi++) begin : g_by
    localparam int c = bi / 8;
    if (bi == 0) begin : g0 assign t1a[bi] = (m2_r[bi] & sa2[c]) | (m3_r[bi] & sa3[c]) | (sr_tb & sdv[c]); end
    else begin : gn assign t1a[bi] = (m2_r[bi] & sa2[c]) | (m3_r[bi] & sa3[c]) | (rfa_q[bi-1] & sdv[c]); end
    assign t2a[bi] = (w4[bi] & sa4[c]) | (wf_wd[bi] & sa5[c]);
    assign t1b[bi] = (m2_r[bi] & sb2[c]) | (m3_r[bi] & sb3[c]) | d_immg[bi];
    assign t2b[bi] = (w4[bi] & sb4[c]) | (wf_wd[bi] & sb5[c]);
    assign t1c[bi] = (m2_r[bi] & sc2[c]) | (m3_r[bi] & sc3[c]) | cdat[bi];
    assign t2c[bi] = (w4[bi] & sc4[c]) | (wf_wd[bi] & sc5[c]) | d_tgc[bi];
  end endgenerate
`ifdef BYP2_MOCK
  // ---- TIMING-ONLY MOCK of the two-stage bypass (NOT functional, only for tools/socf_fit.sh closure measurements, docs/soc200.md section 9):
  //      BYP2_MOCK: no bypass at all (register file term + immediate): the ceiling of what a free bypass could give;
  //      BYP2_MOCK + BYP2_MOCK_ONE: the producers older than M2 are merged one clock ahead into a register (PRE), the final operand LUT sees rf, m2_r and PRE only (one level).
  (* dont_merge, preserve *) logic [31:0] pre_a, pre_b, pre_c;
 `ifdef BYP2_MOCK_ONE
  always_ff @(posedge clk) begin
    for (int j = 0; j < 32; j++) begin
      pre_a[j] <= (m3_r[j] & sa3[j/8]) | (w4[j] & sa4[j/8]) | (wf_wd[j] & sa5[j/8]);
      pre_b[j] <= (m3_r[j] & sb3[j/8]) | (w4[j] & sb4[j/8]) | (wf_wd[j] & sb5[j/8]);
      pre_c[j] <= (m3_r[j] & sc3[j/8]) | (w4[j] & sc4[j/8]) | (wf_wd[j] & sc5[j/8]) | d_tgc[j];
    end
  end
  wire [31:0] opa_n = (rfa_q & {{8{sra[3] & ~sdv[3]}}, {8{sra[2] & ~sdv[2]}}, {8{sra[1] & ~sdv[1]}}, {8{sra[0] & ~sdv[0]}}}) | {rfa_q[30:0] & {31{sdv[0]}}, sr_tb & sdv[0]} | (m2_r & {{8{sa2[3]}}, {8{sa2[2]}}, {8{sa2[1]}}, {8{sa2[0]}}}) | pre_a;
  wire [31:0] opb_n = ((rfb_q ^ dsv) & {{8{srb[3]}}, {8{srb[2]}}, {8{srb[1]}}, {8{srb[0]}}}) | (m2_r & {{8{sb2[3]}}, {8{sb2[2]}}, {8{sb2[1]}}, {8{sb2[0]}}}) | d_immg | pre_b;
  wire [31:0] opc_n = (rfc_q & {{8{src[3]}}, {8{src[2]}}, {8{src[1]}}, {8{src[0]}}}) | (m2_r & {{8{sc2[3]}}, {8{sc2[2]}}, {8{sc2[1]}}, {8{sc2[0]}}}) | cdat | pre_c;
 `else
  wire [31:0] opa_n = (rfa_q & {{8{sra[3] & ~sdv[3]}}, {8{sra[2] & ~sdv[2]}}, {8{sra[1] & ~sdv[1]}}, {8{sra[0] & ~sdv[0]}}}) | {rfa_q[30:0] & {31{sdv[0]}}, sr_tb & sdv[0]};
  wire [31:0] opb_n = ((rfb_q ^ dsv) & {{8{srb[3]}}, {8{srb[2]}}, {8{srb[1]}}, {8{srb[0]}}}) | d_immg;
  wire [31:0] opc_n = (rfc_q & {{8{src[3]}}, {8{src[2]}}, {8{src[1]}}, {8{src[0]}}}) | cdat | d_tgc;
 `endif
`else
  wire [31:0] opa_n = (rfa_q & {{8{sra[3] & ~sdv[3]}}, {8{sra[2] & ~sdv[2]}}, {8{sra[1] & ~sdv[1]}}, {8{sra[0] & ~sdv[0]}}}) | t1a | t2a;
  wire [31:0] opb_n = ((rfb_q ^ dsv) & {{8{srb[3]}}, {8{srb[2]}}, {8{srb[1]}}, {8{srb[0]}}}) | t1b | t2b;
  wire [31:0] opc_n = (rfc_q & {{8{src[3]}}, {8{src[2]}}, {8{src[1]}}, {8{src[0]}}}) | t1c | t2c;
`endif
  bu2_rf rf (.clk, .ra_idx(d_rac), .rb_idx(d_rbc), .rc_idx(d_rcc), .ra_data(rfa_q), .rb_data(rfb_q), .rc_data(rfc_q), .we(wf_we), .wi(wf_wi), .wd(wf_wd));
  bu2_mulu mu (.clk, .sq(sqv), .rst(rstv[4]), .ld_d(m4_r), .m4_hw, .xf_ma1(MAC_EN & x_v & x_xc[XC_MA1]), .xf_ma2(MAC_EN & x_v & x_xc[XC_MA2]), .xf_ach(MAC_EN & x_v & x_xc[XC_ACH]), .xf_acl(MAC_EN & x_v & x_xc[XC_ACL]), .c_acs(MAC_EN & issue & d_xc[XC_ACS]), .c_aw(d_xc[XC_MMW]), .s_bit(sr_s_i), .cm(wf_we[0]), .ev_clr(m4_fv | br_q), .tok(mac_tok), .mgo, .ra(rfa_q), .rb(rfb_q), .mw(d_xc[XC_MMW]), .shi(d_xc[XC_MSHI]), .slo(d_xc[XC_MSLO]), .v0(d_xc[XC_MUL] & d_v & ~stall_q & ~flush_i & ~flush_x), .h0(d_xc[XC_MULH] & d_v & ~stall_q & ~flush_i & ~flush_x), .lo(mul_lo), .hi(mul_hi), .sl_q(mul_sl), .sh_q(mul_sh));      // (the unit's commit gate is the register file write enable of M4 (LD1 / LD2 write the scratch register), valid in M5)
  logic wf_i31; always_ff @(posedge clk) wf_i31 <= (s4_i == 5'd31) | (inj_wi == 5'd31 & inj_we);     // (the index of the write in M5 is VBR (entry 31): a register)
  wire wf_vbr = wf_we[1] & wf_i31;
  assign wb_we = wf_we[0]; assign wb_wi = wf_wi[0]; assign wb_wd = wf_wd; assign wb_vbr = wf_vbr; assign m4_wd = m4_r;
  always_ff @(posedge clk) begin
    opa <= opa_n;                                                                       // (an unused source is zero) DIV1: Rn << 1 | T
    opb <= opb_n;                                                                       // DIV1: subtract (invert) when Q == M
    x_qs <= rfa_q[31];
    opc <= opc_n;       // (a conditional branch carries its target down the store data chain: the replay pc of a wrong 'not taken')
    for (int k = 0; k < 3; k++) begin iar[k] <= iar_d[k]; ibr[k] <= ibr_d[k]; end    // operand copies of the data cache index adders (one pair per RAM lane / tags)
    x_cin <= d_xc[XC_CIN1] | (d_xc[XC_CINT] & sr_t) | (d_xc[XC_CINNT] & ~sr_t) | dsb[2];       // T is final when RR reads it (the T hazard waits for the writer to leave M1)
    x_xc <= d_xc;
    if (rstv[5]) begin x_v <= 1'b0; x_st <= 1'b0; end else begin x_v <= issue; x_st <= issue & d_st; end
    x_sz <= d_sz;
  end
endmodule
