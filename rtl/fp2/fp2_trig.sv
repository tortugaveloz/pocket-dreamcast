// The sequencer of FSCA FPUL,DRn for the 200 MHz FPU: the same algorithm as rtl/sh4_fpu_trig.sv (docs/fpu.md; the table sh4_fpu_trigrom, six multiply-adds on the FMA unit),
// cut into registered stages (FSCA is rare: it may take a few clocks more): one-hot state, the table's words copied before the halving, the operand selects registered
// one clock before the operand AND-OR, the quadrant swap / negation registered before `done`.
//     sin(a + h) = sa + h (ca + h (-sa / 2 + h (-ca / 6)))        cos(a + h) = ca + h (-sa + h (-ca / 2 + h (sa / 6)))
`default_nettype none
module fp2_trig (
    input  logic        clk,
    input  logic        rst,
    input  logic        start,                  // one clock, with fpul stable from then until done
    input  logic [15:0] angle,                  // FPUL[15:0]
    output logic        fma_v,                  // a multiply-add for the FMA unit: a * b + c (registered)
    output logic [31:0] fma_a, fma_b, fma_c,        // (fma_c: the OR of two registers)
    input  logic        fma_ov,
    input  logic [31:0] fma_res,
    output logic        done,                   // one clock: o_sin and o_cos are valid (registers)
    output logic [31:0] o_sin, o_cos
);
    logic [127:0] rq; logic [31:0] rh;
    sh4_fpu_trigrom rom (.clk, .idx(angle[13:6]), .j(angle[5:0]), .q(rq), .h(rh));
    logic [127:0] rq_r; logic [31:0] rh_r; always_ff @(posedge clk) begin rq_r <= rq; rh_r <= rh; end        // (the table's output in plain registers: the block RAM's output delay leaves no room for logic behind it)
    wire [31:0] sa = rq_r[127:96], ca = rq_r[95:64], sa6 = rq_r[63:32], nca6 = rq_r[31:0];
    function automatic logic [31:0] neg_half(input logic [31:0] x);       // -x / 2 (the exponent below 1 at most: x is a table sine or cosine)
        neg_half = x[30:23] == 8'd0 ? 32'd0 : {~x[31], x[30:23] - 8'd1, x[22:0]};
    endfunction
    function automatic logic [31:0] neg(input logic [31:0] x); neg = {~x[31], x[30:0]}; endfunction
    // one-hot state
    logic tI, tR, tR2, tR3, tR4, tA, tB, tWA, tWB, tIB, tF;
    logic [1:0]  ph;                            // the phase whose results are awaited: 0 u, 1 v, 2 the sine and cosine
    logic [1:0]  qd;
    logic [31:0] ra, rb;                        // the results of the phase
    logic [31:0] sac, cac, nhs, nhc;            // the table's sa / ca copied (T_R2), then -sa / 2 and -ca / 2 (T_R3)
    logic        saz, caz; logic [7:0] sde, cde;  // their exponents are zero; the exponents minus one
    // stage 1: the selects of the operands of the multiply-add issued in this clock (the decision of the original unit)
    wire  wb_go = tWB & fma_ov & (ph != 2'd2);
    logic s_v, sb_n6, sb_s6, sb_ra, sb_rb, sc_hs, sc_hc, sc_ca, sc_sa, sc_nsa;
    always_ff @(posedge clk) begin
        s_v   <= (tA | tB | wb_go | tIB) & ~rst;
        sb_n6 <= tA;  sb_s6 <= tB;  sb_ra <= wb_go;  sb_rb <= tIB;
        sc_hs <= tA;  sc_hc <= tB;
        sc_ca <= (wb_go & (ph == 2'd0)) | (tIB & (ph != 2'd1));
        sc_sa <= wb_go & (ph == 2'd1);
        sc_nsa <= tIB & (ph == 2'd1);
    end
    // stage 2: the operands (an AND-OR of registers)
    logic [31:0] n6c, s6c; logic [31:0] fma_c1, fma_c2; assign fma_c = fma_c1 | fma_c2;
    always_ff @(posedge clk) begin
        fma_v <= s_v & ~rst; fma_a <= rh_r;
        n6c <= nca6; s6c <= sa6;
        fma_b <= ({32{sb_n6}} & n6c) | ({32{sb_s6}} & s6c) | ({32{sb_ra}} & ra) | ({32{sb_rb}} & rb);
        fma_c1 <= ({32{sc_hs}} & nhs) | ({32{sc_hc}} & nhc) | ({32{sc_ca}} & cac);
        fma_c2 <= ({32{sc_sa}} & sac) | ({32{sc_nsa}} & {~sac[31], sac[30:0]});
    end
    // the sine and cosine of the quadrant (registered at T_FIN: the last results are in ra / rb)
    always_ff @(posedge clk) begin
        case (qd)
            2'd0: begin o_sin <= ra;      o_cos <= rb;      end
            2'd1: begin o_sin <= rb;      o_cos <= neg(ra); end
            2'd2: begin o_sin <= neg(ra); o_cos <= neg(rb); end
            default: begin o_sin <= neg(rb); o_cos <= ra;   end
        endcase
    end
    always_ff @(posedge clk) begin
        done <= tF & ~rst;
        sac <= sa; cac <= ca; saz <= (sa[30:23] == 8'd0); caz <= (ca[30:23] == 8'd0);        // (every clock: the table's output is stable while the angle is)
        if (tR3) begin sde <= sac[30:23] - 8'd1; cde <= cac[30:23] - 8'd1; end
        if (tR4) begin nhs <= saz ? 32'd0 : {~sac[31], sde, sac[22:0]}; nhc <= caz ? 32'd0 : {~cac[31], cde, cac[22:0]}; end
        if (tI & start) begin qd <= angle[15:14]; ph <= 2'd0; end
        if (tWA & fma_ov) ra <= fma_res;
        if (tWB & fma_ov) begin rb <= fma_res; if (ph != 2'd2) ph <= ph + 2'd1; end
        tI  <= (tI & ~start) | tF | rst;
        tR  <= tI & start & ~rst;
        tR2 <= tR & ~rst;
        tR3 <= tR2 & ~rst;
        tR4 <= tR3 & ~rst;
        tA  <= tR4 & ~rst;
        tB  <= tA & ~rst;
        tWA <= ((tB | tIB) | (tWA & ~fma_ov)) & ~rst;
        tWB <= ((tWA & fma_ov) | (tWB & ~fma_ov)) & ~rst;
        tIB <= (tWB & fma_ov & (ph != 2'd2)) & ~rst;
        tF  <= (tWB & fma_ov & (ph == 2'd2)) & ~rst;
    end
endmodule
`default_nettype wire
