// tsp_front: the TSP's front end (docs/gpu.md 5d): for every pixel the tile sequencer offers (tag, 1/w, place), the
// polygon's parameters, perspective-correct interpolation, the mip level, the texel addressing (tsp_texel) and the texel
// cache with its decoders (tsp_tcache); out: one pixel a clock with everything tsp_shade takes.
//
// Parameters of a triangle (private format written by the TA; 12 beats of 64 bits at tag[17:0] * 32 bytes, one read of 12 beats, dc_vmem):
//   beat 0   [31:0] TSP instruction word        [63:32] texture control word
//   beat 1   [26:0] C1   [53:27] A1   [63:54] Xr[9:0]
//   beat 2   [26:0] B1   [53:27] C2   [63:54] Yr[9:0]
//   beat 3   [26:0] A2   [53:27] B2   [61:54] sP   [62] Xr[10]   [63] Yr[10]
//   beat 4   [24:0] U0   [49:25] dU1  [61:50] K    [62] texture   [63] offset colour
//   beat 5   [24:0] dU2  [49:25] V0
//   beat 6   [24:0] dV1  [49:25] dV2
//   beat 7   [31:0] base colour of vertex 0 (ARGB8888)   [63:32] offset colour of vertex 0
//   beat 8   [35:0] base d1 (four 9-bit signed differences vertex 1 - vertex 0, B G R A from bit 0)
//            [37:36] instruction [38] ignore texture alpha [39] use alpha [41:40] fog mode [44:42] blend destination
//            [47:45] blend source [48] texture [49] offset colour       (copies of the TSP word's fields)
//            [50] the polygon takes the modifier volumes' shadow
//   beat 9   [35:0] base d2 (vertex 2 - vertex 0)     beat 10  [35:0] offset d1     beat 11  [35:0] offset d2
// Arithmetic (the model in sim/gpu/front_model.h is the specification):
//   X, Y      the pixel (tile * 32 + place); dx = X - Xr, dy = Y - Yr (12 bits signed)
//   S_k       (C_k + A_k dx + B_k dy) mod 2^27, signed: the plane P_k = lambda_k * W_k (the screen-space barycentric of
//             vertex k times its 1/w) is S_k * 2^sP
//   r         1 / mantissa of the pixel's 1/w (the ISP's float: e, f): T0[f>>14] - ((T1[f>>14] * (f & 0x3FFF)) >> 14),
//             T0[i] = round(2^27 / (512 + i)) (Q1.18), T1[i] = T0[i] - T0[i+1]
//   b_k       perspective-correct barycentric in Q0.20: (S_k * r) >> (e - sP - 129), clamped to [0, 2^20]
//             (b_k = P_k / W because W = 2^(e-127) / (r / 2^18))
//   U, V      U0 + ((b1 dU1 + b2 dU2) >> 20), in 1/256 texel of level 0
//   colours   c1 = b1 >> 12, c2 = min(b2 >> 12, 256 - c1); channel = clamp(c0 + ((d1 c1 + d2 c2 + 128) >> 8), 0, 255),
//             each channel one multiplication {d1 + 256, 0, d2 + 256} * {c2, 0, c1}: the middle field is d1'c1 + d2'c2
//   level     mipmapped: clamp((K + 2 L + DADJ[D] + 8) >> 4, 0, log2 size) with L = 16 (127 - e) - f[22:19] (log2 w
//             in 1/16, the mantissa's log taken as linear) and DADJ the TSP word's mipmap D-adjust as log2(D / 4) in 1/16
//   texel     UL = U >> level; bilinear: (UL - 128) >> 8 and its low 8 bits as the fraction; point: UL >> 8, fraction 0
//   mip level byte offsets (level of side 2^k, T(k) = (4^k - 1) / 3 texels before it): 16-bit 6 + 2 T(k), 8-bit
//             3 + T(k), 4-bit 3 + (T(k) + 1) / 2, VQ (index bytes) 0 for 1 x 1, else 1 + T(k - 1)   -- unconfirmed
//   fog       TSP fog mode 1 (vertex): the factor is the offset colour's alpha. Mode 0 (table): s = 1/w * FOG_DENSITY
//             (mantissa Q1.7 * 2^exponent) clamped to [1, 256); the table's entry is {log2 s (3 bits), the next 4 bits
//             of s}, the 8 bits after them go from the entry's high byte to its low byte (the next entry's value):
//             f = hi + (((lo - hi) * frac) >> 8). The product uses the top 13 bits of 1/w's mantissa. Mode 3 (the
//             table's value as the pixel's alpha): not built, no fog
// Pipeline: stage 1 holds the pixel and looks its tag up in an 8-entry parameter cache (a miss holds the input while the
// record is read; the victim is a slot no pixel in stages 2-15 uses); after it the pipeline never stops: stage 15 writes
// the quad into the texel cache's FIFO (in_ready is its credit, SLACK quads of margin), whose output is the pixel.
// Every beat of the record has its own small RAM, read at the stage that needs it.
module tsp_front #(
    parameter int YUV = 3
) (
    input  logic        clk,
    input  logic        rst,
    input  logic        inval,                  // a new render: forget the cached parameters and texels (front end idle)
    // ---- pixels
    input  logic        in_valid,
    output logic        in_ready,
    input  logic [23:0] in_tag,
    input  logic [30:0] in_z,                   // 1/w as the ISP stores it (float without the sign)
    input  logic [9:0]  in_pix,                 // {row, column} in the tile
    input  logic [5:0]  in_tx,
    input  logic [4:0]  in_ty,
    input  logic        in_buf,
    input  logic        in_bg,                  // no polygon: the background plane
    input  logic        in_shd,                 // the pixel is inside a modifier volume
    // ---- registers
    input  logic [31:0] bg_col,                 // the background plane: base colour,
    input  logic [6:0]  bg_bl,                  // use alpha, source factor, destination factor
    input  logic [4:0]  stride,                 // TEXT_CONTROL
    input  logic [7:0]  fog_m,                  // FOG_DENSITY normalised: the mantissa with bit 7 set (0: no density)
    input  logic signed [8:0] fog_e,            // and the exponent that goes with it
    input  logic        fog_we,                 // FOG_TABLE
    input  logic [6:0]  fog_wa,
    input  logic [15:0] fog_wd,
    input  logic [1:0]  pal_fmt,                // PAL_RAM_CTRL
    input  logic        pal_we,
    input  logic        pal_re,
    input  logic [9:0]  pal_a,
    input  logic [31:0] pal_wd,
    output logic [31:0] pal_q,
    // ---- video memory, read
    output logic        vm_req,
    output logic [22:3] vm_addr,
    output logic        vm_burst,
    output logic        vm_v32,                 // the request is in the 32-bit view (a parameter record), else a texture
    output logic        vm_long,                // TC_BLK: a texture block (16 beats, dc_vmem's long read of the 64-bit view)
    input  logic        vm_ready,
    input  logic        vm_valid,
    input  logic [63:0] vm_data,
    input  logic        vm_last,
    // ---- to tsp_shade
    output logic        out_valid,
    output logic        out_buf,
    output logic [9:0]  out_pix,
    output logic [31:0] out_t [4],
    output logic [7:0]  out_fu, out_fv,
    output logic [31:0] out_base, out_off,
    output logic [7:0]  out_fogf,
    output logic        out_tex,
    output logic [1:0]  out_inst,
    output logic        out_ita, out_ua, out_offs, out_fog,
    output logic        out_fogv,               // the fog is vertex fog (FOG_COL_VERT), else the table's (FOG_COL_RAM)
    output logic [2:0]  out_sf, out_df,
    output logic        out_shd,                // in a volume, and the polygon takes the shadow
    output logic        idle
);
`ifdef TP32
    localparam int NS = 32;                     // (TP32: 1047 misses in SF3's picture)
`elsif TP16
    localparam int NS = 16;                     // parameter-cache slots (TP16, the 240p build: SF3's 725 records a picture over 4166 triangle-tile pairs miss
                                                // 2391 times with 8, 1250 with 16; the beats' RAMs are MLABs, 32 deep anyway)
`else
    localparam int NS = 8;                      // parameter-cache slots
`endif
    localparam int SW = $clog2(NS);
    localparam int PW = 114;                    // payload through the texel cache

    // =================================================================================================
    // Parameter cache: tags in registers, the beats in RAMs
    // =================================================================================================
    logic [17:0] stag [NS];                     // the record's address (tag bits 17:0: what is read; the bits above do not change the record)
    logic [NS-1:0] sv;
    logic        bw_we;
    logic [3:0]  bw_beat;
    logic [SW-1:0] bw_slot;
    logic [63:0] bw_d;
    logic [SW-1:0] ra_123, ra_456, ra_0, ra_8b, ra_7;
    logic [63:0] bq [12];
    genvar g;
    generate for (g = 0; g < 12; g++) begin : beat
        localparam int BWID = (g == 5 || g == 6) ? 50 : (g >= 9) ? 36 : (g == 8) ? 51 : 64;
        logic [SW-1:0] ra;
        logic [BWID-1:0] q;
        assign ra = (g >= 1 && g <= 3) ? ra_123 : (g >= 4 && g <= 6) ? ra_456 : (g == 0) ? ra_0 : (g == 7) ? ra_7 : ra_8b;
        gpu_sdpram_m #(.W(BWID), .D(NS)) u_b (.clk, .we(bw_we && bw_beat == 4'(g)), .wa(bw_slot), .wd(bw_d[BWID-1:0]),
                                             .ra, .q);
        assign bq[g] = 64'(q);
    end endgenerate

    // the reciprocal's table (Q1.18 and its slope per segment)
    (* ramstyle = "M10K" *) logic [28:0] rtab [512];
    initial begin
        for (int i = 0; i < 512; i++) begin
            longint t0, t1;
            t0 = ((64'd1 << 28) / (512 + i) + 1) >> 1;
            t1 = ((64'd1 << 28) / (513 + i) + 1) >> 1;
            rtab[i] = {10'(t0 - t1), 19'(t0)};
        end
    end
    logic [28:0] rq;

    // =================================================================================================
    // Stage 1: the pixel; the parameter look-up
    // =================================================================================================
    logic        v1, bg1, buf1, shd1;
    logic [23:0] tag1;
    logic [30:0] z1;
    logic [9:0]  pix1;
    logic [5:0]  tx1;
    logic [4:0]  ty1;
    // The look-up is made on the way in (the tag offered against the slots) and kept: hit1 and slot1 are registers.
    // While a pixel waits here on a miss nothing else is loaded, so the only changes are the fill's end (its slot now
    // holds this tag) and a sweep.
    logic [SW-1:0] slot1;
    logic        hit1, credit;
    logic [SW-1:0] rr, victim;
    logic        fill_end;
    logic        hit_in; logic [SW-1:0] slot_in;
    always_comb begin
        hit_in = 1'b0; slot_in = '0;
        for (int i = 0; i < NS; i++) if (sv[i] && stag[i] == in_tag[17:0]) begin hit_in = 1'b1; slot_in = SW'(i); end
    end
    wire adv1 = v1 && (bg1 || hit1);
    assign in_ready = (!v1 || adv1) && credit;
    always_ff @(posedge clk) begin
        if (rst) v1 <= 1'b0;
        else if (in_valid && in_ready) v1 <= 1'b1;
        else if (adv1) v1 <= 1'b0;
`ifdef TP_LOG
        if (in_valid && in_ready && !in_bg && in_tag != tag1) $display("TPL %06x %0d", in_tag, hit_in);
`endif
        if (in_valid && in_ready) begin
            tag1 <= in_tag; z1 <= in_z; pix1 <= in_pix; tx1 <= in_tx; ty1 <= in_ty; buf1 <= in_buf; bg1 <= in_bg; shd1 <= in_shd;
            hit1 <= hit_in; slot1 <= slot_in;
        end
        if (inval) hit1 <= 1'b0;
        if (fill_end) begin hit1 <= 1'b1; slot1 <= victim; end
    end
    assign ra_123 = slot1;
    always_ff @(posedge clk) rq <= rtab[z1[22:14]];

    // per-stage valid, slot and background flag (stages 2..14)
    logic [15:2] vs, bgs;
    logic [SW-1:0] sl [15:2];
    always_ff @(posedge clk) begin
        if (rst) vs <= '0;
        else vs <= {vs[14:2], adv1};
        bgs <= {bgs[14:2], bg1};
        sl[2] <= slot1;
        for (int s = 3; s <= 15; s++) sl[s] <= sl[s-1];
    end
    // the pixel's place and buffer, stage 1 -> 15 (block-RAM delay line)
    logic [12:0] pinfo15;
    gpu_delay #(.W(13), .N(14)) u_dpix (.clk, .d({shd1, bg1, buf1, pix1}), .q(pinfo15));

    // =================================================================================================
    // Stages 2-6: planes, reciprocal, barycentrics
    // =================================================================================================
    logic [10:0] X2, Y2;
    logic [7:0]  e2;
    logic [22:0] f2;
    always_ff @(posedge clk) begin X2 <= {tx1, pix1[4:0]}; Y2 <= {ty1, pix1[9:5]}; e2 <= z1[30:23]; f2 <= z1[22:0]; end
    // stage 2: the record's planes arrive
    logic signed [26:0] mA1, mB1, mA2, mB2, C1_3, C2_3, C1_4, C2_4;
    logic signed [11:0] mdx, mdy;
    logic [9:0]  mt1;
    logic [13:0] md;
    logic [18:0] T0_3, T0_4;
    logic signed [9:0] sh3, sh4, sh5, sh6;
    always_ff @(posedge clk) begin
        logic [10:0] xr, yr; logic signed [7:0] sp;
        xr = {bq[3][62], bq[1][63:54]}; yr = {bq[3][63], bq[2][63:54]}; sp = bq[3][61:54];
        mA1 <= bq[1][53:27]; mB1 <= bq[2][26:0]; mA2 <= bq[3][26:0]; mB2 <= bq[3][53:27];
        C1_3 <= bq[1][26:0]; C2_3 <= bq[2][53:27];
        mdx <= $signed({1'b0, X2}) - $signed({1'b0, xr});
        mdy <= $signed({1'b0, Y2}) - $signed({1'b0, yr});
        mt1 <= rq[28:19]; md <= f2[13:0]; T0_3 <= rq[18:0];
        sh3 <= $signed({2'b0, e2}) - 10'(sp) - 10'sd129;
    end
    // stage 3: products
    logic signed [38:0] pA1, pB1, pA2, pB2;
    logic [23:0] pr;
    always_ff @(posedge clk) begin
        pA1 <= mA1 * mdx; pB1 <= mB1 * mdy; pA2 <= mA2 * mdx; pB2 <= mB2 * mdy;
        pr <= mt1 * md;
        C1_4 <= C1_3; C2_4 <= C2_3; T0_4 <= T0_3; sh4 <= sh3;
    end
    // stage 4: the planes' values modulo 2^27, the reciprocal
    logic signed [26:0] S1, S2;
    logic [18:0] r5;
    always_ff @(posedge clk) begin
        S1 <= 27'(C1_4 + 27'(pA1) + 27'(pB1));
        S2 <= 27'(C2_4 + 27'(pA2) + 27'(pB2));
        r5 <= T0_4 - 19'(pr >> 14);
        sh5 <= sh4;
    end
    // stage 5: S * r
    logic signed [46:0] Q1, Q2;
    always_ff @(posedge clk) begin
        Q1 <= S1 * $signed({1'b0, r5}); Q2 <= S2 * $signed({1'b0, r5}); sh6 <= sh5;
    end
    // stage 6: b = Q >> sh, clamped to [0, 2^20], in two steps: by sh & ~7 (the bits above the result's 28 kept as one
    // flag: they make it saturate), then by sh & 7
    logic [27:0] qa1, qa2;
    logic        big1, big2, zero1, zero2, satl;
    logic [2:0]  shf;
    always_ff @(posedge clk) begin
        logic [46:0] t1, t2;
        t1 = 47'(Q1) >> {sh6[5:3], 3'b0}; t2 = 47'(Q2) >> {sh6[5:3], 3'b0};
        qa1 <= t1[27:0]; qa2 <= t2[27:0]; big1 <= |t1[46:28]; big2 <= |t2[46:28];
        zero1 <= Q1 <= 0 || sh6 > 10'sd46; zero2 <= Q2 <= 0 || sh6 > 10'sd46;
        satl <= sh6 < 0; shf <= sh6[2:0];
    end
    assign ra_456 = sl[6];
    function automatic logic [20:0] bfin(input logic [27:0] q, input logic big, input logic zero, input logic sat,
                                         input logic [2:0] s);
        logic [27:0] t;
        if (zero) return 21'd0;
        if (sat || big) return 21'h100000;
        t = q >> s;
        return (t > 28'h100000) ? 21'h100000 : 21'(t);
    endfunction
    // stage 7: the barycentrics; the U, V differences arrive
    logic [20:0] b1_7, b2_7;
    logic signed [24:0] dU1_7, dU2_7, dV1_7, dV2_7, U0_7, V0_7, U0_8, V0_8;
    always_ff @(posedge clk) begin
        b1_7 <= bfin(qa1, big1, zero1, satl, shf); b2_7 <= bfin(qa2, big2, zero2, satl, shf);
        U0_7 <= bq[4][24:0]; dU1_7 <= bq[4][49:25];
        dU2_7 <= bq[5][24:0]; V0_7 <= bq[5][49:25]; dV1_7 <= bq[6][24:0]; dV2_7 <= bq[6][49:25];
    end

    // =================================================================================================
    // Stages 7-8: U, V; colour weights; the mip level
    // =================================================================================================
    logic signed [46:0] pu1, pu2, pv1, pv2;
    logic [8:0]  c1_8, c2_8;
    always_ff @(posedge clk) begin
        logic [8:0] a, b;
        pu1 <= $signed({1'b0, b1_7}) * dU1_7; pu2 <= $signed({1'b0, b2_7}) * dU2_7;
        pv1 <= $signed({1'b0, b1_7}) * dV1_7; pv2 <= $signed({1'b0, b2_7}) * dV2_7;
        a = 9'(b1_7 >> 12); b = 9'(b2_7 >> 12);
        c1_8 <= a; c2_8 <= (b > 9'd256 - a) ? 9'd256 - a : b;
        U0_8 <= U0_7; V0_8 <= V0_7;
    end
    assign ra_0 = sl[8];
    // log2 w in 1/16 from the pixel's float, carried from stage 2
    logic [7:0]  e6;
    logic [3:0]  fh6;
    gpu_delay #(.W(12), .N(5)) u_dlw (.clk, .d({e2, f2[22:19]}), .q({e6, fh6}));
    function automatic logic signed [6:0] dadj(input logic [3:0] d);
        case (d)
            4'd1: return -7'sd32;  4'd2: return -7'sd16; 4'd3: return -7'sd7;  4'd5: return 7'sd5;
            4'd6: return 7'sd9;    4'd7: return 7'sd13;  4'd8: return 7'sd16;  4'd9: return 7'sd19;
            4'd10: return 7'sd21;  4'd11: return 7'sd23; 4'd12: return 7'sd25; 4'd13: return 7'sd27;
            4'd14: return 7'sd29;  4'd15: return 7'sd31; default: return 7'sd0;
        endcase
    endfunction
    // stage 7: the level, a stage ahead of U and V. What it needs of the record's word 0 (mipmapped, filtered, the
    // level's adjust with the sum's constants, the U size) is in a second small buffer, read two stages before the
    // word itself and registered. With the level known, the filter's half texel (128 << level, before the level's
    // shift) goes into the sum that makes U and V, and stage 9 is left with the shift alone.
    // lod = K + 2 * (16 * (127 - e) - fh) + adjust + 8 = K + (adjust + 4072) - {e, fh, 0}
    // The sum is registered (lod7) and the clamp and the half texel's decode have the next clock: same latency, the
    // buffer and the logarithm are just read a clock sooner.
    logic [18:0] lq, lq6;
    logic signed [15:0] lod7;
    logic [5:0]  lf7;                                         // mipmapped, filtered, the U size
    // the sum's K is in the record's word 4, which arrives a stage too late for this: a copy in its own small buffer
    logic [11:0] kq; logic signed [11:0] K6;
    gpu_sdpram_m #(.W(12), .D(NS)) u_bk (.clk, .we(bw_we && bw_beat == 4'd4), .wa(bw_slot), .wd(bw_d[61:50]),
        .ra(sl[5]), .q(kq));
    gpu_sdpram_m #(.W(19), .D(NS)) u_bl (.clk, .we(bw_we && bw_beat == 4'd0), .wa(bw_slot),
        .wd({bw_d[63], bw_d[14:13] != 2'd0, 13'(13'sd4072 + 13'(dadj(bw_d[11:8]))), {1'b0, bw_d[5:3]} + 4'd3}),
        .ra(sl[5]), .q(lq));
    logic [3:0]  lvl8, lvl9;
    logic [10:0] half8;                                       // the half texel's bit, at 7 + level
    always_ff @(posedge clk) begin
        logic signed [15:0] lod; logic [3:0] usz, lvl;
        lq6 <= lq; K6 <= kq;
        lod7 <= 16'(K6) + $signed({3'd0, lq6[16:4]}) - $signed({3'd0, e6, fh6, 1'b0});
        lf7 <= {lq6[18:17], lq6[3:0]};
        lod = lod7;
        usz = lf7[3:0];
        if (!lf7[5] || lod < 0) lvl = 4'd0;                  // texture control bit 31: mipmapped
        else if ((lod >>> 4) > 16'(usz)) lvl = usz;
        else lvl = 4'(lod >>> 4);
        lvl8 <= lvl;
        half8 <= lf7[4] ? 11'(11'd1 << lvl) : 11'd0;
    end
    // stage 8: U, V less the half texel (modulo 2^26); the texture words arrive.
    // The model takes the half texel off without wrapping. The 26 bits wrap only when U is within the half texel of
    // the most negative value: then the difference has bit 25 clear and ones from there down to the half texel's bit
    // (um9 covers the bits below it), and the texel coordinate is known from the level alone (uc9).
    logic signed [25:0] U9, V9;
    logic [31:0] tsp9, tex9;
    logic [9:0]  um9;
    logic [15:0] uc9;
    always_ff @(posedge clk) begin
        logic signed [47:0] su, sv_; logic signed [26:0] tu, tv;
        tu = 27'(U0_8) - 27'({half8, 7'd0}); tv = 27'(V0_8) - 27'({half8, 7'd0});
        su = 48'(pu1) + 48'(pu2) + (48'(tu) <<< 20); sv_ = 48'(pv1) + 48'(pv2) + (48'(tv) <<< 20);
        U9 <= 26'(su >>> 20); V9 <= 26'(sv_ >>> 20);
        lvl9 <= lvl8;
        for (int j = 0; j < 10; j++) um9[j] <= lvl8 > 4'(j);
        uc9 <= (lvl8 <= 4'd2) ? 16'h8000 : ~(16'd1 << (5'd17 - 5'(lvl8)));
        tsp9 <= bq[0][31:0]; tex9 <= bq[0][63:32];
    end

    // =================================================================================================
    // Stage 9: texel coordinates, sizes, mip offset -> tsp_texel (stages 10-13)
    // =================================================================================================
    function automatic logic [15:0] sat16(input logic signed [25:0] x);
        return (x > 26'sd32767) ? 16'h7FFF : (x < -26'sd32768) ? 16'h8000 : 16'(x);
    endfunction
    function automatic logic wrapped(input logic signed [25:0] x, input logic [9:0] m);
        return !x[25] && (&x[24:17]) && (&(x[16:7] | m));
    endfunction
    function automatic logic [22:0] tri4(input logic [3:0] k);      // (4^k - 1) / 3
        return 23'(22'h155555 & ((22'd1 << (2 * k)) - 1'b1));
    endfunction
    logic [15:0] ti_u, ti_v;
    logic [7:0]  ti_fu, ti_fv;
    logic [3:0]  ti_usz, ti_vsz;
    logic [22:0] ti_mip;
    logic        ti_twid, ti_strd, ti_vq;
    logic [2:0]  ti_fmt;
    always_comb begin
        logic signed [25:0] uq, vq; logic [3:0] usz, vsz, k; logic [22:0] t;
        logic bil;
        uq = U9 >>> lvl9; vq = V9 >>> lvl9;
        bil = tsp9[14:13] != 2'd0;
        ti_u = (bil && wrapped(U9, um9)) ? uc9 : sat16(uq >>> 8);
        ti_v = (bil && wrapped(V9, um9)) ? uc9 : sat16(vq >>> 8);
        ti_fu = bil ? uq[7:0] : 8'd0; ti_fv = bil ? vq[7:0] : 8'd0;
        usz = {1'b0, tsp9[5:3]} + 4'd3; vsz = {1'b0, tsp9[2:0]} + 4'd3;
        if (tex9[31]) vsz = usz;                            // mipmapped textures are square
        ti_usz = usz - lvl9; ti_vsz = vsz - lvl9;
        ti_fmt = tex9[29:27]; ti_vq = tex9[30];
        ti_twid = ti_vq || ti_fmt >= 3'd5 || !tex9[26];
        ti_strd = !ti_twid && tex9[25];
        k = usz - lvl9; t = tri4(k);
        if (!tex9[31]) ti_mip = '0;
        else if (ti_vq) ti_mip = (k == 0) ? 23'd0 : 23'd1 + tri4(k - 1'b1);
        else if (ti_fmt == 3'd5) ti_mip = 23'd3 + ((t + 1'b1) >> 1);
        else if (ti_fmt == 3'd6) ti_mip = 23'd3 + t;
        else ti_mip = 23'd6 + {t[21:0], 1'b0};
    end
    logic        tx_v;
    logic [22:0] tx_a [4];
    logic        tx_n [4];
    logic [1:0]  tx_s [4];
    tsp_texel u_texel (.clk, .in_valid(vs[10]), .in_u(ti_u), .in_v(ti_v), .in_usz(ti_usz), .in_vsz(ti_vsz),
        .in_uclamp(tsp9[16]), .in_vclamp(tsp9[15]), .in_uflip(tsp9[18]), .in_vflip(tsp9[17]), .in_fmt(ti_fmt),
        .in_twid(ti_twid), .in_strd(ti_strd), .in_stride(stride), .in_vq(ti_vq), .in_base(tex9[20:0]), .in_mip(ti_mip),
        .out_valid(tx_v), .out_addr(tx_a), .out_nib(tx_n), .out_sub(tx_s));
    // the quad's texture fields and fractions, stage 10 -> 15
    logic [7:0]  fu15, fv15;
    logic [2:0]  fmt15;
    logic        vq15;
    logic [19:0] cb15;
    logic [5:0]  ps15;
    gpu_delay #(.W(16), .N(5)) u_dfr (.clk, .d({ti_fu, ti_fv}), .q({fu15, fv15}));
    gpu_delay #(.W(30), .N(5)) u_dtex (.clk, .d({ti_fmt, ti_vq, tex9[19:0], tex9[26:21]}),
                                       .q({fmt15, vq15, cb15, ps15}));

    // =================================================================================================
    // Stages 12-15: colours (one multiplication a channel), flags; into the texel cache at stage 15
    //   12  the weights (from stage 9) and the record's differences      13  the multiplier's operands; c1 + c2
    //   14  the products; K = c0 - (c1 + c2)                              15  the colours, clamped (registers: nothing
    //   between them and the texel cache's payload RAM)
    // channel = c0 + ((mid - 256 (c1 + c2) + 128) >> 8) with mid = d1' c1 + d2' c2 the product's middle field
    //         = K + mid[17:8] + mid[7]: one addition behind the multiplier
    // =================================================================================================
    assign ra_8b = sl[11];
    assign ra_7  = sl[12];
    logic [8:0]  c1_12, c2_12;                 // the weights where the differences leave the cache
    gpu_delay #(.W(18), .N(3)) u_dcw (.clk, .d({c1_8, c2_8}), .q({c1_12, c2_12}));
    logic [26:0] ca [8], cb_;
    logic [8:0]  csum13;
    logic [14:0] fl13, fl14, fl15;
    always_ff @(posedge clk) begin
        for (int j = 0; j < 4; j++) begin
            ca[j]   <= {9'({bq[9][9*j +: 9]} + 9'd256), 9'd0, 9'({bq[8][9*j +: 9]} + 9'd256)};
            ca[4+j] <= {9'({bq[11][9*j +: 9]} + 9'd256), 9'd0, 9'({bq[10][9*j +: 9]} + 9'd256)};
        end
        cb_ <= {c1_12, 9'd0, c2_12};
        csum13 <= c1_12 + c2_12;
        fl13 <= bq[8][50:36];
    end
    logic [53:0] cp [8];
    logic signed [10:0] ck [8];
    always_ff @(posedge clk) begin
        for (int j = 0; j < 8; j++) begin
            cp[j] <= ca[j] * cb_;
            ck[j] <= $signed({3'd0, bq[7][8*j +: 8]}) - $signed({2'b0, csum13});
        end
        fl14 <= fl13; fl15 <= fl14;
    end
    logic [31:0] base15, off15, offr15;         // offr15: the offset colour before the background's override (the fog factor)
    always_ff @(posedge clk) begin
        for (int j = 0; j < 8; j++) begin
            logic signed [11:0] c; logic [7:0] cc;
            c = 12'(ck[j]) + $signed({2'b0, cp[j][35:26]}) + $signed({11'd0, cp[j][25]});
            cc = c < 0 ? 8'd0 : c > 255 ? 8'hFF : 8'(c);
            if (j < 4) base15[8*j +: 8] <= bgs[14] ? bg_col[8*j +: 8] : cc;
            else begin off15[8*(j-4) +: 8] <= bgs[14] ? 8'd0 : cc; offr15[8*(j-4) +: 8] <= cc; end
        end
    end
    // table fog, stages 3-8, then carried to stage 15
    logic [20:0] fg_p3;                           // 1/w's mantissa * the density's: Q2.19 in [1, 4)
    logic signed [10:0] fg_x3, fg_x3b;            // the exponents' sum, and the sum plus one (the one the product's carry adds, ready before it)
    logic [6:0]  fg_i4;
    logic [7:0]  fg_f4, fg_f5, fg_f6, fg_h6, fg_h7, fg_t8, fg_t15;
    logic [15:0] fg_q;
    logic signed [8:0]  fg_d6;
    logic signed [17:0] fg_m7;
    gpu_sdpram #(.W(16), .D(128)) u_fog (.clk, .we(fog_we), .wa(fog_wa), .wd(fog_wd), .ra(fg_i4), .q(fg_q));
    always_ff @(posedge clk) begin
        logic signed [10:0] x; logic [11:0] mant;
        fg_p3 <= {1'b1, f2[22:11]} * fog_m;
        fg_x3 <= $signed({3'b0, e2}) - 11'sd127 + 11'(fog_e);
        fg_x3b <= $signed({3'b0, e2}) - 11'sd126 + 11'(fog_e);
        x = fg_p3[20] ? fg_x3b : fg_x3; mant = fg_p3[20] ? fg_p3[19:8] : fg_p3[18:7];
        if (fog_m == 8'd0 || x < 0) {fg_i4, fg_f4} <= '0;
        else if (x > 7) {fg_i4, fg_f4} <= '1;
        else {fg_i4, fg_f4} <= {x[2:0], mant};
        fg_f5 <= fg_f4;
        fg_f6 <= fg_f5; fg_h6 <= fg_q[15:8]; fg_d6 <= $signed({1'b0, fg_q[7:0]}) - $signed({1'b0, fg_q[15:8]});
        fg_m7 <= fg_d6 * $signed({1'b0, fg_f6}); fg_h7 <= fg_h6;
        fg_t8 <= fg_h7 + fg_m7[15:8];
    end
    gpu_delay #(.W(8), .N(7)) u_dfog (.clk, .d(fg_t8), .q(fg_t15));
    // the payload: {pix, buf, fu, fv, base, off, fogf, tex, inst, ita, ua, offs, fog, fogv, sf, df, shd}
    logic [PW-1:0] pay;
    logic        bg15;
    always_comb begin
        logic tex, offs, fog;
        bg15 = pinfo15[11];
        tex = fl15[12] && !bg15; offs = fl15[13] && !bg15; fog = !fl15[5] && !bg15;
        pay = {pinfo15[9:0], pinfo15[10], fu15, fv15, base15, off15, fl15[4] ? offr15[31:24] : fg_t15,
               tex, fl15[1:0], fl15[2], bg15 ? bg_bl[6] : fl15[3], offs, fog, fl15[4],
               bg15 ? bg_bl[5:3] : fl15[11:9], bg15 ? bg_bl[2:0] : fl15[8:6], pinfo15[12] && fl15[14] && !bg15};
    end
    logic [PW-1:0] opay;
    logic        tc_ready;
    logic        tvm_req, tvm_burst, tvm_ready, tvm_valid, tvm_long;
    logic [22:3] tvm_addr;
    logic        tc_idle;
`ifdef TC_VQM
    // (the texel cache as a mapped netlist synthesized on its own with the balanced technique (tools/blk_vqm.sh tcache): its K2 squash loop, the tags ->
    //  hit -> the issue pointer, kept fast while the rest of the design is synthesized for area; packed ports)
    logic [127:0] out_t_p;
    tsp_tcache_v u_tc (
        .clk(clk), .rst(rst), .inval(inval), .in_valid(vs[15]), .in_ready(tc_ready), .in_addr_p({tx_a[3], tx_a[2], tx_a[1], tx_a[0]}),
        .in_nib_p({tx_n[3], tx_n[2], tx_n[1], tx_n[0]}), .in_sub_p({tx_s[3], tx_s[2], tx_s[1], tx_s[0]}), .in_fmt(fmt15),
        .in_vq(vq15), .in_cbase(cb15), .in_palsel(ps15), .in_none(bg15 || !fl15[12]), .in_pay(pay), .pal_fmt(pal_fmt),
        .pal_we(pal_we), .pal_re(pal_re), .pal_a(pal_a), .pal_wd(pal_wd), .pal_q(pal_q),
        .vm_req(tvm_req), .vm_addr(tvm_addr), .vm_burst(tvm_burst), .vm_ready(tvm_ready), .vm_valid(tvm_valid),
        .vm_data(vm_data), .vm_last(vm_last), .out_valid(out_valid), .out_argb_p(out_t_p), .out_pay(opay), .idle(tc_idle));
    assign out_t[0] = out_t_p[31:0]; assign out_t[1] = out_t_p[63:32]; assign out_t[2] = out_t_p[95:64]; assign out_t[3] = out_t_p[127:96];
    assign tvm_long = 1'b0;
`else
    tsp_tcache #(.PW(PW), .YUV(YUV), .SLACK(20)) u_tc (
        .clk, .rst, .inval, .in_valid(vs[15]), .in_ready(tc_ready), .in_addr(tx_a), .in_nib(tx_n), .in_sub(tx_s), .in_fmt(fmt15),
        .in_vq(vq15), .in_cbase(cb15), .in_palsel(ps15), .in_none(bg15 || !fl15[12]), .in_pay(pay), .pal_fmt,
        .pal_we, .pal_re, .pal_a, .pal_wd, .pal_q,
        .vm_req(tvm_req), .vm_addr(tvm_addr), .vm_burst(tvm_burst), .vm_long(tvm_long), .vm_ready(tvm_ready), .vm_valid(tvm_valid),
        .vm_data, .vm_last, .out_valid, .out_argb(out_t), .out_pay(opay), .idle(tc_idle));
`endif
    assign credit = tc_ready;
    assign {out_pix, out_buf, out_fu, out_fv, out_base, out_off, out_fogf, out_tex, out_inst, out_ita, out_ua, out_offs,
            out_fog, out_fogv, out_sf, out_df, out_shd} = opay;

    // =================================================================================================
    // Parameter fetch, and the video-memory read channel shared with the texel cache
    // =================================================================================================
    typedef enum logic [1:0] {P_IDLE, P_REQ, P_DATA} pst_t;
    pst_t        ps;
    logic [1:0]  pb;                            // burst of the record
    logic [1:0]  pcnt;
    // the slot rr (the one the round-robin pointer is at) is used by a pixel in stages 2-15
    logic        inuse_rr;
    always_comb begin
        inuse_rr = 1'b0;
        for (int s = 2; s <= 15; s++) if (vs[s] && !bgs[s] && sl[s] == rr) inuse_rr = 1'b1;
    end
    // channel owner: 0 none, 1 parameters, 2 texel cache
    logic [1:0]  own;
    wire         p_req = ps == P_REQ;
    // the record's beats taken a clock after they come (pv_q: a beat of this block's read): the memory's answer -> the slots' valid bits and the
    // beats' RAM crossed the chip in one clock, a worst path of the area-technique fits; a record read takes one clock more
    logic        pv_q, pl_q;
    logic [63:0] pd_q;
    always_ff @(posedge clk) begin pv_q <= vm_valid && own == 2'd1 && !rst; pl_q <= vm_last; pd_q <= vm_data; end
    assign       fill_end = !rst && ps == P_DATA && pv_q && pl_q && pb == 2'd2;
    wire         grant_p = own == 2'd0 && p_req;
    wire         grant_t = own == 2'd0 && !p_req && tvm_req;
    assign vm_req   = grant_p || grant_t;
    // the record's 12 beats in one request: address bit 3 set, and gpu_top makes it a long read (dc_vmem)
    assign vm_addr  = grant_p ? {tag1[17:0], 2'b01} : tvm_addr;
    assign vm_burst = grant_p ? 1'b1 : tvm_burst;
    assign vm_v32   = grant_p;
    assign vm_long  = grant_t && tvm_long;
    assign tvm_ready = grant_t && vm_ready;
    assign tvm_valid = own == 2'd2 && vm_valid;
    always_ff @(posedge clk) begin
        bw_we <= 1'b0;
        if (rst) begin own <= '0; ps <= P_IDLE; sv <= '0; rr <= '0; end
        else begin
            if (vm_req && vm_ready) own <= grant_p ? 2'd1 : 2'd2;
            else if (vm_valid && vm_last) own <= 2'd0;
            if (inval) sv <= '0;
            case (ps)
                P_IDLE: if (v1 && !bg1 && !hit1) begin
                    rr <= rr + 1'b1;
                    if (!inuse_rr) begin victim <= rr; sv[rr] <= 1'b0; pb <= '0; ps <= P_REQ; end
                end
                P_REQ: if (vm_ready && own == 2'd0) begin pcnt <= '0; ps <= P_DATA; end
                P_DATA: if (pv_q) begin
                    bw_we <= 1'b1; bw_beat <= {pb, pcnt}; bw_slot <= victim; bw_d <= pd_q;
                    {pb, pcnt} <= {pb, pcnt} + 4'd1;
                    if (pl_q) begin ps <= P_IDLE; stag[victim] <= tag1[17:0]; sv[victim] <= 1'b1; end
                end
                default: ps <= P_IDLE;
            endcase
        end
    end
`ifndef SYNTHESIS
    // the use of every slot, as the version before made it: the simulation checks the round-robin slot's against it
    logic [NS-1:0] inuse_o;
    always_comb begin
        inuse_o = '0;
        for (int s = 2; s <= 15; s++) if (vs[s] && !bgs[s]) inuse_o[sl[s]] = 1'b1;
    end
    always_ff @(posedge clk) if (!rst && inuse_o[rr] != inuse_rr) $error("tsp_front: slot use differs from the vector form");
`endif
    assign idle = !v1 && vs == '0 && tc_idle && ps == P_IDLE;
`ifdef TRACE
    always_ff @(posedge clk) begin
        if (adv1) $display("FE1 tag %0d slot %0d bg %0d buf %0d pix %0d sv %b", tag1, slot1, bg1, buf1, pix1, sv);
        if (fill_end) $display("FEFILL slot %0d tag %0d", victim, tag1);
        if (inval) $display("FEINVAL");
    end
`endif
endmodule
