// dc_padmap.sv : the Pocket's controller (APF keys and stick bytes) as the Dreamcast pad's D-pad and analog stick, by the core's two settings.
//   The same rules as the Mirlo 64 core's "Stick" and "D-pad" settings.
//   Stick (the Dreamcast's analog stick):  0 the D-pad keys (full deflection)   1 the left stick   2 the right stick   3 none (at rest)
//   D-pad (the Dreamcast's D-pad):         0 none   1 the D-pad keys   2 the left stick   3 the right stick (past 64 of 127 from the centre)
//   The stick bytes (joy: left x, left y, right x, right y from the low byte up, 0x80 the centre; a lower y is up, as on the Dreamcast's) are
//   believed for a dock pad the dock calls type 3 (with analog) and for type 2 ("without") unless they are all 0x00 or all 0xFF. With a stick
//   chosen, a pad of any other type, or one whose stick is within the dead zone (12), gives the D-pad keys as the stick (the Pocket's own
//   controls have no stick; the dock's type 3 pad at rest gives the centre).
`default_nettype none
module dc_padmap (
    input  wire        clk,                     // (not used: the outputs follow the inputs, which are the system clock's registers)
    input  wire [31:0] key, joy,
    input  wire [1:0]  stk, dpd,
    output logic [3:0] dpad,                    // up, down, left, right
    output logic [7:0] jx, jy
);
    wire [3:0] typ = key[31:28];
    wire       analog = typ == 4'd3 || (typ == 4'd2 && joy != 32'd0 && joy != 32'hFFFF_FFFF);
    // the stick the Stick setting names
    wire [7:0] sx = stk[1] ? joy[23:16] : joy[7:0], sy = stk[1] ? joy[31:24] : joy[15:8];
    wire       sxc = sx > 8'd116 && sx < 8'd140, syc = sy > 8'd116 && sy < 8'd140;     // inside the dead zone
    wire       use_stick = (stk == 2'd1 || stk == 2'd2) && analog && !(sxc && syc);
    wire       from_pad  = stk == 2'd0 || ((stk == 2'd1 || stk == 2'd2) && typ != 4'd3 && !use_stick);
    wire       k_u = key[0], k_d = key[1], k_l = key[2], k_r = key[3];
    wire [7:0] kx = (k_l == k_r) ? 8'h80 : k_l ? 8'h00 : 8'hFF;
    wire [7:0] ky = (k_u == k_d) ? 8'h80 : k_u ? 8'h00 : 8'hFF;
    // the stick the D-pad setting names
    wire [7:0] dx = dpd[0] ? joy[23:16] : joy[7:0], dy = dpd[0] ? joy[31:24] : joy[15:8];
    wire       from_stick = dpd[1] && analog;
    always_comb begin
        jx = from_pad ? kx : use_stick ? (sxc ? 8'h80 : sx) : 8'h80;
        jy = from_pad ? ky : use_stick ? (syc ? 8'h80 : sy) : 8'h80;
        dpad = (dpd == 2'd1) ? {k_u, k_d, k_l, k_r}
              : from_stick    ? {dy[7:6] == 2'b00, dy[7:6] == 2'b11 && dy[5:0] != 6'd0, dx[7:6] == 2'b00, dx[7:6] == 2'b11 && dx[5:0] != 6'd0}
              : 4'b0000;
    end
endmodule
`default_nettype wire
