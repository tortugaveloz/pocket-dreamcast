// dc_top: the SH-4 (sh4_top), the PowerVR2 as far as it is built (gpu_top) and the sound block (aica_top) on one 100 MHz
// clock, with the glue between them (docs/soc.md). Everything the glue does not decode is left to the external ports.
//
// Physical map of the SH-4's bus (29 bits; docs/soc.md 2 for the sources):
//   area 0  0x005F8000-0x005F9FFF  PVR registers and palette        -> gpu_top's register port
//           0x005F6880-0x005F688F  SB_TFREM, LMMODE0, LMMODE1, FFST  -> dc_sb
//           0x005F6900-0x005F693F  SB_ISTNRM/EXT/ERR, IML2/4/6       -> dc_sb (drives the IRL inputs at levels 6, 4, 2)
//           0x00700000-0x00707FFF  AICA registers, 0x00710000-0x0071000B real-time clock  -> aica_top's main-CPU port
//           0x00800000-0x009FFFFF  sound RAM, 2 MiB (mirrored through 0x00FFFFFF)         -> the same (-> snd_*)
//           the rest (boot ROM, flash, the other Holly blocks, G1, G2 ...)                -> ext_*
//   area 1  0x04000000-0x047FFFFF  video memory, 64-bit view   (0x06000000 mirror)       -> dc_vram_arb -> vram_*
//           0x05000000-0x057FFFFF  video memory, 32-bit view   (0x07000000 mirror)       -> the same (vram_*_v32)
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
    parameter bit TA_INTERIM = 1'b0,
    parameter int ISP_L      = 2,                // the ISP's pixels a clock (docs/gpu.md 4.4)
    parameter bit ISP_AUTOSORT = 1'b1,           // the translucent layers (0: for an area measurement only)
    parameter bit ISP_MODVOL = 1'b1,             // modifier volumes (0: no shadows)
    parameter int GPU_YUV    = 3,                // the texel decoders' YUV conversion (2: none: YUV422 textures show wrong colours)
    parameter bit AICA_FX    = 1'b0,             // the sound block's effects DSP and its output mixer (docs/audio-cuts.md): off in the Pocket's area budget
    parameter bit VID_LONG   = 1'b0,             // the read-out asks for 32-beat reads of the video memory (dc_vmem's long read)
    parameter int VID_FD     = 256,              // the video read-out FIFO's depth in beats (gpu_fbread)
    parameter int VID_URG    = 64,               // ... and the fill below which its reads are urgent
    parameter int VID_XSH    = 0                 // extra lines of vertical blanking: SPG_LOAD.vcount >> VID_XSH (0: none; gpu_spg)
) (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        man_rst_n,
    // ---- main RAM (area 3), 16 MiB
    output logic        ram_rd_req,
    output logic [23:3] ram_rd_addr,
    output logic        ram_rd_burst,
    output logic        ram_rd_kind,            // the read is the data cache's (1) or the instruction cache's (0): dc_sdram's stream buffers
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
    // ---- video memory, 8 MiB (CPU and GPU through the arbiter). A request's address is in the 64-bit view, or with
    //      v32 in the 32-bit view: byte A of the 32-bit view is byte {A[21:2], A[22], A[1:0]} of the 64-bit view (two
    //      4 MiB banks interleaved by 32-bit word), and a beat is 8 bytes that follow each other in its own view
    output logic        vram_rd_req,
    output logic [22:3] vram_rd_addr,
    output logic        vram_rd_burst,
    output logic        vram_rd_v32,
    output logic        vram_rd_long,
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
    output logic        vram_wr_v32,
    output logic        vram_wr_long,
    input  logic        vram_wr_ready,
    // ---- everything else: boot ROM, flash, the rest of area 0, areas 2, 5, 6, 7 (full physical address)
    output logic        ext_rd_req,
    output logic [28:3] ext_rd_addr,
    output logic        ext_rd_a2,              // bit 2 of a single read's address (the half wanted: reading the other is not harmless for registers)
    output logic        ext_rd_rom, ext_rd_flash, // the address is in the boot ROM image / the flash image (0x00000000-0x001FFFFF, 0x00200000-0x0021FFFF), decided as it is registered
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
    output logic        ext_rd_mp, ext_rd_oc, ext_rd_hr,               // the read's address class (Maple, on-chip peripherals, Holly's registers), decided when the read is taken
    output logic        ext_wr_mp, ext_wr_oc, ext_wr_hr, ext_wr_fl,   // the head's address class (Maple, on-chip peripherals, Holly's registers, flash), decided when it enters the queue
    output logic        ext_wr_last,
    input  logic        ext_wr_ready,
    // ---- interrupts of the blocks not built: ISTNRM events (pulses; OR-ed with the GPU's), ISTEXT lines, ISTERR events
    input  logic [21:0] sb_nrm_in,
    input  logic [3:0]  sb_ext_in,
    input  logic [31:0] sb_err_in,
    input  logic        nmi_in,
    // ---- an interrupt of the CPU's on-chip peripherals (TMU ...): it competes with Holly's by level
    input  logic        x_irq_req,
    input  logic [3:0]  x_irq_lvl,
    input  logic [11:0] x_irq_code,
    // ---- DMA engines (dc_sys): a second source of writes into the write queue (32-byte bursts, the CPU first), and a
    //      second master of the sound block's main-CPU port (32-bit words)
    input  logic        dma_wr_req,
    input  logic [28:3] dma_wr_addr,
    input  logic [63:0] dma_wr_data,
    input  logic [7:0]  dma_wr_be,
    input  logic        dma_wr_burst,
    input  logic        dma_wr_last,
    output logic        dma_wr_ready,
    input  logic        g2_s_req,
    input  logic [1:0]  g2_s_sel,
    input  logic [20:2] g2_s_addr,
    input  logic [31:0] g2_s_wdata,
    output logic        g2_s_ack,
    // ---- sound RAM, 2 MiB in 16-bit words (aica_top's port: the DSP, the channels and the two CPUs through its
    //      arbiter): req with the rest held until ack, a read's word in ack's clock
    output logic        snd_req,
    output logic        snd_we,
    output logic [1:0]  snd_be,
    output logic [19:0] snd_addr,
    output logic [15:0] snd_wdata,
    input  logic        snd_ack,
    input  logic [15:0] snd_rdata,
    // ---- the CD's sample, the real-time clock set from outside, the sound output (a pulse a sample, 44.1 kHz)
    input  logic [15:0] cd_l,
    input  logic [15:0] cd_r,
    input  logic        rtc_set,
    input  logic [31:0] rtc_val,
    output logic        aud_valid,
    output logic [15:0] aud_l,
    output logic [15:0] aud_r,
    output logic [7:0]  dbg_au,                // the sound block's flags (aica_top dbg_f; 0 with the stub)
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
    output logic [35:0] dbg_st,
    output logic [127:0] dbg_s,                  // observation: the picture's reads: {window stats, state when a read waited longest}
    output logic [15:0] dbg_q,                  // the glue's state: {read state, its target, write queue, head type, the RAM read channel, the CPU's read channel}
    output logic [21:0] dbg_istnrm,
    output logic [73:0] dbg_ic,
    output logic [63:0] dbg_cn,
    output logic [95:0] dbg_rt,
    output logic [191:0] dbg_pv,                // observation (macro EV_PVR): the last value written to FB_R_CTRL, FB_R_SIZE, FB_R_SOF1, SPG_CONTROL, VO_CONTROL, SPG_LOAD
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
    logic [28:0] rd_addr, rd_addr_d, rd_addr_i;
    logic        rd_burst_d, rd_burst_i, rd_pick_d;
    logic [63:0] rd_data;
    logic        wr_req, wr_burst, wr_last, wr_ready;
    logic [28:0] wr_addr;
    logic [63:0] wr_data;
    logic [7:0]  wr_be;
    logic        trc_v;
    logic [31:0] trc_pc;
    always_ff @(posedge clk) nmi_q <= nmi_in;
`ifdef CPU_VQM
    // (the CPU as a mapped netlist synthesized on its own with the balanced technique (tools/cpu_vqm.sh: FPU 1, FIPR_SER 1, OBS 0): the rest of the
    //  design may then use the area technique, which the Lite edition applies only to a whole design)
    sh4_cpu u_cpu (
        .clk(clk), .rst_n(rsync[1]), .man_rst_n(mrst_q), .oc_inv(sb_nrm_in[14]),
        .irq_req(irq_req), .irq_lvl(irq_lvl), .irq_code(irq_code), .nmi_req(nmi_q), .irq_ack(irq_ack), .irq_ack_nmi(irq_ack_nmi), .sleeping(sleeping),
        .rd_req(rd_req), .rd_addr(rd_addr), .rd_addr_d(rd_addr_d), .rd_addr_i(rd_addr_i), .rd_burst_d(rd_burst_d), .rd_burst_i(rd_burst_i), .rd_pick_d(rd_pick_d),
        .rd_burst(rd_burst), .rd_ready(rd_ready), .rd_valid(rd_valid), .rd_data(rd_data), .rd_last(rd_last),
`ifdef CPU_PCOUT
        .wr_req(wr_req), .wr_addr(wr_addr), .wr_data(wr_data), .wr_be(wr_be), .wr_burst(wr_burst), .wr_last(wr_last), .wr_ready(wr_ready),
        .ret_n(ret_n), .dbg_pc(dbg_pc));
    assign dbg_st = '0; assign trc_v = 1'b0; assign trc_pc = '0;      // (CPU_PCOUT: a netlist made by tools/cpu_vqm.sh with CPU_PCOUT=1 gives the retiring pc)
`else
        .wr_req(wr_req), .wr_addr(wr_addr), .wr_data(wr_data), .wr_be(wr_be), .wr_burst(wr_burst), .wr_last(wr_last), .wr_ready(wr_ready));
    assign ret_n = '0; assign dbg_pc = '0; assign dbg_st = '0; assign trc_v = 1'b0; assign trc_pc = '0;
`endif
`else
    sh4_top #(.FPU(FPU), .FIPR_SER(FIPR_SER), .OBS(OBS)) u_cpu (
        .clk, .rst_n(rsync[1]), .man_rst_n(mrst_q), .big_endian(1'b0), .oc_inv(sb_nrm_in[14]),
        .irq_req, .irq_lvl, .irq_code, .nmi_req(nmi_q), .nmi_bl_en(1'b0), .irq_ack, .irq_ack_nmi, .sleeping,
        .rd_req, .rd_addr, .rd_addr_d, .rd_addr_i, .rd_burst_d, .rd_burst_i, .rd_pick_d, .rd_burst, .rd_ready, .rd_valid, .rd_data, .rd_last,
        .wr_req, .wr_addr, .wr_data, .wr_be, .wr_burst, .wr_last, .wr_ready,
        .ret_n, .dbg_pc, .dbg_st, .trc_v, .trc_pc);
`endif

    // ============================================================================================ GPU
    logic        reg_we, reg_re;
    logic [10:0] reg_addr;
    logic [31:0] reg_wdata, reg_rdata;
    logic        ta_valid, ta_ready, ta_last;
    logic [1:0]  ta_area;
    logic [63:0] ta_data;
    logic [15:0] gpu_dbg;
    logic        vid_uf;
    logic [31:0] vid_ufs;
    logic        g_rd_req, g_rd_burst, g_rd_v32, g_rd_ready, g_rd_valid, g_rd_urgent, g_rd_long;
    logic [22:3] g_rd_addr;
    logic        g_wr_req, g_wr_burst, g_wr_last, g_wr_v32, g_wr_long, g_wr_ready;
    logic [22:3] g_wr_addr;
    logic [63:0] g_wr_data, rsp_data;
    logic [7:0]  g_wr_be;
    logic        rsp_last;
    logic        rend_busy;
    logic        irq_render_done, irq_vblank_in, irq_vblank_out, irq_hblank, irq_yuv;
    logic [4:0]  irq_list_end;
    gpu_top #(.INTERIM(TA_INTERIM), .L(ISP_L), .AUTOSORT(ISP_AUTOSORT), .MODVOL(ISP_MODVOL), .YUV(GPU_YUV), .VLONG(VID_LONG), .VXSH(VID_XSH), .VFD(VID_FD), .VURG(VID_URG)
`ifdef GPU_TAF
             , .TAF(64)                                     // the TA's input FIFO (gpu_top TAF)
`endif
`ifdef SPG_L0W
             , .L0W(`SPG_L0W)                               // line 0 seen by the next SPG_STATUS read within SPG_L0W lines (gpu_top L0W; with VBL_NOX)
`endif
`ifdef SPG_ADAPT
             , .AXSH(1'b1)                                  // the extra V-blank lines only after a frame that polls SPG_STATUS (gpu_top AXSH)
`endif
`ifdef SPG_L0M
             , .L0M(1'b1)                                   // every SPG_STATUS read in lines 0 .. SPG_L0W-1 gives line 0
`endif
             ) u_gpu (
        .clk, .rst, .dbg_g(gpu_dbg), .vid_uf, .vid_ufs,
        .reg_we, .reg_re, .reg_addr, .reg_wdata, .reg_rdata,
        .ta_valid, .ta_ready, .ta_area, .ta_data, .ta_last, .ta_empty,
        .vm_rd_req(g_rd_req), .vm_rd_addr(g_rd_addr), .vm_rd_burst(g_rd_burst), .vm_rd_urgent(g_rd_urgent), .vm_rd_long(g_rd_long), .vm_rd_v32(g_rd_v32), .vm_rd_ready(g_rd_ready),
        .vm_rd_valid(g_rd_valid), .vm_rd_data(rsp_data), .vm_rd_last(rsp_last),
        .vm_wr_req(g_wr_req), .vm_wr_addr(g_wr_addr), .vm_wr_data(g_wr_data), .vm_wr_be(g_wr_be),
        .vm_wr_burst(g_wr_burst), .vm_wr_last(g_wr_last), .vm_wr_v32(g_wr_v32), .vm_wr_long(g_wr_long), .vm_wr_ready(g_wr_ready),
        .irq_render_done, .rend_busy, .irq_list_end, .irq_yuv, .irq_vblank_in, .irq_vblank_out, .irq_hblank,
        .vid_ce, .vid_hs, .vid_vs, .vid_de, .vid_rgb, .vid_field, .vid_il);

    // ============================================================================================ address decode
    typedef enum logic [2:0] { T_NUL, T_RAM, T_VRAM, T_EXT, T_PVR, T_SB, T_TA, T_AICA } tgt_t;
    function automatic tgt_t dec(input logic [28:3] a, input logic wr, input logic burst);
        case (a[28:26])
            3'd0: dec = (a[25:13] == 13'h02FC) ? T_PVR :                                   // 0x005F8000-0x005F9FFF
                        (a[25:6] == 20'h17DA4 || a[25:4] == 22'h05F688) ? T_SB :          // 0x005F6900-3F, 0x005F6880-8F
                        (a[25:17] == 9'h038 || a[25:23] == 3'd1) ? T_AICA : T_EXT;        // 0x0070-0x0071xxxx, 0x0080-0x00FFxxxx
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
        logic [7:0]  t1;                                // t as one hot: the head's dispatch tests are one flag each
        logic        pmp, poc, phr, pfl;                // the address class for dc_sys (not the decode of a register in front of its handshake)
    } wq_t;
    wq_t        h, wq_s, w_in;
    logic [1:0] wq_n;
    logic       pop;
    logic [1:0] lmmode;
    assign wr_ready = wq_n != 2'd2;
    logic h_v;                                                 // = wq_n != 0, a register of its own (the head's strobes and enables all start from it)
    wire  push = (wr_req || dma_wr_req) && wr_ready;
    assign dma_wr_ready = wr_ready && !wr_req;
    function automatic logic [3:0] pcls(input logic [28:3] a);          // {Maple, on-chip, Holly's registers, flash}
        logic mp;
        mp = a[28:8] == 21'h5F6C;
        return {mp, a[28:23] == 6'h3F, a[28:16] == 13'h005F && a[15:11] >= 5'b01101 && !mp, a[28:17] == 12'h010};
    endfunction
    always_comb begin
        if (wr_req || !dma_wr_req) begin
            {w_in.pmp, w_in.poc, w_in.phr, w_in.pfl} = pcls(wr_addr[28:3]);
            w_in.t = dec(wr_addr[28:3], 1'b1, wr_burst); w_in.t1 = 8'd1 << dec(wr_addr[28:3], 1'b1, wr_burst);
            w_in.a = wr_addr[28:3]; w_in.d = wr_data; w_in.be = wr_be; w_in.burst = wr_burst; w_in.last = wr_last;
        end else begin
            {w_in.pmp, w_in.poc, w_in.phr, w_in.pfl} = pcls(dma_wr_addr);
            w_in.t = dec(dma_wr_addr, 1'b1, dma_wr_burst); w_in.t1 = 8'd1 << dec(dma_wr_addr, 1'b1, dma_wr_burst);
            w_in.a = dma_wr_addr; w_in.d = dma_wr_data; w_in.be = dma_wr_be; w_in.burst = dma_wr_burst; w_in.last = dma_wr_last;
        end
    end
`ifdef VERILATOR
    always_ff @(posedge clk) if (!rst && h_v != (wq_n != 2'd0)) $error("h_v disagrees with wq_n");
`endif
    always_ff @(posedge clk) begin
        if (wq_n != 2'd2) wq_s <= w_in;                       // (used only when a beat was accepted behind a full head)
        if (pop || wq_n == 2'd0) h <= wq_n[1] ? wq_s : w_in;  // (an empty head follows the input; h_v says when it counts)
        if (rst) begin wq_n <= '0; h_v <= 1'b0; end
        else begin
            wq_n <= wq_n + (push ? 2'd1 : 2'd0) - (pop ? 2'd1 : 2'd0);
            h_v  <= (wq_n + (push ? 2'd1 : 2'd0) - (pop ? 2'd1 : 2'd0)) != 2'd0;
        end
    end

    // ============================================================================================ read state
    typedef enum logic [2:0] { R_IDLE, R_REQ, R_WAIT, R_PVR0, R_PVR1, R_PVR2, R_RET } rst_t;
    rst_t        rs;
    // rs_t as one hot as well (a register of its own, loaded with it): the selects of the return register are then one flag each
    logic        rq_ram, rq_ext, rq_vram;               // rs == R_REQ && rt_ram / rt_ext / rt_vram as registers of their own (the memories' requests)
    logic        rq_aica;                               // ... and rs_t == T_AICA (the sound block's bus: rs / rs_t -> its arbitration was a path)
    logic [6:0]  rt1;                                   // {NUL/TA/other, AICA, SB, PVR, VRAM, EXT, RAM}
    wire         rt_ram = rt1[0], rt_ext = rt1[1], rt_vram = rt1[2], rt_pvr = rt1[3], rt_sb = rt1[4], rt_aica = rt1[5], rt_oth = rt1[6];
    tgt_t        rs_t;
    logic [28:3] rs_a;
    logic        rs_burst, rs_v32, rs_a2, rs_kd;
    logic [1:0]  rs_cnt;
    logic        out_v, out_last;
    logic [63:0] out_d;
    assign rd_ready = rs == R_IDLE && wq_n == 2'd0 && !wr_req;
    assign rd_valid = out_v; assign rd_data = out_d; assign rd_last = out_last;

    // the view of a video-memory access: the 32-bit area, or the texture path with its SB_LMMODE bit set
    wire h_tex = h.a[28:26] == 3'd4;
    wire h_v32 = h_tex ? lmmode[h.a[25]] : h.a[24];

    // ---- CPU side of the video-memory arbiter
    logic        c_rd_req, c_rd_burst, c_rd_ready, c_rd_valid;
    logic [22:3] c_rd_addr;
    logic        c_wr_req, c_wr_ready;
    assign c_wr_req   = h_v && h.t1[T_VRAM];
    wire  c_wr_go     = c_wr_req && c_wr_ready;

    // ---- write dispatch from the head of the queue (not to a target whose read request is still waiting)
    wire rd_wait_ram = rq_ram;
    wire rd_wait_ext = rq_ext;
    logic rd_uses_reg;                                   // rs == R_PVR0 || rs == R_PVR1, a register (a clock after the state R_REQ of a register read): it selects the register address (decoded by the GPU)
    assign ram_wr_req   = h_v && h.t1[T_RAM] && !rd_wait_ram;
    assign ram_wr_addr  = h.a[23:3]; assign ram_wr_data = h.d; assign ram_wr_be = h.be;
    assign ram_wr_burst = h.burst;   assign ram_wr_last = h.last;
    assign ext_wr_req   = h_v && h.t1[T_EXT] && !rd_wait_ext;
    assign ext_wr_addr  = h.a;       assign ext_wr_data = h.d; assign ext_wr_be = h.be;
    assign ext_wr_burst = h.burst;   assign ext_wr_last = h.last;
    assign ext_wr_mp = h.pmp; assign ext_wr_oc = h.poc; assign ext_wr_hr = h.phr; assign ext_wr_fl = h.pfl;
    assign ta_valid     = h_v && h.t1[T_TA];
    // The interim ISP commands are up to 6 beats and a store-queue burst is 4: an interim packet is 64 bytes (SQ0 then
    // SQ1) and ends with the burst whose address has bit 5 set. The YUV area ends a packet with every burst.
    assign ta_data      = h.d;
    assign ta_area      = h.a[23] ? 2'd1 : (TA_INTERIM ? 2'd3 : 2'd0);
    assign ta_last      = h.last && (h.a[23] || !TA_INTERIM || h.a[5]);
    // 32-bit registers: the word is in the half the byte enables select; narrower writes write the whole register
    wire   h_hi   = |h.be[7:4];
    wire   [31:0] h_word = h_hi ? h.d[63:32] : h.d[31:0];
    logic  ta_empty;                                     // the GPU's TA input FIFO is empty: a register write (TA_LIST_INIT, TA_LIST_CONT, ...) waits for the beats before it
    assign reg_we    = h_v && h.t1[T_PVR] && !rd_uses_reg && ta_empty;
    logic [31:0] pv [6];
    always_ff @(posedge clk) begin
        if (reg_we) case (reg_addr)
            11'h011: pv[0] <= reg_wdata;            // 0x05F8044 FB_R_CTRL
            11'h017: pv[1] <= reg_wdata;            // 0x05F805C FB_R_SIZE
            11'h014: pv[2] <= reg_wdata;            // 0x05F8050 FB_R_SOF1
            11'h034: pv[3] <= reg_wdata;            // 0x05F80D0 SPG_CONTROL
            11'h03A: pv[4] <= reg_wdata;            // 0x05F80E8 VO_CONTROL
            11'h032: pv[5] <= reg_wdata;            // 0x05F80C8 SPG_LOAD
            default: ;
        endcase
        if (rst) for (int i = 0; i < 6; i++) pv[i] <= '0;
    end
    assign dbg_pv = {pv[0], pv[1], pv[2], pv[3], pv[4], pv[5]};
    assign reg_wdata = h_word;
    assign reg_re    = rd_uses_reg;
    assign reg_addr  = rd_uses_reg ? {rs_a[12:3], rs == R_PVR1} : {h.a[12:3], h_hi};
    wire   sb_we     = h_v && h.t1[T_SB];
    // The sound block: one 32-bit access at a time on its main-CPU port, the word a read's address names (the CPU
    // gives bit 2 of a single read) or the word of the write at the head of the queue. The answer is used a clock
    // later (a_done), with the request down in that clock.
    logic        s_req, s_ack, a_irq, a_done;
    logic [31:0] s_rdata, a_q;
    wire         a_rd = rq_aica;                       // = rs == R_REQ && rs_t == T_AICA
    wire         a_wr = h_v && h.t1[T_AICA] && !a_rd;
    wire  [28:3] a_a  = a_rd ? rs_a : h.a;
    logic        g2_gnt;                         // a DMA word is on the port (the CPU's access waits)
    wire         g2_go = g2_s_req && !(a_rd || a_wr) && !g2_gnt && !a_done;
    assign s_req = g2_gnt || ((a_rd || a_wr) && !a_done);
    assign g2_s_ack = s_ack && g2_gnt;
    always_ff @(posedge clk) begin
        if (g2_go) g2_gnt <= 1'b1;
        if (s_ack) g2_gnt <= 1'b0;
        if (rst) g2_gnt <= 1'b0;
        a_done <= s_ack && !g2_gnt && !rst;
        if (s_ack) a_q <= s_rdata;
    end
`ifdef AICA_NULL
    assign dbg_au = '0;
    aica_null u_aica (.clk, .rst, .dbg_rt,
`else
    assign dbg_rt = '0;
    aica_top #(.FX(AICA_FX)) u_aica (.clk, .rst, .dbg_f(dbg_au),
`endif
        .s_req, .s_we(g2_gnt || !a_rd), .s_sel(g2_gnt ? g2_s_sel : {a_a[23], !a_a[23] && a_a[16]}),
        .s_be(g2_gnt ? 4'b1111 : a_rd ? 4'b1111 : h_hi ? h.be[7:4] : h.be[3:0]),
        .s_addr(g2_gnt ? g2_s_addr : {a_a[20:3], a_rd ? rs_a2 : h_hi}), .s_wdata(g2_gnt ? g2_s_wdata : h_word), .s_ack, .s_rdata, .sh4_irq(a_irq),
        .ram_req(snd_req), .ram_we(snd_we), .ram_be(snd_be), .ram_addr(snd_addr), .ram_wdata(snd_wdata),
        .ram_ack(snd_ack), .ram_rdata(snd_rdata), .cd_l, .cd_r, .rtc_set, .rtc_val,
        .smp_valid(aud_valid), .out_l(aud_l), .out_r(aud_r));
    // (the head's target as flags: an AND-OR instead of a case on a 3-bit field)
    assign pop = (h.t1[T_RAM]  && ram_wr_req && ram_wr_ready) || (h.t1[T_EXT]  && ext_wr_req && ext_wr_ready) || (h.t1[T_TA]   && ta_valid && ta_ready) ||
                 (h.t1[T_PVR]  && reg_we)                     || (h.t1[T_VRAM] && c_wr_go)                   || (h.t1[T_AICA] && a_done && !a_rd) ||
                 ((h.t1[T_SB] || h.t1[T_NUL]) && h_v);          // T_SB (written now), T_NUL (dropped)

    // ============================================================================================ system block subset
    logic [63:0] sb_rdata;
    logic        irl_req;
    logic [3:0]  irl_lvl;
    logic [11:0] irl_code;
    wire  [21:0] ev_nrm = sb_nrm_in | {irq_list_end[4], 10'd0, irq_list_end[3:0], irq_yuv, irq_hblank, irq_vblank_out,
                                       irq_vblank_in, {3{irq_render_done}}};
    dc_sb u_sb (.clk, .rst, .we(sb_we), .w_pg(h.a[8]), .w_o({h.a[7:3], h_hi}), .w_data(h_word),
                .r_pg(rs_a[8]), .r_o(rs_a[7:3]), .r_data(sb_rdata),
                .ev_nrm, .lv_ext(sb_ext_in | {2'b00, a_irq, 1'b0}), .ev_err(sb_err_in),
                .irl_req, .irl_lvl, .irl_code, .lmmode, .dbg_istnrm, .dbg_ic, .dbg_cn);
    wire x_wins = x_irq_req && (!irl_req || x_irq_lvl > irl_lvl);
    always_ff @(posedge clk) begin                      // (registered: the CPU's input)
        irq_req <= irl_req || x_irq_req; irq_lvl <= x_wins ? x_irq_lvl : irl_lvl; irq_code <= x_wins ? x_irq_code : irl_code;
        if (rst) irq_req <= 1'b0;
    end


    // ============================================================================================ observation: the picture's reads
    // Over windows of 2^27 clocks (1.3 s): the longest wait of an urgent read-out request for its grant, the longest wait from the grant to
    // the first beat, the runs of late pixels and their count (in 256s), and the state of the channels when the grant wait last grew.
    // The windows' figures are held for the next one (the overlay shows the last).
    logic [26:0] ob_t;
    logic [11:0] ob_gw, ob_gm, ob_go, ob_dw, ob_dm, ob_do;
    logic [7:0]  ob_ur, ob_uo, ob_pm, ob_po;
    logic [15:0] ob_ug, ob_pc;
    logic        ob_dwait;
    logic [23:0] ob_snap, ob_so;
    wire         ob_wait = g_rd_req && g_rd_urgent && !g_rd_ready;
    wire         ob_acc  = g_rd_req && g_rd_urgent && g_rd_ready;
    always_ff @(posedge clk) begin
        ob_t  <= ob_t + 27'd1;
        ob_gw <= ob_wait ? (ob_gw == 12'hFFF ? ob_gw : ob_gw + 12'd1) : 12'd0;
        if (ob_gw > ob_gm) begin ob_gm <= ob_gw; ob_snap <= {gpu_dbg, arb_dbg}; end
        if (ob_acc) begin ob_dwait <= 1'b1; ob_dw <= '0; end
        else if (ob_dwait) begin
            if (g_rd_valid) begin ob_dwait <= 1'b0; if (ob_dw > ob_dm) ob_dm <= ob_dw; end
            else if (ob_dw != 12'hFFF) ob_dw <= ob_dw + 12'd1;
        end
        ob_ug <= vid_uf ? 16'd0 : (ob_ug == 16'hFFFF ? ob_ug : ob_ug + 16'd1);
        if (vid_uf) begin
            if (ob_ug > 16'd2000 && ob_ur != 8'hFF) ob_ur <= ob_ur + 8'd1;          // a new run (a gap of 2000 clocks: more than a line's pixel clocks)
            ob_pc <= ob_pc + 16'd1;
            if (ob_pc[7:0] == 8'hFF && ob_pm != 8'hFF) ob_pm <= ob_pm + 8'd1;
        end
        if (&ob_t) begin
            ob_go <= ob_gm; ob_do <= ob_dm; ob_uo <= ob_ur; ob_po <= ob_pm; ob_so <= ob_snap;
            ob_gm <= '0; ob_dm <= '0; ob_ur <= '0; ob_pm <= '0; ob_pc <= '0;
        end
        if (rst) begin ob_gm <= '0; ob_dm <= '0; ob_ur <= '0; ob_pm <= '0; ob_pc <= '0; ob_dwait <= 1'b0; end
    end
`ifdef DBG_PROF
    // where the time goes on the Pocket (macro DBG_PROF, docs/profile-jsr.md), over windows of 2^27 clocks (1.342 s), the last window's figures, 8 bits each, 16 fields
    // (dbg_s[127:0], field 0 first = the most significant). "x/256": the fraction of the window's clocks (sampled every 256 clocks), saturating at 255; "count": a plain count
    // that saturates at 255. The fractions are of the CPU's memory port / the GPU's, not of the instructions.
    //   0  window number (wraps)                          8  data-side line fills outstanding (x/256)
    //   1  V-blanks (count)                               9  data-side single reads outstanding, uncached (x/256)
    //   2  renders ended (count)                          10 instructions retired (x/256 of one a clock)
    //   3  renders started (count)                        11 CPU bus write beats (x/256 of the clocks)
    //   4  render busy (x/256)                            12 video memory read outstanding (x/256)
    //   5  TA unable to take a word (x/256)               13 video memory write queue full (x/256)
    //   6  TA words taken, in 256s (the picture's TA data)   14 sound RAM requests (x/256)
    //   7  instruction fills outstanding (x/256)          15 instructions retired in the game's frame-wait code (x/256 of one a clock; the 256-byte block of
    //                                                        main RAM at PROF_WAIT (default 0x0C227A00: Jet Set Radio's wait loop on its TA / render flag))
`ifdef PROF_WBITS
    localparam int PW = `PROF_WBITS;                                // (a shorter window for the simulation)
`else
    localparam int PW = 27;
`endif
    logic [PW-1:0] pp_t;
    logic [PW-9:0] pp_ren, pp_ta, pp_if, pp_df, pp_us, pp_wr, pp_rd, pp_wq, pp_snd;
    logic [PW:0]   pp_ins, pp_wl;
`ifdef PROF_WAIT
    localparam logic [20:0] PWB = 21'(`PROF_WAIT >> 8);
`else
    localparam logic [20:0] PWB = 21'(29'h0C227A00 >> 8);
`endif
    wire           pp_inwl = dbg_pc[28:8] == PWB;
    logic [23:0] pp_tw;
    logic [7:0]  pp_win, pp_vb, pp_rdn, pp_rst, pp_o [1:15];
    logic        pp_busy_q, pp_i_out, pp_d_out, pp_u_out, pp_rd_out;
    wire         pp_acc = rd_req && rd_ready;
    always_ff @(posedge clk) begin
        pp_t <= pp_t + 1'b1;
        pp_busy_q <= rend_busy;
        if (irq_vblank_in && pp_vb != 8'hFF) pp_vb <= pp_vb + 8'd1;
        if (irq_render_done && pp_rdn != 8'hFF) pp_rdn <= pp_rdn + 8'd1;
        if (rend_busy && !pp_busy_q && pp_rst != 8'hFF) pp_rst <= pp_rst + 8'd1;
        if (ta_valid && ta_ready) pp_tw <= pp_tw + 24'd1;
        // the CPU's memory port: an accepted request is outstanding until its last beat comes back
        if (pp_acc) begin
            if (!rd_pick_d) pp_i_out <= 1'b1; else if (rd_burst) pp_d_out <= 1'b1; else pp_u_out <= 1'b1;
        end
        if (rd_valid && rd_last) begin pp_i_out <= 1'b0; pp_d_out <= 1'b0; end
        if (rd_valid) pp_u_out <= 1'b0;
        if (vram_rd_req && vram_rd_ready) pp_rd_out <= 1'b1; else if (vram_rd_valid && vram_rd_last) pp_rd_out <= 1'b0;
        if (pp_t[7:0] == 8'd0) begin
            if (rend_busy) pp_ren <= pp_ren + 1'b1;
            if (!ta_ready) pp_ta <= pp_ta + 1'b1;
            if (pp_i_out) pp_if <= pp_if + 1'b1;
            if (pp_d_out) pp_df <= pp_df + 1'b1;
            if (pp_u_out) pp_us <= pp_us + 1'b1;
            if (wr_req && wr_ready) pp_wr <= pp_wr + 1'b1;
            if (pp_rd_out) pp_rd <= pp_rd + 1'b1;
            if (arb_dbg[7:6] == 2'd2) pp_wq <= pp_wq + 1'b1;
            if (snd_req) pp_snd <= pp_snd + 1'b1;
        end
        pp_ins <= pp_ins + (PW+1)'(ret_n);
        if (pp_inwl) pp_wl <= pp_wl + (PW+1)'(ret_n);
        if (&pp_t) begin
            pp_win <= pp_win + 8'd1;
            pp_o[1] <= pp_vb; pp_o[2] <= pp_rdn; pp_o[3] <= pp_rst;
            pp_o[4] <= pp_ren[PW-9 -: 8]; pp_o[5] <= pp_ta[PW-9 -: 8]; pp_o[6] <= pp_tw[23:16];
            pp_o[7] <= pp_if[PW-9 -: 8]; pp_o[8] <= pp_df[PW-9 -: 8]; pp_o[9] <= pp_us[PW-9 -: 8];
            pp_o[10] <= pp_ins[PW-1 -: 8]; pp_o[11] <= pp_wr[PW-9 -: 8]; pp_o[12] <= pp_rd[PW-9 -: 8]; pp_o[13] <= pp_wq[PW-9 -: 8]; pp_o[14] <= pp_snd[PW-9 -: 8];
            pp_vb <= '0; pp_rdn <= '0; pp_rst <= '0; pp_tw <= '0;
            pp_ren <= '0; pp_ta <= '0; pp_if <= '0; pp_df <= '0; pp_us <= '0; pp_wr <= '0; pp_rd <= '0; pp_wq <= '0; pp_snd <= '0; pp_ins <= '0; pp_wl <= '0;
            pp_o[15] <= pp_wl[PW-1 -: 8];
        end
        if (rst) begin
            pp_win <= '0; pp_vb <= '0; pp_rdn <= '0; pp_rst <= '0; pp_tw <= '0; pp_ren <= '0; pp_ta <= '0; pp_if <= '0; pp_df <= '0; pp_us <= '0; pp_wr <= '0;
            pp_rd <= '0; pp_wq <= '0; pp_snd <= '0; pp_ins <= '0; pp_wl <= '0; pp_i_out <= 1'b0; pp_d_out <= 1'b0; pp_u_out <= 1'b0; pp_rd_out <= 1'b0;
        end
    end
    assign dbg_s = {pp_win, pp_o[1], pp_o[2], pp_o[3], pp_o[4], pp_o[5], pp_o[6], pp_o[7], pp_o[8], pp_o[9], pp_o[10], pp_o[11], pp_o[12], pp_o[13], pp_o[14], pp_o[15]};
`elsif DBG_PERF
    // where the time goes, over windows of 2^27 clocks (1.3 s), the last window's figures: {renders ended (count), the render busy (x/256 of the time),
    // the SH-4 instructions retired (millions), the TA unable to take a word (x/256), the video memory's read outstanding (x/256), the arbiter's
    // write queue full (x/256)}. The conditions are sampled every 256 clocks (every 16 for the instructions): small counters (area)
    logic [26:0] pf_t;
    logic [18:0] pf_ren, pf_ta, pf_rd, pf_wq;
    logic [23:0] pf_ins;
    logic [7:0]  pf_n, pf_no;
    logic [7:0]  pf_o [5];
    logic        pf_busy;
    always_ff @(posedge clk) begin
        pf_t <= pf_t + 27'd1;
        if (vram_rd_req && vram_rd_ready) pf_busy <= 1'b1; else if (vram_rd_valid && vram_rd_last) pf_busy <= 1'b0;
        if (irq_render_done && pf_n != 8'hFF) pf_n <= pf_n + 8'd1;
        if (pf_t[7:0] == 8'd0) begin
            if (rend_busy) pf_ren <= pf_ren + 19'd1;
            if (!ta_ready) pf_ta <= pf_ta + 19'd1;
            if (pf_busy) pf_rd <= pf_rd + 19'd1;
            if (arb_dbg[7:6] == 2'd2) pf_wq <= pf_wq + 19'd1;
        end
        if (pf_t[3:0] == 4'd0) pf_ins <= pf_ins + 24'(ret_n);
        if (&pf_t) begin
            pf_no <= pf_n; pf_o[0] <= pf_ren[18:11]; pf_o[1] <= pf_ins[23:16]; pf_o[2] <= pf_ta[18:11]; pf_o[3] <= pf_rd[18:11]; pf_o[4] <= pf_wq[18:11];
            pf_n <= '0; pf_ren <= '0; pf_ta <= '0; pf_rd <= '0; pf_wq <= '0; pf_ins <= '0;
        end
        if (rst) begin pf_n <= '0; pf_ren <= '0; pf_ta <= '0; pf_rd <= '0; pf_wq <= '0; pf_ins <= '0; pf_busy <= 1'b0; end
    end
    assign dbg_s = {pf_no, pf_o[0], pf_o[1], pf_o[2], pf_o[3], pf_o[4], 16'd0};
`elsif DBG_BW
    // the video memory's traffic over windows of 2^27 clocks (1.3 s), as the last window's figures, each count in units of 512 events (saturating at 255):
    //   {long reads (the read-out), v32 bursts, v64 bursts, single reads, v32 write bursts, v64 write bursts, single write beats, clocks with a read outstanding in units of 2^19}
    logic [26:0] bw_t;
    logic [8:0]  bw_s [7];
    logic [7:0]  bw_c [8];
    logic [7:0]  bw_o [8];
    logic        bw_busy;
    wire         bw_ra = vram_rd_req && vram_rd_ready;
    wire         bw_wa = vram_wr_req && vram_wr_ready;
    wire [6:0]   bw_ev = {bw_wa && !vram_wr_burst,
                          bw_wa && vram_wr_burst && vram_wr_last && !vram_wr_v32,
                          bw_wa && vram_wr_burst && vram_wr_last && vram_wr_v32,
                          bw_ra && !vram_rd_burst,
                          bw_ra && vram_rd_burst && !vram_rd_v32,
                          bw_ra && !vram_rd_long && vram_rd_burst && vram_rd_v32,
                          bw_ra && vram_rd_long};
    always_ff @(posedge clk) begin
        bw_t <= bw_t + 27'd1;
        if (bw_ra) bw_busy <= 1'b1; else if (vram_rd_valid && vram_rd_last) bw_busy <= 1'b0;
        for (int i = 0; i < 7; i++) if (bw_ev[i]) begin
            bw_s[i] <= bw_s[i] + 9'd1;
            if (bw_s[i] == 9'd511 && bw_c[i] != 8'hFF) bw_c[i] <= bw_c[i] + 8'd1;
        end
        if (bw_busy && bw_t[18:0] == 19'd0 && bw_c[7] != 8'hFF) bw_c[7] <= bw_c[7] + 8'd1;
        if (&bw_t) for (int i = 0; i < 8; i++) begin bw_o[i] <= bw_c[i]; bw_c[i] <= '0; if (i < 7) bw_s[i] <= '0; end
        if (rst) begin for (int i = 0; i < 8; i++) begin bw_c[i] <= '0; bw_o[i] <= '0; if (i < 7) bw_s[i] <= '0; end bw_busy <= 1'b0; end
    end
    assign dbg_s = {bw_o[0], bw_o[1], bw_o[2], bw_o[3], bw_o[4], bw_o[5], bw_o[6], bw_o[7]};
`elsif DBG_VID
    // the arbiters' state at the first late pixel of a run: {gpu_top's read channel (rd_own, requests, urgent, ...), dc_vram_arb's (write queue, read pending, busy, lock)}
    logic [23:0] late_snap;
    always_ff @(posedge clk) if (vid_uf && ob_ug > 16'd1500) late_snap <= {gpu_dbg, arb_dbg};
    assign dbg_s = {late_snap, vid_ufs[11:0], ob_uo, ob_po, 12'd0};   // (and the read-out's own state, the runs and the late pixels in 256s)
`else
    assign dbg_s = {ob_go, ob_do, ob_uo, ob_po, ob_so};
`endif

    // ============================================================================================ video-memory arbiter
    logic [7:0] arb_dbg;
    dc_vram_arb u_arb (.clk, .rst, .dbg(arb_dbg),
        .c_rd_req, .c_rd_addr, .c_rd_burst, .c_rd_v32(rs_v32), .c_rd_ready, .c_rd_valid,
        .c_wr_req, .c_wr_addr(h.a[22:3]), .c_wr_data(h.d), .c_wr_be(h.be), .c_wr_burst(h.burst), .c_wr_last(h.last),
        .c_wr_v32(h_v32), .c_wr_long(1'b0), .c_wr_ready,
        .g_rd_req, .g_rd_addr, .g_rd_burst, .g_rd_v32, .g_rd_long, .g_rd_urgent, .g_rd_ready, .g_rd_valid,
        .g_wr_req, .g_wr_addr, .g_wr_data, .g_wr_be, .g_wr_burst, .g_wr_last, .g_wr_v32, .g_wr_long, .g_wr_ready,
        .rsp_data, .rsp_last,
        .vram_rd_req, .vram_rd_addr, .vram_rd_burst, .vram_rd_v32, .vram_rd_long, .vram_rd_ready, .vram_rd_valid, .vram_rd_data,
        .vram_rd_last,
        .vram_wr_req, .vram_wr_addr, .vram_wr_data, .vram_wr_be, .vram_wr_burst, .vram_wr_last, .vram_wr_v32,
        .vram_wr_long, .vram_wr_ready);

    // ============================================================================================ reads
    // read requests to the targets, from the read state's registers
    assign ram_rd_req  = rq_ram;  assign ram_rd_addr = rs_a[23:3]; assign ram_rd_burst = rs_burst; assign ram_rd_kind = rs_kd;
    assign ext_rd_req  = rq_ext;  assign ext_rd_addr = rs_a;       assign ext_rd_burst = rs_burst;
    assign ext_rd_a2   = rs_a2;
    logic [3:0]  rs_pc;
    assign {ext_rd_mp, ext_rd_oc, ext_rd_hr} = rs_pc[3:1];
    logic        rs_rom, rs_flash;
    assign ext_rd_rom  = rs_rom;  assign ext_rd_flash = rs_flash;
    // video memory: in the view of the area the CPU read (bit 24 of the address)
    assign c_rd_req    = rq_vram;
    assign c_rd_addr   = rs_a[22:3];
    assign c_rd_burst  = rs_burst;

    function automatic logic [6:0] oh(input tgt_t t);
        return {t != T_RAM && t != T_EXT && t != T_VRAM && t != T_PVR && t != T_SB && t != T_AICA, t == T_AICA, t == T_SB, t == T_PVR, t == T_VRAM, t == T_EXT, t == T_RAM};
    endfunction
    assign dbg_q = {rs, rs_t, wq_n, h.t, ram_rd_req, ram_rd_ready, ram_rd_valid, rd_req, rd_ready};
    // the read's address decoded for each of the CPU's two sources apart (the data side's and the instruction side's own address, ahead of the
    // arbiter's choice) and the decoded fields selected: the arbiter's grant and the address mux were in front of the decode
    typedef struct packed { tgt_t t; logic [6:0] o; logic [28:3] a; logic b; logic [3:0] pc; logic rom, fl, v32, a2; } rdd_t;
    function automatic rdd_t rdec(input logic [28:0] ad, input logic bu);
        rdd_t r;
        r.t = dec(ad[28:3], 1'b0, bu); r.o = oh(dec(ad[28:3], 1'b0, bu)); r.a = ad[28:3]; r.b = bu; r.pc = pcls(ad[28:3]);
        r.rom = ad[28:21] == 8'd0; r.fl = ad[28:17] == 12'h010; r.v32 = ad[24]; r.a2 = ad[2];
        return r;
    endfunction
    rdd_t rdd_d, rdd_i, rdd;
    assign rdd_d = rdec(rd_addr_d, rd_burst_d), rdd_i = rdec(rd_addr_i, rd_burst_i);
    assign rdd = rd_pick_d ? rdd_d : rdd_i;
`ifdef VERILATOR
    always_ff @(posedge clk) if (!rst && (rq_ram != (rs == R_REQ && rt_ram) || rq_ext != (rs == R_REQ && rt_ext) || rq_vram != (rs == R_REQ && rt_vram) || rq_aica != (rs == R_REQ && rs_t == T_AICA))) $error("read request registers disagree with the state");
`endif
    always_ff @(posedge clk) begin
        out_v <= 1'b0; out_last <= 1'b0;
        if (rst) begin rs <= R_IDLE; rd_uses_reg <= 1'b0; rq_ram <= 1'b0; rq_ext <= 1'b0; rq_vram <= 1'b0; rq_aica <= 1'b0; end
        else begin
            // (the next value of the state test, from registers alone: the read is in R_REQ and goes to R_PVR0, or it is in R_PVR0 and goes to R_PVR1;
            //  the decode of the CPU's address and the cache's request were a path into it)
            rd_uses_reg <= (rs == R_REQ && rs_t == T_PVR) || rs == R_PVR0;
            // the requests of the next clock: a read taken in R_IDLE for that target, or the one in R_REQ that is not answered yet
            rq_ram  <= (rs == R_IDLE && rd_req && rd_ready && rdd.o[0]) || (rq_ram  && !ram_rd_ready && !(ram_rd_valid && ram_rd_last));
            rq_ext  <= (rs == R_IDLE && rd_req && rd_ready && rdd.o[1]) || (rq_ext  && !ext_rd_ready && !(ext_rd_valid && ext_rd_last));
            rq_vram <= (rs == R_IDLE && rd_req && rd_ready && rdd.o[2]) || (rq_vram && !c_rd_ready   && !(c_rd_valid && rsp_last));
            rq_aica <= (rs == R_IDLE && rd_req && rd_ready && rdd.t == T_AICA) || (rq_aica && !a_done);
            case (rs)
                R_IDLE: if (rd_req && rd_ready) begin
                    rs <= R_REQ; rs_t <= rdd.t; rt1 <= rdd.o; rs_a <= rdd.a; rs_burst <= rdd.b; rs_kd <= rd_pick_d;
                    rs_pc <= rdd.pc; rs_rom <= rdd.rom; rs_flash <= rdd.fl;
                    rs_v32 <= rdd.v32; rs_a2 <= rdd.a2; rs_cnt <= '0;
                end
                R_REQ: begin
                    if (rt_ram  && ram_rd_ready) rs <= R_WAIT;
                    if (rt_ext  && ext_rd_ready) rs <= R_WAIT;
                    if (rt_vram && c_rd_ready)   rs <= R_WAIT;
                    if (rt_pvr)                  rs <= R_PVR0;
                    if (rt_sb)                   begin out_d <= sb_rdata; rs <= R_RET; end
                    if (rt_aica && a_done)       begin out_d <= {a_q, a_q}; rs <= R_RET; end
                    if (rt_oth)                  begin out_d <= '1; rs <= R_RET; end
                end
                // the values that do not come from a memory are put together in the return register itself
                R_PVR0: rs <= R_PVR1;
                R_PVR1: begin out_d[31:0] <= reg_rdata; rs <= R_PVR2; end
                R_PVR2: begin out_d[63:32] <= reg_rdata; rs <= R_RET; end
                R_RET: begin
                    out_v <= 1'b1; rs_cnt <= rs_cnt + 1'b1;
                    if (!rs_burst || rs_cnt == 2'd3) begin out_last <= 1'b1; rs <= R_IDLE; end
                end
                default: ;
            endcase
            // data from the memories
            if (rs == R_WAIT || rs == R_REQ) begin
                if (rt_ram && ram_rd_valid) begin
                    out_v <= 1'b1; out_d <= ram_rd_data; out_last <= ram_rd_last; if (ram_rd_last) rs <= R_IDLE;
                end
                if (rt_ext && ext_rd_valid) begin
                    out_v <= 1'b1; out_d <= ext_rd_data; out_last <= ext_rd_last; if (ext_rd_last) rs <= R_IDLE;
                end
                if (rt_vram && c_rd_valid) begin
                    out_v <= 1'b1; out_d <= rsp_data; out_last <= rsp_last; if (rsp_last) rs <= R_IDLE;
                end
            end
        end
    end
endmodule
