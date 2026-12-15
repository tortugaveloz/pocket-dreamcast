// vcmp_top: the reference gpu_video (the v0.2 modules, renamed *_ref by the Makefile) and the new gpu_video side by side on the same inputs; the testbench compares every output every clock.
module vcmp_top #(
    parameter bit POL = 1'b0, parameter int FD = 256, parameter int URG = 64, parameter bit LONG = 1'b0, parameter int XSH = 0
) (
    input  logic        clk, rst, reg_we,
    input  logic [8:0]  reg_addr,
    input  logic [31:0] reg_wdata,
    input  logic        xs_on, rs_x, rs_y,
    // the two channels' memory sides (the testbench answers each)
    input  logic        r_vm_ready, r_vm_valid, r_vm_last,  input logic [63:0] r_vm_data,
    input  logic        n_vm_ready, n_vm_valid, n_vm_last,  input logic [63:0] n_vm_data,
    output logic [31:0] r_status, n_status,
    output logic        r_vm_req, n_vm_req, r_vm_urgent, n_vm_urgent, r_vm_long, n_vm_long,
    output logic [22:3] r_vm_addr, n_vm_addr,
    output logic        r_irq_vin, r_irq_vout, r_irq_hbl, n_irq_vin, n_irq_vout, n_irq_hbl,
    output logic        r_vid_ce, r_vid_hs, r_vid_vs, r_vid_de, r_vid_field, r_vid_il, r_underflow, r_uf_pulse,
    output logic        n_vid_ce, n_vid_hs, n_vid_vs, n_vid_de, n_vid_field, n_vid_il, n_underflow, n_uf_pulse,
    output logic [23:0] r_vid_rgb, n_vid_rgb
);
    logic [31:0] r_dbg, n_dbg;
    gpu_video_ref #(.POL(POL), .FD(FD), .URG(URG), .LONG(LONG), .XSH(XSH)) u_ref (.clk, .rst, .reg_we, .reg_addr, .reg_wdata, .xs_on, .rs_x, .rs_y, .status(r_status),
        .vm_req(r_vm_req), .vm_addr(r_vm_addr), .vm_urgent(r_vm_urgent), .vm_long(r_vm_long), .vm_ready(r_vm_ready), .vm_valid(r_vm_valid), .vm_data(r_vm_data), .vm_last(r_vm_last),
        .irq_vin(r_irq_vin), .irq_vout(r_irq_vout), .irq_hbl(r_irq_hbl), .vid_ce(r_vid_ce), .vid_hs(r_vid_hs), .vid_vs(r_vid_vs), .vid_de(r_vid_de), .vid_field(r_vid_field),
        .vid_il(r_vid_il), .vid_rgb(r_vid_rgb), .underflow(r_underflow), .uf_pulse(r_uf_pulse), .dbg_uf(r_dbg));
    gpu_video #(.POL(POL), .FD(FD), .URG(URG), .LONG(LONG), .XSH(XSH)) u_new (.clk, .rst, .reg_we, .reg_addr, .reg_wdata, .xs_on, .rs_x, .rs_y, .status(n_status),
        .vm_req(n_vm_req), .vm_addr(n_vm_addr), .vm_urgent(n_vm_urgent), .vm_long(n_vm_long), .vm_ready(n_vm_ready), .vm_valid(n_vm_valid), .vm_data(n_vm_data), .vm_last(n_vm_last),
        .irq_vin(n_irq_vin), .irq_vout(n_irq_vout), .irq_hbl(n_irq_hbl), .vid_ce(n_vid_ce), .vid_hs(n_vid_hs), .vid_vs(n_vid_vs), .vid_de(n_vid_de), .vid_field(n_vid_field),
        .vid_il(n_vid_il), .vid_rgb(n_vid_rgb), .underflow(n_underflow), .uf_pulse(n_uf_pulse), .dbg_uf(n_dbg));
endmodule
