// dc_discfeed.sv : the disc's supply on the Pocket (docs/remaining.md 4). dc_g1 asks for sectors with disc_req (disc_fad, disc_cnt); this
// reads them from the disc image, a data slot the core does not load (`deferload`), with the bridge's target command "data slot read"
// (core_bridge_cmd: the request is a rising edge, `ack` starts the command, `done` is high from its end until the next command is
// issued), whose data comes back through the bridge's write path into the loader (dc_loader) at the bridge address given: the ring.
//
// The image is a flat file:
//   0x000000 .. 0x000FFF  the information block (dc_g1: TOCs, disc type, sessions), which goes to INFO (aux space 0x7FF000) once
//                         the cores starts and again whenever the Pocket reloads the slot
//   0x001000 + 2352 * LBA the raw sector LBA (FAD = LBA + 150), from LBA 0: the gap between the low and the high density areas
//                         (to LBA 45000) is zeros in the file (tools/make_disc_image.py)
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
    parameter logic [31:0] INFO = 32'h007F_F000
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
    // runtime disc patches: while a command's sectors hold a patched word, its place in the ring and its old and new values (to dc_loader)
    output logic        pt_on,
    output logic [23:2] pt_word,
    output logic [31:0] pt_old,
    output logic [31:0] pt_new,
    output wire  [15:0] dbg                     // observation: {disc present, job state, command state, last failed, commands issued (up to 127)}
);
    // ------------------------------------------------------------------------------------------ clk_74a: the command
    logic        fin, fin_err;
    logic [31:0] j_off_q, j_addr_q, j_len_q;      // (clk domain's, stable while go is up)
    logic        go_q;                          // (clk) the job is up
    typedef enum logic [2:0] { C_IDLE, C_ASK, C_WAIT0, C_WAIT1, C_FALL } cst_t;
    cst_t        cst = C_IDLE;
    logic [2:0]  cn;
    logic        go_sync;
    synch_3 #(.WIDTH(1)) u_go (go_q, go_sync, clk_74a);
    always_ff @(posedge clk_74a) begin
        case (cst)
            C_IDLE:  if (go_sync) begin t_id <= SLOT; t_off <= j_off_q; t_addr <= j_addr_q; t_len <= j_len_q; t_read <= 1'b1; cn <= '0; cst <= C_ASK; end
            C_ASK:   begin cn <= cn + 3'd1; if (cn == 3'd3) cst <= C_WAIT0; end                   // the edge has to be seen
            C_WAIT0: if (!t_done) begin t_read <= 1'b0; cst <= C_WAIT1; end                       // (the last command's `done` goes low when this one starts)
            C_WAIT1: if (t_done) begin fin <= 1'b1; fin_err <= t_err != 3'd0; cst <= C_FALL; end
            C_FALL:  if (!go_sync) begin fin <= 1'b0; cst <= C_IDLE; end
            default: cst <= C_IDLE;
        endcase
    end
    initial begin t_read = 1'b0; fin = 1'b0; fin_err = 1'b0; t_id = '0; t_off = '0; t_addr = '0; t_len = '0; end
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

    // ------------------------------------------------------------------------------------------ clk: the job
    typedef enum logic [3:0] { J_IDLE, J_SECT, J_MUL, J_RUN, J_WFALL, J_DRAIN } jst_t;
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
    always_ff @(posedge clk) begin
        tgl_p <= tgl_q;
        if (tgl_p != tgl_q) info_go <= 1'b1;
        disc_done <= 1'b0;
        case (jst)
            J_IDLE: begin
                if (info_go) begin
                    info_go <= 1'b0; disc_present <= 1'b0; is_info <= 1'b1; tries <= '0; pt_on <= 1'b0;
                    j_off_q <= 32'd0; j_addr_q <= INFO; j_len_q <= 32'h1000; go_q <= 1'b1; jst <= J_RUN;
                end else if (disc_req) begin
                    if (disc_present && disc_cnt != 7'd0) begin fad <= disc_fad; left <= disc_cnt; is_info <= 1'b0; tries <= '0; jst <= J_SECT; end
                    else disc_done <= 1'b1;                                            // no disc (or nothing asked): the drive reports it
                end
            end
            J_SECT: begin
                lba <= {8'd0, fad >= 24'd150 ? fad - 24'd150 : 24'd0};
                run <= (11'(left) > room) ? room[6:0] : left;
                jst <= J_MUL;
            end
            J_MUL: begin                                                               // the sectors of the file are contiguous, the ring's too (2352 bytes a slot)
                j_off_q  <= 32'h1000 + x2352(lba);
                j_addr_q <= RING + x2352({22'd0, fad[9:0]});
                j_len_q  <= x2352({25'd0, run});
                go_q <= 1'b1; jst <= J_RUN;
                pt_on <= 1'b0;
                for (int i = 0; i < NP; i++)
                    if (P_FAD[i] >= fad && P_FAD[i] - fad < 24'(run)) begin
                        logic [31:0] a;
                        a = RING + x2352({22'd0, P_FAD[i][9:0]}) + {20'd0, P_OFF[i]};
                        pt_on <= 1'b1; pt_word <= a[23:2]; pt_old <= P_OLD[i]; pt_new <= P_NEW[i];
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
                    if (is_info) begin disc_present <= !bad; jst <= J_IDLE; end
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
