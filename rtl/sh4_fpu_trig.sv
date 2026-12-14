// sh4_fpu_trig.sv : the sequencer of FSCA FPUL,DRn (docs/fpu.md). The angle (FPUL[15:0], units of 2 pi / 65536) splits into a quadrant
// (bits 15:14), a table index (13:6) and a step h (5:0); the table (sh4_fpu_trigrom) gives sin a, cos a, sin a / 6 and -cos a / 6, and six
// multiply-adds on the FMA unit (two chains of three, interleaved: one issue a clock, the results come back in the order issued)
//     sin(a + h) = sa + h (ca + h (-sa / 2 + h (-ca / 6)))        cos(a + h) = ca + h (-sa + h (-ca / 2 + h (sa / 6)))
// turn the residual into the sine and the cosine of the quadrant's first turn; the quadrant then swaps and negates them. The largest
// error over the 65536 angles is 1 x 2^-24 (tools/gen_trig_rom.py --check), a little better than the hardware's (about 2^-21).
`default_nettype none
module sh4_fpu_trig (
    input  logic        clk,
    input  logic        rst,
    input  logic        start,                  // one clock, with fpul stable from then until done
    input  logic [15:0] angle,                  // FPUL[15:0]
    output logic        fma_v,                  // a multiply-add for the FMA unit: a * b + c (registered: the operands come from flip-flops)
    output logic [31:0] fma_a, fma_b, fma_c,
    input  logic        fma_ov,
    input  logic [31:0] fma_res,
    output logic        done,                   // one clock: o_sin and o_cos are valid
    output logic [31:0] o_sin, o_cos
);
    logic [127:0] rq; logic [31:0] rh;
    sh4_fpu_trigrom rom (.clk, .idx(angle[13:6]), .j(angle[5:0]), .q(rq), .h(rh));
    wire [31:0] sa = rq[127:96], ca = rq[95:64], sa6 = rq[63:32], nca6 = rq[31:0];
    function automatic logic [31:0] neg_half(input logic [31:0] x);       // -x / 2 (the exponent below 1 at most: x is a table sine or cosine)
        neg_half = x[30:23] == 8'd0 ? 32'd0 : {~x[31], x[30:23] - 8'd1, x[22:0]};
    endfunction
    function automatic logic [31:0] neg(input logic [31:0] x); neg = {~x[31], x[30:0]}; endfunction
    typedef enum logic [3:0] { T_IDLE, T_ROM, T_R2, T_A0, T_B0, T_WA, T_WB, T_IB, T_FIN } t_t;
    t_t          t;
    logic [1:0]  ph;                            // the phase whose results are awaited: 0 u, 1 v, 2 the sine and cosine
    logic [1:0]  qd;
    logic [31:0] ra, rb;                        // the results of the phase
    logic        c_v; logic [31:0] c_a, c_b, c_c;
    logic [31:0] nhs, nhc;                      // -sa / 2 and -ca / 2, registered in T_R2
    always_comb begin
        c_v = 1'b0; c_a = rh; c_b = '0; c_c = '0;
        case (t)
            T_A0: begin c_v = 1'b1; c_b = nca6; c_c = nhs; end
            T_B0: begin c_v = 1'b1; c_b = sa6;  c_c = nhc; end
            T_WB: if (fma_ov && ph != 2'd2) begin       // B of the phase is arriving: A's result is in ra, the next A goes now
                      c_v = 1'b1; c_b = ra; c_c = ph == 2'd0 ? ca : sa;
                  end
            T_IB: begin c_v = 1'b1; c_b = rb; c_c = ph == 2'd1 ? neg(sa) : ca; end    // ph is already the next phase here
            default: ;
        endcase
    end
    always_ff @(posedge clk) begin fma_v <= c_v & ~rst; fma_a <= c_a; fma_b <= c_b; fma_c <= c_c; end
    // (T_IB is entered with ph advanced: B of phase ph is issued with u2 / v2 and the constants of its chain)
    logic [31:0] s_raw, c_raw;
    assign s_raw = ra; assign c_raw = rb;               // (the last results of phase 2: ra (the sine) is not written again, rb is written with the last result)
    always_comb begin
        case (qd)
            2'd0: begin o_sin = s_raw;      o_cos = c_raw;      end
            2'd1: begin o_sin = c_raw;      o_cos = neg(s_raw); end
            2'd2: begin o_sin = neg(s_raw); o_cos = neg(c_raw); end
            default: begin o_sin = neg(c_raw); o_cos = s_raw;   end
        endcase
    end
    always_ff @(posedge clk) begin
        done <= 1'b0;
        case (t)
            T_IDLE: if (start) begin qd <= angle[15:14]; ph <= 2'd0; t <= T_ROM; end
            T_ROM:  t <= T_R2;                      // (the table's registered read)
            T_R2:   begin nhs <= neg_half(sa); nhc <= neg_half(ca); t <= T_A0; end
            T_A0:   t <= T_B0;
            T_B0:   t <= T_WA;
            T_WA:   if (fma_ov) begin ra <= fma_res; t <= T_WB; end
            T_WB:   if (fma_ov) begin
                        rb <= fma_res;
                        if (ph == 2'd2) t <= T_FIN;
                        else begin ph <= ph + 2'd1; t <= T_IB; end
                    end
            T_IB:   t <= T_WA;
            T_FIN:  begin done <= 1'b1; t <= T_IDLE; end
            default: t <= T_IDLE;
        endcase
        if (rst) t <= T_IDLE;
    end
endmodule
`default_nettype wire
