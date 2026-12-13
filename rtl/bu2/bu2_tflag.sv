// The T bit of the incremental 200 MHz SH-4: the writer's flags are registered at the end of X (bu2_x), the select and the update of T are in M1, T is visible from M2 on
// (a reader that needs T waits for that, see bu2_rr). ts is a one-hot select prepared at decode.
module bu2_tflag (
  input  logic        clk, rst,
  input  logic        x_wt, input logic [15:0] x_ts,             // the micro-op in X writes T / how (registered at the end of RR)
  input  logic        t_c, o_ax31, o_bx31, t_eq, t_dt, t_str, t_tst, t_az, o_a31,   // flags registered at the end of X
  input  logic        s31,                                        // res_s[31] of the micro-op in M1 (registered)
  output logic        sr_t
);
  logic m1_wt; logic [15:0] m1_ts;
  wire  tv = (o_ax31 == o_bx31) & (s31 != o_ax31);
  wire  t_nxt = (m1_ts[0] & t_c) | (m1_ts[1] & ~t_c) | (m1_ts[2] & tv) | (m1_ts[3] & t_dt) | (m1_ts[6] & t_eq) | ((m1_ts[7] | m1_ts[8] | m1_ts[9] | m1_ts[10]) & t_c)
              | (m1_ts[11] & ~o_a31) | (m1_ts[12] & ~o_a31 & ~t_az) | (m1_ts[13] & t_str) | (m1_ts[14] & t_tst) | m1_ts[15];
  always_ff @(posedge clk) begin
    if (rst) m1_wt <= 1'b0; else m1_wt <= x_wt;
    m1_ts <= x_ts;
    if (rst) sr_t <= 1'b0; else if (m1_wt) sr_t <= t_nxt;
  end
endmodule
