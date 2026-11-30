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
// A descriptor (words in main RAM, little endian): word 0 = frame words after the header (7:0), unit port (17:16), GUN (9,
// a lone word: nothing is sent), last (31); word 1 = the result address; then the frame: header (command 7:0, recipient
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
// quit: data slot 3, docs/apf.md). Before the first command to the card is answered the root block is checked: without its format mark (16 bytes
// of 0x55) the system blocks of an empty card are written (root, FAT, directory: blocks 241-255; the 200 user blocks are left as they are).
`default_nettype none
module dc_maple #(
    parameter logic [23:0] VMU_BASE = 24'h220000            // the card's image in the aux space (byte address, 128 KiB)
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
    output logic        irq_done
);
    // ---------------------------------------------------------------------------------------- registers
    logic [28:2] dma_addr;
    logic        tsel, ena, busy, abort, start;
    logic [31:0] speed, prot;
    function automatic logic [31:0] merge(input logic [31:0] o, input logic [31:0] n, input logic [3:0] be);
        return {be[3] ? n[31:24] : o[31:24], be[2] ? n[23:16] : o[23:16], be[1] ? n[15:8] : o[15:8], be[0] ? n[7:0] : o[7:0]};
    endfunction
    always_comb begin
        case (p_addr)
            6'h01:   p_rdata = {3'b000, dma_addr, 2'b00} ;
            6'h04:   p_rdata = {31'd0, tsel};
            6'h05:   p_rdata = {31'd0, ena};
            6'h06:   p_rdata = {31'd0, busy};
            6'h20:   p_rdata = speed;
            6'h23:   p_rdata = prot;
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
            6'h20: speed <= merge(speed, p_wdata, p_be);
            6'h23: prot <= merge(prot, p_wdata, p_be);
            default: ;
        endcase
        if (rst) begin dma_addr <= '0; tsel <= 1'b0; ena <= 1'b0; speed <= '0; prot <= '0; start <= 1'b0; abort <= 1'b0; end
    end

    // ---------------------------------------------------------------------------------------- the units' fixed data
    // device info, bytes 16 on (the first 16 are the function words); the controller's and the card's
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
    // an empty card's system blocks (241-255), beat b (8 bytes, little endian) of the 960: the directory (241-253) is zero, the FAT (254)
    // has every block free (0xFFFC) but the system ones: the directory's chain 253 -> 252 ... -> 241 (end 0xFFFA), the FAT and the root
    // (0xFFFA each); the root (255): the format mark, colours, the date of the console's first boot, the layout read back by command 10
    function automatic logic [15:0] fat_ent(input logic [7:0] e);
        if (e <= 8'd240) return 16'hFFFC;
        else if (e == 8'd241 || e >= 8'd254) return 16'hFFFA;
        else return {8'h00, e - 8'd1};
    endfunction
    function automatic logic [63:0] fmt_beat(input logic [9:0] fb);
        logic [3:0] blk; logic [5:0] b;
        blk = fb[9:6]; b = fb[5:0];
        if (blk == 4'd13) return {fat_ent({b, 2'd3}), fat_ent({b, 2'd2}), fat_ent({b, 2'd1}), fat_ent({b, 2'd0})};
        if (blk != 4'd14) return 64'd0;
        case (b)
            6'd0, 6'd1: return {8{8'h55}};                          // 0x00: formatted
            6'd2:  return 64'h0000_0064_FFFF_FF01;                  // 0x10: custom colour on, blue, green, red 0xFF, alpha 0x64
            6'd6:  return 64'h0459_0000_2711_9819;                  // 0x30: the date (BCD) 1998-11-27 00:00:59, Thursday
            6'd8:  return 64'h00FE_00FF_0000_00FF;                  // 0x40: last block 255, partition 0, root 255, FAT 254
            6'd9:  return 64'h0005_000D_00FD_0001;                  // 0x48: FAT size 1, directory 253, its size 13, icon 5
            6'd10: return 64'h0080_0000_001F_00C8;                  // 0x50: user blocks 200, 31, 0, 0x80
            default: return 64'd0;
        endcase
    endfunction

    // ---------------------------------------------------------------------------------------- the DMA
    typedef enum logic [3:0] { M_IDLE, M_D0, M_D1, M_H, M_P0, M_P1, M_FCHK, M_FMT, M_EVAL, M_WR, M_BW, M_BWW, M_CP, M_CPW, M_TAIL, M_NEXT } mst_t;
    mst_t        st;
    logic [28:2] ptr;                           // the descriptor's first word
    logic [28:2] recv;
    logic [7:0]  plen, port;
    logic        last, gun;
    logic [31:0] hdr, par0, par1;
    logic [7:0]  r_code, r_dst, r_src, r_len;   // the answer's header
    logic [2:0]  r_kind;                        // 0 nothing (all ones), 1 header only, 2 controller info, 3 condition, 4 card info, 5 two fixed words, 6 copied from the card
    logic [31:0] r_w1, r_w2;                    // the fixed words of kind 5
    logic [6:0]  beat;                          // the answer's beat (two words)
    logic [31:0] cond1, cond2;
    logic        fmt_ok;                        // the card's root block was seen formatted (or written) since the reset
    logic [9:0]  fb;                            // the beat of the format being written
    logic [16:3] cp_a;                          // the card's beat being copied (offset in the image), and how many are left
    logic [6:0]  cp_n;
    logic        cp_sh;                         // the data starts in the answer's word 3 (block read): each beat straddles two of the card's
    logic [31:0] cp_prev;                       // the word carried into the next beat
    logic [5:0]  bw_k;                          // the block write's word
    logic [16:2] bw_a;                          // its place in the card's image
    // the read of a word (main RAM) or a beat (aux space): rq asks, rv says the answer is in rword / rbeat (cleared by the state that takes it)
    logic        rq, rw_wait, rv, r_aux;
    logic [28:2] raddr;
    logic [31:0] rword;
    logic [63:0] rbeat;
    assign m_rd_req  = rq;
    assign m_rd_aux  = r_aux;
    assign m_rd_addr = raddr[23:3];
    // the write of a beat: loaded when the port is free (wfree), held until taken
    logic        wq, w_aux;
    logic [23:3] w_a;
    logic [63:0] w_d;
    logic [7:0]  w_be;
    assign m_wr_req = wq; assign m_wr_aux = w_aux; assign m_wr_addr = w_a; assign m_wr_data = w_d; assign m_wr_be = w_be;
    wire         wfree = !wq || m_wr_ready;

    // answer words of the fixed kinds
    wire [5:0]  nwords = r_kind == 3'd0 ? 6'd1 : 6'd1 + r_len[5:0];
    function automatic logic [31:0] ans_word(input int i);
        if (r_kind == 3'd0) return 32'hFFFFFFFF;
        if (i == 0) return {r_len, r_src, r_dst, r_code};
        if (r_kind == 3'd2 || r_kind == 3'd4) return di_word(i - 1, r_kind == 3'd4);
        if (r_kind == 3'd5) return i == 1 ? r_w1 : i == 2 ? r_w2 : 32'd0;
        if (i == 1) return 32'h01000000;
        return i == 2 ? cond1 : cond2;
    endfunction
    wire [31:0] w_lo = ans_word({24'd0, beat, 1'b0}), w_hi = ans_word({24'd0, beat, 1'b1});
    wire        hi_ok = {beat, 1'b1} < {2'd0, nwords};

    // the request's answer
    wire        present = port == 8'd0 && hdr[15:8] == 8'h20;                  // port A's main unit
    wire        card    = port == 8'd0 && hdr[15:8] == 8'h01;                  // the unit in its first slot
    wire [7:0]  cmd     = hdr[7:0];
    wire [7:0]  blk     = par1[31:24];
    wire [1:0]  phase   = par1[9:8];
    wire        f_st    = par0 == 32'h02000000, f_lcd = par0 == 32'h04000000, f_clk = par0 == 32'h08000000;
    localparam logic [23:0] ROOT = VMU_BASE + 24'h1FE00;
    always_ff @(posedge clk) begin
        irq_done <= 1'b0;
        if (wq && m_wr_ready) wq <= 1'b0;
        if (rq && m_rd_ready) begin rq <= 1'b0; rw_wait <= 1'b1; end
        if (rw_wait && m_rd_valid) begin rw_wait <= 1'b0; rword <= raddr[2] ? m_rd_data[63:32] : m_rd_data[31:0]; rbeat <= m_rd_data; rv <= 1'b1; end
        case (st)
            M_IDLE: if (start) begin st <= M_D0; ptr <= dma_addr; busy <= 1'b1; raddr <= dma_addr; r_aux <= 1'b0; rq <= 1'b1; end
            M_D0: if (rv) begin
                rv <= 1'b0;
                plen <= rword[7:0]; port <= {6'd0, rword[17:16]}; gun <= rword[9]; last <= rword[31];
                if (rword[9]) begin
                    st <= M_NEXT; last <= 1'b1;
                end else begin st <= M_D1; raddr <= ptr + 27'd1; rq <= 1'b1; end
            end
            M_D1: if (rv) begin rv <= 1'b0; recv <= rword[28:2]; st <= M_H; raddr <= ptr + 27'd2; rq <= 1'b1; end
            M_H: if (rv) begin
                rv <= 1'b0;
                hdr <= rword; par0 <= 32'd0; par1 <= 32'd0;
                if (plen != 8'd0) begin st <= M_P0; raddr <= ptr + 27'd3; rq <= 1'b1; end
                else st <= M_EVAL;
            end
            M_P0: if (rv) begin
                rv <= 1'b0; par0 <= rword;
                if (plen > 8'd1 && card) begin st <= M_P1; raddr <= ptr + 27'd4; rq <= 1'b1; end
                else if (card && !fmt_ok) begin st <= M_FCHK; raddr <= {5'd0, ROOT[23:2]}; r_aux <= 1'b1; rq <= 1'b1; end
                else st <= M_EVAL;
            end
            M_P1: if (rv) begin
                rv <= 1'b0; par1 <= rword;
                if (!fmt_ok) begin st <= M_FCHK; raddr <= {5'd0, ROOT[23:2]}; r_aux <= 1'b1; rq <= 1'b1; end
                else st <= M_EVAL;
            end
            // the card's format mark, then (missing) the system blocks of an empty card
            M_FCHK: if (rv) begin
                rv <= 1'b0; r_aux <= 1'b0; fb <= 10'd0;
                if (rbeat == {8{8'h55}}) begin fmt_ok <= 1'b1; st <= M_EVAL; end
                else st <= M_FMT;
            end
            M_FMT: if (wfree) begin
                wq <= 1'b1; w_aux <= 1'b1; w_a <= VMU_BASE[23:3] + {7'd0, 8'd241 + {4'd0, fb[9:6]}, fb[5:0]};
                w_d <= fmt_beat(fb); w_be <= 8'hFF;
                fb <= fb + 10'd1;
                if (fb == 10'd959) begin fmt_ok <= 1'b1; st <= M_EVAL; end
            end
            M_EVAL: begin
                r_dst <= hdr[23:16]; r_src <= hdr[15:8] | {7'd0, present}; r_len <= 8'd0; r_code <= 8'd7; r_kind <= 3'd1; beat <= 7'd0;
                cond1 <= {pad_lt, pad_rt, ~pad_btn}; cond2 <= {pad_j2y, pad_j2x, pad_jy, pad_jx};
                cp_sh <= 1'b0; cp_prev <= par1; bw_k <= 6'd0; bw_a <= {blk, phase, 5'd0};
                st <= M_WR;
                if (!present && !card) r_kind <= 3'd0;
                else if (present) case (cmd)
                    8'd1: begin r_code <= 8'd5; r_len <= 8'd28; r_kind <= 3'd2; end
                    8'd3, 8'd4: ;
                    8'd9: if (par0 == 32'h01000000) begin r_code <= 8'd8; r_len <= 8'd3; r_kind <= 3'd3; end
                          else r_code <= 8'hFE;
                    default: r_code <= 8'hFD;
                endcase
                else case (cmd)
                    8'd1: begin r_code <= 8'd5; r_len <= 8'd28; r_kind <= 3'd4; end
                    8'd3, 8'd4, 8'd13, 8'd14: ;
                    8'd10: if (f_st) begin r_code <= 8'd8; r_len <= 8'd7; r_kind <= 3'd6; cp_a <= 14'h3FC8; cp_n <= 7'd3; end      // root + 0x40
                           else if (f_lcd) begin r_code <= 8'd8; r_len <= 8'd2; r_kind <= 3'd5; r_w1 <= par0; r_w2 <= 32'h02101F2F; end
                           else r_code <= 8'hFE;
                    8'd11: if (f_st) begin r_code <= 8'd8; r_len <= 8'd130; r_kind <= 3'd6; cp_a <= {blk, 6'd0}; cp_n <= 7'd64; cp_sh <= 1'b1; end
                           else if (f_clk) begin r_code <= 8'd8; r_len <= 8'd3; r_kind <= 3'd5; r_w1 <= par0; r_w2 <= 32'h010107D1; end   // (the third word, 0: the time 00:00:00)
                           else r_code <= 8'hFE;
                    8'd12: if (f_st) begin if (plen > 8'd2) st <= M_BW; end                // the words first, then the acknowledge
                           else if (!(f_lcd || f_clk)) r_code <= 8'hFE;
                    default: r_code <= 8'hFD;
                endcase
            end
            // the answer of the fixed kinds (and the first beat, header and function, of a copied one)
            M_WR: if (wfree) begin
                wq <= 1'b1; w_aux <= 1'b0; w_a <= recv[23:3] + {14'd0, beat};
                if (r_kind == 3'd6) begin
                    w_d <= {par0, r_len, r_src, r_dst, r_code}; w_be <= 8'hFF;
                    st <= M_CP; raddr <= {5'd0, VMU_BASE[23:3] + {7'd0, cp_a}, 1'b0}; r_aux <= 1'b1; rq <= 1'b1;
                end else begin
                    w_d <= {w_hi, w_lo}; w_be <= hi_ok ? 8'hFF : 8'h0F;
                    beat <= beat + 7'd1;
                    if (({beat, 1'b1} + 8'd1) >= {2'd0, nwords}) st <= M_NEXT;
                end
            end
            // a block write: each parameter word (main RAM) into the card
            M_BW: begin raddr <= ptr + 27'd5 + {21'd0, bw_k}; r_aux <= 1'b0; rq <= 1'b1; st <= M_BWW; end
            M_BWW: if (rv && wfree) begin
                rv <= 1'b0;
                wq <= 1'b1; w_aux <= 1'b1; w_a <= VMU_BASE[23:3] + {7'd0, bw_a[16:3]};
                w_d <= {rword, rword}; w_be <= bw_a[2] ? 8'hF0 : 8'h0F;
                bw_a <= bw_a + 15'd1; bw_k <= bw_k + 6'd1;
                if (bw_k == 6'd31 || {2'd0, bw_k} + 8'd3 >= plen) st <= M_WR;          // (the acknowledge: kind 1)
                else st <= M_BW;
            end
            // a copy from the card into the answer: a beat of the card read, then written (shifted by a word for a block read)
            M_CP: if (rv && wfree) begin
                rv <= 1'b0;
                wq <= 1'b1; w_aux <= 1'b0; beat <= beat + 7'd1; w_a <= recv[23:3] + {14'd0, beat} + 21'd1; w_be <= 8'hFF;
                w_d <= cp_sh ? {rbeat[31:0], cp_prev} : rbeat;
                cp_prev <= rbeat[63:32]; cp_a <= cp_a + 14'd1; cp_n <= cp_n - 7'd1;
                if (cp_n == 7'd1) begin st <= cp_sh ? M_TAIL : M_NEXT; r_aux <= 1'b0; end
                else begin raddr <= {5'd0, VMU_BASE[23:3] + {7'd0, cp_a} + 21'd1, 1'b0}; r_aux <= 1'b1; rq <= 1'b1; end
            end
            M_TAIL: if (wfree) begin
                wq <= 1'b1; w_aux <= 1'b0; w_a <= recv[23:3] + {14'd0, beat} + 21'd1; w_d <= {32'd0, cp_prev}; w_be <= 8'h0F;
                st <= M_NEXT;
            end
            M_NEXT: if (wfree) begin
                r_aux <= 1'b0;
                if (last) begin st <= M_IDLE; busy <= 1'b0; irq_done <= 1'b1; end
                else begin
                    ptr <= ptr + 27'd3 + {19'd0, plen}; raddr <= ptr + 27'd3 + {19'd0, plen}; rq <= 1'b1; st <= M_D0;
                end
            end
            default: st <= M_IDLE;
        endcase
        if (abort) begin st <= M_IDLE; busy <= 1'b0; wq <= 1'b0; rq <= 1'b0; rv <= 1'b0; end
        if (rst) begin st <= M_IDLE; busy <= 1'b0; wq <= 1'b0; rq <= 1'b0; rw_wait <= 1'b0; rv <= 1'b0; fmt_ok <= 1'b0; r_aux <= 1'b0; end
    end
endmodule
`default_nettype wire
