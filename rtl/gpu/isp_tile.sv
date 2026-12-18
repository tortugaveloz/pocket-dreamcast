// isp_tile: the ISP of the PowerVR2 for one 32 x 32 tile -- per-tile triangle setup, a rasteriser of L pixels a clock,
// the depth test and the tag buffers handed to the TSP. docs/gpu.md, section 5.
//
// Input: a stream of commands (in order, valid/ready):
//   TILE  tile coordinates and the background depth: starts a tile (the depth buffer reads as the background from now on)
//   PASS  starts a pass: opaque (depth test, depth and tag written), translucent (one autosort layer, AUTOSORT = 1) or
//         punch-through (one layer, the nearest first; AUTOSORT = 1)
//   TRI   one triangle in the TA's private format (below)
//   END   ends the pass: once the pipeline is empty, done_* pulses and the pass's tag set belongs to the TSP until
//         tsp_release
// Punch-through (docs/gpu.md 5.6): a layer's pixels are decided by the TSP's alpha test. cm_valid says that the pixel
// cm_pix of the last pass passed it: its depth is written and the pixel takes no part in the tile's later punch-through
// passes. No command is sent between a punch-through pass's END and the last of its cm_valid.
// Modifier volumes (docs/gpu.md 5.7, MODVOL = 1): a TRI with in_mv, in an opaque pass after the pass's own triangles,
// is a face of a volume: it writes no depth and no tag; where it is at or in front of the pixel's depth it flips the
// pixel's parity. in_cmp is the volume instruction: 1 (2) = the last triangle of an inclusion (exclusion) volume --
// once it has gone through, the parity is folded into the pixel's shadow bit (set where the parity is odd; cleared
// for an exclusion volume) and cleared. in_void: the TRI has no triangle, it is a volume's end alone (the tile holds
// faces of the volume but not its last triangle). The shadow bits are read by the TSP with the pass's tags (tsp_shd).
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
    parameter int L        = 2,                 // pixels a clock: 2, 4 or 8 (2 in the chip: docs/gpu.md 4.4)
    parameter bit AUTOSORT = 1'b1,              // translucent autosort passes (candidate buffers)
    parameter bit MODVOL   = 1'b1,              // modifier volumes (the parity and shadow buffers)
    parameter bit SKIP     = 1'b1,              // the rasteriser leaves a row as soon as the rest of it is outside an edge (docs/gpu-perf.md); 0: the serpentine walk of the whole box
    parameter bit HOLD     = 1'b0,              // 1: the command source keeps the TRI's vertices, bias and depth plane (in_x0 .. in_dzy) valid until p0_idle goes high again: P0 does not copy them
    parameter bit HOLDT    = 1'b0,              // 1 (with HOLD): the same for in_tag, in_cmp and in_zwd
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
    input  logic        in_keep,                //       the depth buffer is not cleared: the tile goes on from the one before
    input  logic        in_trans,               // PASS: translucent layer pass
    input  logic        in_pt,                  //       punch-through layer pass
    input  logic        in_presort,             //       translucent, pre-sorted: the layers in the order of the tags
    input  logic        in_first,               //       first translucent (or punch-through) pass of the tile
    input  logic [19:0] in_x0, in_y0, in_x1, in_y1, in_x2, in_y2,   // TRI (signed)
    input  logic [2:0]  in_bias,
    input  logic [7:0]  in_ze,
    input  logic [31:0] in_z0,
    input  logic [33:0] in_dzx, in_dzy,         // signed
    input  logic [23:0] in_tag,
    input  logic [2:0]  in_cmp,
    input  logic        in_zwd,
    input  logic        in_mv,                  //       a modifier volume's triangle (in_cmp: the volume instruction)
    input  logic        in_void,                //       ... without a triangle: the volume's end alone
    // ---- end of a pass
    output logic        done_valid,
    output logic        done_set,
    output logic        done_trans,
    output logic        done_pt,
    output logic        done_more,              // translucent, punch-through: at least one more layer exists in this tile
    // ---- punch-through: a pixel of the last pass passed the alpha test
    input  logic        cm_valid,
    input  logic [9:0]  cm_pix,                 // {row, column}
    // ---- the TSP's reads of a finished pass (the data two clocks after the address)
    input  logic        tsp_set,
    input  logic [AW-1:0] tsp_addr,             // {row, segment}: L pixels
    output logic [L*24-1:0] tsp_tag,
    output logic [L-1:0] tsp_hit,               // the pixel has a tag from this pass (else: background / no layer)
    output logic [L*31-1:0] tsp_z,              // the fragment's depth (1/w as a float without the sign), for the TSP
    output logic [L-1:0] tsp_shd,               // the pixel is inside the pass's modifier volumes
    input  logic        tsp_release,
    input  logic        tsp_release_set,
    output logic        idle,
    output logic        p0_idle                 // P0 holds no triangle (HOLD = 1: the command source's buffer is free again)
);
    localparam int LG = $clog2(L);
    localparam int D  = 1024 / L;
    localparam int SW = 5 - LG;                 // segment index bits
    localparam logic [11:0] LM = 12'(L - 1);     // the lane's bits of a pixel's x (L = 1: none; written so that no zero-width part is needed)
    localparam int EW = 35;                     // depth arithmetic in the lanes (modulo 2^35)
    localparam int EE = 32;                     // edge arithmetic: the first sample's value is limited to +-2^30, and the walk over a tile adds less than 2^30 to it (31 columns + 31 rows of steps under 2^24 and
                                                // 2^24 each: the step is (ya - yb) * 16 with 20-bit coordinates), so a limited value keeps its sign over the whole tile; only the sign is ever used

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
    logic        kind;                          // 1: a layer pass (translucent or punch-through): candidates, no depth write
    logic        kpt;                           // the layer pass is punch-through: the nearest layer first
    logic        kps;                           // the layer pass is pre-sorted: the key is the tag alone
    logic        first;
    logic        more;
    logic [1:0]  set_busy;                      // the TSP owns the set
    (* preserve *) logic [L-1:0] s_l;           // s, a copy a lane (the candidates' set picks: 128 multiplexers a lane)
    logic        sweeping;
    logic [AW-1:0] sw_cnt;
    logic        sw_depth;                      // which buffers the sweep clears
    logic [1:0]  sw_set;
    logic        sw_hi;                         // the reset's sweep (both sets): the second set's half of the tag buffers (one RAM, the set its high address bit)
    logic        pipe_idle;
    logic        p0_free;
    logic        cmb_pend;                      // a volume's last triangle is in: nothing is taken until it is folded

    always_comb begin
        case (in_op)
            OP_TILE: in_ready = !sweeping && pipe_idle && !cmb_pend;
            OP_PASS: in_ready = !sweeping && pipe_idle && !cmb_pend && !set_busy[~s];
            OP_TRI:  in_ready = !sweeping && p0_free && !cmb_pend;
            default: in_ready = !sweeping && pipe_idle && !cmb_pend;
        endcase
    end
    wire acc = in_valid && in_ready;

    always_ff @(posedge clk) begin
        done_valid <= 1'b0;
        if (tsp_release) set_busy[tsp_release_set] <= 1'b0;
        if (rst) begin
            tc <= '0; ps[0] <= '0; ps[1] <= '0; s <= 1'b1; s_l <= '1; kind <= 1'b0; kpt <= 1'b0; kps <= 1'b0; first <= 1'b0; set_busy <= '0;
            sweeping <= 1'b1; sw_cnt <= '0; sw_depth <= 1'b1; sw_set <= 2'b11; sw_hi <= 1'b0;
            tx <= '0; ty <= '0; bgz <= '0; done_set <= 1'b0; done_trans <= 1'b0; done_pt <= 1'b0; done_more <= 1'b0;
        end else begin
            if (sweeping) begin
                sw_cnt <= sw_cnt + 1'b1;
                if (sw_cnt == AW'(D - 1)) begin
                    if (sw_set == 2'b11 && !sw_hi) sw_hi <= 1'b1;           // (the other set's half: D clocks more, after a reset only)
                    else sweeping <= 1'b0;
                end
            end
            if (acc) case (in_op)
                OP_TILE: begin
                    tx <= in_tx; ty <= in_ty; bgz <= in_bgz;
                    if (in_keep) ;              // the depth of the tile before stays
                    else if (tc == 9'd511) begin
                        tc <= 9'd1; sweeping <= 1'b1; sw_cnt <= '0; sw_depth <= 1'b1; sw_set <= 2'b00;
                    end else tc <= tc + 1'b1;
                end
                OP_PASS: begin
                    s <= ~s; s_l <= {L{~s}}; kind <= (in_trans || in_pt) && AUTOSORT; kpt <= in_pt && AUTOSORT; first <= in_first;
                    kps <= in_presort && in_trans && AUTOSORT;
                    if (ps[~s] == 9'd511) begin
                        ps[~s] <= 9'd1; sweeping <= 1'b1; sw_cnt <= '0; sw_depth <= 1'b0;
                        sw_set <= s ? 2'b01 : 2'b10;
                    end else ps[~s] <= ps[~s] + 1'b1;
                end
                OP_END: begin
                    done_valid <= 1'b1; done_set <= s; done_trans <= kind && !kpt; done_pt <= kpt; done_more <= more;
                    set_busy[s] <= 1'b1;
                end
                default: ;
            endcase
        end
    end

    // =====================================================================================================
    // Per-tile triangle setup, one triangle at a time on the registers that took the command (P0):
    //   c0  the three comparisons of x and of y           c1  the covered pixel range (min + 7) >> 4 .. (max - 8) >> 4
    //   c2  clamped to the tile, segment-aligned           then five sums of two products, one a clock, on two
    //   multipliers of 21 x 22 bits: the three edges (a = ya - yb, b = xb - xa, at the box's first sample), then the
    //   depth plane's low and high halves (dzx, dzy split at bit 17). The products' results (the edge and depth values at the
    //   box's first sample) go to RO, built in place. P0 keeps the triangle until the walker has taken RO: the walker's
    //   steps (the edges' a and b), depth plane (ze, dzx, dzy), tag and box are loaded from P0 at that edge, so RO holds only
    //   the values. The next triangle comes into P0 then (a triangle's setup is 13 clocks from there to its RO; docs/isp-copies.md).
    // =====================================================================================================
    localparam int MW = 8 + 32 + 34 + 34 + 24 + 3 + 1;     // ze, z0, dzx, dzy, tag, cmp, zwd
    logic p0_v, p0_mv;
    logic signed [19:0] p0_xr [3], p0_yr [3];   // P0's own copy of the command's fields (HOLD = 0)
    logic [2:0]  p0_biasr;
    logic [MW-1:0] p0_metar;
    logic signed [19:0] p0_x [3], p0_y [3];
    logic [2:0]  p0_bias;
    logic [MW-1:0] p0_meta;
    always_comb begin
        if (HOLD) begin
            p0_x[0] = in_x0; p0_y[0] = in_y0; p0_x[1] = in_x1; p0_y[1] = in_y1; p0_x[2] = in_x2; p0_y[2] = in_y2;
            p0_bias = in_bias;
            p0_meta = {in_ze, in_z0, in_dzx, in_dzy, HOLDT ? {in_tag, in_cmp, in_zwd} : p0_metar[27:0]};
        end else begin
            p0_x = p0_xr; p0_y = p0_yr; p0_bias = p0_biasr; p0_meta = p0_metar;
        end
    end
    wire tri_acc = acc && in_op == OP_TRI;
    wire [31:0] mi_z0  = p0_meta[MW-9 -: 32];
    wire [33:0] mi_dzx = p0_meta[MW-41 -: 34];
    wire [33:0] mi_dzy = p0_meta[MW-75 -: 34];

    logic [2:0]  cst;                           // 0: comparisons, 1: range, 2: clamp, 3: products to issue, 4: issued (P0 stays until the walker has taken the triangle)
    logic [2:0]  ltx, lty;                      // {v1 < v2, v0 < v2, v0 < v1}
    logic signed [15:0] ix0, ix1, iy0, iy1;
    logic [SW-1:0] bseg0, bseg1;
    logic [4:0]  bby0, bby1;
    logic [15:0] bsx, bsy, bsxr;               // the box's first sample, and the x of its last column (the row's right end, for the row rejection)
    logic        issuing;
    logic [2:0]  k;                             // 0-2 edges, 3 depth low half, 4 depth high half, 5-7 the edges at the box's right end
    logic        ro_v, ro_take;
    assign p0_free = !p0_v;
    assign p0_idle = !p0_v;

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
        c_x0 = (ix0 > tx0) ? ix0 : tx0;
        c_x1 = (ix1 < tx0 + 16'sd31) ? ix1 : tx0 + 16'sd31;
        c_y0 = (iy0 > ty0) ? iy0 : ty0;
        c_y1 = (iy1 < ty0 + 16'sd31) ? iy1 : ty0 + 16'sd31;
    end
    // the clamped box is empty (c_x0 > c_x1 or c_y0 > c_y1), written from the box and the tile without the clamps in series
    wire c_empty = (ix0 > ix1) || (ix0 > tx0 + 16'sd31) || (ix1 < tx0) || (iy0 > iy1) || (iy0 > ty0 + 16'sd31) || (iy1 < ty0);
    wire start   = p0_v && cst == 3'd3 && !issuing;    // the products begin
`ifdef ISP_NOREJ
    localparam bit REJ = 1'b0;                  // no row rejection (docs/fps15.md 'sound back'): the edges at the box's right end are not made, the setup is three products shorter
    localparam logic [2:0] KLAST = 3'd4;
`else
    localparam bit REJ = 1'b1;
    localparam logic [2:0] KLAST = 3'd7;
`endif
    wire p0_done = issuing && k == KLAST;

    always_ff @(posedge clk) begin
        if (rst) begin
            p0_v <= 1'b0; cst <= '0; issuing <= 1'b0; k <= '0;
        end else begin
            if (tri_acc) begin
                p0_v <= !(in_mv && (in_void || !MODVOL)); cst <= 3'd0;      // MODVOL = 0: the modifier volumes' triangles are dropped
                p0_mv <= in_mv && MODVOL && !kind;
                if (!HOLD || !HOLDT) p0_metar[27:0] <= {in_tag, in_cmp, in_zwd};
                if (!HOLD) begin
                    p0_biasr <= in_bias;
                    p0_xr[0] <= in_x0; p0_yr[0] <= in_y0; p0_xr[1] <= in_x1; p0_yr[1] <= in_y1; p0_xr[2] <= in_x2; p0_yr[2] <= in_y2;
                    p0_metar[MW-1:28] <= {in_ze, in_z0, in_dzx, in_dzy};
                end
            end else if (p0_v) case (cst)
                2'd0: begin
                    ltx <= {p0_x[1] < p0_x[2], p0_x[0] < p0_x[2], p0_x[0] < p0_x[1]};
                    lty <= {p0_y[1] < p0_y[2], p0_y[0] < p0_y[2], p0_y[0] < p0_y[1]};
                    cst <= 3'd1;
                end
                2'd1: begin
                    ix0 <= 16'((21'(sel_min(p0_x, ltx)) + 21'sd7) >>> 4);
                    ix1 <= 16'((21'(sel_max(p0_x, ltx)) - 21'sd8) >>> 4);
                    iy0 <= 16'((21'(sel_min(p0_y, lty)) + 21'sd7) >>> 4);
                    iy1 <= 16'((21'(sel_max(p0_y, lty)) - 21'sd8) >>> 4);
                    cst <= 3'd2;
                end
                2'd2: begin
                    bseg0 <= c_x0[4:LG]; bseg1 <= c_x1[4:LG]; bby0 <= c_y0[4:0]; bby1 <= c_y1[4:0];
                    bsx <= {c_x0[11:0] & ~LM, 4'd8};          // first sample of the box, segment-aligned
                    bsxr <= {c_x1[11:0] | LM, 4'd8};          // the box's right end: the last pixel of the last segment
                    bsy <= {c_y0[11:0], 4'd8};
                    if (c_empty) p0_v <= 1'b0; else cst <= 3'd3;
                end
                default: ;
            endcase
            if (start) begin issuing <= 1'b1; k <= 3'd1; end
            else if (issuing) begin
                k <= (k == KLAST) ? 3'd0 : k + 1'b1;     // (k is 0 whenever nothing is issued: it wraps after 7)
                if (k == KLAST) begin issuing <= 1'b0; cst <= 3'd4; end
            end
            if (ro_take) p0_v <= 1'b0;                  // the walker has the triangle: P0's fields (the steps, the depth plane, the tag) were read at the same edge
        end
    end

    // ---- the edges' steps, from P0's vertices: a = ya - yb, b = xb - xa (1/16 pixel units); the multipliers' operands and the walker's steps
    logic signed [20:0] st_a [3], st_b [3];
    always_comb for (int e = 0; e < 3; e++) begin
        st_a[e] = 21'(p0_y[e]) - 21'(p0_y[e == 2 ? 0 : e + 1]);
        st_b[e] = 21'(p0_x[e == 2 ? 0 : e + 1]) - 21'(p0_x[e]);
    end

    // ---- the products
    logic signed [20:0] m0_a1, m0_a2;
    logic signed [21:0] m0_b1, m0_b2;
    logic signed [37:0] m1_add;
    // the third addend (P0 keeps the triangle until the walker has taken it): the edge's bias, the depth's z0 << 4 in the low half
    wire [1:0] m1_e = (m1_k >= 3'd5) ? 2'(m1_k - 3'd5) : m1_k[1:0];            // the edge of the product
    always_comb m1_add = (m1_k == 3'd3) ? $signed({2'b0, mi_z0, 4'b0}) : (m1_k == 3'd4 || !p0_bias[m1_e]) ? 38'sd0 : -38'sd1;         // edge: -bias; depth low half: z0 << 4
    logic        m0_v, m1_v, m2_v;
    logic [2:0]  m0_k, m1_k, m2_k;
    logic signed [42:0] m1_p1, m1_p2;
    logic signed [44:0] m2_s;

    logic signed [EE-1:0] ro_e [3], ro_er [3];          // the edges at the box's first sample, and at its right end (the same row)
    logic signed [EW-1:0] ro_z;

    // an edge value beyond +-2^30 has the same sign over the whole tile (the walk adds less than 2^30: see EE)
    function automatic logic signed [EE-1:0] sat_e(input logic signed [44:0] v);
        if (v > 45'sh0_3FFF_FFFF) return EE'(32'sh3FFF_FFFF);
        if (v < -45'sh0_4000_0000) return EE'(-32'sh4000_0000);
        return EE'(v);
    endfunction

    always_ff @(posedge clk) begin
        if (rst) begin m0_v <= 1'b0; m1_v <= 1'b0; m2_v <= 1'b0; ro_v <= 1'b0; end
        else begin
            m0_v <= start || issuing;
            m0_k <= k;
            begin
                logic [2:0] kk; logic signed [21:0] dx0, dy0;
                kk = k;
                dx0 = 22'($signed({1'b0, bsx})) - 22'(p0_x[0]);
                dy0 = 22'($signed({1'b0, bsy})) - 22'(p0_y[0]);
                case (kk)
                    3'd3: begin   // depth, low halves (unsigned 17 bits)
                        m0_a1 <= $signed({4'd0, mi_dzx[16:0]}); m0_b1 <= dx0;
                        m0_a2 <= $signed({4'd0, mi_dzy[16:0]}); m0_b2 <= dy0;
                    end
                    3'd4: begin   // depth, high halves (signed 17 bits)
                        m0_a1 <= 21'($signed(mi_dzx[33:17])); m0_b1 <= dx0;
                        m0_a2 <= 21'($signed(mi_dzy[33:17])); m0_b2 <= dy0;
                    end
                    default: begin       // an edge: at the box's first sample (0-2) or at its right end (5-7)
                        logic [1:0] ee;
                        ee = (kk >= 3'd5) ? 2'(kk - 3'd5) : kk[1:0];
                        m0_a1 <= st_a[ee];
                        m0_a2 <= st_b[ee];
                        m0_b1 <= 22'($signed({1'b0, (kk >= 3'd5) ? bsxr : bsx})) - 22'(p0_x[ee]);
                        m0_b2 <= 22'($signed({1'b0, bsy})) - 22'(p0_y[ee]);
                    end
                endcase
            end
            m1_v <= m0_v; m1_k <= m0_k;
            m1_p1 <= m0_a1 * m0_b1;
            m1_p2 <= m0_a2 * m0_b2;
            m2_v <= m1_v; m2_k <= m1_k;
            m2_s <= 45'(m1_p1) + 45'(m1_p2) + 45'(m1_add);
            if (m2_v) case (m2_k)
                3'd3: ro_z <= EW'(m2_s >>> 4);      // the depth's low-half sum / 16 (its low four bits are never used), waiting in ro_z for the high half
                3'd4: begin
                    // the depth at the box's first sample, modulo 2^35: exact for the covered pixels, whose depths
                    // are within [0, 2^32]; the lanes' arithmetic is modulo 2^35 too. (low + (high << 17)) >> 4 = low >> 4 + (high << 13)
                    ro_z <= ro_z + (EW'(m2_s) <<< 13);
                    if (!REJ) ro_v <= 1'b1;
                end
                3'd5, 3'd6, 3'd7: if (REJ) begin
                    ro_er[m2_k - 3'd5] <= sat_e(m2_s);
                    if (m2_k == 3'd7) ro_v <= 1'b1;
                end
                default: begin
                    ro_e[m2_k[1:0]] <= sat_e(m2_s);
                end
            endcase
            if (ro_take) ro_v <= 1'b0;
        end
    end

    // =====================================================================================================
    // Rasteriser: walks the box a segment of L pixels a clock, left to right on even rows of the box and right to
    // left on odd ones (no row-start values to keep)
    // =====================================================================================================
    logic w_v, w_dir;
    logic signed [EE-1:0] rs_e [3];
    logic signed [EE-1:0] rr_e [3];   // the row's right end (the box's last column): the row has no covered sample when an edge whose step in x is not negative is negative there
    logic rej_q;                      // ... that is the case for the current row (registered with rr_e)
    logic signed [EW-1:0] rs_z;       // SKIP: the first sample of the row (every row is walked left to right)
    logic [4:0] w_y, w_y1;
    logic [SW-1:0] w_seg, w_seg0, w_seg1;
    logic signed [EE-1:0] w_e [3];
    logic signed [EW-1:0] w_z;
    logic signed [24:0] w_edx [3], w_edy [3];
    logic signed [33:0] w_dzx, w_dzy;
    logic [7:0]  w_ze;
    logic [23:0] w_tag;
    logic [2:0]  w_cmp;
    logic        w_zwd;
    logic        w_mv, s1_mv, s2_mv, s3_mv, s4_mv;      // the segment is a modifier volume's

    logic s1_v, s2_v, s3_v, s4_v;
    logic s2_cm, s3_cm, s4_cm;                  // the stage holds a punch-through pixel that passed the alpha test (cm_valid)
    // the stages' control in flip-flops: as a shift register in block RAM its output was the worst path of the combined
    // CPU + GPU fit (into the buffers' address and data ports)
    (* altera_attribute = "-name AUTO_SHIFT_REGISTER_RECOGNITION OFF" *) logic [AW-1:0] s1_a, s2_a, s3_a, s4_a;
    (* altera_attribute = "-name AUTO_SHIFT_REGISTER_RECOGNITION OFF" *) logic [L-1:0] s1_in, s2_in, s3_in;
    logic [31:0] s1_z [L], s2_z [L];
    logic [5:0]  s2_lz [L];
    logic [30:0] s3_zn [L], s4_z [L];
    logic [7:0]  s1_ze, s2_ze;
    (* altera_attribute = "-name AUTO_SHIFT_REGISTER_RECOGNITION OFF" *) logic [23:0] s1_tag, s2_tag, s3_tag, s4_tag;
    (* altera_attribute = "-name AUTO_SHIFT_REGISTER_RECOGNITION OFF" *) logic [2:0]  s1_cmp, s2_cmp, s3_cmp;
    (* altera_attribute = "-name AUTO_SHIFT_REGISTER_RECOGNITION OFF" *) logic        s1_zwd, s2_zwd, s3_zwd, s4_zwd;

    wire [AW-1:0] w_a = {w_y, w_seg};
    wire [AW-1:0] rd_a = cm_valid ? cm_pix[9:LG] : s1_a;          // S2's buffer read address (below)
    // the buffers' read address is taken at the end of S1 and they are written at the end of S4: a segment waits while
    // one of the three ahead of it is to the same word
    // (registered: hz_q, computed a clock ahead from the walker's next address; the compare of the live address is kept for the simulation's check)
    wire hazard_c = (s1_v && s1_a == w_a) || (s2_v && s2_a == w_a) || (s3_v && s3_a == w_a);
    logic hz_q;
    wire hazard = SKIP ? hz_q : hazard_c;        // (the serpentine walk: the live compare)
    // SKIP: the edge functions fall along a row where their step in x is negative: a segment already outside such an edge is outside it to the end of the row, and the triangle is convex,
    // so the rest of the row is not walked (the segment is not offered either)
    wire skip_row = SKIP && w_v && (rej_q || (w_edx[0][24] && w_e[0][EE-1]) || (w_edx[1][24] && w_e[1][EE-1]) || (w_edx[2][24] && w_e[2][EE-1]));
    wire w_adv  = w_v && (!hazard || skip_row);
    wire w_iss  = w_adv && !skip_row;                                      // a segment goes into S1
    // SKIP: the row's end and the last row registered (re_q, yl_q: from the same four candidates as hz_q below)
    logic re_q, yl_q;
    wire w_rowend_c = SKIP ? (w_seg == w_seg1) : (w_dir ? (w_seg == w_seg0) : (w_seg == w_seg1));
    wire w_rowend = SKIP ? re_q : w_rowend_c;
    wire w_rdone = w_rowend || skip_row;
    wire w_last = w_rdone && (SKIP ? yl_q : (w_y == w_y1));
    // (w_adv && w_last, with skip_row -- which comes from the live edge values, the late signal -- only in the last OR: w_adv = w_v && (!hazard || skip_row), w_last = (w_rowend || skip_row) && lastrow;
    //  it is the enable of ~240 registers, and the chain skip_row -> w_adv -> w_last -> ro_take was the fits' worst path of the module)
    wire w_lastrow = SKIP ? yl_q : (w_y == w_y1);
    assign ro_take = ro_v && (!w_v || ((skip_row || (!hazard && w_rowend)) && w_lastrow));

    // The next clock's hazard. The walker's next address is one of four: a new box's first ({ro_by0, ro_seg0}), the next row's first ({w_y + 1,
    // w_seg0}: SKIP walks every row left to right), the next segment ({w_y, w_seg + 1}), or this one (no advance). The stages then hold: S1 this
    // segment (if it issues), S2 S1's, S3 S2's. Each candidate is compared at once and the walker's own decision picks the result.
    // (A punch-through pixel (cm_valid) never meets a walk: they come after the pass's END, the next command waits for the last of them and
    // the next pass for the empty pipeline; hz_q may be wrong while the walker is idle, never while it walks: the check below.)
    wire [AW-1:0] wa_a = {bby0, bseg0}, wa_b = {w_y + 1'b1, w_seg0}, wa_c = {w_y, w_seg + 1'b1};
    wire hn_a = (w_iss && w_a == wa_a) || (s1_v && s1_a == wa_a) || (s2_v && s2_a == wa_a);
    wire hn_b = (s1_v && s1_a == wa_b) || (s2_v && s2_a == wa_b);             // (a different row from this segment's)
    wire hn_c = (s1_v && s1_a == wa_c) || (s2_v && s2_a == wa_c);             // (the segment after this one)
    wire hn_d = (s1_v && s1_a == w_a) || (s2_v && s2_a == w_a);               // (nothing issues)
    always_ff @(posedge clk) begin
        if (rst) hz_q <= 1'b0;
        else hz_q <= ro_take ? hn_a : !w_adv ? hn_d : (SKIP && w_rdone) ? hn_b : hn_c;
        re_q <= ro_take ? bseg0 == bseg1 : !w_adv ? re_q : w_rdone ? w_seg0 == w_seg1 : w_seg + 1'b1 == w_seg1;
        yl_q <= ro_take ? bby0 == bby1     : !w_adv ? yl_q : w_rdone ? w_y + 1'b1 == w_y1 : yl_q;
    end
`ifndef SYNTHESIS
    always_ff @(posedge clk) if (SKIP && !rst && w_v && (re_q != w_rowend_c || yl_q != (w_y == w_y1)))
        $error("isp_tile: registered row end %0d / last row %0d, live %0d / %0d", re_q, yl_q, w_rowend_c, w_y == w_y1);
    always_ff @(posedge clk) if (SKIP && !rst && w_v && hz_q != hazard_c) $error("isp_tile: registered hazard %0d, live %0d", hz_q, hazard_c);
`endif

    always_ff @(posedge clk) begin
        if (rst) w_v <= 1'b0;
        else if (ro_take) begin
            w_v <= 1'b1; w_dir <= 1'b0;
            w_y <= bby0; w_y1 <= bby1; w_seg <= bseg0; w_seg0 <= bseg0; w_seg1 <= bseg1;
            w_e <= ro_e; w_z <= ro_z; rs_e <= ro_e; rs_z <= ro_z; rr_e <= ro_er;
            rej_q <= REJ && ((!st_a[0][20] && ro_er[0][EE-1]) || (!st_a[1][20] && ro_er[1][EE-1]) || (!st_a[2][20] && ro_er[2][EE-1]));
            // the edges' steps: the differences of P0's vertices (the same ones that feed the multipliers' operands), in 1/16 pixel units
            for (int e = 0; e < 3; e++) begin w_edx[e] <= {st_a[e], 4'b0}; w_edy[e] <= {st_b[e], 4'b0}; end
            {w_ze, w_dzx, w_dzy, w_tag, w_cmp, w_zwd} <= {p0_meta[MW-1 -: 8], p0_meta[MW-41 -: 34], p0_meta[MW-75 -: 34],
                                                          p0_meta[27:4], p0_meta[3:1], p0_meta[0]};
            // a volume's face counts where it is at or in front of the pixel's depth (compare mode 6); its compare
            // field is the volume instruction
            w_mv <= p0_mv;
            if (p0_mv) w_cmp <= 3'd6;
        end else if (w_adv) begin
            if (w_last) w_v <= 1'b0;
            else if (SKIP && w_rdone) begin
                w_y <= w_y + 1'b1; w_seg <= w_seg0;
                for (int e = 0; e < 3; e++) begin w_e[e] <= rs_e[e] + EE'(w_edy[e]); rs_e[e] <= rs_e[e] + EE'(w_edy[e]); end
                w_z <= rs_z + EW'(w_dzy); rs_z <= rs_z + EW'(w_dzy);
                begin
                    logic signed [EE-1:0] rn [3];
                    for (int e = 0; e < 3; e++) begin rn[e] = rr_e[e] + EE'(w_edy[e]); rr_e[e] <= rn[e]; end
                    rej_q <= REJ && ((!w_edx[0][24] && rn[0][EE-1]) || (!w_edx[1][24] && rn[1][EE-1]) || (!w_edx[2][24] && rn[2][EE-1]));
                end
            end else if (w_rowend) begin
                w_y <= w_y + 1'b1; w_dir <= ~w_dir;
                for (int e = 0; e < 3; e++) w_e[e] <= w_e[e] + EE'(w_edy[e]);
                w_z <= w_z + EW'(w_dzy);
            end else if (w_dir) begin
                w_seg <= w_seg - 1'b1;
                for (int e = 0; e < 3; e++) w_e[e] <= w_e[e] - (EE'(w_edx[e]) <<< LG);
                w_z <= w_z - (EW'(w_dzx) <<< LG);
            end else begin
                w_seg <= w_seg + 1'b1;
                for (int e = 0; e < 3; e++) w_e[e] <= w_e[e] + (EE'(w_edx[e]) <<< LG);
                w_z <= w_z + (EW'(w_dzx) <<< LG);
            end
        end
    end


    // ---- S1: the lanes' edge signs and depth
    always_ff @(posedge clk) begin
        if (rst) s1_v <= 1'b0;
        else begin
            s1_v <= w_iss;
            s1_a <= w_a; s1_ze <= w_ze; s1_tag <= w_tag; s1_cmp <= w_cmp; s1_zwd <= w_zwd; s1_mv <= w_mv;
            for (int i = 0; i < L; i++) begin
                logic signed [EE-1:0] e0, e1, e2; logic signed [EW-1:0] z;
                e0 = w_e[0] + EE'(w_edx[0]) * i;
                e1 = w_e[1] + EE'(w_edx[1]) * i;
                e2 = w_e[2] + EE'(w_edx[2]) * i;
                z  = w_z + EW'(w_dzx) * i;
                s1_in[i] <= !e0[EE-1] && !e1[EE-1] && !e2[EE-1];
                s1_z[i]  <= z[EW-1] ? 32'd0 : (|z[EW-2:32]) ? 32'hFFFF_FFFF : z[31:0];
            end
        end
    end

    // ---- S2: leading zeros of each lane's depth. The buffers' read address is this stage's, taken as the stage is
    //      loaded (rd_a); the word is in the RAM's output register at the end of the cycle.
    //      A punch-through pixel that passed the alpha test enters here (the rasteriser is idle then): its word is read
    //      for the depth of its candidate
    always_ff @(posedge clk) begin
        if (rst) begin s2_v <= 1'b0; s2_cm <= 1'b0; end
        else begin
            s2_v <= s1_v || cm_valid; s2_cm <= cm_valid;
            s2_a <= rd_a; s2_in <= cm_valid ? L'(1) << (cm_pix[3:0] & LM[3:0]) : s1_in;
            s2_ze <= s1_ze; s2_tag <= s1_tag; s2_cmp <= s1_cmp; s2_zwd <= s1_zwd; s2_mv <= s1_mv && !cm_valid;
            for (int i = 0; i < L; i++) begin
                logic [5:0] lz;
                lz = 6'd32;
                for (int b = 0; b < 32; b++) if (s1_z[i][b]) lz = 6'(31 - b);
                s2_lz[i] <= lz;
                s2_z[i]  <= s1_z[i];
            end
        end
    end

    // ---- S3: the depth as a float (exponent ze - lz, 23 bits of mantissa, computed from S2's registers) is in s3_zn
    //      and the buffers' words are in the RAMs' output registers: the compares are made here and only their results
    //      go to S4 (the write enables are then two levels of logic from registers; the words themselves are not kept)
    function automatic logic zmode(input logic [2:0] m, input logic lt, input logic eq);
        case (m)
            3'd0: return 1'b0;
            3'd1: return lt;
            3'd2: return eq;
            3'd3: return lt || eq;
            3'd4: return !lt && !eq;
            3'd5: return !eq;
            3'd6: return !lt;
            default: return 1'b1;
        endcase
    endfunction
    // a < b in three parts side by side (the carry chain of one 55-bit compare behind a RAM's output was the ISP's
    // longest path)
    function automatic logic klt(input logic [54:0] a, input logic [54:0] b);
        logic l2, l1, l0, e2, e1;
        l2 = a[54:36] < b[54:36]; e2 = a[54:36] == b[54:36];
        l1 = a[35:18] < b[35:18]; e1 = a[35:18] == b[35:18];
        l0 = a[17:0]  < b[17:0];
        return l2 || (e2 && (l1 || (e1 && l0)));
    endfunction
    // the same with a == b beside it: {a == b, a < b} (a > b is neither: the punch-through order needs no compare of its own).
    // The keys are {depth, tag} and the last part is the tag: t leaves the tag alone to decide which is below (pre-sort,
    // which never asks for the equality)
    function automatic logic [1:0] kcmp(input logic [54:0] a, input logic [54:0] b, input logic t);
        logic l2, l1, l0, e2, e1, e0;
        l2 = a[54:36] < b[54:36]; e2 = a[54:36] == b[54:36];
        l1 = a[35:24] < b[35:24]; e1 = a[35:24] == b[35:24];
        l0 = a[23:0]  < b[23:0];  e0 = a[23:0]  == b[23:0];
        return {e2 && e1 && e0, t ? l0 : l2 || (e2 && (l1 || (e1 && l0)))};
    endfunction
    logic [39:0] dq [L];                        // depth: {stamp, z}
    logic [63:0] cq0 [L], cq1 [L];              // candidates: {stamp, z, tag}
    logic [L-1:0] s4_dok;                       // inside the triangle and the depth test passed
    logic [L-1:0] s4_gtp, s4_bet, s4_ccv;       // layers: beyond the previous pass's key; before the current candidate
    logic [2*L+8:0] mq;                         // modifier volumes: {tile stamp, parity, shadow} of the segment
    logic [L-1:0] s4_mpar, s4_mres;
    always_ff @(posedge clk) begin
        if (rst) begin s3_v <= 1'b0; s4_v <= 1'b0; s3_cm <= 1'b0; s4_cm <= 1'b0; end
        else begin
            s3_v <= s2_v; s4_v <= s3_v; s3_cm <= s2_cm; s4_cm <= s3_cm;
            s3_a <= s2_a; s3_in <= s2_in; s3_tag <= s2_tag; s3_cmp <= s2_cmp; s3_zwd <= s2_zwd;
            s4_a <= s3_a; s4_tag <= s3_tag; s4_zwd <= s3_zwd;
            s3_mv <= s2_mv; s4_mv <= s3_mv;
            s4_mpar <= (mq[2*L+8:2*L] == tc) ? mq[2*L-1:L] : '0;
            s4_mres <= (mq[2*L+8:2*L] == tc) ? mq[L-1:0] : '0;
            for (int i = 0; i < L; i++) begin
                logic [31:0] n; logic [8:0] e;
                n = s2_z[i] << s2_lz[i][4:0];
                e = {1'b0, s2_ze} - {3'b0, s2_lz[i]};
                s3_zn[i] <= (s2_lz[i][5] || e[8] || e == 9'd0) ? 31'd0 : {e[7:0], n[30:8]};
                begin
                    logic [63:0] cc, cp; logic fresh, lt, eq, ccv, cpv; logic [1:0] kp, kc;
                    // the opaque depth: the entry's, or the background's where the entry is stale (both compared,
                    // the stamp picks)
                    fresh = dq[i][39:31] == tc;
                    lt = fresh ? klt(55'(s3_zn[i]), 55'(dq[i][30:0])) : (s3_zn[i] <  bgz);
                    eq = fresh ? (s3_zn[i] == dq[i][30:0]) : (s3_zn[i] == bgz);
                    s4_dok[i] <= s3_in[i] && (s3_cm || zmode(s3_cmp, lt, eq));
                    // layers, keys (depth, tag). Translucent: the smallest key above the previous pass's (the farthest
                    // layer first); punch-through: the largest key below it (the nearest first)
                    cc = s_l[i] ? cq1[i] : cq0[i]; cp = s_l[i] ? cq0[i] : cq1[i];
                    ccv = cc[63:55] == ps[s]; cpv = cp[63:55] == ps[~s];
                    kp = kcmp(cp[54:0], {s3_zn[i], s3_tag}, kps); kc = kcmp({s3_zn[i], s3_tag}, cc[54:0], kps);
                    s4_ccv[i] <= ccv;
                    s4_gtp[i] <= first || (cpv && (kpt ? kp == 2'b00 : kp[0]));
                    s4_bet[i] <= !ccv || (kpt ? kc == 2'b00 : kc[0]);
                    // the depth to write: the fragment's, or the candidate's of a pixel that passed the alpha test
                    s4_z[i]  <= s3_cm ? cc[54:24] : s3_zn[i];
                end
            end
        end
    end

    // ---- S4: the buffers are written at the end of this cycle
    logic [L-1:0] we_d, we_t, we_c;
    wire we_mv = s4_v && s4_mv && (|s4_dok);    // a volume's face: the parity of the pixels it counts for flips
    wire [2*L+8:0] wd_mv = {tc, s4_mpar ^ s4_dok, s4_mres};
    logic [39:0] wd_d [L];
    logic [63:0] wd_t [L];
    logic [63:0] wd_c [L];
    logic more_c;
    always_comb begin
        more_c = 1'b0;
        for (int i = 0; i < L; i++) begin
            logic cok;
            cok = s4_dok[i] && s4_gtp[i];
            if (s4_cm) begin
                // punch-through, the alpha test passed: the candidate's depth is the pixel's, and its entry is
                // withdrawn (stamp 0 is never valid), so the pixel has no limit and no candidate in the next passes
                we_d[i] = s4_v && s4_dok[i];
                we_c[i] = s4_v && s4_dok[i];
                we_t[i] = 1'b0;
            end else if (kind) begin
                we_d[i] = 1'b0;
                we_c[i] = s4_v && cok && s4_bet[i];
                we_t[i] = s4_v && cok && s4_bet[i];
                if (s4_v && cok && (!s4_bet[i] || s4_ccv[i])) more_c = 1'b1;
            end else begin
                we_d[i] = s4_v && s4_dok[i] && !s4_zwd && !s4_mv;
                we_c[i] = 1'b0;
                we_t[i] = s4_v && s4_dok[i] && !s4_mv;
            end
            wd_d[i] = {tc, s4_z[i]};
            wd_t[i] = {ps[s], s4_z[i], s4_tag};
            wd_c[i] = {s4_cm ? 9'd0 : ps[s], s4_z[i], s4_tag};
        end
    end
    always_ff @(posedge clk) begin
        if (rst) more <= 1'b0;
        else if (acc && in_op == OP_PASS) more <= 1'b0;
        else if (more_c) more <= 1'b1;
    end

    // ---- modifier volumes: a volume's last triangle is in (cmb_pend). Once the pipeline is empty every word of the
    //      parity buffer is read (two clocks from the address to the word) and, where its parity is not zero, written
    //      back with the parity folded into the shadow bits; the shadow bits go to the set's shadow buffer as well
    logic cmb_excl, cmb_run, mv_dirty, cb_v1, cb_v2;
    logic [AW-1:0] cb_cnt, cb_a1, cb_a2;
    wire  cb_fresh = mq[2*L+8:2*L] == tc;
    wire  cb_we    = cb_v2 && cb_fresh && (|mq[2*L-1:L]);
    wire [L-1:0] cb_res = cmb_excl ? (mq[L-1:0] & ~mq[2*L-1:L]) : (mq[L-1:0] | mq[2*L-1:L]);
    always_ff @(posedge clk) begin
        if (rst || !MODVOL) begin
            cmb_pend <= 1'b0; cmb_run <= 1'b0; mv_dirty <= 1'b0; cb_v1 <= 1'b0; cb_v2 <= 1'b0;
        end else begin
            cb_v1 <= cmb_run; cb_a1 <= cb_cnt; cb_v2 <= cb_v1; cb_a2 <= cb_a1;
            if (we_mv) mv_dirty <= 1'b1;
            if (acc && in_op == OP_PASS) mv_dirty <= 1'b0;
            if (tri_acc && in_mv && !kind && in_cmp[1:0] != 2'd0) begin cmb_pend <= 1'b1; cmb_excl <= in_cmp[1]; end
            if (cmb_run) begin
                cb_cnt <= cb_cnt + 1'b1;
                if (cb_cnt == AW'(D - 1)) cmb_run <= 1'b0;
            end else if (cmb_pend && pipe_idle && !cb_v1 && !cb_v2) begin
                if (mv_dirty) begin cmb_run <= 1'b1; cb_cnt <= '0; end
                else cmb_pend <= 1'b0;
            end
            if (cb_v2 && !cb_v1) begin cmb_pend <= 1'b0; mv_dirty <= 1'b0; end
        end
    end
    logic [L+8:0] sq0, sq1, sq0_r, sq1_r;       // shadow buffers: {pass stamp, shadow} of the segment
    generate if (MODVOL) begin : g_mv
        gpu_sdpram #(.W(2*L+9), .D(D), .OREG(1'b1)) u_par (.clk, .we(sweeping ? sw_depth : cb_v2 ? cb_we : we_mv),
            .wa(sweeping ? sw_cnt : cb_v2 ? cb_a2 : s4_a),
            .wd(sweeping ? (2*L+9)'(0) : cb_v2 ? {tc, L'(0), cb_res} : wd_mv),
            .ra(cmb_run ? cb_cnt : s1_a), .q(mq));
        gpu_sdpram #(.W(L+9), .D(D)) u_shd0 (.clk, .we(sweeping ? sw_set[0] : (cb_we && !s)), .wa(sweeping ? sw_cnt : cb_a2),
            .wd(sweeping ? (L+9)'(0) : {ps[0], cb_res}), .ra(tsp_addr), .q(sq0));
        gpu_sdpram #(.W(L+9), .D(D)) u_shd1 (.clk, .we(sweeping ? sw_set[1] : (cb_we && s)), .wa(sweeping ? sw_cnt : cb_a2),
            .wd(sweeping ? (L+9)'(0) : {ps[1], cb_res}), .ra(tsp_addr), .q(sq1));
    end else begin : g_nomv
        assign mq = '0;
        assign sq0 = '0;
        assign sq1 = '0;
    end endgenerate

    // ---- the buffers: one bank per lane. The TSP's reads come out two clocks after the address.
    logic [63:0] tq [L];
    logic tsp_set_r, tsp_set_rr;
    always_ff @(posedge clk) begin tsp_set_r <= tsp_set; tsp_set_rr <= tsp_set_r; sq0_r <= sq0; sq1_r <= sq1; end
    wire [L+8:0] sq = tsp_set_rr ? sq1_r : sq0_r;
    assign tsp_shd = (sq[L+8:L] == ps[tsp_set_rr]) ? sq[L-1:0] : '0;

    genvar i;
    generate for (i = 0; i < L; i++) begin : bank
        wire [AW-1:0] wa = sweeping ? sw_cnt : s4_a;
        gpu_sdpram #(.W(40), .D(D), .OREG(1'b1)) u_depth (.clk, .we(sweeping ? sw_depth : we_d[i]), .wa,
                                                          .wd({sweeping ? 9'd0 : wd_d[i][39:31], wd_d[i][30:0]}), .ra(rd_a), .q(dq[i]));
        // the two sets' tag buffers in one RAM, the set the high address bit: the TSP reads its set's word (no pick behind the register)
        gpu_sdpram #(.W(64), .D(2 * D)) u_tag (.clk, .we(sweeping ? (sw_set != 2'b00) : we_t[i]),
                                            .wa({sweeping ? (sw_set == 2'b11 ? sw_hi : sw_set[1]) : s, wa}),
                                            .wd({sweeping ? 9'd0 : wd_t[i][63:55], wd_t[i][54:0]}), .ra({tsp_set, tsp_addr}), .q(tq[i]));
        if (AUTOSORT) begin : g_cand
            gpu_sdpram #(.W(64), .D(D), .OREG(1'b1)) u_cand0 (.clk, .we(sweeping ? sw_set[0] : (we_c[i] && !s)), .wa,
                                                              .wd({sweeping ? 9'd0 : wd_c[i][63:55], wd_c[i][54:0]}), .ra(rd_a), .q(cq0[i]));
            gpu_sdpram #(.W(64), .D(D), .OREG(1'b1)) u_cand1 (.clk, .we(sweeping ? sw_set[1] : (we_c[i] && s)), .wa,
                                                              .wd({sweeping ? 9'd0 : wd_c[i][63:55], wd_c[i][54:0]}), .ra(rd_a), .q(cq1[i]));
        end else begin : g_nocand
            assign cq0[i] = '0;
            assign cq1[i] = '0;
        end
        // the word through a register with nothing in front of it (the RAM's own output register)
        logic [63:0] tq_r;
        always_ff @(posedge clk) tq_r <= tq[i];
        assign tsp_tag[i*24 +: 24] = tq_r[23:0];
        assign tsp_z[i*31 +: 31]   = tq_r[54:24];
        assign tsp_hit[i]          = tq_r[63:55] == ps[tsp_set_rr];
    end endgenerate

    assign pipe_idle = !p0_v && !issuing && !m0_v && !m1_v && !m2_v && !w_v && !s1_v && !s2_v && !s3_v && !s4_v;
    assign idle = pipe_idle && !sweeping && !cmb_pend;
endmodule
