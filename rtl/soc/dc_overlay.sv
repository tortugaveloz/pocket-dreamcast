// dc_overlay.sv : two debug modules of a build that runs on the Pocket without a way to look inside (macro DBG_OVERLAY, docs/macros.md):
//   dc_vfall    a 640 x 480 raster of its own (858 x 525, the pixel enable 27/100 of clk) for when the console's video is not a 27 MHz
//               one yet (after reset the PVR runs at 13.5 MHz, and a picture the Pocket's scaler does not accept leaves its old one)
//   dc_overlay  192 squares of 8 x 8 pixels at the top left of any picture (six rows of 32): white = 1, most significant bit first
`default_nettype none
module dc_vfall (
    input  wire         clk,
    input  wire         rst,
    output logic        ce, hs, vs, de,
    output logic [23:0] rgb
);
    logic [9:0] hc, vc;
    logic [6:0] acc;
    wire  [7:0] accn = {1'b0, acc} + 8'd27;
    wire        t = accn >= 8'd100;
    always_ff @(posedge clk) begin
        acc <= t ? 7'(accn - 8'd100) : accn[6:0];
        ce <= t;
        if (t) begin
            hc <= hc == 10'd857 ? 10'd0 : hc + 10'd1;
            if (hc == 10'd857) vc <= vc == 10'd524 ? 10'd0 : vc + 10'd1;
            de <= hc >= 10'd122 && hc < 10'd762 && vc >= 10'd36 && vc < 10'd516;
            hs <= hc < 10'd62;
            vs <= vc < 10'd6;
        end
        if (rst) begin acc <= '0; hc <= '0; vc <= '0; end
    end
    assign rgb = 24'h000000;
endmodule

module dc_overlay #(parameter int N = 224, parameter int H = 56, parameter int W = 32) (
    input  wire         clk,
    input  wire         ce, hs, vs, de,
    input  wire  [23:0] rgb,
    input  wire  [N-1:0] data,
    output logic        o_hs, o_vs, o_de,
    output logic [23:0] o_rgb
);
    logic [9:0] x, y;
    logic       pde, pvs;
    always_ff @(posedge clk) if (ce) begin
        pde <= de; pvs <= vs;
        if (vs && !pvs) y <= '0;
        else if (pde && !de) y <= y + 10'd1;
        x <= de ? x + 10'd1 : 10'd0;
        o_hs <= hs; o_vs <= vs; o_de <= de;
        o_rgb <= (de && y < 10'(H) && x < 10'(W * 8)) ?
                 ((x[2:0] == 3'd0 || y[2:0] == 3'd0) ? 24'h000000 : data[N - 1 - (y[6:3] * W + x[7:3])] ? 24'hF0F0F0 : 24'h303030) : rgb;
    end
endmodule
`default_nettype wire
