// dc_discfeed.sv : the disc's supply on the Pocket (docs/remaining.md 4). dc_g1 asks for sectors with disc_req (disc_fad, disc_cnt); this
// reads them from the disc's files, data slots the core does not load (`deferload`), with the bridge's target command "data slot read"
// (core_bridge_cmd: the request is a rising edge, `ack` starts the command, `done` is high from its end until the next command is
// issued), whose data comes back through the bridge's write path into the loader (dc_loader) at the bridge address given: the ring.
//
// The disc is a Redump dump as it is, raw 2352-byte sectors in one file a track, picked with the Pocket's instance JSON (the Game slot; made
// by tools/make_disc_json.py from the cue): track k's file is data slot 2 + k (k from 0, up to 10 tracks), and the instance's memory writes,
// to bridge addresses from TKB (outside the loader's window: nothing goes to memory), carry the rest:
//   TKB + 4i (i < 264)      word i of the information block (dc_g1: TOCs, disc type, sessions), where it is not its default (0xFFFFFFFF
//                           in the TOCs' track entries, words 0-98 and 128-226; 0 elsewhere): the block is a RAM here that starts with the
//                           defaults (the Game slot reloads the core's bitstream: a game's words never stay for the next)
//   TKB + 0x800 + 4k        the LBA of track k's file's first sector (the tracks in the order of the disc)
//   TKB + 0xFFC             {"DC", 12'd0, the number of tracks}: the mark (without it there is no disc)
// When the cores start, the RAM goes to the loader as if the bridge had written it at INFO (aux space 0x7FF000); a request reads each
// sector from the file of the last track that starts at or before it (FAD = LBA + 150), a command ending where the next track's file starts.
// Sectors go to the ring at RING + (FAD & 1023) * 2352 (the ring is contiguous, like the file: a request is a command for all its sectors, up to
// the ring's wrap, so at most two).
//
// Clock domains: the commands' side is clk_74a (a small state machine), the request side clk. The job (offset, address, length) is held
// stable while `go` is up; `go` crosses with a synchroniser, and `fin` comes back the same way. A command that fails is repeated up to
// three times (a sector that never arrives would hang the drive's protocol, and the console would be waiting for it as well).
`default_nettype none
module dc_discfeed #(
    parameter logic [15:0] SLOT = 16'd2,
    parameter logic [31:0] RING = 32'h0080_0000,
    parameter logic [31:0] INFO = 32'h007F_F000,
    parameter logic [31:0] TKB  = 32'h0500_0000           // the track table's bridge address (bridge_addr[31:25] != 0: not the loader's)
) (
    input  wire         clk,
    input  wire         rst,                    // clk
    input  wire         clk_74a,
    // the drive
    input  wire         disc_req,               // a pulse
    input  wire  [23:0] disc_fad,
    input  wire  [6:0]  disc_cnt,
    output logic        disc_done,              // a pulse
    output logic        disc_present,
    input  wire         ld_idle,                // the loader has written everything it was given
    // clk_74a: when to read the information block (the cores started; the slot reloaded): a toggle
    input  wire         info_tgl,
    // the bridge's target command
    output logic        t_read,
    output logic [15:0] t_id,
    output logic [31:0] t_off,
    output logic [31:0] t_addr,
    output logic [31:0] t_len,
    input  wire         t_done,
    input  wire  [2:0]  t_err,
    // the bridge's writes (clk_74a), looked at for the track table; the information block, to the loader (clk_74a)
    input  wire         br_wr,
    input  wire  [31:0] br_addr,
    input  wire  [31:0] br_data,
    output logic        gen_wr,
    output logic [23:2] gen_word,
    output logic [31:0] gen_data,
    // runtime disc patches: while a command's sectors hold a patched word, its place in the ring and its old and new values (to dc_loader)
    output logic        pt_on,
    output wire  [23:2] pt_word,
    output wire  [31:0] pt_old,
    output wire  [31:0] pt_new,
    output wire  [15:0] dbg,                    // observation: {disc present, job state, command state, last failed, commands issued (up to 127)}
    output wire  [95:0] dbg2                    // observation (DBG_OVERLAY=1): {the table flags and write counts (32), the last write outside the loader's window: address (32), data (32)}
);
    // ------------------------------------------------------------------------------------------ clk_74a: the command
    logic        fin, fin_err;
    logic [31:0] j_off_q, j_addr_q, j_len_q;      // (clk domain's, stable while go is up)
    logic        go_q;                          // (clk) the job is up
    typedef enum logic [2:0] { C_IDLE, C_ASK, C_WAIT0, C_WAIT1, C_FALL, C_GEN, C_GENW, C_GENN } cst_t;
    cst_t        cst = C_IDLE;
    logic [2:0]  cn;
    logic        go_sync;
    synch_3 #(.WIDTH(1)) u_go (go_q, go_sync, clk_74a);
    logic        j_gen_q;                       // (clk, stable while go is up) the job is the information block of a track table
    logic [15:0] j_id_q;
    assign t_id = j_id_q; assign t_off = j_off_q; assign t_addr = j_addr_q; assign t_len = j_len_q;      // (the command's fields are the job's registers: they hold from J_MUL to the next job)

    // ------------------------------------------------------------------------------------------ clk_74a: the track table, the information block
    logic        br_p = 1'b0, tk74 = 1'b0;
    logic [3:0]  ntk74 = 4'd0;
    (* ramstyle = "M10K, no_rw_check" *) logic [31:0] ib [512];
    initial for (int i = 0; i < 512; i++) ib[i] = (i < 99 || (i >= 128 && i < 227)) ? 32'hFFFF_FFFF : 32'd0;
    (* ramstyle = "M10K, no_rw_check" *) logic [19:0] tst [16];       // the tracks' files' first LBAs (the system clock reads them)
    // what the bridge really writes outside the loader's window (the Pocket's memory writes of the instance JSON): counts, the last address and data
    logic [7:0] w_tkb = 8'd0, w_out = 8'd0;  logic [31:0] la = 32'd0, ld = 32'd0;
    always_ff @(posedge clk_74a) begin
        if (br_wr && !br_p && br_addr[31:25] != 7'd0) begin w_out <= (w_out == 8'hFF) ? w_out : w_out + 8'd1; la <= br_addr; ld <= br_data; end
        if (br_wr && !br_p && br_addr[31:12] == TKB[31:12]) w_tkb <= (w_tkb == 8'hFF) ? w_tkb : w_tkb + 8'd1;
    end
    assign dbg2 = {tk74, ntk74, w_tkb, w_out, 11'd0, la, ld};      // row 1 (32): tk74, ntk74 (4), writes in the table window (8), outside the loader's (8), 0; then the last address and the last data written outside the loader's window
    always_ff @(posedge clk_74a) begin
        br_p <= br_wr;
        if (br_wr && !br_p && br_addr[31:12] == TKB[31:12]) begin
            if (br_addr[11:2] == 10'h3FF) begin tk74 <= br_data[31:16] == 16'h4443; ntk74 <= br_data[3:0]; end      // "DC"
            else if (!br_addr[11]) ib[br_addr[10:2]] <= br_data;
            else if (br_addr[10:6] == 5'd0) tst[br_addr[5:2]] <= br_data[19:0];
        end
    end
    logic [8:0]  gw;                            // the word given to the loader
    logic [1:0]  gs;
    logic [31:0] ib_q;
    always_ff @(posedge clk_74a) ib_q <= ib[gw];
    assign gen_word = {INFO[23:11], gw}; assign gen_data = ib_q;
    always_ff @(posedge clk_74a) begin
        case (cst)
            C_IDLE:  if (go_sync) begin
                if (j_gen_q) begin gw <= '0; gs <= '0; cst <= C_GEN; end
                else begin t_read <= 1'b1; cn <= '0; cst <= C_ASK; end
            end
            // the information block's words 0-263 (dc_g1 reads no further), one every four clocks
            C_GEN:   begin gen_wr <= 1'b0; gs <= gs + 2'd1; if (gs == 2'd2) cst <= C_GENW; end
            C_GENW:  begin gen_wr <= 1'b1; cst <= C_GENN; end                                   // (the word is written while gw still names it)
            C_GENN:  begin
                gen_wr <= 1'b0;
                if (gw == 9'd263) begin fin <= 1'b1; fin_err <= 1'b0; cst <= C_FALL; end
                else begin gw <= gw + 9'd1; gs <= '0; cst <= C_GEN; end
            end
            C_ASK:   begin cn <= cn + 3'd1; if (cn == 3'd3) cst <= C_WAIT0; end                   // the edge has to be seen
            C_WAIT0: if (!t_done) begin t_read <= 1'b0; cst <= C_WAIT1; end                       // (the last command's `done` goes low when this one starts)
            C_WAIT1: if (t_done) begin fin <= 1'b1; fin_err <= t_err != 3'd0; cst <= C_FALL; end
            C_FALL:  begin gen_wr <= 1'b0; if (!go_sync) begin fin <= 1'b0; cst <= C_IDLE; end end
            default: cst <= C_IDLE;
        endcase
    end
    initial begin t_read = 1'b0; fin = 1'b0; fin_err = 1'b0; gen_wr = 1'b0; end
    logic        fin_sync, err_sync;
    synch_3 #(.WIDTH(2)) u_fin ({fin_err, fin}, {err_sync, fin_sync}, clk);

    // ------------------------------------------------------------------------------------------ the patches
    // A game that picks 240p only when buttons are held at boot gets it without them: one word of the disc's data, recognised by its
    // sector (FAD), its place in the raw sector (bytes, a multiple of 4) and its old value (the file's bytes in order, little-endian: an
    // image of another region or version, where the word differs, is left alone), is replaced as the sector reaches the ring.
    //   Street Fighter III 3rd Strike (USA): the pad read at the Capcom logo (8cb2977a) takes the 240p mode (4) as if Start+L were held:
    //   8cb29796 `mov.w @(disp,pc),r3` -> `bra 8cb297ba` (its delay slot, `tst r7,r3`, is harmless)
    localparam int NP = 1;
    localparam logic [23:0] P_FAD [NP] = '{24'd547835};
    localparam logic [11:0] P_OFF [NP] = '{12'd1956};
    localparam logic [31:0] P_OLD [NP] = '{32'h93192560};
    localparam logic [31:0] P_NEW [NP] = '{32'hA0102560};

    logic [$clog2(NP+1)-1:0] pidx;              // the patch in this command (its word's place, old and new values are constants of the table)
    function automatic logic [23:2] pword(input int i);
        logic [31:0] a;
        a = RING + x2352({22'd0, P_FAD[i][9:0]}) + {20'd0, P_OFF[i]};
        return a[23:2];
    endfunction
    assign pt_word = pword(int'(pidx) % NP);
    assign pt_old = P_OLD[int'(pidx) % NP];
    assign pt_new = P_NEW[int'(pidx) % NP];

    // ------------------------------------------------------------------------------------------ clk: the job
    typedef enum logic [3:0] { J_IDLE, J_SECT, J_MUL, J_RUN, J_WFALL, J_DRAIN, J_FIND, J_FCHK } jst_t;
    jst_t        jst;
    logic [23:0] fad;
    logic [6:0]  left;
    logic [1:0]  tries;
    logic [5:0]  dly;
    logic        tgl_q, tgl_p, info_go, is_info, bad;
    logic [31:0] lba;
    logic [6:0]  run;                           // the sectors of the command: up to the end of the request and the ring's wrap
    wire  [10:0] room = 11'd1024 - {1'b0, fad[9:0]};
    // x * 2352 = (x << 11) + (x << 8) + (x << 5) + (x << 4)
    function automatic logic [31:0] x2352(input logic [31:0] x);
        return (x << 11) + (x << 8) + (x << 5) + (x << 4);
    endfunction
    synch_3 #(.WIDTH(1)) u_tgl (info_tgl, tgl_q, clk);
    logic        tkm;                           // (clk) a track table (quasi-static: written before the core runs)
    logic [3:0]  ntk, fk, tk;
    synch_3 #(.WIDTH(5)) u_tk ({tk74, ntk74}, {tkm, ntk}, clk);
    logic [19:0] tst_q;                         // the track looked at's first LBA
    always_ff @(posedge clk) tst_q <= tst[fk];
    wire  [20:0] df = {1'b0, lba[19:0]} - {1'b0, tst_q};      // the sector's place in the track looked at (negative: before it)
    (* multstyle = "dsp" *) logic [19:0] rel;                           // the sector's place in its file
    always_ff @(posedge clk) begin
        tgl_p <= tgl_q;
        if (tgl_p != tgl_q) info_go <= 1'b1;
        disc_done <= 1'b0;
        case (jst)
            J_IDLE: begin
                if (info_go) begin
                    info_go <= 1'b0; disc_present <= 1'b0; is_info <= 1'b1; tries <= '0; pt_on <= 1'b0;
                    j_gen_q <= 1'b1; go_q <= 1'b1; jst <= J_RUN;
                end else if (disc_req) begin
                    if (disc_present && disc_cnt != 7'd0) begin fad <= disc_fad; left <= disc_cnt; is_info <= 1'b0; tries <= '0; jst <= J_SECT; end
                    else disc_done <= 1'b1;                                            // no disc (or nothing asked): the drive reports it
                end
            end
            J_SECT: begin
                lba <= {8'd0, fad >= 24'd150 ? fad - 24'd150 : 24'd0};
                run <= (11'(left) > room) ? room[6:0] : left;
                fk <= 4'd0; tk <= 4'd0; dly <= '0;
                jst <= J_FIND;
            end
            // the track: the last whose file starts at or before the sector (the next one's start ends the command)
            J_FIND: begin dly <= dly + 6'd1; if (dly[1]) jst <= J_FCHK; end                 // (the table's word: two clocks)
            J_FCHK: begin
                dly <= '0;
                if (!df[20]) begin                                                             // (the first track starts at LBA 0: this is true at least once)
                    tk <= fk; rel <= df[19:0];
                    if (fk + 4'd1 == ntk) jst <= J_MUL; else begin fk <= fk + 4'd1; jst <= J_FIND; end
                end else begin
                    if (20'(run) > tst_q - lba[19:0]) run <= 7'(tst_q - lba[19:0]);
                    jst <= J_MUL;
                end
            end
            J_MUL: begin                                                               // the sectors of the file are contiguous, the ring's too (2352 bytes a slot)
                j_off_q  <= {12'd0, rel} * 32'd2352;                                       // (a DSP block: the logic it saves is the core's)
                j_id_q   <= SLOT + {12'd0, tk}; j_gen_q <= 1'b0;
                j_addr_q <= RING + x2352({22'd0, fad[9:0]});
                j_len_q  <= x2352({25'd0, run});
                go_q <= 1'b1; jst <= J_RUN;
                pt_on <= 1'b0;
                for (int i = 0; i < NP; i++)
                    if (P_FAD[i] >= fad && P_FAD[i] - fad < 24'(run)) begin
                        pt_on <= 1'b1; pidx <= i[$clog2(NP+1)-1:0];
                    end
            end
            J_RUN: if (fin_sync) begin go_q <= 1'b0; bad <= err_sync; jst <= J_WFALL; end
            J_WFALL: if (!fin_sync) begin                                              // the 74 MHz side has seen `go` fall
                if (bad && tries != 2'd3) begin tries <= tries + 2'd1; go_q <= 1'b1; jst <= J_RUN; end
                else begin dly <= '0; jst <= J_DRAIN; end
            end
            J_DRAIN: begin                                                             // the command's words reach the loader's FIFO a little late
                dly <= dly + 6'd1;
                if (dly[5] && ld_idle) begin
                    if (is_info) begin disc_present <= tkm; jst <= J_IDLE; end                // (no track table: no disc)
                    else if (left == run) begin disc_done <= 1'b1; jst <= J_IDLE; end
                    else begin left <= left - run; fad <= fad + 24'(run); tries <= '0; jst <= J_SECT; end
                end
            end
            default: jst <= J_IDLE;
        endcase
        if (rst) begin jst <= J_IDLE; go_q <= 1'b0; pt_on <= 1'b0; disc_present <= 1'b0; disc_done <= 1'b0; info_go <= 1'b0; end
    end
    logic [6:0] ncmd; logic go_p; logic bad_l;
    always_ff @(posedge clk) begin go_p <= go_q; if (go_q && !go_p && ncmd != 7'h7F) ncmd <= ncmd + 7'd1; if (fin_sync) bad_l <= err_sync; if (rst) begin ncmd <= '0; bad_l <= 1'b0; end end
    assign dbg = {disc_present, jst, cst, bad_l, ncmd};
endmodule
`default_nettype wire
