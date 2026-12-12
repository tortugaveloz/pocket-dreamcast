// Step 2 of the bottom-up 200 MHz SH-4: the register-read / issue stage.
//   d_*   : the micro-op in RR this clock (registers); n_* : the micro-op that follows it (registers, the output of the decode pipe)
//   stall_q (a register): the micro-op in RR waits. It is formed one clock ahead from registered fields only: for the candidate of the next clock (d held, or n)
//   against the scoreboard of the next clock (X = d, M1 = X, M2 = M1).
//   Dependent ALU: the producer in X is not yet available (a bubble); in M1 / M2 it is bypassed from m1_r / m2_r; a load is waited for until it leaves M2
//   (the register file is written at the end of M2, so RR reads it the clock after).
//   Output: operand registers opa / opb / opr (X stage inputs), registered bypass selects.
module bu_rr (
  input  logic        clk, rst,
  input  logic        flush,                  // kills d and everything behind (registered by the caller)
  // current micro-op in RR
  input  logic        d_v,
  input  logic [4:0]  d_ra, d_rb, d_rr,       // source registers (physical index)
  input  logic        d_ua, d_ub, d_ur,       // used
  input  logic        d_w0, input logic [4:0] d_w0i,     // ALU-class result destination (also a pointer update)
  input  logic        d_w1, input logic [4:0] d_w1i,     // load destination
  input  logic [31:0] d_imm, input logic d_bimm,
  // next micro-op
  input  logic        n_v,
  input  logic [4:0]  n_ra, n_rb, n_rr,
  input  logic        n_ua, n_ub, n_ur,
  // results of the older micro-ops
  input  logic [31:0] m1_r, m2_r,             // ALU results in M1 / M2 (what a bypass takes)
  input  logic        wb_we0, input logic [4:0] wb_wi0, input logic [31:0] wb_wd0,    // register file write ports (end of M2)
  input  logic        wb_we1, input logic [4:0] wb_wi1, input logic [31:0] wb_wd1,
  output logic        stall_q,
  output logic        x_v, output logic [31:0] opa, opb, opr,
  output logic        x_w0, output logic [4:0] x_w0i, output logic x_w1, output logic [4:0] x_w1i
);
  // scoreboard: destinations of the micro-ops in X, M1, M2
  logic        sx_w0, sx_w1, s1_w0, s1_w1, s2_w0, s2_w1;
  logic [4:0]  sx_i0, sx_i1, s1_i0, s1_i1, s2_i0, s2_i1;
  wire         issue = d_v & ~stall_q;
  always_ff @(posedge clk) begin
    if (rst | flush) begin sx_w0 <= 0; sx_w1 <= 0; s1_w0 <= 0; s1_w1 <= 0; s2_w0 <= 0; s2_w1 <= 0; end
    else begin
      sx_w0 <= issue & d_w0; sx_w1 <= issue & d_w1; sx_i0 <= d_w0i; sx_i1 <= d_w1i;
      s1_w0 <= sx_w0; s1_w1 <= sx_w1; s1_i0 <= sx_i0; s1_i1 <= sx_i1;
      s2_w0 <= s1_w0; s2_w1 <= s1_w1; s2_i0 <= s1_i0; s2_i1 <= s1_i1;
    end
  end
  // hazard of a candidate (sources a, b, r) against the scoreboard of the next clock: X' = d (when issued), M1' = X, M2' = M1
  function automatic logic eq(input logic [4:0] a, input logic [4:0] b); eq = (a == b); endfunction
  function automatic logic hz(input logic ua, ub, ur, input logic [4:0] a, b, r, input logic xw0, xw1, input logic [4:0] xi0, xi1,
                              input logic m1w1, input logic [4:0] m1i1, input logic m2w1, input logic [4:0] m2i1);
    logic ha, hb, hr;
    ha = (xw0 & eq(a, xi0)) | (xw1 & eq(a, xi1)) | (m1w1 & eq(a, m1i1)) | (m2w1 & eq(a, m2i1));
    hb = (xw0 & eq(b, xi0)) | (xw1 & eq(b, xi1)) | (m1w1 & eq(b, m1i1)) | (m2w1 & eq(b, m2i1));
    hr = (xw0 & eq(r, xi0)) | (xw1 & eq(r, xi1)) | (m1w1 & eq(r, m1i1)) | (m2w1 & eq(r, m2i1));
    hz = (ua & ha) | (ub & hb) | (ur & hr);
  endfunction
  // (a load in M1' / M2' is waited for; a load in X' too, through xw1; the ALU results of M1' / M2' are bypassed; a result in X' is waited for through xw0)
  logic hz_hold, hz_new, stall_nx;
  always_comb begin
    // d held (stall_q = 1): X' is empty; M1' = X, M2' = M1
    hz_hold = hz(d_ua, d_ub, d_ur, d_ra, d_rb, d_rr, 1'b0, 1'b0, 5'd0, 5'd0, sx_w1, sx_i1, s1_w1, s1_i1);
    // d moves on (stall_q = 0): X' = d
    hz_new  = hz(n_ua, n_ub, n_ur, n_ra, n_rb, n_rr, d_v & d_w0, d_v & d_w1, d_w0i, d_w1i, sx_w1, sx_i1, s1_w1, s1_i1);
    stall_nx = stall_q ? (d_v & hz_hold) : (n_v & hz_new);
  end
  // bypass selects of the candidate of the next clock (registered): 0 register file, 1 m1_r, 2 m2_r.  The producer in M1' / M2' is an ALU-class write (w0)
  logic [1:0] sa_nx, sb_nx, sr_nx, sa_q, sb_q, sr_q;
  function automatic logic [1:0] bsel(input logic [4:0] a, input logic m1w0, input logic [4:0] m1i0, input logic m2w0, input logic [4:0] m2i0);
    bsel = (m1w0 & eq(a, m1i0)) ? 2'd1 : (m2w0 & eq(a, m2i0)) ? 2'd2 : 2'd0;
  endfunction
  always_comb begin
    if (stall_q) begin
      sa_nx = bsel(d_ra, sx_w0, sx_i0, s1_w0, s1_i0); sb_nx = bsel(d_rb, sx_w0, sx_i0, s1_w0, s1_i0); sr_nx = bsel(d_rr, sx_w0, sx_i0, s1_w0, s1_i0);
    end else begin
      sa_nx = bsel(n_ra, sx_w0, sx_i0, s1_w0, s1_i0); sb_nx = bsel(n_rb, sx_w0, sx_i0, s1_w0, s1_i0); sr_nx = bsel(n_rr, sx_w0, sx_i0, s1_w0, s1_i0);
    end
  end
  always_ff @(posedge clk) begin
    if (rst | flush) stall_q <= 1'b0; else stall_q <= stall_nx;
    sa_q <= sa_nx; sb_q <= sb_nx; sr_q <= sr_nx;
  end
  // register file: reads at the RR indices (registers), two write ports at the end of M2
  logic [95:0] rf_q;
  sh4_regfile #(.NR(3)) rf (.clk, .rd_idx({d_rr, d_rb, d_ra}), .rd_data(rf_q), .ls_ext(3'b000), .ls(3'b000), .lvt_nx(),
                            .we0(wb_we0), .wi0(wb_wi0), .wd0(wb_wd0), .we1(wb_we1), .wi1(wb_wi1), .wd1(wb_wd1));
  wire [31:0] ra_v = (sa_q == 2'd1) ? m1_r : (sa_q == 2'd2) ? m2_r : rf_q[31:0];
  wire [31:0] rb_v = d_bimm ? d_imm : (sb_q == 2'd1) ? m1_r : (sb_q == 2'd2) ? m2_r : rf_q[63:32];
  wire [31:0] rr_v = (sr_q == 2'd1) ? m1_r : (sr_q == 2'd2) ? m2_r : rf_q[95:64];
  always_ff @(posedge clk) begin
    if (rst | flush) x_v <= 1'b0; else x_v <= issue;
    opa <= ra_v; opb <= rb_v; opr <= rr_v;
    x_w0 <= issue & d_w0; x_w0i <= d_w0i; x_w1 <= issue & d_w1; x_w1i <= d_w1i;
  end
endmodule
