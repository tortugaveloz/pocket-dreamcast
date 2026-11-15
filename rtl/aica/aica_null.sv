// aica_null.sv : aica_top's ports with no sound block behind them, for a debug build (macro AICA_NULL): the registers read as 0 and
// ignore writes, the real-time clock too, the sound RAM is plain memory (the main CPU's accesses go to the RAM port as two 16-bit
// halves) and nothing is played. With it the console fits the Pocket's FPGA without the ARM7, the channels and the DSP (about 1,950
// ALMs): the BIOS can be run on the board in real time to see how far it gets, which the simulator (120 kHz) cannot do.
`default_nettype none
module aica_null (
    input  logic        clk,
    input  logic        rst,
    input  logic        s_req,
    input  logic        s_we,
    input  logic [1:0]  s_sel,
    input  logic [3:0]  s_be,
    input  logic [20:2] s_addr,
    input  logic [31:0] s_wdata,
    output logic        s_ack,
    output logic [31:0] s_rdata,
    output logic        sh4_irq,
    output logic        ram_req,
    output logic        ram_we,
    output logic [1:0]  ram_be,
    output logic [19:0] ram_addr,
    output logic [15:0] ram_wdata,
    input  logic        ram_ack,
    input  logic [15:0] ram_rdata,
    input  logic [15:0] cd_l,
    input  logic [15:0] cd_r,
    input  logic        rtc_set,
    input  logic [31:0] rtc_val,
    output logic        smp_valid,
    output logic [15:0] out_l,
    output logic [15:0] out_r,
    output logic [95:0] dbg_rt          // observation: {the clock, the value the host last loaded, CPU reads of the clock (16 bits), writes (8), loads (8)}
);
    assign sh4_irq = 1'b0; assign smp_valid = 1'b0; assign out_l = '0; assign out_r = '0;
    typedef enum logic [1:0] { N_IDLE, N_LO, N_HI, N_DONE } n_t;
    n_t n;
    logic [15:0] lo, lo_hi;
    wire  ram_sel = s_sel == 2'd2;
    // the real-time clock (0x00710000 RTC1 high, +4 low, +8 enable; seconds since 1950, the same as aica_reg's): the BIOS takes a clock that reads 0 as
    // unset and goes to its menu instead of starting the disc (found with the reference emulator: only the clock reading 0 stops the boot after the first read)
    // a clock the BIOS accepts when the host gives none (it takes a date before 1998 as unset and shows its Set Date/Time screen): 2001-01-01
    localparam logic [31:0] RT_DEFAULT = 32'd1609459200;
    logic [31:0] rt;
    logic [26:0] rsec;
    logic        ren;
    wire         rtc_sel = s_sel == 2'd1;
    logic [31:0] rt_last;
    logic [15:0] rt_rd;
    logic [7:0]  rt_wr, rt_ld;
    assign dbg_rt = {rt, rt_last, rt_rd, rt_wr, rt_ld};
    always_ff @(posedge clk) begin
        rsec <= rsec == 27'd99_999_999 ? 27'd0 : rsec + 27'd1;
        if (rsec == 27'd99_999_999) rt <= rt + 32'd1;
        if (s_req && s_we && rtc_sel && n == N_IDLE) case (s_addr[3:2])
            2'd0:    begin if (ren) rt[31:16] <= s_wdata[15:0]; ren <= 1'b0; end
            2'd1:    if (ren) rt[15:0] <= s_wdata[15:0];
            2'd2:    ren <= s_wdata[0];
            default: ;
        endcase
        if (rtc_set) begin rt <= rtc_val; rt_last <= rtc_val; if (rt_ld != 8'hFF) rt_ld <= rt_ld + 8'd1; end
        if (s_req && rtc_sel && n == N_IDLE) begin
            if (s_we) begin if (rt_wr != 8'hFF) rt_wr <= rt_wr + 8'd1; end
            else if (rt_rd != 16'hFFFF) rt_rd <= rt_rd + 16'd1;
        end
        if (rst) begin rsec <= '0; ren <= 1'b0; rt <= RT_DEFAULT; rt_last <= '0; rt_rd <= '0; rt_wr <= '0; rt_ld <= '0; end
    end
    assign ram_we    = s_we;
    assign ram_req   = (n == N_LO || n == N_HI) && s_req;
    assign ram_addr  = {s_addr[20:2], n == N_HI};
    assign ram_be    = n == N_HI ? s_be[3:2] : s_be[1:0];
    assign ram_wdata = n == N_HI ? s_wdata[31:16] : s_wdata[15:0];
    assign s_ack     = ram_sel ? n == N_DONE : s_req && n == N_IDLE;
    assign s_rdata   = ram_sel ? {lo_hi, lo} : rtc_sel ? {16'd0, s_addr[3] ? 16'd0 : s_addr[2] ? rt[15:0] : rt[31:16]} : 32'd0;
    always_ff @(posedge clk) begin
        case (n)
            N_IDLE: if (s_req && ram_sel) n <= N_LO;
            N_LO:   if (ram_ack) begin lo <= ram_rdata; n <= N_HI; end
            N_HI:   if (ram_ack) begin lo_hi <= ram_rdata; n <= N_DONE; end
            N_DONE: n <= N_IDLE;                                // (s_ack is up in this clock; the request goes down with it)
            default: n <= N_IDLE;
        endcase
        if (rst) n <= N_IDLE;
    end
endmodule
`default_nettype wire
