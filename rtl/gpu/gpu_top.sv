// gpu_top: the PowerVR2 as far as it is built, with the ports it will keep (docs/gpu.md 11). One 100 MHz clock.
//
//   Register port   Holly's PVR registers (0x005F8000-0x005F9FFF; reg_addr = the byte offset's bits 12:2): 32-bit
//                   reads and writes, the read data one clock after reg_re. 0x000-0x7FF read back what was written
//                   (ID and REVISION are constants, SYNC_STATUS is live); 0x1000-0x1FFF is the palette RAM.
//   TA port         the TA FIFO area (0x10000000-0x11FFFFFF): bursts of 64-bit beats, ta_last on the last beat.
//                   ** Until the TA is built ** a burst on ta_area 3 is one ISP command in the interim format below;
//                   the other areas are taken and dropped.
//   Video memory    a read channel and a write channel like sh4_top's bus (docs/cpu.md 3.6): 8-byte-aligned addresses
//                   of the 8 MiB, bursts of four beats; one beat per vm_*_ready. Each request says which view its
//                   address is in (vm_*_v32): the 64-bit view for textures (and a render to a texture, FB_W_SOF bit
//                   24), the 32-bit view (two 4 MiB banks, a beat = two consecutive words of one bank) for the rest:
//                   region array, object lists, parameter records, frame buffers (docs/gpu.md 6).
//   Interrupts      one-clock pulses: render done, the five list ends (zero until the TA exists), V-blank in and out,
//                   H-blank.
//   Video           pixel enable (27 or 13.5 MHz as 27 or 13.5 enables in 100 clocks), syncs, display enable, field,
//                   RGB888: the sync generator and the frame-buffer read-out (gpu_video, docs/gpu.md 5g).
//
// Inside: the registers, the interim command decoder, the ISP (isp_tile), a tile sequencer that reads each finished
// pass's tags and 1/w and offers them a pixel a clock to the TSP front end (tsp_front: the polygon's parameters read from
// video memory by its tag, interpolation, mip level, texel cache and decoders; pixels without a tag in the opaque pass
// take ISP_BACKGND_T's low 24 bits until the background plane is built), the TSP back end (tsp_shade), the write-back of
// each finished tile to FB_W_SOF1 with FB_W_LINESTRIDE in the format of FB_W_CTRL inside FB_X_CLIP / FB_Y_CLIP, and the
// sync generator with the frame-buffer read-out (gpu_video), which shares the read channel.
// Punch-through layers (the walker's renders only; the interim commands have none): docs/gpu.md 5.6.
// A tag is the address of the triangle's parameter record in 32-byte units (docs/gpu.md 5d).
//
// Interim ISP command (ta_area 3), bits of the burst's beats {beat5 .. beat0}:
//   [1:0] op (0 TILE, 1 PASS, 2 TRI, 3 END)  [2] END: last pass of the tile  [3] END: last tile of the render
//   [9:4] tile x  [14:10] tile y  [15] translucent  [16] first layer  [47:17] background depth
//   [67:48] x0 [87:68] y0 [107:88] x1 [127:108] y1 [147:128] x2 [167:148] y2  [170:168] bias  [178:171] ze
//   [210:179] z0  [244:211] dzx  [278:245] dzy  [302:279] tag  [305:303] compare mode  [306] depth write disable
module gpu_top #(
    parameter int L        = 2,
    parameter bit AUTOSORT = 1'b1,
    parameter bit MODVOL   = 1'b1,              // modifier volumes (0: the volumes' triangles are dropped, no shadows; docs/audio-cuts.md)
    parameter int YUV      = 3,                 // the texel decoders' YUV conversion: 3 tables (8 M10K), 1 logic, 0 DSP blocks
    parameter bit INTERIM  = 1'b0,              // simulation only: the interim ISP commands on ta_area 3
    parameter bit VLONG    = 1'b0,              // the read-out asks for 32-beat reads (dc_vmem)
    parameter int VFD      = 256,               // the read-out FIFO's depth in beats
    parameter int VURG     = 64,                // the read-out asks with priority below this many beats in the FIFO
    parameter int VXSH     = 0,                 // extra lines of vertical blanking (gpu_spg XSH)
    parameter int L0W      = 0,                 // (0: off) SPG_STATUS reads give line 0 once if line 0 went by since the last read and the line is still below L0W (see sync_rd)
    parameter bit L0M      = 1'b0,              // with L0W: 0 = the first read after line 0 gives line 0, 1 = every read in lines 0 .. L0W-1 gives line 0
    parameter bit AXSH     = 1'b0,              // with VXSH: the extra lines only in frames after one with a polling loop on SPG_STATUS (see xs_on)
    parameter int TAF      = 0                  // the polygon area's input FIFO (beats; 0: none): the CPU's store queues are not held while the TA works on a parameter
) (
    input  logic        clk,
    input  logic        rst,
    // ---- registers
    input  logic        reg_we,
    input  logic        reg_re,
    input  logic [10:0] reg_addr,
    input  logic [31:0] reg_wdata,
    output logic [31:0] reg_rdata,
    // ---- TA FIFO area
    input  logic        ta_valid,
    output logic        ta_ready,
    input  logic [1:0]  ta_area,                // 0 polygons, 1 YUV, 2 direct texture, 3 interim ISP commands
    input  logic [63:0] ta_data,
    input  logic        ta_last,
    // ---- video memory: read channel
    output logic        vm_rd_req,
    output logic [23:3] vm_rd_addr,
    output logic        vm_rd_burst,
    output logic        vm_rd_urgent,
    output logic        vm_rd_long,             // the read-out's request is 32 beats (vm_rd_burst, vm_rd_v32); with address bit 3 set, 12 (the TSP's parameter record)           // the request is the read-out's, and its FIFO is running low
    output logic        vm_rd_v32,
    input  logic        vm_rd_ready,
    input  logic        vm_rd_valid,
    input  logic [63:0] vm_rd_data,
    input  logic        vm_rd_last,
    // ---- video memory: write channel
    output logic        vm_wr_req,
    output logic [23:3] vm_wr_addr,
    output logic [63:0] vm_wr_data,
    output logic [7:0]  vm_wr_be,
    output logic        vm_wr_burst,
    output logic        vm_wr_last,
    output logic        vm_wr_v32,
    output logic        vm_wr_long,             // the burst is 16 beats from a 128-byte block's start (the TA's record; with vm_wr_burst, vm_wr_v32)
    input  logic        vm_wr_ready,
    // ---- interrupts
    output logic        irq_render_done,
    output logic        rend_busy,              // observation: a render is under way (from STARTRENDER to its end interrupt)
    output logic        ta_empty,               // nothing of the polygon area waits in the TA's input FIFO (dc_top holds the register writes until then)
    output logic [4:0]  irq_list_end,
    output logic        irq_yuv,                // the YUV converter has done its last macroblock
    output logic        irq_vblank_in,
    output logic        irq_vblank_out,
    output logic        irq_hblank,
    output logic [15:0] dbg_g,              // observation: the video-memory read and write channels
    output logic        vid_uf,             // observation: a pixel of the picture was late
    output logic [31:0] vid_ufs,            // observation: the read-out's state at the first late pixel of the last run (gpu_fbread)
    // ---- video
    output logic        vid_ce,
    output logic        vid_hs,
    output logic        vid_vs,
    output logic        vid_de,
    output logic [23:0] vid_rgb,
    output logic        vid_field,              // the field shown (0 the first; always 0 when not interlaced)
    output logic        vid_il                  // SPG_CONTROL's interlace bit
);
    localparam int AW = $clog2(1024 / L);
    localparam int LG = $clog2(L);
    localparam int LGW = LG > 0 ? LG : 1;       // the lane counter's width (L = 1: one bit that stays 0)

    // =====================================================================================================
    // Registers
    // =====================================================================================================
    logic [31:0] r_fbw_ctrl, r_fbw_mod, r_fbw_sof, r_bg_z, r_fog_col, r_pt_ref, r_border;
    logic [23:0] r_fog_colv;
    logic [8:0]  r_shad;                        // FPU_SHAD_SCALE: intensity shadow on (8), the shadow's scale (7:0)
    logic [7:0]  fog_m;                         // FOG_DENSITY's mantissa with its leading one at bit 7,
    logic signed [8:0] fog_e;                   // and its exponent less the shift
    logic [26:0] r_bg_cfg;
    logic [22:20] r_param_base;
    logic [24:0] r_fbw_sof2;
    logic [10:0] r_xclip_min, r_xclip_max;
    logic [9:0]  r_yclip_min, r_yclip_max;
    // (the 240p build, not VGA480): a picture drawn for a 640-pixel width (FB_X_CLIP up to 639) is drawn at half the width, one for 480 lines (FB_Y_CLIP up
    // to 479) at half the height: the TA halves the vertices' x / y, the read-out shows the 320 x 240 corner (each pixel twice across: the Pocket
    // takes every other one). A smaller picture (a texture drawn into, a 240-line mode) keeps its size in that direction.
    logic        rs_x, rs_y;
`ifdef VGA480
    assign rs_x = 1'b0;
    assign rs_y = 1'b0;
`elsif RGB480I
    assign rs_x = 1'b0;
    assign rs_y = 1'b0;
`else
    always_ff @(posedge clk) begin rs_x <= r_xclip_max >= 11'd639; rs_y <= r_yclip_max >= 10'd479; end
`endif
    logic        r_wfield2;
    logic [4:0]  r_txctl;
    logic [1:0]  r_palctl;
    logic [22:0] r_region;
    logic        r_rtype2, r_presort, start_render;
    logic [22:0] r_ta_ol_base, r_ta_isp_base, r_ta_ol_limit, r_ta_isp_limit, r_ta_opb_init;     // the tile accelerator's
    logic [5:0]  r_ta_clip_x;
    logic [3:0]  r_ta_clip_y;
    logic [9:0]  r_ta_alloc;
    logic        r_ta_down, ta_list_init, ta_list_cont, rd_opb, rd_itp;
    logic [22:3] r_yuv_base;                    // the YUV converter's
    logic [5:0]  r_yuv_usz, r_yuv_vsz;
    logic        r_yuv_tex, yuv_restart, rd_ycnt;
    logic [12:0] yuv_count;
    logic [20:0] ta_next_opb;
    logic [16:0] ta_itp;
    logic [31:0] reg_q, pal_q;
    logic        rd_pal, rd_id, rd_rev, rd_sync;
    logic [31:0] sync_status;
    wire  pal_sel = reg_addr[10];
    gpu_sdpram #(.W(32), .D(512))  u_regram (.clk, .we(reg_we && !pal_sel), .wa(reg_addr[8:0]), .wd(reg_wdata),
                                             .ra(reg_addr[8:0]), .q(reg_q));
    // the palette RAM is in the TSP front end (tsp_front, ports pal_*), and so is the fog table (0x200-0x3FC)
    // the registers' writes a clock late, from registers: the CPU's register address (dc_top's read / write select) -> the decode -> a register's
    // enable was a path of its own (seed 73: rd_uses_reg -> r_ta_isp_base, -0.43 ns); nothing reads these registers in the clock after a write
    logic        rw_we;
    logic [8:0]  rw_a;
    logic [31:0] rw_d;
    always_ff @(posedge clk) begin rw_we <= reg_we && !pal_sel && !rst; rw_a <= reg_addr[8:0]; rw_d <= reg_wdata; end
    always_ff @(posedge clk) begin
        start_render <= reg_we && !pal_sel && reg_addr[8:0] == 9'h005;      // 0x014 STARTRENDER
        ta_list_init <= reg_we && !pal_sel && reg_addr[8:0] == 9'h051 && reg_wdata[31];     // 0x144 TA_LIST_INIT
        ta_list_cont <= reg_we && !pal_sel && reg_addr[8:0] == 9'h058 && reg_wdata[31];     // 0x160 TA_LIST_CONT
        yuv_restart  <= reg_we && !pal_sel && reg_addr[8:1] == 8'h29;                       // 0x148, 0x14C: the converter starts over
        rd_opb <= reg_addr == 11'h04D; rd_itp <= reg_addr == 11'h04E;                       // 0x134, 0x138
        rd_ycnt <= reg_addr == 11'h054;                                                     // 0x150 TA_YUV_TEX_CNT
        rd_pal <= pal_sel; rd_id <= reg_addr == 11'h000; rd_rev <= reg_addr == 11'h001; rd_sync <= reg_addr == 11'h043;
        if (rst) begin
            r_fbw_ctrl <= '0; r_fbw_mod <= '0; r_fbw_sof <= '0; r_bg_z <= '0; r_bg_cfg <= '0; r_param_base <= '0; r_fog_col <= '0; r_pt_ref <= '0;
            r_fog_colv <= '0; fog_m <= '0; fog_e <= '0; r_shad <= '0;
            r_border <= '0; r_txctl <= '0;
            r_fbw_sof2 <= '0; r_xclip_min <= '0; r_xclip_max <= '0; r_yclip_min <= '0; r_yclip_max <= '0; r_wfield2 <= 1'b0;
            r_palctl <= '0; r_region <= '0; r_rtype2 <= 1'b0; r_presort <= 1'b0;
            r_ta_ol_base <= '0; r_ta_isp_base <= '0; r_ta_ol_limit <= '0; r_ta_isp_limit <= '0; r_ta_opb_init <= '0;
            r_ta_clip_x <= '0; r_ta_clip_y <= '0; r_ta_alloc <= '0; r_ta_down <= 1'b0;
            r_yuv_base <= '0; r_yuv_usz <= '0; r_yuv_vsz <= '0; r_yuv_tex <= 1'b0;
        end else if (rw_we) case (rw_a)
            9'h010: r_border   <= rw_d;    // 0x040 BORDER_COLOR
            9'h012: r_fbw_ctrl <= rw_d;    // 0x048 FB_W_CTRL (pack mode 2:0, dither 3, K value 15:8, alpha threshold 23:16)
            9'h013: r_fbw_mod  <= rw_d;    // 0x04C FB_W_LINESTRIDE (8-byte units)
            9'h018: r_fbw_sof  <= rw_d;    // 0x060 FB_W_SOF1
            9'h022: r_bg_z     <= rw_d;    // 0x088 ISP_BACKGND_D
            9'h023: r_bg_cfg   <= rw_d[26:0];  // 0x08C ISP_BACKGND_T: skip 26:24, the plane's word 23:3, first vertex 2:0
            9'h008: r_param_base <= rw_d[22:20];   // 0x020 PARAM_BASE
            9'h02C: r_fog_col  <= rw_d;    // 0x0B0 FOG_COL_RAM
            9'h02D: r_fog_colv <= rw_d[23:0];  // 0x0B4 FOG_COL_VERT
            9'h02E: begin                      // 0x0B8 FOG_DENSITY: mantissa 15:8 (Q1.7), exponent 7:0 (signed), kept normalised (leading one at bit 7) with the exponent less the shift
                logic [2:0] lz;
                lz = 3'd0;
                for (int i = 0; i < 8; i++) if (rw_d[8 + i]) lz = 3'(7 - i);
                fog_m <= rw_d[15:8] << lz;
                fog_e <= $signed({rw_d[7], rw_d[7:0]}) - $signed({6'd0, lz});
            end
            9'h019: r_fbw_sof2 <= rw_d[24:0];  // 0x064 FB_W_SOF2
            9'h01A: begin r_xclip_min <= rw_d[10:0]; r_xclip_max <= rw_d[26:16]; end      // 0x068 FB_X_CLIP
            9'h01B: begin r_yclip_min <= rw_d[9:0];  r_yclip_max <= rw_d[25:16]; end      // 0x06C FB_Y_CLIP
            9'h03D: r_wfield2  <= rw_d[17] && rw_d[18];   // 0x0F4 SCALER_CTL: interlace and field select
            9'h00B: r_region   <= rw_d[22:0];  // 0x02C REGION_BASE
            9'h01D: r_shad     <= rw_d[8:0];   // 0x074 FPU_SHAD_SCALE
            9'h01F: r_rtype2   <= rw_d[21];    // 0x07C FPU_PARAM_CFG: region array type 2
            9'h026: r_presort  <= rw_d[0];     // 0x098 ISP_FEED_CFG: pre-sorted translucency (region array type 1)
            9'h039: r_txctl    <= rw_d[4:0];   // 0x0E4 TEXT_CONTROL (stride)
            9'h042: r_palctl   <= rw_d[1:0];   // 0x108 PAL_RAM_CTRL
            9'h047: r_pt_ref   <= rw_d;    // 0x11C PT_ALPHA_REF
            9'h049: r_ta_ol_base   <= rw_d[22:0];  // 0x124 TA_OL_BASE
            9'h04A: r_ta_isp_base  <= rw_d[22:0];  // 0x128 TA_ISP_BASE
            9'h04B: r_ta_ol_limit  <= rw_d[22:0];  // 0x12C TA_OL_LIMIT
            9'h04C: r_ta_isp_limit <= rw_d[22:0];  // 0x130 TA_ISP_LIMIT
            9'h04F: begin r_ta_clip_x <= rw_d[5:0]; r_ta_clip_y <= rw_d[19:16]; end       // 0x13C TA_GLOB_TILE_CLIP
            9'h050: begin                       // 0x140 TA_ALLOC_CTRL
                r_ta_alloc <= {rw_d[17:16], rw_d[13:12], rw_d[9:8], rw_d[5:4], rw_d[1:0]};
                r_ta_down  <= rw_d[20];
            end
            9'h059: r_ta_opb_init  <= rw_d[22:0];  // 0x164 TA_NEXT_OPB_INIT
            9'h052: r_yuv_base <= rw_d[22:3];      // 0x148 TA_YUV_TEX_BASE
            9'h053: begin r_yuv_usz <= rw_d[5:0]; r_yuv_vsz <= rw_d[13:8]; r_yuv_tex <= rw_d[16]; end    // 0x14C TA_YUV_TEX_CTRL
            default: ;
        endcase
    end
    // Line 0 seen (L0W != 0): Sonic Adventure's movie player waits for SPG_STATUS to read line 0 in a polling loop, and this CPU spends the
    // lines around line 0 in the game's V-blank handler, so the loop never sees it (the movie start hung with the console's own frame; the
    // frame was lengthened instead, XSH). With L0W the first read after line 0 went by, within L0W lines of it, gives line 0: the loop goes on a few
    // lines late, as it would after a slow handler on the console. The status bits other than the line are the real ones.
    // Adaptive extra lines (AXSH): the lines are there for a program that busy-waits on SPG_STATUS for a line (Sonic Adventure's movie player waits
    // for line 0 and this CPU, in the V-blank handler around it, missed it every frame). A frame with 256 SPG_STATUS reads or more turns the extra
    // lines on for the next 255 frames (4.5 s); otherwise the CPU sees the console's own frame (16.7 ms instead of 18.75 ms a V-blank).
    logic [9:0]  ax_vq; logic [8:0] ax_n; logic [7:0] ax_cnt; logic xs_on;
    always_ff @(posedge clk) begin
        ax_vq <= sync_status[9:0];
        if (reg_re && reg_addr == 11'h043 && !ax_n[8]) ax_n <= ax_n + 9'd1;
        if (sync_status[9:0] == 10'd0 && ax_vq != 10'd0) begin
            ax_n <= '0;
            if (ax_n[8]) ax_cnt <= 8'd255; else if (ax_cnt != 8'd0) ax_cnt <= ax_cnt - 8'd1;
        end
        if (rst) begin ax_n <= '0; ax_cnt <= 8'd0; end                      // (off at reset: the boot runs with the console's frame)
    end
    assign xs_on = !AXSH || ax_cnt != 8'd0;
    logic        l0_seen;
    always_ff @(posedge clk) begin
        if (sync_status[9:0] == 10'd0) l0_seen <= 1'b1;
        else if (reg_re && reg_addr == 11'h043) l0_seen <= 1'b0;
        if (rst || L0W == 0) l0_seen <= 1'b0;
    end
    logic [31:0] sync_rd;
    always_ff @(posedge clk) sync_rd <= ((L0M || l0_seen) && sync_status[9:0] < 10'(L0W)) ? {sync_status[31:10], 10'd0} : sync_status;
    assign reg_rdata = rd_pal ? pal_q : rd_id ? 32'h17FD11DB : rd_rev ? 32'h0000_0011 : rd_sync ? (L0W != 0 ? sync_rd : sync_status) :
                       rd_opb ? {9'b0, ta_next_opb, 2'b0} : rd_itp ? {8'b0, ta_itp, 7'b0} : rd_ycnt ? {19'b0, yuv_count} : reg_q;

    // =====================================================================================================
    // Commands for the ISP: the object-list walker (STARTRENDER), or the interim decoder (a burst on area 3 is one
    // command) while the walker is idle. Both use the 384-bit buffer: the walker writes its records' beats into it.
    // =====================================================================================================
    logic [63:0] cb [6];
    logic [2:0]  cbn;
    logic        cmd_v;
    logic [5:0]  cur_tx;
    logic [4:0]  cur_ty;
    logic        isp_ready;
    wire  [383:0] cw = {cb[5], cb[4], cb[3], cb[2], cb[1], cb[0]};
    logic        w_busy, w_rec_we, w_cmd_v, w_trans, w_pt, w_ps, w_first, w_tl, w_fl, w_kp, w_nf, w_zwd, w_mv, w_void;
    logic [1:0]  w_rec_k, w_op;
    logic [63:0] w_rec_d;
    logic [5:0]  w_tx;
    logic [4:0]  w_ty;
    logic [23:0] w_tag;
    logic [2:0]  w_cmp;
    logic        w_vm_req, w_vm_burst, w_vm_ready, w_vm_valid;
    logic [23:3] w_vm_addr;
    logic        done_valid, done_set, done_trans, done_pt, done_more, isp_idle, isp_p0_idle;
`ifdef ISP_HOLD
    // the command buffer is the ISP's P0 (isp_tile HOLD): the next record is not read, nor an interim burst taken, before the ISP has taken the triangle (docs/isp-copies.md)
    localparam bit HOLD_ON = 1'b1;
    wire         p0_gate = isp_p0_idle;
`else
    localparam bit HOLD_ON = 1'b0;
    wire         p0_gate = 1'b1;
`endif
    logic        pt_done, pt_more;              // a punch-through pass is shaded and its answers are in: another layer
    // the background: what the walker read from the plane at STARTRENDER. The interim commands have no plane and no
    // STARTRENDER: until the first one (INTERIM only) ISP_BACKGND_T's low 24 bits are the colour, opaque
    logic [31:0] w_bg_col;
    logic [6:0]  w_bg_bl;
    logic        w_seen;
    always_ff @(posedge clk) if (rst) w_seen <= 1'b0; else if (start_render) w_seen <= 1'b1;
    always_ff @(posedge clk) if (rst || irq_render_done) rend_busy <= 1'b0; else if (start_render) rend_busy <= 1'b1;
    wire  [31:0] bg_col = (INTERIM && !w_seen) ? {8'hFF, r_bg_cfg[23:0]} : w_bg_col;
    wire  [6:0]  bg_bl  = (INTERIM && !w_seen) ? 7'b1_001_000 : w_bg_bl;
    gpu_olw #(.MODVOL(MODVOL)) u_olw (.clk, .rst, .start(start_render), .region_base(r_region), .rs_x, .rs_y, .type2(r_rtype2), .presort(r_presort), .busy(w_busy),
        .param_base(r_param_base), .bg_tag(r_bg_cfg), .bg_col(w_bg_col), .bg_bl(w_bg_bl),
        .vm_req(w_vm_req), .vm_addr(w_vm_addr), .vm_burst(w_vm_burst), .vm_ready(w_vm_ready), .vm_valid(w_vm_valid),
        .vm_data(vm_rd_data), .vm_last(vm_rd_last),
        .rec_we(w_rec_we), .rec_k(w_rec_k), .rec_d(w_rec_d), .cmd_v(w_cmd_v), .cmd_take(!cmd_v && isp_ready),
        .cmd_op(w_op), .cmd_tx(w_tx), .cmd_ty(w_ty), .cmd_trans(w_trans), .cmd_pt(w_pt), .cmd_ps(w_ps), .cmd_first(w_first), .cmd_tl(w_tl), .cmd_fl(w_fl), .cmd_kp(w_kp), .cmd_nf(w_nf),
        .cmd_tag(w_tag), .cmd_cmp(w_cmp), .cmd_zwd(w_zwd), .cmd_mv(w_mv), .cmd_void(w_void), .p0_idle(p0_gate), .done_valid, .done_more, .pt_done, .pt_more);
    logic        tap_ready;                     // the tile accelerator takes the polygon area's beats
    logic        y_ready;                       // the YUV converter takes its area's
    logic        tf_ready;                      // the polygon area's input (the FIFO's, or the TA's)
    assign ta_ready = ta_area == 2'd0 ? tf_ready : ta_area == 2'd1 ? y_ready : (!cmd_v && !w_busy && p0_gate);
    wire        i_v     = cmd_v || w_cmd_v;
    wire        i_w     = !cmd_v;               // the command comes from the walker
    wire [1:0]  i_op    = i_w ? w_op : cw[1:0];
    wire [5:0]  i_tx    = i_w ? w_tx : cw[9:4];
    wire [4:0]  i_ty    = i_w ? w_ty : cw[14:10];
    wire        i_tl    = i_w ? w_tl : cw[2];
    wire        i_fl    = i_w ? w_fl : cw[3];
    // what an END says about its pass, in pass order: {depth kept, no write-back, render last, tile last, tile x, tile y}
    // (a translucent pass's "last" flags hold unless the ISP finds more layers; a punch-through pass's, unless another
    // layer is needed; the first two are the tile's: the region entry's bits 30 and 28)
    logic [14:0] endq [4];
    logic [1:0]  endq_w, endq_r;
    always_ff @(posedge clk) begin
        if (rst) begin cmd_v <= 1'b0; cbn <= '0; endq_w <= '0; end
        else begin
            if (INTERIM && ta_valid && ta_ready && ta_area[1]) begin
                if (ta_area == 2'd3 && cbn < 3'd6) cb[cbn] <= ta_data;
                if (ta_last) begin cbn <= '0; cmd_v <= ta_area == 2'd3; end
                else cbn <= cbn + 1'b1;
                if (cbn == 3'd0) for (int j = 1; j < 6; j++) cb[j] <= '0;
            end
            if (w_rec_we) begin cb[w_rec_k][63:48] <= w_rec_d[15:0]; cb[3'(w_rec_k) + 3'd1][47:0] <= w_rec_d[63:16]; end
            if (i_v && isp_ready) begin
                cmd_v <= 1'b0;
                if (i_op == 2'd0) begin cur_tx <= i_tx; cur_ty <= i_ty; end
                if (i_op == 2'd3) begin endq[endq_w] <= {i_w && w_kp, i_w && w_nf, i_fl, i_tl, cur_tx, cur_ty}; endq_w <= endq_w + 1'b1; end
            end
        end
    end

    // =====================================================================================================
    // ISP
    // =====================================================================================================
    logic        tsp_set, tsp_release, tsp_release_set;
    logic [AW-1:0] tsp_addr;
    logic [L*24-1:0] tsp_tag;
    logic [L-1:0] tsp_hit, tsp_shd;             // shd: the pixel is inside a modifier volume (opaque pass)
    logic [L*31-1:0] tsp_z;
    logic        ao_valid, ao_pass;             // the TSP's answer for a pixel: written (the alpha test)
    logic [9:0]  ao_pix;
    logic        sh_v, sh_pt;
    isp_tile #(.L(L), .AUTOSORT(AUTOSORT), .MODVOL(MODVOL), .HOLD(HOLD_ON), .HOLDT(HOLD_ON && !INTERIM)) u_isp (
        .clk, .rst, .in_valid(i_v), .in_ready(isp_ready), .in_op(i_op), .in_tx(i_tx), .in_ty(i_ty),
        .in_bgz(i_w ? r_bg_z[30:0] : cw[47:17]), .in_trans(i_w ? w_trans : cw[15]), .in_pt(i_w && w_pt), .in_presort(i_w && w_ps), .in_keep(i_w && w_kp), .in_first(i_w ? w_first : cw[16]),
        .in_x0(cw[67:48]), .in_y0(cw[87:68]), .in_x1(cw[107:88]), .in_y1(cw[127:108]), .in_x2(cw[147:128]), .in_y2(cw[167:148]),
        .in_bias(cw[170:168]), .in_ze(cw[178:171]), .in_z0(cw[210:179]), .in_dzx(cw[244:211]), .in_dzy(cw[278:245]),
        .in_tag(i_w ? w_tag : cw[302:279]), .in_cmp(i_w ? w_cmp : cw[305:303]), .in_zwd(i_w ? w_zwd : cw[306]),
        .in_mv(i_w && w_mv), .in_void(i_w && w_void),
        .done_valid, .done_set, .done_trans, .done_pt, .done_more,
        .cm_valid(ao_valid && ao_pass && sh_v && sh_pt), .cm_pix(ao_pix),
        .tsp_set, .tsp_addr, .tsp_tag, .tsp_hit, .tsp_shd, .tsp_z, .tsp_release, .tsp_release_set, .idle(isp_idle), .p0_idle(isp_p0_idle));

    // =====================================================================================================
    // Tile sequencer: each finished pass's tags and 1/w, L pixels a read, to the TSP one pixel a clock
    // =====================================================================================================
    // passes waiting to be shaded (at most two: the ISP has two tag sets)
    logic        pq_v [2];
    logic        pq_set [2], pq_trans [2], pq_pt [2], pq_more [2];
    logic [14:0] pq_end [2];
    logic        pq_r;
    // the pass being read
    logic        sh_trans, sh_set, rel_sent;
    logic        sh_more, pt_fail;              // punch-through: the ISP has more layers; a pixel failed the alpha test
    logic [14:0] sh_end;
    logic [AW-1:0] sh_addr;
    logic        sh_rd_done;
    logic        rd_v1, rd_v2;                  // reads in flight (two clocks)
    logic [AW-1:0] rd_a1, rd_a2, ra_h;
    // The tag word being offered (one register) and, behind it, the word still at the ISP's read port: the port's
    // pipeline is fed the address of the last read until the next one, so the word read last stays there (tw_pend)
    // until the register is free. At most two words are out at a time: offered, waiting at the port or on their way.
    logic [L*24-1:0] tw_tag;
    logic [L*31-1:0] tw_z;
    logic [L-1:0]  tw_hit, tw_shd;
    logic [AW-1:0] tw_a;
    logic        tw_v, tw_pend;
    logic [LGW-1:0] lane;
    logic        cbuf;                          // the colour buffer of the tile being shaded
    logic        fe_ready, fe_idle, tsp_idle, tsp_in_ready;
    logic        tile_end;                      // the tile's last pass is out: write it back when the TSP is empty
    logic        wbr_v;                         // the write-back is reading a buffer
    logic        wb_busy [2];
    logic        wb_start, wb_sel, wbr_buf;
    logic [12:0] wb_end;
    logic [L*31-1:0] tsp_zw;

    wire [2:0] tw_out = {2'b0, tw_v} + {2'b0, tw_pend} + {2'b0, rd_v1} + {2'b0, rd_v2};
    wire can_read = sh_v && !sh_rd_done && tw_out < 3'd2;
    // the pixel offered to the TSP front end straight from the tag word's register (the front end's own stage 1 registers it): opaque: every pixel, the background where
    // there is no tag; translucent, punch-through and the opaque pass of a tile whose depth is kept: the pass's pixels only (the others are dropped)
    wire want     = !(sh_trans || sh_pt || sh_end[14]) || lane_hit;
    wire fe_v     = tw_v && want;
    wire pix_go   = tw_v && (!want || fe_ready);
    wire tw_pop   = pix_go && lane == LGW'(L - 1);
    assign tsp_set  = sh_set;
    assign tsp_addr = can_read ? sh_addr : ra_h;
    wire         tw_load  = (rd_v2 || tw_pend) && (!tw_v || tw_pop);    // the word at the port moves to the register
    wire  [23:0] lane_tag = tw_tag[lane*24 +: 24];
    wire  [30:0] lane_z   = tw_z[lane*31 +: 31];
    wire         lane_hit = tw_hit[lane];
    // a translucent pass starts on an empty TSP (a pixel of the previous layer still in flight would be blended after it)
    // and so does a punch-through pass (the alpha test is on for the pass's pixels alone), which also ends on one: its
    // last answer has been given then (the ISP holds the next command back while an answer is in its stages)
    // the first pass of a render starts on an idle front end, which then forgets the previous render's parameters and texels
    logic        new_r, render_end;
    // (the front end's and the TSP's idle flags a clock late, from registers, with no pixel offered in that clock: they are empty now too, as nothing
    //  starts them but a pixel. The texel cache's stages -> idle -> the tile's write-back start was a worst path of the area-technique fits)
    logic fidl_q, tidl_q;
    always_ff @(posedge clk) begin fidl_q <= fe_idle && !fe_v && !rst; tidl_q <= fe_idle && tsp_idle && !fe_v && !rst; end
    wire tsp_empty = !fe_v && tidl_q;
    wire pass_ok = ((!pq_trans[pq_r] && !pq_pt[pq_r]) || tsp_empty) && (!new_r || (!fe_v && fidl_q));
    wire sh_last = sh_v && rel_sent && !tw_v && (!sh_pt || (tsp_empty && !ao_valid));
    wire sh_again = sh_pt && pt_fail && sh_more;

    always_ff @(posedge clk) begin
        tsp_release <= 1'b0; wb_start <= 1'b0; render_end <= 1'b0; pt_done <= 1'b0;
        if (rst) begin
            new_r <= 1'b1;
            pq_v[0] <= 1'b0; pq_v[1] <= 1'b0; pq_r <= 1'b0; sh_v <= 1'b0; endq_r <= '0; tw_v <= 1'b0; tw_pend <= 1'b0;
            lane <= '0; cbuf <= 1'b0; rd_v1 <= 1'b0; rd_v2 <= 1'b0; tile_end <= 1'b0; rel_sent <= 1'b0;
        end else begin
            if (done_valid) begin
                logic wsel; wsel = pq_v[pq_r] ? ~pq_r : pq_r;
                pq_v[wsel] <= 1'b1; pq_set[wsel] <= done_set; pq_trans[wsel] <= done_trans;
                pq_pt[wsel] <= done_pt; pq_more[wsel] <= done_more;
                pq_end[wsel] <= endq[endq_r] & ~((done_trans && done_more) ? 15'h1800 : 15'h0);
                endq_r <= endq_r + 1'b1;
            end
            // the oldest pass starts when nothing is read; a new tile waits for its colour buffer's write-back
            if (!sh_v && pq_v[pq_r] && !tile_end && !wb_start && !wb_busy[cbuf] && pass_ok) begin
                sh_v <= 1'b1; sh_set <= pq_set[pq_r]; sh_trans <= pq_trans[pq_r]; sh_end <= pq_end[pq_r];
                sh_pt <= pq_pt[pq_r]; sh_more <= pq_more[pq_r]; pt_fail <= 1'b0;
                sh_addr <= '0; sh_rd_done <= 1'b0; rel_sent <= 1'b0; pq_v[pq_r] <= 1'b0; pq_r <= ~pq_r;
                if (new_r) begin new_r <= 1'b0; render_end <= 1'b1; end
            end
            rd_v1 <= can_read; rd_a1 <= tsp_addr; rd_v2 <= rd_v1; rd_a2 <= rd_a1;
            if (can_read) begin
                sh_addr <= sh_addr + 1'b1; ra_h <= sh_addr;
                if (sh_addr == AW'((1024 / L) - 1)) sh_rd_done <= 1'b1;
            end
            if (tw_load) begin
                tw_tag <= tsp_tag; tw_z <= tsp_zw; tw_hit <= tsp_hit; tw_shd <= tsp_shd; tw_a <= rd_a2;
                tw_v <= 1'b1; tw_pend <= 1'b0;
            end else begin
                if (tw_pop) tw_v <= 1'b0;
                if (rd_v2) tw_pend <= 1'b1;
            end
            if (pix_go) lane <= (L == 1) ? '0 : lane + 1'b1;
            // all of the set read: it goes back to the ISP; all of its pixels offered: the pass is over
            if (sh_v && sh_rd_done && !rd_v1 && !rd_v2 && !tw_pend && !rel_sent) begin
                tsp_release <= 1'b1; tsp_release_set <= sh_set; rel_sent <= 1'b1;
            end
            if (ao_valid && !ao_pass) pt_fail <= 1'b1;
            if (sh_last) begin
                sh_v <= 1'b0;
                if (sh_end[11] && !sh_again) tile_end <= 1'b1;
                pt_done <= sh_pt; pt_more <= sh_again;
            end
            if (tile_end && tsp_empty && !wbr_v && !wb_start) begin
                // (a tile that is not written back leaves its colours where they are, for the next tile: whose first
                // pass, like any tile's, starts after this, on an empty TSP)
                tile_end <= 1'b0;
                if (!sh_end[13]) begin wb_start <= 1'b1; wb_end <= sh_end[12:0]; wb_sel <= cbuf; cbuf <= ~cbuf; end
                if (sh_end[12]) new_r <= 1'b1;
            end
        end
    end

    // =====================================================================================================
    // TSP: front end (parameters, interpolation, texels) and back end (shading, blending, colour buffers)
    // =====================================================================================================
    logic        f_valid, f_buf, f_tex, f_ita, f_ua, f_offs, f_fog, f_fogv;
    logic [9:0]  f_pix;
    logic [31:0] f_t [4];
    logic [7:0]  f_fu, f_fv, f_fogf;
    logic [31:0] f_base, f_off;
    logic [1:0]  f_inst;
    logic [2:0]  f_sf, f_df;
    logic        f_shd;
    logic        f_vm_req, f_vm_burst, f_vm_v32, f_vm_ready, f_vm_valid, f_vm_long;
    logic [23:3] f_vm_addr;
    // the read channel: one request at a time, the TSP front end first; the beats go to the request's owner
    // the read-out goes first when its FIFO runs low, and last otherwise
    logic [1:0]  rd_own;                        // 0 none, 1 front end, 2 walker, 3 read-out
    logic        v_vm_req, v_vm_urgent, v_vm_long;
    logic [22:3] v_vm_addr;
    // Which source is asked for is chosen in one clock and held in a register (rq_src) until its read is accepted: the choice, the
    // memory's ready and the sources' states were one path across the front end, the walker and the arbiter. The request itself, its
    // address and its flags are the chosen source's own, live (they may change while the request waits); a source that takes its
    // request back (the walker, when a command arrives) lets the choice go. Nothing is chosen while a choice is held or a read is
    // in flight (rd_own).
    logic        rq_v;
    logic [1:0]  rq_src;
    wire         p_v = v_vm_req && (v_vm_urgent || (!f_vm_req && !w_vm_req));
    wire         p_f = !p_v && f_vm_req;
    wire         p_w = !p_v && !f_vm_req && w_vm_req;
    wire         take = !rq_v && rd_own == 2'd0 && (p_v || p_f || p_w);
    wire         s_f = rq_src == 2'd1, s_v = rq_src == 2'd3;
    // (no source takes its request back before its ready: the arbiter sees the register `rq_v`; a simulation check watches that none does)
`ifdef VERILATOR
    always_ff @(posedge clk) if (!rst && rq_v && ((s_f && !f_vm_req) || (s_v && !v_vm_req) || (rq_src == 2'd2 && !w_vm_req))) $error("a read request was taken back");
`endif
    wire         rq_go = rq_v;
    assign vm_rd_req   = rq_go;
    assign vm_rd_urgent = rq_go && s_v && v_vm_urgent;
    // the front end's only request of the 32-bit view is a parameter record: 12 beats, a long read with address bit 3 set (dc_vmem)
    assign vm_rd_long   = rq_go && ((s_v && v_vm_long) || (s_f && (f_vm_v32 || f_vm_long)));      // (TC_BLK: a texture block, 64-bit view)
    assign vm_rd_addr  = s_v ? v_vm_addr : s_f ? f_vm_addr : w_vm_addr;
    assign vm_rd_burst = s_v ? 1'b1 : s_f ? f_vm_burst : w_vm_burst;
    assign vm_rd_v32   = !s_f || f_vm_v32;             // textures alone are read in the 64-bit view
    wire         g_v = rq_go && s_v, g_f = rq_go && s_f, g_w = rq_go && rq_src == 2'd2;
    assign f_vm_ready  = g_f && vm_rd_ready;
    assign w_vm_ready  = g_w && vm_rd_ready;
    logic        rdf, rdw;                                // rd_own == 1, rd_own == 2 as flags of their own (the beats' owner is one flag, not a compare)
    assign f_vm_valid  = rdf && vm_rd_valid;
    assign w_vm_valid  = rdw && vm_rd_valid;
    always_ff @(posedge clk) begin
        if (rst) begin rd_own <= '0; rq_v <= 1'b0; rdf <= 1'b0; rdw <= 1'b0; end
        else begin
            if (take) begin rq_v <= 1'b1; rq_src <= p_v ? 2'd3 : p_f ? 2'd1 : 2'd2; end
            if (rq_go && vm_rd_ready) begin rq_v <= 1'b0; rd_own <= rq_src; rdf <= rq_src == 2'd1; rdw <= rq_src == 2'd2; end
            else if (vm_rd_valid && vm_rd_last) begin rd_own <= '0; rdf <= 1'b0; rdw <= 1'b0; end
        end
    end
    tsp_front #(.YUV(YUV)) u_front (
        .clk, .rst, .inval(render_end), .in_valid(fe_v), .in_ready(fe_ready), .in_tag(lane_tag), .in_z(lane_z), .in_pix((L == 1) ? 10'(tw_a) : 10'({tw_a, lane})),
        .in_tx(sh_end[10:5]), .in_ty(sh_end[4:0]), .in_buf(cbuf), .in_bg(!lane_hit), .in_shd(tw_shd[lane] && r_shad[8]),
        .bg_col, .bg_bl, .stride(r_txctl), .pal_fmt(r_palctl),
        .fog_m, .fog_e, .fog_we(reg_we && reg_addr[10:7] == 4'b0001), .fog_wa(reg_addr[6:0]), .fog_wd(reg_wdata[15:0]),
        .pal_we(reg_we && pal_sel), .pal_re(reg_re && pal_sel), .pal_a(reg_addr[9:0]), .pal_wd(reg_wdata), .pal_q,
        .vm_req(f_vm_req), .vm_addr(f_vm_addr), .vm_burst(f_vm_burst), .vm_v32(f_vm_v32), .vm_long(f_vm_long), .vm_ready(f_vm_ready),
        .vm_valid(f_vm_valid), .vm_data(vm_rd_data), .vm_last(vm_rd_last),
        .out_valid(f_valid), .out_buf(f_buf), .out_pix(f_pix), .out_t(f_t), .out_fu(f_fu), .out_fv(f_fv),
        .out_base(f_base), .out_off(f_off), .out_fogf(f_fogf), .out_tex(f_tex), .out_inst(f_inst), .out_ita(f_ita),
        .out_ua(f_ua), .out_offs(f_offs), .out_fog(f_fog), .out_fogv(f_fogv), .out_sf(f_sf), .out_df(f_df), .out_shd(f_shd), .idle(fe_idle));
    assign tsp_zw = tsp_z;
    logic        wb_valid, wo_valid;
    logic [9:0]  wb_pix, wo_pix;
    logic [31:0] wo_data;
    // the sequencer starts a layer only on an empty TSP, so tsp_shade never has to hold its input back: built without
    // that check (it reports the case in simulation)
    tsp_shade #(.HOLD(1'b0)) u_tsp (
        .clk, .rst, .in_valid(f_valid), .in_ready(tsp_in_ready), .in_buf(f_buf), .in_pix(f_pix),
        .in_t00(f_t[0]), .in_t10(f_t[1]), .in_t01(f_t[2]), .in_t11(f_t[3]), .in_fu(f_fu), .in_fv(f_fv),
        .in_base(f_base), .in_off(f_off), .in_fogf(f_fogf), .in_tex(f_tex), .in_inst(f_inst),
        .in_ita(f_ita), .in_ua(f_ua), .in_offs(f_offs), .in_fog(f_fog), .in_fogv(f_fogv), .in_sf(f_sf), .in_df(f_df), .in_at(sh_v && sh_pt),
        .in_shd(f_shd), .shad_f({1'b0, r_shad[7:0]} + 9'(r_shad[7])),
        .fog_col(r_fog_col[23:0]), .fog_col_vert(r_fog_colv), .at_ref(r_pt_ref[7:0]),
        .wb_valid, .wb_buf(wbr_buf), .wb_pix, .wb_mode(r_fbw_ctrl[2:0] == 3'd4 ? 3'd5 : r_fbw_ctrl[2:0]),
        .wb_dither(r_fbw_ctrl[3]), .wb_athr(r_fbw_ctrl[23:16]), .wb_k(r_fbw_ctrl[15]), .wo_valid, .wo_pix, .wo_data,
        .ao_valid, .ao_pix, .ao_pass, .idle(tsp_idle));

    // =====================================================================================================
    // Write-back: a finished tile, a pixel a clock, packed into 64-bit beats (four 16-bit or two 32-bit pixels, or eight
    // 24-bit pixels in three beats: bytes B G R upwards), in a 16-beat queue (block RAM), then to video memory in bursts
    // of four beats. A pixel outside FB_X_CLIP / FB_Y_CLIP (both limits included) has its byte enables off. The top byte
    // of 0888 is FB_W_CTRL's K value. The tile goes to FB_W_SOF2 when SCALER_CTL has interlace and field select set.
    // =====================================================================================================
    logic [10:0] wbr_n;                         // pixels read
    logic [5:0]  wb_tx;
    logic [4:0]  wb_ty;
    logic        wb_frame;
    // (docs/audio-cuts.md cut 8, its write-back half: the 24-bit packed mode is written as 16-bit pixels, inside the tile's own bytes of the frame buffer)
    wire         wb32 = r_fbw_ctrl[2:0] >= 3'd5;
    logic [1:0]  accn;                          // pixels of the beat written
    logic [3:0]  bt_c;                          // beats of the row written
    wire        row_end = bt_c == (wb32 ? 4'd15 : 4'd7);
    logic [3:0]  bq_w, bq_r;
    logic [4:0]  bq_n, bq_cred, bq_avail;       // entries; beats promised to pixels being read; entries readable
    logic        bq_we1;
    logic [8:0]  bq_q [8];                      // the head's eight byte lanes, {byte enable, byte}
    logic [9:0]  bt_n;                          // beats of the tile written
    logic wsel_ta;                              // the write channel is the tile accelerator's
    // wb_req = (bq_avail != 0), kept as a register of its own (bq_avail's zero test was the first level of the worst GPU path of a fit: bq_avail -> the write
    // request -> dc_vram_arb's select -> the ready -> the TA's list-word queue). Its next value from the same terms as bq_avail's: with a pop (which needs wb_req) the
    // count after is non-zero if it was 2 or more or a beat becomes readable, without one if it is non-zero or one becomes readable.
    logic bq_nz;
    wire  wb_req = bq_nz;
`ifdef VERILATOR
    always_ff @(posedge clk) if (!rst && bq_nz != (bq_avail != 5'd0)) $error("gpu_top: bq_nz differs from bq_avail != 0");
`endif
    wire  pop = wb_req && !wsel_ta && vm_wr_ready;
    wire rd_ok = wbr_v && !wbr_n[10] && (bq_n + bq_cred) < 5'd12;
    wire new_beat = rd_ok && (wb32 ? !wbr_n[0] : wbr_n[1:0] == 2'd0);
    // the pixel coming back from the TSP: its word, and whether it is inside the clip rectangle (a pixel outside has its byte enables off)
    wire [31:0] wdat = r_fbw_ctrl[2:0] == 3'd5 ? {r_fbw_ctrl[15:8], wo_data[23:0]} : wo_data;
    wire [10:0] wo_x = {wb_tx, wo_pix[4:0]};
    wire [9:0]  wo_y = {wb_ty, wo_pix[9:5]};
    wire        wc   = wo_x >= r_xclip_min && wo_x <= r_xclip_max && wo_y >= r_yclip_min && wo_y <= r_yclip_max;
    assign wb_valid = rd_ok;
    assign wb_pix   = wbr_n[9:0];
    // The queue's RAM is written straight from the pixels: a lane of 9 bits (byte enable and byte) is written with its pixel's bytes, 2 lanes a 16-bit pixel, 4 a 32-bit one;
    // the beat is complete (its slot taken) with its last pixel
    logic [7:0]  bq_lane;
    logic [71:0] bq_wd, bq_rd;
    always_comb begin
        bq_lane = 8'd0;
        if (wo_valid) begin
            if (wb32) bq_lane = accn[0] ? 8'hF0 : 8'h0F;
            else bq_lane = 8'(2'b11 << {accn, 1'b0});
        end
        for (int i = 0; i < 8; i++) begin
            logic [7:0] bsel;
            bsel = wb32 ? (i < 4 ? wdat[8*i +: 8] : wdat[8*(i-4) +: 8]) : wdat[8*(i%2) +: 8];
            bq_wd[9*i +: 9] = {wc, bsel};
        end
    end
    wire bq_we = wo_valid && (wb32 ? accn[0] : accn == 2'd3);
    gpu_sdpram_be #(.N(8), .B(9), .D(16)) u_bq (.clk, .we(bq_lane), .wa(bq_w), .wd(bq_wd), .ra(pop ? bq_r + 1'b1 : bq_r), .q(bq_rd));
    always_comb for (int i = 0; i < 8; i++) bq_q[i] = bq_rd[9*i +: 9];
    wire [63:0] bq_dat = {bq_q[7][7:0], bq_q[6][7:0], bq_q[5][7:0], bq_q[4][7:0], bq_q[3][7:0], bq_q[2][7:0], bq_q[1][7:0], bq_q[0][7:0]};
    wire [7:0]  bq_be  = {bq_q[7][8], bq_q[6][8], bq_q[5][8], bq_q[4][8], bq_q[3][8], bq_q[2][8], bq_q[1][8], bq_q[0][8]};

    always_ff @(posedge clk) begin
        irq_render_done <= 1'b0; bq_we1 <= bq_we;
        if (rst) begin
            wbr_v <= 1'b0; wb_busy[0] <= 1'b0; wb_busy[1] <= 1'b0; accn <= '0; bq_w <= '0; bq_r <= '0; bq_n <= '0;
            bq_cred <= '0; bq_avail <= '0; bq_nz <= 1'b0; bt_n <= '0;
        end else begin
            if (wb_start) begin
                wbr_v <= 1'b1; wbr_n <= '0; wb_busy[wb_sel] <= 1'b1; wbr_buf <= wb_sel;
                wb_tx <= wb_end[10:5]; wb_ty <= wb_end[4:0]; wb_frame <= wb_end[12]; bt_n <= '0; bt_c <= '0; accn <= '0;
            end
            if (rd_ok) wbr_n <= wbr_n + 1'b1;
            if (wo_valid) accn <= wb32 ? {1'b0, ~accn[0]} : accn + 1'b1;
            bq_cred <= bq_cred + (new_beat ? 5'd1 : 5'd0) - (bq_we ? 5'd1 : 5'd0);
            if (bq_we) bq_w <= bq_w + 1'b1;
            bq_n <= bq_n + (bq_we ? 5'd1 : 5'd0) - (pop ? 5'd1 : 5'd0);
            // a beat is readable from the queue's RAM the second clock after it was written
            bq_avail <= bq_avail + (bq_we1 ? 5'd1 : 5'd0) - (pop ? 5'd1 : 5'd0);
            bq_nz <= pop ? (bq_avail[4:1] != 4'd0 || bq_we1) : (bq_nz || bq_we1);
            if (pop) begin
                bq_r <= bq_r + 1'b1; bt_n <= bt_n + 1'b1; bt_c <= row_end ? 4'd0 : bt_c + 1'b1;
                if (bt_n == (wb32 ? 10'd511 : 10'd255)) begin
                    wbr_v <= 1'b0; wb_busy[wbr_buf] <= 1'b0;
                    if (wb_frame) irq_render_done <= 1'b1;
                end
            end
        end
    end
    // the address of the beat at the head: the tile's first row computed when the write-back starts (the first beat
    // comes out many clocks later), then stepped: 8 bytes a beat, the line stride at the end of a row
    wire [22:0] stride  = 23'({r_fbw_mod[8:0], 3'b0});
    logic [22:0] ty_off, x_off, row_a, wa;
    wire  [22:0] sof_w = r_wfield2 ? r_fbw_sof2[22:0] : r_fbw_sof[22:0];
    wire         sof_tex = r_wfield2 ? r_fbw_sof2[24] : r_fbw_sof[24];      // a render to a texture: the 64-bit view
    logic        wb_s1, wb_s2, wb_s3;
    logic [22:0] txy_off;                       // the row's and the column's offsets added a clock before the start's (a path of three terms, seed 63)
    always_ff @(posedge clk) begin
        wb_s1 <= wb_start; wb_s2 <= wb_s1; wb_s3 <= wb_s2;
        if (wb_s1) begin
            ty_off <= 23'({wb_ty, 5'd0}) * stride;
            x_off  <= wb32 ? 23'({wb_tx, 7'b0}) : 23'({wb_tx, 6'b0});
        end
        if (wb_s2) txy_off <= ty_off + x_off;
        if (wb_s3) begin
            row_a <= sof_w + txy_off;
            wa    <= sof_w + txy_off;
        end else if (pop) begin
            if (row_end) begin row_a <= row_a + stride; wa <= row_a + stride; end
            else wa <= wa + 23'd8;
        end
    end
    // =====================================================================================================
    // The tile accelerator (gpu_ta). It shares the write channel with the write-back: the owner changes between bursts.
    // The YUV converter (gpu_yuv) writes on the tile accelerator's side, single beats, while that one is idle.
    // =====================================================================================================
    logic        tw_req, tw_burst, tw_last, tw_long, ta_busy;
    // The polygon area's input FIFO: the CPU's beats wait here while the TA writes a parameter out (about 100 clocks a 32-byte
    // parameter on the Pocket's video memory), instead of holding the CPU's whole write queue. An output register in front of the TA
    // (the RAM answers a clock after its address); a beat every second clock at most, the TA takes them slower.
    logic        tf_v;
    logic [63:0] tf_d;
    generate if (TAF > 0) begin : g_taf
        localparam int FA = $clog2(TAF);
        logic [FA-1:0] fw, fr;
        logic [FA:0]   fn;                          // beats in the RAM
        logic          fpend;                       // a read of the RAM under way (its word is in fq at the next clock)
        logic [63:0]   fq;
        wire  push = ta_valid && ta_area == 2'd0 && tf_ready;
        wire  take = tf_v && tap_ready;
        wire  rd   = fn != '0 && !fpend && (!tf_v || take);
        assign tf_ready = fn < (FA+1)'(TAF);
        gpu_sdpram #(.W(64), .D(TAF)) u_taf (.clk, .we(push), .wa(fw), .wd(ta_data), .ra(fr), .q(fq));
        always_ff @(posedge clk) begin
            if (push) fw <= fw + 1'b1;
            if (rd) fr <= fr + 1'b1;
            fn <= fn + (push ? 1'b1 : 1'b0) - (rd ? 1'b1 : 1'b0);
            fpend <= rd;
            if (take) tf_v <= 1'b0;
            if (fpend) begin tf_v <= 1'b1; tf_d <= fq; end
            if (rst) begin fw <= '0; fr <= '0; fn <= '0; fpend <= 1'b0; tf_v <= 1'b0; end
        end
        assign ta_empty = fn == '0 && !fpend && !tf_v;
    end else begin : g_notaf
        assign tf_v = ta_valid && ta_area == 2'd0; assign tf_d = ta_data; assign tf_ready = tap_ready; assign ta_empty = 1'b1;
    end endgenerate
    logic [23:3] tw_addr;
    logic [63:0] tw_data;
    logic [7:0]  tw_be;
    logic [7:0] ta_dbg;
    assign dbg_g = {rd_own, f_vm_req, w_vm_req, v_vm_req, v_vm_urgent, wsel_ta, wb_req, t_req, y_req, vm_wr_ready, 5'd0};
`ifdef WI_TAFAST
    // what-if (docs/fps15.md): the tile accelerator on a clock the testbench ticks until it is idle between two system clocks (the first tick with the system's edge): its sequencer takes no time;
    // its video-memory writes are free as in WI_TAFREE (the records are not what the render needs: a timing bound of the CPU + DMA + TA span only)
    logic tclk, tt0;
    logic [4:0] irq_ta, irq_th;
    always_ff @(posedge tclk) if (tt0) irq_th <= 5'd0; else irq_th <= irq_th | irq_ta;
    assign irq_list_end = irq_ta | irq_th;
`endif
`ifdef WI_TAFAST
    gpu_ta #(.MODVOL(MODVOL)) u_ta (.clk(tclk), .rst, .r_ol_base(r_ta_ol_base[22:2]), .r_ol_limit(r_ta_ol_limit[22:2]), .r_isp_base(r_ta_isp_base),
        .r_isp_limit({1'b0, r_ta_isp_limit[22:7]}), .r_next_opb_init(r_ta_opb_init[22:2]), .r_clip_x(r_ta_clip_x),
        .r_clip_y(r_ta_clip_y), .r_alloc(r_ta_alloc), .r_alloc_down(r_ta_down), .list_init(ta_list_init & tt0),
        .list_cont(ta_list_cont & tt0), .next_opb(ta_next_opb), .itp(ta_itp), .dbg(ta_dbg), .rs_x, .rs_y,
        .ta_valid(tf_v & tt0), .ta_ready(tap_ready), .ta_data(tf_d),
        .vm_req(tw_req), .vm_addr(tw_addr), .vm_data(tw_data), .vm_be(tw_be), .vm_burst(tw_burst), .vm_last(tw_last), .vm_long(tw_long),
        .vm_ready(1'b1),
        .irq_list_end(irq_ta), .busy(ta_busy));
`else
    gpu_ta #(.MODVOL(MODVOL)) u_ta (.clk, .rst, .r_ol_base(r_ta_ol_base[22:2]), .r_ol_limit(r_ta_ol_limit[22:2]), .r_isp_base(r_ta_isp_base),
        .r_isp_limit({1'b0, r_ta_isp_limit[22:7]}), .r_next_opb_init(r_ta_opb_init[22:2]), .r_clip_x(r_ta_clip_x),
        .r_clip_y(r_ta_clip_y), .r_alloc(r_ta_alloc), .r_alloc_down(r_ta_down), .list_init(ta_list_init),
        .list_cont(ta_list_cont), .next_opb(ta_next_opb), .itp(ta_itp), .dbg(ta_dbg), .rs_x, .rs_y,
        .ta_valid(tf_v), .ta_ready(tap_ready), .ta_data(tf_d),
        .vm_req(tw_req), .vm_addr(tw_addr), .vm_data(tw_data), .vm_be(tw_be), .vm_burst(tw_burst), .vm_last(tw_last), .vm_long(tw_long),
        `ifdef WI_TAFREE
        .vm_ready(1'b1),
`else
        .vm_ready(wsel_ta && !y_req && vm_wr_ready),
`endif
        .irq_list_end, .busy(ta_busy));
`endif
    logic        y_req;
    logic [22:3] y_addr;
    logic [63:0] y_data;
    // YUV = 2 (no YUV in the texel decoders): the converter's output could not be shown, so it only counts and raises its interrupt (gpu_yuv_stub)
    generate if (YUV == 2) begin : g_yuv
        gpu_yuv_stub u_yuv (.clk, .rst, .restart(yuv_restart), .r_base(r_yuv_base), .r_usz(r_yuv_usz), .r_vsz(r_yuv_vsz),
            .r_tex(r_yuv_tex), .in_valid(ta_valid && ta_area == 2'd1), .in_ready(y_ready), .in_data(ta_data), .hold(ta_busy),
            .vm_req(y_req), .vm_addr(y_addr), .vm_data(y_data), .vm_ready(wsel_ta && vm_wr_ready), .count(yuv_count),
            .irq_done(irq_yuv));
    end else begin : g_yuv
        gpu_yuv u_yuv (.clk, .rst, .restart(yuv_restart), .r_base(r_yuv_base), .r_usz(r_yuv_usz), .r_vsz(r_yuv_vsz),
            .r_tex(r_yuv_tex), .in_valid(ta_valid && ta_area == 2'd1), .in_ready(y_ready), .in_data(ta_data), .hold(ta_busy),
            .vm_req(y_req), .vm_addr(y_addr), .vm_data(y_data), .vm_ready(wsel_ta && vm_wr_ready), .count(yuv_count),
            .irq_done(irq_yuv));
    end endgenerate
    wire t_req = tw_req || y_req;
    wire wb_mid = bt_n[1:0] != 2'd0;            // the write-back is inside a burst
    wire wr_end = vm_wr_req && vm_wr_ready && vm_wr_last;
    always_ff @(posedge clk) begin
        if (!wsel_ta) begin if (t_req && (wr_end || (!wb_req && !wb_mid))) wsel_ta <= 1'b1; end
        else if (wb_req && (wr_end || !t_req)) wsel_ta <= 1'b0;
        if (rst) wsel_ta <= 1'b0;
    end
    assign vm_wr_req   = wsel_ta ? t_req : wb_req;
    assign vm_wr_addr  = !wsel_ta ? wa[22:3] : y_req ? y_addr : tw_addr;
    assign vm_wr_data  = !wsel_ta ? bq_dat : y_req ? y_data : tw_data;
    assign vm_wr_be    = !wsel_ta ? bq_be : y_req ? 8'hFF : tw_be;
    assign vm_wr_burst = wsel_ta ? tw_burst : 1'b1;             // the converter writes while the TA is idle:
    assign vm_wr_last  = wsel_ta ? tw_last : bt_n[1:0] == 2'd3; // no burst, every beat a last one
    assign vm_wr_v32   = wsel_ta ? !y_req : !sof_tex;       // the converter's texture is in the 64-bit view
    assign vm_wr_long  = wsel_ta && !y_req && tw_long;

    // =====================================================================================================
    // Sync generator and frame-buffer read-out (docs/gpu.md 5g)
    // =====================================================================================================
    logic vid_underflow /* verilator public_flat_rd */;     // a pixel of the picture was not there in time (sticky; simulation checks it)
    gpu_video #(.LONG(VLONG), .XSH(VXSH), .FD(VFD), .URG(VURG)) u_video (.clk, .rst, .reg_we(rw_we), .reg_addr(rw_a), .reg_wdata(rw_d), .xs_on,
        .rs_x, .rs_y, .status(sync_status),   // (the register writes a clock later, as gpu_top's own)
        .vm_req(v_vm_req), .vm_addr(v_vm_addr), .vm_urgent(v_vm_urgent), .vm_long(v_vm_long), .vm_ready(g_v && vm_rd_ready),
        .vm_valid(rd_own == 2'd3 && vm_rd_valid), .vm_data(vm_rd_data), .vm_last(vm_rd_last),
        .irq_vin(irq_vblank_in), .irq_vout(irq_vblank_out), .irq_hbl(irq_hblank),
        .vid_ce, .vid_hs, .vid_vs, .vid_de, .vid_field, .vid_il, .vid_rgb, .underflow(vid_underflow), .uf_pulse(vid_uf), .dbg_uf(vid_ufs));
endmodule
