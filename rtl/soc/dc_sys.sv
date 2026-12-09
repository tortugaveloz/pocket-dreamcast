// dc_sys.sv : the console around dc_top: the SDRAM controller (main RAM, sound RAM, the boot ROM and flash images, the
// disc buffer) and the routing of the CPU's "ext" accesses (docs/mem.md, docs/soc.md).
//
//   ext reads/writes of dc_top, by address (physical, area 0):
//     0x00000000-0x001FFFFF  boot ROM (2 MiB)      -> the aux space of the SDRAM at 0x000000 (read only)
//     0x00200000-0x0021FFFF  flash (128 KiB)       -> the aux space at 0x200000 (a flash chip: its command sequences, byte program, sector erase, identity)
//     the registers of the blocks on the peripheral bus (pb_*, 32-bit)    -> see below
//     anything else: reads give zeros, writes are dropped
//   The video memory's port (vram_*) leaves as it is, to dc_vmem (the PSRAMs) or a model.
//   The loader (ld_*, the APF bridge's side) writes beats into the aux space (the images, then the disc's sectors) or
//   the main RAM; the CPU is held in reset until `run` (after the images are there).
//   The DMA engines of the blocks are masters of dc_bmux (index 1 upwards).
`default_nettype none

module dc_sys #(
    parameter bit FPU        = 1'b1,
    parameter bit FIPR_SER   = 1'b1,
    parameter bit OBS        = 1'b0,
    parameter int T_INIT     = 20000,
    parameter bit VID_LONG   = 1'b0
) (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        man_rst_n,
    input  logic        run,                    // the loader is done: the CPU may start
    output logic        sdram_ready,
    // ---- the SDRAM chip's pads (registered; the pins' wrapper does the tri-state and the clock)
    output logic [12:0] pad_a,
    output logic [1:0]  pad_ba,
    output logic        pad_ras_n, pad_cas_n, pad_we_n, pad_cke,
    output logic [1:0]  pad_dqm,
    output logic [15:0] pad_dq_o,
    output logic        pad_dq_oe,
    input  logic [15:0] pad_dq_i,
    // ---- video memory port (dc_top's)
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
    // ---- the loader (aux space, or main RAM with ld_main)
    input  logic        ld_req,
    input  logic        ld_main,
    input  logic [23:3] ld_addr,
    input  logic [63:0] ld_data,
    input  logic [7:0]  ld_be,
    output logic        ld_ready,
    // ---- the rest of the console's ports (dc_top's)
    input  logic        nmi_in,
    // the disc (docs/periph.md 3): the drive's information block and ring are in the aux space; the bridge fills them on request
    input  logic        disc_present,
    output logic        disc_req,
    output logic [23:0] disc_fad,
    output logic [6:0]  disc_cnt,
    input  logic        disc_done,
    // the controller on port A (buttons in the console's order, 1 = pressed; sticks 0x80 centred)
    input  logic [15:0] pad_btn,
    input  logic [7:0]  pad_lt, pad_rt, pad_jx, pad_jy, pad_j2x, pad_j2y,
    input  logic [15:0] cd_l,
    input  logic [15:0] cd_r,
    input  logic        rtc_set,
    input  logic [31:0] rtc_val,
    output logic        aud_valid,
    output logic [15:0] aud_l,
    output logic [15:0] aud_r,
    output logic [7:0]  dbg_au,
    output logic        vid_ce, vid_hs, vid_vs, vid_de,
    output logic [23:0] vid_rgb,
    output logic        vid_field,
    output logic        vid_il,
    output logic [1:0]  ret_n,
    output logic [31:0] dbg_pc,
    output logic [35:0] dbg_st,
    output logic [31:0] dbg_y,                  // {the glue's state, the SDRAM controller's}
    output logic [127:0] dbg_s,                  // the picture's reads (dc_top)
    output logic [15:0] dbg_g1,                 // the drive's packets (dc_g1)
    output logic [191:0] dbg_h,                 // the drive's packet history (dc_g1)
    output logic [21:0] dbg_istnrm,
    output logic [31:0] dbg_x,                  // the external bus state: {sleeping, state, a read and a write waiting, the read address}
    output logic        sleeping,
    output logic        exit_v,                 // OBS: a write to 0x1FFF0000 (the tests' exit register) and its word
    output logic [31:0] exit_code
);
    // ---------------------------------------------------------------------------------------- reset
    logic [1:0] rs;
    logic       rst;
    always_ff @(posedge clk) begin rs <= {rs[0], rst_n}; rst <= ~rs[1]; end
    wire core_rst_n = rs[1] && sdram_ready && run;
    logic        mp_rd_req, mp_wr_req, mp_irq;
    logic [23:3] mp_rd_addr, mp_wr_addr;
    logic [63:0] mp_wr_data;
    logic [7:0]  mp_wr_be;
    logic        g1_irq_cmd, g1_irq_dma, pvr_end, g2_end, dmte2;
    wire  [73:0] dbg_ic;
    wire  [63:0] dbg_cn;
    wire  [95:0] dbg_rt;
    wire  [191:0] pv_x;
    wire  [191:0] g1_h, g1_x, g1_r, g1_q6, g1_ds; wire [23:0] g1_da; wire [63:0] g1_bs; wire [159:0] g1_rs;
    logic        dm_w_req, dm_w_burst, dm_w_last, dm_w_ready, dm_s_req, dm_s_ack, dm_rd_req, dm_rd_burst;
    logic [28:3] dm_w_addr;
    logic [63:0] dm_w_data;
    logic [1:0]  dm_s_sel;
    logic [20:2] dm_s_addr;
    logic [31:0] dm_s_wdata;
    logic [23:3] dm_rd_addr;
    logic        oc_irq_req;
    logic [3:0]  oc_irq_lvl;
    logic [11:0] oc_irq_code;

    // ---------------------------------------------------------------------------------------- the console
    logic        ram_rd_req, ram_rd_burst, ram_rd_kind, ram_rd_ready, ram_rd_valid, ram_rd_last;
    logic [23:3] ram_rd_addr;
    logic [63:0] ram_rd_data;
    logic        ram_wr_req, ram_wr_burst, ram_wr_last, ram_wr_ready;
    logic [23:3] ram_wr_addr;
    logic [63:0] ram_wr_data;
    logic [7:0]  ram_wr_be;
    logic        ext_rd_req, ext_rd_burst, ext_rd_a2, ext_rd_rom, ext_rd_flash, ext_rd_ready, ext_rd_valid, ext_rd_last;
    logic [28:3] ext_rd_addr;
    logic [63:0] ext_rd_data;
    logic        ext_wr_req, ext_wr_burst, ext_wr_last, ext_wr_ready;
    logic        ext_wr_mp, ext_wr_oc, ext_wr_hr, ext_wr_fl, ext_rd_mp, ext_rd_oc, ext_rd_hr;
    logic [28:3] ext_wr_addr;
    logic [63:0] ext_wr_data;
    logic [7:0]  ext_wr_be;
    logic        snd_req, snd_we, snd_ack;
    logic [1:0]  snd_be;
    logic [19:0] snd_addr;
    logic [15:0] snd_wdata, snd_rdata;
    // (options of the Pocket build: the ISP takes two pixels a clock by default (ISP_L1: one, ISP_L4: four) and keeps the translucent and punch-through layers; ISP_NOSORT, an area experiment that is NOT for a build meant to show a game, drops them: the games' windows, logos and sprites are drawn with those layers)
    dc_top #(.FPU(FPU), .FIPR_SER(FIPR_SER), .OBS(OBS), .VID_LONG(VID_LONG)
`ifdef ISP_L1
             , .ISP_L(1)
`elsif ISP_L4
             , .ISP_L(4)
`else
             , .ISP_L(2)                                    // the default of the Pocket build: two pixels a clock, with the translucent and punch-through layers (autosort)
`endif
`ifdef ISP_NOSORT
             , .ISP_AUTOSORT(1'b0)
`endif
`ifdef GPU_NOMODVOL
             , .ISP_MODVOL(1'b0)                 // docs/audio-cuts.md: no modifier volumes (no shadows)
`endif
`ifdef GPU_NOYUV
             , .GPU_YUV(2)                       // docs/audio-cuts.md: no YUV conversion in the texel decoders
`endif
`ifdef VBL_NOX
             , .VID_XSH(0)
`elsif VID_XSHN
             , .VID_XSH(`VID_XSHN)                         // (experiment: VID_XSHN=n, n = 4: 1/16 extra lines, 5: 1/32)
`else
             , .VID_XSH(3)                                  // the default: 1/8 of SPG_LOAD.vcount extra lines of vertical blanking (the CPU is slower than the original's; see gpu_spg)
`endif
`ifndef VID_FIFO_SMALL
             , .VID_FD(1024), .VID_URG(768)                 // the read-out's FIFO: six lines of a 640 pixel picture, urgent (first in line for the memory) below 4.8 of them: it ran dry under a heavy render (black lines)
`endif
             ) u_top (
        .clk, .rst_n(core_rst_n), .man_rst_n,
        .ram_rd_req, .ram_rd_addr, .ram_rd_burst, .ram_rd_kind, .ram_rd_ready, .ram_rd_valid, .ram_rd_data, .ram_rd_last,
        .ram_wr_req, .ram_wr_addr, .ram_wr_data, .ram_wr_be, .ram_wr_burst, .ram_wr_last, .ram_wr_ready,
        .vram_rd_req, .vram_rd_addr, .vram_rd_burst, .vram_rd_v32, .vram_rd_long, .vram_rd_ready, .vram_rd_valid, .vram_rd_data, .vram_rd_last,
        .vram_wr_req, .vram_wr_addr, .vram_wr_data, .vram_wr_be, .vram_wr_burst, .vram_wr_last, .vram_wr_v32, .vram_wr_long, .vram_wr_ready,
        .ext_rd_req, .ext_rd_addr, .ext_rd_a2, .ext_rd_rom, .ext_rd_flash, .ext_rd_burst, .ext_rd_ready, .ext_rd_valid, .ext_rd_data, .ext_rd_last,
        .ext_wr_req, .ext_wr_addr, .ext_wr_data, .ext_wr_be, .ext_wr_burst, .ext_rd_mp, .ext_rd_oc, .ext_rd_hr, .ext_wr_mp, .ext_wr_oc, .ext_wr_hr, .ext_wr_fl, .ext_wr_last, .ext_wr_ready,
        .dma_wr_req(dm_w_req), .dma_wr_addr(dm_w_addr), .dma_wr_data(dm_w_data), .dma_wr_be(8'hFF), .dma_wr_burst(dm_w_burst), .dma_wr_last(dm_w_last), .dma_wr_ready(dm_w_ready),
        .g2_s_req(dm_s_req), .g2_s_sel(dm_s_sel), .g2_s_addr(dm_s_addr), .g2_s_wdata(dm_s_wdata), .g2_s_ack(dm_s_ack),
        .x_irq_req(oc_irq_req), .x_irq_lvl(oc_irq_lvl), .x_irq_code(oc_irq_code),
        .sb_nrm_in({2'd0, pvr_end, 3'd0, g2_end, g1_irq_dma, 1'b0, mp_irq, 12'd0}),       // bits 19: PVR DMA end, 15: G2 DMA end, 14: GD-DMA end, 12: Maple DMA end
        .sb_ext_in({3'd0, g1_irq_cmd}), .sb_err_in(32'd0), .nmi_in,
        .snd_req, .snd_we, .snd_be, .snd_addr, .snd_wdata, .snd_ack, .snd_rdata,
        .cd_l, .cd_r, .rtc_set, .rtc_val, .aud_valid, .aud_l, .aud_r, .dbg_au,
        .vid_ce, .vid_hs, .vid_vs, .vid_de, .vid_rgb, .vid_field, .vid_il, .ret_n, .dbg_pc, .dbg_st, .dbg_q, .dbg_s, .dbg_istnrm, .dbg_ic, .dbg_cn, .dbg_rt, .dbg_pv(pv_x), .sleeping);
    logic [15:0] dbg_q, dbg_sd;
    assign dbg_y = {dbg_q, dbg_sd};

    // ---------------------------------------------------------------------------------------- ext routing
    // A = the byte address of the beat (ext_*_addr is A[28:3])
    wire         rd_rom   = ext_rd_rom;                                         // 0x00000000-0x001FFFFF (decided where the address is registered, dc_top)
    wire         rd_flash = ext_rd_flash;                                       // 0x00200000-0x0021FFFF
    wire         rd_img   = rd_rom || rd_flash;
    wire         wr_flash = ext_wr_fl;                                // (the class of the head's address comes from dc_top's queue entry)
    // the image's place in the aux space: the ROM at 0, the flash at 0x200000
    wire  [23:3] rd_img_a = {2'b00, rd_flash, rd_rom ? ext_rd_addr[20:3] : {4'b0, ext_rd_addr[16:3]}};
    // reads of the blocks without a register: zeros (the beats of a burst the same)
    typedef enum logic [3:0] { X_IDLE, X_ZERO, X_IMG, X_PB0, X_PB, X_PB2, X_PB3, X_PBR, X_FID } xs_t;
    xs_t         xs;
    xs_t         xs_n;
    logic        f_img = 1'b0, f_pbr = 1'b0, f_fid = 1'b0, f_zero = 1'b0, f_idle = 1'b1;   // (power-up: xs is X_IDLE, 0) xs == X_IMG / X_PBR / X_FID / X_ZERO / X_IDLE, registers of their own (below)
    logic [1:0]  xcnt;
    logic        xburst;
    // master 0 of dc_bmux: the CPU's reads of the images and the writes to the flash
    wire         fl_busy = er_busy || pg_pend || fl_v;
    wire         fl_id   = fl == FL_ID && rd_flash;
    wire         m0_rd_req = ext_rd_req && rd_img && f_idle && !(rd_flash && (fl_busy || fl_id));
    logic [4:0]  mrd_ready, mrd_valid;
    logic [4:0]  mwr_ready;
    logic [63:0] bm_rd_data;
    logic        bm_rd_last;
    always_ff @(posedge clk) begin
        if (rst) xs <= X_IDLE;
        else case (xs)
            X_IDLE: if (ext_rd_req) begin
                if (rd_pb) begin xs <= X_PB0; xburst <= ext_rd_burst; xcnt <= 2'd0; end
                else if (fl_id) xs <= X_FID;
                else if (rd_img) begin if (mrd_ready[0] && !(rd_flash && fl_busy)) xs <= X_IMG; end
                else begin xs <= X_ZERO; xcnt <= 2'd0; xburst <= ext_rd_burst; end
            end
            X_ZERO: begin
                xcnt <= xcnt + 2'd1;
                if (!xburst || xcnt == 2'd3) xs <= X_IDLE;
            end
            X_IMG: if (mrd_valid[0] && bm_rd_last) xs <= X_IDLE;
            X_FID: xs <= X_IDLE;
            X_PB0: xs <= X_PB;                          // (the request is in registers; the strobe is the next clock)
            X_PB: xs <= X_PB2;                          // (the strobe; a RAM behind it answers in the next clock)
            // (the read data of the blocks is registered first, then selected: the decode of the address and the blocks' own muxes were a
            //  path of their own, 10 ns)
            X_PB2: begin rq_mp <= mp_rdata; rq_oc <= pb_dmac && dm_c_hit ? dm_c_rdata : oc_rdata; rq_hr <= g1_hit ? g1_rdata : dm_h_hit ? dm_h_rdata : hs_rdata;
                         sq_mp <= pbr_m; sq_oc <= pbr_o; sq_hr <= pbr_h; xs <= X_PB3; end
            X_PB3: begin pbq <= sq_mp ? rq_mp : sq_oc ? rq_oc : sq_hr ? rq_hr : 32'd0; xs <= X_PBR; end
            X_PBR: begin
                xcnt <= xcnt + 2'd1;
                if (!xburst || xcnt == 2'd3) xs <= X_IDLE;
            end
            default: xs <= X_IDLE;
        endcase
    end
    // the read answer's selects as flags of their own, registered from the next state (xs -> the data select -> dc_top's return register was a path)
    always_comb begin
        xs_n = xs;
        case (xs)
            X_IDLE: if (ext_rd_req) begin
                if (rd_pb) xs_n = X_PB0;
                else if (fl_id) xs_n = X_FID;
                else if (rd_img) begin if (mrd_ready[0] && !(rd_flash && fl_busy)) xs_n = X_IMG; end
                else xs_n = X_ZERO;
            end
            X_ZERO, X_PBR: if (!xburst || xcnt == 2'd3) xs_n = X_IDLE;
            X_IMG: if (mrd_valid[0] && bm_rd_last) xs_n = X_IDLE;
            X_FID: xs_n = X_IDLE;
            X_PB0: xs_n = X_PB;
            X_PB:  xs_n = X_PB2;
            X_PB2: xs_n = X_PB3;
            X_PB3: xs_n = X_PBR;
            default: xs_n = X_IDLE;
        endcase
        if (rst) xs_n = X_IDLE;
    end
    always_ff @(posedge clk) begin f_img <= xs_n == X_IMG; f_pbr <= xs_n == X_PBR; f_fid <= xs_n == X_FID; f_zero <= xs_n == X_ZERO; f_idle <= xs_n == X_IDLE; end
`ifdef VERILATOR
    always_ff @(posedge clk) if (!rst && (f_img != (xs == X_IMG) || f_pbr != (xs == X_PBR) || f_fid != (xs == X_FID) || f_zero != (xs == X_ZERO) || f_idle != (xs == X_IDLE)))
        $error("dc_sys: the read flags disagree with xs");
`endif
    assign dbg_x = {sleeping, xs, ext_rd_req, ext_wr_req, ext_rd_addr};
    assign ext_rd_ready = f_idle && (rd_pb ? 1'b1 : fl_id ? 1'b1 : rd_img ? (mrd_ready[0] && !(rd_flash && fl_busy)) : 1'b1);
    assign ext_rd_valid = f_zero || f_pbr || f_fid || (f_img && mrd_valid[0]);
    // the chip's identity: the manufacturer's code at byte 0, the device's at 1, the sector's protection at 2 (the factory's sector is protected)
    wire  [7:0]  fl_prot = {7'd0, ext_rd_addr[16:13] == 4'b1101};
    assign ext_rd_data  = f_img ? bm_rd_data : f_pbr ? {pbq, pbq} : f_fid ? {8'd0, fl_prot, 8'hB0, 8'h04, 8'd0, fl_prot, 8'hB0, 8'h04} : 64'd0;
    assign ext_rd_last  = f_fid ? 1'b1 : (f_zero || f_pbr) ? (!xburst || xcnt == 2'd3) : bm_rd_last;
    // writes: the flash goes to the image, the rest is dropped
    // ---- the flash chip (Macronix 29LV160 as the console has it, 128 KiB seen; the command sequences as the reference emulator's model): the writes to it are
    // commands, not data. 0xAA @ 0x555/0xAAA, 0x55 @ 0x2AA/0x2AAA/0x555, then 0xA0 (program a byte: the next write's byte lands in the image), 0x80 and the same two
    // again and 0x10 (erase the chip) or 0x30 @ a sector (erase it), or 0x90 (the next read returns the chip's identity). Sectors: 0x00000-0x0FFFF,
    // 0x10000-0x17FFF, 0x18000-0x19FFF, 0x1A000-0x1BFFF (the factory's: never written or erased), 0x1C000-0x1FFFF. The chip is done in no time, as seen from the CPU
    // (it does not poll), so a write or read waits while the image is being erased.
    typedef enum logic [3:0] { FL_N, FL_I1, FL_I2, FL_PRG, FL_E1, FL_E2, FL_E3, FL_ID } fl_t;
    fl_t         fl;
    logic [16:0] fl_ea;                         // the byte address of the write being handled (offset in the image): a register
    logic [7:0]  fl_ed;                         // its byte
    logic        fl_v;                          // a write is held in the registers above: the chip's state machine takes it in this clock
    logic [2:0]  fl_lane;
    always_comb begin
        fl_lane = 3'd0;
        for (int i = 7; i >= 0; i--) if (ext_wr_be[i]) fl_lane = 3'(i);
    end
    wire         fl_c555  = fl_ea[11:0] == 12'h555 || fl_ea[11:0] == 12'hAAA;
    wire         fl_c2aa  = fl_ea[15:0] == 16'h02AA || fl_ea[15:0] == 16'h2AAA || fl_ea[11:0] == 12'h555;
    wire         fl_c5555 = fl_ea[15:0] == 16'h0555 || fl_ea[15:0] == 16'h5555 || fl_ea[11:0] == 12'hAAA;
    logic        er_busy, er_chip, pg_pend;
    logic [13:0] er_a, er_end;                  // the beat being erased / the last beat (64-bit words)
    logic [13:0] pg_a;
    logic [7:0]  pg_b;                          // the byte being programmed (the chip is 8 bits wide: a wider write programs its lowest byte)
    logic [2:0]  pg_l;                          // its lane
    wire         fl_wr_take = fl_v;
    wire         fl_in = ext_wr_req && wr_flash && !er_busy && !pg_pend && !fl_v;       // the write is taken into the registers
    always_ff @(posedge clk) begin
        fl_v <= 1'b0;
        if (fl_in) begin
            fl_v <= 1'b1; fl_ea <= {ext_wr_addr[16:3], fl_lane}; fl_ed <= ext_wr_data[8 * fl_lane +: 8];
        end
        if (fl_wr_take) begin
            case (fl)
                FL_N:  if (fl_ed == 8'hAA && fl_c555) fl <= FL_I1;
                FL_I1: fl <= (fl_ed == 8'h55 && fl_c2aa) ? FL_I2 : FL_N;
                FL_I2: if (fl_ed == 8'h80 && fl_c5555) fl <= FL_E1;
                       else if (fl_ed == 8'hA0 && fl_c5555) fl <= FL_PRG;
                       else if (fl_ed == 8'h90 && fl_ea[15:0] == 16'h5555) fl <= FL_ID;
                       else fl <= FL_N;
                FL_PRG: begin
                    fl <= FL_N;
                    if (fl_ea[16:13] != 4'b1101) begin                                   // 0x1A000-0x1BFFF is the factory's
                        pg_pend <= 1'b1; pg_a <= fl_ea[16:3]; pg_b <= fl_ed; pg_l <= fl_ea[2:0];
                    end
                end
                FL_E1: fl <= (fl_ed == 8'hAA && fl_c555) ? FL_E2 : FL_N;
                FL_E2: fl <= (fl_ed == 8'h55 && fl_c2aa) ? FL_E3 : FL_N;
                FL_E3: begin
                    fl <= FL_N;
                    if (fl_ed == 8'h10 && fl_c555) begin              // the chip: all but the factory's sector
                        er_busy <= 1'b1; er_chip <= 1'b1; er_a <= 14'd0; er_end <= 14'h3FFF;
                    end else if (fl_ed == 8'h30) begin
                        casez (fl_ea[16:13])
                            4'b0???:                            begin er_busy <= 1'b1; er_chip <= 1'b0; er_a <= 14'd0;       er_end <= 14'h1FFF; end   // 0x00000-0x0FFFF
                            4'b10??:                            begin er_busy <= 1'b1; er_chip <= 1'b0; er_a <= 14'h2000;    er_end <= 14'h2FFF; end   // 0x10000-0x17FFF
                            4'b1100:                            begin er_busy <= 1'b1; er_chip <= 1'b0; er_a <= 14'h3000;    er_end <= 14'h33FF; end   // 0x18000-0x19FFF
                            4'b111?:                            begin er_busy <= 1'b1; er_chip <= 1'b0; er_a <= 14'h3800;    er_end <= 14'h3FFF; end   // 0x1C000-0x1FFFF
                            default: ;                                                                                           // 0x1A000: the factory's
                        endcase
                    end
                end
                FL_ID: fl <= FL_N;
                default: fl <= FL_N;
            endcase
            if (fl_ed == 8'hF0 || fl_ed == 8'hFF) fl <= FL_N;
        end
        if (pg_pend && mwr_ready[0]) pg_pend <= 1'b0;
        if (er_busy && mwr_ready[0]) begin
            if (er_a == er_end) begin er_busy <= 1'b0; er_chip <= 1'b0; end
            else er_a <= (er_chip && er_a == 14'h33FF) ? 14'h3800 : er_a + 14'd1;
        end
        // the read that gets the identity ends the mode
        if (fl == FL_ID && ext_rd_req && rd_flash && f_idle) fl <= FL_N;      // (ext_rd_ready is xs == X_IDLE here: the identity read is answered at once)
        if (rst) begin fl <= FL_N; er_busy <= 1'b0; er_chip <= 1'b0; pg_pend <= 1'b0; fl_v <= 1'b0; end
    end
    wire         m0_wr_req = pg_pend || er_busy;
    wire  [20:0] m0_wr_addr = {2'b00, 1'b1, 4'b0, er_busy ? er_a : pg_a};
    wire  [63:0] m0_wr_data = er_busy ? 64'hFFFF_FFFF_FFFF_FFFF : {8{pg_b}};
    wire  [7:0]  m0_wr_be   = er_busy ? 8'hFF : 8'd1 << pg_l;
    // the blocks on the peripheral bus (32-bit, zero wait): Maple 0x005F6C00-0x005F6CFF
    wire         rd_mp = ext_rd_mp;                                    // Maple 0x005F6C00-0x005F6CFF (the class of the read's address comes from dc_top's read state)
    wire         wr_mp = ext_wr_mp;
    wire         rd_oc = ext_rd_oc;                                    // the CPU's on-chip peripherals 0x1F800000-0x1FFFFFFF
    wire         wr_oc = ext_wr_oc;
    // Holly's system registers 0x005F6800-0x005F7FFF outside dc_sb's and Maple's: the GD-ROM unit's, the rest kept in dc_hstore
    wire         rd_hr = ext_rd_hr;
    wire         wr_hr = ext_wr_hr;
    wire         rd_pb = rd_mp || rd_oc || rd_hr;
    wire         wr_pb = wr_mp || wr_oc || wr_hr;
    logic        wph;                                   // a write has two halves: 0 the low word, 1 the high
    logic [31:0] pbq;
    wire         wr_act = ext_wr_req && wr_pb && f_idle;
    // The blocks' bus is registered: a request (a read's address when it is taken, a write's address and data when its half is taken)
    // is in registers a clock later and strobes then; the decode of the CPU's address was a path of its own.
    logic        pbw_v, pbw_m, pbw_o, pbw_h;
    logic [22:2] pbw_a, pbr_a;
    logic [3:0]  pbw_be;
    logic [31:0] pbw_d;
    logic        pbr_m, pbr_o, pbr_h;
    always_ff @(posedge clk) begin
        pbw_v <= 1'b0;
        if (wr_act) begin
            pbw_v <= wph ? |ext_wr_be[7:4] : |ext_wr_be[3:0];
            pbw_a <= {ext_wr_addr[22:3], wph}; pbw_m <= wr_mp; pbw_o <= wr_oc; pbw_h <= wr_hr;
            pbw_be <= wph ? ext_wr_be[7:4] : ext_wr_be[3:0]; pbw_d <= wph ? ext_wr_data[63:32] : ext_wr_data[31:0];
        end
        if (f_idle && ext_rd_req && rd_pb) begin
            pbr_a <= {ext_rd_addr[22:3], ext_rd_a2}; pbr_m <= rd_mp; pbr_o <= rd_oc; pbr_h <= rd_hr;
        end
        if (rst) pbw_v <= 1'b0;
    end
    wire         pb_sel   = xs == X_PB || pbw_v;
    wire         pb_we    = pbw_v;
    wire  [22:2] pb_addr  = pbw_v ? pbw_a : pbr_a;
    wire         pb_mp    = pbw_v ? pbw_m : pbr_m;
    wire         pb_oc    = pbw_v ? pbw_o : pbr_o;
    wire         pb_hr    = pbw_v ? pbw_h : pbr_h;
    wire         pb_rdone = xs == X_PB2;
    wire         pb_g1    = pb_hr && pb_addr[15:12] == 4'h7;
    logic [31:0] g1_rdata, hs_rdata;
    logic        g1_hit;
    wire  [3:0]  pb_be    = pbw_be;
    wire  [31:0] pb_wdata = pbw_d;
    logic [31:0] pb_rdata, mp_rdata, oc_rdata;
    logic [31:0] rq_mp, rq_oc, rq_hr;
    logic        sq_mp, sq_oc, sq_hr;
    assign pb_rdata = pb_mp ? mp_rdata : pb_oc ? (pb_dmac && dm_c_hit ? dm_c_rdata : oc_rdata) : pb_hr ? (g1_hit ? g1_rdata : dm_h_hit ? dm_h_rdata : hs_rdata) : 32'd0;
    always_ff @(posedge clk) begin
        if (wr_act) wph <= !wph;
        if (rst) wph <= 1'b0;
    end
    assign ext_wr_ready = wr_pb ? (wr_act && wph) : wr_flash ? fl_in : 1'b1;

    // the tests' exit register
    wire ex_w = OBS && ext_wr_req && ext_wr_ready && ext_wr_addr == 26'h3FFE000;
    always_ff @(posedge clk) begin
        exit_v <= ex_w;
        if (ex_w) exit_code <= |ext_wr_be[3:0] ? ext_wr_data[31:0] : ext_wr_data[63:32];
    end

    // ---------------------------------------------------------------------------------------- the masters of client B
    logic        b_rd_req, b_rd_main, b_rd_burst, b_rd_ready, b_rd_valid, b_rd_last;
    logic [23:3] b_rd_addr;
    logic [63:0] b_rd_data;
    logic        b_wr_req, b_wr_main, b_wr_ready;
    logic [23:3] b_wr_addr;
    logic [63:0] b_wr_data;
    logic [7:0]  b_wr_be;
    localparam int NM = 5;
    // The controller's buttons and left trigger as the maple unit answers them. FORCE240 (the 240p build): L is held and Start pressed and
    // released every 0.17 s from the reset until the game sets a progressive mode after an interlaced one (SPG_CONTROL bit 4: 1 -> 0, the 240p of a
    // game that offers it with the RGB cable, e.g. Street Fighter III 3rd Strike, which looks for Start + L during its Capcom logo) or for 90 s at
    // most (a game without 240p). Start comes and goes so that a screen that waits for a press (SF3's "memory card not inserted") goes on.
    logic [15:0] pad_btn_m;
    logic [7:0]  pad_lt_m;
`ifdef FORCE240
    logic        f240_hold, f240_il;
    logic [33:0] f240_t;
    always_ff @(posedge clk) begin
        if (rst) begin f240_hold <= 1'b1; f240_il <= 1'b0; f240_t <= '0; end
        else if (f240_hold) begin
            f240_t <= f240_t + 34'd1;
            if (pv_x[68]) f240_il <= 1'b1;                                 // SPG_CONTROL (dbg_pv word 3) interlaced
            if ((f240_il && !pv_x[68]) || f240_t == 34'd9_000_000_000) f240_hold <= 1'b0;
        end
    end
    assign pad_btn_m = pad_btn | {12'd0, f240_hold & f240_t[24], 3'd0};  // bit 3: Start, 2^24 clocks pressed, 2^24 released
    assign pad_lt_m  = f240_hold ? 8'hFF : pad_lt;
`else
    assign pad_btn_m = pad_btn;
    assign pad_lt_m  = pad_lt;
`endif
    dc_maple u_maple (.clk, .rst, .p_sel(pb_sel && pb_mp), .p_we(pb_we), .p_addr(pb_addr[7:2]), .p_be(pb_be), .p_wdata(pb_wdata), .p_rdata(mp_rdata),
        .m_rd_req(mp_rd_req), .m_rd_addr(mp_rd_addr), .m_rd_ready(mrd_ready[1]), .m_rd_valid(mrd_valid[1]), .m_rd_data(bm_rd_data),
        .m_wr_req(mp_wr_req), .m_wr_addr(mp_wr_addr), .m_wr_data(mp_wr_data), .m_wr_be(mp_wr_be), .m_wr_ready(mwr_ready[1]),
        .pad_btn(pad_btn_m), .pad_lt(pad_lt_m), .pad_rt, .pad_jx, .pad_jy, .pad_j2x, .pad_j2y, .irq_done(mp_irq));
    logic        scif_tx_v;
    logic [7:0]  scif_tx;
    // Holly's G1 drive and the registers that keep their value
    logic        g1_rd_req, g1_wr_req, g1_rd_main;
    logic [23:3] g1_rd_addr, g1_wr_addr;
    logic [63:0] g1_wr_data;
    dc_g1 u_g1 (.clk, .rst, .p_sel(pbw_v && pbw_h && pbw_a[15:12] == 4'h7), .p_we(1'b1), .p_rdone(pb_rdone && pbr_h && pbr_a[15:12] == 4'h7), .p_addr(pbw_a[11:2]), .p_raddr(pbr_h && pbr_a[15:12] == 4'h7 ? pbr_a[11:2] : 10'h3FF), .p_be(pb_be), .p_wdata(pb_wdata),
        .p_rdata(g1_rdata), .p_hit(g1_hit), .irq_cmd(g1_irq_cmd), .irq_dma(g1_irq_dma),
        .m_rd_req(g1_rd_req), .m_rd_main(g1_rd_main), .m_rd_addr(g1_rd_addr), .m_rd_ready(mrd_ready[2]), .m_rd_valid(mrd_valid[2]), .m_rd_data(bm_rd_data),
        .m_wr_req(g1_wr_req), .m_wr_addr(g1_wr_addr), .m_wr_data(g1_wr_data), .m_wr_ready(mwr_ready[2]),
        .disc_present, .disc_req, .disc_fad, .disc_cnt, .disc_done, .dbg(dbg_g1), .dbg_h(g1_h), .dbg_x(g1_x), .dbg_r(g1_r), .dbg_q6(g1_q6), .dbg_ds(g1_ds), .dbg_da(g1_da), .dbg_bs(g1_bs), .dbg_rs(g1_rs));
    logic [31:0] dm_h_rdata, dm_c_rdata;
    logic        dm_h_hit, dm_c_hit;
    wire         pb_dmac = pbr_o && pbr_a[22:19] == 4'd4;                   // (a read's)
`ifdef NODMARING
  `define DC_DMA_MOD dc_dma_old                  // (bisect switch: the DMA engines without the 8-beat ring, docs/prof-area.md)
`else
  `define DC_DMA_MOD dc_dma
`endif
    `DC_DMA_MOD u_dma (.clk, .rst, .h_sel(pbw_v && pbw_h), .h_we(1'b1), .h_addr(pbw_a[15:2]), .h_raddr(pbr_a[15:2]), .h_be(pb_be), .h_wdata(pb_wdata), .h_rdata(dm_h_rdata), .h_hit(dm_h_hit),
        .c_sel(pbw_v && pbw_o && pbw_a[22:19] == 4'd4), .c_we(1'b1), .c_addr(pbw_a[7:2]), .c_raddr(pbr_a[7:2]), .c_be(pb_be), .c_wdata(pb_wdata), .c_rdata(dm_c_rdata), .c_hit(dm_c_hit), .dmte2,
        .pvr_end, .g2_end,
        .m_rd_req(dm_rd_req), .m_rd_addr(dm_rd_addr), .m_rd_burst(dm_rd_burst), .m_rd_ready(mrd_ready[4]), .m_rd_valid(mrd_valid[4]), .m_rd_data(bm_rd_data), .m_rd_last(bm_rd_last),
        .w_req(dm_w_req), .w_addr(dm_w_addr), .w_data(dm_w_data), .w_burst(dm_w_burst), .w_last(dm_w_last), .w_ready(dm_w_ready),
        .s_req(dm_s_req), .s_sel(dm_s_sel), .s_addr(dm_s_addr), .s_wdata(dm_s_wdata), .s_ack(dm_s_ack));
    dc_hstore u_hstore (.clk, .p_sel(pbw_v && pbw_h), .p_we(1'b1), .p_addr(pbw_a[15:2]), .p_raddr(pbr_a[15:2]), .p_be(pb_be), .p_wdata(pb_wdata), .p_rdata(hs_rdata));
    dc_onchip u_onchip (.clk, .rst, .p_sel(pbw_v && pbw_o), .p_we(1'b1), .p_addr(pbw_a), .p_raddr(pbr_a), .p_rd(xs == X_PB && pbr_o), .p_be(pb_be), .p_wdata(pb_wdata), .p_rdata(oc_rdata),
        .dmte2, .irq_req(oc_irq_req), .irq_lvl(oc_irq_lvl), .irq_code(oc_irq_code), .tx_v(scif_tx_v), .tx_data(scif_tx));
    logic [NM-1:0]    mrd_req, mrd_main, mrd_burst, mwr_req, mwr_main;
    logic [NM*21-1:0] mrd_addr, mwr_addr;
    logic [NM*64-1:0] mwr_data;
    logic [NM*8-1:0]  mwr_be;
    always_comb begin
        mrd_req = '0; mrd_main = '0; mrd_burst = '0; mrd_addr = '0; mwr_req = '0; mwr_main = '0; mwr_addr = '0; mwr_data = '0; mwr_be = '0;
        // 0: the CPU's reads of the images, its writes to the flash
        mrd_req[0] = m0_rd_req; mrd_addr[0 +: 21] = rd_img_a; mrd_burst[0] = ext_rd_burst;
        mwr_req[0] = m0_wr_req; mwr_addr[0 +: 21] = m0_wr_addr; mwr_data[0 +: 64] = m0_wr_data; mwr_be[0 +: 8] = m0_wr_be;
        // 1: Maple's DMA
        mrd_req[1] = mp_rd_req; mrd_main[1] = 1'b1; mrd_addr[21 +: 21] = mp_rd_addr; mrd_burst[1] = 1'b0;
        mwr_req[1] = mp_wr_req; mwr_main[1] = 1'b1; mwr_addr[21 +: 21] = mp_wr_addr; mwr_data[64 +: 64] = mp_wr_data; mwr_be[8 +: 8] = mp_wr_be;
        // 2: the GD-ROM unit: reads of the disc ring (aux), DMA writes to the main RAM
        mrd_req[2] = g1_rd_req; mrd_main[2] = g1_rd_main; mrd_addr[42 +: 21] = g1_rd_addr; mrd_burst[2] = 1'b0;
        mwr_req[2] = g1_wr_req; mwr_main[2] = 1'b1; mwr_addr[42 +: 21] = g1_wr_addr; mwr_data[128 +: 64] = g1_wr_data; mwr_be[16 +: 8] = 8'hFF;
        // 4: the DMA engines (PVR DMA, G2 DMA): bursts of main RAM
        mrd_req[4] = dm_rd_req; mrd_main[4] = 1'b1; mrd_addr[84 +: 21] = dm_rd_addr; mrd_burst[4] = dm_rd_burst;
        // 3: the loader
        mwr_req[3] = ld_req; mwr_main[3] = ld_main; mwr_addr[63 +: 21] = ld_addr; mwr_data[192 +: 64] = ld_data; mwr_be[24 +: 8] = ld_be;
    end
    dc_bmux #(.N(NM)) u_bmux (.clk, .rst,
        .m_rd_req(mrd_req), .m_rd_main(mrd_main), .m_rd_addr(mrd_addr), .m_rd_burst(mrd_burst), .m_rd_ready(mrd_ready),
        .m_rd_valid(mrd_valid), .m_rd_data(bm_rd_data), .m_rd_last(bm_rd_last),
        .m_wr_req(mwr_req), .m_wr_main(mwr_main), .m_wr_addr(mwr_addr), .m_wr_data(mwr_data), .m_wr_be(mwr_be), .m_wr_ready(mwr_ready),
        .b_rd_req, .b_rd_main, .b_rd_addr, .b_rd_burst, .b_rd_ready, .b_rd_valid, .b_rd_data, .b_rd_last,
        .b_wr_req, .b_wr_main, .b_wr_addr, .b_wr_data, .b_wr_be, .b_wr_ready);
    assign ld_ready = mwr_ready[3];

    // ---------------------------------------------------------------------------------------- the SDRAM
    dc_sdram #(.T_INIT(T_INIT)) u_sdram (.clk, .rst, .ready(sdram_ready), .dbg(dbg_sd),
        .snd_req, .snd_we, .snd_be, .snd_addr, .snd_wdata, .snd_ack, .snd_rdata,
        .a_rd_req(ram_rd_req), .a_rd_addr(ram_rd_addr), .a_rd_burst(ram_rd_burst), .a_rd_kind(ram_rd_kind), .a_rd_ready(ram_rd_ready),
        .a_rd_valid(ram_rd_valid), .a_rd_data(ram_rd_data), .a_rd_last(ram_rd_last),
        .a_wr_req(ram_wr_req), .a_wr_addr(ram_wr_addr), .a_wr_data(ram_wr_data), .a_wr_be(ram_wr_be), .a_wr_ready(ram_wr_ready),
        .b_rd_req, .b_rd_main, .b_rd_addr, .b_rd_burst, .b_rd_ready, .b_rd_valid, .b_rd_data, .b_rd_last,
        .b_wr_req, .b_wr_main, .b_wr_addr, .b_wr_data, .b_wr_be, .b_wr_ready,
        .pad_a, .pad_ba, .pad_ras_n, .pad_cas_n, .pad_we_n, .pad_cke, .pad_dqm, .pad_dq_o, .pad_dq_oe, .pad_dq_i);

    // ---- observation (the overlay of the Pocket): the frame events after the first drive DMA, which the BIOS waits for (docs/remaining.md 4).
    //  dbg_h = {8 saturating counts of the rising edges of ISTNRM bits 0, 1, 2, 3, 4, 5, 14, 19 (8 bits each), the retirements of the PC that sets the
    //  BIOS's wait flag (0x8c09b918) and of the one that clears it (0x8c09aeb2) (12 bits each), ISTNRM (24), {ISTEXT, the level the CPU sees} (8),
    //  the three masks (24 each: level 2, 4, 6)}; the counts start at the first end of a GD DMA
    logic        ev_armed;
    logic [21:0] ev_ist_q;
    logic [7:0]  ev_c [8];
    logic [11:0] ev_set, ev_clr;
    localparam int EV_BIT [8] = '{0, 1, 2, 3, 4, 5, 14, 19};
    always_ff @(posedge clk) begin
        ev_ist_q <= dbg_istnrm;
        if (g1_irq_dma) ev_armed <= 1'b1;
        if (ev_armed) begin
            for (int i = 0; i < 8; i++) if (dbg_istnrm[EV_BIT[i]] && !ev_ist_q[EV_BIT[i]] && ev_c[i] != 8'hFF) ev_c[i] <= ev_c[i] + 8'd1;
            if (ret_n && dbg_pc == 32'h8c09b918 && ev_set != 12'hFFF) ev_set <= ev_set + 12'd1;
            if (ret_n && dbg_pc == 32'h8c09aeb2 && ev_clr != 12'hFFF) ev_clr <= ev_clr + 12'd1;
        end
        if (!core_rst_n) begin ev_armed <= 1'b0; ev_set <= '0; ev_clr <= '0; for (int i = 0; i < 8; i++) ev_c[i] <= '0; end
    end

    // ---- observation, macro EV_IML4: the history of Holly's level 4 normal mask (IML4NRM): the last six values it took, each with bits 11:2 of the PC
    //  retired when it changed ({value (22), pc[11:2] (10)}, the newest in the low word); else the drive's (dc_g1)
`ifdef DBG_AUDPC
    // (the SH4 core's probe is dbg_st; here the GD DMA's writes to RAM 0x0CD00000..0x0CE1FFFF: {beats (16), sum of the words (32)}, see dc_g1)
    assign dbg_h = {32'd0, g1_rs};
`elsif EV_PAGES
    // macro EV_PAGES: the first 16 pages of 4 KB of RAM code (0x8cXXX000) the CPU retires an instruction in after the first end of a GD DMA, in order
    // of first visit (12 bits each, the first in the top bits); a RAM of one bit a page tells the visited ones
    logic [11:0]  pg_last, pg_a, pg_b;
    logic         pg_av, pg_bv, vis_q;
    logic         vis_m [4096];
    logic [191:0] pg_h;
    logic [4:0]   pg_n;
    always_ff @(posedge clk) begin
        pg_av <= 1'b0;
        if (ev_armed && ret_n && dbg_pc[31:24] == 8'h8C && dbg_pc[23:12] != pg_last) begin pg_last <= dbg_pc[23:12]; pg_a <= dbg_pc[23:12]; pg_av <= 1'b1; end
        vis_q <= vis_m[pg_a];
        pg_b <= pg_a; pg_bv <= pg_av;
        if (pg_bv && !vis_q) begin
            vis_m[pg_b] <= 1'b1;
            if (pg_n != 5'd16) begin pg_h <= {pg_h[179:0], pg_b}; pg_n <= pg_n + 5'd1; end
        end
        if (!core_rst_n) begin pg_last <= '0; pg_h <= '0; pg_n <= '0; pg_av <= 1'b0; pg_bv <= 1'b0; end
    end
    assign dbg_h = pg_h;
`elsif EV_SRC
    // macro EV_SRC: the sources of the last six jumps (the PC retired before a non-sequential PC) up to and including the first entry, after the first end
    // of a GD DMA, into page 0x8c00d000 (the BIOS's library-handle scan), then frozen; the newest in the low word
    logic [31:0]  src_prev;
    logic [191:0] src_h;
    logic         src_frz;
    wire  [31:0]  src_d = dbg_pc - src_prev;
    always_ff @(posedge clk) begin
        if (ret_n) begin
            src_prev <= dbg_pc;
            if (!src_frz && (src_d > 32'd8)) src_h <= {src_h[159:0], src_prev};
            if (ev_armed && !src_frz && dbg_pc[31:12] == 20'h8C00D) begin src_frz <= 1'b1; src_h <= {src_h[127:0], src_prev, dbg_pc}; end
        end
        if (!core_rst_n) begin src_h <= '0; src_frz <= 1'b0; src_prev <= '0; end
    end
    assign dbg_h = src_h;
`elsif EV_PC
    // macro EV_PC: a profile of the program counter: {the instructions retired (32), the PC sampled at every 2^22 retirements, the newest in the low word (5 samples)}
    logic [31:0]  pc_cnt;
    logic [159:0] pc_smp;
    always_ff @(posedge clk) begin
        if (ret_n) begin
            pc_cnt <= pc_cnt + 32'd1;
            if (pc_cnt[21:0] == 22'd0) pc_smp <= {pc_smp[127:0], dbg_pc};
        end
        if (!core_rst_n) begin pc_cnt <= '0; pc_smp <= '0; end
    end
    assign dbg_h = {pc_cnt, pc_smp};
`elsif EV_HANG
    // macro EV_HANG: where the CPU stopped: {the PC now (32), the issue/FPU state dbg_st (32), the retiring cycles (32), the interrupt pending/mask bits dbg_ic (32),
    // the cycles since the last retirement (32, saturating), the PC of the last retirement (32)}
    logic [31:0] hg_cnt, hg_idle, hg_last;
    always_ff @(posedge clk) begin
        if (ret_n != 2'd0) begin hg_cnt <= hg_cnt + 32'd1; hg_idle <= '0; hg_last <= dbg_pc; end
        else if (hg_idle != 32'hFFFFFFFF) hg_idle <= hg_idle + 32'd1;
        if (!core_rst_n) begin hg_cnt <= '0; hg_idle <= '0; hg_last <= '0; end
    end
    assign dbg_h = {dbg_pc, dbg_st, hg_cnt, dbg_ic[31:0], hg_idle, hg_last};
`elsif EV_JMP
    // macro EV_JMP: the last three jumps (the PC changed by more than one instruction pair): {from, to} each, the newest first
    logic [31:0]  jm_prev;
    logic [191:0] jm_h;
    wire  [31:0]  jm_d = dbg_pc - jm_prev;
    always_ff @(posedge clk) begin
        if (ret_n != 2'd0) begin
            jm_prev <= dbg_pc;
            if (jm_d > 32'd6) jm_h <= {jm_prev, dbg_pc, jm_h[191:64]};
        end
        if (!core_rst_n) begin jm_prev <= '0; jm_h <= '0; end
    end
    assign dbg_h = jm_h;
`elsif EV_RUN
    // macro EV_RUN: {the PC now (32), the retiring cycles (30) with the sleep flag on top (bit 31), the cycles since the last retirement (32, saturating), the PC sampled every
    // 2^24 retiring cycles, three samples, the newest in the low word}
    logic [29:0] rn_cnt;
    logic [31:0] rn_idle;
    logic [95:0] rn_smp;
    always_ff @(posedge clk) begin
        if (ret_n != 2'd0) begin
            rn_cnt <= rn_cnt + 30'd1; rn_idle <= '0;
            if (rn_cnt[23:0] == 24'd0) rn_smp <= {rn_smp[63:0], dbg_pc};
        end else if (rn_idle != 32'hFFFFFFFF) rn_idle <= rn_idle + 32'd1;
        if (!core_rst_n) begin rn_cnt <= '0; rn_idle <= '0; rn_smp <= '0; end
    end
    assign dbg_h = {dbg_pc, sleeping, 1'b0, rn_cnt, rn_idle, rn_smp};
`elsif EV_IRQ
    // macro EV_IRQ: Holly's interrupts as the CPU sees them: {ISTNRM now, ISTNRM bits ever set, the level 2, 4 and 6 normal masks (each 22 bits, in the low bits of a word),
    // the IRL level now (4) and ISTEXT (4) and the number of IRL requests (24)}
    logic [21:0] ir_ever; logic [23:0] ir_cnt; logic ir_q;
    always_ff @(posedge clk) begin
        ir_ever <= ir_ever | dbg_istnrm[21:0];
        ir_q <= |dbg_ic[3:0];
        if (|dbg_ic[3:0] && !ir_q && ir_cnt != 24'hFFFFFF) ir_cnt <= ir_cnt + 24'd1;
        if (!core_rst_n) begin ir_ever <= '0; ir_cnt <= '0; ir_q <= 1'b0; end
    end
    assign dbg_h = {10'd0, dbg_istnrm[21:0], 10'd0, ir_ever, 10'd0, dbg_ic[73:52], 10'd0, dbg_ic[51:30], 10'd0, dbg_ic[29:8], dbg_ic[3:0], dbg_ic[7:4], ir_cnt};
`elsif EV_GD
    // macro EV_GD: the drive (dc_g1): the last CD_READ's {FAD, count}; Holly's ISTEXT (4), the IRL level (4) and ISTNRM now (22, in the low bits); then the drive's command
    // state, status, error, interrupt reason; its DMA flags and GDLEND; the last packet's bytes 0..3 and the DMA length
    assign dbg_h = {g1_x[191:160], dbg_ic[7:4], dbg_ic[3:0], 2'd0, dbg_istnrm[21:0], g1_x[127:0]};
`elsif EV_CNT
    // macro EV_CNT (a diagnostic of Sonic Adventure's wait loop): how many times the head of the instruction queue entered each of six addresses (edges, 32 bits each):
    // 8c651bd8 (the V-blank handler's acknowledge and tick), 8c651f08 (the busy flag cleared), 8c641f60 (the flag set), 8c642050 (the wait loop's poll),
    // 8c642080 (its exit), 8c652352 (the most frequent acknowledge)
    logic [31:0] cn [6];
    logic [5:0]  cn_q;
    wire  [5:0]  cn_m = {dbg_pc == 32'h8c652352, dbg_pc == 32'h8c642080, dbg_pc == 32'h8c642050, dbg_pc == 32'h8c641f60, dbg_pc == 32'h8c651f08, dbg_pc == 32'h8c651bd8};
    always_ff @(posedge clk) begin
        cn_q <= cn_m;
        for (int i = 0; i < 6; i++) if (cn_m[i] && !cn_q[i] && cn[i] != 32'hFFFFFFFF) cn[i] <= cn[i] + 32'd1;
        if (!core_rst_n) begin for (int i = 0; i < 6; i++) cn[i] <= '0; cn_q <= '0; end
    end
    assign dbg_h = {cn[5], cn[4], cn[3], cn[2], cn[1], cn[0]};
`elsif EV_GR
    // macro EV_GR: the last six different reads of the drive's registers (dc_g1), the newest in the low word: {0, address bits 11:2 (10), the word's low 16 bits}
    assign dbg_h = g1_r;
`elsif EV_PVR
    // macro EV_PVR: the last value written to FB_R_CTRL, FB_R_SIZE, FB_R_SOF1, SPG_CONTROL, VO_CONTROL and SPG_LOAD (in that order, one per word)
    assign dbg_h = pv_x;
`elsif EV_GE
    // macro EV_GE: per read of the drive, are its two interrupts raised and acknowledged? Edge counters (16 bits, saturating): {ISTNRM bit 14 (GD-DMA end) set, cleared},
    // {ISTEXT bit 0 (the drive's command interrupt) set, cleared}, {CD_READs taken, packets taken}, {the last CD_READ's FAD, count}, {ISTEXT, IRL level, ISTNRM now},
    // {the drive's state, status, error, interrupt reason}
    logic [15:0] ge_r14, ge_f14, ge_re0, ge_fe0; logic ge_q14, ge_qe0;
    always_ff @(posedge clk) begin
        ge_q14 <= dbg_istnrm[14]; ge_qe0 <= dbg_ic[4];
        if (dbg_istnrm[14] && !ge_q14 && ge_r14 != 16'hFFFF) ge_r14 <= ge_r14 + 16'd1;
        if (!dbg_istnrm[14] && ge_q14 && ge_f14 != 16'hFFFF) ge_f14 <= ge_f14 + 16'd1;
        if (dbg_ic[4] && !ge_qe0 && ge_re0 != 16'hFFFF) ge_re0 <= ge_re0 + 16'd1;
        if (!dbg_ic[4] && ge_qe0 && ge_fe0 != 16'hFFFF) ge_fe0 <= ge_fe0 + 16'd1;
        if (!core_rst_n) begin ge_r14 <= '0; ge_f14 <= '0; ge_re0 <= '0; ge_fe0 <= '0; ge_q14 <= 1'b0; ge_qe0 <= 1'b0; end
    end
    assign dbg_h = {ge_r14, ge_f14, ge_re0, ge_fe0, g1_x[159:128], g1_x[191:160], dbg_ic[7:4], dbg_ic[3:0], 2'd0, dbg_istnrm[21:0], g1_x[127:96]};
`elsif EV_GQ
    // macro EV_GQ: the last six disc requests of the drive {FAD (24), 0, count (7)}, the newest in the low word
    assign dbg_h = g1_q6;
`elsif EV_GS
    // macro EV_GS: the sums of the 32-bit words written to main RAM by the last six GD-DMA transfers, the newest in the low word (dc_g1)
    assign dbg_h = g1_ds;
`elsif EV_MV
    // macro EV_MV (Sonic Adventure's movie library, loaded at 0x0CEB0000): instructions retired in 0x8CEB0000-0x8CEBFFFF, 0x8CEC0000-0x8CECFFFF, 0x8CED0000-0x8CEDFFFF and
    // 0x8CEE0000-0x8CEFFFFF (32 bits each), then the entries to 0x8CEB0000 (16 bits) and the PC now (the low word)
    logic [31:0] mv_b, mv_c, mv_d, mv_e;
    logic [15:0] mv_ent; logic mv_q;
    wire  [15:0] mv_hi = dbg_pc[31:16];
    always_ff @(posedge clk) begin
        mv_q <= dbg_pc == 32'h8ceb0000;
        if (ret_n != 2'd0) begin
            if (mv_hi == 16'h8ceb) mv_b <= mv_b + 32'd1;
            if (mv_hi == 16'h8cec) mv_c <= mv_c + 32'd1;
            if (mv_hi == 16'h8ced) mv_d <= mv_d + 32'd1;
            if (mv_hi == 16'h8cee || mv_hi == 16'h8cef) mv_e <= mv_e + 32'd1;
        end
        if (dbg_pc == 32'h8ceb0000 && !mv_q && mv_ent != 16'hFFFF) mv_ent <= mv_ent + 16'd1;
        if (!core_rst_n) begin mv_b <= '0; mv_c <= '0; mv_d <= '0; mv_e <= '0; mv_ent <= '0; mv_q <= 1'b0; end
    end
    assign dbg_h = {mv_b, mv_c, mv_d, mv_e, 16'd0, mv_ent, dbg_pc};
`elsif EV_RTC
    // macro EV_RTC: the sound stub's real-time clock: {the clock now, the value the host last loaded into it, CPU reads (16), writes (8), loads (8)}
    assign dbg_h = {dbg_rt, 96'd0};
`elsif EV_FLASH
    // macro EV_FLASH: what the CPU gets from the flash image (0x00200000..): its first three reads in the system partition (0x1C000..0x1CFFF), each as
    // {64-bit word address (14 bits), the half (1), the word (32)}, then the count of the flash reads and of the writes to it (16 bits each)
    logic [13:0]  fl_a;
    logic         fl_h, fl_w, fl_first;
    logic [46:0]  fl_e [3];
    logic [1:0]   fl_n;
    logic         fl_s;
    logic [15:0]  fl_rc, fl_wc;
    always_ff @(posedge clk) begin
        if (ext_rd_req && ext_rd_ready && rd_flash) begin fl_a <= ext_rd_addr[16:3]; fl_h <= ext_rd_a2; fl_w <= 1'b1; fl_first <= 1'b1; if (fl_rc != 16'hFFFF) fl_rc <= fl_rc + 16'd1; end
        if (fl_w && ext_rd_valid && xs == X_IMG && fl_first) begin
            fl_first <= 1'b0; fl_w <= 1'b0;
            // the first two reads of the factory's sector (0x1A000-0x1BFFF, never erased: 'Dreamcast' there if the image was loaded) and the first of the system one (0x1C000-0x1FFFF)
            if (fl_a[13:10] == 4'b1101 && fl_n < 2'd2) begin fl_e[fl_n] <= {fl_a, fl_h, fl_h ? ext_rd_data[63:32] : ext_rd_data[31:0]}; fl_n <= fl_n + 2'd1; end
            else if (fl_a[13:11] == 3'b111 && !fl_s) begin fl_e[2] <= {fl_a, fl_h, fl_h ? ext_rd_data[63:32] : ext_rd_data[31:0]}; fl_s <= 1'b1; end
        end
        if (ext_wr_req && ext_wr_ready && wr_flash && fl_wc != 16'hFFFF) fl_wc <= fl_wc + 16'd1;
        if (!core_rst_n) begin fl_n <= '0; fl_s <= 1'b0; fl_rc <= '0; fl_wc <= '0; fl_w <= 1'b0; for (int i = 0; i < 3; i++) fl_e[i] <= '0; end
    end
    assign dbg_h = {fl_e[0], fl_e[1], fl_e[2], fl_rc, fl_wc, 19'd0};
`elsif EV_IML4
    logic [21:0]  m4_q;
    logic [191:0] m4_h;
    always_ff @(posedge clk) begin
        m4_q <= dbg_ic[51:30];
        if (dbg_ic[51:30] != m4_q) m4_h <= {m4_h[159:0], dbg_ic[51:30], dbg_pc[11:2]};
        if (!core_rst_n) begin m4_h <= '0; m4_q <= '0; end
    end
    assign dbg_h = m4_h;
`else
    assign dbg_h = g1_h;
`endif
endmodule
`default_nettype wire
