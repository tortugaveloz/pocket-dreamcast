// dc_padpull.sv : the Pocket's controllers for the Maple host by REQUEST (macro PADS_PULL with PADS_SHARE, docs/ports.md): nothing is stored per controller.
//   When dc_maple starts a frame to a port it asks (start, port); the word of that one controller is made on the APF side (clk74: the mux of cont?_key/_joy/_trig, the Pocket's button mapping and one
//   dc_padmap) and comes back through a toggle handshake: 2-flip-flop synchronised request toggle -> the clk74 side reads the port (stable since before the toggle), maps and registers the word and toggles
//   its acknowledge -> 2-flip-flop synchronised in clk -> only then is the word copied (it has not moved for at least two clk74 clocks) and `valid` raised. A new request while one is in flight waits for its
//   acknowledge; `valid` is low from the start of a request until its own word has arrived (never the word of another port or of an earlier request). Latency about 10 clk (100 MHz).
//   dat = {btn 16, lt, rt, jx, jy, j2x, j2y} as dc_maple's px_dat; conn = the pad's type is not 0. TRIG_BIN: one bit per trigger as in dc_padshare.
`default_nettype none
module dc_padpull #(
    parameter bit TRIG_BIN = 1'b0
) (
    input  wire         clk74, clk,
    input  wire [127:0] key, joy,               // clk74 domain: cont1..4_key, cont1..4_joy
    input  wire [63:0]  trig,                   // cont1..4_trig
    input  wire [1:0]   stk, dpd,               // the settings, clk74 domain
`ifdef PADPULL_TB
    input  wire [255:0] tb_word,                // the bench gives the mapped word of each port (64 bits each) and the plugged-in bits
    input  wire [3:0]   tb_conn,
`endif
`ifdef PADPULL_SKEW
    input  wire [63:0]  late,                   // the bench: bit 0 / 1 the request / acknowledge toggles are caught a clock late, the others the data's bits
`endif
    input  wire         start,                  // clk: a request for `port` (one clock)
    input  wire [1:0]   port,
    output wire         valid,                  // clk: dat / conn are the word asked for
    output wire [63:0]  dat,
    output wire         conn
);
    localparam int LW = TRIG_BIN ? 1 : 8;
    localparam int V  = 1 + 12 + 2 * LW + 16;   // {plugged in, buttons 12, lt, rt, jx, jy}
    // ---- clk74: the word of the port asked for
    reg [1:0] rq_port = 2'd0;                   // (clk domain register, stable from before the request toggle until its acknowledge)
    reg       req_tog = 1'b0, ack_tog = 1'b0;
    reg       r1 = 1'b0, r2 = 1'b0, r3 = 1'b0;
    reg [V-1:0] resp = '0;
    wire [31:0] k = key[32 * rq_port +: 32], j = joy[32 * rq_port +: 32];
    wire [15:0] t = trig[16 * rq_port +: 16];
    wire [3:0]  dpad;
    wire [7:0]  jx, jy;
    dc_padmap u_padmap (.clk(clk74), .key(k), .joy(j), .stk(stk), .dpd(dpd), .dpad(dpad), .jx(jx), .jy(jy));
    wire [11:0] btn = {k[14], k[7], k[6], k[10], dpad[0], dpad[1], dpad[2], dpad[3], k[15], k[5], k[4], k[11]};
    wire [LW-1:0] lt, rt;
    generate if (TRIG_BIN) begin : g_tb
        assign lt = k[8] | t[7];  assign rt = k[9] | t[15];
    end else begin : g_t8
        assign lt = k[8] ? 8'hFF : t[7:0];  assign rt = k[9] ? 8'hFF : t[15:8];
    end endgenerate
    wire [V-1:0] word_c;
`ifdef PADPULL_TB
    wire [63:0] tw = tb_word[64 * rq_port +: 64];
    assign word_c = {tb_conn[rq_port], tw[59:48], tw[40 +: LW], tw[32 +: LW], tw[31:16]};
`else
    assign word_c = {k[31:28] != 4'd0, btn, lt, rt, jx, jy};
`endif
`ifdef PADPULL_SKEW
    wire req_s = late[0] ? r1 : req_tog;
`else
    wire req_s = req_tog;
`endif
    always @(posedge clk74) begin
        r1 <= req_s; r2 <= r1; r3 <= r2;
        if (r2 != r3) begin resp <= word_c; ack_tog <= ~ack_tog; end
    end
    // ---- clk: the request, the acknowledge, the copy
    reg rqp = 1'b0, go = 1'b0, outst = 1'b0, vld = 1'b0;
    reg [1:0] pend = 2'd0;
    reg a1 = 1'b0, a2 = 1'b0, a3 = 1'b0;
    reg [V-1:0] d = '0;
`ifdef PADPULL_SKEW
    reg [V-1:0] resp_x = '0;
    wire ack_s = late[1] ? a1 : ack_tog;
    // the data's bits caught a clock late (a bit that was caught late the clock before is not late again)
    always @(posedge clk) resp_x <= (resp & ~late[V+1:2]) | (resp_x & late[V+1:2]);
`else
    wire [V-1:0] resp_x = resp;
    wire ack_s = ack_tog;
`endif
    wire a_edge = a2 != a3;
    always @(posedge clk) begin
        a1 <= ack_s; a2 <= a1; a3 <= a2;
        go <= 1'b0;
        if (go) req_tog <= ~req_tog;
        if (a_edge) begin d <= resp_x; outst <= 1'b0; vld <= !rqp; end
        if (start) begin pend <= port; rqp <= 1'b1; vld <= 1'b0; end
        else if (rqp && !outst) begin rq_port <= pend; outst <= 1'b1; rqp <= 1'b0; go <= 1'b1; end
    end
    assign valid = vld;
    assign conn  = d[V-1];
    wire [LW-1:0] dlt = d[16 + LW +: LW], drt = d[16 +: LW];
    wire [7:0] lt8, rt8;
    generate if (TRIG_BIN) begin : g_ob
        assign lt8 = {8{dlt[0]}}; assign rt8 = {8{drt[0]}};
    end else begin : g_ow
        assign lt8 = dlt; assign rt8 = drt;
    end endgenerate
    assign dat = {4'd0, d[16 + 2 * LW +: 12], lt8, rt8, d[15:0], 16'h8080};
endmodule
`default_nettype wire
