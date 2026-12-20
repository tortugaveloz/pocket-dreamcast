// tsp_shade: the back end of the TSP (docs/gpu.md 4.5): bilinear filter of four texels, the texture/shading instruction,
// the offset colour, fog, the alpha test, blending into the tile colour buffer (32 x 32 ARGB8888, two buffers), and the
// write-back's packing of a finished buffer into the frame buffer's pixel format.
//
// One pixel a clock in, its colour written 13 clocks later. Every multiplication has a stage of its own. Products that
// share a factor (the bilinear filter's four channels, fog's three) are made two at a time in one 27 x 10 multiplication
// with nothing around it: P = {d2, 8'b0, d1 + 256} * f. The low 17 bits are (d1 + 256) * f, never negative and under 2^17,
// so the rest is exactly d2 * f. The other operand of each lerp is prepared a stage ahead: A = 256 (a - f) + 128 for
// d1's channel (which takes the 256 f back out), 256 a + 128 for d2's; the result is (A + field) >> 8, one add.
// 20 DSP blocks. Arithmetic (sim/gpu/tb_tsp.cpp's model is the specification):
//   lerp(a, b, f) = a + (((b - a) * f + 128) >> 8)      bilinear: f = 0..255 (in 256ths)
//   blend(a, b, f) = lerp(a, b, f + f[7])               decal alpha, fog: f = 255 gives exactly b
//   mul(x, y)     = (x * (y + y[7])) >> 8               modulate, blend factors: y = 255 is exactly 1
// A pixel in a modifier volume's shadow (in_shd) has its base and offset colours' R, G and B multiplied by shad_f first:
// (c * shad_f) >> 8 (docs/gpu.md 5.7), the products made at stage 2, ahead of the instruction's operands.
// The colour buffer is read at the end of stage 8 and written at the end of stage 13: a pixel in stages 1-5 holds the
// input back (a translucent layer of the same pixel right behind it). HOLD = 0 leaves that check out (in_ready is 1):
// for a producer that never sends a pixel twice within five clocks (gpu_top's sequencer starts a layer on an empty
// TSP); the simulation still reports a pixel that would have been held.
module tsp_shade #(
    parameter bit HOLD = 1'b1
) (
    input  logic        clk,
    input  logic        rst,
    // ---- a pixel to shade
    input  logic        in_valid,
    output logic        in_ready,
    input  logic        in_buf,                 // which colour buffer
    input  logic [9:0]  in_pix,                 // {row, column} in the tile
    input  logic [31:0] in_t00, in_t10, in_t01, in_t11,   // ARGB8888 texels (u, v), (u+1, v), (u, v+1), (u+1, v+1)
    input  logic [7:0]  in_fu, in_fv,           // bilinear fractions (0 for point sampling)
    input  logic [31:0] in_base, in_off,        // base and offset colour, ARGB8888
    input  logic [7:0]  in_fogf,                // fog factor (from the fog table or the offset alpha, upstream)
    input  logic        in_tex,                 // texture on
    input  logic [1:0]  in_inst,                // 0 decal, 1 modulate, 2 decal alpha, 3 modulate alpha
    input  logic        in_ita,                 // ignore the texture's alpha
    input  logic        in_ua,                  // use alpha (else alpha = 255)
    input  logic        in_offs,                // offset colour on
    input  logic        in_fog,                 // fog on
    input  logic        in_fogv,                // its colour: fog_col_vert, else fog_col
    input  logic [2:0]  in_sf, in_df,           // blend factors
    input  logic        in_at,                  // alpha test (punch-through)
    input  logic        in_shd,                 // in a modifier volume's shadow
    // ---- global registers
    input  logic [23:0] fog_col,                // FOG_COL_RAM
    input  logic [23:0] fog_col_vert,           // FOG_COL_VERT
    input  logic [7:0]  at_ref,
    input  logic [8:0]  shad_f,                 // the shadow's factor, 0..256 (FPU_SHAD_SCALE's 7:0, 255 made 256)
    // ---- a pixel has left the last stage: its place, and whether it was written (the alpha test)
    output logic        ao_valid,
    output logic [9:0]  ao_pix,
    output logic        ao_pass,
    // ---- write-back: read a finished buffer, one pixel a clock, packed
    input  logic        wb_valid,
    input  logic        wb_buf,
    input  logic [9:0]  wb_pix,
    input  logic [2:0]  wb_mode,                // 0 0555, 1 565, 2 4444, 3 1555, 4 888, 5 0888, 6 8888
    input  logic        wb_dither,
    input  logic [7:0]  wb_athr,                // 1555: alpha threshold
    input  logic        wb_k,                   // 0555 / 0888: the K bit / byte value
    output logic        wo_valid,
    output logic [9:0]  wo_pix,
    output logic [31:0] wo_data,                // packed, in the low 16, 24 or 32 bits
    output logic        idle
);
    localparam int NS = 13;
    function automatic logic [7:0] ch(input logic [31:0] c, input int i); return c[i*8 +: 8]; endfunction
    function automatic logic signed [9:0] s10(input logic [8:0] v); return $signed({1'b0, v}); endfunction
    function automatic logic signed [9:0] dif(input logic [7:0] b, input logic [7:0] a);   // b - a, -255..255
        return $signed({2'b0, b}) - $signed({2'b0, a});
    endfunction
    // a + ((p + 128) >> 8), mod 256: one adder, bits 15:8 of p + 128 + (a << 8) (the 128 and the a do not overlap)
    function automatic logic [7:0] fin(input logic [7:0] a, input logic signed [19:0] p);
        // (p + {a, 1, 7'd0})[15:8]: the carry out of the low byte is p[7] alone (the added low byte is 8'h80), so an 8-bit add with a carry in
        return p[15:8] + a + {7'd0, p[7]};
    endfunction
    function automatic logic [7:0] sat(input logic [8:0] v); return v[8] ? 8'hFF : v[7:0]; endfunction
    // the packed operand of two lerps a1 -> b1, a2 -> b2 (see the header): {b2 - a2, 8'b0, b1 - a1 + 256}
    function automatic logic signed [26:0] pk(input logic [7:0] a1, input logic [7:0] b1, input logic [7:0] a2,
                                              input logic [7:0] b2);
        logic [8:0] lo; logic [9:0] hi;
        lo = {1'b1, b1} - {1'b0, a1};
        hi = {2'b0, b2} - {2'b0, a2};
        return $signed({hi, 8'd0, lo});
    endfunction
    // the other operand: d1's channel (even) 256 (a - f) + 128, d2's (odd) 256 a + 128
    function automatic logic signed [18:0] pa(input logic [7:0] a, input logic [8:0] f, input bit lo);
        return lo ? $signed({($signed({2'b0, a}) - $signed({1'b0, f})), 8'h80}) : $signed({3'b0, a, 8'h80});
    endfunction
    // the result (A + field) >> 8
    function automatic logic [7:0] pr(input logic signed [18:0] A, input logic signed [36:0] p, input bit lo);
        logic signed [20:0] t;
        t = lo ? 21'(A) + $signed({4'd0, p[16:0]}) : 21'(A) + 21'(p >>> 17);
        return t[15:8];
    endfunction

    logic [NS:1] qv;
    logic        qb  [5:1];                 // the pixel of stages 1-5 (the hazard); stages 8 and 13 from delay lines
    logic [9:0]  qp  [5:1];

    logic hit;
    always_comb begin
        hit = 1'b0;
        for (int s = 1; s <= 5; s++) if (qv[s] && qp[s] == in_pix && qb[s] == in_buf) hit = 1'b1;
    end
    assign in_ready = !(HOLD && hit);
    wire take = in_valid && in_ready;
`ifndef SYNTHESIS
    always_ff @(posedge clk) if (!rst && !HOLD && in_valid && hit) $error("tsp_shade: a pixel that needed holding back (HOLD = 0)");
`endif

    // control carried as far as it is needed, in delay lines (block RAM): the value of input field X at stage k is X_k
    logic [7:0]  base4a, base6a;                // alpha; R, G and B come scaled from stage 2 (s4_b, b6, o6)
    logic [23:0] b6, o6;
    logic [1:0]  inst4, inst6;
    logic        tex6, offs6;
    logic [7:0]  fogf6, fogf7;
    logic        fogv6, fogv7;
    logic        fog8, fog9;
    logic [2:0]  sf8, df8, sf9, df9, sf10, df10;
    logic        at8, at9, at10;
    logic [9:0]  pix8, pix13;
    logic        buf8, buf13;
    // UseAlpha = 0 (as on the chip): the vertex (base) alpha is taken as 255. The texture's alpha is not touched: it still gives the
    // pixel's alpha for the decal and modulate instructions (a font atlas with transparent texels, IgnoreTexA = 0), and it is the factor
    // of modulate alpha. (The alpha used to be forced to 255 at the end, which made every texel of such a texture opaque.)
    wire  [7:0]  in_base_a = in_ua ? in_base[31:24] : 8'hFF;
    gpu_delay #(.W(10), .N(4))  u_d4  (.clk, .d({in_base_a, in_inst}), .q({base4a, inst4}));
    gpu_delay #(.W(21), .N(6))  u_d6  (.clk, .d({in_base_a, in_tex, in_inst, in_offs, in_fogf, in_fogv}),
                                       .q({base6a, tex6, inst6, offs6, fogf6, fogv6}));
    gpu_delay #(.W(19), .N(8))  u_d8  (.clk, .d({in_fog, in_sf, in_df, in_at, in_pix, in_buf}),
                                       .q({fog8, sf8, df8, at8, pix8, buf8}));
    gpu_delay #(.W(11), .N(13)) u_d13 (.clk, .d({in_pix, in_buf}), .q({pix13, buf13}));
    always_ff @(posedge clk) begin
        fog9 <= fog8; sf9 <= sf8; df9 <= df8; at9 <= at8; fogf7 <= fogf6; fogv7 <= fogv6;
        sf10 <= sf9; df10 <= df9; at10 <= at9;
    end
    wire [23:0] fogc7 = fogv7 ? fog_col_vert : fog_col;

    // datapath registers
    logic [23:0]         s1_bc, s1_oc, s2_b, s2_o, s3_b, s4_b;     // base and offset R, G, B; from stage 2 on, scaled
    logic [8:0]          s1_sf;
    gpu_delay #(.W(48), .N(4))  u_s6  (.clk, .d({s2_b, s2_o}), .q({b6, o6}));
    logic [7:0]          s1_a [8];          // left texels by channel (0-3 top row, 4-7 bottom row)
    logic signed [26:0]  s1_x [4];          // packed: (ch 0, 1), (ch 2, 3) of the top row, then of the bottom row
    logic [7:0]          s1_fu, s1_fv;
    logic signed [36:0]  s2_p [4];
    logic signed [18:0]  s2_A [8];
    logic [7:0]          s2_fv;
    logic [7:0]          s3_top [4];
    logic signed [26:0]  s3_x [2];
    logic [7:0]          s3_fv;
    logic signed [36:0]  s4_p [2];
    logic signed [18:0]  s4_A [4];
    logic signed [9:0]   s5_x [4], s5_y [4];      // shading operands
    logic [7:0]          s5_tex [4];
    logic signed [19:0]  s6_p [4];
    logic [7:0]          s6_tex [4];
    logic [8:0]          s7_cs [3];         // R, G, B with the offset added, not yet saturated (the saturation is stage 8's: DSP -> lerp add -> add -> sat was a worst path)
    logic [7:0]          s7_a;
    logic [7:0]          s7_col [4];
    always_comb begin for (int i = 0; i < 3; i++) s7_col[i] = sat(s7_cs[i]); s7_col[3] = s7_a; end
    logic signed [26:0]  s8_x [2];
    logic [8:0]          s8_f;
    logic [7:0]          s8_col [4];
    logic signed [36:0]  s9_p [2];
    logic signed [18:0]  s9_A [3];
    logic [7:0]          s9_col [4];
    logic [7:0]          s10_src [4];
    logic signed [9:0]   s11_s [4], s11_fs [4], s11_d [4], s11_fd [4];
    logic                s11_pass;
    logic signed [19:0]  s12_ps [4], s12_pd [4];
    logic                s12_pass, s13_pass;
    logic [31:0]         s13_out;

    // ---- colour buffers: read at the end of stage 8 (registered with stage 10), written at the end of stage 13's
    // both buffers' words go through a register with nothing in front of it (the RAM's own output register); the
    // shading and the write-back pick theirs behind it
    logic [31:0] cq [2], cq_r [2];
    logic        buf8_r, buf8_rr;            // the buffer of the word read at the end of stage 8
    always_ff @(posedge clk) begin buf8_r <= buf8; buf8_rr <= buf8_r; cq_r <= cq; end
    logic        wb_buf_r, wb_buf_rr;
    wire  [31:0] s10_dst = cq_r[buf8_rr];
    wire  [31:0] wb_c2   = cq_r[wb_buf_rr];
    genvar b;
    generate for (b = 0; b < 2; b++) begin : cbuf
        wire wr_here = qv[NS] && s13_pass && buf13 == b;
        wire rd_wb   = wb_valid && wb_buf == b;
        gpu_sdpram #(.W(32), .D(1024)) u_c (.clk, .we(wr_here), .wa(pix13), .wd(s13_out),
                                            .ra(rd_wb ? wb_pix : pix8), .q(cq[b]));
    end endgenerate

    always_ff @(posedge clk) begin
        logic [7:0] tb [4], bb [4];             // the filtered rows, for the differences along v
        if (rst) qv <= '0;
        else qv <= {qv[NS-1:1], take};
        qb[1] <= in_buf; qp[1] <= in_pix;
        for (int s = 2; s <= 5; s++) begin qb[s] <= qb[s-1]; qp[s] <= qp[s-1]; end

        // 1: the differences along u
        for (int i = 0; i < 4; i++) begin
            logic [7:0] a00, a10, a01, a11;
            a00 = (i == 3 && in_ita) ? 8'hFF : ch(in_t00, i); a10 = (i == 3 && in_ita) ? 8'hFF : ch(in_t10, i);
            a01 = (i == 3 && in_ita) ? 8'hFF : ch(in_t01, i); a11 = (i == 3 && in_ita) ? 8'hFF : ch(in_t11, i);
            s1_a[i] <= a00; s1_a[i+4] <= a01;
        end
        for (int j = 0; j < 2; j++) begin
            logic [7:0] a0, b0, a1, b1, c0, d0, c1, d1;
            a0 = (2*j == 3 && in_ita) ? 8'hFF : ch(in_t00, 2*j);   b0 = ch(in_t10, 2*j);
            a1 = (2*j+1 == 3 && in_ita) ? 8'hFF : ch(in_t00, 2*j+1); b1 = (2*j+1 == 3 && in_ita) ? 8'hFF : ch(in_t10, 2*j+1);
            c0 = ch(in_t01, 2*j); d0 = ch(in_t11, 2*j);
            c1 = (2*j+1 == 3 && in_ita) ? 8'hFF : ch(in_t01, 2*j+1); d1 = (2*j+1 == 3 && in_ita) ? 8'hFF : ch(in_t11, 2*j+1);
            s1_x[j] <= pk(a0, b0, a1, b1);
            s1_x[j+2] <= pk(c0, d0, c1, d1);
        end
        s1_fu <= in_fu; s1_fv <= in_fv;
        s1_bc <= in_base[23:0]; s1_oc <= in_off[23:0]; s1_sf <= in_shd ? shad_f : 9'd256;
        // 2: products along u; the shadow's
        for (int i = 0; i < 3; i++) begin
            logic [32:0] pp;                    // base and offset in one multiplication (a product is below 2^16)
            pp = {s1_bc[i*8 +: 8], 8'b0, s1_oc[i*8 +: 8]} * s1_sf;
            s2_b[i*8 +: 8] <= pp[31:24]; s2_o[i*8 +: 8] <= pp[15:8];
        end
        s3_b <= s2_b; s4_b <= s3_b;
        for (int j = 0; j < 4; j++) s2_p[j] <= s1_x[j] * s10({1'b0, s1_fu});
        for (int i = 0; i < 8; i++) s2_A[i] <= pa(s1_a[i], {1'b0, s1_fu}, !i[0]);
        s2_fv <= s1_fv;
        // 3: the rows; the differences along v
        for (int i = 0; i < 4; i++) begin
            logic [7:0] top, bot;
            top = pr(s2_A[i],   s2_p[i/2],     !i[0]);
            bot = pr(s2_A[i+4], s2_p[i/2 + 2], !i[0]);
            s3_top[i] <= top; tb[i] = top; bb[i] = bot;
        end
        for (int j = 0; j < 2; j++) s3_x[j] <= pk(tb[2*j], bb[2*j], tb[2*j+1], bb[2*j+1]);
        s3_fv <= s2_fv;
        // 4: products along v
        for (int j = 0; j < 2; j++) s4_p[j] <= s3_x[j] * s10({1'b0, s3_fv});
        for (int i = 0; i < 4; i++) s4_A[i] <= pa(s3_top[i], {1'b0, s3_fv}, !i[0]);
        // 5: the texel; the shading instruction's operands
        begin
            logic [7:0] tex [4], ta, bs;
            for (int i = 0; i < 4; i++) tex[i] = pr(s4_A[i], s4_p[i/2], !i[0]);
            ta = tex[3];
            for (int i = 0; i < 3; i++) begin
                bs = s4_b[i*8 +: 8];
                if (inst4 == 2'd2) begin s5_x[i] <= dif(tex[i], bs); s5_y[i] <= s10({1'b0, ta} + ta[7]); end
                else begin s5_x[i] <= s10({1'b0, tex[i]}); s5_y[i] <= s10({1'b0, bs} + bs[7]); end
            end
            s5_x[3] <= s10({1'b0, ta}); s5_y[3] <= s10({1'b0, base4a} + base4a[7]);
            for (int i = 0; i < 4; i++) s5_tex[i] <= tex[i];
        end
        // 6: products of the instruction
        for (int i = 0; i < 4; i++) begin s6_p[i] <= s5_x[i] * s5_y[i]; s6_tex[i] <= s5_tex[i]; end
        // 7: the instruction's colour, the offset colour, alpha
        begin
            logic [7:0] c [4];
            for (int i = 0; i < 3; i++) begin
                logic [7:0] bs; bs = b6[i*8 +: 8];
                if (!tex6) c[i] = bs;
                else case (inst6)
                    2'd0: c[i] = s6_tex[i];
                    2'd2: c[i] = fin(bs, s6_p[i]);
                    default: c[i] = s6_p[i][15:8];
                endcase
                s7_cs[i] <= {1'b0, c[i]} + (offs6 ? {1'b0, o6[i*8 +: 8]} : 9'd0);
            end
            if (!tex6 || inst6 == 2'd2) s7_a <= base6a;
            else if (inst6 == 2'd3) s7_a <= s6_p[3][15:8];
            else s7_a <= s6_tex[3];
        end
        // 8: fog operands (the factor f + f[7])
        s8_x[0] <= pk(s7_col[0], fogc7[7:0], s7_col[1], fogc7[15:8]);
        s8_x[1] <= pk(s7_col[2], fogc7[23:16], 8'd0, 8'd0);
        s8_f <= {1'b0, fogf7} + fogf7[7];
        s8_col <= s7_col;
        // 9: fog products
        for (int j = 0; j < 2; j++) s9_p[j] <= s8_x[j] * s10(s8_f);
        for (int i = 0; i < 3; i++) s9_A[i] <= pa(s8_col[i], s8_f, i != 1);
        s9_col <= s8_col;
        // 10: the source colour; the destination arrives
        s10_src[0] <= fog9 ? pr(s9_A[0], s9_p[0], 1'b1) : s9_col[0];
        s10_src[1] <= fog9 ? pr(s9_A[1], s9_p[0], 1'b0) : s9_col[1];
        s10_src[2] <= fog9 ? pr(s9_A[2], s9_p[1], 1'b1) : s9_col[2];
        s10_src[3] <= s9_col[3];
        // 11: the blend factors
        begin
            logic [7:0] sa, da; sa = s10_src[3]; da = s10_dst[31:24];
            for (int i = 0; i < 4; i++) begin
                logic [7:0] s, d, fs, fd;
                s = s10_src[i]; d = ch(s10_dst, i);
                // factors 0..7: 0, 1, d (the destination / source colour), 1 - that, alpha of the source, 1 - that, alpha of the destination, 1 - that
                // = a pick of {0, other colour, sa, da} inverted when the code's bit 0 is set
                case (sf10[2:1])
                    2'd0: fs = 8'd0;   2'd1: fs = d;   2'd2: fs = sa;   default: fs = da;
                endcase
                fs = fs ^ {8{sf10[0]}};
                case (df10[2:1])
                    2'd0: fd = 8'd0;   2'd1: fd = s;   2'd2: fd = sa;   default: fd = da;
                endcase
                fd = fd ^ {8{df10[0]}};
                s11_s[i] <= s10({1'b0, s}); s11_fs[i] <= s10({1'b0, fs} + fs[7]);
                s11_d[i] <= s10({1'b0, d}); s11_fd[i] <= s10({1'b0, fd} + fd[7]);
            end
            s11_pass <= !at10 || sa >= at_ref;
        end
        // 12: blend products
        for (int i = 0; i < 4; i++) begin s12_ps[i] <= s11_s[i] * s11_fs[i]; s12_pd[i] <= s11_d[i] * s11_fd[i]; end
        s12_pass <= s11_pass;
        // 13: the sum, saturated; written at the end of the next cycle
        for (int i = 0; i < 4; i++) s13_out[i*8 +: 8] <= sat({1'b0, s12_ps[i][15:8]} + {1'b0, s12_pd[i][15:8]});
        s13_pass <= s12_pass;
        ao_valid <= qv[NS] && !rst; ao_pix <= pix13; ao_pass <= s13_pass;
    end

    // ---- write-back: packing (the packed word three clocks after the read)
    logic        wb_v1;
    logic [9:0]  wb_p1;
    logic [2:0]  wb_m1;
    logic        wb_d1, wb_k1;
    logic [7:0]  wb_t1;
    always_ff @(posedge clk) begin
        wb_v1 <= wb_valid && !rst; wb_p1 <= wb_pix; wb_m1 <= wb_mode; wb_d1 <= wb_dither; wb_k1 <= wb_k; wb_t1 <= wb_athr;
        wb_buf_r <= wb_buf; wb_buf_rr <= wb_buf_r;
    end
    // 4 x 4 ordered dither, added before truncation to 5, 6 or 4 bits (in sixteenths of the 4-bit LSB)
    function automatic logic [3:0] bayer(input logic [1:0] x, input logic [1:0] y);
        case ({y, x})
            4'd0: return 4'd0;   4'd1: return 4'd8;   4'd2: return 4'd2;   4'd3: return 4'd10;
            4'd4: return 4'd12;  4'd5: return 4'd4;   4'd6: return 4'd14;  4'd7: return 4'd6;
            4'd8: return 4'd3;   4'd9: return 4'd11;  4'd10: return 4'd1;  4'd11: return 4'd9;
            4'd12: return 4'd15; 4'd13: return 4'd7;  4'd14: return 4'd13; default: return 4'd5;
        endcase
    endfunction
    function automatic logic [7:0] dith(input logic [7:0] v, input logic [3:0] d, input int bits);
        logic [8:0] t;
        t = {1'b0, v} + ({5'd0, d} >> (bits - 4));     // 5 bits: d/2 (0..7), 6 bits: d/4, 4 bits: d
        return t[8] ? 8'hFF : t[7:0];
    endfunction
    // the buffer's word is registered first (the RAM's output is not on the packing's path)
    logic        wb_v2, wb_d2, wb_k2;
    logic [9:0]  wb_p2;
    logic [2:0]  wb_m2;
    logic [7:0]  wb_t2;
    always_ff @(posedge clk) begin
        wb_v2 <= wb_v1; wb_p2 <= wb_p1; wb_m2 <= wb_m1; wb_d2 <= wb_d1; wb_k2 <= wb_k1; wb_t2 <= wb_t1;
    end
    always_ff @(posedge clk) begin
        logic [31:0] c; logic [7:0] r, g, bl, a, r5, g5, b5, g6, a4, r4, g4, b4; logic [3:0] d;
        c = wb_c2; a = c[31:24]; r = c[23:16]; g = c[15:8]; bl = c[7:0];
        d = wb_d2 ? bayer(wb_p2[1:0], wb_p2[6:5]) : 4'd0;
        r5 = dith(r, d, 5); g5 = dith(g, d, 5); b5 = dith(bl, d, 5); g6 = dith(g, d, 6);
        a4 = dith(a, d, 4); r4 = dith(r, d, 4); g4 = dith(g, d, 4); b4 = dith(bl, d, 4);
        wo_valid <= wb_v2; wo_pix <= wb_p2;
        case (wb_m2)
            3'd0: wo_data <= {16'd0, wb_k2, r5[7:3], g5[7:3], b5[7:3]};
            3'd1: wo_data <= {16'd0, r5[7:3], g6[7:2], b5[7:3]};
            3'd2: wo_data <= {16'd0, a4[7:4], r4[7:4], g4[7:4], b4[7:4]};
            3'd3: wo_data <= {16'd0, a >= wb_t2, r5[7:3], g5[7:3], b5[7:3]};
            3'd4: wo_data <= {8'd0, r, g, bl};
            3'd5: wo_data <= {{8{wb_k2}}, r, g, bl};
            default: wo_data <= c;
        endcase
    end

    assign idle = qv == '0;
endmodule
