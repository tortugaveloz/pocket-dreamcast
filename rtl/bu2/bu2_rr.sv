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
  input  logic        flush,                      // kills d and everything behind (a register of the caller)
  output logic        stall_q,
  output logic [5:0]  stall_c,                    // copies of stall_q (enables of the stages in front and of d_*, one copy per group of ~50-100 loads)
  // candidate (decode stage B)
  input  logic        u_v, u_ua, u_ub, u_w0, u_wt, u_bimm, u_adja, u_adjb, u_m1a, u_m1b, u_tw1, u_tw2,
  input  logic [15:0] u_ts,
  output logic        d_w0_o, d_wt_o, output logic [4:0] d_w0i_o,
  input  logic        t_c, o_ax31, o_bx31,        // flags of the adder, registered at the end of X
  output logic        sr_t,
  input  logic [4:0]  u_ra, u_rb, u_w0i,
  input  logic [31:0] u_imm,
  input  logic [XCW-1:0] u_xc,
  // result of the micro-op in M1
  input  logic [31:0] m1_s, m1_o,            // adder / other results of the micro-op in M1 (the producer's type selects)
  output logic        m1_add,                 // the micro-op in M1 is an adder result
  output logic [31:0] m1_r,
  // X stage inputs
  output logic        x_v,
  (* preserve *) output logic [31:0] opa, opb, (* preserve *) output logic x_cin,
  output logic [XCW-1:0] x_xc,
  // register file write (end of M1)
  output logic        wb_we, output logic [4:0] wb_wi
);
  // ---- RR stage registers (enable: no stall)
  logic        d_v, d_w0, d_wt; logic [4:0] d_w0i; logic [15:0] d_ts; (* dont_merge, preserve *) logic [3:0][4:0] d_rac, d_rbc; logic [31:0] d_immg; logic [XCW-1:0] d_xc;   // (read indices: four copies each; the immediate is gated by bimm)
  // ---- scoreboard: destinations issued 1 / 2 clocks ago (X, M1)
  logic        sx_w, s1_w; logic [4:0] sx_i, s1_i;
  (* dont_merge, preserve *) logic [5:0] sc;
  assign stall_c = sc;
  wire         issue = d_v & ~stall_q;
  always_ff @(posedge clk) begin
    if (rst) sx_w <= 1'b0; else sx_w <= issue & d_w0 & ~flush;       // (a flush kills the micro-op in RR; the older ones stay)
    if (rst) s1_w <= 1'b0; else s1_w <= sx_w;
    sx_i <= d_w0i; s1_i <= sx_i;
  end
  // ---- fresh hazard flags of the candidate (it enters RR at the end of this clock when ~stall_q): producers at RR time are d (in X: stall), X (in M1: bypass)
  function automatic logic eq5(input logic [4:0] a, input logic [4:0] b); eq5 = ((a[2:0] == b[2:0]) & (a[4:3] == b[4:3])); endfunction
  assign d_w0_o = d_w0; assign d_wt_o = d_wt; assign d_w0i_o = d_w0i;
  logic fa0, fb0;                               // wait: the producer is in X
  (* dont_merge, preserve *) logic [3:0] fa1s, fa1o, fb1s, fb1o, fa_rf, fb_rf;      // take m1_s / m1_o / take the register file; four copies each (8 data bits per copy)
  logic more_q;                                           // wait one more clock after this one (the T writer was directly in front: T is updated at the end of M1)
  wire  stall_nx = stall_q ? more_q : (u_adja | u_adjb | u_tw1 | u_tw2);        // (the dependency flags are registers: compared at the entry of stage C)
  always_ff @(posedge clk) begin
    if (rst | flush) begin stall_q <= 1'b0; sc <= 6'b0; more_q <= 1'b0; end
    else begin stall_q <= stall_nx; sc <= {6{stall_nx}}; more_q <= ~stall_q & u_tw2; end
    if (stall_q) begin                                       // RR waits: the producer moves on
      fa0 <= 1'b0; fa1s <= {4{fa0 & x_xc[XC_ADD]}}; fa1o <= {4{fa0 & ~x_xc[XC_ADD]}}; fa_rf <= {4{~fa0}};                      // (what was in M1 is in the register file now)
      fb0 <= 1'b0; fb1s <= {4{fb0 & x_xc[XC_ADD]}}; fb1o <= {4{fb0 & ~x_xc[XC_ADD]}}; fb_rf <= {4{~fb0 & ~d_xc[XC_BIMM]}};
    end else begin                                           // a new micro-op enters RR
      fa0 <= u_adja; fa1s <= {4{u_m1a & ~u_adja & x_xc[XC_ADD]}}; fa1o <= {4{u_m1a & ~u_adja & ~x_xc[XC_ADD]}}; fa_rf <= {4{~(u_adja | u_m1a)}};
      fb0 <= u_adjb; fb1s <= {4{u_m1b & ~u_adjb & x_xc[XC_ADD]}}; fb1o <= {4{u_m1b & ~u_adjb & ~x_xc[XC_ADD]}}; fb_rf <= {4{~(u_adjb | u_m1b) & ~u_xc[XC_BIMM]}};
    end
  end
  always_ff @(posedge clk) begin
    if (~stall_c[3]) begin for (int k = 0; k < 4; k++) begin d_rac[k] <= u_ra; d_rbc[k] <= u_rb; end d_w0i <= u_w0i; end
    if (~stall_c[4]) d_immg <= u_imm & {32{u_bimm}};
    if (~stall_c[5]) d_xc <= u_xc;
    if (rst | flush) begin d_v <= 1'b0; d_w0 <= 1'b0; d_wt <= 1'b0; end
    else if (~stall_c[3]) begin d_v <= u_v; d_w0 <= u_w0; d_wt <= u_wt; end
    if (~stall_c[5]) d_ts <= u_ts;
  end
  // ---- register file: read at the RR indices, one write port at the end of M1
  logic [31:0] rfa_q, rfb_q;
  // ---- T: the writer's flags are registered at the end of X; the select and the update of T are in M1 (T is visible from M2 on)
  logic x_wt, m1_wt; logic [2:0] x_ts, m1_ts;
  wire  m1_tv = (o_ax31 == o_bx31) & (m1_s[31] != o_ax31);
  wire  t_nxt = (m1_ts[0] & t_c) | (m1_ts[1] & ~t_c) | (m1_ts[2] & m1_tv);
  always_ff @(posedge clk) begin
    if (rst | flush) x_wt <= 1'b0; else x_wt <= d_wt & issue;
    if (rst) m1_wt <= 1'b0; else m1_wt <= x_wt;
    x_ts <= d_ts[2:0]; m1_ts <= x_ts;
    if (rst) sr_t <= 1'b0; else if (m1_wt) sr_t <= t_nxt;
  end
  always_ff @(posedge clk) m1_add <= x_xc[XC_ADD];
  assign m1_r = m1_add ? m1_s : m1_o;                // (the register file write data)
  bu2_rf rf (.clk, .ra_idx(d_rac), .rb_idx(d_rbc), .ra_data(rfa_q), .rb_data(rfb_q), .we(s1_w), .wi(s1_i), .wd(m1_r));
  assign wb_we = s1_w; assign wb_wi = s1_i;
  always_ff @(posedge clk) begin
    for (int k = 0; k < 4; k++) begin
      opa[8*k +: 8] <= ({8{fa1s[k]}} & m1_s[8*k +: 8]) | ({8{fa1o[k]}} & m1_o[8*k +: 8]) | ({8{fa_rf[k]}} & rfa_q[8*k +: 8]);
      opb[8*k +: 8] <= ({8{fb1s[k]}} & m1_s[8*k +: 8]) | ({8{fb1o[k]}} & m1_o[8*k +: 8]) | ({8{fb_rf[k]}} & rfb_q[8*k +: 8]) | d_immg[8*k +: 8];
    end
    x_cin <= d_xc[XC_CIN1] | (d_xc[XC_CINT] & sr_t) | (d_xc[XC_CINNT] & ~sr_t);       // T is final when RR reads it (the T hazard waits for the writer to leave M1)
    x_xc <= d_xc;
    if (rst) x_v <= 1'b0; else x_v <= issue & ~flush;
  end
endmodule
