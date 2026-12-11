// padpull_top.sv : dc_padpull (built with PADPULL_SKEW) and, per controller, the word it must return, made with dc_padmap and the mapping of core_top.sv straight from the inputs.
module padpull_top #(parameter bit TRIG_BIN = 1'b0) (
    input  wire clk74, clk,
    input  wire [127:0] key, joy, input wire [63:0] trig, input wire [1:0] stk, dpd, input wire [63:0] late,
    input  wire start, input wire [1:0] port,
    output wire valid, output wire [63:0] dat, output wire conn,
    output wire [255:0] ref_dat, output wire [3:0] ref_conn
);
    dc_padpull #(.TRIG_BIN(TRIG_BIN)) u (.clk74, .clk, .key, .joy, .trig, .stk, .dpd, .late, .start, .port, .valid, .dat, .conn);
    genvar g;
    generate for (g = 0; g < 4; g = g + 1) begin : g_r
        wire [31:0] k = key[32*g +: 32], j = joy[32*g +: 32]; wire [15:0] t = trig[16*g +: 16];
        wire [3:0] dpad; wire [7:0] jx, jy;
        dc_padmap u_pm (.clk(clk), .key(k), .joy(j), .stk(stk), .dpd(dpd), .dpad(dpad), .jx(jx), .jy(jy));
        wire [7:0] lt = TRIG_BIN ? {8{k[8] | t[7]}} : (k[8] ? 8'hFF : t[7:0]);
        wire [7:0] rt = TRIG_BIN ? {8{k[9] | t[15]}} : (k[9] ? 8'hFF : t[15:8]);
        wire [15:0] btn = {4'b0000, k[14], k[7], k[6], k[10], dpad[0], dpad[1], dpad[2], dpad[3], k[15], k[5], k[4], k[11]};
        assign ref_dat[64*g +: 64] = {btn, lt, rt, jx, jy, 8'h80, 8'h80}; assign ref_conn[g] = k[31:28] != 4'd0;
    end endgenerate
endmodule
