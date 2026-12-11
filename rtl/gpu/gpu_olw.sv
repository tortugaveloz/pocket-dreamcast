// gpu_olw: the object-list walker (docs/gpu.md 5e). STARTRENDER -> the background plane's colour and blend factors, then
// for every entry of the region array, the ISP commands of the tile: TILE, the opaque pass (PASS, a TRI per triangle of
// the opaque list, then, when that list is not empty, one per entry of the opaque modifier-volume list, marked as a
// volume's: docs/gpu.md 5.7; END), the punch-through list once per layer (PASS, TRIs, END, then a wait for the alpha test's
// answers: pt_done, and pt_more decides another walk), then the translucent list once per autosort layer (PASS, TRIs,
// END; the ISP's "more layers" answer decides another walk).
//   Region array (PowerVR2 format, REGION_BASE, KallistiOS pvr_buffers.c): per tile a control word -- tile x 7:2, y 13:8,
//   no write-back 28 (not honoured in the last tile), pre-sort 29, depth kept 30, last tile 31 -- then
//   the list pointers: opaque, opaque modifier volume, translucent, translucent modifier volume (and, type 2, punch-
//   through); bit 31 set = empty, 23:2 the list's word address. Type 2 (six words) when FPU_PARAM_CFG bit 21 is set, else
//   type 1 (five: no punch-through list). The translucent modifier-volume list is not walked, and neither is the opaque
//   one of a tile whose depth is kept (docs/gpu.md 5.5c).
//   Object lists (private, written by the TA): 32-bit entries read in 32-byte blocks; [31:30] 00 a triangle whose
//   128-byte block is at [15:0] * 128 (ISP record, then the TSP record 32 bytes on: the tag is [15:0] * 4 + 1),
//   10 a link to the word address [22:2], 11 the end of the list. In a modifier-volume list, a triangle entry with
//   bit 16 set has no triangle: it is the end of a volume alone, in a tile the volume's last triangle does not touch
//   ([18:17] the volume instruction: 1 inside last polygon, 2 outside last polygon); it becomes a TRI with cmd_void.
//   ISP record (private, 32 bytes): the interim command's fields from x0 to dzy in its order (231 bits), then the depth
//   compare mode (3) and depth-write disable (1).
//   Background plane (PowerVR2 format, as software writes it at PARAM_BASE + 4 * ISP_BACKGND_T[23:3], KallistiOS
//   pvr_scene.c): the ISP/TSP instruction word, the TSP instruction word, the texture control word, then vertices of
//   3 + skip words (ISP_BACKGND_T[26:24]): x, y, z, (u and v, or both in one word when the instruction word says 16-bit
//   UV, when it says textured), base colour, ... The triangle is the vertices ISP_BACKGND_T[2:0] to + 2. Only what a
//   flat untextured plane needs is read (docs/gpu.md 5e.4): the two instruction words and the last vertex's base colour.
// Commands go out through the interim decoder's buffer (gpu_top): each record beat k is written to the command's bits
// 48 + 64 k and up, the other fields come from this block's registers.
module gpu_olw #(
    parameter bit MODVOL = 1'b1,                // 0: the ISP drops the modifier volumes (gpu_top MODVOL): their list is not walked (no reads of it or of its records)
`ifndef NO_CUTS
    parameter bit RCACHE = 1'b0                 // (macro of the Pocket build, CUT_RCACHE=1: no record cache)
`else
    parameter bit RCACHE = 1'b1                 // a cache of the ISP records (128 of them, two ways: docs/gpu-perf.md): a hit replays the four beats from block RAM
`endif
) (
    input  logic        clk,
    input  logic        rst,
    input  logic        start,
    input  logic [22:0] region_base,            // byte address
    input  logic        rs_x,                   // (the 240p build, gpu_top): the picture is drawn at half its width / height: a region entry of a tile beyond
    input  logic        rs_y,                   // column 9 / row 7 is passed over (no commands, no write-back), unless it is the last
    input  logic        type2,
    input  logic        presort,                // ISP_FEED_CFG bit 0: the translucent lists are pre-sorted (type 1)
    input  logic [22:20] param_base,            // PARAM_BASE (the megabyte: its low 20 bits are not kept)
    input  logic [26:0] bg_tag,                 // ISP_BACKGND_T
    output logic        busy,
    output logic [31:0] bg_col,                 // the background: base colour (ARGB),
    output logic [6:0]  bg_bl,                  // use alpha, source factor, destination factor (TSP word 20, 31:29, 28:26)
    // ---- video memory read
    output logic        vm_req,
    output logic [23:3] vm_addr,
    output logic        vm_burst,
    input  logic        vm_ready,
    input  logic        vm_valid,
    input  logic [63:0] vm_data,
    input  logic        vm_last,
    // ---- commands
    output logic        rec_we,                 // a record beat for the command buffer
    output logic [1:0]  rec_k,
    output logic [63:0] rec_d,
    output logic        cmd_v,                  // a command is complete (held until cmd_take)
    input  logic        cmd_take,
    output logic [1:0]  cmd_op,                 // 0 TILE, 1 PASS, 2 TRI, 3 END
    output logic [5:0]  cmd_tx,
    output logic [4:0]  cmd_ty,
    output logic        cmd_trans, cmd_pt, cmd_first,
    output logic        cmd_ps,                 // PASS: pre-sorted, if translucent (type 2: the region entry's bit 29)
    output logic        cmd_tl, cmd_fl,         // END: last pass of the tile (a layer pass: unless more layers), of the render
    output logic        cmd_kp, cmd_nf,         // the tile (from its TILE on): its depth is kept, it is not written back
    output logic [23:0] cmd_tag,
    output logic [2:0]  cmd_cmp,
    output logic        cmd_zwd,
    output logic        cmd_mv,                 // TRI: of a modifier volume (cmd_cmp is the volume instruction)
    output logic        cmd_void,               //      and without a triangle: the volume's end alone
    // ---- the ISP's pass ends
    input  logic        done_valid,
    input  logic        done_more,
    // ---- a punch-through pass is over (shaded, the alpha test's answers back in the ISP): another layer is needed
    input  logic        pt_done,
    input  logic        pt_more,
    // ---- the ISP keeps a triangle's fields in the command buffer until it has taken it (isp_tile HOLD): the next record is not read before
    input  logic        p0_idle
);
    typedef enum logic [4:0] {W_IDLE, W_BREQ, W_BDAT, W_RREQ, W_RDAT, W_TILE, W_PASS, W_LREQ, W_LDAT, W_ENTRY, W_TREQ, W_TDAT, W_TRI,
                              W_END, W_WAIT, W_PTW, W_SWP, W_LK, W_LK2, W_H0, W_H1, W_H2, W_H3, W_H4, W_LRD} st_t;
    st_t         st;
    logic [22:0] rp;                            // the region entry
    logic [31:0] rw [8];                        // the 32 bytes read from the entry's 8-byte-aligned start
    logic [1:0]  rb;                            // beats of the region entry read
    logic [1:0]  ph;                            // the list being walked: 0 opaque, 1 punch-through, 2 translucent
    logic        first_l;                       // first layer
    logic        mvl;                           // the opaque pass is in its modifier-volume list
    logic        last_t;                        // the region entry's last-tile bit
    logic [22:2] lp, lstart;                    // list pointer (word), the list's start (for another layer)
    // the list block: 8 words in a block RAM (four 64-bit beats), the entry at li read a clock ahead (li_n is li's next value; the RAM's word is
    // the entry when li has taken it). W_LRD: the block's last beat (words 6, 7) is written at the edge that ends W_LDAT, so an entry in it is read in the clock after (the other words were in the RAM before)
    logic [2:0]  li, li_n;
    logic        li0_q;
    logic [63:0] lq;
    logic [15:0] blk;
`ifdef TA_SPILL
    logic        bsp;                           // the record is in the spill pool, outside the game's video memory (entry bit 19; docs/ta-spill.md)
    wire  [10:0] ctag_k = {bsp, blk[15:6]};     // the cache's tag: the record's block, whichever pool
`else
    wire  [9:0]  ctag_k = blk[15:6];
`endif
    localparam int CTW = $bits(ctag_k) + 1;
    logic [2:0]  pend;                          // ENDs whose pass has not ended in the ISP yet
    logic        more_r;
    logic [1:0]  bc;
    logic [1:0]  bs;                            // the plane's word being read: 0, 1, then the colour (lp is its address)
    logic        b_tex, b_uv16;
    wire  [20:0] b_w0 = {param_base + bg_tag[23:21], bg_tag[20:3]};                    // the plane's word address
    wire  [3:0]  b_vs = 4'd3 + {1'b0, bg_tag[26:24]}, b_vn = 4'd2 + {1'b0, bg_tag[2:0]};
    // the colour's word in the plane, in three steps (ISP_BACKGND_T does not change while the plane is read): the
    // vertices skipped, their place from the plane's start (when the first word is in), the texture coordinates' words
    logic [7:0]  b_p, b_m;                      // the product, then the sum, a clock each (the register and the sum were one path)
    logic [20:0] b_a;
    always_ff @(posedge clk) begin b_p <= b_vs * b_vn; b_m <= 8'd6 + b_p; end
    wire  [1:0]  b_k  = (!b_tex ? 8'd0 : b_uv16 ? 8'd1 : 8'd2);
    wire  [31:0] b_w  = lp[2] ? vm_data[63:32] : vm_data[31:0];
    // the region entry's words, relative to the 8-byte-aligned start
    wire  [2:0]  ro = {2'b0, rp[2]};
    wire  [31:0] ctrl = rw[ro], p_opq = rw[ro + 3'd1], p_omv = rw[ro + 3'd2], p_trn = rw[ro + 3'd3];
    wire         no_trn = p_trn[31];
    wire         no_pt  = !type2 || rw[ro + 3'd5][31];                     // the punch-through list (type 2's sixth word)
    wire  [22:0] rp_nx  = rp + (type2 ? 23'd24 : 23'd20);
    // ---- the record cache: 64 sets of two ways, a record is four beats (block RAM, 64 bits x 512); the tags {valid, block} in two small RAMs; swept at the start of a render
    wire  [15:0] cblk = blk;
    wire  [5:0]  cset = cblk[5:0] ^ cblk[11:6];
    logic        cvic;                                  // the way a miss fills
    logic        cway;                                  // the way a hit replays
    logic [5:0]  csw;                                   // the sweep
    logic [63:0] crr;                                   // the way to replace next, a bit a set
    logic [8:0]  cd_ra;
    logic [63:0] cd_q;
    logic [5:0]  ct_ra;
    logic [CTW-1:0] ct0_q, ct1_q;                       // {valid, block[15:6]}: the set is block[5:0] ^ block[11:6], so the low six bits follow from the set and the rest
    wire  [31:0] lq_e = li0_q ? lq[63:32] : lq[31:0];     // the list block's word at li
    wire         cfill = RCACHE && st == W_TDAT && vm_valid;
    wire         ctag_w = RCACHE && st == W_TDAT && vm_valid && vm_last;
    wire         cswp = st == W_SWP;
    gpu_sdpram #(.W(64), .D(512)) u_cd (.clk, .we(cfill), .wa({cvic, cset, bc}), .wd(vm_data), .ra(cd_ra), .q(cd_q));
    gpu_sdpram #(.W(CTW), .D(64)) u_ct0 (.clk, .we(cswp || (ctag_w && !cvic)), .wa(cswp ? csw : cset), .wd(cswp ? '0 : {1'b1, ctag_k}), .ra(ct_ra), .q(ct0_q));
    gpu_sdpram #(.W(CTW), .D(64)) u_ct1 (.clk, .we(cswp || (ctag_w && cvic)), .wa(cswp ? csw : cset), .wd(cswp ? '0 : {1'b1, ctag_k}), .ra(ct_ra), .q(ct1_q));
    wire         chit0 = ct0_q[CTW-1] && ct0_q[CTW-2:0] == ctag_k, chit1 = ct1_q[CTW-1] && ct1_q[CTW-2:0] == ctag_k;
    gpu_sdpram_m #(.W(64), .D(4)) u_lw (.clk, .we(st == W_LDAT && vm_valid), .wa(bc), .wd(vm_data), .ra(li_n[2:1]), .q(lq));
    always_comb begin
        li_n = li;
        if (st == W_LREQ && vm_ready) li_n = lp[4:2];
        else if (st == W_TRI) li_n = li + 1'b1;
        else if (st == W_ENTRY && MODVOL && lq_e[31:30] == 2'b00 && lq_e[16] && !cmd_v && p0_idle) li_n = li + 1'b1;
    end
    always_ff @(posedge clk) begin li <= li_n; li0_q <= li_n[0]; end
    assign vm_req   = st == W_BREQ || st == W_RREQ || st == W_LREQ || st == W_TREQ;                              // (no longer taken back: the entry waits for the buffer before it asks)
    assign vm_burst = st != W_RREQ && st != W_BREQ;
    always_comb begin
        case (st)
            W_BREQ:  vm_addr = lp[22:3];
            W_RREQ:  vm_addr = 20'({rp[22:3]} + 20'(rb));
            W_LREQ:  vm_addr = {lp[22:5], 2'b00};
`ifdef TA_SPILL
            default: vm_addr = {bsp, blk, 4'b0000};        // 128-byte block -> 8-byte units (bit 23: the spill pool)
`else
            default: vm_addr = {blk, 4'b0000};             // 128-byte block -> 8-byte units
`endif
        endcase
    end
    always_ff @(posedge clk) begin
        rec_we <= 1'b0;
        if (rst) begin st <= W_IDLE; cmd_v <= 1'b0; pend <= '0; busy <= 1'b0; end
        else begin
            if (cmd_v && cmd_take) cmd_v <= 1'b0;
            if (done_valid) begin pend <= pend - 1'b1; more_r <= done_more; end
            case (st)
                W_IDLE: if (start) begin rp <= region_base; busy <= 1'b1; rb <= '0; lp <= b_w0; bs <= '0; csw <= '0; st <= RCACHE ? W_SWP : W_BREQ; end
                // the record cache is forgotten (the records are another picture's)
                W_SWP: begin csw <= csw + 1'b1; if (csw == 6'd63) st <= W_BREQ; end
                // the background plane: three words, a single beat each
                W_BREQ: if (vm_ready) st <= W_BDAT;
                W_BDAT: if (vm_valid) begin
                    bs <= bs + 1'b1; st <= W_BREQ;
                    case (bs)
                        2'd0: begin b_tex <= b_w[25]; b_uv16 <= b_w[22]; lp <= lp + 1'b1; b_a <= b_w0 + 21'(b_m); end
                        2'd1: begin bg_bl <= {b_w[20], b_w[31:26]}; lp <= b_a + 21'(b_k); end
                        default: begin bg_col <= b_w; st <= W_RREQ; end
                    endcase
                end
                // the region entry: four single beats from its 8-byte-aligned start
                W_RREQ: if (vm_ready) st <= W_RDAT;
                W_RDAT: if (vm_valid) begin
                    rw[{rb, 1'b0}] <= vm_data[31:0]; rw[{rb, 1'b1}] <= vm_data[63:32];
                    rb <= rb + 1'b1;
                    st <= (rb == 2'd3) ? W_TILE : W_RREQ;
                end
                W_TILE: if (((rs_x && ctrl[7:2] >= 6'd10) || (rs_y && ctrl[12:8] >= 5'd8)) && !ctrl[31]) begin rp <= rp_nx; rb <= '0; st <= W_RREQ; end
                else if (!cmd_v) begin
                    cmd_v <= 1'b1; cmd_op <= 2'd0; cmd_tx <= ctrl[7:2]; cmd_ty <= ctrl[12:8]; last_t <= ctrl[31];
                    cmd_kp <= ctrl[30]; cmd_nf <= ctrl[28] && !ctrl[31];
                    ph <= 2'd0; first_l <= 1'b1; st <= W_PASS;
                end
                W_PASS: if (!cmd_v) begin
                    logic [31:0] p; p = ph == 2'd2 ? p_trn : ph == 2'd1 ? rw[ro + 3'd5] : p_opq;
                    cmd_v <= 1'b1; cmd_op <= 2'd1; cmd_trans <= ph == 2'd2; cmd_pt <= ph == 2'd1; cmd_first <= ph != 2'd0 && first_l;
                    cmd_ps <= type2 ? ctrl[29] : presort;
                    mvl <= 1'b0;
                    if (p[31]) st <= W_END;
                    else begin lp <= p[22:2]; lstart <= p[22:2]; st <= W_LREQ; end
                end
                W_LREQ: if (vm_ready) begin bc <= '0; st <= W_LDAT; end
                W_LDAT: if (vm_valid) begin
                    bc <= bc + 1'b1;
                    if (vm_last) st <= li[2:1] == 2'd3 ? W_LRD : W_ENTRY;
                end
                W_LRD: st <= W_ENTRY;
                W_ENTRY: begin
                    logic [31:0] e; e = lq_e;
`ifdef TA_SPILL
                    bsp <= e[19];                                           // (the entry's pool: bit 19 set = the spill pool; it is only used once blk is)
`endif
                    if (MODVOL && e[31:30] == 2'b00 && e[16]) begin          // a volume's end without a triangle
                        if (!cmd_v && p0_idle) begin     // (cmd_cmp is held for the ISP's P0 until it has taken the triangle: isp_tile HOLDT)
                            cmd_v <= 1'b1; cmd_op <= 2'd2; cmd_mv <= 1'b1; cmd_void <= 1'b1; cmd_cmp <= {1'b0, e[18:17]};
                            lp <= lp + 1'b1;
                            if (li == 3'd7) st <= W_LREQ;
                        end
                    end
                    else if (e[31:30] == 2'b00) begin if (!cmd_v && p0_idle) begin blk <= e[15:0]; bc <= '0; ct_ra <= e[5:0] ^ e[11:6]; st <= RCACHE ? W_LK : W_TREQ; end end     // (the buffer is free before the request goes out and its beats are written)
                    else if (e[31:30] == 2'b10) begin lp <= e[22:2]; st <= W_LREQ; end
                    else if (MODVOL && ph == 2'd0 && !mvl && !p_omv[31] && !cmd_kp) begin mvl <= 1'b1; lp <= p_omv[22:2]; st <= W_LREQ; end
                    else st <= W_END;
                end
                // the record cache: the tags are read (a clock to the RAM), then a hit replays the four beats, a miss reads the record and fills a way
                W_LK: st <= W_LK2;
                W_LK2: begin
                    cway <= chit1; cvic <= crr[cset];
                    cd_ra <= {chit1, cset, 2'd0};
                    st <= (chit0 || chit1) ? W_H0 : W_TREQ;
                end
                W_H0: begin cd_ra <= {cway, cset, 2'd1}; st <= W_H1; end
                W_H1: begin rec_we <= 1'b1; rec_k <= 2'd0; rec_d <= cd_q; cd_ra <= {cway, cset, 2'd2}; st <= W_H2; end
                W_H2: begin rec_we <= 1'b1; rec_k <= 2'd1; rec_d <= cd_q; cd_ra <= {cway, cset, 2'd3}; st <= W_H3; end
                W_H3: begin rec_we <= 1'b1; rec_k <= 2'd2; rec_d <= cd_q; st <= W_H4; end
                W_H4: begin rec_we <= 1'b1; rec_k <= 2'd3; rec_d <= cd_q; cmd_cmp <= cd_q[41:39]; cmd_zwd <= cd_q[42]; st <= W_TRI; end
                W_TREQ: if (vm_ready) st <= W_TDAT;
                W_TDAT: if (vm_valid) begin
                    rec_we <= 1'b1; rec_k <= bc; rec_d <= vm_data; bc <= bc + 1'b1;
                    if (bc == 2'd3) begin cmd_cmp <= vm_data[41:39]; cmd_zwd <= vm_data[42]; end
                    if (vm_last) begin st <= W_TRI; if (RCACHE) crr[cset] <= !cvic; end
                end
                W_TRI: begin
                    cmd_v <= 1'b1; cmd_op <= 2'd2; cmd_mv <= mvl; cmd_void <= 1'b0;
`ifdef TA_SPILL
                    cmd_tag <= {5'd0, bsp, blk, 2'b01};
`else
                    cmd_tag <= {6'd0, blk, 2'b01};
`endif
                    lp <= lp + 1'b1;
                    st <= (li == 3'd7) ? W_LREQ : W_ENTRY;
                end
                W_END: if (!cmd_v) begin
                    // the tile's last pass -- opaque: when the other two lists are empty; punch-through: when the
                    // translucent list is, and no layer is left; translucent: unless more layers
                    logic tl; tl = ph == 2'd2 || (no_trn && (ph == 2'd1 || no_pt));
                    cmd_v <= 1'b1; cmd_op <= 2'd3; cmd_tl <= tl; cmd_fl <= tl && last_t;
                    pend <= pend + 1'b1 - (done_valid ? 1'b1 : 1'b0);
                    first_l <= 1'b1;
                    case (ph)
                        2'd0: if (!no_pt) begin ph <= 2'd1; st <= W_PASS; end
                              else if (!no_trn) begin ph <= 2'd2; st <= W_PASS; end
                              else begin
                                  rp <= rp_nx; rb <= '0;
                                  if (last_t) begin st <= W_IDLE; busy <= 1'b0; end else st <= W_RREQ;
                              end
                        2'd1: st <= W_PTW;
                        default: st <= W_WAIT;
                    endcase
                end
                // translucent: wait for the ISP's answer to this layer
                W_WAIT: if (!cmd_v && pend == 3'd0 && !done_valid) begin
                    if (more_r) begin first_l <= 1'b0; st <= W_PASS; end
                    else begin
                        rp <= rp_nx; rb <= '0;
                        if (last_t) begin st <= W_IDLE; busy <= 1'b0; end else st <= W_RREQ;
                    end
                end
                // punch-through: wait for the layer to be shaded and its alpha answers to be back in the ISP
                W_PTW: if (pt_done) begin
                    if (pt_more) begin first_l <= 1'b0; st <= W_PASS; end
                    else if (!no_trn) begin ph <= 2'd2; st <= W_PASS; end
                    else begin
                        rp <= rp_nx; rb <= '0;
                        if (last_t) begin st <= W_IDLE; busy <= 1'b0; end else st <= W_RREQ;
                    end
                end
                default: st <= W_IDLE;
            endcase
        end
    end
endmodule
