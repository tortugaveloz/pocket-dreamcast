// isp_tile: the ISP of the PowerVR2 for one 32 x 32 tile -- per-tile triangle setup, a rasteriser of L pixels a clock,
// the depth test and the tag buffers handed to the TSP. docs/gpu.md, section 5.
//
// Input: a stream of commands (in order, valid/ready):
//   TILE  tile coordinates and the background depth: starts a tile (the depth buffer reads as the background from now on)
//   PASS  starts a pass: opaque (depth test, depth and tag written) or translucent (one autosort layer, AUTOSORT = 1)
//   TRI   one triangle in the TA's private format (below)
//   END   ends the pass: once the pipeline is empty, done_* pulses and the pass's tag set belongs to the TSP until
//         tsp_release
// Triangle record (written by the TA, docs/gpu.md 4.3): vertices x,y in 1/16 pixel (signed 20 bits), ordered so that the
// edge functions are >= 0 inside; bias[e] = 1 excludes the pixels exactly on edge e (top-left rule decided by the TA);
// depth (1/w) as a block-fixed plane: ze = the exponent field of the largest vertex depth, z0 = vertex 0's depth as a
// 24.8 fixed-point number in units of 2^(ze-127-23), dzx / dzy its change per pixel in units of 2^-8 of those
// (34 bits signed: up to twice the largest depth a pixel; a steeper triangle is under a pixel wide in that direction).
//
// The depth buffer holds IEEE-754 single-precision 1/w without the sign (31 bits), compared as integers.
// Clearing is free: every entry carries a stamp (the tile's number in the depth buffer, the pass's number in the tag and
// candidate buffers); an entry with another stamp reads as cleared. When a stamp counter wraps (every 511 tiles or
// passes) the buffer concerned is swept once (1024 / L cycles).
module isp_tile #(
    parameter int L        = 4,                 // pixels a clock: 2, 4 or 8
    parameter bit AUTOSORT = 1'b1,              // translucent autosort passes (candidate buffers)
    parameter int AW       = $clog2(1024 / L)   // address bits of a lane's bank
) (
    input  logic        clk,
    input  logic        rst,
    // ---- commands
    input  logic        in_valid,
    output logic        in_ready,
    input  logic [1:0]  in_op,                  // 0 TILE, 1 PASS, 2 TRI, 3 END
    input  logic [5:0]  in_tx,                  // TILE: tile column (0-39), row (0-31), background depth
    input  logic [4:0]  in_ty,
    input  logic [30:0] in_bgz,
    input  logic        in_trans,               // PASS: translucent layer pass
    input  logic        in_first,               //       first translucent pass of the tile
    input  logic [19:0] in_x0, in_y0, in_x1, in_y1, in_x2, in_y2,   // TRI (signed)
    input  logic [2:0]  in_bias,
    input  logic [7:0]  in_ze,
    input  logic [31:0] in_z0,
    input  logic [33:0] in_dzx, in_dzy,         // signed
    input  logic [23:0] in_tag,
    input  logic [2:0]  in_cmp,
    input  logic        in_zwd,
    // ---- end of a pass
    output logic        done_valid,
    output logic        done_set,
    output logic        done_trans,
    output logic        done_more,              // translucent: at least one more layer exists in this tile
    // ---- the TSP's reads of a finished pass (one cycle latency)
    input  logic        tsp_set,
    input  logic [AW-1:0] tsp_addr,             // {row, segment}: L pixels
    output logic [L*24-1:0] tsp_tag,
    output logic [L-1:0] tsp_hit,               // the pixel has a tag from this pass (else: background / no layer)
    input  logic        tsp_release,
    input  logic        tsp_release_set,
    output logic        idle
);
    localparam int LG = $clog2(L);
    localparam int D  = 1024 / L;
    localparam int SW = 5 - LG;                 // segment index bits
    localparam int EW = 42;                     // edge and depth arithmetic in the lanes

    localparam logic [1:0] OP_TILE = 2'd0, OP_PASS = 2'd1, OP_TRI = 2'd2, OP_END = 2'd3;

    // =====================================================================================================
    // Control
    // =====================================================================================================
    logic [5:0]  tx;
    logic [4:0]  ty;
    logic [30:0] bgz;
    logic [8:0]  tc;                            // tile stamp, 1..511 (0: never valid)
    logic [8:0]  ps [2];                        // pass stamp of each tag / candidate set
    logic        s;                             // the set of the current pass
    logic        kind;                          // 1: translucent pass
    logic        first;
    logic        more;
    logic [1:0]  set_busy;                      // the TSP owns the set
    logic        sweeping;
    logic [AW-1:0] sw_cnt;
    logic        sw_depth;                      // which buffers the sweep clears
    logic [1:0]  sw_set;
    logic        pipe_idle;
    logic        p0_free;

    always_comb begin
        case (in_op)
            OP_TILE: in_ready = !sweeping && pipe_idle;
            OP_PASS: in_ready = !sweeping && pipe_idle && !set_busy[~s];
            OP_TRI:  in_ready = !sweeping && p0_free;
            default: in_ready = !sweeping && pipe_idle;
        endcase
    end
    wire acc = in_valid && in_ready;

    always_ff @(posedge clk) begin
        done_valid <= 1'b0;
        if (tsp_release) set_busy[tsp_release_set] <= 1'b0;
        if (rst) begin
            tc <= '0; ps[0] <= '0; ps[1] <= '0; s <= 1'b1; kind <= 1'b0; first <= 1'b0; set_busy <= '0;
            sweeping <= 1'b1; sw_cnt <= '0; sw_depth <= 1'b1; sw_set <= 2'b11;
            tx <= '0; ty <= '0; bgz <= '0; done_set <= 1'b0; done_trans <= 1'b0; done_more <= 1'b0;
        end else begin
            if (sweeping) begin
                sw_cnt <= sw_cnt + 1'b1;
                if (sw_cnt == AW'(D - 1)) sweeping <= 1'b0;
            end
            if (acc) case (in_op)
                OP_TILE: begin
                    tx <= in_tx; ty <= in_ty; bgz <= in_bgz;
                    if (tc == 9'd511) begin
                        tc <= 9'd1; sweeping <= 1'b1; sw_cnt <= '0; sw_depth <= 1'b1; sw_set <= 2'b00;
                    end else tc <= tc + 1'b1;
                end
                OP_PASS: begin
                    s <= ~s; kind <= in_trans && AUTOSORT; first <= in_first;
                    if (ps[~s] == 9'd511) begin
                        ps[~s] <= 9'd1; sweeping <= 1'b1; sw_cnt <= '0; sw_depth <= 1'b0;
                        sw_set <= s ? 2'b01 : 2'b10;
                    end else ps[~s] <= ps[~s] + 1'b1;
                end
                OP_END: begin
                    done_valid <= 1'b1; done_set <= s; done_trans <= kind; done_more <= more;
                    set_busy[s] <= 1'b1;
                end
                default: ;
            endcase
        end
    end

    // =====================================================================================================
    // Per-tile triangle setup: bounding box in the tile, edge and depth values at the box's first sample
    // =====================================================================================================
    typedef struct packed {
        logic [2:0]  bias;
        logic [7:0]  ze;
        logic [31:0] z0;
        logic [33:0] dzx, dzy;
        logic [23:0] tag;
        logic [2:0]  cmp;
        logic        zwd;
    } tmeta_t;

    // P0: the command
    logic p0_v;
    logic signed [19:0] p0_x [3], p0_y [3];
    tmeta_t p0_m;
    // P1: box, edge coefficients
    logic p1_v;
    logic signed [19:0] p1_x [3], p1_y [3];
    logic signed [15:0] p1_ix0, p1_ix1, p1_iy0, p1_iy1;     // covered pixel range (before the tile)
    logic signed [20:0] p1_a [3], p1_b [3];                 // E = a*(px - xa) + b*(py - ya)
    tmeta_t p1_m;
    // P2: clamped to the tile
    logic p2_v;
    logic signed [19:0] p2_x [3], p2_y [3];
    logic signed [20:0] p2_a [3], p2_b [3];
    logic [SW-1:0] p2_seg0, p2_seg1;
    logic [4:0] p2_by0, p2_by1;
    logic [15:0] p2_sx, p2_sy;
    tmeta_t p2_m;
    // P3: differences from the vertices
    logic p3_v;
    logic signed [21:0] p3_dx [3], p3_dy [3];
    logic signed [20:0] p3_a [3], p3_b [3];
    logic [SW-1:0] p3_seg0, p3_seg1;
    logic [4:0] p3_by0, p3_by1;
    tmeta_t p3_m;

    logic issuing;
    logic [1:0] k;
    wire  p3_take = p3_v && !issuing && !ro_v;              // start the four products (the P3 registers are their operands)
    wire  p3_free = !p3_v || (issuing && k == 2'd3);        // freed when the last one is issued
    wire  p2_free = !p2_v || p3_free;
    wire  p1_free = !p1_v || p2_free;
    assign p0_free = !p0_v || p1_free;

    function automatic logic signed [19:0] min3(input logic signed [19:0] a, b, c);
        logic signed [19:0] m; m = (a < b) ? a : b; return (m < c) ? m : c;
    endfunction
    function automatic logic signed [19:0] max3(input logic signed [19:0] a, b, c);
        logic signed [19:0] m; m = (a > b) ? a : b; return (m > c) ? m : c;
    endfunction

    wire signed [11:0] tx0 = {1'b0, tx, 5'b0};
    wire signed [11:0] ty0 = {2'b0, ty, 5'b0};
    logic signed [15:0] c_x0, c_x1, c_y0, c_y1;
    always_comb begin
        c_x0 = (p1_ix0 > 16'(tx0)) ? p1_ix0 : 16'(tx0);
        c_x1 = (p1_ix1 < 16'(tx0 + 12'sd31)) ? p1_ix1 : 16'(tx0 + 12'sd31);
        c_y0 = (p1_iy0 > 16'(ty0)) ? p1_iy0 : 16'(ty0);
        c_y1 = (p1_iy1 < 16'(ty0 + 12'sd31)) ? p1_iy1 : 16'(ty0 + 12'sd31);
    end
    wire p2_empty = (c_x0 > c_x1) || (c_y0 > c_y1);

    always_ff @(posedge clk) begin
        if (rst) begin
            p0_v <= 1'b0; p1_v <= 1'b0; p2_v <= 1'b0; p3_v <= 1'b0;
        end else begin
            if (acc && in_op == OP_TRI) begin
                p0_v <= 1'b1;
                p0_x[0] <= in_x0; p0_y[0] <= in_y0; p0_x[1] <= in_x1; p0_y[1] <= in_y1; p0_x[2] <= in_x2; p0_y[2] <= in_y2;
                p0_m <= '{bias: in_bias, ze: in_ze, z0: in_z0, dzx: in_dzx, dzy: in_dzy, tag: in_tag, cmp: in_cmp, zwd: in_zwd};
            end else if (p1_free) p0_v <= 1'b0;
            if (p1_free) begin
                p1_v <= p0_v;
                p1_x <= p0_x; p1_y <= p0_y; p1_m <= p0_m;
                // pixel i is sampled at 16 i + 8: covered columns are (min + 7) >> 4 .. (max - 8) >> 4
                p1_ix0 <= 16'((21'(min3(p0_x[0], p0_x[1], p0_x[2])) + 21'sd7) >>> 4);
                p1_ix1 <= 16'((21'(max3(p0_x[0], p0_x[1], p0_x[2])) - 21'sd8) >>> 4);
                p1_iy0 <= 16'((21'(min3(p0_y[0], p0_y[1], p0_y[2])) + 21'sd7) >>> 4);
                p1_iy1 <= 16'((21'(max3(p0_y[0], p0_y[1], p0_y[2])) - 21'sd8) >>> 4);
                for (int e = 0; e < 3; e++) begin
                    p1_a[e] <= 21'(p0_y[e]) - 21'(p0_y[(e + 1) % 3]);
                    p1_b[e] <= 21'(p0_x[(e + 1) % 3]) - 21'(p0_x[e]);
                end
            end
            if (p2_free) begin
                p2_v <= p1_v && !p2_empty;
                p2_x <= p1_x; p2_y <= p1_y; p2_a <= p1_a; p2_b <= p1_b; p2_m <= p1_m;
                p2_seg0 <= c_x0[4:LG]; p2_seg1 <= c_x1[4:LG];
                p2_by0 <= c_y0[4:0];   p2_by1 <= c_y1[4:0];
                p2_sx <= {c_x0[11:LG], LG'(0), 4'd8};   // first sample of the box, segment-aligned
                p2_sy <= {c_y0[11:0], 4'd8};
            end
            if (p3_free) begin
                p3_v <= p2_v;
                p3_a <= p2_a; p3_b <= p2_b; p3_m <= p2_m;
                p3_seg0 <= p2_seg0; p3_seg1 <= p2_seg1; p3_by0 <= p2_by0; p3_by1 <= p2_by1;
                for (int i = 0; i < 3; i++) begin
                    p3_dx[i] <= 22'($signed({1'b0, p2_sx})) - 22'(p2_x[i]);
                    p3_dy[i] <= 22'($signed({1'b0, p2_sy})) - 22'(p2_y[i]);
                end
            end
        end
    end

    // ---- the products: one sum of two products a clock, four a triangle (three edges, depth); two DSP blocks
    typedef struct packed {
        logic [SW-1:0] seg0, seg1;
        logic [4:0] by0, by1;
        logic [2:0] bias;
        logic [7:0] ze;
        logic [31:0] z0;
        logic [33:0] dzx, dzy;
        logic [23:0] tag;
        logic [2:0] cmp;
        logic zwd;
        logic signed [24:0] edx0, edx1, edx2, edy0, edy1, edy2;
    } rmeta_t;
    rmeta_t mi_meta, rb_meta;                   // at issue; of the record being built

    logic signed [33:0] m0_a1, m0_a2;
    logic signed [21:0] m0_b1, m0_b2;
    logic signed [37:0] m0_add, m1_add;         // edge: -bias; depth: z0 << 4
    logic        m0_v, m1_v, m2_v;
    logic [1:0]  m0_k, m1_k, m2_k;
    logic signed [55:0] m1_p1, m1_p2;
    logic signed [56:0] m2_s;

    // record: what the walker needs
    logic signed [EW-1:0] rb_e [3], ro_e [3];
    logic signed [EW-1:0] rb_z, ro_z;
    logic        rb_full, ro_v;
    rmeta_t      ro_meta;
    logic        ro_take;

    // the box's first sample: an edge value beyond +-2^33 has the same sign over the whole tile (a step is under 2^25);
    // the depth there is within 2^32 + 62 * 2^33 of the triangle's range: +-2^40 holds it
    function automatic logic signed [EW-1:0] sat_e(input logic signed [57:0] v);
        if (v > 58'sh1_FFFF_FFFF) return EW'(42'sh1_FFFF_FFFF);
        if (v < -58'sh2_0000_0000) return EW'(-42'sh2_0000_0000);
        return EW'(v);
    endfunction
    function automatic logic signed [EW-1:0] sat_z(input logic signed [57:0] v);
        if (v > 58'shFF_FFFF_FFFF) return EW'(42'shFF_FFFF_FFFF);
        if (v < -58'sh100_0000_0000) return EW'(-42'sh100_0000_0000);
        return EW'(v);
    endfunction

    always_ff @(posedge clk) begin
        if (rst) begin
            issuing <= 1'b0; k <= '0; m0_v <= 1'b0; m1_v <= 1'b0; m2_v <= 1'b0; rb_full <= 1'b0; ro_v <= 1'b0;
        end else begin
            // issue
            if (p3_take) begin
                issuing <= 1'b1; k <= 2'd1;
                mi_meta <= '{seg0: p3_seg0, seg1: p3_seg1, by0: p3_by0, by1: p3_by1, bias: p3_m.bias, ze: p3_m.ze,
                             z0: p3_m.z0, dzx: p3_m.dzx, dzy: p3_m.dzy, tag: p3_m.tag, cmp: p3_m.cmp, zwd: p3_m.zwd,
                             edx0: {p3_a[0], 4'b0}, edx1: {p3_a[1], 4'b0}, edx2: {p3_a[2], 4'b0},
                             edy0: {p3_b[0], 4'b0}, edy1: {p3_b[1], 4'b0}, edy2: {p3_b[2], 4'b0}};
            end else if (issuing) begin
                k <= k + 1'b1;
                if (k == 2'd3) issuing <= 1'b0;
            end
            m0_v <= p3_take || issuing;
            m0_k <= p3_take ? 2'd0 : k;
            // operands: k 0..2 edge k, 3 depth (from the P3 registers, held while issuing)
            begin
                logic [1:0] kk; kk = p3_take ? 2'd0 : k;
                if (kk == 2'd3) begin
                    m0_a1 <= p3_m.dzx; m0_b1 <= p3_dx[0];
                    m0_a2 <= p3_m.dzy; m0_b2 <= p3_dy[0];
                    m0_add <= $signed({2'b0, p3_m.z0, 4'b0});
                end else begin
                    m0_a1 <= 34'(p3_a[kk]); m0_b1 <= p3_dx[kk];
                    m0_a2 <= 34'(p3_b[kk]); m0_b2 <= p3_dy[kk];
                    m0_add <= p3_m.bias[kk] ? -38'sd1 : 38'sd0;
                end
            end
            m1_v <= m0_v; m1_k <= m0_k;
            m1_p1 <= m0_a1 * m0_b1;
            m1_p2 <= m0_a2 * m0_b2;
            m1_add <= m0_add;
            m2_v <= m1_v; m2_k <= m1_k;
            m2_s <= 57'(m1_p1) + 57'(m1_p2) + 57'(m1_add);
            if (m2_v) begin
                if (m2_k == 2'd3) begin
                    rb_z <= sat_z(58'(m2_s >>> 4));
                    rb_full <= 1'b1;
                end else rb_e[m2_k] <= sat_e(58'(m2_s));
            end
            // the record moves on when it is complete and the walker's input is free
            if (rb_full && (!ro_v || ro_take)) begin
                ro_e <= rb_e; ro_z <= rb_z; ro_meta <= rb_meta; ro_v <= 1'b1;
                if (!(m2_v && m2_k == 2'd3)) rb_full <= 1'b0;
            end else if (ro_take) ro_v <= 1'b0;
        end
        // the metadata of the record being built: taken when its last product is issued
        if (issuing && k == 2'd3) rb_meta <= mi_meta;
    end

    // =====================================================================================================
    // Rasteriser: walks the box a segment of L pixels a clock
    // =====================================================================================================
    logic w_v;
    logic [4:0] w_y, w_y1;
    logic [SW-1:0] w_seg, w_seg0, w_seg1;
    logic signed [EW-1:0] w_erow [3], w_eseg [3], w_zrow, w_zseg;
    logic signed [24:0] w_edx [3], w_edy [3];
    logic signed [33:0] w_dzx, w_dzy;
    logic [7:0]  w_ze;
    logic [23:0] w_tag;
    logic [2:0]  w_cmp;
    logic        w_zwd;

    // pipeline stages after the walker
    logic s1_v, s2_v;
    logic [AW-1:0] s1_a, s2_a;
    logic [L-1:0] s1_in, s2_in;
    logic [31:0] s1_z [L];
    logic [30:0] s2_z [L];
    logic [7:0]  s1_ze;
    logic [23:0] s1_tag, s2_tag;
    logic [2:0]  s1_cmp, s2_cmp;
    logic        s1_zwd, s2_zwd;

    wire [AW-1:0] w_a = {w_y, w_seg};
    wire hazard = (s1_v && s1_a == w_a) || (s2_v && s2_a == w_a);
    wire w_adv  = w_v && !hazard;
    wire w_last = (w_seg == w_seg1) && (w_y == w_y1);
    assign ro_take = ro_v && (!w_v || (w_adv && w_last));

    always_ff @(posedge clk) begin
        if (rst) w_v <= 1'b0;
        else if (ro_take) begin
            w_v <= 1'b1;
            w_y <= ro_meta.by0; w_y1 <= ro_meta.by1; w_seg <= ro_meta.seg0; w_seg0 <= ro_meta.seg0; w_seg1 <= ro_meta.seg1;
            w_erow <= ro_e; w_eseg <= ro_e; w_zrow <= ro_z; w_zseg <= ro_z;
            w_edx[0] <= ro_meta.edx0; w_edx[1] <= ro_meta.edx1; w_edx[2] <= ro_meta.edx2;
            w_edy[0] <= ro_meta.edy0; w_edy[1] <= ro_meta.edy1; w_edy[2] <= ro_meta.edy2;
            w_dzx <= ro_meta.dzx; w_dzy <= ro_meta.dzy;
            w_ze <= ro_meta.ze; w_tag <= ro_meta.tag; w_cmp <= ro_meta.cmp; w_zwd <= ro_meta.zwd;
        end else if (w_adv) begin
            if (w_last) w_v <= 1'b0;
            else if (w_seg == w_seg1) begin
                w_y <= w_y + 1'b1; w_seg <= w_seg0;
                for (int e = 0; e < 3; e++) begin
                    w_erow[e] <= w_erow[e] + EW'(w_edy[e]);
                    w_eseg[e] <= w_erow[e] + EW'(w_edy[e]);
                end
                w_zrow <= w_zrow + EW'(w_dzy);
                w_zseg <= w_zrow + EW'(w_dzy);
            end else begin
                w_seg <= w_seg + 1'b1;
                for (int e = 0; e < 3; e++) w_eseg[e] <= w_eseg[e] + (EW'(w_edx[e]) <<< LG);
                w_zseg <= w_zseg + (EW'(w_dzx) <<< LG);
            end
        end
    end

    // ---- S0 -> S1: the lanes' edge signs and depth
    always_ff @(posedge clk) begin
        if (rst) s1_v <= 1'b0;
        else begin
            s1_v <= w_adv;
            s1_a <= w_a; s1_ze <= w_ze; s1_tag <= w_tag; s1_cmp <= w_cmp; s1_zwd <= w_zwd;
            for (int i = 0; i < L; i++) begin
                logic signed [EW-1:0] e0, e1, e2, z;
                e0 = w_eseg[0] + EW'(w_edx[0]) * i;
                e1 = w_eseg[1] + EW'(w_edx[1]) * i;
                e2 = w_eseg[2] + EW'(w_edx[2]) * i;
                z  = w_zseg + EW'(w_dzx) * i;
                s1_in[i] <= !e0[EW-1] && !e1[EW-1] && !e2[EW-1];
                s1_z[i]  <= z[EW-1] ? 32'd0 : (|z[EW-2:32]) ? 32'hFFFF_FFFF : z[31:0];
            end
        end
    end

    // ---- S1 -> S2: depth to a float; the buffers' words arrive
    function automatic logic [30:0] to_float(input logic [31:0] z, input logic [7:0] ze);
        logic [5:0] lz; logic [31:0] n; logic [8:0] e;
        lz = 6'd32;
        for (int b = 0; b < 32; b++) if (z[b]) lz = 6'(31 - b);
        n = z << lz[4:0];
        e = {1'b0, ze} - {3'b0, lz};
        if (z == 32'd0 || e[8] || e == 9'd0) return 31'd0;
        return {e[7:0], n[30:8]};
    endfunction

    logic [39:0] dq [L];                        // depth: {stamp, z}
    logic [63:0] cq0 [L], cq1 [L];              // candidates: {stamp, z, tag}
    logic [39:0] s2_dq [L];
    logic [63:0] s2_cc [L], s2_cp [L];          // current set's candidate, previous pass's

    always_ff @(posedge clk) begin
        if (rst) s2_v <= 1'b0;
        else begin
            s2_v <= s1_v;
            s2_a <= s1_a; s2_in <= s1_in; s2_tag <= s1_tag; s2_cmp <= s1_cmp; s2_zwd <= s1_zwd;
            for (int i = 0; i < L; i++) begin
                s2_z[i]  <= to_float(s1_z[i], s1_ze);
                s2_dq[i] <= dq[i];
                s2_cc[i] <= s ? cq1[i] : cq0[i];
                s2_cp[i] <= s ? cq0[i] : cq1[i];
            end
        end
    end

    // ---- S2: the tests; the buffers are written at the end of this cycle
    function automatic logic zcmp(input logic [2:0] m, input logic [30:0] a, input logic [30:0] b);
        case (m)
            3'd0: return 1'b0;
            3'd1: return a <  b;
            3'd2: return a == b;
            3'd3: return a <= b;
            3'd4: return a >  b;
            3'd5: return a != b;
            3'd6: return a >= b;
            default: return 1'b1;
        endcase
    endfunction

    logic [L-1:0] we_d, we_t, we_c;
    logic [39:0] wd_d [L], wd_t [L];
    logic [63:0] wd_c [L];
    logic more_c;
    always_comb begin
        more_c = 1'b0;
        for (int i = 0; i < L; i++) begin
            logic [30:0] zb; logic dok, gtp, bet, cok;
            zb  = (s2_dq[i][39:31] == tc) ? s2_dq[i][30:0] : bgz;
            dok = s2_in[i] && zcmp(s2_cmp, s2_z[i], zb);
            // translucent: the nearest key above the previous pass's, keys (depth, tag) in increasing order
            gtp = first || (s2_cp[i][63:55] == ps[~s] && {s2_z[i], s2_tag} > s2_cp[i][54:0]);
            bet = (s2_cc[i][63:55] != ps[s]) || ({s2_z[i], s2_tag} < s2_cc[i][54:0]);
            cok = dok && gtp;
            if (kind) begin
                we_d[i] = 1'b0;
                we_c[i] = s2_v && cok && bet;
                we_t[i] = s2_v && cok && bet;
                if (s2_v && cok && (!bet || s2_cc[i][63:55] == ps[s])) more_c = 1'b1;
            end else begin
                we_d[i] = s2_v && dok && !s2_zwd;
                we_c[i] = 1'b0;
                we_t[i] = s2_v && dok;
            end
            wd_d[i] = {tc, s2_z[i]};
            wd_t[i] = {7'd0, ps[s], s2_tag};
            wd_c[i] = {ps[s], s2_z[i], s2_tag};
        end
    end
    always_ff @(posedge clk) begin
        if (rst) more <= 1'b0;
        else if (acc && in_op == OP_PASS) more <= 1'b0;
        else if (more_c) more <= 1'b1;
    end

    // ---- the buffers: one bank per lane
    logic [39:0] tq0 [L], tq1 [L];
    logic tsp_set_r;
    always_ff @(posedge clk) tsp_set_r <= tsp_set;

    for (genvar i = 0; i < L; i++) begin : bank
        wire [AW-1:0] wa = sweeping ? sw_cnt : s2_a;
        gpu_sdpram #(.W(40), .D(D)) u_depth (.clk, .we(sweeping ? sw_depth : we_d[i]), .wa, .wd(sweeping ? 40'd0 : wd_d[i]),
                                             .ra(w_a), .q(dq[i]));
        gpu_sdpram #(.W(40), .D(D)) u_tag0 (.clk, .we(sweeping ? sw_set[0] : (we_t[i] && !s)), .wa,
                                            .wd(sweeping ? 40'd0 : wd_t[i]), .ra(tsp_addr), .q(tq0[i]));
        gpu_sdpram #(.W(40), .D(D)) u_tag1 (.clk, .we(sweeping ? sw_set[1] : (we_t[i] && s)), .wa,
                                            .wd(sweeping ? 40'd0 : wd_t[i]), .ra(tsp_addr), .q(tq1[i]));
        if (AUTOSORT) begin : g_cand
            gpu_sdpram #(.W(64), .D(D)) u_cand0 (.clk, .we(sweeping ? sw_set[0] : (we_c[i] && !s)), .wa,
                                                 .wd(sweeping ? 64'd0 : wd_c[i]), .ra(w_a), .q(cq0[i]));
            gpu_sdpram #(.W(64), .D(D)) u_cand1 (.clk, .we(sweeping ? sw_set[1] : (we_c[i] && s)), .wa,
                                                 .wd(sweeping ? 64'd0 : wd_c[i]), .ra(w_a), .q(cq1[i]));
        end else begin : g_nocand
            assign cq0[i] = '0;
            assign cq1[i] = '0;
        end
        wire [39:0] tq = tsp_set_r ? tq1[i] : tq0[i];
        assign tsp_tag[i*24 +: 24] = tq[23:0];
        assign tsp_hit[i] = tq[32:24] == ps[tsp_set_r];
    end

    assign pipe_idle = !p0_v && !p1_v && !p2_v && !p3_v && !issuing && !m0_v && !m1_v && !m2_v && !rb_full && !ro_v &&
                       !w_v && !s1_v && !s2_v;
    assign idle = pipe_idle && !sweeping;
endmodule
