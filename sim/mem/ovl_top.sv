module ovl_top (input wire clk, input wire rst, input wire [127:0] data, output wire ce, o_hs, o_vs, o_de, output wire [23:0] o_rgb);
    wire f_ce, f_hs, f_vs, f_de; wire [23:0] f_rgb;
    dc_vfall u_f (.clk, .rst, .ce(f_ce), .hs(f_hs), .vs(f_vs), .de(f_de), .rgb(f_rgb));
    dc_overlay u_o (.clk, .ce(f_ce), .hs(f_hs), .vs(f_vs), .de(f_de), .rgb(f_rgb), .data, .o_hs, .o_vs, .o_de, .o_rgb);
    assign ce = f_ce;
endmodule
