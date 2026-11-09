// tsp_texel: the TSP front end's texel addressing and decoding (docs/gpu.md 4.5).
//
// Address part (3 stages, one pixel a clock): the integer texel coordinates of a bilinear quad's top-left texel ->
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
    logic        v1;
    logic [10:0] u1 [2], w1 [2];               // the two columns, the two rows
    logic [2:0]  usz1, vsz1, fmt1;
    logic        twid1, strd1, vq1;
    logic [4:0]  stride1;
    logic [22:0] base1;
    always_ff @(posedge clk) begin
        v1 <= in_valid;
        for (int i = 0; i < 2; i++) begin
            u1[i] <= fold($signed({in_u[15], in_u}) + 17'(i), in_usz, in_uclamp, in_uflip);
            w1[i] <= fold($signed({in_v[15], in_v}) + 17'(i), in_vsz, in_vclamp, in_vflip);
        end
        usz1 <= in_usz; vsz1 <= in_vsz; fmt1 <= in_fmt; twid1 <= in_twid; strd1 <= in_strd; vq1 <= in_vq; stride1 <= in_stride;
        base1 <= {in_base, 3'b0} + in_mip;
    end

    // ---- 2: the index in the texture
    function automatic logic [19:0] morton(input logic [9:0] x, input logic [9:0] y);   // y in the even bits
        logic [19:0] r; for (int b = 0; b < 10; b++) begin r[2*b] = y[b]; r[2*b+1] = x[b]; end return r;
    endfunction
    function automatic logic [19:0] twidx(input logic [10:0] u, input logic [10:0] v, input logic [3:0] lu,
                                          input logic [3:0] lv);    // log2 of the sides
        logic [3:0] m; logic [10:0] s; logic [19:0] inner, blk;
        m = (lu < lv) ? lu : lv;
        s = 11'(1) << m;                                    // the square block's side
        inner = morton(10'(u & (s - 1'b1)), 10'(v & (s - 1'b1)));
        blk = (lu > lv) ? 20'(u >> m) : 20'(v >> m);
        return inner + (blk << (2 * m));
    endfunction
    logic        v2;
    logic [19:0] idx2 [4];
    logic [1:0]  sub2 [4];
    logic [2:0]  fmt2;
    logic        vq2;
    logic [22:0] base2;
    always_ff @(posedge clk) begin
        v2 <= v1; fmt2 <= fmt1; vq2 <= vq1; base2 <= base1;
        for (int k = 0; k < 4; k++) begin
            logic [10:0] u, v; u = u1[k & 1]; v = w1[k >> 1];
            if (vq1) begin
                idx2[k] <= twidx(u >> 1, v >> 1, {1'b0, usz1} + 4'd2, {1'b0, vsz1} + 4'd2);
                sub2[k] <= {u[0], v[0]};
            end else if (twid1) begin
                idx2[k] <= twidx(u, v, {1'b0, usz1} + 4'd3, {1'b0, vsz1} + 4'd3); sub2[k] <= '0;
            end else begin
                logic [10:0] w; w = strd1 ? 11'({stride1, 5'd0}) : (11'(8) << usz1);
                idx2[k] <= 20'(v * w) + 20'(u); sub2[k] <= '0;
            end
        end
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

// tsp_texdec: one texel to ARGB8888 (one clock). t16: the texel's 16-bit word; p16: the other texel of its 32-bit pair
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
    always_ff @(posedge clk) begin
        case (fmt)
            3'd0, 3'd1, 3'd2: argb <= w16(t16, fmt[1:0]);
            3'd3: begin
                logic signed [8:0] uu, vv; logic signed [10:0] y, r, g, b;
                y  = $signed({3'd0, t16[15:8]});
                uu = $signed({1'b0, odd ? p16[7:0] : t16[7:0]}) - 9'sd128;
                vv = $signed({1'b0, odd ? t16[7:0] : p16[7:0]}) - 9'sd128;
                r = y + 11'((18'(vv) * 18'sd359) >>> 8);
                g = y - 11'((18'(uu) * 18'sd88 + 18'(vv) * 18'sd183) >>> 8);
                b = y + 11'((18'(uu) * 18'sd454) >>> 8);
                argb <= {8'hFF, clamp8(r), clamp8(g), clamp8(b)};
            end
            3'd5, 3'd6: argb <= pal_fmt == 2'd3 ? pal : w16(pal[15:0], pal_fmt);
            default: argb <= 32'hFFFF_FFFF;                 // bump map: deferred
        endcase
    end
endmodule
