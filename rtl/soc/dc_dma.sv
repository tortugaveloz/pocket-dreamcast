// dc_dma.sv : the two DMA engines the games use to feed Holly, from public sources (docs/periph.md 4):
//   PVR DMA  the SH-4's DMAC channel 2 (external request, memory to device, 32-byte units, burst) with Holly's three registers
//            0x005F6800 destination (a system-bus address: the TA FIFO 0x10000000, YUV 0x10800000, the texture memory 0x11000000 /
//            0x13000000, or video memory 0x04000000 / 0x05000000), 0x005F6804 length in bytes, 0x005F6808 start / busy.
//            KallistiOS `pvr_dma.c`/`dmac.c`: SAR2 = the source (physical, 32-byte aligned), DMATCR2 = length / 32, CHCR2 =
//            SM 1 (increment) << 12 | RS 2 << 8 | TM 1 << 7 | TS 4 << 4 | IE << 2 | DE, DMAOR = 0x8201 (the BIOS sets it).
//            The transfer starts when Holly's start is written and CHCR2.DE and DMAOR.DME are set; it reads 32 bytes at a time
//            from main RAM and writes them as a burst to the destination through dc_top's write queue. At its end DMATCR2 = 0,
//            CHCR2.TE = 1 (software clears CHCR2; with IE the DMTE2 interrupt, INTEVT 0x680), ISTNRM bit 19.
//   G2 DMA   channel 0 of Holly's G2 DMA (the sound RAM), registers 0x005F7800 + 4 n: G2 address (sound RAM 0x00800000 + x, 32-byte
//            aligned), SH-4 address, size (bit 31: clear the enable at the end), direction (0 = SH-4 to G2), trigger select,
//            enable, start, suspend. Written as KallistiOS `g2dma.c` does: enable 1, start 1. The data goes to the sound block's
//            main-CPU port as 32-bit words. Direction 1 (sound RAM to SH-4) is not built. The end is ISTNRM bit 15.
// Not built: the other G2 channels, the suspend and protection registers' effects, the DMAC's other channels, DMAOR's AE / NMIF,
// the DMAC's cycle-steal and byte/word unit modes (the unit is the 32-byte burst, as the games use it).
`default_nettype none
module dc_dma (
    input  logic        clk,
    input  logic        rst,
    // Holly's registers (page 0x5F68 / 0x5F78): strobe, write, 0x5F6800..: address bits 15:2
    input  logic        h_sel,
    input  logic        h_we,
    input  logic [15:2] h_addr,                 // a write's (from the write register)
    input  logic [15:2] h_raddr,                // a read's (from the read register)
    input  logic [3:0]  h_be,
    input  logic [31:0] h_wdata,
    output logic [31:0] h_rdata,
    output logic        h_hit,
    // the SH-4's DMAC registers (0xFFA000xx): word index 7:2 from the block
    input  logic        c_sel,
    input  logic        c_we,
    input  logic [7:2]  c_addr,                 // a write's
    input  logic [7:2]  c_raddr,                // a read's
    input  logic [3:0]  c_be,
    input  logic [31:0] c_wdata,
    output logic [31:0] c_rdata,
    output logic        c_hit,
    output logic        dmte2,                  // CHCR2.TE with IE: the DMAC's interrupt (a level)
    // interrupts of Holly
    output logic        pvr_end,                // a pulse: ISTNRM bit 19
    output logic        g2_end,                 // a pulse: ISTNRM bit 15
    // main RAM reads (bursts of four beats, dc_bmux master)
    output logic        m_rd_req,
    output logic [23:3] m_rd_addr,
    output logic        m_rd_burst,             // the PVR DMA reads its 32-byte unit as one burst (four beats), the G2 DMA a beat
    input  logic        m_rd_ready,
    input  logic        m_rd_valid,
    input  logic [63:0] m_rd_data,
    input  logic        m_rd_last,
    // writes to the destination (dc_top's second write source)
    output logic        w_req,
    output logic [28:3] w_addr,
    output logic [63:0] w_data,
    output logic        w_burst,
    output logic        w_last,
    input  logic        w_ready,
    // the sound block's main-CPU port (words)
    output logic        s_req,
    output logic [1:0]  s_sel,
    output logic [20:2] s_addr,
    output logic [31:0] s_wdata,
    input  logic        s_ack
);
    function automatic logic [31:0] merge(input logic [31:0] o, input logic [31:0] n, input logic [3:0] be);
        return {be[3] ? n[31:24] : o[31:24], be[2] ? n[23:16] : o[23:16], be[1] ? n[15:8] : o[15:8], be[0] ? n[7:0] : o[7:0]};
    endfunction
    // ---------------------------------------------------------------------------------------- registers
    // (the registers keep only the bits that do something: addresses are 32-byte aligned and below 2^29, lengths below 2^25, the control
    //  registers' defined bits; the rest read as zero. DAR2 is not used by the DMA to Holly: it reads back what is written, 32 bits wide.)
    logic [28:5] sar2s;
    logic [31:0] dar2;
    logic [23:0] tcr2s;
    logic [15:0] chcr2s, dmaors;
    logic [28:5] pv_dsts;
    logic [24:5] pv_lens;
    wire  [31:0] sar2 = {3'd0, sar2s, 5'd0}, tcr2 = {8'd0, tcr2s}, chcr2 = {16'd0, chcr2s}, dmaor = {16'd0, dmaors};
    wire  [31:0] pv_dst = {3'd0, pv_dsts, 5'd0}, pv_len = {7'd0, pv_lens, 5'd0};
    logic        pv_go, pv_busy;
    logic [28:5] g_g2as, g_sh4s;
    logic        g_size31;
    logic [24:0] g_sizel;
    wire  [31:0] g_size = {g_size31, 6'd0, g_sizel};     // bit 31 (clear the enable at the end) and the length (the other bits are not kept)
    logic [7:0]  g_trigs;
    wire  [31:0] g_g2a = {3'd0, g_g2as, 5'd0}, g_sh4 = {3'd0, g_sh4s, 5'd0}, g_trig = {24'd0, g_trigs};
    logic        g_dir, g_en, g_go, g_busy;
    wire pv_hit = h_addr[15:2] == 14'h1A00 || h_addr[15:2] == 14'h1A01 || h_addr[15:2] == 14'h1A02;       // 0x5F6800 / 04 / 08 (the write's)
    wire g2_hit = h_addr[15:5] == 11'h3C0;                                                                // 0x5F7800 - 0x5F781F
    wire pv_rhit = h_raddr[15:2] == 14'h1A00 || h_raddr[15:2] == 14'h1A01 || h_raddr[15:2] == 14'h1A02;   // the read's
    wire g2_rhit = h_raddr[15:5] == 11'h3C0;
    assign h_hit = pv_rhit || g2_rhit;
    always_comb begin
        h_rdata = 32'd0;
        if (pv_rhit) case (h_raddr[3:2]) 2'd0: h_rdata = pv_dst; 2'd1: h_rdata = pv_len; default: h_rdata = {31'd0, pv_busy}; endcase
        else if (g2_rhit) case (h_raddr[4:2])
            3'd0: h_rdata = g_g2a; 3'd1: h_rdata = g_sh4; 3'd2: h_rdata = g_size; 3'd3: h_rdata = {31'd0, g_dir};
            3'd4: h_rdata = g_trig; 3'd5: h_rdata = {31'd0, g_en}; 3'd6: h_rdata = {31'd0, g_busy}; default: h_rdata = 32'd0;
        endcase
    end
    assign c_hit = c_raddr == 6'd8 || c_raddr == 6'd9 || c_raddr == 6'd10 || c_raddr == 6'd11 || c_raddr == 6'd16;
    always_comb begin
        c_rdata = 32'd0;
        case (c_raddr) 6'd8: c_rdata = sar2; 6'd9: c_rdata = dar2; 6'd10: c_rdata = tcr2; 6'd11: c_rdata = chcr2; 6'd16: c_rdata = dmaor; default: ; endcase
    end
    assign dmte2 = chcr2[1] && chcr2[2];

    // ---------------------------------------------------------------------------------------- the engine
    typedef enum logic [2:0] { D_IDLE, D_RD, D_RDW, D_GW, D_NEXT, D_PV, D_GA, D_GB } d_t;   // D_PV: the PVR DMA (the ring's logic); the others are the G2 DMA's
    d_t          d;
    logic        who;                           // 0 PVR DMA, 1 G2 DMA
`ifndef RING_LEAN
    logic [63:0] dbuf;                          // the G2 DMA's beat in flight (one 64-bit beat at a time: the area of a 256-bit buffer is not worth the speed)
`endif
    assign m_rd_burst = !who;                   // the PVR DMA reads 32-byte units as bursts of four beats, the G2 DMA a beat at a time
    // The PVR DMA's reads and writes overlap: the main RAM's 32-byte units come into an 8-beat ring (a block RAM; the beats of the next unit are asked
    // for while the beats of this one go out, and dc_bmux takes a second read while the first one's data is on its way), the writer takes a beat from it
    // every second clock (an output register in front of the port, as the TA's input FIFO has it). `res` beats are reserved for requests made or in the
    // ring or at the port, so a request is made only when 4 are free. (Before, a unit was read one beat at a time: 16 clocks a beat, the TA's input
    // starved at 0.5 byte a clock, docs/profile-jsr.md 4.2; then as one burst but not overlapped with its writes: docs/prof-soc.md.)
`ifndef RING_LEAN
    logic [63:0] od;                            // the beat at the port (w_req says it is valid)
`endif
    logic [1:0]  wb;                            // its place in the unit
    logic [2:0]  rw, rr;                        // the ring's pointers
    logic [3:0]  fn;                            // the beats in the ring
    logic [3:0]  res;                           // beats asked for, in the ring or at the port
    logic        fpend;                         // a read of the ring is under way (RING_LEAN: the first clock of it)
    logic [63:0] fq;
    logic [1:0]  infl;                          // units being read (accepted, their last beat not yet back)
`ifdef RING_LEAN
    logic [19:0] ru;                            // units still to ask for (the port's address m_rd_addr is the next unit's, advanced when a request is taken; the end is the last beat of the last unit)
`else
    logic [19:0] ru, wu;                        // units still to ask for / to write
    logic [23:3] rsrc;
`endif
    logic        pe;                            // the PVR engine is running
    wire         take = pe && w_req && w_ready;
    wire         rpush = pe && m_rd_valid;
`ifdef RING_LEAN
    // RING_LEAN (a bisect / area switch): the ring RAM's own output register is the port register (no `od`: 64 registers less), at a beat every third clock (12 clocks a unit,
    // the reads' own floor is 16) and the G2 DMA's beat goes through slot 0 of the same RAM (no `dbuf`: 64 registers less); the engines never run together.
    wire         rrd  = 1'b0;
    wire         g2push = (d == D_RDW) && m_rd_valid;
    gpu_sdpram #(.W(64), .D(8), .OREG(1'b1)) u_ring (.clk, .we(rpush || g2push), .wa(pe ? rw : 3'd0), .wd(m_rd_data), .ra(pe ? rr : 3'd0), .q(fq));
`else
    wire         rrd  = fn != 4'd0 && !fpend && (!w_req || take);
    gpu_sdpram #(.W(64), .D(8)) u_ring (.clk, .we(rpush), .wa(rw), .wd(m_rd_data), .ra(rr), .q(fq));
`endif
    logic        wh;                            // the G2 DMA's word of the beat
    logic [28:3] dst;
    logic [24:0] left;
    logic [23:3] src;                           // the G2 DMA's next beat of main RAM
    logic [20:2] gw;                            // the next sound-block word of the G2 DMA
    logic        te_set;
    wire pv_ready = pv_go && chcr2[0] && dmaor[0];
    wire g2_ready = g_go && g_en && !g_dir;
    assign w_addr  = dst;
`ifdef RING_LEAN
    assign w_data  = fq;
`else
    assign w_data  = od;
`endif
    assign w_burst = 1'b1;
    assign w_last  = wb == 2'd3;
    assign s_sel   = g_g2a[23] ? 2'd2 : 2'd0;
    assign s_addr  = gw;
`ifdef RING_LEAN
    assign s_wdata = wh ? fq[63:32] : fq[31:0];
`else
    assign s_wdata = wh ? dbuf[63:32] : dbuf[31:0];
`endif
    wire [31:0] chcr_n = merge(chcr2, c_wdata, c_be);
    always_ff @(posedge clk) begin
        pvr_end <= 1'b0; g2_end <= 1'b0;
        // ---- Holly's registers
        if (h_sel && h_we) begin
            if (pv_hit) case (h_addr[3:2])
                2'd0: pv_dsts <= merge(pv_dst, h_wdata, h_be) >> 5;
                2'd1: pv_lens <= merge(pv_len, h_wdata, h_be) >> 5;
                default: if (h_be[0] && h_wdata[0]) begin pv_go <= 1'b1; pv_busy <= 1'b1; end
            endcase
            if (g2_hit) case (h_addr[4:2])
                3'd0: g_g2as <= merge(g_g2a, h_wdata, h_be) >> 5;
                3'd1: g_sh4s <= merge(g_sh4, h_wdata, h_be) >> 5;
                3'd2: begin g_size31 <= merge(g_size, h_wdata, h_be) >> 31; g_sizel <= merge(g_size, h_wdata, h_be); end
                3'd3: if (h_be[0]) g_dir <= h_wdata[0];
                3'd4: g_trigs <= merge(g_trig, h_wdata, h_be);
                3'd5: if (h_be[0]) g_en <= h_wdata[0];
                3'd6: if (h_be[0] && h_wdata[0]) begin g_go <= 1'b1; g_busy <= 1'b1; end
                default: ;
            endcase
        end
        // ---- the DMAC's
        if (c_sel && c_we) case (c_addr)
            6'd8:  sar2s <= merge(sar2, c_wdata, c_be) >> 5;
            6'd9:  dar2 <= merge(dar2, c_wdata, c_be);
            6'd10: tcr2s <= merge(tcr2, c_wdata, c_be);
            6'd11: begin
                chcr2s <= {chcr_n[15:2], chcr_n[1] & chcr2[1], chcr_n[0]};                     // TE only falls (a 0 written)
                if (c_be[0] && !c_wdata[0] && d != D_IDLE && !who) begin d <= D_IDLE; pv_busy <= 1'b0; pv_go <= 1'b0; m_rd_req <= 1'b0; w_req <= 1'b0; pe <= 1'b0; end    // DE cleared: stop
            end
            6'd16: dmaors <= merge(dmaor, c_wdata, c_be);
            default: ;
        endcase
        // ---- the PVR DMA: the ring (reader, ring, writer)
        infl <= infl + ((pe && m_rd_req && m_rd_ready) ? 2'd1 : 2'd0) - ((m_rd_valid && m_rd_last) ? 2'd1 : 2'd0);
        if (pe) begin
            begin : ring_blk
                logic issue;
                issue = !m_rd_req && ru != 20'd0 && res <= 4'd4;
                if (m_rd_req && m_rd_ready) m_rd_req <= 1'b0;
`ifdef RING_LEAN
                if (m_rd_req && m_rd_ready) m_rd_addr <= m_rd_addr + 21'd4;
                if (issue) begin m_rd_req <= 1'b1; ru <= ru - 20'd1; end
`else
                if (issue) begin m_rd_req <= 1'b1; m_rd_addr <= rsrc; rsrc <= rsrc + 21'd4; ru <= ru - 20'd1; end
`endif
                res <= res + (issue ? 4'd4 : 4'd0) - (take ? 4'd1 : 4'd0);
                if (rpush) rw <= rw + 3'd1;
`ifdef RING_LEAN
                fn <= fn + (rpush ? 4'd1 : 4'd0) - (take ? 4'd1 : 4'd0);
                if (take) rr <= rr + 3'd1;
                fpend <= fn != 4'd0 && !w_req && !fpend;             // the ring's output is at the head's address from the clock before this one, the beat is in the output register two clocks later
`else
                fn <= fn + (rpush ? 4'd1 : 4'd0) - (rrd ? 4'd1 : 4'd0);
                if (rrd) rr <= rr + 3'd1;
                fpend <= rrd;
`endif
                if (take) begin
                    w_req <= 1'b0; wb <= wb + 2'd1; dst <= dst + 26'd1;
                    if (wb == 2'd3) begin
`ifdef RING_LEAN
                        tcr2s <= tcr2s - 24'd1;
                        if (ru == 20'd0 && res == 4'd1) begin                           // (nothing left to ask for, and this is the only beat asked for that is not yet gone)
                            pe <= 1'b0; d <= D_IDLE; pv_go <= 1'b0; pv_busy <= 1'b0; pvr_end <= 1'b1; tcr2s <= 24'd0; chcr2s[1] <= 1'b1; sar2s <= {sar2s[28:24], 19'(m_rd_addr >> 2)};
`else
                        tcr2s <= tcr2s - 24'd1; wu <= wu - 20'd1;
                        if (wu == 20'd1) begin
                            pe <= 1'b0; d <= D_IDLE; pv_go <= 1'b0; pv_busy <= 1'b0; pvr_end <= 1'b1; tcr2s <= 24'd0; chcr2s[1] <= 1'b1; sar2s <= {sar2s[28:24], 19'(rsrc >> 2)};
`endif
                        end
                    end
                end
`ifdef RING_LEAN
                if (fpend) w_req <= 1'b1;
`else
                if (fpend) begin w_req <= 1'b1; od <= fq; end
`endif
            end
        end
        // ---- the transfer
        case (d)
            D_IDLE: begin
                if (pv_ready && infl == 2'd0) begin
                    who <= 1'b0; dst <= pv_dst[28:3];
                    if (pv_len[24:0] == 25'd0) begin pv_go <= 1'b0; pv_busy <= 1'b0; pvr_end <= 1'b1; tcr2s <= 24'd0; chcr2s[1] <= 1'b1; sar2s <= {sar2s[28:24], 19'((sar2[23:3] + 21'd1) >> 2)}; end   // (nothing to send)
                    else begin
`ifdef RING_LEAN
                        d <= D_PV; pe <= 1'b1; ru <= pv_len[24:5]; m_rd_addr <= sar2[23:3]; wb <= 2'd0; rw <= 3'd0; rr <= 3'd0; fn <= 4'd0; res <= 4'd0; fpend <= 1'b0;
`else
                        d <= D_PV; pe <= 1'b1; ru <= pv_len[24:5]; wu <= pv_len[24:5]; rsrc <= sar2[23:3]; wb <= 2'd0; rw <= 3'd0; rr <= 3'd0; fn <= 4'd0; res <= 4'd0; fpend <= 1'b0;
`endif
                    end
                end
                else if (g2_ready) begin who <= 1'b1; src <= g_sh4[23:3]; wh <= 1'b0; gw <= g_g2a[20:2]; left <= g_sizel; d <= g_sizel == 25'd0 ? D_NEXT : D_RD; end
            end
            D_RD: begin m_rd_req <= 1'b1; m_rd_addr <= src; d <= D_RDW; end
            D_RDW: begin
                if (m_rd_req && m_rd_ready) m_rd_req <= 1'b0;
`ifdef RING_LEAN
                if (m_rd_valid) begin wh <= 1'b0; d <= D_GA; end          // (the beat is written to slot 0; it is in the output register three clocks after)
`else
                if (m_rd_valid) begin dbuf <= m_rd_data; wh <= 1'b0; d <= D_GW; s_req <= 1'b1; end
`endif
            end
`ifdef RING_LEAN
            D_GA: d <= D_GB;
            D_GB: begin s_req <= 1'b1; d <= D_GW; end
`endif
            D_GW: if (s_req && s_ack) begin
                wh <= 1'b1; gw <= gw + 19'd1;
                if (wh) begin s_req <= 1'b0; d <= D_NEXT; end
            end
            D_NEXT: begin
                if (left <= 32'd8) begin
                    d <= D_IDLE; g_go <= 1'b0; g_busy <= 1'b0; g2_end <= 1'b1; if (g_size[31]) g_en <= 1'b0;
                end else begin left <= left - 32'd8; src <= src + 21'd1; d <= D_RD; end
            end
            D_PV: ;                                     // (the ring's logic above runs the PVR transfer)
            default: d <= D_IDLE;
        endcase
        if (rst) begin
            d <= D_IDLE; m_rd_req <= 1'b0; w_req <= 1'b0; s_req <= 1'b0;
            pe <= 1'b0; infl <= 2'd0; fpend <= 1'b0; fn <= 4'd0; res <= 4'd0;
            pv_go <= 1'b0; pv_busy <= 1'b0; g_go <= 1'b0; g_busy <= 1'b0; g_en <= 1'b0; g_dir <= 1'b0;
            sar2s <= '0; dar2 <= '0; tcr2s <= '0; chcr2s <= '0; dmaors <= '0; pv_dsts <= '0; pv_lens <= '0; g_g2as <= '0; g_sh4s <= '0; g_size31 <= 1'b0; g_sizel <= '0; g_trigs <= '0;
        end
    end
endmodule
`default_nettype wire
