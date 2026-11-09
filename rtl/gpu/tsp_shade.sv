// tsp_shade: the back end of the TSP (docs/gpu.md 4.5): bilinear filter of four texels, the texture/shading instruction,
// the offset colour, fog, the alpha test, blending into the tile colour buffer (32 x 32 ARGB8888, two buffers), and the
// write-back's packing of a finished buffer into the frame buffer's pixel format.
//
// One pixel a clock in, results eight clocks later. Arithmetic (the model in sim/gpu/tb_tsp.cpp is the specification):
//   lerp(a, b, f) = (256 a + (b - a) f + 128) >> 8                       (f: 0..255 = 0..255/256)
//   mul(x, y)     = (x * (y + y[7])) >> 8                                 (y = 255 is exactly 1)
//   mix(a, b, f)  = min(255, mul(a, 255 - f) + mul(b, f))                 (decal alpha, fog: f = 255 is exactly b)
// A pixel that is already in the pipeline holds the input back (a translucent layer of the same pixel right after it).
module tsp_shade (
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
    input  logic [2:0]  in_sf, in_df,           // blend factors
    input  logic        in_at,                  // alpha test (punch-through)
    // ---- global registers
    input  logic [23:0] fog_col,
    input  logic [7:0]  at_ref,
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
    function automatic logic [7:0] lerp8(input logic [7:0] a, input logic [7:0] b, input logic [7:0] f);
        logic signed [17:0] t;
        t = $signed({1'b0, a, 8'd0}) + ($signed({1'b0, b}) - $signed({1'b0, a})) * $signed({1'b0, f}) + 18'sd128;
        return t[15:8];
    endfunction
    function automatic logic [7:0] mul8(input logic [7:0] x, input logic [7:0] y);
        logic [16:0] t;
        t = x * ({1'b0, y} + y[7]);
        return t[15:8];
    endfunction
    function automatic logic [7:0] mix8(input logic [7:0] a, input logic [7:0] b, input logic [7:0] f);
        logic [8:0] t;
        t = {1'b0, mul8(a, ~f)} + {1'b0, mul8(b, f)};
        return t[8] ? 8'hFF : t[7:0];
    endfunction
    function automatic logic [7:0] ch(input logic [31:0] c, input int i); return c[i*8 +: 8]; endfunction

    // ---- pipeline registers (Q1..Q8)
    typedef struct packed {
        logic        buf_;
        logic [9:0]  pix;
        logic [31:0] base, off;
        logic [7:0]  fogf;
        logic        tex;
        logic [1:0]  inst;
        logic        ua, offs, fog;
        logic [2:0]  sf, df;
        logic        at;
    } ctl_t;
    logic [8:1]  qv;
    ctl_t        qc [8:1];
    logic [31:0] q1_t00, q1_t10, q1_t01, q1_t11;
    logic [7:0]  q1_fu, q1_fv;
    logic [31:0] q2_top, q2_bot;
    logic [7:0]  q2_fv;
    logic [31:0] q3_tex, q4_col, q5_col, q6_src, q6_dst, q7_src, q7_dst;
    logic        q7_pass, q8_pass;
    logic [31:0] q8_out;

    // a pixel already in the pipeline holds the input back
    logic hit;
    always_comb begin
        hit = 1'b0;
        for (int s = 1; s <= 8; s++) if (qv[s] && qc[s].pix == in_pix && qc[s].buf_ == in_buf) hit = 1'b1;
    end
    assign in_ready = !hit;
    wire take = in_valid && in_ready;

    // ---- colour buffers: read at the end of stage 4's cycle (the data registered with stage 6), written at the end of
    //      stage 8's; the write-back reads the other buffer
    logic [31:0] cq [2];
    logic [9:0]  wb_pix_r;
    logic        wb_buf_r;
    genvar b;
    generate for (b = 0; b < 2; b++) begin : cbuf
        wire wr_here = qv[8] && q8_pass && qc[8].buf_ == b;
        wire rd_wb   = wb_valid && wb_buf == b;
        gpu_sdpram #(.W(32), .D(1024)) u_c (.clk, .we(wr_here), .wa(qc[8].pix), .wd(q8_out),
                                            .ra(rd_wb ? wb_pix : qc[4].pix), .q(cq[b]));
    end endgenerate

    always_ff @(posedge clk) begin
        if (rst) qv <= '0;
        else qv <= {qv[7:1], take};
        // Q1: the inputs
        qc[1].buf_ <= in_buf; qc[1].pix <= in_pix; qc[1].base <= in_base; qc[1].off <= in_off; qc[1].fogf <= in_fogf;
        qc[1].tex <= in_tex; qc[1].inst <= in_inst; qc[1].ua <= in_ua; qc[1].offs <= in_offs; qc[1].fog <= in_fog;
        qc[1].sf <= in_sf; qc[1].df <= in_df; qc[1].at <= in_at;
        q1_t00 <= in_ita ? {8'hFF, in_t00[23:0]} : in_t00;
        q1_t10 <= in_ita ? {8'hFF, in_t10[23:0]} : in_t10;
        q1_t01 <= in_ita ? {8'hFF, in_t01[23:0]} : in_t01;
        q1_t11 <= in_ita ? {8'hFF, in_t11[23:0]} : in_t11;
        q1_fu <= in_fu; q1_fv <= in_fv;
        for (int s = 2; s <= 8; s++) qc[s] <= qc[s-1];
        // Q2: filter in u
        for (int i = 0; i < 4; i++) begin
            q2_top[i*8 +: 8] <= lerp8(ch(q1_t00, i), ch(q1_t10, i), q1_fu);
            q2_bot[i*8 +: 8] <= lerp8(ch(q1_t01, i), ch(q1_t11, i), q1_fu);
        end
        q2_fv <= q1_fv;
        // Q3: filter in v
        for (int i = 0; i < 4; i++) q3_tex[i*8 +: 8] <= lerp8(ch(q2_top, i), ch(q2_bot, i), q2_fv);
        // Q4: the shading instruction
        begin
            ctl_t c; logic [7:0] ta; c = qc[3]; ta = q3_tex[31:24];
            for (int i = 0; i < 3; i++) begin
                logic [7:0] t, bs; t = ch(q3_tex, i); bs = ch(c.base, i);
                if (!c.tex) q4_col[i*8 +: 8] <= bs;
                else case (c.inst)
                    2'd0: q4_col[i*8 +: 8] <= t;
                    2'd2: q4_col[i*8 +: 8] <= mix8(bs, t, ta);
                    default: q4_col[i*8 +: 8] <= mul8(t, bs);
                endcase
            end
            if (!c.tex) q4_col[31:24] <= c.base[31:24];
            else case (c.inst)
                2'd0, 2'd1: q4_col[31:24] <= ta;
                2'd2: q4_col[31:24] <= c.base[31:24];
                default: q4_col[31:24] <= mul8(ta, c.base[31:24]);
            endcase
        end
        // Q5: offset colour (saturating), alpha off
        begin
            ctl_t c; c = qc[4];
            for (int i = 0; i < 3; i++) begin
                logic [8:0] sum; sum = {1'b0, ch(q4_col, i)} + (c.offs ? {1'b0, ch(c.off, i)} : 9'd0);
                q5_col[i*8 +: 8] <= sum[8] ? 8'hFF : sum[7:0];
            end
            q5_col[31:24] <= c.ua ? q4_col[31:24] : 8'hFF;
        end
        // Q6: fog; the destination arrives
        begin
            ctl_t c; c = qc[5];
            for (int i = 0; i < 3; i++)
                q6_src[i*8 +: 8] <= c.fog ? mix8(ch(q5_col, i), fog_col[i*8 +: 8], c.fogf) : ch(q5_col, i);
            q6_src[31:24] <= q5_col[31:24];
            q6_dst <= cq[qc[5].buf_];
        end
        // Q7: the factors applied
        begin
            ctl_t c; logic [7:0] sa, da; c = qc[6]; sa = q6_src[31:24]; da = q6_dst[31:24];
            for (int i = 0; i < 4; i++) begin
                logic [7:0] s, d, fs, fd;
                s = ch(q6_src, i); d = ch(q6_dst, i);
                case (c.sf)
                    3'd0: fs = 8'd0;   3'd1: fs = 8'hFF;  3'd2: fs = d;   3'd3: fs = ~d;
                    3'd4: fs = sa;     3'd5: fs = ~sa;    3'd6: fs = da;  default: fs = ~da;
                endcase
                case (c.df)
                    3'd0: fd = 8'd0;   3'd1: fd = 8'hFF;  3'd2: fd = s;   3'd3: fd = ~s;
                    3'd4: fd = sa;     3'd5: fd = ~sa;    3'd6: fd = da;  default: fd = ~da;
                endcase
                q7_src[i*8 +: 8] <= mul8(s, fs);
                q7_dst[i*8 +: 8] <= mul8(d, fd);
            end
            q7_pass <= !c.at || sa >= at_ref;
        end
        // Q8: the sum, saturated; written at the end of this cycle
        for (int i = 0; i < 4; i++) begin
            logic [8:0] sum; sum = {1'b0, ch(q7_src, i)} + {1'b0, ch(q7_dst, i)};
            q8_out[i*8 +: 8] <= sum[8] ? 8'hFF : sum[7:0];
        end
        q8_pass <= q7_pass;
    end

    // ---- write-back: packing (one clock after the read)
    logic        wb_v1;
    logic [9:0]  wb_p1;
    logic [2:0]  wb_m1;
    logic        wb_d1, wb_k1;
    logic [7:0]  wb_t1;
    always_ff @(posedge clk) begin
        wb_v1 <= wb_valid && !rst; wb_p1 <= wb_pix; wb_m1 <= wb_mode; wb_d1 <= wb_dither; wb_k1 <= wb_k; wb_t1 <= wb_athr;
        wb_buf_r <= wb_buf;
    end
    // 4 x 4 ordered dither, added before truncation to 5, 6 or 4 bits (the amounts are in eighths of the dropped LSB)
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
    always_ff @(posedge clk) begin
        logic [31:0] c; logic [7:0] r, g, bl, a, r5, g5, b5, g6, a4, r4, g4, b4; logic [3:0] d;
        c = cq[wb_buf_r]; a = c[31:24]; r = c[23:16]; g = c[15:8]; bl = c[7:0];
        d = wb_d1 ? bayer(wb_p1[1:0], wb_p1[6:5]) : 4'd0;
        r5 = dith(r, d, 5); g5 = dith(g, d, 5); b5 = dith(bl, d, 5); g6 = dith(g, d, 6);
        a4 = dith(a, d, 4); r4 = dith(r, d, 4); g4 = dith(g, d, 4); b4 = dith(bl, d, 4);
        wo_valid <= wb_v1; wo_pix <= wb_p1;
        case (wb_m1)
            3'd0: wo_data <= {16'd0, wb_k1, r5[7:3], g5[7:3], b5[7:3]};
            3'd1: wo_data <= {16'd0, r5[7:3], g6[7:2], b5[7:3]};
            3'd2: wo_data <= {16'd0, a4[7:4], r4[7:4], g4[7:4], b4[7:4]};
            3'd3: wo_data <= {16'd0, a >= wb_t1, r5[7:3], g5[7:3], b5[7:3]};
            3'd4: wo_data <= {8'd0, r, g, bl};
            3'd5: wo_data <= {{8{wb_k1}}, r, g, bl};
            default: wo_data <= c;
        endcase
    end

    assign idle = qv == '0;
endmodule
