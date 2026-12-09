// aica_sdr.sv : aica_top on the SDRAM controller (rtl/mem/dc_sdram.sv, lane S only) for sim/aica/tb_top.cpp -DSDR: the sound
// block's own bench with the sound RAM behind the real memory path, to see what the SDRAM's latency does to the passes.
// The controller is reset by power-up only (the bench resets the sound block in the middle of a run).
module aica_sdr #(parameter FX = 1) (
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
    input  logic [15:0] cd_l,
    input  logic [15:0] cd_r,
    input  logic        rtc_set,
    input  logic [31:0] rtc_val,
    output logic        smp_valid,
    output logic [15:0] out_l,
    output logic [15:0] out_r,
    output logic        sdr_ready,
    output logic [12:0] pad_a,
    output logic [1:0]  pad_ba,
    output logic        pad_ras_n, pad_cas_n, pad_we_n, pad_cke,
    output logic [1:0]  pad_dqm,
    output logic [15:0] pad_dq_o,
    output logic        pad_dq_oe,
    input  logic [15:0] pad_dq_i
);
    logic        ram_req, ram_we, ram_ack;
    logic [1:0]  ram_be;
    logic [19:0] ram_addr;
    logic [15:0] ram_wdata, ram_rdata;
    aica_top #(.FX(FX)) u_aica (.clk, .rst, .s_req, .s_we, .s_sel, .s_be, .s_addr, .s_wdata, .s_ack, .s_rdata, .sh4_irq,
        .ram_req, .ram_we, .ram_be, .ram_addr, .ram_wdata, .ram_ack, .ram_rdata, .cd_l, .cd_r, .rtc_set, .rtc_val,
        .smp_valid, .out_l, .out_r);
    logic [1:0] por = 2'b11;
    always_ff @(posedge clk) por <= {por[0], 1'b0};

`ifdef MTRAFFIC
    // MTRAFFIC: a main-RAM client of the CPU's kind (client A): line fills of runs of consecutive lines (the data and instruction fills alternate), gaps of a few clocks, a write beat now and then
    // (no read within 4 clocks of a write), to see what the main RAM's traffic (and the stream buffers, SDR_SB) do to the sound lane's latency. The data is not checked here (tb_sdram does).
    logic [31:0] lf = 32'h1234_5678;
    always_ff @(posedge clk) lf <= {lf[30:0], lf[31] ^ lf[21] ^ lf[1] ^ lf[0]};
    logic        a_rq, a_wq, a_kd, a_bu;
    logic [23:3] a_ad;
    logic [23:3] a_wa;
    logic [4:0]  gap;
    logic [2:0]  nrd;
    logic [2:0]  wcool;
    logic        wbusy;
    wire         a_rd_ready, a_rd_valid, a_rd_last, a_wr_ready;
    wire  [63:0] a_rd_data;
    always_ff @(posedge clk) begin
        if (por[1]) begin a_rq <= 1'b0; a_wq <= 1'b0; gap <= 5'd20; nrd <= 3'd0; wcool <= 3'd0; a_ad <= 21'h100; a_kd <= 1'b0; end
        else begin
            if (wcool != 3'd0) wcool <= wcool - 3'd1;
            if (a_wq && a_wr_ready) begin a_wq <= 1'b0; wcool <= 3'd5; end
            if (a_rq && a_rd_ready) a_rq <= 1'b0;
            if (a_rd_valid && a_rd_last) gap <= lf[4:0];
            else if (!a_rq && !a_wq && gap != 5'd0) gap <= gap - 5'd1;
            if (!a_rq && !a_wq && gap == 5'd0 && wcool == 3'd0 && !(a_rd_valid === 1'b1) && sdr_ready) begin
                if (lf[9:7] == 3'd0) begin a_wq <= 1'b1; a_wa <= {lf[20:12], lf[11:0]} & 21'h0fffff; end
                else begin
                    a_rq <= 1'b1; a_kd <= lf[10];
                    a_ad <= (lf[15:12] < 4'd9) ? {a_ad[23:5] + 19'd1, 2'b00} : {lf[28:16] , lf[11:8], 4'b0} & 21'h0fffe0 ;
                end
                gap <= 5'd31;
            end
        end
    end
`endif
    dc_sdram #(.T_INIT(300)) u_sdr (.clk, .rst(por[1]), .ready(sdr_ready),
        .snd_req(ram_req), .snd_we(ram_we), .snd_be(ram_be), .snd_addr(ram_addr), .snd_wdata(ram_wdata), .snd_ack(ram_ack), .snd_rdata(ram_rdata),
        
`ifdef MTRAFFIC
        .a_rd_req(a_rq), .a_rd_addr(a_ad), .a_rd_burst(1'b1), .a_rd_kind(a_kd), .a_rd_ready(a_rd_ready), .a_rd_valid(a_rd_valid), .a_rd_data(a_rd_data), .a_rd_last(a_rd_last),
        .a_wr_req(a_wq), .a_wr_addr(a_wa), .a_wr_data({lf, lf}), .a_wr_be(8'hff), .a_wr_ready(a_wr_ready),
`else
        .a_rd_req(1'b0), .a_rd_addr(21'd0), .a_rd_burst(1'b0), .a_rd_kind(1'b0), .a_rd_ready(), .a_rd_valid(), .a_rd_data(), .a_rd_last(),
        .a_wr_req(1'b0), .a_wr_addr(21'd0), .a_wr_data(64'd0), .a_wr_be(8'd0), .a_wr_ready(),
`endif

        .b_rd_req(1'b0), .b_rd_main(1'b0), .b_rd_addr(21'd0), .b_rd_burst(1'b0), .b_rd_ready(), .b_rd_valid(), .b_rd_data(), .b_rd_last(),
        .b_wr_req(1'b0), .b_wr_main(1'b0), .b_wr_addr(21'd0), .b_wr_data(64'd0), .b_wr_be(8'd0), .b_wr_ready(),
        .pad_a, .pad_ba, .pad_ras_n, .pad_cas_n, .pad_we_n, .pad_cke, .pad_dqm, .pad_dq_o, .pad_dq_oe, .pad_dq_i);
endmodule
