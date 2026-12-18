// gpu_ta: the tile accelerator (docs/gpu.md 5f). Takes the parameter stream written to the TA FIFO area (32-byte
// parameters, 64-bit beats), assembles strips, sprites and modifier volumes into triangles, computes each triangle's
// record (ISP part 32 bytes, TSP part 96 bytes; the private formats of docs/gpu.md 5d) and writes it to video memory at
// TA_ISP_BASE upwards, and appends the record's block number to the object list of every tile the triangle touches
// (object pointer blocks at TA_OL_BASE, list-major; new blocks from TA_NEXT_OPB_INIT). sim/gpu/ta_model.h is the
// specification, bit for bit.
//
// The arithmetic is one sequential datapath: a scratch RAM of 128 words of 36 bits ({exponent 9, mantissa 27}, or a raw
// word) read on four ports, P = (a - b) * (c - d) on one 27 x 27 multiplier, a 56-bit accumulator, and a normaliser or a
// rounding shift with saturation that writes the result back; a serial divider gives the reciprocal of the triangle's
// determinant. A micro-program (tools/gen_ta_ucode.py -> gpu_ta_pkg.sv) issues one operation a clock; a result is
// readable TA_DEP clocks after its operation.
module gpu_ta import gpu_ta_pkg::*; #(
    parameter int SP_BITS = 15,                 // TA_SPILL: the spill pool of a picture holds 2^SP_BITS records of 128 bytes (15: 32,768 = 4 MiB, the most the record index holds; the unit-test bench builds it with fewer, to fill it)
    parameter int SP_RES  = 4,                  // TA_SPILL, shared pool: the blocks the lists keep when the records go to the spill pool, in 256s (4: 1,024 blocks = 128 KB)
    parameter bit MODVOL = 1'b1                 // 0: no modifier volumes (gpu_top MODVOL): their lists are taken as lists of no blocks (TA_ALLOC_CTRL 0): the
                                                // parameters are read and dropped, nothing is written, the list's end interrupt is raised
) (
    input  logic        clk,
    input  logic        rst,
    // registers (already cut to the 8 MiB)
    input  logic [20:0] r_ol_base,              // TA_OL_BASE in words
    input  logic [20:0] r_ol_limit,             // TA_OL_LIMIT in words
    input  logic [22:0] r_isp_base,             // TA_ISP_BASE
    input  logic [16:0] r_isp_limit,            // TA_ISP_LIMIT in 128-byte blocks
    input  logic [20:0] r_next_opb_init,        // TA_NEXT_OPB_INIT in words
    input  logic [5:0]  r_clip_x,               // TA_GLOB_TILE_CLIP: the last tile column and row
    input  logic [3:0]  r_clip_y,
    input  logic [9:0]  r_alloc,                // TA_ALLOC_CTRL: two bits a list (0 none, 1 8 words, 2 16, 3 32)
    input  logic        r_alloc_down,           // TA_ALLOC_CTRL bit 20: new blocks downwards
    input  logic        rs_x,                   // (the 240p build): the picture is drawn at half its width / height (gpu_top): the vertices' x / y
    input  logic        rs_y,                   // are halved as they come in (and the user clip's tiles), the rest follows from them
    input  logic        list_init,              // a write of bit 31 to TA_LIST_INIT
    input  logic        list_cont,              // TA_LIST_CONT
    output logic [20:0] next_opb,               // TA_NEXT_OPB in words
    output logic [16:0] itp,                    // TA_ITP_CURRENT in 128-byte blocks
    // the parameter stream
    input  logic        ta_valid,
    output logic        ta_ready,
    input  logic [63:0] ta_data,
    // video memory, write
    output logic        vm_req,
    output logic [23:3] vm_addr,
    output logic [63:0] vm_data,
    output logic [7:0]  vm_be,
    output logic        vm_burst,
    output logic        vm_last,
    output logic        vm_long,                // the burst is a whole record: 16 beats from its 128-byte block's start, one job of dc_vmem
    input  logic        vm_ready,
    output logic [4:0]  irq_list_end,
    output logic        busy,
    output logic [7:0]  dbg                     // observation: {state, a half word pending, packet done, drained, vertex done}
);
    localparam int F_X = 0, F_Y = 1, F_Z = 2, F_U = 3, F_V = 4, F_BASE = 5, F_OFF = 6, F_ZB = 7;

    // ---------------------------------------------------------------- parser state
    logic        list_open;
    logic [2:0]  list;
    logic [1:0]  g_uc, g_ct, i_cull;            // the last global parameter's bits
    logic        g_vol, g_shd, g_tex, g_off, g_gour, g_uv16, i_zwd, is_sprite;
    logic [2:0]  i_cmp;
    logic [31:0] tsp, tex;
    logic [5:0]  ucx0, ucx1;
    logic [3:0]  ucy0, ucy1;
    logic [1:0]  vslot, nvc;                    // the incoming vertex's slot; vertices of the strip so far (saturating)
    logic        par;
    wire         mv_list_p = list_open && (list == 3'd1 || list == 3'd3);       // a volume list: the parameters' sizes
    wire         mv_list = MODVOL && mv_list_p;                                  // its triangles are made
    wire  [1:0]  opb_code = r_alloc[2 * list +: 2];
    logic [5:0]  opb_n;                         // registered: a clock after the list is chosen (M_OPEN0 comes before any use)
    always_ff @(posedge clk) opb_n <= (opb_code == 0 || (!MODVOL && (list == 3'd1 || list == 3'd3))) ? 6'd0 : (6'd4 << opb_code);

    // ---------------------------------------------------------------- input: a word a clock into the scratch RAM
    typedef enum logic [3:0] { M_IN, M_GO, M_OPEN0, M_OPEN1, M_OPEN2, M_PROG, M_PWAIT, M_TRI, M_TWAIT, M_EMIT, M_EWAIT, M_BIN, M_NEXT, M_CLOSE } mst_t;
    mst_t        mst;
    logic [2:0]  bcnt;                          // beats of the parameter taken
    logic        hi_pend, p64, pk_done;
    logic [31:0] hi_word;
    logic [2:0]  c_pt;                          // the parameter being taken
    logic        c_eos, c_gok, c_gtsp, c_sv, c_first;
    logic [2:0]  c_list;
    logic        drained, seq_vdone, seq_reset;
    wire  [31:0] w0 = ta_data[31:0];
    wire  [2:0]  w0_pt = w0[31:29], w0_list = w0[26:24];
    wire         w0_mv = list_open ? mv_list_p : (w0_list == 3'd1 || w0_list == 3'd3);
    wire         w0_64 = w0_pt == 3'd4 ? (!w0_mv && w0[5:4] == 2'd2 && ((w0[3] && w0[2]) || w0[6])) :
                         w0_pt == 3'd7 ? (mv_list_p || is_sprite || (g_tex && (g_ct == 2'd1 || g_vol))) : 1'b0;
    assign dbg = {mst, hi_pend, pk_done, drained, seq_vdone};
    // A strip's next vertex parameter may come in while the triangle before it is entered in the tiles' lists (ovl: binning does
    // not read the scratch RAM nor the state a vertex parameter sets; the strip's bookkeeping was done when the record ended).
    logic        ovl;
    logic        bin_act;                       // (TA_BINOV) the lists' entries of a strip's triangle are made by the binning engine on its own while the sequencer goes on (0 otherwise)
    wire         bin_blk;                       // (TA_BINOV) a parameter that is not a vertex waits for the engine (a list's start or end, a global parameter use the tile table and the clip)
`ifdef TA_STREAM
    // TA_STREAM: a vertex parameter's programs start while its words are still coming in (each program waits for the words it reads, pneed), the
    // continuation beats of a packet go in whenever the scratch RAM's write port is free (the datapath's write of the clock and the next one is known
    // from stage 7), not when the whole pipeline has drained; only a packet's first beat waits for `drained`
    logic        strm_act, wp_ok, pk_consume;               // a streamed packet is being processed (its words may still come); no write of the datapath in this clock or the next
    wire         in_ok = mst == M_IN || bcnt != 3'd0 || (ovl && (mst == M_BIN || mst == M_NEXT) && (bcnt != 3'd0 || ta_data[31:29] == 3'd7));
    logic        di_ok;                         // no program running or issuing, no record's beat in the pipeline (the pipeline's results are not waited for: a vertex's words go to other places)
    wire         first_ok = ta_data[31:29] == 3'd7 ? di_ok && wp_ok : drained;
    assign ta_ready = in_ok && !hi_pend && !pk_done && !bin_blk && (bcnt != 3'd0 ? wp_ok : first_ok) && !seq_vdone && !seq_reset && !list_init && !list_cont;
`else
    wire         in_ok = mst == M_IN || (ovl && (mst == M_BIN || mst == M_NEXT) && (bcnt != 3'd0 || ta_data[31:29] == 3'd7));
    assign ta_ready = in_ok && !hi_pend && !pk_done && !bin_blk && drained && !seq_vdone && !seq_reset && !list_init && !list_cont;
`endif
    wire         beat = ta_valid && ta_ready;
    wire         first = beat && bcnt == 3'd0;
    wire  [3:0]  widx = hi_pend ? {bcnt - 3'd1, 1'b1} : {bcnt, 1'b0};      // the word being written
    wire  [31:0] wword = hi_pend ? hi_word : ta_data[31:0];
    wire         in_v = beat || hi_pend;
    wire         c_vtx = c_pt == 3'd7;
`ifdef TA_STREAM
    logic [4:0]  wn;                            // the words of the packet in the scratch RAM (word 0, decoded, counts): written in the clocks before this one
    always_ff @(posedge clk) begin
        if (beat) wn <= bcnt == 3'd0 ? 5'd1 : wn + 5'd1;
        else if (hi_pend) wn <= wn + 5'd1;
    end
`endif
    wire  [2:0]  cw = (!g_tex && g_vol) ? 3'd4 : 3'd6;
    logic        in_we;
    logic [6:0]  in_wa;
    always_comb begin
        in_we = in_v && !(beat && bcnt == 3'd0);            // word 0 is decoded, not stored
        in_wa = {3'b010, widx};
        if (c_vtx && c_sv) begin
            if (widx == 4'd3) in_wa = {2'b00, 2'd0, 3'(F_Z)};
            if (widx == 4'd6) in_wa = {2'b00, 2'd1, 3'(F_Z)};
            if (widx == 4'd9) in_wa = {2'b00, 2'd2, 3'(F_Z)};
        end else if (c_vtx) begin
            if (widx == 4'd3) in_wa = {2'b00, vslot, 3'(F_Z)};
            if (g_ct == 2'd0 && widx == {1'b0, cw}) in_wa = {2'b00, vslot, 3'(F_BASE)};
            if (g_ct == 2'd0 && widx == 4'd7) in_wa = {2'b00, vslot, 3'(F_OFF)};
        end else if (c_pt == 3'd5 && c_gtsp) begin
            if (widx == 4'd4) in_wa = SR_SB;
            if (widx == 4'd5) in_wa = SR_SO;
        end
    end
    always_ff @(posedge clk) begin
`ifdef TA_STREAM
        if (mst == M_IN || pk_consume) pk_done <= 1'b0;             // (held until the sequencer is back for it: a parameter taken while binning; a streamed packet's: when its processing is done)
`else
        if (mst == M_IN) pk_done <= 1'b0;             // (held until the sequencer is back for it: a parameter taken while binning)
`endif
        if (beat) begin
            hi_pend <= 1'b1; hi_word <= ta_data[63:32]; bcnt <= bcnt + 3'd1;
            if (bcnt == 3'd0) begin
                c_pt <= w0_pt; c_eos <= w0[28]; c_list <= w0_list; p64 <= w0_64;
                c_sv <= mv_list || is_sprite;
                c_gok <= (w0_pt == 3'd4 || w0_pt == 3'd5) && (list_open || w0_list <= 3'd4);
                c_gtsp <= (w0_pt == 3'd4 || w0_pt == 3'd5) && (list_open || w0_list <= 3'd4) && !w0_mv;
                if ((w0_pt == 3'd4 || w0_pt == 3'd5) && (list_open || w0_list <= 3'd4)) begin
                    g_uc <= w0[17:16]; g_shd <= w0[7]; g_vol <= w0[6]; g_ct <= w0[5:4]; g_tex <= w0[3]; g_off <= w0[2]; g_gour <= w0[1]; g_uv16 <= w0[0];
                    is_sprite <= w0_pt == 3'd5 && !w0_mv; nvc <= '0; vslot <= '0; par <= 1'b0;
                end
            end
            if (bcnt == 3'd1 && c_gtsp) tsp <= ta_data[31:0];
            if (bcnt == 3'd2 && c_pt == 3'd1) ucx0 <= rs_x ? {1'b0, ta_data[5:1]} : ta_data[5:0];
            if (bcnt == 3'd3 && c_pt == 3'd1) ucx1 <= rs_x ? {1'b0, ta_data[5:1]} : ta_data[5:0];
        end
        if (hi_pend) begin
            hi_pend <= 1'b0;
            if (bcnt == 3'd1 && c_gok) begin i_cmp <= hi_word[31:29]; i_cull <= hi_word[28:27]; i_zwd <= hi_word[26]; end
            if (bcnt == 3'd2 && c_gtsp) tex <= hi_word;
            if (bcnt == 3'd3 && c_pt == 3'd1) ucy0 <= rs_y ? {1'b0, hi_word[3:1]} : hi_word[3:0];
            if (bcnt == 3'd4 && c_pt == 3'd1) ucy1 <= rs_y ? {1'b0, hi_word[3:1]} : hi_word[3:0];
            if (bcnt == (p64 ? 3'd0 : 3'd4)) begin pk_done <= 1'b1; bcnt <= '0; end
        end
        // the strip's bookkeeping, when a vertex is finished (seq_vdone) or the list state changes
        if (seq_vdone) begin
            if (c_eos) begin nvc <= '0; vslot <= '0; par <= 1'b0; end
            else begin
                vslot <= vslot == 2'd2 ? 2'd0 : vslot + 2'd1;
                if (nvc != 2'd3) nvc <= nvc + 2'd1;
                if (nvc >= 2'd2) par <= !par;
            end
        end
        if (seq_reset) begin nvc <= '0; vslot <= '0; par <= 1'b0; end
        if (rst || list_init || list_cont) begin
            hi_pend <= 1'b0; bcnt <= '0; pk_done <= 1'b0; nvc <= '0; vslot <= '0; par <= 1'b0; is_sprite <= 1'b0;
        end
        if (rst) begin
            g_uc <= '0; g_ct <= '0; g_vol <= 1'b0; g_shd <= 1'b0; g_tex <= 1'b0; g_off <= 1'b0; g_gour <= 1'b0; g_uv16 <= 1'b0;
            i_cmp <= '0; i_cull <= '0; i_zwd <= 1'b0; tsp <= '0; tex <= '0; ucx0 <= '0; ucx1 <= '0; ucy0 <= '0; ucy1 <= '0;
        end
    end

    // ---------------------------------------------------------------- the micro-program's fetch
    logic        pg_start, running, rq_v, tri_init;
    logic [7:0]  pg_entry, pc;
    logic [6:0]  wcnt;
    logic [UW-1:0] rq_bits;
    uop_t        u0;
    assign u0 = uop_t'(rq_bits);
    // Flags of the micro-op decoded when the ROM is written (the kind's compares, the wait's count), stored beside its word: the sequencer's decisions
    // (fe, pg_done, hold) then start at the ROM's output register without the compare levels. Cycle for cycle the same values as the compares of u0.
    localparam int XW = 8;
    logic [XW-1:0] rq_x;
    wire         x_wait = rq_x[0], x_wnz = rq_x[1], x_wge2 = rq_x[2], x_chk = rq_x[3], x_emit = rq_x[4], x_lcem = rq_x[5], x_lcne = rq_x[6], x_op = rq_x[7];
    function automatic logic [XW-1:0] uxf(input uop_t w);
        uxf[0] = w.kind == 3'(UK_WAIT);               uxf[1] = w.kind == 3'(UK_WAIT) && w.a != 0;   uxf[2] = w.kind == 3'(UK_WAIT) && w.a >= 7'd2;
        uxf[3] = w.kind == 3'(UK_CHK);                uxf[4] = w.kind == 3'(UK_EMIT);               uxf[5] = w.lastc && w.kind == 3'(UK_EMIT);
        uxf[6] = w.lastc && w.kind != 3'(UK_EMIT);    uxf[7] = w.kind == 3'(UK_OP);
    endfunction
    logic        wcnz;                          // wcnt != 0, a register of its own
    logic [1:0]  rs0, rs1, rs2;                 // the triangle's vertex slots by role
    logic        spr_t2, sw, kill;
    wire         mv = mv_list;
    logic        texon, offon;                  // registered: they change with a global parameter or a list's start, long before a triangle uses them
    always_ff @(posedge clk) begin texon <= g_tex && !mv; offon <= g_tex && g_off && !mv; end
    wire         is_wait = rq_v && x_wait;
    wire         hold = is_wait ? x_wnz : wcnz;
    wire         chk_stop = rq_v && x_chk && kill && (u0.lane[0] || !(is_sprite && !spr_t2));
`ifdef TA_NOMIPK
    // TA_NOMIPK: a textured triangle whose texture is not mipmapped (tex[31] = 0) ends at its first KFIN, as one without a texture: the mip level's logs (16 operations and
    // their wait, 25 slots) are not made, the level constant is the one the clamp makes of the empty maxima (tsp_front does not read it without the mipmap bit)
    logic        nomip_r;                       // tex[31] = 0 (registered: the bit has other users, and the end of a program is a late decision)
    always_ff @(posedge clk) nomip_r <= !tex[31];
    wire         lastc_hit = (x_lcem && mv) || (x_lcne && (!texon || nomip_r));
`else
    wire         lastc_hit = (x_lcem && mv) || (x_lcne && !texon);
`endif
    wire         pg_done = rq_v && (u0.last || lastc_hit || chk_stop);
    wire         pg_abort = chk_stop;
    wire         fe = running && !hold && !pg_done;
    // The micro-program sits in block RAM (2 M10K): its read register is the word register rq_bits, loaded when fe.
    (* romstyle = "M10K" *) logic [UW+XW-1:0] urom [0:255];
    initial for (int i = 0; i < 256; i++) urom[i] = {uxf(uop_t'(ta_rom(8'(i)))), ta_rom(8'(i))};
    always_ff @(posedge clk) if (fe) {rq_x, rq_bits} <= urom[pc];
    always_ff @(posedge clk) begin
        if (fe) pc <= pc + 8'd1;
        rq_v <= fe;
        if (is_wait) begin wcnt <= u0.a == 0 ? 7'd0 : u0.a - 7'd1; wcnz <= x_wge2; end
        else if (wcnz) begin wcnt <= wcnt - 7'd1; wcnz <= wcnt[6:1] != 6'd0; end
        if (pg_done) running <= 1'b0;
        if (pg_start) begin running <= 1'b1; pc <= pg_entry; wcnt <= '0; wcnz <= 1'b0; end
        if (rst || list_init || list_cont) begin running <= 1'b0; rq_v <= 1'b0; wcnt <= '0; wcnz <= 1'b0; end
    end

    // ---------------------------------------------------------------- E0: the scratch RAM's addresses
    wire         flat = !mv && !is_sprite && !g_gour;
    function automatic logic [6:0] phys(input logic [6:0] s);
        logic [1:0] role, slot;
        role = s[4:3];
        slot = role == 2'd0 ? rs0 : role == 2'd1 ? (sw ? rs2 : rs1) : role == 2'd2 ? (sw ? rs1 : rs2) : vslot;
        phys = s;
        if (s[6:5] == 2'b11) phys = {2'b00, s[4:0]};
        else if (s[6:5] == 2'b00) begin
            if (role != 2'd3 && (s[2:0] == 3'(F_BASE) || s[2:0] == 3'(F_OFF)) && flat) slot = rs2;
            phys = {2'b00, slot, s[2:0]};
            if (role != 2'd3 && is_sprite && s[2:0] == 3'(F_BASE)) phys = SR_SB;
            if (role != 2'd3 && is_sprite && s[2:0] == 3'(F_OFF)) phys = SR_SO;
        end
    endfunction
    wire         nop0 = u0.cond == 2'(CO_SPR1) && !(is_sprite && !spr_t2);
    wire  [6:0]  w0p = phys(u0.w);
    wire         sup0 = u0.cond == 2'(CO_NOT_T2) && spr_t2 && (u0.sp == 3'(SP_EZ) || w0p[4:3] == 2'd3);   // the fourth corner's depth is kept
    wire         op0 = rq_v && x_op && !nop0;
    wire         em0 = rq_v && x_emit;
    logic        sr_we;
    logic [6:0]  sr_wa;
    logic [35:0] sr_wd, qa, qb, qc, qd;
    logic        eb_v;
`ifdef TA_INTCV
    // ---- TA_INTCV: a vertex's intensity (the colour type's intensity modes, JSR's: INT6 / INTO programs, 17 slots a vertex with the datapath's 9-clock wait) is made while its words come in:
    // the word 6 (7) as a float -> 0 .. 256 (round half up of x * 256, as the datapath's FX_INT), then each colour byte of the face colour (the header's T[FB] / T[FO], kept
    // in a register as they are written) times it, (b * i + 128) >> 8 (FX_B8), the alpha byte as it is; the packed colour is written to the vertex's base (offset) field of
    // its slot as the CREG operation would. The programs are not made for these packets (todo_n); the pipeline's busy (cv_busy) holds the vertex's end back.
    logic [31:0] fb_reg, fo_reg;
    logic        cv0_v, cv0_o, cvb_v, cvb_o, cv1_v, cv1_o, cv2_v, cv2_o;
    logic [31:0] cv0_w;
    logic [24:0] cvb_t;
    logic [1:0]  cvb_k;                         // 0: the shifted value, 1: 256, 2: 0
    logic [8:0]  cv1_i;
    logic [31:0] cv2_d;
    logic [1:0]  cvq_n;
    logic [31:0] cvq_d [2];
    logic        cvq_o [2];
    always_ff @(posedge clk) begin
        if (sr_we && sr_wa == 7'(SR_FB)) fb_reg <= sr_wd[31:0];
        if (sr_we && sr_wa == 7'(SR_FO)) fo_reg <= sr_wd[31:0];
    end
    // clamp(round(x * 256), 0, 256): stage 1 the class and the shifted mantissa, stage 2 the rounding. e >= 127: 256; e == 0 or negative: 0; e in 117 .. 126: the 25-bit
    // mantissa (a half bit under it) shifted right by 142 - e (16 .. 25), then (t + 1) >> 1; below: 0
    function automatic logic [24:0] f2i_sh(input logic [31:0] w);
        logic [24:0] m;
        m = {1'b1, w[22:0], 1'b0};
        case (w[30:23])
            8'd126: f2i_sh = m >> 16;  8'd125: f2i_sh = m >> 17;  8'd124: f2i_sh = m >> 18;  8'd123: f2i_sh = m >> 19;  8'd122: f2i_sh = m >> 20;
            8'd121: f2i_sh = m >> 21;  8'd120: f2i_sh = m >> 22;  8'd119: f2i_sh = m >> 23;  8'd118: f2i_sh = m >> 24;  8'd117: f2i_sh = m >> 25;
            default: f2i_sh = 25'd0;
        endcase
    endfunction
    logic [16:0] cvp [3];                       // the three products b * i, registered (they come out of DSP blocks)
    logic [31:0] cvp_f;                         // the face colour with them
    logic        cvp_v, cvp_o;
    wire         cv_en = c_vtx && !c_sv && g_ct[1] && list_open && opb_n != 6'd0;
    wire         cv_hit6 = cv_en && cw == 3'd6 && widx == 4'd6;
    wire         cv_hit7 = cv_en && g_tex && g_off && widx == 4'd7;
    wire  [31:0] cv_face = cv1_o ? fo_reg : fb_reg;
    wire         cv_we = cvq_n != 2'd0 && !sr_we && !in_we;
    wire         cv_busy = cv0_v || cvb_v || cv1_v || cvp_v || cv2_v || cvq_n != 2'd0;
    always_ff @(posedge clk) begin
        cv0_v <= in_v && (cv_hit6 || cv_hit7); cv0_o <= cv_hit7; cv0_w <= wword;       // (the word registered first: the shifter is not behind the input FIFO's output)
        cvb_v <= cv0_v; cvb_o <= cv0_o; cvb_t <= f2i_sh(cv0_w);
        cvb_k <= (cv0_w[30:23] == 8'd0 || cv0_w[31]) ? 2'd2 : (cv0_w[30:23] >= 8'd127) ? 2'd1 : 2'd0;
        cv1_v <= cvb_v; cv1_o <= cvb_o;
        cv1_i <= cvb_k == 2'd2 ? 9'd0 : cvb_k == 2'd1 ? 9'd256 : 9'((cvb_t + 25'd1) >> 1);
        cvp_v <= cv1_v; cvp_o <= cv1_o; cvp_f <= cv_face;
        cvp[0] <= 17'(cv_face[7:0]) * 17'(cv1_i); cvp[1] <= 17'(cv_face[15:8]) * 17'(cv1_i); cvp[2] <= 17'(cv_face[23:16]) * 17'(cv1_i);
        cv2_v <= cvp_v; cv2_o <= cvp_o;
        cv2_d <= {cvp_f[31:24], 8'((cvp[2] + 17'd128) >> 8), 8'((cvp[1] + 17'd128) >> 8), 8'((cvp[0] + 17'd128) >> 8)};
        // the queue of the packed colours waiting for the write port (at most two: the base's and the offset's)
        if (cv_we) begin
            if (cv2_v) begin
                if (cvq_n == 2'd2) begin cvq_d[0] <= cvq_d[1]; cvq_o[0] <= cvq_o[1]; cvq_d[1] <= cv2_d; cvq_o[1] <= cv2_o; end
                else begin cvq_d[0] <= cv2_d; cvq_o[0] <= cv2_o; end
            end else begin
                cvq_d[0] <= cvq_d[1]; cvq_o[0] <= cvq_o[1]; cvq_n <= cvq_n - 2'd1;
            end
        end else if (cv2_v) begin
            cvq_d[cvq_n[0]] <= cv2_d; cvq_o[cvq_n[0]] <= cv2_o; cvq_n <= cvq_n + 2'd1;
        end
        if (rst || list_init || list_cont) begin cv0_v <= 1'b0; cvb_v <= 1'b0; cv1_v <= 1'b0; cvp_v <= 1'b0; cv2_v <= 1'b0; cvq_n <= 2'd0; end
    end
    wire         ram_we = sr_we || in_we || cv_we;
    wire  [6:0]  ram_wa = sr_we ? sr_wa : in_we ? in_wa : {2'b00, vslot, cvq_o[0] ? 3'(F_OFF) : 3'(F_BASE)};
`else
    wire         ram_we = sr_we || in_we;
    wire  [6:0]  ram_wa = sr_we ? sr_wa : in_wa;
`endif
    // an input word carries, in bits 33:32, "the exponent is zero" of its low half and of the word as floats
    // a vertex parameter's x / y (words 1 / 2; a sprite's or a volume's triangle 1, 4, 7, 10 / 2, 5, 8, 11) halved in the 240p build: the exponent - 1
    // (0 for a zero or a tiny number)
    wire         is_xw = c_vtx && (c_sv ? (widx == 4'd1 || widx == 4'd4 || widx == 4'd7 || widx == 4'd10) : widx == 4'd1);
    wire         is_yw = c_vtx && (c_sv ? (widx == 4'd2 || widx == 4'd5 || widx == 4'd8 || widx == 4'd11) : widx == 4'd2);
    wire  [31:0] wword_s = ((is_xw && rs_x) || (is_yw && rs_y)) ? {wword[31], wword[30:23] > 8'd1 ? wword[30:23] - 8'd1 : 8'd0, wword[22:0]} : wword;
`ifdef TA_INTCV
    wire  [35:0] ram_wd = sr_we ? sr_wd : in_we ? {2'b0, wword_s[14:7] == 8'd0, wword_s[30:23] == 8'd0, wword_s} : {4'b0, cvq_d[0]};
`else
    wire  [35:0] ram_wd = sr_we ? sr_wd : {2'b0, wword_s[14:7] == 8'd0, wword_s[30:23] == 8'd0, wword_s};
`endif
    gpu_sdpram #(.W(36), .D(128)) u_sra (.clk(clk), .we(ram_we), .wa(ram_wa), .wd(ram_wd), .ra(phys(u0.a)), .q(qa));
    gpu_sdpram #(.W(36), .D(128)) u_srb (.clk(clk), .we(ram_we), .wa(ram_wa), .wd(ram_wd), .ra(phys(u0.b)), .q(qb));
    gpu_sdpram #(.W(36), .D(128)) u_src (.clk(clk), .we(ram_we), .wa(ram_wa), .wd(ram_wd), .ra(phys(u0.c)), .q(qc));
    gpu_sdpram #(.W(36), .D(128)) u_srd (.clk(clk), .we(ram_we), .wa(ram_wa), .wd(ram_wd), .ra(phys(u0.d)), .q(qd));

    // the control that travels with an operation: stage k's copy is c[k]
    typedef struct packed {
        logic v, wr, ben, den; logic [2:0] am; logic [1:0] cm, acc; logic [2:0] post; logic [3:0] fx; logic [6:0] w;
        logic [1:0] lane; logic [2:0] sp; logic box, em, xy;
        logic s_i, s_ib, s_b, s_c, s_fn, s_fh, s_fl, s_fz;                // port a's mode one-hot (E1 only: the decode is a clock earlier, not in front of the pre-adder)
        logic t_i, t_id, t_1, t_4, t_w;                                  // port c's: INT, INT with the second operand, one, four, the 25-bit wrap
    } ctl_t;
    ctl_t c [1:8];
    ctl_t c0;
    always_comb begin
        c0 = '0;
        c0.v = op0; c0.ben = u0.ben; c0.den = u0.den; c0.am = u0.am; c0.cm = u0.cm; c0.acc = u0.acc;
        c0.post = (op0 && !sup0) ? u0.post : 3'(PO_NONE); c0.fx = u0.fx; c0.w = phys(u0.w); c0.lane = u0.lane;
        c0.sp = (op0 && !sup0) ? u0.sp : 3'(SP_NONE); c0.box = op0 && u0.box; c0.em = em0;
        c0.wr = op0;
        c0.xy = op0 && u0.post == 3'(PO_FIX) && u0.fx == 4'(FX_XY);          // a vertex's x or y: the first thing a triangle reads
        c0.s_i  = u0.am == 3'(AM_INT);  c0.s_ib = u0.am == 3'(AM_INT) && u0.ben;  c0.s_b = u0.am == 3'(AM_BYTE);  c0.s_c = u0.am == 3'(AM_CEN);
        c0.t_i = u0.cm == 2'(CM_INT); c0.t_id = u0.cm == 2'(CM_INT) && u0.den; c0.t_1 = u0.cm == 2'(CM_ONE); c0.t_4 = u0.cm == 2'(CM_FOUR); c0.t_w = u0.cm == 2'(CM_W25);
        c0.s_fh = u0.am == 3'(AM_FHI);  c0.s_fl = u0.am == 3'(AM_FLO);            c0.s_fz = u0.am == 3'(AM_FLTZ);
        c0.s_fn = u0.am != 3'(AM_INT) && u0.am != 3'(AM_BYTE) && u0.am != 3'(AM_CEN) && u0.am != 3'(AM_FHI) && u0.am != 3'(AM_FLO);   // the plain float (FLT, FLTZ, the unused code)
    end
    // (c_wrp / c_xyp: the OR of stages 2..8's wr / xy flags, registered from stages 1..7: the same value a clock earlier, so that `drained` and
    //  `tri_go` - which gate the input FIFO's read and the sequencer's starts - are one LUT of registers, not an eight-input OR behind them)
    logic        c_wrp, c_xyp;
    always_ff @(posedge clk) begin
        c[1] <= c0;
        for (int k = 2; k <= 8; k++) c[k] <= c[k - 1];
        c_wrp <= c[1].wr | c[2].wr | c[3].wr | c[4].wr | c[5].wr | c[6].wr | c[7].wr;
        c_xyp <= c[1].xy | c[2].xy | c[3].xy | c[4].xy | c[5].xy | c[6].xy | c[7].xy;
        if (rst) begin for (int k = 1; k <= 8; k++) c[k] <= '0; c_wrp <= 1'b0; c_xyp <= 1'b0; end
    end
    always_comb begin
        drained = !running && !rq_v && !c[1].em && !eb_v && !c[1].wr && !c_wrp;      // a record's beat is done two stages in
`ifdef TA_INTCV
        if (cv_busy) drained = 1'b0;
`endif
    end
`ifdef TA_STREAM
    // the datapath writes the scratch RAM in this clock (sr_we) or the next (stage 7's operation)
`ifdef TA_INTCV
    assign di_ok = !running && !rq_v && !c[1].em && !eb_v && !cv_busy;
`else
    assign di_ok = !running && !rq_v && !c[1].em && !eb_v;
`endif
`ifdef TA_INTCV
    assign pk_consume = mst == M_PROG && todo == 15'd0 && strm_act && pk_done && !cv_busy;
`else
    assign pk_consume = mst == M_PROG && todo == 15'd0 && strm_act && pk_done;
`endif
    assign wp_ok = !sr_we && !(c[7].post == 3'(PO_NORM) || c[7].post == 3'(PO_FIX) || c[7].post == 3'(PO_CREG) || c[7].post == 3'(PO_DIV));
`endif
`ifdef TA_BINOV
    assign bin_blk = bin_act && bcnt == 3'd0 && ta_data[31:29] != 3'd7;
`else
    assign bin_blk = 1'b0;
`endif
    wire         emit_idle = !c[1].em && !eb_v;                  // the record's beats are all read and queued
`ifdef TA_EMDLY
    // TA_EMDLY: the record's program starts as soon as the triangle's program has issued its last operation, not when everything it wrote has been written
    // (docs/prof-soc-ta-binovl-emdly.patch of the prof-soc campaign; TA_EMDLY=n: n clocks after it, n = 3 with TA_NOMIPK: the level constant's chain, 11 clocks after KFIN, is read by beat 8): the record's first beats read what the vertex programs and the triangle's first operations
    // wrote long before, and the ones it reads late (A1 .. C2, the level constant) are ready by the time its beats 5 .. 8 come; the testbench compares every byte of the
    // records and an assertion (below) checks that no operand of a record's beat is the destination of a write still on its way
    logic [3:0]  em_age;
    always_ff @(posedge clk) if (mst != M_EMIT) em_age <= 4'd0; else if (em_age != 4'd15) em_age <= em_age + 4'd1;
    wire         emit_ok = drained || (em_age >= 4'(`TA_EMDLY) && !running && !rq_v && emit_idle);
`ifdef VERILATOR
    always_ff @(posedge clk) if (!rst && em0) begin
        for (int k = 1; k <= 8; k++) if (c[k].wr && (c[k].post == 3'(PO_NORM) || c[k].post == 3'(PO_FIX) || c[k].post == 3'(PO_CREG) || c[k].post == 3'(PO_DIV)) &&
            ((u0.a != 7'd0 && phys(u0.a) == c[k].w) || (u0.ben && u0.b != 7'd0 && phys(u0.b) == c[k].w) || (u0.c != 7'd0 && phys(u0.c) == c[k].w) || (u0.den && u0.d != 7'd0 && phys(u0.d) == c[k].w)))
            $error("gpu_ta: a record's operand is read while its write is on its way (stage %0d, fx %0d)", k, u0.fx);
    end
`endif
`else
    wire         emit_ok = drained;
`endif
    // a triangle starts once no vertex x / y is on its way to the scratch RAM (the rest that a vertex's programs write is read
    // DEP slots or more into the triangle's program, or by its record)
    logic        tri_go;
    always_comb begin
        tri_go = !running && !rq_v && !c[1].em && !eb_v && !c[1].xy && !c_xyp;
    end

    // ---------------------------------------------------------------- E1: operands, the pre-adders, the exponent
    // port a: as an integer (INT), a byte of the word (BYTE), a pixel coordinate clamped to the tile row's range (CEN), or a float (FLT, FLTZ: a negative one is
    // zero; FHI / FLO: the word's high / low half is the float's top 16 bits). The pre-adder takes ax - ay: a float goes to ax when positive, to ay when negative
    // (the sign made a difference of the pair), a zero (exponent zero) to neither. The selects are one-hot registers of the control and the float's sign and zero flags
    // one LUT of the RAM's word, so that the operand is one more LUT behind them (the RAM's word -> the clamp -> the mode mux -> the float's gating was three).
    wire         f_neg = c[1].s_fl ? qa[15] : qa[31];
    wire         f_ez  = c[1].s_fl ? qa[33] : qa[32];
    wire         f_fl  = c[1].s_fn || c[1].s_fh || c[1].s_fl;
    wire         f_pos = f_fl && !f_neg && !f_ez;                          // a positive float with a mantissa: its value goes to ax
    wire         f_ngv = f_fl && f_neg && !f_ez && !c[1].s_fz;             // a negative one (not for FLTZ): to ay
    wire  [22:0] f_mt  = c[1].s_fl ? {qa[6:0], 16'b0} : c[1].s_fh ? {qa[22:16], 16'b0} : qa[22:0];
    wire  [7:0]  a_byte = qa[8 * c[1].lane +: 8];
    wire signed [15:0] a_pix = $signed(qa[19:4]);
    wire  [10:0] a_cen = a_pix < 0 ? 11'd0 : a_pix > 16'sd2047 ? 11'd2047 : a_pix[10:0];
    logic signed [26:0] ax, ay, cx, cy;
    logic signed [9:0]  ea1, ea_a, ea_c, ea_k;
    always_comb begin
        // the exponent: one three-input sum (a's exponent, c's, the float's bias), the constant from the control alone (the scratch
        // RAM's word -> two chained adds -> ea[2] was a worst path)
        ax = ({27{c[1].s_i}} & qa[26:0]) | ({27{c[1].s_b}} & {19'd0, a_byte}) | ({27{c[1].s_c}} & {12'd0, a_cen, 4'b1000}) | ({27{f_pos}} & {3'd0, 1'b1, f_mt});
        ay = ({27{c[1].s_ib}} & qb[26:0]) | ({27{c[1].s_c}} & 27'($signed(qa[19:0]))) | ({27{f_ngv}} & {3'd0, 1'b1, f_mt});
        ea_a = ({10{c[1].s_i}} & 10'($signed(qa[35:27]))) | ({10{f_fl}} & {2'b0, c[1].s_fl ? qa[14:7] : qa[30:23]});
        ea_k = {10{f_fl}} & -10'sd150;
        cx = ({27{c[1].t_i || c[1].t_w}} & qc[26:0]) | 27'({c[1].t_4, 2'b00}) | 27'(c[1].t_1);
        cy = {27{c[1].t_id || c[1].t_w}} & qd[26:0];                         // (W25: 25 bits modulo, wrapped below)
        ea_c = {10{c[1].t_i}} & 10'($signed(qc[35:27]));
        ea1 = ea_a + ea_c + ea_k;
    end
    logic signed [26:0] pa, pb;
    wire  signed [26:0] pb_d = cx - cy;
    (* altera_attribute = "-name AUTO_SHIFT_REGISTER_RECOGNITION OFF" *) logic signed [9:0] ea [2:6];   // plain registers: the first is late
    logic [8:0]  ez_e [3];                      // EZ: the three exponents (0 for a negative or zero 1/w)
    logic [3:0]  ez_m0, ez_m1, ez_m2;
    logic [19:0] bx_x, bx_y;
    always_ff @(posedge clk) begin
        pa <= ax - ay; pb <= cx - cy; ea[2] <= ea1;
        if (c[1].t_w) pb[26:25] <= {2{pb_d[24]}};
        for (int k = 3; k <= 6; k++) ea[k] <= ea[k - 1];
        ez_e[0] <= qa[31] ? 9'd0 : {1'b0, qa[30:23]}; ez_e[1] <= qb[31] ? 9'd0 : {1'b0, qb[30:23]}; ez_e[2] <= qc[31] ? 9'd0 : {1'b0, qc[30:23]};
        ez_m0 <= qa[22:19]; ez_m1 <= qb[22:19]; ez_m2 <= qc[22:19];
        bx_x <= qc[19:0]; bx_y <= qd[19:0];
    end

    // ---------------------------------------------------------------- E2: the product; edge signs, exponent, box
    logic signed [53:0] prod;
    logic [7:0]  ez, e0r, e1r, e2r;
    logic [3:0]  m0r, m1r, m2r;
    logic [5:0]  capf [3];                      // {pa < 0, pa == 0, pb < 0, pb == 0} of the three edge operations
    logic signed [19:0] mnx, mxx, mny, mxy;
    logic        tri_init_q;
    wire  [7:0]  ez_max = (ez_e[0][7:0] >= ez_e[1][7:0] ? (ez_e[0][7:0] >= ez_e[2][7:0] ? ez_e[0][7:0] : ez_e[2][7:0])
                                                        : (ez_e[1][7:0] >= ez_e[2][7:0] ? ez_e[1][7:0] : ez_e[2][7:0]));
    always_ff @(posedge clk) begin
        prod <= pa * pb;
        if (c[2].sp == 3'(SP_CAPA)) capf[0] <= {2'b0, pa[26], pa == 0, pb[26], pb == 0};
        if (c[2].sp == 3'(SP_CAPB)) capf[1] <= {2'b0, pa[26], pa == 0, pb[26], pb == 0};
        if (c[2].sp == 3'(SP_CAPC)) capf[2] <= {2'b0, pa[26], pa == 0, pb[26], pb == 0};
        if (c[2].sp == 3'(SP_EZ)) begin ez <= ez_max; e0r <= ez_e[0][7:0]; m0r <= ez_m0; e1r <= ez_e[1][7:0]; m1r <= ez_m1; e2r <= ez_e[2][7:0]; m2r <= ez_m2; end
        if (c[2].box) begin
            if ($signed(bx_x) < mnx) mnx <= bx_x;
            if ($signed(bx_x) > mxx) mxx <= bx_x;
            if ($signed(bx_y) < mny) mny <= bx_y;
            if ($signed(bx_y) > mxy) mxy <= bx_y;
        end
        // (the box starts over a clock after the triangle's start: its first box operation is three clocks or more behind it; the start's
        //  logic -> the 80 box registers was a worst path)
        tri_init_q <= tri_init;
        if (tri_init_q) begin mnx <= 20'sh7FFFF; mny <= 20'sh7FFFF; mxx <= 20'sh80000; mxy <= 20'sh80000; end
    end

    // ---------------------------------------------------------------- E3: the accumulator
    logic signed [55:0] acc, v1;
    logic        dneg;
    always_ff @(posedge clk) begin
        if (c[3].v) case (c[3].acc)
            2'(AC_LOAD): acc <= 56'(prod);
            2'(AC_ADD):  acc <= acc + 56'(prod);
            2'(AC_SUB):  acc <= acc - 56'(prod);
            default:     acc <= acc[55] ? -acc : acc;
        endcase
        if (c[3].sp == 3'(SP_SWAP)) begin sw <= acc[55]; dneg <= acc[55]; end
        if (tri_init) sw <= 1'b0;
    end

    // ---------------------------------------------------------------- E4: the shift counts
    function automatic logic [5:0] lsc(input logic [55:0] v);   // redundant sign bits, 0..55
        lsc = 6'd55;
        for (int i = 0; i <= 54; i++) if (v[i] != v[55]) lsc = 6'(54 - i);
    endfunction
    wire  [2:0]  usz = tsp[5:3], vsz = tex[31] ? tsp[5:3] : tsp[2:0];
    // ez - 150 a register of its own: ez is set in E2 and read in E4 of a later operation, two clocks or more after (ez -> the sum ->
    // the shift count -> sh5 was a worst path)
    logic signed [10:0] ezb;
    always_ff @(posedge clk) ezb <= $signed({3'b0, ez}) - 11'sd150;
    logic signed [10:0] kfix;
    always_comb case (c[4].fx)
        4'(FX_XY):  kfix = -11'sd4;
        4'(FX_U):   kfix = -11'sd11 - $signed({8'b0, usz});
        4'(FX_V):   kfix = -11'sd11 - $signed({8'b0, vsz});
        4'(FX_COL), 4'(FX_INT): kfix = -11'sd8;
        4'(FX_B8):  kfix = 11'sd8;
        4'(FX_ZB):  kfix = ezb;
        4'(FX_DZ):  kfix = 11'sd41;
        4'(FX_AB):  kfix = 11'sd48;
        4'(FX_C):   kfix = 11'sd52;
        default:    kfix = 11'sd0;
    endcase
    wire signed [10:0] sh4 = kfix - 11'(ea[4]);
    logic [5:0]  nc5, sh5;
    logic        shneg5;
    always_ff @(posedge clk) begin
        v1 <= acc; nc5 <= lsc(acc);
        shneg5 <= sh4 < 0; sh5 <= sh4 > 11'sd56 ? 6'd56 : sh4[5:0];
    end

    // ---------------------------------------------------------------- E5: the shifts
    // One shifter for both: an operation either normalises (left by nc5, the top 27 bits kept) or goes to its fixed
    // point (right by sh5, arithmetic), never both. The left shift is the right shift of the bit-reversed value, so the
    // normalised mantissa is t6[27:1] read backwards.
    logic signed [26:0] nm6;
    logic signed [9:0]  ne6;
    logic signed [56:0] t6;
    logic        vz6, vs6, shneg6;
    wire         fix5 = c[5].post == 3'(PO_FIX) || c[5].post == 3'(PO_FIXC);
    logic [56:0] shx;
    logic [112:0] shw;
    always_comb begin
        for (int i = 0; i < 56; i++) shx[i + 1] = fix5 ? v1[i] : v1[55 - i];
        shx[0] = 1'b0;
        // the right shift of the 57 bits (the sign filling from the left) as three levels of four-way selects, the largest step first: one six-input LUT a bit and a level
        // (the shifter of the 113-bit value with its top half the sign, as Quartus makes of it, is a third larger)
        begin
            logic [5:0] amt; logic sg; logic [56:0] y0, y1, y2;
            amt = fix5 ? sh5 : nc5; sg = fix5 && v1[55];
            for (int k = 0; k < 57; k++) y0[k] = (amt[5:4] == 2'd0) ? shx[k] : (amt[5:4] == 2'd1) ? (k + 16 < 57 ? shx[(k + 16) % 57] : sg) : (amt[5:4] == 2'd2) ? (k + 32 < 57 ? shx[(k + 32) % 57] : sg) : (k + 48 < 57 ? shx[(k + 48) % 57] : sg);
            for (int k = 0; k < 57; k++) y1[k] = (amt[3:2] == 2'd0) ? y0[k] : (amt[3:2] == 2'd1) ? (k + 4 < 57 ? y0[(k + 4) % 57] : sg) : (amt[3:2] == 2'd2) ? (k + 8 < 57 ? y0[(k + 8) % 57] : sg) : (k + 12 < 57 ? y0[(k + 12) % 57] : sg);
            for (int k = 0; k < 57; k++) y2[k] = (amt[1:0] == 2'd0) ? y1[k] : (amt[1:0] == 2'd1) ? (k + 1 < 57 ? y1[(k + 1) % 57] : sg) : (amt[1:0] == 2'd2) ? (k + 2 < 57 ? y1[(k + 2) % 57] : sg) : (k + 3 < 57 ? y1[(k + 3) % 57] : sg);
            shw = {56'b0, y2};
        end
        for (int i = 0; i < 27; i++) nm6[i] = t6[27 - i];
    end
    always_ff @(posedge clk) begin
        ne6 <= v1 == 0 ? 10'sd0 : 10'sd29 - $signed({4'b0, nc5}) + ea[5];
        t6 <= shw[56:0];
        vz6 <= v1 == 0; vs6 <= v1[55]; shneg6 <= shneg5;
    end

    // ---------------------------------------------------------------- E6: rounding; the log; the divider starts
    logic signed [56:0] r7;
    logic signed [26:0] nm7;
    logic signed [9:0]  ne7;
    logic        vz7, vs7, shneg7, l7v, dzero;
    logic signed [11:0] l7;
    logic [25:0] drem, dd, dq;
    logic [4:0]  dcnt;
    logic signed [8:0] ed;
    // the divider: one quotient bit a clock
    wire  [26:0] dtry = {drem, 1'b1};
    wire         dq1 = dtry >= {1'b0, dd};
    wire  [25:0] dr1 = dq1 ? 26'(dtry - {1'b0, dd}) : dtry[25:0];
`ifdef TA_DIVR4
    wire  [26:0] dtry2 = {dr1, 1'b1};
    wire         dq2 = dtry2 >= {1'b0, dd};
    wire  [25:0] dr2 = dq2 ? 26'(dtry2 - {1'b0, dd}) : dtry2[25:0];
`endif
    always_ff @(posedge clk) begin
        r7 <= (t6 + 57'sd1) >>> 1;
        nm7 <= nm6; ne7 <= ne6; vz7 <= vz6; vs7 <= vs6; shneg7 <= shneg6;
        l7 <= ((12'(ne6) + 12'sd25) <<< 4) + $signed({8'b0, nm6[24:21] ^ {4{nm6[26]}}});
        l7v <= nm6[25] != nm6[26];
`ifdef TA_DIVR4
        // TA_DIVR4: two quotient bits a clock (13 clocks for the 26 bits: the triangle's program TRI4, 13 slots shorter than TRI)
        if (dcnt != 0) begin
            dcnt <= dcnt - 5'd1;
            drem <= dr2; dq <= {dq[23:0], dq1, dq2};
        end
        if (c[6].sp == 3'(SP_SWAP)) begin
            drem <= 26'h1FFFFFF; dd <= nm6[25:0]; dq <= '0; dcnt <= 5'd13; ed <= ne6[8:0]; dzero <= vz6;
        end
`else
        if (dcnt != 0) begin
            dcnt <= dcnt - 5'd1;
            drem <= dr1; dq <= {dq[24:0], dq1};
        end
        if (c[6].sp == 3'(SP_SWAP)) begin
            drem <= 26'h1FFFFFF; dd <= nm6[25:0]; dq <= '0; dcnt <= 5'd26; ed <= ne6[8:0]; dzero <= vz6;
        end
`endif
        if (rst) dcnt <= '0;
    end

    // ---------------------------------------------------------------- E7: saturation, the write, the level constant
    wire         clampu = tsp[16], clampv = tsp[15];
    function automatic logic ovf(input logic signed [56:0] r, input int n);    // r does not fit n bits signed
        ovf = 1'b0;
        for (int i = n - 1; i < 56; i++) if (r[i] != r[56]) ovf = 1'b1;
    endfunction
    logic [35:0] fixv;
    // the mode's limits and its overflow test are decoded a stage ahead (from c[6]); stage 7 only applies them
    logic        fx_wrap, fx_c7, fx_dz7;
    logic signed [35:0] fx_hi, fx_lo;
    logic [6:0]  fx_os;                         // one-hot: which test tells an overflow
    always_ff @(posedge clk) begin
        fx_wrap <= 1'b0; fx_hi <= 36'sh3FFFFFF; fx_lo <= -36'sh4000000; fx_os <= 7'b0000001;
        fx_c7 <= c[6].fx == 4'(FX_C); fx_dz7 <= c[6].fx == 4'(FX_DZ);
        case (c[6].fx)
            4'(FX_XY): begin fx_hi <= 36'sh7FFFF; fx_lo <= -36'sh80000; fx_os <= 7'b0000010; end
            4'(FX_U):  begin fx_wrap <= !clampu; fx_hi <= 36'sh0FFFFFF; fx_lo <= -36'sh1000000; fx_os <= 7'b0000100; end
            4'(FX_V):  begin fx_wrap <= !clampv; fx_hi <= 36'sh0FFFFFF; fx_lo <= -36'sh1000000; fx_os <= 7'b0000100; end
            4'(FX_UD): fx_wrap <= 1'b1;
            4'(FX_C):  fx_wrap <= 1'b1;
            4'(FX_COL): begin fx_hi <= 36'sd255; fx_lo <= 36'sd0; fx_os <= 7'b0001000; end
            4'(FX_INT): begin fx_hi <= 36'sd256; fx_lo <= 36'sd0; fx_os <= 7'b0010000; end
            4'(FX_ZD): begin fx_hi <= 36'sh3FFFFFF; fx_lo <= 36'sd0; fx_os <= 7'b0100000; end
            4'(FX_DZ): begin fx_hi <= 36'sh1FFFFFFFF; fx_lo <= -36'sh200000000; fx_os <= 7'b1000000; end
            default: ;
        endcase
    end
    wire         fx_ov = (fx_os[0] && ovf(r7, 27)) || (fx_os[1] && ovf(r7, 20)) || (fx_os[2] && ovf(r7, 25)) ||
                         (fx_os[3] && (r7[56] || (|r7[55:8]))) || (fx_os[4] && (r7[56] || (|r7[55:9]) || (r7[8] && (|r7[7:0])))) ||
                         (fx_os[5] && (r7[56] || (|r7[55:26]))) || (fx_os[6] && ovf(r7, 34));
    always_comb begin
        if (fx_wrap) begin
            fixv = shneg7 ? 36'd0 : fx_c7 ? {9'd0, r7[26:0]} : {9'd0, {2{r7[24]}}, r7[24:0]};
        end else begin
            if (shneg7) fixv = vz7 ? 36'd0 : vs7 ? fx_lo : fx_hi;
            else fixv = fx_ov ? (r7[56] ? fx_lo : fx_hi) : r7[35:0];
            if (!fx_dz7) fixv[35:27] = '0;
        end
    end
    logic [31:0] creg;
    // The level constant K (the texel step at a vertex, scaled to the vertex's 1/w, tsp_front: level = K + 2 log2 w): the largest of the four partial
    // derivatives of (u, v) by (x, y) at each of the three vertices (lm0 .. lm2, the lane of the LOG operations; vertex 1 and 2 as the roles are after the
    // exchange), and K the smallest of the three vertices' constants: the step is w^2 times a function of the position that is linear in the picture's
    // x and y, so a constant from one vertex is exact only near it and a triangle with a vertex far off the picture (a street running to the horizon,
    // one corner 1 m from the camera) gave a level 3 to 6 too coarse over the visible part; the smallest of the three is the closest from below
    // (docs/sa2-ground.md).
    logic signed [11:0] lm0, lm1, lm2, kreg;
    wire  signed [8:0]  sp_w = $signed({1'b0, ez}) - 9'sd151 < -9'sd128 ? -9'sd128 : $signed({1'b0, ez}) - 9'sd151;
    logic signed [8:0]  sp_wq;                  // (sp_w a clock later: kbase two clocks after ez, e0r, m0r, which the triangle's first operations set)
    always_ff @(posedge clk) sp_wq <= sp_w;
    wire  [7:0]  er1 = sw ? e2r : e1r, er2 = sw ? e1r : e2r;
    wire  [3:0]  mr1 = sw ? m2r : m1r, mr2 = sw ? m1r : m2r;
    // The three vertices' constants are made one after the other by one chain (the exponent sum, the base, the sum with the vertex's maximum, the clamp), a vertex a clock, from the
    // KFIN operation on: the first chain was three in parallel (ez, e0r .. m2r are set by the triangle's first operations and the maxima by its LOG operations, all long before
    // KFIN; the record's beat 8, which reads K, comes eleven clocks after KFIN's stage 7, K is ready seven after). kk: the vertex of stage A / B; kA, kB: a stage's valid bit.
    logic signed [11:0] ks0, ks1, ks2;
    logic signed [13:0] kb;                     // the base of the vertex in stage B
    logic [1:0]  kia, kib;                      // stage A's vertex; stage B's
    logic        kA, kB;                        // stage A is active (vertex kia); stage B is (vertex kib)
    logic        kf8, kf9, kl10, kl20, kl21;
    logic        kvr0, kvr1, kvr2;              // a vertex with 1/w <= 0 has no constant of its own; a sprite's second triangle (the fourth corner has no depth of its own) keeps vertex 0's
    always_ff @(posedge clk) begin
        kvr0 <= e0r != 8'd0 || (er1 == 8'd0 || spr_t2) && (er2 == 8'd0 || spr_t2);
        kvr1 <= er1 != 8'd0 && !spr_t2;
        kvr2 <= er2 != 8'd0 && !spr_t2;
    end
    wire  [7:0]  k_e = kia == 2'd0 ? e0r : kia == 2'd1 ? er1 : er2;
    wire  [3:0]  k_m = kia == 2'd0 ? m0r : kia == 2'd1 ? mr1 : mr2;
    wire  signed [13:0] k_exp = 14'(sp_wq) + $signed({6'b0, k_e}) - 14'sd135;
    wire  signed [11:0] k_lm = kib == 2'd0 ? lm0 : kib == 2'd1 ? lm1 : lm2;
    wire         k_vr = kib == 2'd0 ? kvr0 : kib == 2'd1 ? kvr1 : kvr2;
    function automatic logic signed [11:0] kclamp(input logic signed [13:0] v);
        kclamp = v < -14'sd2048 ? -12'sd2048 : v > 14'sd2047 ? 12'sd2047 : v[11:0];
    endfunction
`ifndef SYNTHESIS
    // (simulation: the chain has finished before the record's beat 8 reads K, and no KFIN comes while it runs)
    always_ff @(posedge clk) if (!rst && ((c[1].em && c[1].fx == 4'd8 && (kA || kB || kf8 || kf9)) || (c[7].post == 3'(PO_KFIN) && (kA || kB || kf8)))) $error("gpu_ta: the level constant's chain was not done in time");
`endif
    always_ff @(posedge clk) begin
        sr_we <= 1'b0; sr_wa <= c[7].w;
        // the chain: stage A (the base of vertex kia) for vertices 0, 1, 2 on the clocks after KFIN, stage B (the sum, the clamp) a clock behind; the compares and the choice after the last
        if (kA) begin kia <= kia + 2'd1; if (kia == 2'd2) kA <= 1'b0; end
        kB <= kA; kib <= kia; kb <= (k_exp <<< 4) + $signed({10'b0, k_m}) + 14'sd3;
        if (kB) begin
            if (kib == 2'd0) ks0 <= k_vr ? kclamp(14'(k_lm) + kb) : 12'sd2047;
            if (kib == 2'd1) ks1 <= k_vr ? kclamp(14'(k_lm) + kb) : 12'sd2047;
            if (kib == 2'd2) ks2 <= k_vr ? kclamp(14'(k_lm) + kb) : 12'sd2047;
        end
        kf8 <= kB && kib == 2'd2; kf9 <= kf8;
        case (c[7].post)
            3'(PO_NORM): begin sr_we <= 1'b1; sr_wd <= {ne7[8:0], nm7}; end
            3'(PO_FIX):  begin sr_we <= 1'b1; sr_wd <= fixv; end
            3'(PO_FIXC): creg[8 * c[7].lane +: 8] <= fixv[7:0];
            3'(PO_CREG): begin sr_we <= 1'b1; sr_wd <= {4'b0, creg}; end
            3'(PO_DIV):  begin sr_we <= 1'b1; sr_wd <= {-ed, 1'b0, dq}; end
            3'(PO_LOG):  if (l7v) begin
                             if (c[7].lane == 2'd0 && l7 > lm0) lm0 <= l7;
                             if (c[7].lane == 2'd1 && l7 > lm1) lm1 <= l7;
                             if (c[7].lane == 2'd2 && l7 > lm2) lm2 <= l7;
                         end
            3'(PO_KFIN): begin kA <= 1'b1; kia <= 2'd0; end
            default: ;
        endcase
        if (kf8) begin kl10 <= ks1 < ks0; kl20 <= ks2 < ks0; kl21 <= ks2 < ks1; end
        if (kf9) kreg <= (kl20 && kl21) ? ks2 : kl10 ? ks1 : ks0;
        if (tri_init) begin lm0 <= -12'sd2048; lm1 <= -12'sd2048; lm2 <= -12'sd2048; end
        if (rst) begin sr_we <= 1'b0; kA <= 1'b0; kB <= 1'b0; kf8 <= 1'b0; kf9 <= 1'b0; end
    end

    // ---------------------------------------------------------------- the shared parameter pool (docs/chuchu.md)
    // The game sizes the two areas of a frame for the original's records (a vertex, a strip's shared words: 50 to 70 bytes a triangle); this design's
    // record is 128 bytes, so a busy picture (ChuChu Rocket's 6,500 triangles in 718,592 bytes: 5,614 records) ran out of TA_ISP_LIMIT while the object
    // lists, which grow down from TA_OL_BASE, used 25 KB of their 133 KB. With the layout every game of the library uses (the grown blocks of the
    // object lists start TA_OL_BASE and grow down to TA_OL_LIMIT = TA_ISP_LIMIT + 256, "down" mode) the two meet in the middle: a record is
    // kept while it ends below the lowest block of the lists, a block is taken while it lies above the last record. Any other layout keeps the
    // two limits as the game wrote them.
    logic        pool;
    wire  [15:0] pgap = r_ol_limit[20:5] - r_isp_limit[15:0];
    always_ff @(posedge clk) pool <= r_alloc_down && pgap <= 16'd2;
`ifdef TA_SPILL
    // The spill pool (docs/ta-spill.md): a record that does not fit goes to a pool outside the game's video memory. The lists have to go on growing
    // while it fills (every record adds entries), so the game's pool is given up SP_RES x 256 blocks (128 KB) before the lists' lowest block: those stay theirs.
    wire  [8:0]  nbh   = {1'b0, next_opb[20:13]} - 9'(SP_RES);
    wire  [16:0] lim_i = !pool ? r_isp_limit : nbh[8] ? 17'd0 : {1'b0, nbh[7:0], next_opb[12:5]};
`else
    wire  [16:0] lim_i = pool ? {1'b0, next_opb[20:5]} : r_isp_limit;
`endif
    wire  [20:0] lim_o = pool ? {itp[15:0], 5'b0} : r_ol_limit;

    wire         reach = ({1'b0, itp} >= {1'b0, lim_i}) || itp[16];             // the game's pool is full (or, with the spill pool, given up)
`ifdef TA_SPILL
    localparam int SPB = SP_BITS;               // the spill pool: 2^15 records of 128 bytes = 4 MiB for a picture, two pictures' worth in all (video memory addresses 0x800000 .. 0xffffff)
    logic [SPB:0] spn;                          // the picture's records in the spill pool (bit SPB: it is full)
    logic        sp_par;                        // which half of the spill pool this picture uses (the render of the picture before reads the other)
    logic        sp_r;                          // the next record goes to the spill pool
    wire         lim_kill = reach && spn[SPB];  // neither pool has room
    always_ff @(posedge clk) sp_r <= reach;
`else
    wire         lim_kill = reach;
`endif

    // ---------------------------------------------------------------- the triangle's box in tiles, and whether to keep it
    logic        par_t;
    logic signed [16:0] px0, px1, py0, py1;
    logic signed [11:0] bx0, bx1, by0, by1;
    logic        bempty, kill_box;
    function automatic logic signed [11:0] smax(input logic signed [11:0] a, input logic signed [11:0] b); smax = a > b ? a : b; endfunction
    function automatic logic signed [11:0] smin(input logic signed [11:0] a, input logic signed [11:0] b); smin = a < b ? a : b; endfunction
    wire signed [11:0] tx0 = 12'(px0 >>> 5), tx1 = 12'(px1 >>> 5), ty0 = 12'(py0 >>> 5), ty1 = 12'(py1 >>> 5);
    wire signed [11:0] ux0 = {6'b0, ucx0}, ux1 = {6'b0, ucx1}, uy0 = {8'b0, ucy0}, uy1 = {8'b0, ucy1};
    // the clip window (tile clip, and the user clip when "inside"), registered: it is set parameters before its use
    logic signed [11:0] lx0, lx1, ly0, ly1;
    logic        lempty;
    always_ff @(posedge clk) begin
        lx0 <= g_uc == 2'd2 ? ux0 : 12'sd0; lx1 <= g_uc == 2'd2 ? smin({6'b0, r_clip_x}, ux1) : {6'b0, r_clip_x};
        ly0 <= g_uc == 2'd2 ? uy0 : 12'sd0; ly1 <= g_uc == 2'd2 ? smin({8'b0, r_clip_y}, uy1) : {8'b0, r_clip_y};
        lempty <= lx0 > lx1 || ly0 > ly1;
    end
    wire signed [11:0] nx0 = smax(tx0, lx0), nx1 = smin(tx1, lx1), ny0 = smax(ty0, ly0), ny1 = smin(ty1, ly1);
    always_ff @(posedge clk) begin
        px0 <= 17'((21'(mnx) + 21'sd7) >>> 4); px1 <= 17'((21'(mxx) - 21'sd8) >>> 4);
        py0 <= 17'((21'(mny) + 21'sd7) >>> 4); py1 <= 17'((21'(mxy) - 21'sd8) >>> 4);
        bx0 <= nx0; bx1 <= nx1; by0 <= ny0; by1 <= ny1;
        bempty <= px0 > px1 || py0 > py1 || lempty || tx0 > lx1 || lx0 > tx1 || ty0 > ly1 || ly0 > ty1;
        kill_box <= bempty || (g_uc == 2'd3 && bx0 >= ux0 && bx1 <= ux1 && by0 >= uy0 && by1 <= uy1)
                    || lim_kill;
    end
    wire         d_neg_eff = dneg != par_t;
    assign kill = dzero || (i_cull == 2'd2 && d_neg_eff) || (i_cull == 2'd3 && !d_neg_eff) || kill_box || bad_tri;

    // ---------------------------------------------------------------- vertices that are not numbers
    // A vertex with a NaN or a huge coordinate (x or y of 2^84 and more, z (1/w) of 2^125 and more: infinities and NaNs among them) drops the triangles it belongs to.
    // Sonic Adventure 2's City Escape sends strips with x, y, z = inf (a sky dome with w = 0); the saturating conversions below made each of them a triangle of the
    // whole screen at the nearest depth that hid the picture. Flycast drops such vertices (core/hw/pvr/ta_util.cpp: |x|, |y| > 1e25, z > 3.4e37, NaN).
    // The flag of a vertex is kept in the slot its words were written to (a strip's three slots; a sprite's or volume's four corners: words 1-3, 4-6, 7-9, 10-11).
    logic [3:0]  vbad;                          // (written bit by bit: a write at a variable index and three reads made it three M10K blocks of 4 bits)
    logic        bad_tri;
    wire  [1:0]  bslot  = c_sv ? ((widx >= 4'd10) ? 2'd3 : (widx >= 4'd7) ? 2'd2 : (widx >= 4'd4) ? 2'd1 : 2'd0) : vslot;
    wire         bw_z   = c_sv ? (widx == 4'd3 || widx == 4'd6 || widx == 4'd9) : widx == 4'd3;
    wire         bw_xy  = c_sv ? (widx != 4'd0 && !bw_z && widx <= 4'd11) : (widx == 4'd1 || widx == 4'd2);
    wire         bw_new = c_sv ? (widx == 4'd1 || widx == 4'd4 || widx == 4'd7 || widx == 4'd10) : widx == 4'd1;
    wire         bad_e  = bw_z ? wword[30:23] >= 8'd252 : wword[30:23] >= 8'd211;
    always_ff @(posedge clk) begin
        for (int i = 0; i < 4; i++) if (in_v && c_vtx && (bw_xy || bw_z) && bslot == 2'(i)) vbad[i] <= (bw_new ? 1'b0 : vbad[i]) || bad_e;
        bad_tri <= vbad[rs0] || vbad[rs1] || vbad[rs2];
    end

    // ---------------------------------------------------------------- the record's beats (E1 of an EMIT)
    function automatic logic [10:0] pixc(input logic [19:0] x);
        logic signed [15:0] p;
        p = $signed(x[19:4]);
        pixc = p < 0 ? 11'd0 : p > 16'sd2047 ? 11'd2047 : p[10:0];
    endfunction
    function automatic logic incl(input logic apos, input logic azero, input logic bpos); incl = apos || (azero && bpos); endfunction
    // capf: [3] pa < 0, [2] pa == 0, [1] pb < 0, [0] pb == 0.  A: dx01, dy02.  B: dy01, dx02.  C: dx12, dy12
    wire dx01n = capf[0][3], dx01z = capf[0][2], dy02n = capf[0][1], dy02z = capf[0][0];
    wire dy01n = capf[1][3], dy01z = capf[1][2], dx02n = capf[1][1], dx02z = capf[1][0];
    wire dx12n = capf[2][3], dx12z = capf[2][2], dy12n = capf[2][1], dy12z = capf[2][0];
    logic [2:0] bias;
    always_comb begin
        if (!sw) begin
            bias[0] = !incl(dy01n, dy01z, !dx01n && !dx01z);
            bias[1] = !incl(dy12n, dy12z, !dx12n && !dx12z);
            bias[2] = !incl(!dy02n && !dy02z, dy02z, dx02n);
        end else begin
            bias[0] = !incl(dy02n, dy02z, !dx02n && !dx02z);
            bias[1] = !incl(!dy12n && !dy12z, dy12z, dx12n);
            bias[2] = !incl(!dy01n && !dy01z, dy01z, dx01n);
        end
    end
    wire  [24:0] dba = qb[24:0] - qa[24:0], dcd = qc[24:0] - qd[24:0];
    wire  [24:0] umask = 25'((26'd1 << (5'd12 + usz)) - 26'd1), vmask = 25'((26'd1 << (5'd12 + vsz)) - 26'd1);
    wire  [24:0] u0m = clampu ? qa[24:0] : (qa[24:0] & umask);
    wire  [24:0] v0m = clampv ? qc[24:0] : (qc[24:0] & vmask);
    logic [35:0] cdel;                          // four 9-bit colour differences, b - a
    always_comb for (int j = 0; j < 4; j++) cdel[9 * j +: 9] = {1'b0, qb[8 * j +: 8]} - {1'b0, qa[8 * j +: 8]};
    wire  [10:0] xr_c = pixc(qc[19:0]), yr_d = pixc(qd[19:0]);
    logic [63:0] eb;
    always_ff @(posedge clk) begin
        eb_v <= c[1].em;
        case (c[1].fx)
            4'd0: eb <= {qd[3:0], qc[19:0], qb[19:0], qa[19:0]};
            4'd1: eb <= {ez[4:0], bias, qc[19:0], qb[19:0], qa[19:4]};
            4'd2: eb <= {qb[28:0], qa[25:0], 6'b0, ez[7:5]};
            4'd3: eb <= {21'b0, i_zwd, i_cmp, qb[33:0], qa[33:29]};
            4'd4: eb <= {tex, tsp};
            4'd5: eb <= {xr_c[9:0], qb[26:0], qa[26:0]};
            4'd6: eb <= {yr_d[9:0], qb[26:0], qa[26:0]};
            4'd7: eb <= {yr_d[10], xr_c[10], sp_w[7:0], qb[26:0], qa[26:0]};
            4'd8: eb <= {offon, texon, kreg, texon ? {dba, u0m} : 50'd0};
            4'd9: eb <= {14'b0, texon ? {v0m, dba} : 50'd0};
            4'd10: eb <= {14'b0, texon ? {dcd, dba} : 50'd0};
            4'd11: eb <= {offon ? qb[31:0] : 32'd0, qa[31:0]};
            4'd12: eb <= {13'b0, g_shd, offon, texon, tsp[31:29], tsp[28:26], tsp[23:22], tsp[20], tsp[19], tsp[7:6], cdel};
            4'd13: eb <= {28'b0, cdel};
            default: eb <= {28'b0, offon ? cdel : 36'd0};
        endcase
    end

    // ---------------------------------------------------------------- the record's beats to video memory
    // (room for two records: the next record's beats go in while the last one's bursts drain; each beat carries its address)
    // A triangle's record goes as one burst of 16 beats (vm_long: dc_vmem writes it in one job of 32 words instead of four jobs, each
    // paying the chips' start-up), started once all its beats are in the queue so that they go out back to back; a modifier volume's
    // record (4 beats) is a burst of four.
    logic [4:0]  f_wp, f_rp; logic [3:0] wbi, ebc;
    logic [5:0]  f_cnt;
    logic        fc_le16;                       // f_cnt <= 16, a register of its own
`ifdef TA_SPILL
    localparam int FW = 85;                     // the beat's address has a 21st bit: the spill pool (docs/ta-spill.md)
    logic        esp;                           // the record is in the spill pool
`else
    localparam int FW = 84;
`endif
    logic [FW-1:0] f_q;
    logic        wburst, wlong;
    logic [3:0]  wbn;
    logic [15:0] eblk;                          // the record's block
    logic        s_req;                         // a single word: a list entry, a link, an end (pushed into sfifo)
    logic [20:0] s_ptr;
    logic [31:0] s_word;
    // The single words wait in a small queue (16, block RAM, an output register in front of the port), so that binning goes on while
    // they are written: the TA spent about 0.4 M clocks a Chaos 0 picture waiting for the video memory to take each list word.
    logic        sq_v;                          // the word at the queue's head (sq_d: {pointer, word})
    logic [52:0] sq_d;
    logic [3:0]  sfw, sfr; logic [4:0] sfn; logic sfpend; logic [52:0] sfq;
    wire         s_take  = sq_v && vm_ready && !wburst;
    wire         sf_ready = sfn < 5'd15;        // (room for one more, with the head and the read in flight counted below)
    wire         s_push  = s_req && sf_ready;
    wire         sf_rd   = sfn != 5'd0 && !sfpend && (!sq_v || s_take);
    wire         sf_empty = sfn == 5'd0 && !sfpend && !sq_v;
    gpu_sdpram #(.W(53), .D(16)) u_sfifo (.clk(clk), .we(s_push), .wa(sfw), .wd({s_ptr, s_word}), .ra(sfr), .q(sfq));
    always_ff @(posedge clk) begin
        if (s_push) sfw <= sfw + 4'd1;
        if (sf_rd) sfr <= sfr + 4'd1;
        sfn <= sfn + (s_push ? 5'd1 : 5'd0) - (sf_rd ? 5'd1 : 5'd0);
        sfpend <= sf_rd;
        if (s_take) sq_v <= 1'b0;
        if (sfpend) begin sq_v <= 1'b1; sq_d <= sfq; end
        if (rst || list_init || list_cont) begin sfw <= '0; sfr <= '0; sfn <= '0; sfpend <= 1'b0; sq_v <= 1'b0; end
    end
    wire         f_pop = wburst && vm_ready;
`ifdef TA_SPILL
    wire  [20:0] f_ad = {esp, eblk, ebc};
`else
    wire  [19:0] f_ad = {eblk, ebc};
`endif
    gpu_sdpram #(.W(FW), .D(32)) u_fifo (.clk(clk), .we(eb_v), .wa(f_wp), .wd({f_ad, eb}), .ra(f_pop ? f_rp + 5'd1 : f_rp), .q(f_q));
    logic        emit_start;
    always_ff @(posedge clk) begin
        if (eb_v) begin f_wp <= f_wp + 5'd1; ebc <= ebc + 4'd1; end
        if (f_pop) begin f_rp <= f_rp + 5'd1; wbi <= wbi + 4'd1; wbn <= wbn + 4'd1; if (vm_last) wburst <= 1'b0; end
        f_cnt <= f_cnt + {5'b0, eb_v} - {5'b0, f_pop};
        fc_le16 <= f_pop ? ((f_cnt + {5'b0, eb_v}) - 6'd1 <= 6'd16) : ((f_cnt + {5'b0, eb_v}) <= 6'd16);      // (f_cnt's next value against 16, the pop choosing last)
        // (a single word presented first goes first: its vm_ready is its own; the record's lists are all of one kind: a list
        // closes only with the queue empty)
        if (!wburst && f_cnt >= 6'd4 && !sq_v) begin
            if (mv || f_q[67:64] != 4'd0) begin wburst <= 1'b1; wlong <= 1'b0; wbn <= '0; end
            else if (f_cnt >= 6'd16) begin wburst <= 1'b1; wlong <= 1'b1; wbn <= '0; end
        end
        if (emit_start) begin wbi <= '0; ebc <= '0; end
        if (rst || list_init || list_cont) begin f_wp <= '0; f_rp <= '0; f_cnt <= '0; fc_le16 <= 1'b1; wburst <= 1'b0; wlong <= 1'b0; wbi <= '0; wbn <= '0; ebc <= '0; end
    end
    assign vm_req   = wburst || sq_v;
    assign vm_addr  = wburst ? f_q[FW-1:64] : sq_d[52:33];
    assign vm_data  = wburst ? f_q[63:0] : {sq_d[31:0], sq_d[31:0]};
    assign vm_be    = wburst ? 8'hFF : sq_d[32] ? 8'hF0 : 8'h0F;
    assign vm_burst = wburst;
    assign vm_last  = wburst ? (wlong ? wbn == 4'd15 : wbn[1:0] == 2'd3) : 1'b1;
    assign vm_long  = wburst && wlong;

    // ---------------------------------------------------------------- the sequencer; the lists
    typedef enum logic [2:0] { B_START, B_ADDR, B_RD, B_CHK, B_LINK, B_ENT, B_ADV } bst_t;
    bst_t        bst;
    logic [14:0] todo;
    logic [5:0]  tx;
    logic [3:0]  ty;
    logic [20:0] cp, obase;
    logic [5:0]  cl;
    logic [2:0]  ok;
    logic        t_we;
    logic [26:0] t_wd, t_q;
    logic        vdone_pend;
    // a modifier volume ends with the triangle whose instruction (i_cmp) is not 0; the end must reach every tile that
    // holds one of the volume's triangles. v*: the box of the open volume's kept triangles. Its last triangle is
    // entered in every tile of that box: as itself where it lies, as a void entry elsewhere (bit 16; 18:17 the
    // instruction) -- and in all of them when it is not kept (bin_void). i*: the box the entries go through
    logic        v_any, bin_last, bin_void, ent_void;
    logic [5:0]  vx0, vx1, ix0, ix1;
    logic [3:0]  vy0, vy1, iy0, iy1;
    wire         mv_last = mv_list && i_cmp[1:0] != 2'd0;
    wire  [5:0]  wx0 = (v_any && vx0 < bx0[5:0]) ? vx0 : bx0[5:0], wx1 = (v_any && vx1 > bx1[5:0]) ? vx1 : bx1[5:0];
    wire  [3:0]  wy0 = (v_any && vy0 < by0[3:0]) ? vy0 : by0[3:0], wy1 = (v_any && vy1 > by1[3:0]) ? vy1 : by1[3:0];
    logic [9:0]  t_wa;                          // the tile of the write: t_we is a clock late, by then binning may be at the next tile
    always_ff @(posedge clk) t_wa <= {ty, tx};
    gpu_sdpram #(.W(27), .D(1024)) u_tile (.clk(clk), .we(t_we), .wa(t_wa), .wd(t_wd), .ra({ty, tx}), .q(t_q));
    logic [10:0] ntiles;                        // registered: the tile clip is written long before a list opens
    always_ff @(posedge clk) ntiles <= ({5'b0, r_clip_x} + 11'd1) * ({7'b0, r_clip_y} + 11'd1);
    wire  [1:0]  ok_code = r_alloc[2 * ok +: 2];
    logic [20:0] nb_dn;                         // registered: NEXT_OPB moves at most once a tile, and a link is four clocks or more after the one before
    logic        nb_ok;
    always_ff @(posedge clk) begin
        nb_dn <= next_opb - {15'b0, opb_n};
        nb_ok <= r_alloc_down ? next_opb >= {15'b0, opb_n} + lim_o : next_opb + {15'b0, opb_n} <= r_ol_limit;
    end
    wire  [20:0] nb = r_alloc_down ? nb_dn : next_opb;
    wire         uc_in = g_uc == 2'd3 && tx >= ucx0 && tx <= ucx1 && ty >= ucy0 && ty <= ucy1;
    wire         tri_due = mv_list || is_sprite || nvc >= 2'd2;
    wire         strip_v = c_vtx && !mv_list && !is_sprite;
    function automatic logic [7:0] pg_of(input logic [3:0] i);
        case (i)
            4'd0: pg_of = PG_XY;       4'd1: pg_of = PG_UVF;    4'd2: pg_of = PG_UV16;  4'd3: pg_of = PG_COLF_NT;
            4'd4: pg_of = PG_COLF_T;   4'd5: pg_of = PG_OFFF_T; 4'd6: pg_of = PG_INT6;  4'd7: pg_of = PG_INT4;
            4'd8: pg_of = PG_INTO;     4'd9: pg_of = PG_FACE4;  4'd10: pg_of = PG_FACE8; 4'd11: pg_of = PG_FACEO;
            4'd12: pg_of = PG_SPRXY;   4'd13: pg_of = PG_SPRUV; default: pg_of = PG_MVXY;
        endcase
    endfunction
    logic [3:0]  todo_i;
    logic        pg_ok;                         // the words of the next vertex program's operands are in the scratch RAM
`ifdef TA_STREAM
    function automatic logic [4:0] pneed(input logic [3:0] i);      // the words (a count: the highest index + 1) the program reads
        case (i)
            4'd0: pneed = 5'd3;   4'd1: pneed = 5'd6;   4'd2: pneed = 5'd5;   4'd3: pneed = 5'd8;   4'd4: pneed = 5'd12;  4'd5: pneed = 5'd16;
            4'd6: pneed = 5'd7;   4'd7: pneed = 5'd5;   4'd8: pneed = 5'd8;   4'd9: pneed = 5'd8;   4'd10: pneed = 5'd12; 4'd11: pneed = 5'd16;
            4'd12: pneed = 5'd12; 4'd13: pneed = 5'd16; default: pneed = 5'd9;
        endcase
    endfunction
    // one flag a program, registered (a clock behind the words: safe; the new packet's first beat sets wn a clock before its M_GO): the next program's choice is one mux by todo_i, not a compare behind it
    logic [14:0] okv_q;
    always_ff @(posedge clk) for (int k = 0; k < 15; k++) okv_q[k] <= pk_done || wn >= pneed(4'(k));
    always_comb pg_ok = okv_q[todo_i];
`else
    always_comb pg_ok = 1'b1;
`endif
    always_comb begin
        todo_i = 4'd0;
        for (int i = 14; i >= 0; i--) if (todo[i]) todo_i = 4'(i);
    end
    logic [14:0] todo_n;
    wire         g_big = (g_tex && g_off) || g_vol;
    always_comb begin
        todo_n = '0;
        if (c_gok) begin
            if (c_gtsp && c_pt == 3'd4 && g_ct == 2'd2) begin todo_n[9] = !g_big; todo_n[10] = g_big; todo_n[11] = g_big && !g_vol; end
        end else if (mv_list) todo_n[14] = 1'b1;
        else if (is_sprite) begin todo_n[12] = 1'b1; todo_n[13] = g_tex; end
        else begin
            todo_n[0] = 1'b1; todo_n[1] = g_tex && !g_uv16; todo_n[2] = g_tex && g_uv16;
            if (g_ct == 2'd1) begin todo_n[3] = !g_tex; todo_n[4] = g_tex; todo_n[5] = g_tex && g_off; end
`ifdef TA_INTCV
            if (g_ct[1]) begin todo_n[7] = cw == 3'd4; end                                // (INT6 and INTO are made as the words come in: cv_*)
`else
            if (g_ct[1]) begin todo_n[6] = cw == 3'd6; todo_n[7] = cw == 3'd4; todo_n[8] = g_tex && g_off; end
`endif
        end
    end
    always_comb begin
        pg_start = 1'b0;
`ifdef TA_DIVR4
        pg_entry = PG_TRI4;
`else
        pg_entry = PG_TRI;
`endif
        tri_init = 1'b0; emit_start = 1'b0;
        // (a vertex's next program starts as the one before issues its last operation: the pipeline is in order, and none
        // of them reads what another one of the same parameter writes)
        if ((mst == M_PROG || (mst == M_PWAIT && pg_done)) && todo != 0 && pg_ok) begin pg_start = 1'b1; pg_entry = pg_of(todo_i); end
        if (mst == M_TRI && tri_go) begin pg_start = 1'b1; tri_init = 1'b1; end
`ifdef WI_NOBINGATE
        if (mst == M_EMIT && emit_ok && fc_le16) begin pg_start = 1'b1; pg_entry = PG_EMIT; emit_start = 1'b1; end      // (what-if: the record does not wait for the binning engine)
`else
        if (mst == M_EMIT && emit_ok && fc_le16 && !bin_act) begin pg_start = 1'b1; pg_entry = PG_EMIT; emit_start = 1'b1; end
`endif
    end
    assign s_req  = ((mst == M_BIN || bin_act) && (bst == B_LINK || bst == B_ENT)) || (mst == M_CLOSE && bst == B_ENT);
    assign s_ptr  = cp;
    assign s_word = mst == M_CLOSE ? 32'hC0000000 : bst == B_LINK ? {1'b1, 8'b0, nb, 2'b0} :
`ifdef TA_SPILL
                    ent_void ? {13'b0, i_cmp[1:0], 1'b1, 16'b0} : {12'b0, esp, 3'b0, eblk};
`else
                    ent_void ? {13'b0, i_cmp[1:0], 1'b1, 16'b0} : {16'b0, eblk};
`endif
    wire         tile_last = tx == ix1 && ty == iy1;
    // (a decoupled binning (bin_act) goes through exactly its own triangle's box: the next triangle's box registers are not read)
    wire         own_tile = !bin_void && (bin_act || (tx >= bx0[5:0] && tx <= bx1[5:0] && ty >= by0[3:0] && ty <= by1[3:0])) && !uc_in;
    wire         sweep_last = tx == r_clip_x && ty == r_clip_y;
    always_ff @(posedge clk) begin
        seq_vdone <= 1'b0; seq_reset <= 1'b0; irq_list_end <= '0; t_we <= 1'b0;
`ifdef TA_BINOV
        if (bin_act) begin
            case (bst)
                B_START: if (emit_idle) begin tx <= ix0; ty <= iy0; bst <= B_ADDR; end    // (the record's bursts drain meanwhile: the list words go between them)
                B_ADDR: bst <= B_RD;
                B_RD: begin cp <= t_q[26:6]; cl <= t_q[5:0]; ent_void <= !own_tile; bst <= (own_tile || bin_last) ? (t_q[5:0] != 6'd1 ? B_ENT : B_CHK) : B_ADV; end
                B_CHK: begin
                    if (cl != 6'd1) bst <= B_ENT;
                    else if (!nb_ok) bst <= B_ADV;
                    else bst <= B_LINK;
                end
                B_LINK: if (sf_ready) begin cp <= nb; cl <= opb_n; next_opb <= r_alloc_down ? nb_dn : next_opb + {15'b0, opb_n}; bst <= B_ENT; end
                B_ENT: if (sf_ready) begin                                   // (and on to the next tile)
                    t_we <= 1'b1; t_wd <= {cp + 21'd1, cl - 6'd1};
                    if (tile_last) bin_act <= 1'b0;
                    else begin
                        bst <= B_ADDR;
                        if (tx == ix1) begin tx <= ix0; ty <= ty + 4'd1; end else tx <= tx + 6'd1;
                    end
                end
                default: begin
                    if (tile_last) bin_act <= 1'b0;
                    else begin
                        bst <= B_ADDR;
                        if (tx == ix1) begin tx <= ix0; ty <= ty + 4'd1; end else tx <= tx + 6'd1;
                    end
                end
            endcase
        end
`endif
        case (mst)
`ifdef TA_STREAM
            M_IN: begin
                if (pk_done) mst <= M_GO;
                else if (bcnt != 3'd0 && c_vtx && list_open && opb_n != 6'd0) begin mst <= M_GO; strm_act <= 1'b1; end      // (the rest of the packet is still coming in)
            end
`else
            M_IN: if (pk_done) mst <= M_GO;
`endif
            M_GO: begin
                todo <= todo_n; vdone_pend <= 1'b0;
                if (c_pt == 3'd0) begin mst <= list_open ? M_CLOSE : M_IN; bst <= B_START; end
                else if (c_gok) begin
                    if (!list_open) begin list_open <= 1'b1; list <= c_list; mst <= M_OPEN0; ok <= '0; obase <= r_ol_base; v_any <= 1'b0; end
                    else mst <= M_PROG;
                end else if (c_vtx && list_open && opb_n != 0) begin mst <= M_PROG; vdone_pend <= strip_v; end
                else mst <= M_IN;
            end
            M_OPEN0: begin                      // the list's first blocks start after those of the lists before it
                if (ok == list) begin mst <= M_OPEN1; tx <= '0; ty <= '0; cp <= obase; end
                else begin
                    ok <= ok + 3'd1;
                    if (ok_code != 0) obase <= obase + (21'(ntiles) << (ok_code + 3'd2));
                end
            end
            M_OPEN1: begin
                t_we <= 1'b1; t_wd <= {cp, opb_n}; cp <= cp + {15'b0, opb_n};
                mst <= opb_n == 6'd0 ? M_PROG : M_OPEN2;        // (a list of no blocks takes no entries: its tiles are not set up, as its end writes none)
            end
            M_OPEN2: begin
                if (sweep_last) mst <= M_PROG;
                else begin
                    mst <= M_OPEN1;
                    if (tx == r_clip_x) begin tx <= '0; ty <= ty + 4'd1; end else tx <= tx + 6'd1;
                end
            end
            M_PROG: begin
`ifdef TA_STREAM
                if (todo != 0) begin if (pg_ok) begin todo[todo_i] <= 1'b0; mst <= M_PWAIT; end end
                else if (strm_act && !pk_done) begin end                          // (the packet's last words are still to come)
`ifdef TA_INTCV
                else if (cv_busy) begin end                                       // (the vertex's intensity colours are still on their way to its slot)
`endif
                else if (c_vtx && !c_gok && tri_due) begin
                    strm_act <= 1'b0;
`else
                if (todo != 0) begin todo[todo_i] <= 1'b0; mst <= M_PWAIT; end
`ifdef TA_INTCV
                else if (cv_busy) begin end                                       // (the vertex's intensity colours are still on their way to its slot)
`endif
                else if (c_vtx && !c_gok && tri_due) begin
`endif
                    mst <= M_TRI; spr_t2 <= 1'b0; par_t <= strip_v && par;
                    if (strip_v) begin rs0 <= vslot == 2'd2 ? 2'd0 : vslot + 2'd1; rs1 <= vslot == 2'd0 ? 2'd2 : vslot - 2'd1; rs2 <= vslot; end
                    else begin rs0 <= 2'd0; rs1 <= 2'd1; rs2 <= 2'd2; end
                end else begin
                    mst <= M_IN; seq_vdone <= vdone_pend;
`ifdef TA_STREAM
                    strm_act <= 1'b0;
`endif
                end
            end
            M_PWAIT: if (pg_done) begin
                if (todo != 0 && pg_ok) todo[todo_i] <= 1'b0;
                else mst <= M_PROG;
            end
            M_TRI: if (tri_go) mst <= M_TWAIT;
            M_TWAIT: if (pg_done) begin
                if (!pg_abort) mst <= M_EMIT;
                else begin                      // not kept: a volume's end goes to the volume's tiles all the same
                    mst <= M_NEXT;
                    if (mv_last) begin
                        v_any <= 1'b0;
                        if (v_any) begin
                            mst <= M_BIN; bst <= B_START; bin_void <= 1'b1; bin_last <= 1'b1;
                            ix0 <= vx0; ix1 <= vx1; iy0 <= vy0; iy1 <= vy1;
                        end
                    end
                end
            end
`ifdef TA_SPILL
            M_EMIT: if (pg_start) begin
                mst <= M_EWAIT; esp <= sp_r; eblk <= sp_r ? 16'({sp_par, spn[SPB-1:0]}) : itp[15:0];
                if (sp_r) spn <= spn + 1'b1; else itp <= itp + 17'd1;
            end
`else
            M_EMIT: if (pg_start) begin mst <= M_EWAIT; eblk <= itp[15:0]; itp <= itp + 17'd1; end
`endif
            M_EWAIT: if (pg_done) begin
                mst <= M_BIN; bst <= B_START; bin_void <= 1'b0; bin_last <= mv_last;
                if (strip_v) begin ovl <= 1'b1; seq_vdone <= vdone_pend; vdone_pend <= 1'b0; end      // (the next vertex may come in)
`ifdef TA_BINOV
                if (strip_v) begin mst <= M_IN; bin_act <= 1'b1; ovl <= 1'b0; end                  // (the binning engine takes the triangle, the sequencer goes on)
`endif
                ix0 <= bx0[5:0]; ix1 <= bx1[5:0]; iy0 <= by0[3:0]; iy1 <= by1[3:0];
                if (mv_last) begin ix0 <= wx0; ix1 <= wx1; iy0 <= wy0; iy1 <= wy1; v_any <= 1'b0; end
                else if (mv_list) begin vx0 <= wx0; vx1 <= wx1; vy0 <= wy0; vy1 <= wy1; v_any <= 1'b1; end
            end
            M_BIN: case (bst)
                B_START: if (drained) begin tx <= ix0; ty <= iy0; bst <= B_ADDR; end    // (the record's bursts drain meanwhile: the list words go between them)
                B_ADDR: bst <= B_RD;
                B_RD: begin cp <= t_q[26:6]; cl <= t_q[5:0]; ent_void <= !own_tile; bst <= (own_tile || bin_last) ? (t_q[5:0] != 6'd1 ? B_ENT : B_CHK) : B_ADV; end
                B_CHK: begin
                    if (cl != 6'd1) bst <= B_ENT;
                    else if (!nb_ok) bst <= B_ADV;
                    else bst <= B_LINK;
                end
                B_LINK: if (sf_ready) begin cp <= nb; cl <= opb_n; next_opb <= r_alloc_down ? nb_dn : next_opb + {15'b0, opb_n}; bst <= B_ENT; end
                B_ENT: if (sf_ready) begin                                   // (and on to the next tile)
                    t_we <= 1'b1; t_wd <= {cp + 21'd1, cl - 6'd1};
                    if (tile_last) mst <= M_NEXT;
                    else begin
                        bst <= B_ADDR;
                        if (tx == ix1) begin tx <= ix0; ty <= ty + 4'd1; end else tx <= tx + 6'd1;
                    end
                end
                default: begin
                    if (tile_last) mst <= M_NEXT;
                    else begin
                        bst <= B_ADDR;
                        if (tx == ix1) begin tx <= ix0; ty <= ty + 4'd1; end else tx <= tx + 6'd1;
                    end
                end
            endcase
            M_NEXT: begin
                if (is_sprite && !spr_t2) begin spr_t2 <= 1'b1; rs0 <= 2'd0; rs1 <= 2'd2; rs2 <= 2'd3; mst <= M_TRI; end
                else begin mst <= M_IN; seq_vdone <= vdone_pend; ovl <= 1'b0; end
            end
            M_CLOSE: case (bst)                 // an end marker in every tile's list
                B_START: if (f_cnt == 0 && !wburst) begin                   // (the last record is in video memory before the lists end)
                    tx <= '0; ty <= '0;
                    if (opb_n == 0) bst <= B_CHK; else bst <= B_ADDR;
                end
                B_ADDR: bst <= B_RD;
                B_RD: begin cp <= t_q[26:6]; bst <= B_ENT; end
                B_ENT: if (sf_ready) bst <= B_ADV;
                B_ADV: begin
                    if (sweep_last) bst <= B_CHK;
                    else begin
                        bst <= B_ADDR;
                        if (tx == r_clip_x) begin tx <= '0; ty <= ty + 4'd1; end else tx <= tx + 6'd1;
                    end
                end
                default: if (sf_empty) begin irq_list_end[list] <= 1'b1; list_open <= 1'b0; seq_reset <= 1'b1; mst <= M_IN; end   // (every list word written first)
            endcase
            default: mst <= M_IN;
        endcase
        if (list_init) begin
            next_opb <= r_next_opb_init; itp <= 17'((24'(r_isp_base) + 24'd127) >> 7);
`ifdef TA_SPILL
            spn <= '0; sp_par <= ~sp_par;
`endif
        end
`ifdef TA_STREAM
        if (rst || list_init || list_cont) strm_act <= 1'b0;
`endif
        if (rst || list_init || list_cont) begin bin_act <= 1'b0; mst <= M_IN; list_open <= 1'b0; t_we <= 1'b0; bst <= B_START; spr_t2 <= 1'b0; ent_void <= 1'b0; ovl <= 1'b0; end
        if (rst) begin next_opb <= '0; itp <= '0; list <= '0; irq_list_end <= '0; 
`ifdef TA_SPILL
            spn <= '0; sp_par <= 1'b0; esp <= 1'b0;
`endif
        end
    end

`ifdef TA_INTCV
    wire         cv_busy_b = cv_busy;
`else
    wire         cv_busy_b = 1'b0;
`endif
`ifdef TA_STREAM
    // (a streamed packet whose rest has not come is waiting for input, not working: a stream that ends inside a packet leaves the TA idle, as before)
    wire         in_wait = mst == M_PROG && strm_act && !pk_done && bcnt != 3'd0 && drained && (todo == 15'd0 || !pg_ok);
    assign busy = (mst != M_IN && !in_wait) || bin_act || cv_busy_b || hi_pend || pk_done || !drained || wburst || f_cnt != 0 || !sf_empty;
`else
    assign busy = mst != M_IN || bin_act || cv_busy_b || hi_pend || pk_done || !drained || wburst || f_cnt != 0 || !sf_empty;
`endif
endmodule
