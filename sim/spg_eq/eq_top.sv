module eq_top #(parameter int XSH = 4) (input logic clk, rst, reg_we, input logic [8:0] reg_addr, input logic [31:0] reg_wdata, input logic xs_on,
    output logic [63:0] a, b);
    // before: the CPU's generator (XSH) and the picture's (0); now: one
    logic ce0, f0, fn0, el0, ef0, bn0, hs0, vs0, hb0, vb0, of0, il0, vi0, vo0, hi0; logic [9:0] hc0, lc0; logic [31:0] st0;
    logic ce1, f1, fn1, el1, ef1, bn1, hs1, vs1, hb1, vb1, of1, il1, vi1, vo1, hi1; logic [9:0] hc1, lc1; logic [31:0] st1;
    generate if (XSH != 0) begin : g_old
        gpu_spg_old #(.XSH(XSH)) u_spg (.clk, .rst, .reg_we, .reg_addr, .reg_wdata, .xs_on, .ce(), .hc(), .lc(), .field(), .field_nx(), .ev_line(),
            .ev_field(), .blank_n(), .o_hs(), .o_vs(), .o_hbl(), .o_vbl(), .o_field(), .o_il(), .status(st0), .irq_vin(vi0), .irq_vout(vo0), .irq_hbl(hi0));
        gpu_spg_old #(.XSH(0)) u_spg_d (.clk, .rst, .reg_we, .reg_addr, .reg_wdata, .xs_on(1'b1), .ce(ce0), .hc(hc0), .lc(lc0), .field(f0), .field_nx(fn0), .ev_line(el0),
            .ev_field(ef0), .blank_n(bn0), .o_hs(hs0), .o_vs(vs0), .o_hbl(hb0), .o_vbl(vb0), .o_field(of0), .o_il(il0), .status(), .irq_vin(), .irq_vout(), .irq_hbl());
    end else begin : g_old0
        gpu_spg_old #(.XSH(0)) u_spg (.clk, .rst, .reg_we, .reg_addr, .reg_wdata, .xs_on(1'b1), .ce(ce0), .hc(hc0), .lc(lc0), .field(f0), .field_nx(fn0), .ev_line(el0),
            .ev_field(ef0), .blank_n(bn0), .o_hs(hs0), .o_vs(vs0), .o_hbl(hb0), .o_vbl(vb0), .o_field(of0), .o_il(il0), .status(st0), .irq_vin(vi0), .irq_vout(vo0), .irq_hbl(hi0));
    end endgenerate
    gpu_spg #(.XSH(XSH)) u_new (.clk, .rst, .reg_we, .reg_addr, .reg_wdata, .xs_on, .ce(ce1), .hc(hc1), .lc(lc1), .field(f1), .field_nx(fn1), .ev_line(el1),
        .ev_field(ef1), .blank_n(bn1), .o_hs(hs1), .o_vs(vs1), .o_hbl(hb1), .o_vbl(vb1), .o_field(of1), .o_il(il1), .status(st1), .irq_vin(vi1), .irq_vout(vo1), .irq_hbl(hi1));
    // (blank_n and o_vbl, the picture's vertical blanking, are not compared: since docs/top-line.md they change in whole lines, the old generator's in half lines; sim/gpu tb_video checks them)
    assign a = {ce0, f0, fn0, el0, ef0, 1'b0, hs0, vs0, hb0, 1'b0, of0, il0, vi0, vo0, hi0, hc0, lc0, st0[16:0]};
    assign b = {ce1, f1, fn1, el1, ef1, 1'b0, hs1, vs1, hb1, 1'b0, of1, il1, vi1, vo1, hi1, hc1, lc1, st1[16:0]};
endmodule
