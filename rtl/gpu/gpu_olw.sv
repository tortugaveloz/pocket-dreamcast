// gpu_olw: the object-list walker (docs/gpu.md 5e). STARTRENDER -> for every entry of the region array, the ISP commands
// of the tile: TILE, the opaque pass (PASS, a TRI per triangle of the opaque list, END), then the translucent list once
// per autosort layer (PASS, TRIs, END; the ISP's "more layers" answer decides another walk).
//   Region array (PowerVR2 format, REGION_BASE, KallistiOS pvr_buffers.c): per tile a control word -- tile x 7:2, y 13:8,
//   pre-sort 29, last tile 31 (z-keep 30 and bit 28 are not honoured: depth is cleared, the tile written back) -- then
//   the list pointers: opaque, opaque modifier volume, translucent, translucent modifier volume (and, type 2, punch-
//   through); bit 31 set = empty, 23:2 the list's word address. Type 2 (six words) when FPU_PARAM_CFG bit 21 is set, else
//   type 1 (five). Modifier-volume and punch-through lists are not walked yet.
//   Object lists (private, written by the TA): 32-bit entries read in 32-byte blocks; [31:30] 00 a triangle whose
//   128-byte block is at [15:0] * 128 (ISP record, then the TSP record 32 bytes on: the tag is [15:0] * 4 + 1),
//   10 a link to the word address [22:2], 11 the end of the list.
//   ISP record (private, 32 bytes): the interim command's fields from x0 to dzy in its order (231 bits), then the depth
//   compare mode (3) and depth-write disable (1).
// Commands go out through the interim decoder's buffer (gpu_top): each record beat k is written to the command's bits
// 48 + 64 k and up, the other fields come from this block's registers.
module gpu_olw (
    input  logic        clk,
    input  logic        rst,
    input  logic        start,
    input  logic [22:0] region_base,            // byte address
    input  logic        type2,
    output logic        busy,
    // ---- video memory read
    output logic        vm_req,
    output logic [22:3] vm_addr,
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
    output logic        cmd_trans, cmd_first,
    output logic        cmd_tl, cmd_fl,         // END: last pass of the tile (translucent: unless more layers), of the render
    output logic [23:0] cmd_tag,
    output logic [2:0]  cmd_cmp,
    output logic        cmd_zwd,
    // ---- the ISP's pass ends
    input  logic        done_valid,
    input  logic        done_more
);
    typedef enum logic [3:0] {W_IDLE, W_RREQ, W_RDAT, W_TILE, W_PASS, W_LREQ, W_LDAT, W_ENTRY, W_TREQ, W_TDAT, W_TRI,
                              W_END, W_WAIT} st_t;
    st_t         st;
    logic [22:0] rp;                            // the region entry
    logic [31:0] rw [8];                        // the 32 bytes read from the entry's 8-byte-aligned start
    logic [1:0]  rb;                            // beats of the region entry read
    logic        trans_ph;                      // walking the translucent list
    logic        first_l;                       // first layer
    logic        last_t;                        // the region entry's last-tile bit
    logic [22:2] lp, lstart;                    // list pointer (word), the list's start (for another layer)
    logic [31:0] lw [8];                        // the list block
    logic [2:0]  li;
    logic [15:0] blk;
    logic [2:0]  pend;                          // ENDs whose pass has not ended in the ISP yet
    logic        more_r;
    logic [1:0]  bc;
    // the region entry's words, relative to the 8-byte-aligned start
    wire  [2:0]  ro = {2'b0, rp[2]};
    wire  [31:0] ctrl = rw[ro], p_opq = rw[ro + 3'd1], p_trn = rw[ro + 3'd3];
    assign vm_req   = st == W_RREQ || st == W_LREQ || (st == W_TREQ && !cmd_v);
    assign vm_burst = st != W_RREQ;
    always_comb begin
        case (st)
            W_RREQ:  vm_addr = 20'({rp[22:3]} + 20'(rb));
            W_LREQ:  vm_addr = {lp[22:5], 2'b00};
            default: vm_addr = {blk, 4'b0000};             // 128-byte block -> 8-byte units
        endcase
    end
    always_ff @(posedge clk) begin
        rec_we <= 1'b0;
        if (rst) begin st <= W_IDLE; cmd_v <= 1'b0; pend <= '0; busy <= 1'b0; end
        else begin
            if (cmd_v && cmd_take) cmd_v <= 1'b0;
            if (done_valid) begin pend <= pend - 1'b1; more_r <= done_more; end
            case (st)
                W_IDLE: if (start) begin rp <= region_base; busy <= 1'b1; rb <= '0; st <= W_RREQ; end
                // the region entry: four single beats from its 8-byte-aligned start
                W_RREQ: if (vm_ready) st <= W_RDAT;
                W_RDAT: if (vm_valid) begin
                    rw[{rb, 1'b0}] <= vm_data[31:0]; rw[{rb, 1'b1}] <= vm_data[63:32];
                    rb <= rb + 1'b1;
                    st <= (rb == 2'd3) ? W_TILE : W_RREQ;
                end
                W_TILE: if (!cmd_v) begin
                    cmd_v <= 1'b1; cmd_op <= 2'd0; cmd_tx <= ctrl[7:2]; cmd_ty <= ctrl[12:8]; last_t <= ctrl[31];
                    trans_ph <= 1'b0; first_l <= 1'b1; st <= W_PASS;
                end
                W_PASS: if (!cmd_v) begin
                    logic [31:0] p; p = trans_ph ? p_trn : p_opq;
                    cmd_v <= 1'b1; cmd_op <= 2'd1; cmd_trans <= trans_ph; cmd_first <= trans_ph && first_l;
                    if (p[31]) st <= W_END;
                    else begin lp <= p[22:2]; lstart <= p[22:2]; st <= W_LREQ; end
                end
                W_LREQ: if (vm_ready) begin bc <= '0; li <= lp[4:2]; st <= W_LDAT; end
                W_LDAT: if (vm_valid) begin
                    lw[{bc, 1'b0}] <= vm_data[31:0]; lw[{bc, 1'b1}] <= vm_data[63:32];
                    bc <= bc + 1'b1;
                    if (vm_last) st <= W_ENTRY;
                end
                W_ENTRY: begin
                    logic [31:0] e; e = lw[li];
                    if (e[31:30] == 2'b00) begin blk <= e[15:0]; bc <= '0; st <= W_TREQ; end
                    else if (e[31:30] == 2'b10) begin lp <= e[22:2]; st <= W_LREQ; end
                    else st <= W_END;
                end
                W_TREQ: if (vm_ready && !cmd_v) st <= W_TDAT;     // the buffer is free before its beats are written
                W_TDAT: if (vm_valid) begin
                    rec_we <= 1'b1; rec_k <= bc; rec_d <= vm_data; bc <= bc + 1'b1;
                    if (bc == 2'd3) begin cmd_cmp <= vm_data[41:39]; cmd_zwd <= vm_data[42]; end
                    if (vm_last) st <= W_TRI;
                end
                W_TRI: begin
                    cmd_v <= 1'b1; cmd_op <= 2'd2; cmd_tag <= {6'd0, blk, 2'b01};
                    li <= li + 1'b1; lp <= lp + 1'b1;
                    st <= (li == 3'd7) ? W_LREQ : W_ENTRY;
                end
                W_END: if (!cmd_v) begin
                    // opaque: the tile's last pass when the translucent list is empty; translucent: unless more layers
                    cmd_v <= 1'b1; cmd_op <= 2'd3;
                    cmd_tl <= trans_ph || p_trn[31]; cmd_fl <= (trans_ph || p_trn[31]) && last_t;
                    pend <= pend + 1'b1 - (done_valid ? 1'b1 : 1'b0);
                    if (!trans_ph && p_trn[31]) st <= last_t ? W_IDLE : W_RREQ;
                    else st <= W_WAIT;
                    if (!trans_ph && !p_trn[31]) begin trans_ph <= 1'b1; first_l <= 1'b1; st <= W_PASS; end
                    if (!trans_ph && p_trn[31] && last_t) busy <= 1'b0;
                    if (!trans_ph && p_trn[31]) begin rp <= rp + (type2 ? 23'd24 : 23'd20); rb <= '0; end
                end
                // translucent: wait for the ISP's answer to this layer
                W_WAIT: if (!cmd_v && pend == 3'd0 && !done_valid) begin
                    if (more_r) begin first_l <= 1'b0; st <= W_PASS; end
                    else begin
                        rp <= rp + (type2 ? 23'd24 : 23'd20); rb <= '0;
                        if (last_t) begin st <= W_IDLE; busy <= 1'b0; end else st <= W_RREQ;
                    end
                end
                default: st <= W_IDLE;
            endcase
        end
    end
endmodule
