// tsp_texel: the TSP front end's texel addressing and decoding (docs/gpu.md 4.5, 5c).
//
// Address part (5 stages, one quad a clock): the integer texel coordinates of a bilinear quad's top-left texel ->
// for the four texels (u, v), (u+1, v), (u, v+1), (u+1, v+1): wrap, clamp or flip in each direction (TSP word bits 18-15),
// then the texel's index in the texture (twiddled: Morton order with v in the even bits, the smaller side's square
// blocks one after the other; or row-major with the width or TEXT_CONTROL's stride), then its byte address in video
// memory from the texture control word's base (8-byte units) and a mip-level offset given by the caller:
//   16-bit formats  base + mip + 2 idx;  8-bit palette  base + mip + idx;  4-bit palette  base + mip + idx / 2 (low
//   nibble first);  VQ  the index byte at base + 2048 + mip + idx(u/2, v/2) and, after it is read, the code word at
//   base + 8 * index + 2 * (Morton position of the texel in its 2 x 2 block).
// Sizes are log2 (0..10: 1..1024 texels), so that mip levels below 8 x 8 are addressed too.
// The index is a sum F(u) + G(v) of a part that depends on the column only and a part that depends on the row only
// (twiddled: the Morton bits of u and the blocks along u, the Morton bits of v and the blocks along v -- disjoint bits;
// row-major: u and v * width). The four texels therefore need two F and two G, and the four addresses are
// (base + G(v_j)) + F(u_i): two adds for the rows, four for the texels.
// Decode part (tsp_texdec, one texel): the 16-bit texel and its pair -> ARGB8888.
//   1555, 565, 4444 (bits repeated into the low bits), YUV422 (the pair's U from the even texel, V from the odd one;
//   coefficients 1.402, 0.344, 0.714, 1.772 in 1/256 steps), bump map -> opaque white (deferred), palette entries in
//   the palette RAM's format (PAL_RAM_CTRL: 0 1555, 1 565, 2 4444, 3 8888).
// Formats (texture control word bits 29-27): 0 1555, 1 565, 2 4444, 3 YUV422, 4 bump, 5 4-bit palette, 6 8-bit palette.
module tsp_texel (
    input  logic        clk,
    input  logic        in_valid,
    input  logic [15:0] in_u, in_v,             // signed: the quad's top-left texel
    input  logic [3:0]  in_usz, in_vsz,         // log2 of the size, 0..10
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
    // The size s is a power of two, so the fold is masks alone: m2 = 2s - 1 comes registered with the coordinate.
    // Clamped: 0 below, s - 1 from s up (any bit above the mask). Else c mod 2s, mirrored (2s - 1 - c: the low bits
    // inverted) when flipped and bit s of c is set.
    function automatic logic [10:0] fold(input logic signed [16:0] c, input logic [11:0] m2, input logic cl, input logic fl);
        logic [10:0] mk; logic hi;
        mk = m2[11:1];                                              // s - 1
        hi = |(c[11:0] & m2 & ~{1'b0, mk});                         // bit s of c
        if (cl) return c[16] ? 11'd0 : (|(c[15:0] & ~{5'd0, mk})) ? mk : c[10:0];
        return ((fl && hi) ? ~c[10:0] : c[10:0]) & mk;
    endfunction
    function automatic logic [11:0] mask2(input logic [3:0] sz);
        logic [11:0] r; for (int j = 0; j < 12; j++) r[j] = 4'(j) <= sz; return r;
    endfunction
    logic        v0, uc0, vc0, uf0, vf0, twid0, strd0, vq0;
    logic [15:0] u0, vv0;
    logic [3:0]  usz0, vsz0;
    logic [11:0] um0, vm0;                     // 2 * size - 1
    logic [2:0]  fmt0;
    logic [4:0]  stride0;
    logic [20:0] base0;
    // mip0's low bits go on unchanged through base1 and base2: left alone, Quartus makes that a shift register in a
    // block RAM shared with other blocks' chains, with the mip offset's logic in front of the RAM's input
    (* altera_attribute = "-name AUTO_SHIFT_REGISTER_RECOGNITION OFF" *) logic [22:0] mip0;
    always_ff @(posedge clk) begin
        v0 <= in_valid; u0 <= in_u; vv0 <= in_v; usz0 <= in_usz; vsz0 <= in_vsz; uc0 <= in_uclamp; vc0 <= in_vclamp;
        uf0 <= in_uflip; vf0 <= in_vflip; fmt0 <= in_fmt; twid0 <= in_twid; strd0 <= in_strd; stride0 <= in_stride;
        vq0 <= in_vq; base0 <= in_base; mip0 <= in_mip; um0 <= mask2(in_usz); vm0 <= mask2(in_vsz);
    end
    // the twiddle's controls depend on the sizes only: made here, a stage ahead of their use (lu, lv the log2 sizes of
    // the grid -- VQ: of the 2 x 2 blocks --, m the smaller: the square block's side; msk its mask; the row width)
    logic        v1;
    logic [10:0] u1 [2], w1 [2];               // the two columns, the two rows
    logic [2:0]  fmt1;
    logic        tw1, vq1, ualong1, valong1;
    logic [3:0]  m1;
    logic [10:0] msk1, rw1;
    logic [22:0] base1;
    always_ff @(posedge clk) begin
        logic [3:0] lu, lv, m;
        lu = vq0 ? (usz0 == 0 ? 4'd0 : usz0 - 1'b1) : usz0;   // VQ: the 2 x 2 blocks' grid
        lv = vq0 ? (vsz0 == 0 ? 4'd0 : vsz0 - 1'b1) : vsz0;
        m  = (lu < lv) ? lu : lv;
        v1 <= v0;
        for (int i = 0; i < 2; i++) begin
            u1[i] <= fold($signed({u0[15], u0}) + 17'(i), um0, uc0, uf0);
            w1[i] <= fold($signed({vv0[15], vv0}) + 17'(i), vm0, vc0, vf0);
        end
        fmt1 <= fmt0; tw1 <= vq0 || twid0; vq1 <= vq0;
        m1 <= m; msk1 <= 11'((12'(1) << m) - 1'b1); ualong1 <= lu > lv; valong1 <= lu < lv;
        rw1 <= strd0 ? 11'({stride0, 5'd0}) : 11'(12'(1) << usz0);
        base1 <= {base0, 3'b0} + mip0 + (vq0 ? 23'd2048 : 23'd0);
    end

    // ---- 2: the column parts F(u_i) and the row parts G(v_j) of the index
    // twiddled: x's bits go to the odd places (y in the even ones) inside the square block of side 2^m, m the smaller
    // side's log2; the blocks follow each other along the longer side, each 4^m texels: the bits of the coordinate
    // above the block's, moved up by m more places
    function automatic logic [19:0] dil(input logic [9:0] x, input logic odd);
        logic [19:0] r; r = '0; for (int b = 0; b < 10; b++) r[2*b + (odd ? 1 : 0)] = x[b]; return r;
    endfunction
    logic        v2;
    logic [19:0] f2 [2], g2 [2];
    logic [1:0]  sub2 [4];
    logic [2:0]  fmt2;
    logic        vq2;
    logic [22:0] base2;
    always_ff @(posedge clk) begin
        v2 <= v1; fmt2 <= fmt1; vq2 <= vq1; base2 <= base1;
        for (int i = 0; i < 2; i++) begin
            logic [10:0] u, v;
            u = vq1 ? u1[i] >> 1 : u1[i];
            v = vq1 ? w1[i] >> 1 : w1[i];
            if (tw1) begin
                // twpart's two halves with the one shifter: only the longer side's coordinate has its upper bits moved up (ualong1 and valong1 are never both set)
                logic [19:0] sh;
                sh = 20'(20'((ualong1 ? u : v) & ~msk1) << m1);
                f2[i] <= dil(10'(u & msk1), 1'b1) | (ualong1 ? sh : 20'd0);
                g2[i] <= dil(10'(v & msk1), 1'b0) | (valong1 ? sh : 20'd0);
            end else begin
                f2[i] <= 20'(u1[i]);                // row-major is never VQ (tw1 covers it): the registers themselves
                g2[i] <= 20'(w1[i] * rw1);          // into the multiplier
            end
        end
        for (int k = 0; k < 4; k++) sub2[k] <= vq1 ? {u1[k & 1][0], w1[k >> 1][0]} : 2'd0;
    end

    // ---- 3: the rows' addresses, the columns' offsets, scaled by the texel size
    //      16-bit x2, 8-bit (and VQ indices) x1, 4-bit x1/2 with the nibble from the index's bit 0
    logic        v3;
    logic [22:0] a3 [2], o3 [2];
    logic        n3 [4];
    logic [1:0]  sub3 [4];
    always_ff @(posedge clk) begin
        v3 <= v2;
        for (int j = 0; j < 2; j++) begin
            if (vq2 || fmt2 == 3'd6) begin a3[j] <= base2 + 23'(g2[j]); o3[j] <= 23'(f2[j]); end
            else if (fmt2 == 3'd5)   begin a3[j] <= base2 + 23'(g2[j] >> 1); o3[j] <= 23'(f2[j] >> 1); end
            else                     begin a3[j] <= base2 + 23'({g2[j], 1'b0}); o3[j] <= 23'({f2[j], 1'b0}); end
        end
        // the nibble: the index's bit 0 (F and G have no bit in common, or G is even)
        for (int k = 0; k < 4; k++) begin
            n3[k] <= !vq2 && fmt2 == 3'd5 && (g2[k >> 1][0] | f2[k & 1][0]); sub3[k] <= sub2[k];
        end
    end

    // ---- 4: byte addresses
    always_ff @(posedge clk) begin
        out_valid <= v3;
        for (int k = 0; k < 4; k++) begin
            out_addr[k] <= a3[k >> 1] + o3[k & 1];
            out_nib[k]  <= n3[k];
            out_sub[k]  <= sub3[k];
        end
    end
endmodule

// tsp_texdec: one texel to ARGB8888 (three clocks). t16: the texel's 16-bit word; p16: the other texel of its 32-bit pair
// (YUV422: the even texel carries U in its low byte, the odd one V; Y in the high byte -- to be checked on hardware);
// odd: the texel is the pair's odd one; pal: its palette entry (palette formats), in PAL_RAM_CTRL's format.
// YUV: 0 the conversion's four constant products in DSP blocks (3 a decoder), 1 the same products as shifts and adds in
// logic (bit-exact), 2 no YUV conversion here (fmt 3 gives 0: for a single shared converter elsewhere), 3 the same
// products read from two 256-entry tables in block RAM (one indexed by U, one by V; bit-exact; 2 M10K a decoder).
module tsp_texdec #(
    parameter int YUV = 3
) (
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
    // YUV = 3: tables of the products by U - 128 and by V - 128, read as the inputs are registered (the address
    // register is the RAM's own); their words go through the products' registers
    logic [35:0] uq, vq;
    generate if (YUV == 3) begin : g_rom
        (* ramstyle = "M10K" *) logic [35:0] tu [256];
        (* ramstyle = "M10K" *) logic [35:0] tv [256];
        initial for (int i = 0; i < 256; i++) begin
            logic signed [17:0] d; d = 18'(i) - 18'sd128;
            tu[i] = {18'(d * 18'sd454), 18'(d * 18'sd88)};
            tv[i] = {18'(d * 18'sd359), 18'(d * 18'sd183)};
        end
        always_ff @(posedge clk) begin uq <= tu[odd ? p16[7:0] : t16[7:0]]; vq <= tv[odd ? t16[7:0] : p16[7:0]]; end
    end else begin : g_norom
        assign uq = '0; assign vq = '0;
    end endgenerate
    logic signed [17:0] pr, pgu, pgv, pb;
    logic [7:0]  y_s;
    logic [2:0]  f_s;
    logic [31:0] o_s;                           // the other formats' result, a stage early
    always_ff @(posedge clk) begin
        logic signed [8:0] uu, vv;
        uu = $signed({1'b0, o_r ? p_r[7:0] : t_r[7:0]}) - 9'sd128;
        vv = $signed({1'b0, o_r ? t_r[7:0] : p_r[7:0]}) - 9'sd128;
        if (YUV == 3) begin
            pr <= $signed(vq[35:18]); pgu <= $signed(uq[17:0]); pgv <= $signed(vq[17:0]); pb <= $signed(uq[35:18]);
        end else if (YUV == 0) begin
            pr <= 18'(vv) * 18'sd359; pgu <= 18'(uu) * 18'sd88; pgv <= 18'(vv) * 18'sd183; pb <= 18'(uu) * 18'sd454;
        end else begin                          // 359 = 256+64+32+8-1, 88 = 64+16+8, 183 = 128+32+16+8-1, 454 = 512-64+8-2
            logic signed [17:0] u, v; u = 18'(uu); v = 18'(vv);
            pr  <= (v <<< 8) + (v <<< 6) + (v <<< 5) + (v <<< 3) - v;
            pgu <= (u <<< 6) + (u <<< 4) + (u <<< 3);
            pgv <= (v <<< 7) + (v <<< 5) + (v <<< 4) + (v <<< 3) - v;
            pb  <= (u <<< 9) - (u <<< 6) + (u <<< 3) - (u <<< 1);
        end
        y_s <= t_r[15:8]; f_s <= f_r;
        case (f_r)
            3'd0, 3'd1, 3'd2: o_s <= w16(t_r, f_r[1:0]);
            3'd5, 3'd6: o_s <= pf_r == 2'd3 ? pal_r : w16(pal_r[15:0], pf_r);
            default: o_s <= 32'hFFFF_FFFF;              // bump map: deferred
        endcase
    end
    always_ff @(posedge clk) begin
        if (f_s == 3'd3 && YUV == 2) argb <= 32'd0;
        else if (f_s == 3'd3) begin
            logic signed [10:0] y, r, g, b;
            y = $signed({3'd0, y_s});
            r = y + 11'(pr >>> 8);
            g = y - 11'((pgu + pgv) >>> 8);
            b = y + 11'(pb >>> 8);
            argb <= {8'hFF, clamp8(r), clamp8(g), clamp8(b)};
        end else argb <= o_s;
    end
endmodule
