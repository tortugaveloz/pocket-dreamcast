// tsp_tcache (gpu-new, slice T1: NL texels a clock): the TSP's texel cache (docs/gpu.md 5c). Between the texel addressing (tsp_texel) and the shading
// (tsp_shade): a bilinear quad's four texel addresses in (a quad a clock at most), the four texels as ARGB8888 out, in order, with an opaque payload carried
// alongside. The lookup pipeline works on NL texels a clock (NL = 4: the v0.2 design, a quad an issue slot; NL = 2: two slots; NL = 1: four, the quad's texels gathered at
// the end): the TSP is busy a fraction of the render only (docs/gpu-new.md), so the lookups, the ported RAM copies, the decoders and the fill engine's
// miss lists scale with NL. Squashes and replays work as before, per group of NL texels.
//
//   Quads wait in a FIFO (block RAM; in_ready is registered: at least SLACK entries free, so a producer may still push the
//   quads already in its own pipeline). The lookup pipeline never stops: a quad that cannot complete is squashed together
//   with every younger quad, the FIFO's read pointer goes back to it, and it is looked up again once the cause is gone.
//     K0  issue (FIFO read)
//     K1  the four texels' sets -> main tag RAM
//     K2  hit / miss in the main cache (4 KB, 2-way, 32-byte lines, 64 sets; a miss squashes) -> data RAM
//     K3  the 64-bit words: the texel's 32-bit pair, or its index byte / nibble; VQ: the code-book entry's address
//     K4  palette RAM read (4bpp: PALSEL*16 + nibble, 8bpp: PALSEL[5:4]*256 + byte); code-book tags and data read; a
//         register access to the palette in this clock squashes a palette quad (the port is shared)
//     K5  code-book hit / miss (a miss squashes); the texel words to the four decoders (commit: nothing is squashed later)
//     K8  ARGB8888 out, with the payload (read from its FIFO RAM at K7)
//   A fill engine reads the missing lines (only for the oldest quad not yet committed: the oldest always progresses) (bursts of four beats) or code-book entries (single beats, eight bytes) of the
//   squashed quad through the video-memory read channel; the quad is retried after it.
//   Main cache: two copies of the data (true dual port: four reads a clock); per set {round-robin bit, two tags}. Two ways
//   because a quad may need two lines of one set (a row-major texture whose rows wrap): with one way it would evict one
//   for the other forever. Code book (VQ): 256 entries of 8 bytes indexed by the entry's address in 8-byte units
//   (codebook base + index), so the 256 entries of one code book never collide; the entry's four texels in four banks
//   (the texel's place in the 2 x 2 block), which the four texels of a quad always read at distinct places or at the same
//   address. Palette (1024 x 32, PAL_RAM_CTRL's format): two copies, true dual port; the register port writes both
//   (and reads copy 0) through their A ports.
//   Contract: the four texels of a quad lie in at most two distinct lines of any one set; a quad that needed three would
//   never complete (the fill engine would evict one for another forever). The set of a line is its number's low six bits
//   with bit 6 folded into bit 0 (line[5:0] ^ line[6]): with the plain low six bits a row-major texture 1024 texels wide
//   (rows of 2048 bytes, the size of a way) whose base is not on a line boundary put three lines of one set in the quad
//   that wraps in u (the row's last line, the next row's first and its last: lines l, l + 64, l + 128), and four with the
//   wrap in v. Folded, l and l + 64 never share a set and no quad of tsp_texel needs more than two lines of one
//   (sim/gpu/tcache_sets.cpp checks every layout, size, base and wrap exhaustively). The fold is done once, where a quad
//   enters the FIFO (address bit 5 is stored as bit 5 ^ bit 11; the tag is still bits 22:11), and undone for the address
//   of the line's read.
//   VQ textures read code words as 16-bit texels (YUV422 code books are not supported: the texel is its own pair).
`ifndef TC_NL
`define TC_NL 2
`endif
module tsp_tcache #(
    parameter int PW    = 64,                   // payload bits
    parameter int YUV   = 3,                    // tsp_texdec's YUV option
    parameter int SLACK = 32,                   // quads a producer may push after in_ready falls
    parameter int NL    = `TC_NL                    // texels looked up a clock: 4 (a quad a slot, the v0.2 design), 2, or 1
) (
    input  logic        clk,
    input  logic        rst,
    input  logic        inval,                  // forget every line and code-book entry (256 clocks; memory changed)
    // ---- quads
    input  logic        in_valid,
    output logic        in_ready,
    input  logic [22:0] in_addr [4],            // byte addresses (VQ: of the index byte)
    input  logic        in_nib  [4],
    input  logic [1:0]  in_sub  [4],
    input  logic [2:0]  in_fmt,
    input  logic        in_vq,
    input  logic [19:0] in_cbase,               // the texture's base in 8-byte units (VQ: the code book)
    input  logic [5:0]  in_palsel,              // texture control word bits 26:21
    input  logic        in_none,                // no texture: no look-up (the texels are don't-care), kept in order
    input  logic [PW-1:0] in_pay,
    input  logic [1:0]  pal_fmt,
    // ---- palette register port (read data one clock after pal_re)
    input  logic        pal_we,
    input  logic        pal_re,
    input  logic [9:0]  pal_a,
    input  logic [31:0] pal_wd,
    output logic [31:0] pal_q,
    // ---- video memory, read
    output logic        vm_req,
    output logic [22:3] vm_addr,
    output logic        vm_burst,
    output logic        vm_long,                // TC_BLK: the request is a texture block, 16 beats from its 128-byte block's start (dc_vmem)
    input  logic        vm_ready,
    input  logic        vm_valid,
    input  logic [63:0] vm_data,
    input  logic [63:0] vm_dq,                  // vm_data registered (one clock later): the RAMs' write data (the front end's record beat register, shared)
    input  logic        vm_last,
    // ---- texels
    output logic        out_valid,
    output logic [31:0] out_argb [4],
    output logic [PW-1:0] out_pay,
    output logic        idle
);
    localparam int QW = 4 * 23 + 4 + 8 + 3 + 1 + 20 + 6 + 1;    // the FIFO's lookup fields
    localparam int FD = 64;                                 // FIFO depth (quads)
    localparam int NS = 4 / NL;                             // issue slots a quad takes
    localparam int CP = (NL + 1) / 2;                       // RAM copies (two read ports each)
    localparam int LW = (NL > 1) ? $clog2(NL) : 1;          // a lane's index

    // =================================================================================================
    // FIFO: lookup fields and payload in block RAM; wr / fr (free) quad pointers, one wrap bit; rd: the issue pointer, {quad, slot}
    // =================================================================================================
    logic [6:0] wr, fr;
    logic [8:0] rd;                             // {quad pointer (7), slot (2)}
    logic [QW-1:0] fq_d, fq_q;
    always_comb begin
        fq_d = {in_none, in_palsel, in_cbase, in_vq, in_fmt, in_sub[3], in_sub[2], in_sub[1], in_sub[0],
                in_nib[3], in_nib[2], in_nib[1], in_nib[0], in_addr[3], in_addr[2], in_addr[1], in_addr[0]};
        // the set's fold (header): from here on bit 5 of the four addresses is bit 5 ^ bit 11
        for (int k = 0; k < 4; k++) fq_d[23 * k + 5] = in_addr[k][5] ^ in_addr[k][11];
    end
    logic [5:0] p_ra;
    // in_ready is a credit: the producer pushes while it is high and at most SLACK quads after it fell
    gpu_sdpram_m #(.W(QW), .D(FD)) u_fq (.clk, .we(in_valid), .wa(wr[5:0]), .wd(fq_d), .ra(rd[7:2]), .q(fq_q));
    gpu_sdpram_m #(.W(PW), .D(FD)) u_fp (.clk, .we(in_valid), .wa(wr[5:0]), .wd(in_pay), .ra(p_ra), .q(out_pay));
    wire [6:0] used = wr - fr;
    always_ff @(posedge clk) begin
        if (rst) begin wr <= '0; in_ready <= 1'b0; end
        else begin
            if (in_valid) wr <= wr + 1'b1;
`ifndef SYNTHESIS
            if (in_valid && used == 7'(FD)) $error("tsp_tcache: FIFO overflow");
`endif
            in_ready <= (7'(FD) - used) > 7'(SLACK + 1);
        end
    end

    // =================================================================================================
    // RAMs: CP copies, each with two read ports (port A shared with the writes); lane k reads copy k / 2, port k % 2
    // =================================================================================================
    // main tags: per set {rr, v1, t1[11:0], v0, t0[11:0]}
    logic        tg_we;
    logic [5:0]  tg_wa;
    logic [26:0] tg_wd;
    logic [5:0]  tg_ra [4];
    logic [26:0] tg_q [4];
    // main data: {way, set, word}
    logic        dt_we;
    logic [8:0]  dt_wa;
    logic [63:0] dt_wd;
    logic [8:0]  dt_ra [4];
    logic [63:0] dt_q [4];
    // code book: tags {v, E[19:8]} at E[7:0]; data banks by place
    logic        cb_we;
    logic [7:0]  cb_wa;
    logic [12:0] cb_wt;
    logic [63:0] cb_wd;
    logic [7:0]  ct_ra [4];
    logic [12:0] ct_q [4];
    logic [7:0]  cd_ra [4];                     // per bank
    logic [15:0] cd_q [4];
    // palette
    logic [9:0]  pl_ra [4];
    logic [31:0] pl_q [4];
    wire         pal_acc = pal_we || pal_re;
    genvar c;
    generate for (c = 0; c < CP; c++) begin : cp
        gpu_tdpram #(.W(27), .D(64)) u_tag (.clk,
            .we_a(tg_we), .a_a(tg_we ? tg_wa : tg_ra[2*c]), .d_a(tg_wd), .q_a(tg_q[2*c]),
            .we_b(1'b0), .a_b(tg_ra[2*c+1]), .d_b('0), .q_b(tg_q[2*c+1]));
        gpu_tdpram #(.W(64), .D(512)) u_dat (.clk,
            .we_a(dt_we), .a_a(dt_we ? dt_wa : dt_ra[2*c]), .d_a(dt_wd), .q_a(dt_q[2*c]),
            .we_b(1'b0), .a_b(dt_ra[2*c+1]), .d_b('0), .q_b(dt_q[2*c+1]));
        gpu_tdpram #(.W(13), .D(256)) u_ctag (.clk,
            .we_a(cb_we), .a_a(cb_we ? cb_wa : ct_ra[2*c]), .d_a(cb_wt), .q_a(ct_q[2*c]),
            .we_b(1'b0), .a_b(ct_ra[2*c+1]), .d_b('0), .q_b(ct_q[2*c+1]));
        gpu_tdpram #(.W(32), .D(1024)) u_pal (.clk,
            .we_a(pal_we), .a_a(pal_acc ? pal_a : pl_ra[2*c]), .d_a(pal_wd), .q_a(pl_q[2*c]),
            .we_b(1'b0), .a_b(pl_ra[2*c+1]), .d_b('0), .q_b(pl_q[2*c+1]));
    end endgenerate
    // (lanes the design does not have read nothing)
    generate for (c = NL; c < 4; c++) begin : nolane
        if (c >= 2 * CP) begin : unused
            assign tg_q[c] = '0; assign dt_q[c] = '0; assign ct_q[c] = '0; assign pl_q[c] = '0;
        end
    end endgenerate
    assign pal_q = pl_q[0];
    genvar b;
    generate for (b = 0; b < 4; b++) begin : cbank
        gpu_sdpram #(.W(16), .D(256)) u_cd (.clk, .we(cb_we), .wa(cb_wa), .wd(cb_wd[16*b +: 16]), .ra(cd_ra[b]), .q(cd_q[b]));
    end endgenerate

    // =================================================================================================
    // Lookup pipeline
    // =================================================================================================
    logic        busy;                          // the fill engine is working
    logic        mq;                            // a main miss taken: its fill starts next clock (the start registered: tag RAM -> miss -> fill state was a worst path)
    logic        v1, v2, v3, v4, v5, v6, v7, v8;
    logic [8:0]  e1, e2, e3, e4, e5, e6, e7, e8;
    logic        sq2, sq3, sq4, sq5;            // sq3: the K2 miss, acted on a clock later (the group then in K3): tag RAM -> miss -> rd was a worst path
    wire         iss = (rd[8:2] != wr) && !busy;
    wire         sqa = sq3 || sq4 || sq5;
    function automatic logic [8:0] nxt(input logic [8:0] r);
        nxt = (r[1:0] == 2'(NS - 1)) ? {r[8:2] + 7'd1, 2'b00} : {r[8:2], r[1:0] + 2'd1};
    endfunction
    (* keep *) logic [8:0] rd_b;                             // the next issue pointer when neither the K2 nor the K5 squash acts (kept apart: the
    assign rd_b = sq4 ? e4 : iss ? nxt(rd) : rd;             //  squashes come into rd's last level only)
    always_ff @(posedge clk) begin
        if (rst) begin
            rd <= '0; fr <= '0; sq3 <= 1'b0;
            {v1, v2, v3, v4, v5, v6, v7, v8} <= '0;
        end else begin
            // (sq2 and sq5 come from the tag RAMs' outputs, the rest is early: rd_b is formed apart and each bit is one LUT after them)
            if (sq5)               rd <= e5;
            else if (sq3 && !sq4)  rd <= e3;
            else                   rd <= rd_b;
            // (a K2 miss of a group an older squash removes now is not taken)
            sq3 <= sq2 && !sqa;
            v1 <= iss && !sqa;  v2 <= v1 && !sqa;  v3 <= v2 && !sqa;
            v4 <= v3 && !sqa;  v5 <= v4 && !sq4 && !sq5;
            v6 <= v5 && !sq5;  v7 <= v6;  v8 <= v7;
            if (v8 && e8[1:0] == 2'(NS - 1)) fr <= fr + 1'b1;
        end
        e1 <= rd; e2 <= e1; e3 <= e2; e4 <= e3; e5 <= e4; e6 <= e5; e7 <= e6; e8 <= e7;
    end
    assign p_ra = e7[7:2];
    assign out_valid = v8 && e8[1:0] == 2'(NS - 1);

    // ---- K1: the group's fields (of the quad's entry); main tag read
    logic [22:0] a1q [4];
    logic        n1q [4];
    logic [1:0]  s1q [4];
    logic [22:0] a1 [4];
    logic        n1 [4];
    logic [1:0]  s1 [4];
    logic [2:0]  f1;
    logic        q1;
    logic [19:0] cb1;
    logic [5:0]  ps1;
    logic        x1, x2, x3, x4, x5;            // no texture
    always_comb begin
        {x1, ps1, cb1, q1, f1, s1q[3], s1q[2], s1q[1], s1q[0], n1q[3], n1q[2], n1q[1], n1q[0], a1q[3], a1q[2], a1q[1], a1q[0]} = fq_q;
        for (int k = 0; k < 4; k++) begin
            logic [1:0] t;
            t = 2'(e1[1:0] * 2'(NL) + 2'(k % NL));
            a1[k] = a1q[t]; n1[k] = n1q[t]; s1[k] = s1q[t];
            tg_ra[k] = a1[k][10:5];
        end
    end
    logic [22:0] a2 [4];
    logic        n2 [4];
    logic [1:0]  s2 [4];
    logic [2:0]  f2;
    logic        q2;
    logic [19:0] cb2;
    logic [5:0]  ps2;
    always_ff @(posedge clk) begin a2 <= a1; n2 <= n1; s2 <= s1; f2 <= f1; q2 <= q1; cb2 <= cb1; ps2 <= ps1; x2 <= x1; end

    // ---- K2: main hit / miss; data read
    logic        hit2 [4], way2 [4];
    // (each texel's miss formed on its own from the tag RAM's word, kept apart from the data address's way select: the area technique had put
    //  the miss behind the way select, tags -> dt_ra -> hit -> squash -> rd was a worst path)
    (* keep *) logic [3:0] mk2;
    always_comb for (int k = 0; k < 4; k++)
        mk2[k] = (k < NL) && !((tg_q[k][12] && tg_q[k][11:0] == a2[k][22:11]) || (tg_q[k][25] && tg_q[k][24:13] == a2[k][22:11]));
    always_comb begin
        sq2 = v2 && !x2 && (|mk2);
        for (int k = 0; k < 4; k++) begin
            logic h0, h1;
            h0 = tg_q[k][12] && tg_q[k][11:0] == a2[k][22:11];
            h1 = tg_q[k][25] && tg_q[k][24:13] == a2[k][22:11];
            hit2[k] = h0 || h1; way2[k] = h1;
            dt_ra[k] = {h1, a2[k][10:5], a2[k][4:3]};
        end
    end
    logic [2:0]  lo3 [4];
    logic        n3 [4];
    logic [1:0]  s3 [4];
    logic [2:0]  f3;
    logic        q3;
    logic [19:0] cb3;
    logic [11:0] cbp3;                          // cb3[19:8] + 1, formed a stage ahead: the code-book address is then an 8-bit add and a select
    logic [5:0]  ps3;
    logic        m3q, m3p4, m3p8, m3h;                  // the K3 format as one-hot flags (registered with f3 / q3): the select of w4 is an AND-OR
    always_ff @(posedge clk) begin
        for (int k = 0; k < 4; k++) lo3[k] <= a2[k][2:0];
        n3 <= n2; s3 <= s2; f3 <= f2; q3 <= q2 && !x2; cb3 <= cb2; cbp3 <= cb2[19:8] + 12'd1;
        m3q <= q2 && !x2; m3p4 <= !(q2 && !x2) && f2 == 3'd5; m3p8 <= !(q2 && !x2) && f2 == 3'd6; m3h <= !(q2 && !x2) && f2 != 3'd5 && f2 != 3'd6; ps3 <= ps2; x3 <= x2;
    end

    // ---- K3: select from the words
    logic [31:0] w4 [4];                        // 16-bit formats: the pair; palette: the index; VQ: the entry's address
    logic        o4 [4];
    logic [1:0]  s4 [4];
    logic [2:0]  f4;
    logic        q4, pq4;
    logic [7:0]  cbl4;                          // VQ: the code book's base bits 7:0, and bits 19:8 + 1 (K4's add)
    logic [11:0] cbp4;
    always_ff @(posedge clk) begin
        for (int k = 0; k < NL; k++) begin
            logic [31:0] h; logic [7:0] by; logic [3:0] nb;
            h  = lo3[k][2] ? dt_q[k][63:32] : dt_q[k][31:0];
            by = dt_q[k][8*lo3[k] +: 8];
            nb = n3[k] ? by[7:4] : by[3:0];
            // VQ: {the code book's base bits 19:8, the index byte}; the sum (cb3 + by) is made in K4, from registers (the data RAM's word ->
            // the byte -> the add -> w4 was a worst path)
            w4[k] <= ({32{m3q}}  & 32'({cb3[19:8], by}))
                   | ({32{m3p4}} & 32'({ps3, nb}))
                   | ({32{m3p8}} & 32'({ps3[5:4], by}))
                   | ({32{m3h}}  & h);
            o4[k] <= lo3[k][1];
        end
        s4 <= s3; f4 <= f3; q4 <= q3; pq4 <= !x3 && !q3 && (f3 == 3'd5 || f3 == 3'd6);
        cbl4 <= cb3[7:0]; cbp4 <= cbp3;
    end
    // K4: the code-book entry's address (VQ): base + index byte; else the word as it is
    logic [31:0] ve4 [4];
    always_comb for (int k = 0; k < NL; k++) begin
        logic [8:0] ls;
        ls = 9'(w4[k][7:0]) + 9'(q4 ? cbl4 : 8'd0);
        ve4[k] = {w4[k][31:20], (q4 && ls[8]) ? cbp4 : w4[k][19:8], ls[7:0]};
    end

    // ---- K4: palette and code-book reads
    always_comb begin
        for (int k = 0; k < 4; k++) begin pl_ra[k] = (k < NL) ? w4[k][9:0] : '0; ct_ra[k] = (k < NL) ? ve4[k][7:0] : '0; cd_ra[k] = '0; end
        for (int k = 0; k < NL; k++) cd_ra[s4[k]] = ve4[k][7:0];
        sq4 = v4 && pq4 && pal_acc;
    end
    logic [31:0] w5 [4];
    logic        o5 [4];
    logic [1:0]  s5 [4];
    logic [2:0]  f5;
    logic        q5, pq5;
    always_ff @(posedge clk) begin for (int k = 0; k < NL; k++) begin w5[k] <= ve4[k]; o5[k] <= o4[k]; end s5 <= s4; f5 <= f4; q5 <= q4; pq5 <= pq4; end

    // ---- K5: code-book hit; the decoders' inputs
    logic [15:0] t16 [4], p16 [4];
    logic        odd [4];
    always_comb begin
        sq5 = 1'b0;
        for (int k = 0; k < 4; k++) begin
            t16[k] = '0; p16[k] = '0; odd[k] = 1'b0;
            if (k < NL) begin
                if (q5 && !(ct_q[k][12] && ct_q[k][11:0] == w5[k][19:8])) sq5 = v5;
                if (q5) begin t16[k] = cd_q[s5[k]]; p16[k] = cd_q[s5[k]]; odd[k] = 1'b0; end
                else begin
                    t16[k] = o5[k] ? w5[k][31:16] : w5[k][15:0];
                    p16[k] = o5[k] ? w5[k][15:0] : w5[k][31:16];
                    odd[k] = o5[k];
                end
            end
        end
    end
    logic [31:0] dec_argb [4];
    genvar t;
    generate for (t = 0; t < NL; t++) begin : dec
        tsp_texdec #(.YUV(YUV)) u_dec (.clk, .fmt(q5 ? (f5 == 3'd5 || f5 == 3'd6 ? 3'd0 : f5) : f5), .pal_fmt,
                                       .t16(t16[t]), .p16(p16[t]), .odd(odd[t]), .pal(pl_q[t]), .argb(dec_argb[t]));
    end endgenerate
    // the quad's texels gathered (the first NS - 1 slots' are kept; a squashed group is issued again before the ones after it)
    logic [31:0] gt [4];
    always_ff @(posedge clk) if (v8) for (int s = 0; s < NS - 1; s++) if (e8[1:0] == 2'(s)) for (int j = 0; j < NL; j++) gt[s * NL + j] <= dec_argb[j];
    always_comb for (int k = 0; k < 4; k++) out_argb[k] = (k >= (NS - 1) * NL) ? dec_argb[k - (NS - 1) * NL] : gt[k];

    // =================================================================================================
    // Fill engine
    // =================================================================================================
    typedef enum logic [3:0] {F_IDLE, F_MREQ, F_MDAT, F_CREQ, F_CDAT, F_SWEEP, F_BCHK, F_BCPY} fst_t;
    // TC_BLK (the 240p build): a block buffer of eight 128-byte blocks (four lines each) beside the main cache. A main miss first looks there
    // (F_BCHK, registered): a hit copies the line's four beats into the data RAM (F_BCPY, about 5 clocks); a miss reads the whole block in
    // one long read (two jobs of 16 words in dc_vmem instead of two of 4 a line) into the buffer's next entry, the line's own beats going to
    // the data RAM as they pass. The textures of a picture are read about once each and the lines of a block mostly all (SF3 3rd Strike:
    // 9774 line fills of 7996 lines in 2229 blocks), so most fills become copies. Cleared with the cache (inval).
    localparam int BBN = 8;
    localparam int BBL = $clog2(BBN);
    logic [15:0] bb_tag [BBN];
    logic [BBN-1:0] bb_v;
    logic [BBL-1:0] bb_rr, bb_e;
    logic        bb_hit;
    logic [63:0] bb_ram [BBN*16];
    logic        bb_we;
    logic [BBL+3:0] bb_wa, bb_ra;
    logic [63:0] bb_q;
    logic [3:0]  lbeat;                         // a block's beat (the long read)
    logic [2:0]  bc2;                           // the copy's step
    always_ff @(posedge clk) begin
        if (bb_we) bb_ram[bb_wa] <= dt_wd;       // the data RAM's write register carries the block's beats too (it is loaded with every beat of a block read: no register of its own)
        bb_q <= bb_ram[bb_ra];
    end
    // the RAMs' write data: the beat registered every clock with no enable (the write enable is registered with it), the front end's record beat register
    // (tsp_front pd_q) shared: no register of its own here (TC_BLK: dt_wd also carries the block buffer's beats)
`ifndef TC_BLK
    assign dt_wd = vm_dq;
`endif
    assign cb_wd = vm_dq;
    logic [7:0]  swc;
    fst_t        fs;
    // an older group in K3-K5 that a later stage may still squash (a code-book or palette texel: sq5, sq4): a fill for a younger group could evict a line of it and
    // the two would then replace each other's lines forever; the plain groups in K3-K5 are committed and need no waiting for (the fill's first beat is 30 clocks away)
    wire         older_sq = (v3 && (q3 || m3p4 || m3p8)) || (v4 && (q4 || pq4)) || (v5 && (q5 || pq5));
    logic [NL-1:0] mm;                          // main: texels whose line is still to be filled
    logic [17:0] ml [NL];                       // their lines (address bits 22:5, bit 5 folded)
    logic [26:0] mw [NL];                       // their sets' tag words
    logic        hv [NL], hw [NL];              // the texels that hit at the miss (K2), and on which way
    logic [LW-1:0] fk, fkc;                     // the texel being served (main, code book)
    logic [NL-1:0] mm2, cbm5;                   // the misses at K2 and K5
    always_comb for (int k = 0; k < NL; k++) begin
        mm2[k] = !hit2[k]; cbm5[k] = !(ct_q[k][12] && ct_q[k][11:0] == w5[k][19:8]);
    end
    logic        fway;
    logic [1:0]  beat;
    logic [NL-1:0] cm;                          // code book: texels whose entry is still to be read
    logic [NL-1:0] mnx, cnx, mset;              // made while the request waits: the masks after it, the line's set
    logic [19:0] ce [NL];
    // the lowest texel still to be served
    function automatic logic [LW-1:0] first(input logic [NL-1:0] m);
        first = '0;
        for (int i = NL - 1; i >= 0; i--) if (m[i]) first = LW'(i);
    endfunction
    logic [NL-1:0] same;                        // the texels whose line is in the set of the line being filled
    logic        av_f, avw_f;
    always_comb begin
        av_f = 1'b0; avw_f = 1'b0;
        for (int j = 0; j < NL; j++) begin
            same[j] = ml[j][5:0] == ml[fk][5:0];
            if (hv[j] && same[j]) begin av_f = 1'b1; avw_f = hw[j]; end
        end
    end
    always_comb begin
`ifdef TC_BLK
        vm_req   = (fs == F_MREQ && !bb_hit) || fs == F_CREQ;
        vm_long  = fs == F_MREQ;
        vm_addr  = fs == F_MREQ ? {ml[fk][17:2], 4'b0000} : ce[fkc];          // the block's start (the fold is in line bit 0, not in the block's number)
`else
        vm_req   = fs == F_MREQ || fs == F_CREQ || mq;      // (mq: the request of a main fill already in the clock the miss was registered)
        vm_long  = 1'b0;
        vm_addr  = (fs == F_MREQ || mq) ? {ml[fk][17:1], ml[fk][0] ^ ml[fk][6], 2'b00} : ce[fkc];   // the fold undone
`endif
        vm_burst = fs == F_MREQ || mq;
    end
    always_ff @(posedge clk) begin
        tg_we <= 1'b0; dt_we <= 1'b0; cb_we <= 1'b0; bb_we <= 1'b0;
        if (rst) begin fs <= F_IDLE; busy <= 1'b0; mq <= 1'b0; bb_v <= '0; bb_rr <= '0; bb_hit <= 1'b0; end
        else case (fs)
            F_IDLE: begin
                // the misses' details are loaded every clock (no enable from the tag compare) until a main miss is taken; a miss starts the fill
                if (!mq) begin
                    for (int k = 0; k < NL; k++) begin
                        ce[k] <= w5[k][19:0]; cm[k] <= !(ct_q[k][12] && ct_q[k][11:0] == w5[k][19:8]);
                        ml[k] <= a2[k][22:5]; mw[k] <= tg_q[k]; mm[k] <= !hit2[k];
                        hv[k] <= hit2[k]; hw[k] <= way2[k];
                    end
                    fkc <= first(cbm5); fk <= first(mm2);
                end
                // (the clock after a main miss: no older group is in K3-K5, so no code-book miss can come; the fill as it would have started)
`ifdef TC_BLK
                if (mq) begin mq <= 1'b0; fs <= F_BCHK; end
`else
                if (mq) begin
                    // the fill's first clock is this one (it is F_MREQ's): the way, the masks; the request goes out now, the data wait follows when it was taken
                    mq <= 1'b0;
                    fway <= av_f ? !avw_f : !mw[fk][12] ? 1'b0 : !mw[fk][25] ? 1'b1 : mw[fk][26];
                    beat <= '0;
                    for (int j = 0; j < NL; j++) begin
                        mset[j] <= same[j];
                        mnx[j]  <= mm[j] && ml[j] != ml[fk];
                    end
                    fs <= vm_ready ? F_MDAT : F_MREQ;
                end
`endif
                else if (inval) begin fs <= F_SWEEP; busy <= 1'b1; swc <= '0; end
                else if (sq5) begin fs <= F_CREQ; busy <= 1'b1; end
                // not while an older group that can still be squashed is in K3-K5 (older_sq)
                else if (sq2 && !older_sq) begin mq <= 1'b1; busy <= 1'b1; end
            end
            F_MREQ: begin
                // the way: not the one another texel of the group hits on; else an invalid one, else the round-robin bit's
                // (av: another texel of the group hits in this line's set, on way avw -- the last such texel's)
                fway <= av_f ? !avw_f : !mw[fk][12] ? 1'b0 : !mw[fk][25] ? 1'b1 : mw[fk][26];
                beat <= '0;
                // what is left after this line, and the texels of its set: ready before the last beat
                for (int j = 0; j < NL; j++) begin
                    mset[j] <= same[j];
                    mnx[j]  <= mm[j] && ml[j] != ml[fk];
                end
`ifdef TC_BLK
                lbeat <= '0;
                if (bb_hit) begin bb_ra <= {bb_e, ml[fk][1], ml[fk][0] ^ ml[fk][6], 2'd0}; bc2 <= '0; fs <= F_BCPY; end
                else if (vm_ready) fs <= F_MDAT;
            end
            F_BCHK: begin
                logic h; logic [BBL-1:0] he;
                h = 1'b0; he = bb_rr;
                for (int e = 0; e < BBN; e++) if (bb_v[e] && bb_tag[e] == ml[fk][17:2]) begin h = 1'b1; he = BBL'(e); end
                bb_hit <= h; bb_e <= he; fs <= F_MREQ;
            end
            F_BCPY: begin
                // the line's beats from the block buffer: bb_q holds beat bc2 - 1 (the RAM answers a clock after bb_ra)
                bb_ra <= {bb_e, ml[fk][1], ml[fk][0] ^ ml[fk][6], 2'(bc2 + 3'd1)};
                bc2 <= bc2 + 3'd1;
                if (bc2 != 3'd0) begin dt_we <= 1'b1; dt_wa <= {fway, ml[fk][5:0], 2'(bc2 - 3'd1)}; dt_wd <= bb_q; end
                if (bc2 == 3'd4) begin
                    logic [26:0] nw;
                    nw = mw[fk];
                    if (fway) nw[25:13] = {1'b1, ml[fk][17:6]}; else nw[12:0] = {1'b1, ml[fk][17:6]};
                    nw[26] = !fway;
                    tg_we <= 1'b1; tg_wa <= ml[fk][5:0]; tg_wd <= nw;
                    for (int j = 0; j < NL; j++) if (mset[j]) mw[j] <= nw;
                    mm <= mnx; fk <= first(mnx);
                    if (mnx == 0) begin fs <= F_IDLE; busy <= 1'b0; end else fs <= F_BCHK;
                end
            end
`else
                if (vm_ready) fs <= F_MDAT;
            end
`endif
            F_MDAT: if (vm_valid) begin
`ifdef TC_BLK
                // the block's 16 beats into the buffer's entry; the line's own four into the data RAM as they pass
                bb_we <= 1'b1; bb_wa <= {bb_e, lbeat}; dt_wd <= vm_data;
                lbeat <= lbeat + 4'd1;
                if (lbeat[3:2] == {ml[fk][1], ml[fk][0] ^ ml[fk][6]}) begin dt_we <= 1'b1; dt_wa <= {fway, ml[fk][5:0], lbeat[1:0]}; end
                if (vm_last) begin bb_tag[bb_e] <= ml[fk][17:2]; bb_v[bb_e] <= 1'b1; bb_rr <= (bb_rr == BBL'(BBN - 1)) ? '0 : bb_rr + 1'b1; end
`else
                dt_we <= 1'b1; dt_wa <= {fway, ml[fk][5:0], beat};
`endif
                beat <= beat + 1'b1;
                if (vm_last) begin
                    logic [26:0] nw;
                    nw = mw[fk];
                    if (fway) nw[25:13] = {1'b1, ml[fk][17:6]}; else nw[12:0] = {1'b1, ml[fk][17:6]};
                    nw[26] = !fway;
                    tg_we <= 1'b1; tg_wa <= ml[fk][5:0]; tg_wd <= nw;
                    for (int j = 0; j < NL; j++) if (mset[j]) mw[j] <= nw;
                    mm <= mnx; fk <= first(mnx);
`ifdef TC_BLK
                    if (mnx == 0) begin fs <= F_IDLE; busy <= 1'b0; end else fs <= F_BCHK;
`else
                    if (mnx == 0) begin fs <= F_IDLE; busy <= 1'b0; end else fs <= F_MREQ;
`endif
                end
            end
            F_CREQ: begin
                for (int j = 0; j < NL; j++) cnx[j] <= cm[j] && ce[j] != ce[fkc];     // what is left after this entry
                if (vm_ready) fs <= F_CDAT;
            end
            F_CDAT: if (vm_valid) begin
                cb_we <= 1'b1; cb_wa <= ce[fkc][7:0]; cb_wt <= {1'b1, ce[fkc][19:8]};
                cm <= cnx; fkc <= first(cnx);
                if (cnx == 0) begin fs <= F_IDLE; busy <= 1'b0; end else fs <= F_CREQ;
            end
            F_SWEEP: begin
                bb_v <= '0;
                tg_we <= 1'b1; tg_wa <= swc[5:0]; tg_wd <= '0;
                cb_we <= 1'b1; cb_wa <= swc; cb_wt <= '0;
                swc <= swc + 1'b1;
                if (swc == 8'd255) begin fs <= F_IDLE; busy <= 1'b0; end
            end
            default: fs <= F_IDLE;
        endcase
    end
`ifndef SYNTHESIS
    // the fill's way, as the version before made it (per texel of the group, registered while the engine is idle: a texel's `av` /
    // `avw` is that another texel of the group hits in its set, on the way of the last such texel): the simulation checks
    // that the selected texel's answer is the one made from the registered hits now
    logic av_o [NL], avw_o [NL];
    always_ff @(posedge clk) if (fs == F_IDLE && !mq) begin
        for (int k = 0; k < NL; k++) begin
            av_o[k] = 1'b0; avw_o[k] = 1'b0;
            for (int j = 0; j < NL; j++)
                if (hit2[j] && a2[j][10:5] == a2[k][10:5]) begin av_o[k] = 1'b1; avw_o[k] = way2[j]; end
        end
    end
    always_ff @(posedge clk) if (!rst && fs == F_MREQ && (av_o[fk] != av_f || (av_f && avw_o[fk] != avw_f)))
        $error("tsp_tcache: the fill's way differs from the registered form");
`endif
    assign idle = wr == fr && !busy && fs == F_IDLE && !{v1, v2, v3, v4, v5, v6, v7, v8};
endmodule
