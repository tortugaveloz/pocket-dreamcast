// aica_reg.sv : the AICA's registers as the two CPUs see them, its timers, its interrupts, its clocks and the
// real-time clock (docs/aica.md section 4).
//
// One bus, one master at a time (the arbiter between the ARM7 and the SH-4 is outside): `req` with `addr`, `we`,
// `be`, `wdata` and `rtc` held until the clock where `ack` is high; a write is taken in the first clock of the
// request, a read's word is on `rdata` in ack's clock (two clocks later). The registers are 16 bits at every fourth
// byte address; `be` are the two bytes.
//
// What is written is kept in a block RAM and read back from it (channels, effect levels, common registers, the
// DSP's coefficients, addresses and program). Only what the hardware here uses is also in registers, and only what
// does not read as written is read from them.
//
// Not here: the AICA's own DMA (0x2880-0x288c are kept and read back, DEXE reads 0, nothing moves), MIDI (0x2808
// reads "both buffers empty"), the external interrupt, the DSP's work memories (0x4000-0x7fff read 0).
module aica_reg (
    input  logic        clk,
    input  logic        rst,
    // the bus
    input  logic        req,
    input  logic        rtc,                    // the real-time clock's registers, not the AICA's
    input  logic        we,
    input  logic [1:0]  be,
    input  logic [14:2] addr,
    input  logic [15:0] wdata,
    output logic        ack,
    output logic [15:0] rdata,
    // a write, in the clock where it is taken (the address, the bytes and the data are the bus's)
    output logic [5:0]  kb_ch,                  // the channel whose register 0 is read: the engine gives its KYONB (0 once the voice has ended)
    input  logic        kb_q,
    output logic        ch_we,                  // a channel's register 0-17
    output logic        fx_we,                  // the effect outputs' levels (0x2000-0x207f)
    output logic        dsp_we,                 // the DSP's registers (0x3000-0x7fff)
    // the clocks
    output logic        cyc,                    // one clock for each of the sound CPU's (2.8224 MHz)
    output logic        tick,                   // one clock a sample (44.1 kHz: every 64th cyc)
    // the channel engine
    output logic [3:0]  mvol,
    output logic        mono,
    output logic [5:0]  mon_ch,
    output logic        mon_clr,
    input  logic        mon_lp,
    input  logic [1:0]  mon_sgc,
    input  logic [9:0]  mon_eg,
    input  logic [1:0]  mon_fs,
    input  logic [12:0] mon_feg,
    input  logic [15:0] mon_ca,
    // the DSP: the delay memory's size and place (0x2804; of the place's 12 bits, the 10 inside the sound RAM)
    output logic [1:0]  rbl,
    output logic [9:0]  rbp,
    // the lines
    output logic        arm_rst,                // the sound CPU held in reset (1 from reset)
    output logic        fiq,                    // to the sound CPU
    output logic        sh4_irq,                // to the main CPU's interrupt controller
    // the real-time clock set from outside (the Pocket's time at start)
    input  logic        rtc_set,
    input  logic [31:0] rtc_val
);
    // ------------------------------------------------------------------------------------------ the clocks
    // 100 MHz * 441 / 15625 = 2.8224 MHz. acc is below zero between pulses.
    logic signed [14:0] acc;
    logic [5:0]  cdiv;
    assign cyc = !acc[14];
    always_ff @(posedge clk) begin
        acc  <= acc + (cyc ? 15'sd441 - 15'sd15625 : 15'sd441);
        cdiv <= cdiv + 6'(cyc);
        tick <= cyc && cdiv == 6'd63;
        if (rst) begin acc <= -15'sd15625; cdiv <= '0; tick <= 1'b0; end
    end

    // ------------------------------------------------------------------------------------------ the bus
    logic [12:0] sw;                            // after reset every word of the RAM is cleared: sw[12] = done
    logic [1:0]  ph;
    wire         swp  = !sw[12];
    wire         take = req && ph == 2'd0 && !swp;
    wire         wr   = take && we;
    wire         awr  = wr && !rtc;
    wire         rwr  = wr && rtc;
    wire         chan = addr[14:13] == 2'b00;
    wire         com  = addr[14:11] == 4'b0101;                 // 0x2800-0x2fff
    wire  [8:0]  ci   = addr[10:2];
    wire  [15:0] q;
    assign kb_ch  = addr[12:7];
    assign ch_we  = awr && chan && !(addr[6] && |addr[5:3]);
    assign fx_we  = awr && addr[14:7] == 8'b0100_0000;
    assign dsp_we = awr && (addr[14] || addr[13:12] == 2'b11);
    aica_regram u_ram (.clk, .ra(addr[13:2]), .q,
                       .be(swp ? 2'b11 : {2{awr && !addr[14]}} & be), .wa(swp ? sw[11:0] : addr[13:2]),
                       .d(swp ? 16'd0 : wdata));

    // ------------------------------------------------------------------------------------------ timers
    // Each counts up once every 2^ctl samples and asks for its interrupt when it passes 0xff. One count of samples
    // for the three. A timer written in a sample's clock has counted first, with what it had.
    logic [7:0]  tcnt [3];
    logic [2:0]  tctl [3];
    logic [6:0]  pre;
    logic [2:0]  tw, tov;
    always_comb for (int i = 0; i < 3; i++) begin
        tw[i]  = awr && com && ci == 9'h024 + 9'(i);
        tov[i] = tick && (pre & ~(7'h7f << tctl[i])) == 7'd0 && tcnt[i] == 8'hff;
    end
    always_ff @(posedge clk) begin
        if (tick) pre <= pre + 7'd1;
        for (int i = 0; i < 3; i++) begin
            if (tick && (pre & ~(7'h7f << tctl[i])) == 7'd0) tcnt[i] <= tcnt[i] + 8'd1;
            if (tw[i] && be[0]) tcnt[i] <= wdata[7:0];
            if (tw[i] && be[1]) tctl[i] <= wdata[10:8];
            if (rst) begin tcnt[i] <= '0; tctl[i] <= '0; end
        end
        if (rst) pre <= '0;
    end

    // ------------------------------------------------------------------------------------------ interrupts
    // The sources that exist here, of the eleven: 5 (written by a CPU), 6-8 (timers A-C), 10 (every sample). The
    // same events ask both CPUs; each has its own enables and its own clears. A source asked for in the clock of its
    // clear stays asked for. The sound CPU's line is high while an enabled source is asked for, and 0x2d00 reads the
    // highest of their levels (the levels of sources 7 to 10 are those of bit 7).
    logic [4:0]  scipd, scieb, mcipd, mcieb;                    // {10, 8, 7, 6, 5}
    logic [2:0]  lv [3];                                        // SCILV0-2, bits 7, 6, 5
    wire  [4:0]  wsel = {wdata[10], wdata[8:5]} & {be[1], be[1], be[0], be[0], be[0]};
    wire  [4:0]  ev   = {tick, tov, 1'b0};
    wire  [4:0]  sact = scipd & scieb;
    wire  [2:0]  grp  = {|sact[4:2], sact[1], sact[0]};         // bits 7, 6, 5 of the levels
    wire  [2:0]  c2   = grp & (lv[2] | ~{3{|(grp & lv[2])}});
    wire  [2:0]  c1   = c2  & (lv[1] | ~{3{|(c2  & lv[1])}});
    wire  [2:0]  lreq = {|(grp & lv[2]), |(c2 & lv[1]), |(c1 & lv[0])};
    wire         cw   = awr && com;
    assign fiq     = |sact;
    assign sh4_irq = |(mcipd & mcieb);
    always_ff @(posedge clk) begin
        scipd <= (scipd & ~(cw && ci == 9'h029 ? wsel : 5'd0)) | ev | 5'(cw && ci == 9'h028 && wsel[0]);
        mcipd <= (mcipd & ~(cw && ci == 9'h02f ? wsel : 5'd0)) | ev | 5'(cw && ci == 9'h02e && wsel[0]);
        if (cw && ci == 9'h027) begin
            if (be[0]) scieb[2:0] <= wdata[7:5];
            if (be[1]) scieb[4:3] <= {wdata[10], wdata[8]};
        end
        if (cw && ci == 9'h02d) begin
            if (be[0]) mcieb[2:0] <= wdata[7:5];
            if (be[1]) mcieb[4:3] <= {wdata[10], wdata[8]};
        end
        for (int i = 0; i < 3; i++) if (cw && ci == 9'h02a + 9'(i) && be[0]) lv[i] <= wdata[7:5];
        if (rst) begin
            scipd <= '0; scieb <= '0; mcipd <= '0; mcieb <= '0;
            for (int i = 0; i < 3; i++) lv[i] <= '0;
        end
    end

    // ------------------------------------------------------------------------------------------ the rest
    logic        afsel;
    always_ff @(posedge clk) begin
        if (cw && ci == 9'h000) begin
            if (be[0]) mvol <= wdata[3:0];
            if (be[1]) mono <= wdata[15];
        end
        if (cw && ci == 9'h001) begin
            if (be[0]) rbp[7:0] <= wdata[7:0];
            if (be[1]) begin rbp[9:8] <= wdata[9:8]; rbl <= wdata[14:13]; end
        end
        if (cw && ci == 9'h003 && be[1]) begin mon_ch <= wdata[13:8]; afsel <= wdata[14]; end
        if (cw && ci == 9'h100 && be[0]) arm_rst <= wdata[0];
        if (rst) begin mvol <= '0; mono <= 1'b0; rbl <= '0; rbp <= '0; mon_ch <= '0; afsel <= 1'b0; arm_rst <= 1'b1; end
    end

    // The real-time clock: seconds, 32 bits, counted from the samples. It is written only after a 1 to its third
    // register, and the write of the high half ends that.
    // The clock starts (at power-up, not at a reset) at a date the BIOS accepts when the host gives none: it takes a date before 1998 as unset and shows its
    // Set Date/Time screen at every start. 2001-01-01 = 1,609,459,200 s since 1950, the same default as aica_null's (found on the Pocket with the real sound
    // block: the clock read 0 and the BIOS asked for the date). A reset leaves it counting, as the original's battery clock does.
    logic [31:0] rt = 32'd1609459200;
    logic [15:0] rdiv;
    logic        ren;
    wire         sec = tick && rdiv == 16'd44099;
    always_ff @(posedge clk) begin
        if (tick) rdiv <= sec ? 16'd0 : rdiv + 16'd1;
        if (sec)  rt <= rt + 32'd1;
        if (rwr) case (addr[3:2])
            2'd0:    begin if (ren) rt[31:16] <= wdata; ren <= 1'b0; end
            2'd1:    if (ren) rt[15:0] <= wdata;
            2'd2:    ren <= wdata[0];
            default: ;
        endcase
        if (rtc_set) rt <= rtc_val;
        if (rst) begin rdiv <= '0; ren <= 1'b0; end
    end

    // ------------------------------------------------------------------------------------------ reads
    // The read word is put together from the address as it was decoded in the clock before (the request's first clock): flags in registers,
    // the bus holds the address until the answer. The decode of the bus' address, the compares of `ci` and the mux were one path.
    logic        f_hi, f_rtc, f_a3, f_a2, f_chan, f_ch0;
    logic        f_c0, f_c2, f_c4, f_c5, f_c23, f_c28, f_c2e, f_c100, f_c140;
    always_ff @(posedge clk) begin
        f_hi <= addr[14]; f_rtc <= rtc; f_a3 <= addr[3]; f_a2 <= addr[2];
        f_chan <= !rtc && chan; f_ch0 <= addr[6:2] == 5'd0;
        f_c0 <= !rtc && !chan && com && ci == 9'h000;   f_c2 <= !rtc && !chan && com && ci == 9'h002;
        f_c4 <= !rtc && !chan && com && ci == 9'h004;   f_c5 <= !rtc && !chan && com && ci == 9'h005;
        f_c23 <= !rtc && !chan && com && ci == 9'h023;  f_c28 <= !rtc && !chan && com && ci == 9'h028;
        f_c2e <= !rtc && !chan && com && ci == 9'h02e;  f_c100 <= !rtc && !chan && com && ci == 9'h100;
        f_c140 <= !rtc && !chan && com && ci == 9'h140;
    end
    logic [15:0] rv;
    always_comb begin
        rv = f_hi ? 16'd0 : q;
        if (f_rtc) rv = f_a3 ? 16'd0 : f_a2 ? rt[15:0] : rt[31:16];
        else if (f_chan) begin
            if (f_ch0) begin rv[15] = 1'b0; rv[14] = kb_q; end   // KYONEX reads 0; KYONB as the engine has it (cleared when the voice ends)
        end else begin
            if (f_c0) rv = 16'h0010;                            // the version, and nothing of what was written
            if (f_c2) rv = 16'h0900;                            // MIDI: nothing received, nothing waiting to go
            // the amplitude envelope up to 0x3bf, anything quieter as 0x1fff
            if (f_c4) rv = afsel ? {mon_lp, mon_fs, mon_feg} : {mon_lp, mon_sgc, &mon_eg[9:6] ? 13'h1fff : {3'b000, mon_eg}};
            if (f_c5) rv = mon_ca;
            if (f_c23) rv[0] = 1'b0;                            // DEXE
            if (f_c28) rv = {5'd0, scipd[4], 1'b0, scipd[3:0], 5'd0};
            if (f_c2e) rv = {5'd0, mcipd[4], 1'b0, mcipd[3:0], 5'd0};
            if (f_c100) rv = {15'd0, arm_rst};
            if (f_c140) rv = {13'd0, lreq};
        end
    end
    assign mon_clr = ph == 2'd1 && !we && !rtc && com && ci == 9'h004;
    always_ff @(posedge clk) begin
        ack <= 1'b0;
        case (ph)
            2'd0:    if (take) ph <= 2'd1;
            2'd1:    begin rdata <= rv; ack <= 1'b1; ph <= 2'd2; end
            default: ph <= 2'd0;
        endcase
        if (swp) sw <= sw + 13'd1;
        if (rst) begin ph <= '0; sw <= '0; ack <= 1'b0; end
    end
endmodule
