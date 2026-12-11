// padport_top.sv : dc_padport next to the port A chain exactly as core_top.sv writes it (the synchroniser, dc_padmap, the button wires, the
// registered mapping), the same inputs: the bench (tb_padport.cpp) checks that ports B-D's word is port A's pad_* of the same inputs.
module padport_top (
    input  wire clk,
    input  wire [31:0] key, joy, input wire [15:0] trig, input wire [1:0] stk, dpd,
    output wire [63:0] dat, output wire conn,
    output wire [63:0] ref_dat
);
    dc_padport u_port (.clk, .key, .joy, .trig, .stk, .dpd, .dat, .conn);
    reg [31:0] k1_a = 0, k1_b = 0, j1_a = 0, j1_b = 0;
    reg [15:0] t1_a = 0, t1_b = 0;
    always @(posedge clk) begin k1_a <= key; k1_b <= k1_a; j1_a <= joy; j1_b <= j1_a; t1_a <= trig; t1_b <= t1_a; end
    wire dc_a = k1_b[5], dc_b = k1_b[4], dc_x = k1_b[7], dc_y = k1_b[6];
    wire dc_c = k1_b[11], dc_z = k1_b[10], dc_d = k1_b[14], dc_start = k1_b[15];
    wire [3:0] pm_dpad_c; wire [7:0] pm_jx_c, pm_jy_c;
    reg  [3:0] pm_dpad = 4'd0; reg [7:0] pm_jx = 8'h80, pm_jy = 8'h80;
    always @(posedge clk) begin pm_dpad <= pm_dpad_c; pm_jx <= pm_jx_c; pm_jy <= pm_jy_c; end
    dc_padmap u_padmap (.clk(clk), .key(k1_b), .joy(j1_b), .stk(stk), .dpd(dpd), .dpad(pm_dpad_c), .jx(pm_jx_c), .jy(pm_jy_c));
    wire dc_up = pm_dpad[3], dc_down = pm_dpad[2], dc_left = pm_dpad[1], dc_right = pm_dpad[0];
    wire [15:0] pad_btn_dc = {4'b0000, dc_d, dc_x, dc_y, dc_z, dc_right, dc_left, dc_down, dc_up, dc_start, dc_a, dc_b, dc_c};
    wire [7:0] pad_lt = k1_b[8] ? 8'hFF : t1_b[7:0];
    wire [7:0] pad_rt = k1_b[9] ? 8'hFF : t1_b[15:8];
    // (port A's inputs reach dc_maple one clock after the registered mapping; the buttons, triggers and the registered stick of a port are the same clock here: ref is delayed to match)
    reg [63:0] r1;
    always @(posedge clk) r1 <= {pad_btn_dc, pad_lt, pad_rt, pm_jx, pm_jy, 8'h80, 8'h80};
    assign ref_dat = r1;
endmodule
