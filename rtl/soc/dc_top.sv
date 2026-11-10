// dc_top: the SH-4 (sh4_top) and the PowerVR2 as far as it is built (gpu_top) on one 100 MHz clock, with the glue between
// them (docs/soc.md). Everything the glue does not decode is left to the external ports.
//
// Physical map of the SH-4's bus (29 bits; docs/soc.md 2 for the sources):
//   area 0  0x005F8000-0x005F9FFF  PVR registers and palette        -> gpu_top's register port
//           0x005F6880-0x005F688F  SB_TFREM, LMMODE0, LMMODE1, FFST  -> dc_sb
//           0x005F6900-0x005F693F  SB_ISTNRM/EXT/ERR, IML2/4/6       -> dc_sb (drives the IRL inputs at levels 6, 4, 2)
//           the rest (boot ROM, flash, the other Holly blocks, G1, G2, AICA ...)          -> ext_*
//   area 1  0x04000000-0x047FFFFF  video memory, 64-bit view   (0x06000000 mirror)       -> dc_vram_arb -> vram_*
//           0x05000000-0x057FFFFF  video memory, 32-bit view   (0x07000000 mirror)       -> the same, address converted
//           x800000-xFFFFFF of each: unused (reads all ones, writes ignored)
//   area 3  0x0C000000-0x0CFFFFFF  main RAM, 16 MiB (mirrored through 0x0FFFFFFF)       -> ram_*
//   area 4  0x10000000-0x107FFFFF  TA FIFO, polygons      (store-queue / DMA bursts)     -> gpu_top's TA port, area 0
//                                  (TA_INTERIM = 1: area 3 = the interim ISP commands, until the TA exists)
//           0x10800000-0x10FFFFFF  TA FIFO, YUV                                          -> gpu_top's TA port, area 1
//           0x11000000-0x11FFFFFF  texture memory direct path, view by SB_LMMODE0        -> video memory writes
//           0x12000000-0x13FFFFFF  the same, the direct path's view by SB_LMMODE1
//           reads of area 4 and single (non-burst) writes to the TA FIFO: all ones / dropped
//   areas 2, 5, 6, 7                                                                     -> ext_*
//
// Ordering: a CPU read is taken only when no CPU write is queued in the glue (the SH-4 drains its own write buffer
// first), and a write is not presented to a target while a read waits there, so every target sees the CPU's accesses in
// program order. The external ports follow sh4_top's channel protocol (docs/cpu.md 3.6) and are driven from registers.
module dc_top #(
    parameter bit FPU        = 1'b1,
    parameter bit FIPR_SER   = 1'b0,
    parameter bit OBS        = 1'b0,
    parameter bit TA_INTERIM = 1'b0
) (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        man_rst_n,
    // ---- main RAM (area 3), 16 MiB
    output logic        ram_rd_req,
    output logic [23:3] ram_rd_addr,
    output logic        ram_rd_burst,
    input  logic        ram_rd_ready,
    input  logic        ram_rd_valid,
    input  logic [63:0] ram_rd_data,
    input  logic        ram_rd_last,
    output logic        ram_wr_req,
    output logic [23:3] ram_wr_addr,
    output logic [63:0] ram_wr_data,
    output logic [7:0]  ram_wr_be,
    output logic        ram_wr_burst,
    output logic        ram_wr_last,
    input  logic        ram_wr_ready,
    // ---- video memory, 8 MiB, 64-bit view (CPU and GPU through the arbiter)
    output logic        vram_rd_req,
    output logic [22:3] vram_rd_addr,
    output logic        vram_rd_burst,
    input  logic        vram_rd_ready,
    input  logic        vram_rd_valid,
    input  logic [63:0] vram_rd_data,
    input  logic        vram_rd_last,
    output logic        vram_wr_req,
    output logic [22:3] vram_wr_addr,
    output logic [63:0] vram_wr_data,
    output logic [7:0]  vram_wr_be,
    output logic        vram_wr_burst,
    output logic        vram_wr_last,
    input  logic        vram_wr_ready,
    // ---- everything else: boot ROM, flash, the rest of area 0, areas 2, 5, 6, 7 (full physical address)
    output logic        ext_rd_req,
    output logic [28:3] ext_rd_addr,
    output logic        ext_rd_burst,
    input  logic        ext_rd_ready,
    input  logic        ext_rd_valid,
    input  logic [63:0] ext_rd_data,
    input  logic        ext_rd_last,
    output logic        ext_wr_req,
    output logic [28:3] ext_wr_addr,
    output logic [63:0] ext_wr_data,
    output logic [7:0]  ext_wr_be,
    output logic        ext_wr_burst,
    output logic        ext_wr_last,
    input  logic        ext_wr_ready,
    // ---- interrupts of the blocks not built: ISTNRM events (pulses; OR-ed with the GPU's), ISTEXT lines, ISTERR events
    input  logic [21:0] sb_nrm_in,
    input  logic [3:0]  sb_ext_in,
    input  logic [31:0] sb_err_in,
    input  logic        nmi_in,
    // ---- video (gpu_top's sync generator)
    output logic        vid_ce,
    output logic        vid_hs,
    output logic        vid_vs,
    output logic        vid_de,
    output logic [23:0] vid_rgb,
    output logic        vid_field,              // the field shown (0 the first; always 0 when not interlaced)
    output logic        vid_il,                 // SPG_CONTROL's interlace bit
    // ---- observation (OBS = 1, testbench)
    output logic [1:0]  ret_n,
    output logic [31:0] dbg_pc,
    output logic        sleeping
);
    // ============================================================================================ reset
    logic [1:0] rsync;
    logic       mrst_q, rst;
    always_ff @(posedge clk) begin rsync <= {rsync[0], rst_n}; mrst_q <= man_rst_n; rst <= ~rsync[1]; end

    // ============================================================================================ CPU
    logic        irq_req, irq_ack, irq_ack_nmi, nmi_q;
    logic [3:0]  irq_lvl;
    logic [11:0] irq_code;
    logic        rd_req, rd_burst, rd_ready, rd_valid, rd_last;
    logic [28:0] rd_addr;
    logic [63:0] rd_data;
    logic        wr_req, wr_burst, wr_last, wr_ready;
    logic [28:0] wr_addr;
    logic [63:0] wr_data;
    logic [7:0]  wr_be;
    logic        trc_v;
    logic [31:0] trc_pc;
    always_ff @(posedge clk) nmi_q <= nmi_in;
    sh4_top #(.FPU(FPU), .FIPR_SER(FIPR_SER), .OBS(OBS)) u_cpu (
        .clk, .rst_n(rsync[1]), .man_rst_n(mrst_q), .big_endian(1'b0),
        .irq_req, .irq_lvl, .irq_code, .nmi_req(nmi_q), .nmi_bl_en(1'b0), .irq_ack, .irq_ack_nmi, .sleeping,
        .rd_req, .rd_addr, .rd_burst, .rd_ready, .rd_valid, .rd_data, .rd_last,
        .wr_req, .wr_addr, .wr_data, .wr_be, .wr_burst, .wr_last, .wr_ready,
        .ret_n, .dbg_pc, .trc_v, .trc_pc);

    // ============================================================================================ GPU
    logic        reg_we, reg_re;
    logic [10:0] reg_addr;
    logic [31:0] reg_wdata, reg_rdata;
    logic        ta_valid, ta_ready, ta_last;
    logic [1:0]  ta_area;
    logic [63:0] ta_data;
    logic        g_rd_req, g_rd_burst, g_rd_ready, g_rd_valid;
    logic [22:3] g_rd_addr;
    logic        g_wr_req, g_wr_burst, g_wr_last, g_wr_ready;
    logic [22:3] g_wr_addr;
    logic [63:0] g_wr_data, rsp_data;
    logic [7:0]  g_wr_be;
    logic        rsp_last;
    logic        irq_render_done, irq_vblank_in, irq_vblank_out, irq_hblank;
    logic [4:0]  irq_list_end;
    gpu_top #(.INTERIM(TA_INTERIM)) u_gpu (
        .clk, .rst,
        .reg_we, .reg_re, .reg_addr, .reg_wdata, .reg_rdata,
        .ta_valid, .ta_ready, .ta_area, .ta_data, .ta_last,
        .vm_rd_req(g_rd_req), .vm_rd_addr(g_rd_addr), .vm_rd_burst(g_rd_burst), .vm_rd_ready(g_rd_ready),
        .vm_rd_valid(g_rd_valid), .vm_rd_data(rsp_data), .vm_rd_last(rsp_last),
        .vm_wr_req(g_wr_req), .vm_wr_addr(g_wr_addr), .vm_wr_data(g_wr_data), .vm_wr_be(g_wr_be),
        .vm_wr_burst(g_wr_burst), .vm_wr_last(g_wr_last), .vm_wr_ready(g_wr_ready),
        .irq_render_done, .irq_list_end, .irq_vblank_in, .irq_vblank_out, .irq_hblank,
        .vid_ce, .vid_hs, .vid_vs, .vid_de, .vid_rgb, .vid_field, .vid_il);

    // ============================================================================================ address decode
    typedef enum logic [2:0] { T_NUL, T_RAM, T_VRAM, T_EXT, T_PVR, T_SB, T_TA } tgt_t;
    function automatic tgt_t dec(input logic [28:3] a, input logic wr, input logic burst);
        case (a[28:26])
            3'd0: dec = (a[25:13] == 13'h02FC) ? T_PVR :                                   // 0x005F8000-0x005F9FFF
                        (a[25:6] == 20'h17DA4 || a[25:4] == 22'h05F688) ? T_SB : T_EXT;   // 0x005F6900-3F, 0x005F6880-8F
            3'd1: dec = a[23] ? T_NUL : T_VRAM;
            3'd3: dec = T_RAM;
            3'd4: dec = !wr ? T_NUL : a[24] ? (a[23] ? T_NUL : T_VRAM) : burst ? T_TA : T_NUL;
            default: dec = T_EXT;
        endcase
    endfunction

    // ============================================================================================ write queue (2 entries)
    // entry: target, address 28:3, data, byte enables, burst, last.  The head is a register of its own (h: every target
    // is driven from it without a select) and the second entry waits behind it (wq_s).
    typedef struct packed {
        tgt_t        t;
        logic [28:3] a;
        logic [63:0] d;
        logic [7:0]  be;
        logic        burst, last;
    } wq_t;
    wq_t        h, wq_s, w_in;
    logic [1:0] wq_n;
    logic       pop;
    logic [1:0] lmmode;
    assign wr_ready = wq_n != 2'd2;
    wire  h_v  = wq_n != 2'd0;
    wire  push = wr_req && wr_ready;
    always_comb begin
        w_in.t = dec(wr_addr[28:3], 1'b1, wr_burst);
        w_in.a = wr_addr[28:3]; w_in.d = wr_data; w_in.be = wr_be; w_in.burst = wr_burst; w_in.last = wr_last;
    end
    always_ff @(posedge clk) begin
        if (wq_n != 2'd2) wq_s <= w_in;                       // (used only when a beat was accepted behind a full head)
        if (pop || wq_n == 2'd0) h <= wq_n[1] ? wq_s : w_in;  // (an empty head follows the input; h_v says when it counts)
        if (rst) wq_n <= '0;
        else     wq_n <= wq_n + (push ? 2'd1 : 2'd0) - (pop ? 2'd1 : 2'd0);
    end

    // ============================================================================================ read state
    typedef enum logic [2:0] { R_IDLE, R_REQ, R_WAIT, R_PVR1, R_PVR2, R_RET } rst_t;
    rst_t        rs;
    tgt_t        rs_t;
    logic [28:3] rs_a;
    logic        rs_burst, rs_v32, rs_sub, rs_subdone, rs_half;
    logic [1:0]  rs_cnt;
    logic        out_v, out_last;
    logic [63:0] out_d;
    assign rd_ready = rs == R_IDLE && wq_n == 2'd0 && !wr_req;
    assign rd_valid = out_v; assign rd_data = out_d; assign rd_last = out_last;

    // the 32-bit view: byte offset A of the 32-bit view is byte {A[21:2], A[22], A[1:0]} of the 64-bit view
    // (the two 4 MiB banks interleaved by 32-bit word)
    wire h_tex = h.a[28:26] == 3'd4;
    wire h_v32 = h_tex ? lmmode[h.a[25]] : h.a[24];

    // ---- CPU side of the video-memory arbiter
    logic        c_rd_req, c_rd_burst, c_rd_ready, c_rd_valid;
    logic [22:3] c_rd_addr;
    logic        c_wr_req, c_wr_burst, c_wr_last, c_wr_ready;
    logic [22:3] c_wr_addr;
    logic [63:0] c_wr_data;
    logic [7:0]  c_wr_be;
    logic        wph;                       // 32-bit view: the low word of the head beat has been written
    wire  need_lo = |h.be[3:0], need_hi = |h.be[7:4];
    wire  cur_hi  = wph || !need_lo;
    wire  [3:0]  cbe = cur_hi ? h.be[7:4] : h.be[3:0];
    wire  [31:0] cwd = cur_hi ? h.d[63:32] : h.d[31:0];
    assign c_wr_req   = h_v && h.t == T_VRAM;
    assign c_wr_addr  = h_v32 ? {h.a[21:3], cur_hi} : h.a[22:3];
    assign c_wr_data  = h_v32 ? {cwd, cwd} : h.d;
    assign c_wr_be    = h_v32 ? (h.a[22] ? {cbe, 4'd0} : {4'd0, cbe}) : h.be;
    assign c_wr_burst = h_v32 ? 1'b0 : h.burst;
    assign c_wr_last  = h_v32 ? 1'b1 : h.last;
    wire  c_wr_go     = c_wr_req && c_wr_ready;
    always_ff @(posedge clk)
        if (rst || pop) wph <= 1'b0; else if (c_wr_go && h_v32 && !cur_hi && need_hi) wph <= 1'b1;

    // ---- write dispatch from the head of the queue (not to a target whose read request is still waiting)
    wire rd_wait_ram = rs == R_REQ && rs_t == T_RAM;
    wire rd_wait_ext = rs == R_REQ && rs_t == T_EXT;
    wire rd_uses_reg = rs_t == T_PVR && (rs == R_REQ || rs == R_PVR1);
    assign ram_wr_req   = h_v && h.t == T_RAM && !rd_wait_ram;
    assign ram_wr_addr  = h.a[23:3]; assign ram_wr_data = h.d; assign ram_wr_be = h.be;
    assign ram_wr_burst = h.burst;   assign ram_wr_last = h.last;
    assign ext_wr_req   = h_v && h.t == T_EXT && !rd_wait_ext;
    assign ext_wr_addr  = h.a;       assign ext_wr_data = h.d; assign ext_wr_be = h.be;
    assign ext_wr_burst = h.burst;   assign ext_wr_last = h.last;
    assign ta_valid     = h_v && h.t == T_TA;
    // The interim ISP commands are up to 6 beats and a store-queue burst is 4: an interim packet is 64 bytes (SQ0 then
    // SQ1) and ends with the burst whose address has bit 5 set. The YUV area ends a packet with every burst.
    assign ta_data      = h.d;
    assign ta_area      = h.a[23] ? 2'd1 : (TA_INTERIM ? 2'd3 : 2'd0);
    assign ta_last      = h.last && (h.a[23] || !TA_INTERIM || h.a[5]);
    // 32-bit registers: the word is in the half the byte enables select; narrower writes write the whole register
    wire   h_hi   = |h.be[7:4];
    wire   [31:0] h_word = h_hi ? h.d[63:32] : h.d[31:0];
    assign reg_we    = h_v && h.t == T_PVR && !rd_uses_reg;
    assign reg_wdata = h_word;
    assign reg_re    = rd_uses_reg;
    assign reg_addr  = rd_uses_reg ? {rs_a[12:3], rs == R_PVR1} : {h.a[12:3], h_hi};
    wire   sb_we     = h_v && h.t == T_SB;
    always_comb begin
        case (h.t)
            T_RAM:   pop = ram_wr_req && ram_wr_ready;
            T_EXT:   pop = ext_wr_req && ext_wr_ready;
            T_TA:    pop = ta_valid && ta_ready;
            T_PVR:   pop = reg_we;
            T_VRAM:  pop = c_wr_go && (!h_v32 || cur_hi || !need_hi);
            default: pop = h_v;                 // T_SB (written now), T_NUL (dropped)
        endcase
    end

    // ============================================================================================ system block subset
    logic [63:0] sb_rdata;
    logic        irl_req;
    logic [3:0]  irl_lvl;
    logic [11:0] irl_code;
    wire  [21:0] ev_nrm = sb_nrm_in | {irq_list_end[4], 10'd0, irq_list_end[3:0], 1'b0, irq_hblank, irq_vblank_out,
                                       irq_vblank_in, {3{irq_render_done}}};
    dc_sb u_sb (.clk, .rst, .we(sb_we), .w_pg(h.a[8]), .w_o({h.a[7:3], h_hi}), .w_data(h_word),
                .r_pg(rs_a[8]), .r_o(rs_a[7:3]), .r_data(sb_rdata),
                .ev_nrm, .lv_ext(sb_ext_in), .ev_err(sb_err_in),
                .irl_req, .irl_lvl, .irl_code, .lmmode);
    assign irq_req = irl_req; assign irq_lvl = irl_lvl; assign irq_code = irl_code;

    // ============================================================================================ video-memory arbiter
    dc_vram_arb u_arb (.clk, .rst,
        .c_rd_req, .c_rd_addr, .c_rd_burst, .c_rd_ready, .c_rd_valid,
        .c_wr_req, .c_wr_addr, .c_wr_data, .c_wr_be, .c_wr_burst, .c_wr_last, .c_wr_ready,
        .g_rd_req, .g_rd_addr, .g_rd_burst, .g_rd_ready, .g_rd_valid,
        .g_wr_req, .g_wr_addr, .g_wr_data, .g_wr_be, .g_wr_burst, .g_wr_last, .g_wr_ready,
        .rsp_data, .rsp_last,
        .vram_rd_req, .vram_rd_addr, .vram_rd_burst, .vram_rd_ready, .vram_rd_valid, .vram_rd_data, .vram_rd_last,
        .vram_wr_req, .vram_wr_addr, .vram_wr_data, .vram_wr_be, .vram_wr_burst, .vram_wr_last, .vram_wr_ready);

    // ============================================================================================ reads
    // read requests to the targets, from the read state's registers
    assign ram_rd_req  = rs == R_REQ && rs_t == T_RAM;  assign ram_rd_addr = rs_a[23:3]; assign ram_rd_burst = rs_burst;
    assign ext_rd_req  = rs == R_REQ && rs_t == T_EXT;  assign ext_rd_addr = rs_a;       assign ext_rd_burst = rs_burst;
    // video memory: the 64-bit view as asked; the 32-bit view as two requests of the 64-bit view (two single beats, or two
    // bursts of four), the word of the bank A[22] taken from each beat, two words a beat for the CPU
    assign c_rd_req    = rs == R_REQ && rs_t == T_VRAM;
    assign c_rd_addr   = !rs_v32 ? rs_a[22:3] : rs_burst ? {rs_a[21:5], rs_sub, 2'b00} : {rs_a[21:3], rs_sub};
    assign c_rd_burst  = rs_burst;
    wire   [31:0] v_w  = rs_a[22] ? rsp_data[63:32] : rsp_data[31:0];

    always_ff @(posedge clk) begin
        out_v <= 1'b0; out_last <= 1'b0;
        if (rst) begin rs <= R_IDLE; end
        else begin
            case (rs)
                R_IDLE: if (rd_req && rd_ready) begin
                    rs <= R_REQ; rs_t <= dec(rd_addr[28:3], 1'b0, rd_burst); rs_a <= rd_addr[28:3]; rs_burst <= rd_burst;
                    rs_v32 <= rd_addr[24]; rs_sub <= 1'b0; rs_subdone <= 1'b0; rs_half <= 1'b0; rs_cnt <= '0;
                end
                R_REQ: case (rs_t)
                    T_RAM:  if (ram_rd_ready) rs <= R_WAIT;
                    T_EXT:  if (ext_rd_ready) rs <= R_WAIT;
                    T_VRAM: if (c_rd_ready) begin
                                if (rs_v32 && !rs_sub) rs_sub <= 1'b1;      // second request when the arbiter is free again
                                else rs <= R_WAIT;
                            end
                    T_PVR:  rs <= R_PVR1;
                    T_SB:   begin out_d <= sb_rdata; rs <= R_RET; end
                    default: begin out_d <= '1; rs <= R_RET; end
                endcase
                // the values that do not come from a memory are put together in the return register itself
                R_PVR1: begin out_d[31:0] <= reg_rdata; rs <= R_PVR2; end
                R_PVR2: begin out_d[63:32] <= reg_rdata; rs <= R_RET; end
                R_RET: begin
                    out_v <= 1'b1; rs_cnt <= rs_cnt + 1'b1;
                    if (!rs_burst || rs_cnt == 2'd3) begin out_last <= 1'b1; rs <= R_IDLE; end
                end
                default: ;
            endcase
            // data from the memories
            if (rs == R_WAIT || rs == R_REQ) case (rs_t)
                T_RAM: if (ram_rd_valid) begin
                    out_v <= 1'b1; out_d <= ram_rd_data; out_last <= ram_rd_last; if (ram_rd_last) rs <= R_IDLE;
                end
                T_EXT: if (ext_rd_valid) begin
                    out_v <= 1'b1; out_d <= ext_rd_data; out_last <= ext_rd_last; if (ext_rd_last) rs <= R_IDLE;
                end
                T_VRAM: if (c_rd_valid) begin
                    if (!rs_v32) begin
                        out_v <= 1'b1; out_d <= rsp_data; out_last <= rsp_last; if (rsp_last) rs <= R_IDLE;
                    end else begin
                        rs_half <= ~rs_half;
                        if (!rs_half) out_d[31:0] <= v_w;
                        else begin
                            out_v <= 1'b1; out_d[63:32] <= v_w;
                            if (rsp_last && rs_subdone) begin out_last <= 1'b1; rs <= R_IDLE; end
                        end
                        if (rsp_last) rs_subdone <= 1'b1;
                    end
                end
                default: ;
            endcase
        end
    end
endmodule
