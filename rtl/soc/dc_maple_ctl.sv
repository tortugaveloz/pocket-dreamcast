// dc_maple_ctl.sv : the Maple host with the controller alone (the version before the memory card: docs/periph.md 1), used when the build has VMU_OFF
// (rtl/soc/dc_maple.sv is the host with the card). Same ports, m_*_aux tied to 0.
// dc_maple.sv : Holly's Maple bus host (registers 0x005F6C00-0x005F6CFF and the DMA that walks the command list) with
// one device on port A: a standard controller (docs/periph.md 1). Sources: Marcus Comstedt's Maple page (<http://mc.pp.se/dc/maplebus.html>:
// descriptor, frame header, command and response codes, device info) and KallistiOS (kernel/arch/dreamcast/include/dc/maple.h,
// hardware/maple/{maple_queue,maple_irq,maple_init_shutdown,controller}.c: the registers, the order of the words, the
// raw condition). The wire (2 Mbit/s, CRC, the timing of a unit's answer) is not modelled: a frame is answered as
// soon as the host side has read it.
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
// The controller: command 1 -> device info (func 0x01000000, 0xFE060F00, area 0xFF, 112 bytes), 9 (func 0x01000000) -> its
// condition (buttons active low, then right and left trigger, the sticks centred on 0x80), 3 and 4 -> acknowledge,
// anything else -> unknown command (-3), another function -> function unsupported (-2).
`default_nettype none
module dc_maple_ctl (
    input  logic        clk,
    input  logic        rst,
    // registers (zero wait: p_sel is a one-clock strobe, the read word is p_rdata in that clock)
    input  logic        p_sel,
    input  logic        p_we,
    input  logic [7:2]  p_addr,
    input  logic [3:0]  p_be,
    input  logic [31:0] p_wdata,
    output logic [31:0] p_rdata,
    // the DMA master (main RAM, one beat at a time)
    output logic        m_rd_req,
    output logic        m_rd_aux,                // (always 0: no memory card in this host)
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

    // ---------------------------------------------------------------------------------------- the device
    // device info, bytes 16 on (the first 16 are the function words)
    localparam logic [8*30-1:0] NAME = "Dreamcast Controller          ";
    localparam logic [8*60-1:0] LIC  = "Produced By or Under License From SEGA ENTERPRISES,LTD.    ";
    function automatic logic [7:0] di_byte(input int k);                         // byte k of the 112
        if (k < 4)       return k == 3 ? 8'h01 : 8'h00;                          // func 0x01000000 (as a little-endian word)
        else if (k < 8)  return k == 4 ? 8'h00 : k == 5 ? 8'h0F : k == 6 ? 8'h06 : 8'hFE;     // 0xFE060F00
        else if (k < 16) return 8'h00;
        else if (k == 16) return 8'hFF;                                          // area: all regions
        else if (k == 17) return 8'h00;                                          // connector direction
        else if (k < 48) return NAME[8 * (29 - (k - 18)) +: 8];
        else if (k < 108) return LIC[8 * (59 - (k - 48)) +: 8];
        else return k == 108 ? 8'hAE : k == 109 ? 8'h01 : k == 110 ? 8'hF4 : 8'h01;   // standby 0x01AE, max 0x01F4
    endfunction
    function automatic logic [31:0] di_word(input int w);                         // word w of the device info
        return {di_byte(4 * w + 3), di_byte(4 * w + 2), di_byte(4 * w + 1), di_byte(4 * w)};
    endfunction

    // ---------------------------------------------------------------------------------------- the DMA
    typedef enum logic [3:0] { M_IDLE, M_D0, M_D1, M_H, M_P, M_EVAL, M_WR, M_NEXT } mst_t;
    mst_t        st;
    logic [28:2] ptr;                           // the word being read
    logic [28:2] recv;
    logic [7:0]  plen, port;
    logic        last, gun;
    logic [31:0] hdr;
    logic        par_ok;                        // the parameter word is the controller's function (0x01000000)
    logic [7:0]  r_code, r_dst, r_src, r_len;   // the answer's header
    logic [1:0]  r_kind;                        // 0 nothing (all ones), 1 header only, 2 device info, 3 condition
    logic [4:0]  beat;
    // the read of a word
    logic        rq, rw_wait, rds;                  // rds: the main sequence asks for a read (raddr is set with it)
    logic [28:2] raddr;
    logic [31:0] rword;
    logic        rdone;
    assign m_rd_req  = rq;
    assign m_rd_addr = raddr[23:3];
    always_ff @(posedge clk) begin
        rdone <= 1'b0;
        if (rds) rq <= 1'b1;
        if (abort) rq <= 1'b0;
        if (rq && m_rd_ready) begin rq <= 1'b0; rw_wait <= 1'b1; end
        if (rw_wait && m_rd_valid) begin rw_wait <= 1'b0; rword <= raddr[2] ? m_rd_data[63:32] : m_rd_data[31:0]; rdone <= 1'b1; end
        if (rst) begin rq <= 1'b0; rw_wait <= 1'b0; end
    end

    // answer words. The device info sits in block RAM, a beat's two words a word of the ROM (read a clock ahead: its address
    // is the beat that comes next); the condition is the pad's as the beat is written (both words in one beat).
    wire [5:0]  nwords = r_kind == 2'd0 ? 6'd1 : 6'd1 + {1'b0, r_len[4:0]};
    (* romstyle = "M10K" *) logic [63:0] di_rom [0:15];
    initial for (int b = 0; b < 16; b++) di_rom[b] = {di_word(2 * b), di_word(2 * b - 1)};
    logic [63:0] di_q;
    logic [3:0]  di_a;
    always_comb di_a = st == M_EVAL ? 4'd0 : (st == M_WR && m_wr_ready) ? 4'(beat + 5'd1) : beat[3:0];
    always_ff @(posedge clk) di_q <= di_rom[di_a];
    wire [31:0] hdr_w = {r_len, r_src, r_dst, r_code};
    wire [31:0] cond1 = {pad_lt, pad_rt, ~pad_btn}, cond2 = {pad_j2y, pad_j2x, pad_jy, pad_jx};
    logic [31:0] w_lo, w_hi;
    always_comb begin
        if (r_kind == 2'd0)      begin w_lo = 32'hFFFFFFFF; w_hi = 32'hFFFFFFFF; end
        else if (r_kind == 2'd2) begin w_lo = beat == 5'd0 ? hdr_w : di_q[31:0]; w_hi = di_q[63:32]; end
        else if (beat == 5'd0)   begin w_lo = hdr_w; w_hi = 32'h01000000; end
        else                     begin w_lo = cond1; w_hi = cond2; end
    end
    wire        hi_ok = {beat, 1'b1} < nwords;
    assign m_wr_req  = st == M_WR;
    assign m_wr_addr = recv[23:3] + {16'd0, beat};
    assign m_wr_data = {w_hi, w_lo};
    assign m_wr_be   = hi_ok ? 8'hFF : 8'h0F;

    // the request's answer
    wire        present = port == 8'd0 && hdr[15:8] == 8'h20;                  // port A's main unit
    always_ff @(posedge clk) begin
        irq_done <= 1'b0; rds <= 1'b0;
        case (st)
            M_IDLE: if (start) begin st <= M_D0; ptr <= dma_addr; busy <= 1'b1; raddr <= dma_addr; rds <= 1'b1; end
            M_D0: if (rdone) begin
                plen <= rword[7:0]; port <= {6'd0, rword[17:16]}; gun <= rword[10:8] != 3'd0; last <= rword[31];
                if (rword[10:8] != 3'd0) begin                                  // a pattern other than 0 (NOP 7, ...): a lone word, nothing is sent
                    st <= M_NEXT;
                end else begin st <= M_D1; raddr <= ptr + 27'd1; rds <= 1'b1; end
            end
            M_D1: if (rdone) begin recv <= rword[28:2]; st <= M_H; raddr <= ptr + 27'd2; rds <= 1'b1; end
            M_H: if (rdone) begin
                hdr <= rword;
                if (plen != 8'd0) begin st <= M_P; raddr <= ptr + 27'd3; rds <= 1'b1; end
                else begin par_ok <= 1'b0; st <= M_EVAL; end
            end
            M_P: if (rdone) begin par_ok <= rword == 32'h01000000; st <= M_EVAL; end
            M_EVAL: begin
                r_dst <= hdr[23:16]; r_src <= hdr[15:8]; r_len <= 8'd0; r_code <= 8'd7; r_kind <= 2'd1; beat <= 5'd0;
                if (!present) r_kind <= 2'd0;
                else case (hdr[7:0])
                    8'd1: begin r_code <= 8'd5; r_len <= 8'd28; r_kind <= 2'd2; end
                    8'd3, 8'd4: ;
                    8'd9: if (par_ok) begin r_code <= 8'd8; r_len <= 8'd3; r_kind <= 2'd3; end
                          else r_code <= 8'hFE;
                    default: r_code <= 8'hFD;
                endcase
                st <= M_WR;
            end
            M_WR: if (m_wr_ready) begin
                beat <= beat + 5'd1;
                if (({beat, 1'b1} + 6'd1) >= nwords) st <= M_NEXT;
            end
            M_NEXT: begin
                if (last) begin st <= M_IDLE; busy <= 1'b0; irq_done <= 1'b1; end
                else begin
                    ptr <= ptr + (gun ? 27'd1 : 27'd3 + {19'd0, plen}); raddr <= ptr + (gun ? 27'd1 : 27'd3 + {19'd0, plen}); rds <= 1'b1; st <= M_D0;
                end
            end
            default: st <= M_IDLE;
        endcase
        if (abort) begin st <= M_IDLE; busy <= 1'b0; end
        if (rst) begin st <= M_IDLE; busy <= 1'b0; end
    end
    assign m_rd_aux = 1'b0; assign m_wr_aux = 1'b0;
endmodule
`default_nettype wire
