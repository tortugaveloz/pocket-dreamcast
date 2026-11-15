// dc_onchip.sv : the SH-4's on-chip peripherals that sh4_top does not have, at the bus (docs/periph.md 2). sh4_mem sends the
// accesses to 0xFF800000-0xFFFFFFFF out as uncached bus accesses to physical 0x1F800000-0x1FFFFFFF; this block answers
// them. Sources: Renesas SH7750 Group Hardware Manual (public): TMU (section 13), INTC (section 5), SCIF (section 14), and
// for the registers of the others only their place.
//   TMU    three 32-bit down counters (TCOR, TCNT, TCR), TSTR, TOCR; the clock Pphi/4, /16, /64, /256, /1024 (Pphi = 50 MHz,
//          half of this clock) or the RTC's 16.384 kHz (approximated by a divide of 8192); the external clocks stop the counter.
//          At underflow TCNT is reloaded from TCOR, TCR.UNF (bit 8) is set and, with UNIE (bit 5), the interrupt (TUNI0/1/2, INTEVT 0x400,
//          0x420, 0x440; the level from IPRA) is raised until software clears UNF. Channel 2's input capture is not built.
//   INTC   ICR, IPRA, IPRB, IPRC (16 bits): the TMU's levels come from IPRA (TMU0 15:12, TMU1 11:8, TMU2 7:4). The
//          interrupt (irq_*) goes to dc_top, which takes the higher of this and Holly's.
//   SCIF   FSR reads TDFE and TEND set (the transmitter is always ready), FTDR's byte goes to tx_*; FDR and the rest are
//          registers; nothing is received.
//   others BSC, DMAC, CPG, RTC, SCI, UBC: registers that keep what is written (bytes, words, longwords) and read it back.
// A register that does not exist reads 0.
`default_nettype none
module dc_onchip (
    input  logic        clk,
    input  logic        rst,
    input  logic        p_sel,
    input  logic        p_we,
    input  logic [22:2] p_addr,                 // offset from 0x1F800000: a write's (straight from the write register)
    input  logic [22:2] p_raddr,                // a read's (straight from the read register): the muxed bus address was a path into both
    input  logic [3:0]  p_be,
    input  logic [31:0] p_wdata,
    output logic [31:0] p_rdata,
    input  logic        dmte2,                  // the DMAC channel 2's transfer-end interrupt (dc_dma): INTEVT 0x680, the level of IPRC[11:8]
    output logic        irq_req,
    output logic [3:0]  irq_lvl,
    output logic [11:0] irq_code,
    output logic        tx_v,
    output logic [7:0]  tx_data
);
    wire [3:0] blk = p_addr[22:19];
    wire [5:0] reg6 = p_addr[7:2];              // word within the block's first 256 bytes
    wire       wr  = p_sel && p_we;
    wire [3:0] rblk = p_raddr[22:19];
    wire [5:0] rreg6 = p_raddr[7:2];
    function automatic logic [31:0] merge(input logic [31:0] o, input logic [31:0] n, input logic [3:0] be);
        return {be[3] ? n[31:24] : o[31:24], be[2] ? n[23:16] : o[23:16], be[1] ? n[15:8] : o[15:8], be[0] ? n[7:0] : o[7:0]};
    endfunction

    // ---------------------------------------------------------------------------------------- registers that keep their value
    // blocks 0 BSC, 4 DMAC, 8 CPG, 9 RTC, 12 SCI, 13 SCIF (its registers, but FSR), 14 UBC: a slot of 64 words each, in four RAMs of a byte
    wire        keep_blk = blk == 4'd0 || blk == 4'd4 || blk == 4'd8 || blk == 4'd9 || blk == 4'd12 || blk == 4'd13 || blk == 4'd14;
    wire        rkeep = rblk == 4'd0 || rblk == 4'd4 || rblk == 4'd8 || rblk == 4'd9 || rblk == 4'd12 || rblk == 4'd13 || rblk == 4'd14;
    wire [8:0]  rkidx = {rblk == 4'd0 ? 3'd0 : rblk == 4'd4 ? 3'd1 : rblk == 4'd8 ? 3'd2 : rblk == 4'd9 ? 3'd3 : rblk == 4'd12 ? 3'd4 : rblk == 4'd13 ? 3'd5 : 3'd6, rreg6};
    wire [8:0]  kidx = {blk == 4'd0 ? 3'd0 : blk == 4'd4 ? 3'd1 : blk == 4'd8 ? 3'd2 : blk == 4'd9 ? 3'd3 : blk == 4'd12 ? 3'd4 : blk == 4'd13 ? 3'd5 : 3'd6, reg6};
    (* ramstyle = "M10K" *) logic [7:0] kr0 [512];
    (* ramstyle = "M10K" *) logic [7:0] kr1 [512];
    (* ramstyle = "M10K" *) logic [7:0] kr2 [512];
    (* ramstyle = "M10K" *) logic [7:0] kr3 [512];
    logic [31:0] kq;
    always_ff @(posedge clk) begin
        if (wr && keep_blk && p_be[0]) kr0[kidx] <= p_wdata[7:0];
        if (wr && keep_blk && p_be[1]) kr1[kidx] <= p_wdata[15:8];
        if (wr && keep_blk && p_be[2]) kr2[kidx] <= p_wdata[23:16];
        if (wr && keep_blk && p_be[3]) kr3[kidx] <= p_wdata[31:24];
        kq <= {kr3[rkidx], kr2[rkidx], kr1[rkidx], kr0[rkidx]};
    end
    // (the RAMs answer a clock after the strobe: dc_sys captures the read word a clock after the strobe)

    // ---------------------------------------------------------------------------------------- port A (the GPIO pins)
    // PCTRA (0xFF80002C) gives each of the 16 pins 2 bits: the low one makes it an output, the high one switches the input's pull-up off; PDTRA (0xFF800030, 16 bits) holds the
    // data driven. Reading PDTRA gives the pin: the data for an output, the board's level for an input - the pulled-up 1, except
    // the two cable-detect pins (9:8) which read 0 (VGA: the Pocket's output is a progressive RGB picture). The boot code drives
    // pins and waits to read them back (SH7750 hardware manual section on the I/O ports; the cable lines: KallistiOS `vid_check_cable`).
    logic [31:0] pctra;
    logic [15:0] pdtra;
    logic [15:0] pin;
    // pins 0 and 1 are wired to each other on the board (the boot code drives one and waits for the other to follow): an input among
    // them reads what the other drives, the pulled-up 1 when that is an input too
    wire  out0 = pctra[0], out1 = pctra[2];
    always_comb begin
        for (int i = 0; i < 16; i++) pin[i] = pctra[2*i] ? pdtra[i] : !(i == 8 || i == 9);
        if (!out0) pin[0] = out1 ? pdtra[1] : 1'b1;
        if (!out1) pin[1] = out0 ? pdtra[0] : 1'b1;
    end
    wire  [31:0] m_pctra = merge(pctra, p_wdata, p_be), m_pdtra = merge({16'd0, pdtra}, p_wdata, p_be);
    always_ff @(posedge clk) begin
        if (wr && blk == 4'd0 && reg6 == 6'h0B) pctra <= m_pctra;
        if (wr && blk == 4'd0 && reg6 == 6'h0C) pdtra <= m_pdtra[15:0];
        if (rst) begin pctra <= '0; pdtra <= '0; end
    end
    // ---------------------------------------------------------------------------------------- INTC
    logic [15:0] icr, ipra, iprb, iprc;
    wire  [31:0] m_icr = merge({16'd0, icr}, p_wdata, p_be), m_ipra = merge({16'd0, ipra}, p_wdata, p_be),
                 m_iprb = merge({16'd0, iprb}, p_wdata, p_be), m_iprc = merge({16'd0, iprc}, p_wdata, p_be);
    // ---------------------------------------------------------------------------------------- TMU
    logic [2:0]  tstr;
    logic [7:0]  tocr;
    logic [31:0] tcor0, tcor1, tcor2, tcnt0, tcnt1, tcnt2;
    logic [15:0] tcr0, tcr1, tcr2;               // UNF 8, ICPF 9 (channel 2), UNIE 5, CKEG 4:3, TPSC 2:0
    logic [12:0] pre;
    function automatic logic tick(input logic [2:0] tpsc, input logic [12:0] p);
        case (tpsc)
            3'd0: tick = p[2:0] == 3'd0;                         // Pphi/4
            3'd1: tick = p[4:0] == 5'd0;                         // /16
            3'd2: tick = p[6:0] == 7'd0;                         // /64
            3'd3: tick = p[8:0] == 9'd0;                         // /256
            3'd4: tick = p[10:0] == 11'd0;                       // /1024
            3'd5: tick = p[12:0] == 13'd0;                       // the RTC's clock
            default: tick = 1'b0;                                // external
        endcase
    endfunction
    // a write to TCR: the control bits as written, UNF / ICPF only cleared (by a 0 in a lane that is written)
    function automatic logic [15:0] tcr_wr(input logic [15:0] o, input logic [31:0] n, input logic [3:0] be, input logic ch2);
        logic [15:0] m;
        m = ch2 ? 16'h03FF : 16'h013F;
        tcr_wr = (be[0] ? n[7:0] : o[7:0]) | ((be[1] ? n[15:8] : o[15:8]) << 8);
        tcr_wr = tcr_wr & m;
        if (be[1]) begin tcr_wr[8] = o[8] & n[8]; tcr_wr[9] = o[9] & n[9] & ch2; end
        else begin tcr_wr[8] = o[8]; tcr_wr[9] = o[9]; end
        tcr_wr = tcr_wr & m;
    endfunction
    // one channel's step: the counter, the flag
    task automatic step(input logic run, input logic [2:0] tpsc, inout logic [31:0] cnt, input logic [31:0] cor, inout logic [15:0] cr);
        if (run && tick(tpsc, pre)) begin
            if (cnt == 32'd0) begin cnt = cor; cr[8] = 1'b1; end
            else cnt = cnt - 32'd1;
        end
    endtask
    // One decrementer for the three channels: channel k looks at its prescaler tick in the clock whose low bits of `pre` are k (the
    // prescaler is seen up to two clocks later by channels 1 and 2: 20 ns of 100 MHz, below anything a program can see), so a
    // step is at most one channel's.
    logic [31:0] n0, n1, n2; logic [15:0] r0, r1, r2;
    wire  [1:0]  ph = pre[1:0];
    wire  [12:0] pre_k = ph == 2'd1 ? pre - 13'd1 : ph == 2'd2 ? pre - 13'd2 : pre;
    wire  [2:0]  tp_k  = ph == 2'd0 ? tcr0[2:0] : ph == 2'd1 ? tcr1[2:0] : tcr2[2:0];
    wire         run_k = ph == 2'd0 ? tstr[0] : ph == 2'd1 ? tstr[1] : ph == 2'd2 ? tstr[2] : 1'b0;
    wire         hit_a = run_k && tick(tp_k, pre_k);
    // (the step itself a clock after the decision, from registers: the prescaler is seen one clock later still by every channel, 30 ns of the 100 MHz
    //  at most, and the counters are as accurate as before at every rate a program can set)
    logic        hit_k;
    logic [2:0]  ph_o;                          // the channel of the step, one hot (hit_k is never set for the phase 3)
    always_ff @(posedge clk) begin hit_k <= hit_a; ph_o <= {ph == 2'd2, ph == 2'd1, ph == 2'd0}; if (rst) hit_k <= 1'b0; end
    wire  [31:0] cnt_q = ({32{ph_o[0]}} & tcnt0) | ({32{ph_o[1]}} & tcnt1) | ({32{ph_o[2]}} & tcnt2);
    wire  [31:0] cor_q = ({32{ph_o[0]}} & tcor0) | ({32{ph_o[1]}} & tcor1) | ({32{ph_o[2]}} & tcor2);
    // (zero of each counter, then chosen: the choice does not come before the compare)
    wire         zero_k = (ph_o[0] && tcnt0 == 32'd0) || (ph_o[1] && tcnt1 == 32'd0) || (ph_o[2] && tcnt2 == 32'd0);
    wire  [31:0] new_k = zero_k ? cor_q : cnt_q - 32'd1;
    always_comb begin
        n0 = tcnt0; n1 = tcnt1; n2 = tcnt2; r0 = tcr0; r1 = tcr1; r2 = tcr2;
        if (hit_k) begin
            if (ph_o[0]) begin n0 = new_k; if (zero_k) r0[8] = 1'b1; end
            if (ph_o[1]) begin n1 = new_k; if (zero_k) r1[8] = 1'b1; end
            if (ph_o[2]) begin n2 = new_k; if (zero_k) r2[8] = 1'b1; end
        end
    end
    always_ff @(posedge clk) begin
        pre <= pre + 13'd1;
        tcnt0 <= n0; tcnt1 <= n1; tcnt2 <= n2; tcr0 <= r0; tcr1 <= r1; tcr2 <= r2;
        if (wr && blk == 4'd11) case (reg6)
            6'h00: if (p_be[0]) tocr <= p_wdata[7:0];
            6'h01: if (p_be[0]) tstr <= p_wdata[2:0];
            6'h02: tcor0 <= merge(tcor0, p_wdata, p_be);
            6'h03: tcnt0 <= merge(n0, p_wdata, p_be);
            6'h04: tcr0 <= tcr_wr(r0, p_wdata, p_be, 1'b0);
            6'h05: tcor1 <= merge(tcor1, p_wdata, p_be);
            6'h06: tcnt1 <= merge(n1, p_wdata, p_be);
            6'h07: tcr1 <= tcr_wr(r1, p_wdata, p_be, 1'b0);
            6'h08: tcor2 <= merge(tcor2, p_wdata, p_be);
            6'h09: tcnt2 <= merge(n2, p_wdata, p_be);
            6'h0A: tcr2 <= tcr_wr(r2, p_wdata, p_be, 1'b1);
            default: ;
        endcase
        if (wr && blk == 4'd10) case (reg6)
            6'h00: icr  <= m_icr[15:0];
            6'h01: ipra <= m_ipra[15:0];
            6'h02: iprb <= m_iprb[15:0];
            6'h03: iprc <= m_iprc[15:0];
            default: ;
        endcase
        tx_v <= wr && blk == 4'd13 && reg6 == 6'h03 && p_be[0];
        tx_data <= p_wdata[7:0];
        if (rst) begin
            tstr <= '0; tocr <= '0; pre <= '0; icr <= '0; ipra <= '0; iprb <= '0; iprc <= '0;
            tcor0 <= '1; tcor1 <= '1; tcor2 <= '1; tcnt0 <= '1; tcnt1 <= '1; tcnt2 <= '1; tcr0 <= '0; tcr1 <= '0; tcr2 <= '0;
        end
    end

    // ---------------------------------------------------------------------------------------- reads
    always_comb begin
        p_rdata = 32'd0;
        if (rblk == 4'd11) case (rreg6)
            6'h00: p_rdata = {24'd0, tocr};
            6'h01: p_rdata = {29'd0, tstr};
            6'h02: p_rdata = tcor0;  6'h03: p_rdata = tcnt0;  6'h04: p_rdata = {16'd0, tcr0};
            6'h05: p_rdata = tcor1;  6'h06: p_rdata = tcnt1;  6'h07: p_rdata = {16'd0, tcr1};
            6'h08: p_rdata = tcor2;  6'h09: p_rdata = tcnt2;  6'h0A: p_rdata = {16'd0, tcr2};
            default: ;
        endcase
        else if (rblk == 4'd10) case (rreg6)
            6'h00: p_rdata = {16'd0, icr};   6'h01: p_rdata = {16'd0, ipra};
            6'h02: p_rdata = {16'd0, iprb};  6'h03: p_rdata = {16'd0, iprc};
            default: ;
        endcase
        else if (rblk == 4'd0 && rreg6 == 6'h0B) p_rdata = pctra;
        else if (rblk == 4'd0 && rreg6 == 6'h0C) p_rdata = {16'd0, pin};
        else if (rblk == 4'd13 && rreg6 == 6'h04) p_rdata = 32'h0060;           // FSR: TDFE and TEND
        else if (rkeep) p_rdata = kq;
    end

    // ---------------------------------------------------------------------------------------- the interrupt
    wire [2:0]  pend = {tcr2[8] && tcr2[5], tcr1[8] && tcr1[5], tcr0[8] && tcr0[5]};
    wire [3:0]  lv0 = pend[0] ? ipra[15:12] : 4'd0, lv1 = pend[1] ? ipra[11:8] : 4'd0, lv2 = pend[2] ? ipra[7:4] : 4'd0,
                lv3 = dmte2 ? iprc[11:8] : 4'd0;
    // (registered: the interrupt controller's output is a clock late, which a program cannot see)
    logic [3:0]  c_lvl; logic [11:0] c_code;
    always_comb begin
        c_lvl = lv0; c_code = 12'h400;
        if (lv1 > c_lvl) begin c_lvl = lv1; c_code = 12'h420; end
        if (lv2 > c_lvl) begin c_lvl = lv2; c_code = 12'h440; end
        if (lv3 > c_lvl) begin c_lvl = lv3; c_code = 12'h680; end
    end
    always_ff @(posedge clk) begin irq_lvl <= c_lvl; irq_code <= c_code; irq_req <= c_lvl != 4'd0; end
endmodule
`default_nettype wire
