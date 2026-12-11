// gpu_video: the sync generator and the frame-buffer read-out together (docs/gpu.md 5g): what gpu_top instantiates, and
// the unit of the block test (sim/gpu/tb_video.cpp) and of the stand-alone fit.
module gpu_video #(
    parameter bit POL = 1'b0,                   // 1: the syncs take VO_CONTROL's polarity bits; 0: always active high
    parameter int FD  = 256,                    // the read-out FIFO's depth in beats (gpu_fbread)
    parameter int URG = 64,
    parameter bit LONG = 1'b0,
    parameter int XSH = 0
) (
    input  logic        clk,
    input  logic        rst,
    input  logic        reg_we,                 // a write to 0x000-0x7FC
    input  logic [8:0]  reg_addr,
    input  logic [31:0] reg_wdata,
    input  logic        xs_on,                  // the CPU-facing generator's extra lines this frame (XSH)
    input  logic        rs_x,                   // the picture drawn at half width / height (gpu_fbread)
    input  logic        rs_y,
    output logic [31:0] status,                 // SPG_STATUS
    // ---- read channel
    output logic        vm_req,
    output logic [22:3] vm_addr,
    output logic        vm_urgent,
    output logic        vm_long,
    input  logic        vm_ready,
    input  logic        vm_valid,
    input  logic [63:0] vm_data,
    input  logic        vm_last,
    // ---- interrupts
    output logic        irq_vin,
    output logic        irq_vout,
    output logic        irq_hbl,
    // ---- video: everything changes with vid_ce
    output logic        vid_ce,
    output logic        vid_hs,
    output logic        vid_vs,
    output logic        vid_de,
    output logic        vid_field,
    output logic        vid_il,
    output logic [23:0] vid_rgb,
    output logic        underflow,
    output logic        uf_pulse,
    output logic [31:0] dbg_uf
);
    logic       ce, field, field_nx, ev_line, ev_field, blank_n, o_hbl, o_vbl, o_vblp, pic_de;
    logic [23:0] fb_rgb;
    logic [9:0] hc, lc;
    // With XSH != 0 the console's CPU sees the lengthened frame (status and interrupts), but the picture and its syncs keep the standard length (the
    // Pocket's scaler wants a steady 525-line, 59.94 Hz signal; the 589-line frames made it show torn bands): gpu_spg counts the lines twice, on the same
    // pixel enable and horizontal count. The two frames run unrelated to each other; the read-out takes its frame-buffer pointers at its own frame's start.
    gpu_spg #(.POL(POL), .XSH(XSH)) u_spg (.clk, .rst, .reg_we, .reg_addr, .reg_wdata, .xs_on, .ce, .hc, .lc, .field, .field_nx, .ev_line,
        .ev_field, .blank_n, .o_hs(vid_hs), .o_vs(vid_vs), .o_hbl, .o_vbl, .o_vblp, .o_field(vid_field), .o_il(vid_il), .status,
        .irq_vin, .irq_vout, .irq_hbl);
    gpu_fbread #(.FD(FD), .URG(URG), .LONG(LONG)) u_fb (.clk, .rst, .reg_we, .reg_addr, .reg_wdata, .rs_x, .rs_y, .ce, .hc, .lc, .field, .field_nx, .ev_line,
        .ev_field, .blank_n, .vm_req, .vm_addr, .vm_urgent, .vm_long, .vm_ready, .vm_valid, .vm_data, .vm_last, .rgb(fb_rgb),
        .underflow, .uf_pulse, .pic_de, .dbg_uf);
    assign vid_rgb = fb_rgb;
    // the Pocket shows exactly the data-enable window (video.json: 640 x 480): the columns are the picture's own (VO_STARTX, 640 pixels), not the
    // game's H-blank (a wider H-blank window put a black band on the left and the picture moved right and shrunk)
`ifdef RGB480I
    // RGB480I (the RGB cable's 480i at full size, the Pocket weaves the fields, docs/night-2026-12-10.md): one black line of data enable before each field's picture
    // (the Pocket leaves out an interlaced field's first line: without it the frame shifts up and its last lines show stale scaler memory)
    assign vid_de = pic_de && !o_vblp;
`else
    assign vid_de = pic_de && !o_vbl;
`endif
    always_ff @(posedge clk) vid_ce <= ce && !rst;
endmodule
