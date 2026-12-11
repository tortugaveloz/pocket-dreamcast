// dc_maple.sv : Holly's Maple bus host (registers 0x005F6C00-0x005F6CFF and the DMA that walks the command list) with
// two units on port A: a standard controller (the main unit, docs/periph.md 1) and a memory card (VMU) in the controller's
// first slot (sub-unit 1, docs/periph.md 1.2). Sources: Marcus Comstedt's Maple page (<http://mc.pp.se/dc/maplebus.html>:
// descriptor, frame header, command and response codes, device info, addressing) and VMU flash page (<http://mc.pp.se/dc/vms/flashmem.html>:
// the file system), KallistiOS (kernel/arch/dreamcast/include/dc/maple.h, hardware/maple/{maple_queue,maple_irq,maple_init_shutdown,
// controller,vmu}.c: the registers, the order of the words, the raw condition, the block read / write / sync frames, the official VMU's
// function data word), and the reference emulator used throughout the port (the memory information reply = the root block's bytes 0x40-0x57,
// the VMU's function data and power figures, the layout of a freshly formatted card). The wire (2 Mbit/s, CRC, the timing of a unit's answer)
// is not modelled: a frame is answered as soon as the host side has read it.
//
// Registers (32-bit; offsets from 0x005F6C00):
//   04 DMA address (the descriptors' start, physical, 32-byte aligned)
//   10 trigger select (bit 0; only the software trigger is built)   14 enable (bit 0)   80 speed/timeout   8C DMA protection
//   18 state: a write of 1 (with the bus enabled) starts the DMA, a write of 0 stops it; bit 0 reads 1 while it runs
// A descriptor (words in main RAM, little endian): word 0 = frame words after the header (7:0), unit port (17:16), pattern (10:8: 0 = a frame;
// any other value, such as the NOP 7 that games put between frames: a lone word, nothing is sent and the next descriptor is the next word), last (31); word 1 = the result address; then the frame: header (command 7:0, recipient
// 15:8, sender 23:16, words 31:24) and its parameter words. The answer is written at the result address: a header
// word (response code, recipient = the sender, sender = the unit, words) and the data; a port with no unit gets
// 0xFFFFFFFF. When the last descriptor is done the state bit falls and ISTNRM bit 12 is raised (irq_done: a pulse).
// Addresses (the recipient byte): port A's controller 0x20, its first slot's unit 0x01; the controller answers as 0x21 (bit 0: a unit is in slot 1).
// The controller: command 1 -> device info (func 0x01000000, 0xFE060F00, area 0xFF, 112 bytes), 9 (func 0x01000000) -> its
// condition (buttons active low, then right and left trigger, the sticks centred on 0x80), 3 and 4 -> acknowledge,
// anything else -> unknown command (-3), another function -> function unsupported (-2).
// The memory card (functions 0x0E000000: storage, screen, clock, as the console's own card reports them; only the storage keeps anything):
//   1 -> device info ("Visual Memory"); 3, 4, 13 (sync after a block write), 14 (set condition) -> acknowledge;
//   10 (memory information): storage -> the 24 bytes at 0x40 of the root block (block 255), screen -> 48 x 32 dots, one colour;
//   11 (block read): storage -> the function, the location word and the block's 512 bytes; clock -> 2001-01-01 00:00:00 (the console's clock default);
//   12 (block write): storage -> 128 bytes (one of four phases) at block * 512 + phase * 128; screen, clock -> acknowledged, nothing kept;
//   the location word (as the CPU reads it): partition 7:0, phase 15:8, block number high byte 23:16 and low byte 31:24 (only the low byte is used: 256 blocks).
// The card's 128 KiB are in the SDRAM's aux space at VMU_BASE (the Pocket loads them from the card's save file and reads them back when the core is
// quit: data slot "Memory card", id 21, docs/vmu.md). Before the first command to the card is answered the root block is checked: without its format mark (16 bytes
// of 0x55) the system blocks of an empty card are written (root, FAT, directory: blocks 241-255; the 200 user blocks are left as they are).
`default_nettype none
module dc_maple #(
    parameter logic [23:0] VMU_BASE = 24'h220000,           // the card's image in the aux space (byte address, 128 KiB)
    parameter int          PADS = 1,                        // controllers: 1 = port A alone (the release); 2, 3, 4 = ports B, C, D as well (docs/ports.md)
    parameter bit          PULL = 1'b0,                     // the controllers' words are asked for (pl_*: dc_padpull) when a frame starts, not stored (px_* unused)
    parameter int          PULL_FIRST = 1                   // the first port asked for: 1 = B (port A's pad_* inputs), 0 = A too
) (
    input  logic        clk,
    input  logic        rst,
    // registers (zero wait: p_sel is a one-clock strobe, the read word is p_rdata in that clock)
    input  logic        p_sel,
    input  logic        p_we,
    input  logic [7:2]  p_addr,
    input  logic [3:0]  p_be,
    input  logic [31:0] p_wdata,
    output logic [31:0] p_rdata,
    // the DMA master (main RAM, or the aux space with m_*_aux; one beat at a time)
    output logic        m_rd_req,
    output logic        m_rd_aux,
    output logic [23:3] m_rd_addr,
    input  logic        m_rd_ready,
    input  logic        m_rd_valid,
    input  logic [63:0] m_rd_data,
    output logic        m_wr_req,
    output logic        m_wr_aux,
    output logic [23:3] m_wr_addr,
    output logic [63:0] m_wr_data,
    output logic [7:0]  m_wr_be,
    input  logic        m_wr_ready,
    // the controller on port A: buttons in the console's order (1 = pressed), triggers, sticks (0x80 centred)
    input  logic [15:0] pad_btn,
    input  logic [7:0]  pad_lt, pad_rt, pad_jx, pad_jy, pad_j2x, pad_j2y,
    // the controllers on ports B, C, D (PADS > 1; unused, and gone from the netlist, at PADS = 1): per port 64 bits, {btn 16, lt, rt, jx, jy, j2x, j2y}
    // as above (port B in 63:0, C in 127:64, D in 191:128), and one bit each: a controller is plugged in (the unit answers; else "no response")
    input  logic [191:0] px_dat,
    input  logic [2:0]   px_conn,
    // PULL: the word of the controller of the frame's port, asked for at the start of the frame (dc_padpull.sv); unused otherwise
    output logic         pl_start,
    output logic [1:0]   pl_port,
    input  logic         pl_valid,
    input  logic [63:0]  pl_dat,
    input  logic         pl_conn,
    output logic        irq_done
);
    // ---------------------------------------------------------------------------------------- registers
    logic [28:2] dma_addr;
    logic        tsel, ena, busy, abort, start;
    // (MAPLE_SPEED 0x80 and the DMA protection 0x8C are accepted and not kept: nothing in this host uses them and the boot code and KallistiOS only write them; area)
    function automatic logic [31:0] merge(input logic [31:0] o, input logic [31:0] n, input logic [3:0] be);
        return {be[3] ? n[31:24] : o[31:24], be[2] ? n[23:16] : o[23:16], be[1] ? n[15:8] : o[15:8], be[0] ? n[7:0] : o[7:0]};
    endfunction
    always_comb begin
        case (p_addr)
            6'h01:   p_rdata = {3'b000, dma_addr, 2'b00} ;
            6'h04:   p_rdata = {31'd0, tsel};
            6'h05:   p_rdata = {31'd0, ena};
            6'h06:   p_rdata = {31'd0, busy};
            default: p_rdata = 32'd0;
        endcase
    end
    wire wr = p_sel && p_we;
    wire [31:0] dma_new = merge({3'b000, dma_addr, 2'b00}, p_wdata, p_be);
    always_ff @(posedge clk) begin
        start <= 1'b0; abort <= 1'b0;
        if (wr) case (p_addr)
            6'h01: dma_addr <= dma_new[28:2];
            6'h04: if (p_be[0]) tsel <= p_wdata[0];
            6'h05: if (p_be[0]) ena <= p_wdata[0];
            6'h06: if (p_be[0]) begin if (p_wdata[0] && ena && !busy) start <= 1'b1; if (!p_wdata[0]) abort <= 1'b1; end
            default: ;
        endcase
        if (rst) begin dma_addr <= '0; tsel <= 1'b0; ena <= 1'b0; start <= 1'b0; abort <= 1'b0; end
    end

    // ---------------------------------------------------------------------------------------- the units' fixed data: one ROM of 128 words
    // Area: every transfer is one 32-bit word (a write puts it in both halves of the beat and enables its own four lanes), the answers'
    // constant words come from one 128 x 32 ROM in a memory block (a registered read: `ra` -> `rq_rom` a clock later), and the word written
    // is chosen from a few sources by `wsrc` (no data register: a source stays as it is until the write is taken).
    //   0-27   the controller's device info          32-59  the card's device info       60  the card's screen information 0x02101F2F
    //   61, 62 the card's clock (2001-01-01: 0x010107D1, 0)                                  63  two free FAT entries 0xFFFCFFFC
    //   64-85  an empty card's root block, words 0-21 (the rest is zero)                     86  zero
    //   120-127 an empty card's FAT, words 120-127 (the directory's chain and the system blocks; words 0-119 are free entries)
    localparam logic [8*30-1:0] NAME = "Dreamcast Controller          ";
    localparam logic [8*30-1:0] VNAME = "Visual Memory                 ";
    localparam logic [8*60-1:0] LIC  = "Produced By or Under License From SEGA ENTERPRISES,LTD.    ";
    function automatic logic [7:0] di_byte(input int k, input logic v);          // byte k of the 112 (v: the card's)
        if (k < 4)       return k == 3 ? (v ? 8'h0E : 8'h01) : 8'h00;            // func 0x01000000 / 0x0E000000 (as little-endian words)
        else if (k < 8)  return v ? (k == 4 ? 8'h7E : k == 5 ? 8'h7E : k == 6 ? 8'h3F : 8'h40) :      // the card: 0x403F7E7E (clock), 0x00100500 (screen), 0x00410F00 (storage)
                                    (k == 4 ? 8'h00 : k == 5 ? 8'h0F : k == 6 ? 8'h06 : 8'hFE);     // 0xFE060F00
        else if (k < 12) return v ? (k == 9 ? 8'h05 : k == 10 ? 8'h10 : 8'h00) : 8'h00;
        else if (k < 16) return v ? (k == 13 ? 8'h0F : k == 14 ? 8'h41 : 8'h00) : 8'h00;
        else if (k == 16) return 8'hFF;                                          // area: all regions
        else if (k == 17) return 8'h00;                                          // connector direction
        else if (k < 48) return v ? VNAME[8 * (29 - (k - 18)) +: 8] : NAME[8 * (29 - (k - 18)) +: 8];
        else if (k < 108) return LIC[8 * (59 - (k - 48)) +: 8];
        else if (v) return k == 108 ? 8'h7C : k == 109 ? 8'h00 : k == 110 ? 8'h82 : 8'h00;  // standby 0x007C, max 0x0082
        else return k == 108 ? 8'hAE : k == 109 ? 8'h01 : k == 110 ? 8'hF4 : 8'h01;   // standby 0x01AE, max 0x01F4
    endfunction
    function automatic logic [31:0] di_word(input int w, input logic v);         // word w of the device info
        return {di_byte(4 * w + 3, v), di_byte(4 * w + 2, v), di_byte(4 * w + 1, v), di_byte(4 * w, v)};
    endfunction
    // an empty card's system blocks (241-255): the directory (241-253) is zero, the FAT (254) has every block free (0xFFFC) but the
    // directory's chain 253 -> 252 ... -> 241 (end 0xFFFA), the FAT and the root (0xFFFA each); the root (255): the format mark, colours,
    // the date of the console's first boot, the layout read back by command 10
    function automatic logic [15:0] fat_ent(input int e);
        if (e <= 240) return 16'hFFFC;
        else if (e == 241 || e >= 254) return 16'hFFFA;
        else return 16'(e - 1);
    endfunction
    function automatic logic [31:0] root_word(input int w);
        case (w)
            0, 1, 2, 3: return 32'h55555555;                    // 0x00: formatted
            4:  return 32'hFFFF_FF01;                           // 0x10: custom colour on, blue, green, red 0xFF,
            5:  return 32'h0000_0064;                           //       alpha 0x64
            12: return 32'h2711_9819;                           // 0x30: the date (BCD) 1998-11-27
            13: return 32'h0459_0000;                           //       00:00:59, Thursday
            16: return 32'h0000_00FF;                           // 0x40: last block 255, partition 0
            17: return 32'h00FE_00FF;                           //       root 255, FAT 254
            18: return 32'h00FD_0001;                           // 0x48: FAT size 1, directory 253
            19: return 32'h0005_000D;                           //       its size 13, icon 5
            20: return 32'h001F_00C8;                           // 0x50: user blocks 200, 31
            21: return 32'h0080_0000;                           //       0, 0x80
            default: return 32'd0;
        endcase
    endfunction
    function automatic logic [31:0] rom_word(input int a);
        if (a < 28) return di_word(a, 1'b0);
        if (a >= 32 && a < 60) return di_word(a - 32, 1'b1);
        if (a == 60) return 32'h0210_1F2F;
        if (a == 61) return 32'h0101_07D1;
        if (a == 63) return 32'hFFFC_FFFC;
        if (a >= 64 && a < 86) return root_word(a - 64);
        if (a >= 120) return {fat_ent(2 * a + 1), fat_ent(2 * a)};
        return 32'd0;
    endfunction
    logic [6:0]  ra;
    logic [31:0] rq_rom;
    (* romstyle = "M10K" *) logic [31:0] rom [0:127];
    initial for (int i = 0; i < 128; i++) rom[i] = rom_word(i);
    always_ff @(posedge clk) rq_rom <= rom[ra];
    // the ROM word of the card's word c while the format is written (blocks 241-253 zero, 254 the FAT, 255 the root)
    function automatic logic [6:0] fmt_ra(input logic [14:0] c);
        if (c[14:7] == 8'd255) return c[6:0] < 7'd22 ? 7'd64 + c[6:0] : 7'd86;
        if (c[14:7] == 8'd254) return c[6:0] >= 7'd120 ? c[6:0] : 7'd63;
        return 7'd86;
    endfunction

    // ---------------------------------------------------------------------------------------- the DMA
    typedef enum logic [3:0] { M_IDLE, M_D0, M_D1, M_H, M_P0, M_P1, M_FCHK, M_FMT, M_EVAL, M_WR, M_WR2, M_BW, M_BWW, M_NEXT, M_WW } mst_t;
    mst_t        st, wret;                      // wret: where M_WW goes once the write is taken
    logic [23:2] ptr;                           // the descriptor's first word (main RAM)
    logic [7:0]  plen;
    logic        portz, last, lone;
    logic [1:0]  portn;                         // the descriptor's port (PADS > 1)
    logic [23:0] hdr;                           // the request's command, recipient, sender
    logic [3:0]  fn;                            // the first parameter, the function: {clock, screen, storage, controller} (one of them, or none)
    logic [31:0] par1;                          // the second parameter (a block's location): only the block's low byte (31:24) and the phase (9:8) are kept
    logic [7:0]  r_code, r_len;                 // the answer's header
    logic [2:0]  r_kind;                        // 0 nothing (all ones), 1 header only, 2 device info, 3 condition, 5 ROM words after the function, 6 memory information, 7 block read
    logic [7:0]  wi;                            // the answer's word
    logic [14:0] ca;                            // the card's word being read / written (one counter for every use: format, memory information, block read, block write)
    logic        fmt_ok;                        // the card's root block was seen formatted (or written) since the reset
    logic [5:0]  bw_k;
    // the read of a word (main RAM, or the card's image in the aux space): rq asks, rv says it is in rword (cleared by the state that takes it)
    logic        rq, rw_wait, rv, r_aux;
    logic [23:2] raddr;
    logic [31:0] rword;
    assign m_rd_req  = rq;
    assign m_rd_aux  = r_aux;
    wire  [23:2] ra_w = r_aux ? card_word(ca) : raddr;          // the word being read: the card's (ca) or main RAM's
    assign m_rd_addr = ra_w[23:3];
    // the write of a word: the address and the source are registered; the word is chosen from the sources (held until taken)
    typedef enum logic [2:0] { W_HDR, W_FN, W_ROM, W_COND1, W_COND2, W_LOC, W_RD } wsrc_t;
    wsrc_t       wsrc;
    logic        wq, w_aux;
    logic [23:2] w_a;
    logic [31:0] wd;
    // the condition words of the port being answered: port A's inputs, or (PADS > 1) the controller B, C or D's
    logic [63:0] xd;
    always_comb case (portn)
        2'd1:    xd = px_dat[63:0];
        2'd2:    xd = px_dat[127:64];
        default: xd = px_dat[191:128];
    endcase
    wire        xsel = PULL ? portn >= 2'(PULL_FIRST) : (PADS > 1 && portn != 2'd0);
    wire [63:0] xw   = PULL ? pl_dat : xd;
    wire [31:0] cnd1 = xsel ? {xw[47:40], xw[39:32], ~xw[63:48]} : {pad_lt, pad_rt, ~pad_btn};      // right and left trigger, buttons (active low)
    wire [31:0] cnd2 = xsel ? {xw[7:0], xw[15:8], xw[23:16], xw[31:24]} : {pad_j2y, pad_j2x, pad_jy, pad_jx};
    always_comb begin
        case (wsrc)
            W_HDR:   wd = r_kind == 3'd0 ? 32'hFFFFFFFF : {r_len, hdr[15:8] | {7'd0, present}, hdr[23:16], r_code};
            W_FN:    wd = {4'd0, fn, 24'd0};                    // the function word echoed
            W_ROM:   wd = rq_rom;
            W_COND1: wd = cnd1;
            W_COND2: wd = cnd2;
            W_LOC:   wd = par1;
            default: wd = rword;                                // W_RD
        endcase
    end
    wire [23:2] wa_w = w_aux ? card_word(ca) : w_a;                                 // the word being written
    assign m_wr_req = wq; assign m_wr_aux = w_aux; assign m_wr_addr = wa_w[23:3]; assign m_wr_data = {wd, wd}; assign m_wr_be = wa_w[2] ? 8'hF0 : 8'h0F;
    // the card's image: VMU_BASE is 128 KiB aligned, so a word of the image is put next to its high bits
    function automatic logic [23:2] card_word(input logic [14:0] w);
        return {VMU_BASE[23:17], w};
    endfunction

    // the request's answer
    wire        present = portz && hdr[15:8] == 8'h20;                       // port A's main unit (answers as 0x21: the card is in slot 1)
    // ports B, C, D (PADS > 1): the main unit alone (0x60, 0xA0, 0xE0: port in 7:6, bit 5 the main unit), no sub-unit, answered with the sender as it is
    wire        xconn = PULL ? pl_conn : 1'b1;                                // (PULL: the plugged-in bit of the word asked for)
    wire        xpres = PADS > 1 && ((portn == 2'd1 && hdr[15:8] == 8'h60 && (PULL ? xconn : px_conn[0])) ||
                                     (PADS > 2 && portn == 2'd2 && hdr[15:8] == 8'hA0 && (PULL ? xconn : px_conn[1])) ||
                                     (PADS > 3 && portn == 2'd3 && hdr[15:8] == 8'hE0 && (PULL ? xconn : px_conn[2])));
    wire        pulled  = PULL && portn >= 2'(PULL_FIRST) && {1'b0, portn} < 3'(PADS);     // this frame's controller word is asked for
    wire        pl_wait = pulled && !pl_valid;                                        // (the answer is decided only once it has come)
    wire        ctl     = present || xpres;                                  // a controller is addressed
    wire        card    = portz && hdr[15:8] == 8'h01;                       // the unit in its first slot
    wire [7:0]  cmd     = hdr[7:0];
    wire [7:0]  blk     = par1[31:24];
    wire [1:0]  phase   = par1[9:8];
    wire        f_ctl   = fn[0], f_st = fn[1], f_lcd = fn[2], f_clk = fn[3];
    // the next main-RAM word to read: the descriptor's words are consecutive (raddr + 1: the descriptor, the result address, the header, the parameters, a
    // block write's words), the next descriptor is 3 + the frame's words on (the one adder)
    wire [23:2] p_next = ptr + (lone ? 22'd1 : {14'd0, plen} + 22'd3);
    // the answer, decided from a few decoded bits of the request: code, words after the header, kind, its ROM / card base, a block write first
    wire c1 = cmd == 8'd1, c34 = cmd == 8'd3 || cmd == 8'd4, c9 = cmd == 8'd9, c10 = cmd == 8'd10, c11 = cmd == 8'd11, c12 = cmd == 8'd12,
         c1314 = cmd == 8'd13 || cmd == 8'd14;
    logic [7:0] a_code, a_len; logic [2:0] a_kind; logic [6:0] a_rb; logic a_bw;
    always_comb begin
        a_code = 8'd7; a_len = 8'd0; a_kind = 3'd1; a_rb = 7'd0; a_bw = 1'b0;
        if (!ctl && !card) a_kind = 3'd0;
        else if (c1) begin a_code = 8'd5; a_len = 8'd28; a_kind = 3'd2; a_rb = card ? 7'd31 : 7'd127; end       // (ROM word 0 / 32 is answer word 1)
        else if (c34) ;
        else if (ctl) begin
            if (c9 && f_ctl) begin a_code = 8'd8; a_len = 8'd3; a_kind = 3'd3; end
            else if (c9) a_code = 8'hFE;
            else a_code = 8'hFD;
        end
        else if (c1314) ;
        else if (c10 && f_st) begin a_code = 8'd8; a_len = 8'd7; a_kind = 3'd6; end
        else if (c10 && f_lcd) begin a_code = 8'd8; a_len = 8'd2; a_kind = 3'd5; a_rb = 7'd58; end            // (ROM word 60 is answer word 2)
        else if (c11 && f_st) begin a_code = 8'd8; a_len = 8'd130; a_kind = 3'd7; end
        else if (c11 && f_clk) begin a_code = 8'd8; a_len = 8'd3; a_kind = 3'd5; a_rb = 7'd59; end            // (ROM words 61, 62)
        else if (c12 && f_st) a_bw = plen > 8'd2;                                                      // the words first, then the acknowledge
        else if (c12 && (f_lcd || f_clk)) ;
        else if (c10 || c11 || c12) a_code = 8'hFE;
        else a_code = 8'hFD;
    end
    // the source of answer word wi, and whether it is the card's (read first)
    wire        w_card = (r_kind == 3'd6 && wi >= 8'd2) || (r_kind == 3'd7 && wi >= 8'd3);
    wsrc_t      w_src;
    assign      w_src  = wi == 8'd0 ? W_HDR : w_card ? W_RD : r_kind == 3'd2 ? W_ROM :
                         wi == 8'd1 ? W_FN : r_kind == 3'd3 ? (wi == 8'd2 ? W_COND1 : W_COND2) : r_kind == 3'd7 ? W_LOC : W_ROM;
    always_ff @(posedge clk) begin
        irq_done <= 1'b0; pl_start <= 1'b0;
        if (wq && m_wr_ready) begin wq <= 1'b0; if (w_aux) ca <= ca + 15'd1; else w_a <= w_a + 22'd1; end
        if (rq && m_rd_ready) begin rq <= 1'b0; rw_wait <= 1'b1; end
        if (rw_wait && m_rd_valid) begin rw_wait <= 1'b0; rword <= ra_w[2] ? m_rd_data[63:32] : m_rd_data[31:0]; rv <= 1'b1; if (r_aux) ca <= ca + 15'd1; end
        case (st)
            M_IDLE: if (start) begin st <= M_D0; ptr <= dma_addr[23:2]; busy <= 1'b1; raddr <= dma_addr[23:2]; r_aux <= 1'b0; rq <= 1'b1; end
            M_D0: if (rv) begin
                rv <= 1'b0;
                plen <= rword[7:0]; portz <= rword[17:16] == 2'd0; portn <= rword[17:16]; last <= rword[31]; lone <= rword[10:8] != 3'd0;
                if (PULL && rword[10:8] == 3'd0 && rword[17:16] >= 2'(PULL_FIRST) && {1'b0, rword[17:16]} < 3'(PADS)) begin pl_start <= 1'b1; pl_port <= rword[17:16]; end
                if (rword[10:8] != 3'd0) begin                                  // a pattern other than 0 (NOP 7, the light gun's 2 and 4, reset 3): a lone word, nothing is sent; the list goes on unless it is the last
                    st <= M_NEXT;
                end else begin st <= M_D1; raddr <= raddr + 22'd1; rq <= 1'b1; end
            end
            M_D1: if (rv) begin rv <= 1'b0; w_a <= rword[23:2]; st <= M_H; raddr <= raddr + 22'd1; rq <= 1'b1; end
            M_H: if (rv) begin
                rv <= 1'b0;
                hdr <= rword[23:0]; fn <= 4'd0; par1 <= 32'd0;
                if (plen != 8'd0) begin st <= M_P0; raddr <= raddr + 22'd1; rq <= 1'b1; end
                else st <= M_EVAL;
            end
            M_P0: if (rv) begin
                rv <= 1'b0;
                fn <= {rword == 32'h08000000, rword == 32'h04000000, rword == 32'h02000000, rword == 32'h01000000};
                if (plen > 8'd1 && card) begin st <= M_P1; raddr <= raddr + 22'd1; rq <= 1'b1; end
                else if (card && !fmt_ok) begin st <= M_FCHK; ca <= 15'h7F80; r_aux <= 1'b1; rq <= 1'b1; end
                else st <= M_EVAL;
            end
            M_P1: if (rv) begin
                rv <= 1'b0; par1 <= {rword[31:24], 14'd0, rword[9:8], 8'd0};     // (the partition and the block's high byte are zero on a card of 256 blocks: the location echoed has only the block's low byte and the phase)
                if (!fmt_ok) begin st <= M_FCHK; ca <= 15'h7F80; r_aux <= 1'b1; rq <= 1'b1; end
                else st <= M_EVAL;
            end
            // the card's format mark (the root block's first word), then (missing) the system blocks of an empty card: blocks 241-255, 1920 words
            M_FCHK: if (rv) begin
                rv <= 1'b0; r_aux <= 1'b0; ca <= 15'h7880; ra <= 7'd86;                      // (the format starts at block 241: word 241 * 128)
                if (rword == 32'h55555555) begin fmt_ok <= 1'b1; st <= M_EVAL; end
                else st <= M_FMT;
            end
            M_FMT: begin                                                            // (the ROM's word was asked when the previous write was taken: M_WW)
                wq <= 1'b1; w_aux <= 1'b1; wsrc <= W_ROM;
                st <= M_WW; wret <= ca == 15'h7FFF ? M_EVAL : M_FMT;
                if (ca == 15'h7FFF) fmt_ok <= 1'b1;
            end
            M_EVAL: if (!pl_wait) begin
                r_len <= a_len; r_code <= a_code; r_kind <= a_kind; ra <= a_rb; wi <= 8'd0;
                ca <= a_kind == 3'd7 ? {blk, 7'd0} : a_kind == 3'd6 ? 15'h7F90 : {blk, phase, 5'd0};   // (a block read: the block, from answer word 3; memory information: root block + 0x40, from word 2; a block write: its phase)
                bw_k <= 6'd0;
                st <= a_bw ? M_BW : M_WR;
            end
            // the answer, a word at a time: the ROM's word asked (or the card's word read), then written
            M_WR: begin
                if (w_card) begin r_aux <= 1'b1; rq <= 1'b1; end                  // (otherwise this clock is the ROM's: ra was set when the word before was taken, M_WW)
                st <= M_WR2;
            end
            M_WR2: if (rv || !w_card) begin
                rv <= 1'b0; r_aux <= 1'b0;
                wq <= 1'b1; w_aux <= 1'b0; wsrc <= w_src;
                wi <= wi + 8'd1;
                st <= M_WW; wret <= wi == r_len || r_kind == 3'd0 ? M_NEXT : M_WR;
            end
            // a block write: each parameter word (main RAM) into the card
            M_BW: begin raddr <= raddr + 22'd1; r_aux <= 1'b0; rq <= 1'b1; st <= M_BWW; end
            M_BWW: if (rv) begin
                rv <= 1'b0;
                wq <= 1'b1; w_aux <= 1'b1; wsrc <= W_RD;
                bw_k <= bw_k + 6'd1;
                st <= M_WW;
                wret <= (bw_k == 6'd31 || {2'd0, bw_k} + 8'd3 >= plen) ? M_WR : M_BW;      // (then the acknowledge: kind 1)
            end
            M_WW: if (!wq || m_wr_ready) begin st <= wret; ra <= wret == M_FMT ? fmt_ra(ca + 15'd1) : ra + 7'd1; end    // (the ROM changes only once the write is taken)
            M_NEXT: begin
                r_aux <= 1'b0;
                if (last) begin st <= M_IDLE; busy <= 1'b0; irq_done <= 1'b1; end
                else begin
                    ptr <= p_next; raddr <= p_next; rq <= 1'b1; st <= M_D0;
                end
            end
            default: st <= M_IDLE;
        endcase
        if (abort) begin st <= M_IDLE; busy <= 1'b0; wq <= 1'b0; rq <= 1'b0; rv <= 1'b0; end
        if (rst) begin st <= M_IDLE; busy <= 1'b0; wq <= 1'b0; rq <= 1'b0; rw_wait <= 1'b0; rv <= 1'b0; fmt_ok <= 1'b0; r_aux <= 1'b0; end
    end
endmodule
`default_nettype wire
