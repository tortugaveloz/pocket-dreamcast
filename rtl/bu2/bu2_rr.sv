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
  input  logic        flush,                      // kills d and everything behind (a register: the kill copy of the redirect)
  output logic        stall_q,
  output logic [5:0]  stall_c,                    // copies of stall_q (enables of the stages in front and of d_*, one copy per group of ~50-100 loads)
  // candidate (decode stage B)
  input  logic        u_br, u_bt, u_bf, u_dly, u_wpr, u_ind, u_rts, input logic [31:0] u_tgt, u_pc4,
  output logic [2:0]  redir_vv, output logic [31:0] redir_pc,          // the redirect of the fetch (three copies of one register)
  input  logic        u_uc, u_st, u_adjc, u_m1c, input logic [1:0] u_sz, input logic [4:0] u_rc,
  output logic        x_st, output logic [1:0] x_sz, output logic [31:0] opc,
  input  logic        seq_nx,                     // the front waits one clock: the decoder re-emits the instruction in stage C (second micro-op)
  input  logic        u_v, u_ua, u_ub, u_w0, u_wt, u_bimm, u_adja, u_adjb, u_m1a, u_m1b, u_m2a, u_m2b, u_m3a, u_m3b, u_m2c, u_m3c, u_wp11, u_wp13, u_wp2, u_wp3, u_ld, u_pcimm, u_sec,
  input  logic [TSW-1:0] u_ts,
  output logic        d_w0_o, d_wt_o, d_ld_o, x_w0_o, x_ld_o, m1_w0_o, m1_ld_o, output logic [4:0] d_w0i_o, x_w0i_o, m1_w0i_o,
  output logic        x_ldv, input logic [31:0] ld_val,   // load in X; the aligned load data (M2)
  input  logic        sr_t, sr_tb,                 // T (bu2_tflag), a copy for the branch logic
  output logic        x_wt, output logic [TSW-1:0] x_ts,
  input  logic [4:0]  u_ra, u_rb, u_w0i,
  input  logic [31:0] u_imm,
  input  logic [XCW-1:0] u_xc,
  // result of the micro-op in M1
  input  logic [31:0] m1_s, m1_o, m1_h, m1_p,   // adder / logic / shift / permutation results of the micro-op in M1 (the groups that are not selected are 0; the producer's type selects adder or not)
  output logic        m1_add,                 // the micro-op in M1 is an adder result
  output logic [31:0] m1_r,
  // X stage inputs
  output logic        x_v,
  (* preserve *) output logic [31:0] opa, opb, (* preserve *) output logic x_cin,
  output logic [XCW-1:0] x_xc,
  // register file write (end of M1)
  output logic        wb_we, output logic [4:0] wb_wi, output logic [31:0] wb_wd
);
  // ---- RR stage registers (enable: no stall)
  logic        d_br, d_wpr, d_ind, d_rts, d_nbt, d_nbf, d_dun, d_dbt, d_dbf; logic [31:0] d_tgt, d_pc4;     // d_nbt / d_nbf: BT / BF without slot; d_dun: BRA BSR RTS; d_dbt / d_dbf: BT/S BF/S
  logic        d_v, d_w0, d_wt, d_ubq, d_uaq, d_ucq, d_ld, d_sec; logic [4:0] d_w0i; logic [TSW-1:0] d_ts; (* dont_merge, preserve *) logic [3:0][4:0] d_rac, d_rbc, d_rcc; logic d_st; logic [1:0] d_sz; logic [31:0] d_immg; logic [XCW-1:0] d_xc;   // (read indices: four copies each; the immediate is gated by bimm)
  // ---- scoreboard: destinations issued 1 / 2 clocks ago (X, M1)
  (* dont_merge, preserve *) logic [4:0] d_w0ic, sx_ic, s1_ic;     // copies of the destination indices for the decoder's compares
  logic        sx_w, s1_w, s2_w, s3_w, sxl, s1l, s2l; logic [4:0] sx_i, s1_i, s2_i, s3_i;   // every writer is written to the register file at the end of M3 (program order, one port)
  (* dont_merge, preserve *) logic [5:0] sc;
  assign stall_c = sc;
  wire         issue = d_v & ~stall_q & ~flush;        // (a flushed micro-op in RR has no effect)
  always_ff @(posedge clk) begin
    if (rst) begin sx_w <= 1'b0; s1_w <= 1'b0; s2_w <= 1'b0; s3_w <= 1'b0; sxl <= 1'b0; s1l <= 1'b0; s2l <= 1'b0; end
    else begin sx_w <= issue & d_w0; sxl <= issue & d_ld; s1_w <= sx_w; s1l <= sxl; s2_w <= s1_w; s2l <= s1l; s3_w <= s2_w; end
    sx_i <= d_w0i; s1_i <= sx_i; s2_i <= s1_i; s3_i <= s2_i; sx_ic <= d_w0i; s1_ic <= sx_i;
  end
  assign x_w0_o = sx_w; assign x_ld_o = sxl; assign x_w0i_o = sx_i; assign x_ldv = sxl; assign m1_w0_o = s1_w; assign m1_ld_o = s1l; assign m1_w0i_o = s1_i;
  // ---- fresh hazard flags of the candidate (it enters RR at the end of this clock when ~stall_q): producers at RR time are d (in X: stall), X (in M1: bypass)
  function automatic logic eq5(input logic [4:0] a, input logic [4:0] b); eq5 = ((a[2:0] == b[2:0]) & (a[4:3] == b[4:3])); endfunction
  assign d_w0_o = d_w0; assign d_wt_o = d_wt; assign d_ld_o = d_ld; assign d_w0i_o = d_w0i;
  logic fa0, fb0, fc0;                               // wait: the producer is in X
  (* dont_merge, preserve *) logic [3:0] fa1s, fa1o, fb1s, fb1o, fc1s, fc1o, fa2, fb2, fc2, fa3, fb3, fc3, fa_rf, fb_rf, fc_rf;   // take m1_s / m1_x / m2_r / m3_r / the register file; four copies each (8 data bits per copy)
  logic [1:0] rem_q;                                      // clocks to wait after this one (a reader of a load or of T waits up to 3 clocks)
  wire  stall_nx = stall_q ? (rem_q != 2'd0) : (u_wp11 | u_wp13 | u_wp2 | u_wp3);        // (the dependency flags are registers: compared at the entry of stage C)
  wire  xadd = x_xc[XC_ADD];
  always_ff @(posedge clk) begin
    if (rst | flush) begin stall_q <= 1'b0; sc <= 6'b0; rem_q <= 2'd0; end
    else begin stall_q <= stall_nx; sc <= {{4{stall_nx}}, {2{stall_nx | seq_nx}}}; rem_q <= stall_q ? (rem_q - {1'b0, rem_q != 2'd0}) : (u_wp13 ? 2'd2 : u_wp2 ? 2'd1 : 2'd0); end
    if (stall_q) begin                                       // RR waits: the producers move on (m3 has been written to the register file)
      fa0 <= 1'b0; fa1s <= {4{fa0 & xadd}}; fa1o <= {4{fa0 & ~xadd}}; fa2 <= {4{fa1s[0] | fa1o[0]}}; fa3 <= fa2; fa_rf <= {4{~(fa0 | fa1s[0] | fa1o[0] | fa2[0]) & d_uaq}};
      fb0 <= 1'b0; fb1s <= {4{fb0 & xadd}}; fb1o <= {4{fb0 & ~xadd}}; fb2 <= {4{fb1s[0] | fb1o[0]}}; fb3 <= fb2; fb_rf <= {4{~(fb0 | fb1s[0] | fb1o[0] | fb2[0]) & ~d_xc[XC_BIMM] & d_ubq}};
      fc0 <= 1'b0; fc1s <= {4{fc0 & xadd}}; fc1o <= {4{fc0 & ~xadd}}; fc2 <= {4{fc1s[0] | fc1o[0]}}; fc3 <= fc2; fc_rf <= {4{~(fc0 | fc1s[0] | fc1o[0] | fc2[0]) & d_ucq}};
    end else begin                                           // a new micro-op enters RR
      fa0 <= u_adja; fa1s <= {4{u_m1a & xadd}}; fa1o <= {4{u_m1a & ~xadd}}; fa2 <= {4{u_m2a}}; fa3 <= {4{u_m3a}}; fa_rf <= {4{~(u_adja | u_m1a | u_m2a | u_m3a) & u_ua}};
      fb0 <= u_adjb; fb1s <= {4{u_m1b & xadd}}; fb1o <= {4{u_m1b & ~xadd}}; fb2 <= {4{u_m2b}}; fb3 <= {4{u_m3b}}; fb_rf <= {4{~(u_adjb | u_m1b | u_m2b | u_m3b) & ~u_xc[XC_BIMM] & u_ub}};
      fc0 <= u_adjc; fc1s <= {4{u_m1c & xadd}}; fc1o <= {4{u_m1c & ~xadd}}; fc2 <= {4{u_m2c}}; fc3 <= {4{u_m3c}}; fc_rf <= {4{~(u_adjc | u_m1c | u_m2c | u_m3c) & u_uc}};
    end
  end
  always_ff @(posedge clk) begin
    if (~stall_c[3]) begin for (int k = 0; k < 4; k++) begin d_rac[k] <= u_ra; d_rbc[k] <= u_rb; d_rcc[k] <= u_rc; end d_ubq <= u_ub; d_uaq <= u_ua; d_ucq <= u_uc; d_st <= u_st; d_sz <= u_sz; d_w0i <= u_w0i; d_w0ic <= u_w0i; end
    if (~stall_c[4]) d_immg <= (u_imm & {32{u_bimm}}) | (u_tgt & {32{u_pcimm}});
    if (~stall_c[5]) d_xc <= u_xc;
    if (rst | flush) begin d_v <= 1'b0; d_w0 <= 1'b0; d_wt <= 1'b0; d_ld <= 1'b0; end
    else if (~stall_c[3]) begin d_v <= u_v; d_w0 <= u_w0; d_wt <= u_wt; d_ld <= u_ld; d_sec <= u_sec; end
    if (~stall_c[5]) begin d_ts <= u_ts; d_tgt <= u_tgt; d_pc4 <= u_pc4; end
    if (rst | flush) d_br <= 1'b0; else if (~stall_c[3]) d_br <= u_br & u_v;
    if (~stall_c[3]) begin d_nbt <= u_bt & ~u_dly; d_nbf <= u_bf & ~u_dly; d_dun <= u_dly & ~u_ind & ~u_bt & ~u_bf; d_dbt <= u_bt & u_dly; d_dbf <= u_bf & u_dly; d_wpr <= u_wpr; d_ind <= u_ind; d_rts <= u_rts; end
  end
  // ---- register file: read at the RR indices, one write port at the end of M1
  logic [31:0] rfa_q, rfb_q, rfc_q;
  // ---- branches: a relative one (and RTS) is resolved at RR (T is final there: the T hazard has waited), a register-indirect one (JMP / JSR) at X (its target is operand a).
  //      A taken branch without delay slot redirects at once; one with a delay slot redirects when the slot issues. The redirect is a register (three copies): the micro-ops behind
  //      the branch (and behind its slot) are killed by it (flush) in the clock after.
  logic slot_pend, x_ind;
  wire  tkc     = (d_nbt & sr_t) | (d_nbf & ~sr_t) | d_dun | (d_dbt & sr_t) | (d_dbf & ~sr_t);       // the relative / RTS branch in RR is taken (T is final: the T hazard has waited)
  wire  rel_tk  = issue & d_br & tkc;
  wire  fire_g  = (d_nbt & sr_t) | (d_nbf & ~sr_t) | slot_pend | x_ind;                              // (non-delayed taken) | the slot of a delayed branch is next
  wire  fire    = issue & ~d_sec & fire_g;   // (the PR write of BSR / JSR sits between the branch and its slot: it is not the slot)
  (* dont_merge, preserve *) logic [2:0] rvc;
  assign redir_vv = rvc;
  always_ff @(posedge clk) begin
    if (rst) begin rvc <= 3'b000; slot_pend <= 1'b0; x_ind <= 1'b0; end
    else begin
      rvc <= {3{fire}};
      if (fire | flush) slot_pend <= 1'b0; else if (issue & ((d_dun) | (d_dbt & sr_t) | (d_dbf & ~sr_t)) | x_ind) slot_pend <= 1'b1;
      x_ind <= issue & d_br & d_ind & ~flush;
    end
    if (rel_tk) redir_pc <= d_tgt; else if (x_ind) redir_pc <= opa;
  end
  // ---- T: x_wt / x_ts go to bu2_tflag (select and update in M1)
  always_ff @(posedge clk) begin
    if (rst | flush) x_wt <= 1'b0; else x_wt <= d_wt & issue;
    x_ts <= d_ts;
  end
  always_ff @(posedge clk) m1_add <= x_xc[XC_ADD];
  wire [31:0] m1_x = m1_o | m1_h | m1_p;
  assign m1_r = m1_add ? m1_s : m1_x;                // (the register file write data)
  logic [31:0] m2_r, m3_r;
  always_ff @(posedge clk) begin m2_r <= m1_r; m3_r <= s2l ? ld_val : m2_r; end        // (M2: the load data joins here, aligned in the same clock)
  bu2_rf rf (.clk, .ra_idx(d_rac), .rb_idx(d_rbc), .rc_idx(d_rcc), .ra_data(rfa_q), .rb_data(rfb_q), .rc_data(rfc_q), .we(s3_w), .wi(s3_i), .wd(m3_r));
  assign wb_we = s3_w; assign wb_wi = s3_i; assign wb_wd = m3_r;
  always_ff @(posedge clk) begin
    for (int k = 0; k < 4; k++) begin
      opa[8*k +: 8] <= ({8{fa1s[k]}} & m1_s[8*k +: 8]) | ({8{fa1o[k]}} & m1_x[8*k +: 8]) | ({8{fa2[k]}} & m2_r[8*k +: 8]) | ({8{fa3[k]}} & m3_r[8*k +: 8]) | ({8{fa_rf[k]}} & rfa_q[8*k +: 8]);
      opb[8*k +: 8] <= ({8{fb1s[k]}} & m1_s[8*k +: 8]) | ({8{fb1o[k]}} & m1_x[8*k +: 8]) | ({8{fb2[k]}} & m2_r[8*k +: 8]) | ({8{fb3[k]}} & m3_r[8*k +: 8]) | ({8{fb_rf[k]}} & rfb_q[8*k +: 8]) | d_immg[8*k +: 8];
      opc[8*k +: 8] <= ({8{fc1s[k]}} & m1_s[8*k +: 8]) | ({8{fc1o[k]}} & m1_x[8*k +: 8]) | ({8{fc2[k]}} & m2_r[8*k +: 8]) | ({8{fc3[k]}} & m3_r[8*k +: 8]) | ({8{fc_rf[k]}} & rfc_q[8*k +: 8]);
    end
    x_cin <= d_xc[XC_CIN1] | (d_xc[XC_CINT] & sr_t) | (d_xc[XC_CINNT] & ~sr_t);       // T is final when RR reads it (the T hazard waits for the writer to leave M1)
    x_xc <= d_xc;
    if (rst) begin x_v <= 1'b0; x_st <= 1'b0; end else begin x_v <= issue; x_st <= issue & d_st; end
    x_sz <= d_sz;
  end
endmodule
