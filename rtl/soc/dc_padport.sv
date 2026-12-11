// dc_padport.sv : one more controller of the Pocket (cont2 .. cont4 of the APF) as the Maple host takes it (ports B, C, D; macro PADS, docs/ports.md):
//   the clk_74a -> clk synchroniser of the key / stick / trigger words, dc_padmap (the Stick and D-pad settings of port A's pad), the Pocket's buttons
//   by position as the Dreamcast's (docs/periph.md; the same as core_top's for port A) and one register stage, in the word dc_maple reads:
//   {btn 16 (C B A Start Up Down Left Right Z Y X D, 1 = pressed), lt, rt, jx, jy, j2x, j2y}. conn: the APF's controller type (key 31:28) is not 0.
`default_nettype none
module dc_padport (
    input  wire        clk,
    input  wire [31:0] key, joy,                // clk_74a domain: cont?_key / cont?_joy
    input  wire [15:0] trig,                    // cont?_trig
    input  wire [1:0]  stk, dpd,                // the settings (clk domain)
    output reg  [63:0] dat,
    output reg         conn
);
    reg [31:0] k_a = 0, k_b = 0, j_a = 0, j_b = 0;
    reg [15:0] t_a = 0, t_b = 0;
    always @(posedge clk) begin
        k_a <= key;  k_b <= k_a;
        j_a <= joy;  j_b <= j_a;
        t_a <= trig; t_b <= t_a;
    end
    wire [3:0] dpad;
    wire [7:0] jx, jy;
    dc_padmap u_padmap (.clk(clk), .key(k_b), .joy(j_b), .stk(stk), .dpd(dpd), .dpad(dpad), .jx(jx), .jy(jy));
    wire dc_a = k_b[5], dc_b = k_b[4], dc_x = k_b[7], dc_y = k_b[6];
    wire dc_c = k_b[11], dc_z = k_b[10], dc_d = k_b[14], dc_start = k_b[15];
    wire dc_up = dpad[3], dc_down = dpad[2], dc_left = dpad[1], dc_right = dpad[0];
    wire [15:0] btn = {4'b0000, dc_d, dc_x, dc_y, dc_z, dc_right, dc_left, dc_down, dc_up, dc_start, dc_a, dc_b, dc_c};
    wire [7:0] lt = k_b[8] ? 8'hFF : t_b[7:0];
    wire [7:0] rt = k_b[9] ? 8'hFF : t_b[15:8];
    always @(posedge clk) begin
        dat  <= {btn, lt, rt, jx, jy, 8'h80, 8'h80};
        conn <= k_b[31:28] != 4'd0;
    end
endmodule
`default_nettype wire
