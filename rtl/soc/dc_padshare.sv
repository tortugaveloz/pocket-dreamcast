// dc_padshare.sv : the Pocket's controllers 2 .. 4 (and, with FIRST = 0, controller 1) for the Maple host through ONE synchroniser and ONE dc_padmap (macro PADS_SHARE, docs/ports.md).
//   clk74 side (the APF's domain: cont?_key / _joy / _trig and the Stick / D-pad settings are registers there): a counter rotates over the controllers, each held 16 clocks
//     (about 0.22 us); the selected controller's words go through the Pocket's button mapping and dc_padmap, and the MAPPED word (port number 2 bits, plugged-in bit, 12 buttons,
//     the triggers, the stick bytes) is registered: one bus of W bits (33 with TRIG_BIN, 47 without).
//   clk side (100 MHz): that bus crosses once (2 flip-flops), and a sample is taken into its port's register when two successive samples are the same (value and port number): a
//     bit that is caught late while the bus changes (a different port's word, or a word being replaced) gives a sample that differs from the next one and is dropped. A change in
//     the controller reaches the register within one rotation (4 x 16 clk74 clocks = 0.86 us) plus about four clocks; docs/ports.md.
//   TRIG_BIN: the triggers are one bit each (the 8-bit trigger's top bit, or L1 / R1) and the Maple condition gets 0x00 / 0xFF; without it they are the 8-bit values as in player 1's chain.
//   Output per controller: {btn 16, lt, rt, jx, jy, j2x, j2y} as dc_maple's px_dat (controller 1 in 63:0; the slots outside FIRST .. PORTS-1 are zero) and the plugged-in bits.
`default_nettype none
module dc_padshare #(
    parameter int PORTS    = 4,                 // controllers 1 .. PORTS are served (PORTS = the macro PADS)
    parameter int FIRST    = 1,                 // the first one: 1 = controller 2 (port B) on, 0 = controller 1 too
    parameter bit TRIG_BIN = 1'b0
) (
    input  wire         clk74, clk,
    input  wire [127:0] key, joy,               // clk74 domain: cont1..4_key, cont1..4_joy (controller 1 in 31:0)
    input  wire [63:0]  trig,                   // cont1..4_trig (16 bits each)
    input  wire [1:0]   stk, dpd,               // the settings, clk74 domain
`ifdef PADSHARE_SKEW
    input  wire [63:0]  late,                   // the bench: bits of the crossing that are caught one clock late (a flip-flop that resolved the other way)
`endif
    output wire [255:0] dat,
    output wire [3:0]   conn
);
    localparam int NSL = PORTS - FIRST;         // slots in the rotation
    localparam int LW  = TRIG_BIN ? 1 : 8;      // bits of a trigger
    localparam int W   = 2 + 1 + 12 + 2 * LW + 16;
    // ---- clk74: the rotation, the selected controller through the mapping
    reg [3:0] cnt = 4'd0;
    reg [1:0] r = 2'd0;
    always @(posedge clk74) begin
        cnt <= cnt + 4'd1;
        if (cnt == 4'd15) r <= (r == 2'(NSL - 1)) ? 2'd0 : r + 2'd1;
    end
    wire [1:0]  p = 2'(FIRST) + r;
    wire [31:0] k = key[32 * p +: 32], j = joy[32 * p +: 32];
    wire [15:0] t = trig[16 * p +: 16];
    wire [3:0]  dpad;
    wire [7:0]  jx, jy;
    dc_padmap u_padmap (.clk(clk74), .key(k), .joy(j), .stk(stk), .dpd(dpd), .dpad(dpad), .jx(jx), .jy(jy));
    // the Pocket's face buttons by position as the Dreamcast's (core_top.sv): C B A Start Up Down Left Right Z Y X D
    wire [11:0] btn = {k[14], k[7], k[6], k[10], dpad[0], dpad[1], dpad[2], dpad[3], k[15], k[5], k[4], k[11]};
    wire [LW-1:0] lt, rt;
    generate if (TRIG_BIN) begin : g_tb
        assign lt = k[8] | t[7];  assign rt = k[9] | t[15];
    end else begin : g_t8
        assign lt = k[8] ? 8'hFF : t[7:0];  assign rt = k[9] ? 8'hFF : t[15:8];
    end endgenerate
    reg [W-1:0] bus_r = '0;
    always @(posedge clk74) bus_r <= {p, k[31:28] != 4'd0, btn, lt, rt, jx, jy};
    // ---- clk: one crossing, the repeat check, a register per controller
    reg [W-1:0] s1 = '0, s2 = '0, s3 = '0;
    always @(posedge clk) begin
`ifdef PADSHARE_SKEW
        s1 <= (bus_r & ~late[W-1:0]) | (s1 & late[W-1:0]);
`else
        s1 <= bus_r;
`endif
        s2 <= s1; s3 <= s2;
    end
    wire        same = s2 == s3;
    wire [1:0]  sp   = s2[W-1 -: 2];
    // one register per controller: {plugged in, 12 buttons, lt, rt, jx, jy}
    genvar g;
    generate for (g = 0; g < 4; g = g + 1) begin : g_o
        if (g >= FIRST && g < PORTS) begin : g_on
            reg [W-3:0] v = {1'b0, 12'd0, {(2 * LW){1'b0}}, 8'h80, 8'h80};
            always @(posedge clk) if (same && sp == g) v <= s2[W-3:0];
            wire [LW-1:0] vlt = v[16 + LW +: LW];
            wire [LW-1:0] vrt = v[16 +: LW];
            wire [7:0] lt8, rt8;
            if (TRIG_BIN) begin : g_b
                assign lt8 = {8{vlt[0]}}; assign rt8 = {8{vrt[0]}};
            end else begin : g_w
                assign lt8 = vlt; assign rt8 = vrt;
            end
            assign dat[64 * g +: 64] = {4'd0, v[16 + 2 * LW +: 12], lt8, rt8, v[15:0], 16'h8080};
            assign conn[g] = v[W-3];
        end else begin : g_off
            assign dat[64 * g +: 64] = 64'd0; assign conn[g] = 1'b0;
        end
    end endgenerate
endmodule
`default_nettype wire
