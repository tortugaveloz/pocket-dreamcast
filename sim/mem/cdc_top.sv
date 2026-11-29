// cdc_top.sv: sh4_cdc, sh4_cdc_irq and sh4_cdc_st together, for tb_cdc.cpp (the CPU clock `cc`, the console clock `sc`)
module cdc_top (
    input  logic cc, sc, c_rst, s_rst,
    input  logic c_rd_req, input logic [28:0] c_rd_addr, input logic c_rd_burst, output logic c_rd_ready,
    output logic c_rd_valid, output logic [63:0] c_rd_data, output logic c_rd_last,
    input  logic c_wr_req, input logic [28:0] c_wr_addr, input logic [63:0] c_wr_data, input logic [7:0] c_wr_be, input logic c_wr_burst, c_wr_last, output logic c_wr_ready,
    output logic s_rd_req, output logic [28:0] s_rd_addr, output logic s_rd_burst, input logic s_rd_ready,
    input  logic s_rd_valid, input logic [63:0] s_rd_data, input logic s_rd_last,
    output logic s_wr_req, output logic [28:0] s_wr_addr, output logic [63:0] s_wr_data, output logic [7:0] s_wr_be, output logic s_wr_burst, s_wr_last, input logic s_wr_ready,
    input  logic s_req, input logic [15:0] s_pay, input logic s_nmi, s_inv,
    output logic c_req, output logic [15:0] c_pay, output logic c_nmi, c_inv,
    input  logic c_sl, output logic s_sl
);
    sh4_cdc u (.*);
    sh4_cdc_irq ui (.sc, .s_rst, .s_req, .s_pay, .s_nmi, .s_inv, .cc, .c_rst, .c_req, .c_pay, .c_nmi, .c_inv);
    sh4_cdc_st us (.sc, .d(c_sl), .q(s_sl));
endmodule
