// aica_top.sv : the Dreamcast's sound block. The ARM7 sound CPU, the registers with the timers and the interrupts, the
// 64 channels, the effects DSP and the output mixer, with what joins them:
//   * one bus for the two CPUs. The sound CPU (its memory port) and the main CPU (a 32-bit port, for the G2 bus's
//     side) are served one access at a time, in turns when both ask. An access is taken into registers when it
//     starts and goes to the registers (16 bits) or to the sound RAM, as one or two 16-bit halves.
//   * one port to the sound RAM, in 16-bit words, for the DSP, the channels and the CPUs' bus, in that order: an
//     access that has started is not taken back.
//   * after reset, the copies of the registers that the blocks keep in their own RAMs (the channels' registers, the
//     effect levels, the DSP's program) are written with 0 through the bus, as the registers block clears its own.
// docs/aica.md 8.
// NO_AUDIO (docs/profile-jsr.md): for performance work, the sound output is taken out in two levels (the sound is put back at the end).
//   NO_AUDIO=1: the channel engine, the DSP and the mixer are not built (the AICA_STUBCH stub below: every voice reads as ended, the output is 0);
//               the sound RAM, the registers with their timers and the ARM7 stay, so the game's sound driver uploads its program and handshakes as before.
//   NO_AUDIO=2 (macros NO_AUDIO and NO_AUDIO_ARM): also the ARM7 is not built (it never runs: no fetches of the sound RAM either); the registers and the sound RAM stay.
`ifdef NO_AUDIO
`define AICA_STUBCH_ON
`endif
`ifdef AICA_STUBCH
`define AICA_STUBCH_ON
`endif
module aica_top #(
    parameter FX = 1                            // 0: no effects DSP and no output mixer for it (docs/audio-cuts.md): the channels' sends go nowhere, the CD is not mixed
) (
    input  logic        clk,
    input  logic        rst,
    // the main CPU's side: s_req with the rest held until s_ack; the data of a read in that clock
    input  logic        s_req,
    input  logic        s_we,
    input  logic [1:0]  s_sel,                  // 0 the registers, 1 the real-time clock, 2 the sound RAM
    input  logic [3:0]  s_be,                   // the bytes wanted, of a read too
    input  logic [20:2] s_addr,
    input  logic [31:0] s_wdata,
    output logic        s_ack,
    output logic [31:0] s_rdata,
    output logic        sh4_irq,
    // the sound RAM, 2 MiB in 16-bit words: req with the rest held until ack, a read's word in ack's clock
    output logic        ram_req,
    output logic        ram_we,
    output logic [1:0]  ram_be,
    output logic [19:0] ram_addr,
    output logic [15:0] ram_wdata,
    input  logic        ram_ack,
    input  logic [15:0] ram_rdata,
    // the CD's sample, the real-time clock set from outside
    input  logic [15:0] cd_l,
    input  logic [15:0] cd_r,
    input  logic        rtc_set,
    input  logic [31:0] rtc_val,
    // the sample: 44.1 kHz
    output logic        smp_valid,
    output logic [15:0] out_l,
    output logic [15:0] out_r,
    // eight flags that stay set (a look inside for the Pocket build, macro DBG_AUD in core_top): sample valid, a sample not 0, the sound CPU's
    // reset released, 256 of its fetches, its fast interrupt, a write by it, a write by the main CPU to the sound RAM, a channel reading the RAM
    output logic [7:0]  dbg_f
);
    // ------------------------------------------------------------------------------------------- the blocks
    logic        m_req, m_we, m_byte, m_fetch, m_ack;
    logic [31:0] m_addr, m_wdata;
    logic        arm_rst, fiq, cyc, tick;
    logic        r_req, r_we, r_ack;
    logic [1:0]  r_be;
    logic [14:2] r_addr;
    logic [15:0] w16, r_rdata;
    logic        ch_we, fx_we, dsp_we;
    logic [3:0]  mvol;
    logic        mono, mon_clr, mon_lp;
    logic [5:0]  mon_ch;
    logic [1:0]  mon_sgc, mon_fs, rbl;
    logic [9:0]  mon_eg, rbp;
    logic [12:0] mon_feg;
    logic [15:0] mon_ca;
    logic        ch_req, ch_ack, dsp_req, dsp_mwe, dsp_ack, mix_we, run;
    logic [19:0] ch_addr, dsp_addr;
    logic [15:0] dsp_wdata, ef_data;
    logic [3:0]  mix_sel, ef_addr;
    logic [20:0] mix_val;
    logic signed [20:0] fx_l, fx_r;
    logic [31:0] c_rdata;

    logic [7:0] dbg_n;
    always_ff @(posedge clk) begin
        if (smp_valid) begin dbg_f[0] <= 1'b1; if (out_l != 16'd0 || out_r != 16'd0) dbg_f[1] <= 1'b1; end
        if (!arm_rst) dbg_f[2] <= 1'b1;
        if (m_req && m_fetch && m_ack && !arm_rst) begin if (dbg_n != 8'hFF) dbg_n <= dbg_n + 8'd1; else dbg_f[3] <= 1'b1; end
        if (fiq) dbg_f[4] <= 1'b1;
        if (m_req && m_we && m_ack) dbg_f[5] <= 1'b1;
        if (s_req && s_we && s_ack && s_sel == 2'd2) dbg_f[6] <= 1'b1;
        if (ch_req) dbg_f[7] <= 1'b1;
        if (rst) begin dbg_f <= '0; dbg_n <= '0; end
    end
`ifdef NO_AUDIO
  `ifdef NO_AUDIO_ARM
    // (NO_AUDIO=2) no sound CPU: it never asks for the bus
    assign m_req = 1'b0; assign m_we = 1'b0; assign m_byte = 1'b0; assign m_fetch = 1'b0; assign m_addr = '0; assign m_wdata = '0;
  `else
    arm7_core u_arm (.clk, .rst(rst || arm_rst), .fiq, .irq(1'b0), .cyc, .m_req, .m_we, .m_byte, .m_fetch, .m_addr,
                     .m_wdata, .m_ack, .m_rdata(c_rdata));
  `endif
`else
    arm7_core u_arm (.clk, .rst(rst || arm_rst), .fiq, .irq(1'b0), .cyc, .m_req, .m_we, .m_byte, .m_fetch, .m_addr,
                     .m_wdata, .m_ack, .m_rdata(c_rdata));
`endif
    aica_reg u_reg (.clk, .rst, .req(r_req), .rtc(c_rtc), .we(r_we), .be(r_be), .addr(r_addr), .wdata(w16), .ack(r_ack),
                    .rdata(r_rdata), .ch_we, .fx_we, .dsp_we, .cyc, .tick, .mvol, .mono, .mon_ch, .mon_clr, .mon_lp,
                    .mon_sgc, .mon_eg, .mon_fs, .mon_feg, .mon_ca, .rbl, .rbp, .arm_rst, .fiq, .sh4_irq, .rtc_set,
                    .rtc_val);
`ifdef AICA_STUBCH_ON
    // (experiment, macro AICA_STUBCH: no channel engine) the sound CPU, its timers and the sound RAM are kept, so the game's sound driver
    // runs and answers the main CPU as before; the 64 channels are not built: every channel reads as finished (the loop-end flag set, the
    // release state, the envelope at full attenuation), so the driver takes every voice as ended at once (the cutscenes do not wait for
    // the voices), and the output is silence at the sample rate. For performance and timing experiments only: there is no sound.
    assign ch_req = 1'b0; assign ch_addr = '0;
    // (the current address moves on one sample a sample period, as if every voice played at its own rate: a driver that follows the playing
    // position to refill a streamed voice sees it advance)
    logic [15:0] st_ca;
`ifdef AICA_STUBCH_CA0
    // (AICA_STUBCH_CA0: the current address stays at 0, as for a voice never keyed on: SF3 3rd Strike's driver waits at the Capcom logo for
    // ever when it moves (Flycast with the same stub: a moving address hangs there, an address at 0 goes on to the title))
    assign st_ca = '0;
`else
    always_ff @(posedge clk) begin if (tick) st_ca <= st_ca + 16'd1; if (rst) st_ca <= '0; end
`endif
    assign mon_lp = 1'b1; assign mon_sgc = 2'd3; assign mon_eg = 10'h3FF; assign mon_fs = 2'd0; assign mon_feg = 13'h1FFF; assign mon_ca = st_ca;
    assign mix_we = 1'b0; assign mix_sel = '0; assign mix_val = '0;
    always_ff @(posedge clk) begin smp_valid <= tick; out_l <= 16'd0; out_r <= 16'd0; end
`else
    aica_chan u_chan (.clk, .rst, .tick, .rw_we(ch_we), .rw_ch(r_addr[12:7]), .rw_reg(r_addr[6:2]), .rw_be(r_be),
                      .rw_data(w16), .mvol, .mono, .fx_l, .fx_r, .mem_req(ch_req), .mem_addr(ch_addr),
                      .mem_ack(ch_ack), .mem_data(ram_rdata), .smp_valid, .out_l, .out_r, .mix_we, .mix_sel, .mix_val,
                      .mon_ch, .mon_clr, .mon_lp, .mon_act(), .mon_sgc, .mon_eg, .mon_fs, .mon_feg, .mon_ca);
`endif
    generate if (FX != 0) begin : g_fx
        aica_dsp u_dsp (.clk, .rst, .tick, .dsp_we, .be(r_be), .addr(r_addr), .wdata(w16), .rbl, .rbp, .mix_we, .mix_sel,
                        .mix_val, .mem_req(dsp_req), .mem_we(dsp_mwe), .mem_addr(dsp_addr), .mem_wdata(dsp_wdata),
                        .mem_ack(dsp_ack), .mem_rdata(ram_rdata), .ef_addr, .ef_data, .run);
        aica_mix u_mix (.clk, .rst, .run, .fx_we, .be(r_be), .addr(r_addr[6:2]), .wdata(w16), .mono, .ef_addr, .ef_data,
                        .cd_l, .cd_r, .fx_l, .fx_r);
    end else begin : g_nofx
        assign dsp_req = 1'b0;
        assign dsp_mwe = 1'b0;
        assign dsp_addr = '0;
        assign dsp_wdata = '0;
        assign run = 1'b0;
        assign ef_data = '0;
        assign ef_addr = '0;
        assign fx_l = '0;
        assign fx_r = '0;
    end endgenerate

    // ------------------------------------------------------------------------------------------- the CPUs' bus
    typedef enum logic [2:0] {SWEEP, IDLE, REG, LO, HI, DONE} st_t;
    st_t         st;
    logic        own;                           // the access is the main CPU's; in IDLE, the last one was
    logic [11:0] sw;                            // the word of the map being cleared
    logic [15:0] lo_q;                          // the low half read
    // the access being done, taken from its CPU when it starts
    logic        c_we, c_reg, c_rtc;
    logic [3:0]  c_be;
    logic [20:2] c_addr;
    logic [31:0] c_wdata;

    // the main CPU's turn: when it asks alone, or after an access of the sound CPU's
    wire        pick  = s_req && (!m_req || !own);
    wire        p_reg = pick ? !s_sel[1] : m_addr[23];
    wire [3:0]  p_be  = pick ? s_be : m_byte ? 4'b0001 << m_addr[1:0] : 4'b1111;
    wire        p_lo  = |p_be[1:0];
    wire        sweep   = st == SWEEP;
    wire        hi      = st == HI;
    wire        c_ram   = st == LO || hi;
    wire        c_mack;                         // the sound RAM's answer to the bus
    wire        c_ack   = (st == REG && r_ack) || (hi && c_mack) || st == DONE;

    assign r_req  = sweep || st == REG;
    assign r_we   = sweep || c_we;
    assign r_be   = sweep ? 2'b11 : hi ? c_be[3:2] : c_be[1:0];
    assign r_addr = sweep ? {1'b0, sw} : c_addr[14:2];
    assign w16    = sweep ? 16'd0 : hi ? c_wdata[31:16] : c_wdata[15:0];

    assign c_rdata = c_reg ? {16'd0, r_rdata} : {ram_rdata, lo_q};
    assign s_rdata = c_rdata;
    assign m_ack   = c_ack && !own;
    assign s_ack   = c_ack && own;

    always_ff @(posedge clk) begin
        case (st)
            // 0x0000-0x207f (the channels, the effect levels) and 0x3000-0x3bff (the DSP's program)
            SWEEP: if (r_ack) begin
                sw <= sw == 12'h81f ? 12'hc00 : sw + 12'd1;
                if (sw == (FX != 0 ? 12'heff : 12'h81f)) st <= IDLE;
            end
            // an access to the registers that has none of their two bytes is answered with nothing
            IDLE: if (m_req || s_req) begin
                own     <= pick;
                c_we    <= pick ? s_we : m_we;
                c_reg   <= p_reg;
                c_rtc   <= pick && s_sel[0];
                c_be    <= p_be;
                c_addr  <= pick ? s_addr : m_addr[20:2];
                c_wdata <= pick ? s_wdata : m_wdata;
                st  <= p_reg ? (p_lo ? REG : DONE) : p_lo ? LO : HI;
            end
            REG: if (r_ack) st <= IDLE;
            LO: if (c_mack) begin
                lo_q <= ram_rdata;
                st   <= |c_be[3:2] ? HI : DONE;
            end
            HI: if (c_mack) st <= IDLE;
            default: st <= IDLE;
        endcase
        if (rst) begin st <= SWEEP; sw <= '0; own <= 1'b0; end
    end

    // ------------------------------------------------------------------------------------------- the sound RAM
    // The DSP and the channels take the port in the clock they ask, if it is free. The CPUs' bus is given it a clock
    // after it asks, when nobody had it or asked for it in that clock, so that its answer does not hang on the
    // others' requests; it gives it back after every half.
    logic c_gnt;
    logic lock, own_q;                          // an access of the DSP's (0) or the channels' (1) was shown and not answered
    wire  o_dsp = lock ? !own_q : dsp_req;

    assign ram_req   = c_gnt || dsp_req || ch_req;
    assign ram_we    = c_gnt ? c_we : o_dsp && dsp_mwe;
    assign ram_be    = c_gnt ? r_be : 2'b11;
    assign ram_addr  = c_gnt ? {c_addr, hi} : o_dsp ? dsp_addr : ch_addr;
    assign ram_wdata = c_gnt ? w16 : dsp_wdata;
    assign dsp_ack   = ram_ack && !c_gnt && o_dsp;
    assign ch_ack    = ram_ack && !c_gnt && !o_dsp;
    assign c_mack    = ram_ack && c_gnt;

    always_ff @(posedge clk) begin
        c_gnt <= c_ram && (c_gnt ? !ram_ack : !lock && !dsp_req && !ch_req);
        lock  <= !c_gnt && (dsp_req || ch_req) && !ram_ack;
        own_q <= !o_dsp;
        if (rst) begin c_gnt <= 1'b0; lock <= 1'b0; end
    end
endmodule
