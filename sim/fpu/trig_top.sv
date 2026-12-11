module trig_top (input wire clk, rst, start, input wire [15:0] angle, output wire done, output wire [31:0] o_sin, o_cos);
    wire fv, fo; wire [31:0] fa, fb, fc, fr;
    sh4_fpu_trig t (.clk, .rst, .start, .angle, .fma_v(fv), .fma_a(fa), .fma_b(fb), .fma_c(fc), .fma_ov(fo), .fma_res(fr), .done, .o_sin, .o_cos);
    sh4_fpu_fma f (.clk, .rst, .in_v(fv), .in_op(2'd3), .in_chain(2'd0), .in_a(fa), .in_b(fb), .in_c(fc), .in_rm(1'b0), .in_dn(1'b1),
`ifdef FPUSHARE_FLOAT
                   .in_fl(1'b0), .in_i(32'd0),
`ifdef FPUSHARE_FTRC
                   .in_ft(1'b0),
`endif
`endif
                   .out_v(fo), .out_res(fr), .out_flags());
endmodule
