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
    // ---- the TSP's reads of a finished pass (the data two clocks after the address)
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
    // Per-tile triangle setup. Stages P0-P4 move an item on when the next stage is empty (flow control from
    // registers only); a triangle every two clocks at most, the products take four.
    // The triangle's fields that only the products and the walker need (depth plane, tag, modes) stay in a small
    // RAM, written when the command is taken; the stages carry its slot number.
    // =====================================================================================================
    localparam int MW = 8 + 32 + 34 + 34 + 24 + 3 + 1;     // ze, z0, dzx, dzy, tag, cmp, zwd
    logic [2:0]  wslot;
    logic [7:0]  slot_busy;                     // the slot's fields are still needed (until dropped or in the walker's input)
    logic [MW-1:0] meta_in, meta_i, meta_w;
    assign meta_in = {in_ze, in_z0, in_dzx, in_dzy, in_tag, in_cmp, in_zwd};
    wire tri_acc = acc && in_op == OP_TRI;

    // P0: the command
    logic p0_v; logic [2:0] p0_slot; logic [2:0] p0_bias;
    logic signed [19:0] p0_x [3], p0_y [3];
    // P1: extremes, edge coefficients
    logic p1_v; logic [2:0] p1_slot; logic [2:0] p1_bias;
    logic signed [19:0] p1_x [3], p1_y [3];
    logic [2:0] p1_ltx, p1_lty;                             // x0 < x1, x0 < x2, x1 < x2 (and for y)
    logic signed [20:0] p1_a [3], p1_b [3];                 // E = a*(px - xa) + b*(py - ya)
    // P2: covered pixel range
    logic p2_v; logic [2:0] p2_slot; logic [2:0] p2_bias;
    logic signed [19:0] p2_x [3], p2_y [3];
    logic signed [20:0] p2_a [3], p2_b [3];
    logic signed [15:0] p2_ix0, p2_ix1, p2_iy0, p2_iy1;
    // P3: clamped to the tile
    logic p3_v; logic [2:0] p3_slot; logic [2:0] p3_bias;
    logic signed [19:0] p3_x [3], p3_y [3];
    logic signed [20:0] p3_a [3], p3_b [3];
    logic [SW-1:0] p3_seg0, p3_seg1;
    logic [4:0] p3_by0, p3_by1;
    logic [15:0] p3_sx, p3_sy;
    // P4: differences from the vertices (the products' operands)
    logic p4_v; logic [2:0] p4_slot; logic [2:0] p4_bias;
    logic signed [21:0] p4_dx [3], p4_dy [3];
    logic signed [20:0] p4_a [3], p4_b [3];
    logic [SW-1:0] p4_seg0, p4_seg1;
    logic [4:0] p4_by0, p4_by1;

    logic issuing;
    logic [1:0] k;
    logic ro_v, rb_full, ro_take;
    wire  rb_move = rb_full && (!ro_v || ro_take);
    wire  p4_take = p4_v && !issuing && !ro_v;              // start the four products
    wire  p4_last = issuing && k == 2'd3;                   // the last one: P4 is free at the end of this cycle
    wire  p4_load = p3_v && (!p4_v || p4_last);
    wire  p3_load = p2_v && !p3_v;
    wire  p2_load = p1_v && !p2_v;
    wire  p1_load = p0_v && !p1_v;
    assign p0_free = !p0_v && !slot_busy[wslot];

    // the smallest / largest of three from the three comparisons (lt = {v1 < v2, v0 < v2, v0 < v1})
    function automatic logic signed [19:0] sel_min(input logic signed [19:0] v [3], input logic [2:0] lt);
        if (lt[0] && lt[1]) return v[0];
        if (!lt[0] && lt[2]) return v[1];
        return v[2];
    endfunction
    function automatic logic signed [19:0] sel_max(input logic signed [19:0] v [3], input logic [2:0] lt);
        if (!lt[0] && !lt[1]) return v[0];
        if (lt[0] && !lt[2]) return v[1];
        return v[2];
    endfunction

    wire signed [15:0] tx0 = {5'b0, tx, 5'b0};
    wire signed [15:0] ty0 = {6'b0, ty, 5'b0};
    logic signed [15:0] c_x0, c_x1, c_y0, c_y1;
    always_comb begin
        c_x0 = (p2_ix0 > tx0) ? p2_ix0 : tx0;
        c_x1 = (p2_ix1 < tx0 + 16'sd31) ? p2_ix1 : tx0 + 16'sd31;
        c_y0 = (p2_iy0 > ty0) ? p2_iy0 : ty0;
        c_y1 = (p2_iy1 < ty0 + 16'sd31) ? p2_iy1 : ty0 + 16'sd31;
    end
    wire p2_empty = (c_x0 > c_x1) || (c_y0 > c_y1);

    always_ff @(posedge clk) begin
        if (rst) begin
            p0_v <= 1'b0; p1_v <= 1'b0; p2_v <= 1'b0; p3_v <= 1'b0; p4_v <= 1'b0; wslot <= '0; slot_busy <= '0;
        end else begin
            if (p3_load && p2_empty) slot_busy[p2_slot] <= 1'b0;
            if (rb_move) slot_busy[rb_slot] <= 1'b0;
            if (tri_acc) slot_busy[wslot] <= 1'b1;
            if (tri_acc) begin
                p0_v <= 1'b1; p0_slot <= wslot; wslot <= wslot + 1'b1; p0_bias <= in_bias;
                p0_x[0] <= in_x0; p0_y[0] <= in_y0; p0_x[1] <= in_x1; p0_y[1] <= in_y1; p0_x[2] <= in_x2; p0_y[2] <= in_y2;
            end else if (p1_load) p0_v <= 1'b0;
            if (p1_load) begin
                p1_x <= p0_x; p1_y <= p0_y; p1_slot <= p0_slot; p1_bias <= p0_bias;
                p1_ltx <= {p0_x[1] < p0_x[2], p0_x[0] < p0_x[2], p0_x[0] < p0_x[1]};
                p1_lty <= {p0_y[1] < p0_y[2], p0_y[0] < p0_y[2], p0_y[0] < p0_y[1]};
                for (int e = 0; e < 3; e++) begin
                    p1_a[e] <= 21'(p0_y[e]) - 21'(p0_y[(e + 1) % 3]);
                    p1_b[e] <= 21'(p0_x[(e + 1) % 3]) - 21'(p0_x[e]);
                end
            end
            p1_v <= p1_load || (p1_v && !p2_load);
            if (p2_load) begin
                p2_x <= p1_x; p2_y <= p1_y; p2_slot <= p1_slot; p2_bias <= p1_bias; p2_a <= p1_a; p2_b <= p1_b;
                // pixel i is sampled at 16 i + 8: covered columns are (min + 7) >> 4 .. (max - 8) >> 4
                p2_ix0 <= 16'((21'(sel_min(p1_x, p1_ltx)) + 21'sd7) >>> 4);
                p2_ix1 <= 16'((21'(sel_max(p1_x, p1_ltx)) - 21'sd8) >>> 4);
                p2_iy0 <= 16'((21'(sel_min(p1_y, p1_lty)) + 21'sd7) >>> 4);
                p2_iy1 <= 16'((21'(sel_max(p1_y, p1_lty)) - 21'sd8) >>> 4);
            end
            p2_v <= p2_load || (p2_v && !p3_load);
            if (p3_load) begin
                p3_x <= p2_x; p3_y <= p2_y; p3_slot <= p2_slot; p3_bias <= p2_bias; p3_a <= p2_a; p3_b <= p2_b;
                p3_seg0 <= c_x0[4:LG]; p3_seg1 <= c_x1[4:LG];
                p3_by0 <= c_y0[4:0];   p3_by1 <= c_y1[4:0];
                p3_sx <= {c_x0[11:LG], LG'(0), 4'd8};   // first sample of the box, segment-aligned
                p3_sy <= {c_y0[11:0], 4'd8};
            end
            p3_v <= (p3_load && !p2_empty) || (p3_v && !p4_load);
            if (p4_load) begin
                p4_slot <= p3_slot; p4_bias <= p3_bias; p4_a <= p3_a; p4_b <= p3_b;
                p4_seg0 <= p3_seg0; p4_seg1 <= p3_seg1; p4_by0 <= p3_by0; p4_by1 <= p3_by1;
                for (int i = 0; i < 3; i++) begin
                    p4_dx[i] <= 22'($signed({1'b0, p3_sx})) - 22'(p3_x[i]);
                    p4_dy[i] <= 22'($signed({1'b0, p3_sy})) - 22'(p3_y[i]);
                end
            end
            p4_v <= p4_load || (p4_v && !p4_last);
        end
    end

    // ---- the products: one sum of two products a clock, four a triangle (three edges, depth)
    logic [2:0]  islot, rb_slot;                // the triangle being issued; the one whose record is being built
    logic [SW-1:0] ib_seg0, ib_seg1, rb_seg0, rb_seg1, ro_seg0, ro_seg1;
    logic [4:0]  ib_by0, ib_by1, rb_by0, rb_by1, ro_by0, ro_by1;

    gpu_sdpram #(.W(MW), .D(8)) u_meta_i (.clk, .we(tri_acc), .wa(wslot), .wd(meta_in), .ra(p4_slot), .q(meta_i));
    gpu_sdpram #(.W(MW), .D(8)) u_meta_w (.clk, .we(tri_acc), .wa(wslot), .wd(meta_in), .ra(rb_slot), .q(meta_w));
    wire [31:0] mi_z0  = meta_i[MW-9 -: 32];
    wire [33:0] mi_dzx = meta_i[MW-41 -: 34];
    wire [33:0] mi_dzy = meta_i[MW-75 -: 34];

    logic signed [33:0] m0_a1, m0_a2;
    logic signed [21:0] m0_b1, m0_b2;
    logic signed [37:0] m0_add, m1_add;         // edge: -bias; depth: z0 << 4
    logic        m0_v, m1_v, m2_v;
    logic [1:0]  m0_k, m1_k, m2_k;
    logic signed [20:0] m1_ea, m1_eb, m2_ea, m2_eb;          // the edge's coefficients, for the walker's steps
    logic signed [55:0] m1_p1, m1_p2;
    logic signed [56:0] m2_s;

    logic signed [EW-1:0] rb_e [3], ro_e [3];
    logic signed [EW-1:0] rb_z, ro_z;
    logic signed [20:0] rb_ea [3], rb_eb [3], ro_ea [3], ro_eb [3];
    logic [MW-1:0] ro_meta;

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
            if (p4_take) begin
                issuing <= 1'b1; k <= 2'd1; islot <= p4_slot;
                ib_seg0 <= p4_seg0; ib_seg1 <= p4_seg1; ib_by0 <= p4_by0; ib_by1 <= p4_by1;
            end else if (issuing) begin
                k <= k + 1'b1;
                if (k == 2'd3) issuing <= 1'b0;
            end
            m0_v <= p4_take || issuing;
            m0_k <= p4_take ? 2'd0 : k;
            begin
                logic [1:0] kk; kk = p4_take ? 2'd0 : k;
                if (kk == 2'd3) begin
                    m0_a1 <= mi_dzx; m0_b1 <= p4_dx[0];
                    m0_a2 <= mi_dzy; m0_b2 <= p4_dy[0];
                    m0_add <= $signed({2'b0, mi_z0, 4'b0});
                end else begin
                    m0_a1 <= 34'(p4_a[kk]); m0_b1 <= p4_dx[kk];
                    m0_a2 <= 34'(p4_b[kk]); m0_b2 <= p4_dy[kk];
                    m0_add <= p4_bias[kk] ? -38'sd1 : 38'sd0;
                end
            end
            m1_v <= m0_v; m1_k <= m0_k; m1_add <= m0_add;
            m1_ea <= 21'(m0_a1); m1_eb <= 21'(m0_a2);
            m1_p1 <= m0_a1 * m0_b1;
            m1_p2 <= m0_a2 * m0_b2;
            m2_v <= m1_v; m2_k <= m1_k; m2_ea <= m1_ea; m2_eb <= m1_eb;
            m2_s <= 57'(m1_p1) + 57'(m1_p2) + 57'(m1_add);
            if (m2_v) begin
                if (m2_k == 2'd3) begin
                    rb_z <= sat_z(58'(m2_s >>> 4));
                    rb_full <= 1'b1;
                end else begin
                    rb_e[m2_k] <= sat_e(58'(m2_s));
                    rb_ea[m2_k] <= m2_ea; rb_eb[m2_k] <= m2_eb;
                end
            end
            // the record moves on when it is complete and the walker's input is free
            if (rb_move) begin
                ro_e <= rb_e; ro_z <= rb_z; ro_ea <= rb_ea; ro_eb <= rb_eb; ro_meta <= meta_w; ro_v <= 1'b1;
                ro_seg0 <= rb_seg0; ro_seg1 <= rb_seg1; ro_by0 <= rb_by0; ro_by1 <= rb_by1;
                if (!(m2_v && m2_k == 2'd3)) rb_full <= 1'b0;
            end else if (ro_take) ro_v <= 1'b0;
        end
        // what the record being built needs besides the products: taken when its last product is issued
        if (p4_last) begin
            rb_slot <= islot; rb_seg0 <= ib_seg0; rb_seg1 <= ib_seg1; rb_by0 <= ib_by0; rb_by1 <= ib_by1;
        end
    end

    // =====================================================================================================
    // Rasteriser: walks the box a segment of L pixels a clock, left to right on even rows of the box and right to
    // left on odd ones (no row-start values to keep)
    // =====================================================================================================
    logic w_v, w_dir;
    logic [4:0] w_y, w_y1;
    logic [SW-1:0] w_seg, w_seg0, w_seg1;
    logic signed [EW-1:0] w_e [3], w_z;
    logic signed [24:0] w_edx [3], w_edy [3];
    logic signed [33:0] w_dzx, w_dzy;
    logic [7:0]  w_ze;
    logic [23:0] w_tag;
    logic [2:0]  w_cmp;
    logic        w_zwd;

    logic s1_v, s2_v, s3_v, s4_v;
    logic [AW-1:0] s1_a, s2_a, s3_a, s4_a;
    logic [L-1:0] s1_in, s2_in, s3_in, s4_in;
    logic [31:0] s1_z [L], s2_z [L];
    logic [5:0]  s2_lz [L];
    logic [30:0] s3_zn [L], s4_z [L];
    logic [7:0]  s1_ze, s2_ze;
    logic [23:0] s1_tag, s2_tag, s3_tag, s4_tag;
    logic [2:0]  s1_cmp, s2_cmp, s3_cmp, s4_cmp;
    logic        s1_zwd, s2_zwd, s3_zwd, s4_zwd;

    wire [AW-1:0] w_a = {w_y, w_seg};
    // the buffers are read at the end of S2 and written at the end of S4: a segment waits while one of the two ahead of
    // it is to the same word
    wire hazard = (s1_v && s1_a == w_a) || (s2_v && s2_a == w_a);
    wire w_adv  = w_v && !hazard;
    wire w_rowend = w_dir ? (w_seg == w_seg0) : (w_seg == w_seg1);
    wire w_last = w_rowend && (w_y == w_y1);
    assign ro_take = ro_v && (!w_v || (w_adv && w_last));

    always_ff @(posedge clk) begin
        if (rst) w_v <= 1'b0;
        else if (ro_take) begin
            w_v <= 1'b1; w_dir <= 1'b0;
            w_y <= ro_by0; w_y1 <= ro_by1; w_seg <= ro_seg0; w_seg0 <= ro_seg0; w_seg1 <= ro_seg1;
            w_e <= ro_e; w_z <= ro_z;
            for (int e = 0; e < 3; e++) begin w_edx[e] <= {ro_ea[e], 4'b0}; w_edy[e] <= {ro_eb[e], 4'b0}; end
            {w_ze, w_dzx, w_dzy, w_tag, w_cmp, w_zwd} <= {ro_meta[MW-1 -: 8], ro_meta[MW-41 -: 34], ro_meta[MW-75 -: 34],
                                                          ro_meta[27:4], ro_meta[3:1], ro_meta[0]};
        end else if (w_adv) begin
            if (w_last) w_v <= 1'b0;
            else if (w_rowend) begin
                w_y <= w_y + 1'b1; w_dir <= ~w_dir;
                for (int e = 0; e < 3; e++) w_e[e] <= w_e[e] + EW'(w_edy[e]);
                w_z <= w_z + EW'(w_dzy);
            end else if (w_dir) begin
                w_seg <= w_seg - 1'b1;
                for (int e = 0; e < 3; e++) w_e[e] <= w_e[e] - (EW'(w_edx[e]) <<< LG);
                w_z <= w_z - (EW'(w_dzx) <<< LG);
            end else begin
                w_seg <= w_seg + 1'b1;
                for (int e = 0; e < 3; e++) w_e[e] <= w_e[e] + (EW'(w_edx[e]) <<< LG);
                w_z <= w_z + (EW'(w_dzx) <<< LG);
            end
        end
    end

    // ---- S1: the lanes' edge signs and depth
    always_ff @(posedge clk) begin
        if (rst) s1_v <= 1'b0;
        else begin
            s1_v <= w_adv;
            s1_a <= w_a; s1_ze <= w_ze; s1_tag <= w_tag; s1_cmp <= w_cmp; s1_zwd <= w_zwd;
            for (int i = 0; i < L; i++) begin
                logic signed [EW-1:0] e0, e1, e2, z;
                e0 = w_e[0] + EW'(w_edx[0]) * i;
                e1 = w_e[1] + EW'(w_edx[1]) * i;
                e2 = w_e[2] + EW'(w_edx[2]) * i;
                z  = w_z + EW'(w_dzx) * i;
                s1_in[i] <= !e0[EW-1] && !e1[EW-1] && !e2[EW-1];
                s1_z[i]  <= z[EW-1] ? 32'd0 : (|z[EW-2:32]) ? 32'hFFFF_FFFF : z[31:0];
            end
        end
    end

    // ---- S2: leading zeros of each lane's depth; the buffers' read address is taken at the end of this cycle
    always_ff @(posedge clk) begin
        if (rst) s2_v <= 1'b0;
        else begin
            s2_v <= s1_v;
            s2_a <= s1_a; s2_in <= s1_in; s2_ze <= s1_ze; s2_tag <= s1_tag; s2_cmp <= s1_cmp; s2_zwd <= s1_zwd;
            for (int i = 0; i < L; i++) begin
                logic [5:0] lz;
                lz = 6'd32;
                for (int b = 0; b < 32; b++) if (s1_z[i][b]) lz = 6'(31 - b);
                s2_lz[i] <= lz;
                s2_z[i]  <= s1_z[i];
            end
        end
    end

    // ---- S3: the depth as a float (exponent ze - lz, 23 bits of mantissa, computed from S2's registers);
    //      the buffers' words arrive and are registered with it for S4
    logic [39:0] dq [L];                        // depth: {stamp, z}
    logic [63:0] cq0 [L], cq1 [L];              // candidates: {stamp, z, tag}
    logic [30:0] s4_zb [L];                     // the opaque depth (the background where the entry is stale)
    logic [L-1:0] s4_ccv, s4_cpv;               // the candidates are this pass's / the previous pass's
    logic [54:0] s4_cc [L], s4_cp [L];          // current set's candidate, previous pass's: {z, tag}
    always_ff @(posedge clk) begin
        if (rst) begin s3_v <= 1'b0; s4_v <= 1'b0; end
        else begin
            s3_v <= s2_v; s4_v <= s3_v;
            s3_a <= s2_a; s3_in <= s2_in; s3_tag <= s2_tag; s3_cmp <= s2_cmp; s3_zwd <= s2_zwd;
            s4_a <= s3_a; s4_in <= s3_in; s4_tag <= s3_tag; s4_cmp <= s3_cmp; s4_zwd <= s3_zwd;
            for (int i = 0; i < L; i++) begin
                logic [31:0] n; logic [8:0] e;
                n = s2_z[i] << s2_lz[i][4:0];
                e = {1'b0, s2_ze} - {3'b0, s2_lz[i]};
                s3_zn[i] <= (s2_lz[i][5] || e[8] || e == 9'd0) ? 31'd0 : {e[7:0], n[30:8]};
                s4_z[i]  <= s3_zn[i];
                begin
                    logic [63:0] cc, cp;
                    cc = s ? cq1[i] : cq0[i]; cp = s ? cq0[i] : cq1[i];
                    s4_zb[i]  <= (dq[i][39:31] == tc) ? dq[i][30:0] : bgz;
                    s4_ccv[i] <= cc[63:55] == ps[s];
                    s4_cpv[i] <= cp[63:55] == ps[~s];
                    s4_cc[i]  <= cc[54:0];
                    s4_cp[i]  <= cp[54:0];
                end
            end
        end
    end

    // ---- S4: the tests; the buffers are written at the end of this cycle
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
            logic dok, gtp, bet, cok;
            dok = s4_in[i] && zcmp(s4_cmp, s4_z[i], s4_zb[i]);
            // translucent: the smallest key above the previous pass's, keys (depth, tag) in increasing order
            gtp = first || (s4_cpv[i] && {s4_z[i], s4_tag} > s4_cp[i]);
            bet = !s4_ccv[i] || ({s4_z[i], s4_tag} < s4_cc[i]);
            cok = dok && gtp;
            if (kind) begin
                we_d[i] = 1'b0;
                we_c[i] = s4_v && cok && bet;
                we_t[i] = s4_v && cok && bet;
                if (s4_v && cok && (!bet || s4_ccv[i])) more_c = 1'b1;
            end else begin
                we_d[i] = s4_v && dok && !s4_zwd;
                we_c[i] = 1'b0;
                we_t[i] = s4_v && dok;
            end
            wd_d[i] = {tc, s4_z[i]};
            wd_t[i] = {7'd0, ps[s], s4_tag};
            wd_c[i] = {ps[s], s4_z[i], s4_tag};
        end
    end
    always_ff @(posedge clk) begin
        if (rst) more <= 1'b0;
        else if (acc && in_op == OP_PASS) more <= 1'b0;
        else if (more_c) more <= 1'b1;
    end

    // ---- the buffers: one bank per lane. The TSP's reads come out two clocks after the address.
    logic [39:0] tq0 [L], tq1 [L];
    logic tsp_set_r;
    always_ff @(posedge clk) tsp_set_r <= tsp_set;

    genvar i;
    generate for (i = 0; i < L; i++) begin : bank
        wire [AW-1:0] wa = sweeping ? sw_cnt : s4_a;
        gpu_sdpram #(.W(40), .D(D)) u_depth (.clk, .we(sweeping ? sw_depth : we_d[i]), .wa, .wd(sweeping ? 40'd0 : wd_d[i]),
                                             .ra(s2_a), .q(dq[i]));
        gpu_sdpram #(.W(40), .D(D)) u_tag0 (.clk, .we(sweeping ? sw_set[0] : (we_t[i] && !s)), .wa,
                                            .wd(sweeping ? 40'd0 : wd_t[i]), .ra(tsp_addr), .q(tq0[i]));
        gpu_sdpram #(.W(40), .D(D)) u_tag1 (.clk, .we(sweeping ? sw_set[1] : (we_t[i] && s)), .wa,
                                            .wd(sweeping ? 40'd0 : wd_t[i]), .ra(tsp_addr), .q(tq1[i]));
        if (AUTOSORT) begin : g_cand
            gpu_sdpram #(.W(64), .D(D)) u_cand0 (.clk, .we(sweeping ? sw_set[0] : (we_c[i] && !s)), .wa,
                                                 .wd(sweeping ? 64'd0 : wd_c[i]), .ra(s2_a), .q(cq0[i]));
            gpu_sdpram #(.W(64), .D(D)) u_cand1 (.clk, .we(sweeping ? sw_set[1] : (we_c[i] && s)), .wa,
                                                 .wd(sweeping ? 64'd0 : wd_c[i]), .ra(s2_a), .q(cq1[i]));
        end else begin : g_nocand
            assign cq0[i] = '0;
            assign cq1[i] = '0;
        end
        always_ff @(posedge clk) begin
            logic [39:0] tq;
            tq = tsp_set_r ? tq1[i] : tq0[i];
            tsp_tag[i*24 +: 24] <= tq[23:0];
            tsp_hit[i] <= tq[32:24] == ps[tsp_set_r];
        end
    end endgenerate

    assign pipe_idle = !p0_v && !p1_v && !p2_v && !p3_v && !p4_v && !issuing && !m0_v && !m1_v && !m2_v && !rb_full &&
                       !ro_v && !w_v && !s1_v && !s2_v && !s3_v && !s4_v;
    assign idle = pipe_idle && !sweeping;
endmodule
