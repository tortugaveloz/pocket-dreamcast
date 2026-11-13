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
    output logic [15:0] out_r
);
    assign sh4_irq = 1'b0; assign smp_valid = 1'b0; assign out_l = '0; assign out_r = '0;
    typedef enum logic [1:0] { N_IDLE, N_LO, N_HI, N_DONE } n_t;
    n_t n;
    logic [15:0] lo, lo_hi;
    wire  ram_sel = s_sel == 2'd2;
    assign ram_we    = s_we;
    assign ram_req   = (n == N_LO || n == N_HI) && s_req;
    assign ram_addr  = {s_addr[20:2], n == N_HI};
    assign ram_be    = n == N_HI ? s_be[3:2] : s_be[1:0];
    assign ram_wdata = n == N_HI ? s_wdata[31:16] : s_wdata[15:0];
    assign s_ack     = ram_sel ? n == N_DONE : s_req && n == N_IDLE;
    assign s_rdata   = ram_sel ? {lo_hi, lo} : 32'd0;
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
