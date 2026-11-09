// tsp_texel: the TSP front end's texel addressing and decoding (docs/gpu.md 4.5).
//
// Address part (5 stages, one pixel a clock): the integer texel coordinates of a bilinear quad's top-left texel ->
// for the four texels (u, v), (u+1, v), (u, v+1), (u+1, v+1): wrap, clamp or flip in each direction (TSP word bits 18-15),
// then the texel's index in the texture (twiddled: Morton order with v in the even bits, the smaller side's square
// blocks one after the other; or row-major with the width or TEXT_CONTROL's stride), then its byte address in video
// memory from the texture control word's base (8-byte units) and a mip-level offset given by the caller:
//   16-bit formats  base + mip + 2 idx;  8-bit palette  base + mip + idx;  4-bit palette  base + mip + idx / 2 (low
//   nibble first);  VQ  the index byte at base + 2048 + mip + idx(u/2, v/2) and, after it is read, the code word at
//   base + 8 * index + 2 * (Morton position of the texel in its 2 x 2 block)  (vq_code below).
// Decode part (function texel_argb, one texel): the 32-bit word holding the texel and its neighbour -> ARGB8888.
//   1555, 565, 4444 (bits repeated into the low bits), YUV422 (the pair's U from the even texel, V from the odd one;
//   coefficients 1.402, 0.344, 0.714, 1.772 in 1/256 steps), bump map -> opaque white (deferred), palette entries in
//   the palette RAM's format (PAL_RAM_CTRL: 0 1555, 1 565, 2 4444, 3 8888).
// Formats (texture control word bits 29-27): 0 1555, 1 565, 2 4444, 3 YUV422, 4 bump, 5 4-bit palette, 6 8-bit palette.
module tsp_texel (
    input  logic        clk,
    input  logic        in_valid,
    input  logic [15:0] in_u, in_v,             // signed: the quad's top-left texel
    input  logic [2:0]  in_usz, in_vsz,         // size 8 << n
    input  logic        in_uclamp, in_vclamp, in_uflip, in_vflip,
    input  logic [2:0]  in_fmt,
    input  logic        in_twid,                // twiddled (not the "non-twiddled" bit)
    input  logic        in_strd,                // non-twiddled with TEXT_CONTROL's stride
    input  logic [4:0]  in_stride,              // TEXT_CONTROL[4:0]: the stride in 32-texel units
    input  logic        in_vq,
    input  logic [20:0] in_base,                // 8-byte units
    input  logic [22:0] in_mip,                 // byte offset of the mip level (0 without mipmaps)
    output logic        out_valid,
    output logic [22:0] out_addr [4],           // byte address of each texel (VQ: of its index byte)
    output logic        out_nib  [4],           // 4-bit: the high nibble
    output logic [1:0]  out_sub  [4]            // VQ: the texel's place in its 2 x 2 code
);
    // ---- 1: wrap, clamp, flip
    function automatic logic [10:0] fold(input logic signed [16:0] c, input logic [2:0] sz, input logic cl, input logic fl);
        logic [10:0] s; logic signed [16:0] m;
        s = 11'(8) << sz;
        if (cl) return (c < 0) ? 11'd0 : (c >= $signed({6'd0, s})) ? s - 1'b1 : 11'(c);
        m = c & $signed({5'd0, s, 1'b0} - 1);                       // c mod 2s (s a power of two)
        if (fl && m >= $signed({6'd0, s})) return 11'({s, 1'b0} - 1'b1 - 11'(m));
        return 11'(m) & (s - 1'b1);
    endfunction
    logic        v0, uc0, vc0, uf0, vf0, twid0, strd0, vq0;
    logic [15:0] u0, vv0;
    logic [2:0]  usz0, vsz0, fmt0;
    logic [4:0]  stride0;
    logic [20:0] base0;
    logic [22:0] mip0;
    always_ff @(posedge clk) begin
        v0 <= in_valid; u0 <= in_u; vv0 <= in_v; usz0 <= in_usz; vsz0 <= in_vsz; uc0 <= in_uclamp; vc0 <= in_vclamp;
        uf0 <= in_uflip; vf0 <= in_vflip; fmt0 <= in_fmt; twid0 <= in_twid; strd0 <= in_strd; stride0 <= in_stride;
        vq0 <= in_vq; base0 <= in_base; mip0 <= in_mip;
    end
    logic        v1;
    logic [10:0] u1 [2], w1 [2];               // the two columns, the two rows
    logic [2:0]  usz1, vsz1, fmt1;
    logic        twid1, strd1, vq1;
    logic [4:0]  stride1;
    logic [22:0] base1;
    always_ff @(posedge clk) begin
        v1 <= v0;
        for (int i = 0; i < 2; i++) begin
            u1[i] <= fold($signed({u0[15], u0}) + 17'(i), usz0, uc0, uf0);
            w1[i] <= fold($signed({vv0[15], vv0}) + 17'(i), vsz0, vc0, vf0);
        end
        usz1 <= usz0; vsz1 <= vsz0; fmt1 <= fmt0; twid1 <= twid0; strd1 <= strd0; vq1 <= vq0; stride1 <= stride0;
        base1 <= {base0, 3'b0} + mip0;
    end

    // ---- 2: the index in the texture
    function automatic logic [19:0] morton(input logic [9:0] x, input logic [9:0] y);   // y in the even bits
        logic [19:0] r; for (int b = 0; b < 10; b++) begin r[2*b] = y[b]; r[2*b+1] = x[b]; end return r;
    endfunction
    // the twiddled index's two parts: the Morton index inside the square block, and the blocks before it
    function automatic logic [39:0] twparts(input logic [10:0] u, input logic [10:0] v, input logic [3:0] lu,
                                            input logic [3:0] lv);    // log2 of the sides
        logic [3:0] m; logic [10:0] s; logic [19:0] inner, blk;
        m = (lu < lv) ? lu : lv;
        s = 11'(1) << m;                                    // the square block's side
        inner = morton(10'(u & (s - 1'b1)), 10'(v & (s - 1'b1)));
        blk = (lu > lv) ? 20'(u >> m) : 20'(v >> m);
        return {inner, 20'(blk << (2 * m))};
    endfunction
    logic        v2a;
    logic [19:0] pa2 [4], pb2 [4];              // the two parts of the index, added in the next stage
    logic [1:0]  sub2a [4];
    logic [2:0]  fmt2a;
    logic        vq2a;
    logic [22:0] base2a;
    logic        v2;
    logic [19:0] idx2 [4];
    logic [1:0]  sub2 [4];
    logic [2:0]  fmt2;
    logic        vq2;
    logic [22:0] base2;
    always_ff @(posedge clk) begin
        v2a <= v1; fmt2a <= fmt1; vq2a <= vq1; base2a <= base1;
        for (int k = 0; k < 4; k++) begin
            logic [10:0] u, v; u = u1[k & 1]; v = w1[k >> 1];
            if (vq1) begin
                {pa2[k], pb2[k]} <= twparts(u >> 1, v >> 1, {1'b0, usz1} + 4'd2, {1'b0, vsz1} + 4'd2);
                sub2a[k] <= {u[0], v[0]};
            end else if (twid1) begin
                {pa2[k], pb2[k]} <= twparts(u, v, {1'b0, usz1} + 4'd3, {1'b0, vsz1} + 4'd3); sub2a[k] <= '0;
            end else begin
                logic [10:0] w; w = strd1 ? 11'({stride1, 5'd0}) : (11'(8) << usz1);
                pa2[k] <= 20'(v * w); pb2[k] <= 20'(u); sub2a[k] <= '0;
            end
        end
    end
    always_ff @(posedge clk) begin
        v2 <= v2a; fmt2 <= fmt2a; vq2 <= vq2a; base2 <= base2a;
        for (int k = 0; k < 4; k++) begin idx2[k] <= pa2[k] + pb2[k]; sub2[k] <= sub2a[k]; end
    end

    // ---- 3: byte addresses
    always_ff @(posedge clk) begin
        out_valid <= v2;
        for (int k = 0; k < 4; k++) begin
            if (vq2)                out_addr[k] <= base2 + 23'd2048 + 23'(idx2[k]);
            else if (fmt2 == 3'd6)  out_addr[k] <= base2 + 23'(idx2[k]);
            else if (fmt2 == 3'd5)  out_addr[k] <= base2 + 23'(idx2[k] >> 1);
            else                    out_addr[k] <= base2 + 23'({idx2[k], 1'b0});
            out_nib[k] <= !vq2 && fmt2 == 3'd5 && idx2[k][0];
            out_sub[k] <= sub2[k];
        end
    end
endmodule

// tsp_texdec: one texel to ARGB8888 (three clocks). t16: the texel's 16-bit word; p16: the other texel of its 32-bit pair
// (YUV422: the even texel carries U in its low byte, the odd one V; Y in the high byte -- to be checked on hardware);
// odd: the texel is the pair's odd one; pal: its palette entry (palette formats), in PAL_RAM_CTRL's format.
module tsp_texdec (
    input  logic        clk,
    input  logic [2:0]  fmt,
    input  logic [1:0]  pal_fmt,
    input  logic [15:0] t16, p16,
    input  logic        odd,
    input  logic [31:0] pal,
    output logic [31:0] argb
);
    function automatic logic [31:0] w16(input logic [15:0] w, input logic [1:0] f);   // 0 1555, 1 565, 2 4444
        case (f)
            2'd0: return {{8{w[15]}}, w[14:10], w[14:12], w[9:5], w[9:7], w[4:0], w[4:2]};
            2'd1: return {8'hFF, w[15:11], w[15:13], w[10:5], w[10:9], w[4:0], w[4:2]};
            default: return {w[15:12], w[15:12], w[11:8], w[11:8], w[7:4], w[7:4], w[3:0], w[3:0]};
        endcase
    endfunction
    function automatic logic [7:0] clamp8(input logic signed [10:0] x); return x < 0 ? 8'd0 : x > 255 ? 8'hFF : 8'(x); endfunction
    logic [2:0]  f_r;
    logic [1:0]  pf_r;
    logic [15:0] t_r, p_r;
    logic        o_r;
    logic [31:0] pal_r;
    always_ff @(posedge clk) begin f_r <= fmt; pf_r <= pal_fmt; t_r <= t16; p_r <= p16; o_r <= odd; pal_r <= pal; end
    // YUV: the products a stage of their own
    logic signed [17:0] pr, pgu, pgv, pb;
    logic [7:0]  y_s;
    logic [2:0]  f_s;
    logic [31:0] o_s;                           // the other formats' result, a stage early
    always_ff @(posedge clk) begin
        logic signed [8:0] uu, vv;
        uu = $signed({1'b0, o_r ? p_r[7:0] : t_r[7:0]}) - 9'sd128;
        vv = $signed({1'b0, o_r ? t_r[7:0] : p_r[7:0]}) - 9'sd128;
        pr <= 18'(vv) * 18'sd359; pgu <= 18'(uu) * 18'sd88; pgv <= 18'(vv) * 18'sd183; pb <= 18'(uu) * 18'sd454;
        y_s <= t_r[15:8]; f_s <= f_r;
        case (f_r)
            3'd0, 3'd1, 3'd2: o_s <= w16(t_r, f_r[1:0]);
            3'd5, 3'd6: o_s <= pf_r == 2'd3 ? pal_r : w16(pal_r[15:0], pf_r);
            default: o_s <= 32'hFFFF_FFFF;              // bump map: deferred
        endcase
    end
    always_ff @(posedge clk) begin
        if (f_s == 3'd3) begin
            logic signed [10:0] y, r, g, b;
            y = $signed({3'd0, y_s});
            r = y + 11'(pr >>> 8);
            g = y - 11'((pgu + pgv) >>> 8);
            b = y + 11'(pb >>> 8);
            argb <= {8'hFF, clamp8(r), clamp8(g), clamp8(b)};
        end else argb <= o_s;
    end
endmodule
