// gpu_top: the PowerVR2 as far as it is built, with the ports it will keep (docs/gpu.md 11). One 100 MHz clock.
//
//   Register port   Holly's PVR registers (0x005F8000-0x005F9FFF; reg_addr = the byte offset's bits 12:2): 32-bit
//                   reads and writes, the read data one clock after reg_re. 0x000-0x7FF read back what was written
//                   (ID and REVISION are constants, SYNC_STATUS is live); 0x1000-0x1FFF is the palette RAM.
//   TA port         the TA FIFO area (0x10000000-0x11FFFFFF): bursts of 64-bit beats, ta_last on the last beat.
//                   ** Until the TA is built ** a burst on ta_area 3 is one ISP command in the interim format below;
//                   the other areas are taken and dropped.
//   Video memory    a read channel and a write channel like sh4_top's bus (docs/cpu.md 3.6): 8-byte-aligned addresses
//                   of the 8 MiB (64-bit view), bursts of four beats; one beat per vm_*_ready.
//   Interrupts      one-clock pulses: render done, the five list ends (zero until the TA exists), V-blank in and out,
//                   H-blank.
//   Video           pixel enable (a pixel every four clocks), syncs, display enable, RGB888.
//
// Inside: the registers, the interim command decoder, the ISP (isp_tile), a tile sequencer that reads each finished
// pass's tags and shades them flat (until the TSP front end is built: the colour is the tag's low 24 bits, opaque, or
// with alpha 0x80 blended source-alpha over the tile for a translucent layer; the background is BGPLANE_CFG's low 24
// bits), the TSP back end (tsp_shade), the write-back of each finished tile to RENDER_ADDR with RENDER_MODULO in the
// format of FB_CFG_2 (888 packed is written as 0888), and the sync generator (the picture is the border colour until
// the frame-buffer read-out is built).
//
// Interim ISP command (ta_area 3), bits of the burst's beats {beat5 .. beat0}:
//   [1:0] op (0 TILE, 1 PASS, 2 TRI, 3 END)  [2] END: last pass of the tile  [3] END: last tile of the render
//   [9:4] tile x  [14:10] tile y  [15] translucent  [16] first layer  [47:17] background depth
//   [67:48] x0 [87:68] y0 [107:88] x1 [127:108] y1 [147:128] x2 [167:148] y2  [170:168] bias  [178:171] ze
//   [210:179] z0  [244:211] dzx  [278:245] dzy  [302:279] tag  [305:303] compare mode  [306] depth write disable
module gpu_top #(
    parameter int L        = 4,
    parameter bit AUTOSORT = 1'b1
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
    output logic [22:3] vm_rd_addr,
    output logic        vm_rd_burst,
    input  logic        vm_rd_ready,
    input  logic        vm_rd_valid,
    input  logic [63:0] vm_rd_data,
    input  logic        vm_rd_last,
    // ---- video memory: write channel
    output logic        vm_wr_req,
    output logic [22:3] vm_wr_addr,
    output logic [63:0] vm_wr_data,
    output logic [7:0]  vm_wr_be,
    output logic        vm_wr_burst,
    output logic        vm_wr_last,
    input  logic        vm_wr_ready,
    // ---- interrupts
    output logic        irq_render_done,
    output logic [4:0]  irq_list_end,
    output logic        irq_vblank_in,
    output logic        irq_vblank_out,
    output logic        irq_hblank,
    // ---- video
    output logic        vid_ce,
    output logic        vid_hs,
    output logic        vid_vs,
    output logic        vid_de,
    output logic [23:0] vid_rgb
);
    localparam int AW = $clog2(1024 / L);
    localparam int LG = $clog2(L);

    // =====================================================================================================
    // Registers
    // =====================================================================================================
    logic [31:0] r_fbw_ctrl, r_fbw_mod, r_fbw_sof, r_bg_z, r_bg_cfg, r_fog_col, r_pt_ref, r_border;
    logic [31:0] r_hpos, r_vpos, r_hblank, r_load, r_vblank, r_tctl, r_toff;
    logic [31:0] reg_q, pal_q;
    logic        rd_pal, rd_id, rd_rev, rd_sync;
    logic [31:0] sync_status;
    wire  pal_sel = reg_addr[10];
    gpu_sdpram #(.W(32), .D(512))  u_regram (.clk, .we(reg_we && !pal_sel), .wa(reg_addr[8:0]), .wd(reg_wdata),
                                             .ra(reg_addr[8:0]), .q(reg_q));
    gpu_sdpram #(.W(32), .D(1024)) u_pal    (.clk, .we(reg_we && pal_sel), .wa(reg_addr[9:0]), .wd(reg_wdata),
                                             .ra(reg_addr[9:0]), .q(pal_q));
    always_ff @(posedge clk) begin
        rd_pal <= pal_sel; rd_id <= reg_addr == 11'h000; rd_rev <= reg_addr == 11'h001; rd_sync <= reg_addr == 11'h043;
        if (rst) begin
            r_fbw_ctrl <= '0; r_fbw_mod <= '0; r_fbw_sof <= '0; r_bg_z <= '0; r_bg_cfg <= '0; r_fog_col <= '0; r_pt_ref <= '0;
            r_border <= '0; r_hpos <= '0; r_vpos <= '0; r_hblank <= '0; r_load <= '0; r_vblank <= '0; r_tctl <= '0; r_toff <= '0;
        end else if (reg_we && !pal_sel) case (reg_addr[8:0])
            9'h010: r_border   <= reg_wdata;    // 0x040 BORDER_COLOR
            9'h012: r_fbw_ctrl <= reg_wdata;    // 0x048 FB_W_CTRL (pack mode 2:0, dither 3, K value 15:8, alpha threshold 23:16)
            9'h013: r_fbw_mod  <= reg_wdata;    // 0x04C FB_W_LINESTRIDE (8-byte units)
            9'h018: r_fbw_sof  <= reg_wdata;    // 0x060 FB_W_SOF1
            9'h022: r_bg_z     <= reg_wdata;    // 0x088 ISP_BACKGND_D
            9'h023: r_bg_cfg   <= reg_wdata;    // 0x08C ISP_BACKGND_T (interim: the background colour)
            9'h02C: r_fog_col  <= reg_wdata;    // 0x0B0 FOG_COL_RAM
            9'h032: r_hpos     <= reg_wdata;    // 0x0C8 SPG_HBLANK_INT
            9'h033: r_vpos     <= reg_wdata;    // 0x0CC SPG_VBLANK_INT
            9'h035: r_hblank   <= reg_wdata;    // 0x0D4 SPG_HBLANK
            9'h036: r_load     <= reg_wdata;    // 0x0D8 SPG_LOAD
            9'h037: r_vblank   <= reg_wdata;    // 0x0DC SPG_VBLANK
            9'h047: r_pt_ref   <= reg_wdata;    // 0x11C PT_ALPHA_REF
            9'h1FE: r_tctl     <= reg_wdata;    // 0x7F8 interim shading control (until the TSP front end exists)
            9'h1FF: r_toff     <= reg_wdata;    // 0x7FC interim offset colour
            default: ;
        endcase
    end
    assign reg_rdata = rd_pal ? pal_q : rd_id ? 32'h17FD11DB : rd_rev ? 32'h0000_0011 : rd_sync ? sync_status : reg_q;

    // =====================================================================================================
    // Interim command decoder: a burst on area 3 becomes one ISP command
    // =====================================================================================================
    logic [63:0] cb [6];
    logic [2:0]  cbn;
    logic        cmd_v;
    logic [5:0]  cur_tx;
    logic [4:0]  cur_ty;
    logic        isp_ready;
    wire  [383:0] cw = {cb[5], cb[4], cb[3], cb[2], cb[1], cb[0]};
    assign ta_ready = !cmd_v;
    // what an END says about its pass, in pass order: {frame last, tile last, tile x, tile y}
    logic [12:0] endq [4];
    logic [1:0]  endq_w, endq_r;
    always_ff @(posedge clk) begin
        if (rst) begin cmd_v <= 1'b0; cbn <= '0; endq_w <= '0; end
        else begin
            if (ta_valid && ta_ready) begin
                if (ta_area == 2'd3 && cbn < 3'd6) cb[cbn] <= ta_data;
                if (ta_last) begin cbn <= '0; cmd_v <= ta_area == 2'd3; end
                else cbn <= cbn + 1'b1;
                if (cbn == 3'd0) for (int j = 1; j < 6; j++) cb[j] <= '0;
            end
            if (cmd_v && isp_ready) begin
                cmd_v <= 1'b0;
                if (cw[1:0] == 2'd0) begin cur_tx <= cw[9:4]; cur_ty <= cw[14:10]; end
                if (cw[1:0] == 2'd3) begin endq[endq_w] <= {cw[3], cw[2], cur_tx, cur_ty}; endq_w <= endq_w + 1'b1; end
            end
        end
    end

    // =====================================================================================================
    // ISP
    // =====================================================================================================
    logic        done_valid, done_set, done_trans, done_more, isp_idle;
    logic        tsp_set, tsp_release, tsp_release_set;
    logic [AW-1:0] tsp_addr;
    logic [L*24-1:0] tsp_tag;
    logic [L-1:0] tsp_hit;
    isp_tile #(.L(L), .AUTOSORT(AUTOSORT)) u_isp (
        .clk, .rst, .in_valid(cmd_v), .in_ready(isp_ready), .in_op(cw[1:0]), .in_tx(cw[9:4]), .in_ty(cw[14:10]),
        .in_bgz(cw[47:17]), .in_trans(cw[15]), .in_first(cw[16]),
        .in_x0(cw[67:48]), .in_y0(cw[87:68]), .in_x1(cw[107:88]), .in_y1(cw[127:108]), .in_x2(cw[147:128]), .in_y2(cw[167:148]),
        .in_bias(cw[170:168]), .in_ze(cw[178:171]), .in_z0(cw[210:179]), .in_dzx(cw[244:211]), .in_dzy(cw[278:245]),
        .in_tag(cw[302:279]), .in_cmp(cw[305:303]), .in_zwd(cw[306]),
        .done_valid, .done_set, .done_trans, .done_more,
        .tsp_set, .tsp_addr, .tsp_tag, .tsp_hit, .tsp_release, .tsp_release_set, .idle(isp_idle));

    // =====================================================================================================
    // Tile sequencer: each finished pass's tags, L pixels a read, shaded one pixel a clock
    // =====================================================================================================
    // passes waiting to be shaded (at most two: the ISP has two tag sets)
    logic        pq_v [2];
    logic        pq_set [2], pq_trans [2];
    logic [12:0] pq_end [2];
    logic        pq_r;
    // the pass being read
    logic        sh_v, sh_trans, sh_set, rel_sent;
    logic [12:0] sh_end;
    logic [AW-1:0] sh_addr;
    logic        sh_rd_done;
    logic        rd_v1, rd_v2;                  // reads in flight (two clocks)
    logic [AW-1:0] rd_a1, rd_a2;
    // tag words read, waiting to be shaded (4 entries)
    logic [L*24-1:0] tw_tag [4];
    logic [L-1:0]  tw_hit [4];
    logic [AW-1:0] tw_a [4];
    logic [2:0]  tw_n;
    logic [1:0]  tw_w, tw_r;
    logic [LG-1:0] lane;
    logic        cbuf;                          // the colour buffer of the tile being shaded
    logic        tsp_in_v, tsp_in_ready, tsp_idle;
    logic        tile_end;                      // the tile's last pass is out: write it back when the TSP is empty
    logic        wbr_v;                         // the write-back is reading a buffer
    logic        wb_busy [2];
    logic        wb_start, wb_sel, wbr_buf;
    logic [12:0] wb_end;
    logic [9:0]  pix_idx;
    logic [31:0] pix_col;
    logic        pix_trans;
    // interim shading (until the TSP front end exists), so that every path of the TSP back end is used: four "texels"
    // made from the colour c, the filter fractions from the pixel's place, the fog factor from c, the instruction, the
    // blend factors and the rest from r_tctl:
    //   [1:0] instruction [2] texture on [3] ignore texture alpha [4] offset colour on [5] fog on [18] alpha test
    //   [8:6] opaque source factor ^ 1   [11:9] opaque destination factor   [14:12] translucent source factor ^ 4
    //   [17:15] translucent destination factor ^ 5      (all zero: flat colour, one/zero, source alpha / inverse)
    wire [23:0] pc  = pix_col[23:0];
    wire [31:0] t00 = {8'hFF, pc};
    wire [31:0] t10 = {8'hC0, pc[15:0], pc[23:16]};
    wire [31:0] t01 = {8'h40, ~pc};
    wire [31:0] t11 = {pc[23:16], pc[7:0], pc[15:8], pc[23:16]};

    wire [2:0] inflight = {2'b0, rd_v1} + {2'b0, rd_v2};
    wire can_read = sh_v && !sh_rd_done && (tw_n + inflight) < 3'd4;
    wire pix_go   = tw_n != 0 && (!tsp_in_v || tsp_in_ready);
    wire tw_pop   = pix_go && lane == LG'(L - 1);
    assign tsp_set  = sh_set;
    assign tsp_addr = sh_addr;
    wire  [23:0] lane_tag = tw_tag[tw_r][lane*24 +: 24];
    wire         lane_hit = tw_hit[tw_r][lane];

    always_ff @(posedge clk) begin
        tsp_release <= 1'b0; wb_start <= 1'b0;
        if (rst) begin
            pq_v[0] <= 1'b0; pq_v[1] <= 1'b0; pq_r <= 1'b0; sh_v <= 1'b0; endq_r <= '0; tw_n <= '0; tw_w <= '0; tw_r <= '0;
            lane <= '0; cbuf <= 1'b0; rd_v1 <= 1'b0; rd_v2 <= 1'b0; tile_end <= 1'b0; tsp_in_v <= 1'b0; rel_sent <= 1'b0;
        end else begin
            if (done_valid) begin
                logic wsel; wsel = pq_v[pq_r] ? ~pq_r : pq_r;
                pq_v[wsel] <= 1'b1; pq_set[wsel] <= done_set; pq_trans[wsel] <= done_trans; pq_end[wsel] <= endq[endq_r];
                endq_r <= endq_r + 1'b1;
            end
            // the oldest pass starts when nothing is read; a new tile waits for its colour buffer's write-back
            if (!sh_v && pq_v[pq_r] && !tile_end && !wb_start && !wb_busy[cbuf]) begin
                sh_v <= 1'b1; sh_set <= pq_set[pq_r]; sh_trans <= pq_trans[pq_r]; sh_end <= pq_end[pq_r];
                sh_addr <= '0; sh_rd_done <= 1'b0; rel_sent <= 1'b0; pq_v[pq_r] <= 1'b0; pq_r <= ~pq_r;
            end
            rd_v1 <= can_read; rd_a1 <= sh_addr; rd_v2 <= rd_v1; rd_a2 <= rd_a1;
            if (can_read) begin
                sh_addr <= sh_addr + 1'b1;
                if (sh_addr == AW'((1024 / L) - 1)) sh_rd_done <= 1'b1;
            end
            if (rd_v2) begin tw_tag[tw_w] <= tsp_tag; tw_hit[tw_w] <= tsp_hit; tw_a[tw_w] <= rd_a2; tw_w <= tw_w + 1'b1; end
            tw_n <= tw_n + (rd_v2 ? 3'd1 : 3'd0) - (tw_pop ? 3'd1 : 3'd0);
            if (tw_pop) tw_r <= tw_r + 1'b1;
            if (pix_go) lane <= lane + 1'b1;
            // all of the set read: it goes back to the ISP; all of its pixels offered: the pass is over
            if (sh_v && sh_rd_done && !rd_v1 && !rd_v2 && !rel_sent) begin
                tsp_release <= 1'b1; tsp_release_set <= sh_set; rel_sent <= 1'b1;
            end
            if (sh_v && rel_sent && tw_n == 0) begin
                sh_v <= 1'b0;
                if (sh_end[11]) tile_end <= 1'b1;
            end
            if (tile_end && !tsp_in_v && tsp_idle && !wbr_v && !wb_start) begin
                tile_end <= 1'b0; wb_start <= 1'b1; wb_end <= sh_end; wb_sel <= cbuf; cbuf <= ~cbuf;
            end
            // the pixel offered to the TSP back end (opaque: every pixel, the background where there is no tag;
            // translucent: the layer's pixels only)
            if (!tsp_in_v || tsp_in_ready) begin
                tsp_in_v  <= tw_n != 0 && (!sh_trans || lane_hit);
                pix_idx   <= {tw_a[tw_r][AW-1 -: 5], tw_a[tw_r][AW-6:0], lane};
                pix_col   <= sh_trans ? {8'h80, lane_tag} : {8'hFF, lane_hit ? lane_tag : r_bg_cfg[23:0]};
                pix_trans <= sh_trans;
            end
        end
    end

    // =====================================================================================================
    // TSP back end
    // =====================================================================================================
    logic        wb_valid, wo_valid;
    logic [9:0]  wb_pix, wo_pix;
    logic [31:0] wo_data;
    tsp_shade u_tsp (
        .clk, .rst, .in_valid(tsp_in_v), .in_ready(tsp_in_ready), .in_buf(cbuf), .in_pix(pix_idx),
        .in_t00(t00), .in_t10(t10), .in_t01(t01), .in_t11(t11), .in_fu({pix_idx[4:0], 3'd0}), .in_fv({pix_idx[9:5], 3'd0}),
        .in_base(pix_col), .in_off(r_toff), .in_fogf(pc[23:16] ^ pc[7:0]), .in_tex(r_tctl[2]), .in_inst(r_tctl[1:0]),
        .in_ita(r_tctl[3]), .in_ua(1'b1), .in_offs(r_tctl[4]), .in_fog(r_tctl[5]),
        .in_sf(pix_trans ? r_tctl[14:12] ^ 3'd4 : r_tctl[8:6] ^ 3'd1), .in_df(pix_trans ? r_tctl[17:15] ^ 3'd5 : r_tctl[11:9]),
        .in_at(r_tctl[18]),
        .fog_col(r_fog_col[23:0]), .at_ref(r_pt_ref[7:0]),
        .wb_valid, .wb_buf(wbr_buf), .wb_pix, .wb_mode(r_fbw_ctrl[2:0] == 3'd4 ? 3'd5 : r_fbw_ctrl[2:0]),
        .wb_dither(r_fbw_ctrl[3]), .wb_athr(r_fbw_ctrl[23:16]), .wb_k(r_fbw_ctrl[15]), .wo_valid, .wo_pix, .wo_data,
        .idle(tsp_idle));

    // =====================================================================================================
    // Write-back: a finished tile, a pixel a clock, packed into 64-bit beats (four 16-bit or two 32-bit pixels), in a
    // 16-beat queue (block RAM), then to video memory in bursts of four beats
    // =====================================================================================================
    logic [10:0] wbr_n;                         // pixels read
    logic [5:0]  wb_tx;
    logic [4:0]  wb_ty;
    logic        wb_frame;
    wire         wb32 = r_fbw_ctrl[2:0] >= 3'd4;
    wire [1:0]   ppb  = wb32 ? 2'd1 : 2'd3;    // pixels a beat, less one
    logic [47:0] acc;
    logic [1:0]  accn;
    logic [3:0]  bq_w, bq_r;
    logic [4:0]  bq_n, bq_cred, bq_avail;       // entries; beats promised to pixels being read; entries readable
    logic        bq_we, bq_we1;
    logic [63:0] bq_wd, bq_q;
    logic [9:0]  bt_n;                          // beats of the tile written
    wire  pop = vm_wr_req && vm_wr_ready;
    gpu_sdpram #(.W(64), .D(16)) u_bq (.clk, .we(bq_we), .wa(bq_w), .wd(bq_wd), .ra(pop ? bq_r + 1'b1 : bq_r), .q(bq_q));
    wire rd_ok = wbr_v && !wbr_n[10] && (bq_n + bq_cred) < 5'd12;
    wire new_beat = rd_ok && (wb32 ? !wbr_n[0] : wbr_n[1:0] == 2'd0);
    assign wb_valid = rd_ok;
    assign wb_pix   = wbr_n[9:0];

    always_ff @(posedge clk) begin
        bq_we <= 1'b0; irq_render_done <= 1'b0; bq_we1 <= bq_we;
        if (rst) begin
            wbr_v <= 1'b0; wb_busy[0] <= 1'b0; wb_busy[1] <= 1'b0; accn <= '0; bq_w <= '0; bq_r <= '0; bq_n <= '0;
            bq_cred <= '0; bq_avail <= '0; bt_n <= '0;
        end else begin
            if (wb_start) begin
                wbr_v <= 1'b1; wbr_n <= '0; wb_busy[wb_sel] <= 1'b1; wbr_buf <= wb_sel;
                wb_tx <= wb_end[10:5]; wb_ty <= wb_end[4:0]; wb_frame <= wb_end[12]; bt_n <= '0;
            end
            if (rd_ok) wbr_n <= wbr_n + 1'b1;
            if (wo_valid) begin
                if (accn == ppb) begin
                    accn <= '0; bq_we <= 1'b1;
                    bq_wd <= wb32 ? {wo_data, acc[31:0]} : {wo_data[15:0], acc[47:0]};
                end else begin
                    accn <= accn + 1'b1;
                    if (wb32) acc[31:0] <= wo_data; else acc[accn*16 +: 16] <= wo_data[15:0];
                end
            end
            bq_cred <= bq_cred + (new_beat ? 5'd1 : 5'd0) - (bq_we ? 5'd1 : 5'd0);
            if (bq_we) bq_w <= bq_w + 1'b1;
            bq_n <= bq_n + (bq_we ? 5'd1 : 5'd0) - (pop ? 5'd1 : 5'd0);
            // a beat is readable from the queue's RAM the second clock after it was written
            bq_avail <= bq_avail + (bq_we1 ? 5'd1 : 5'd0) - (pop ? 5'd1 : 5'd0);
            if (pop) begin
                bq_r <= bq_r + 1'b1; bt_n <= bt_n + 1'b1;
                if (bt_n == (wb32 ? 10'd511 : 10'd255)) begin
                    wbr_v <= 1'b0; wb_busy[wbr_buf] <= 1'b0;
                    if (wb_frame) irq_render_done <= 1'b1;
                end
            end
        end
    end
    // the address of the beat at the head: the tile's first row computed when the write-back starts (the first beat
    // comes out many clocks later), then stepped: 8 bytes a beat, the line stride at the end of a row
    wire [3:0]  bt_col = wb32 ? bt_n[3:0] : {1'b0, bt_n[2:0]};
    wire        row_end = wb32 ? bt_col == 4'd15 : bt_col == 4'd7;
    wire [22:0] stride  = 23'({r_fbw_mod[8:0], 3'b0});
    logic [22:0] ty_off, row_a, wa;
    logic        wb_s1, wb_s2;
    always_ff @(posedge clk) begin
        wb_s1 <= wb_start; wb_s2 <= wb_s1;
        if (wb_s1) ty_off <= 23'({wb_ty, 5'd0}) * stride;
        if (wb_s2) begin
            row_a <= r_fbw_sof[22:0] + ty_off + (wb32 ? 23'({wb_tx, 7'b0}) : 23'({wb_tx, 6'b0}));
            wa    <= r_fbw_sof[22:0] + ty_off + (wb32 ? 23'({wb_tx, 7'b0}) : 23'({wb_tx, 6'b0}));
        end else if (pop) begin
            if (row_end) begin row_a <= row_a + stride; wa <= row_a + stride; end
            else wa <= wa + 23'd8;
        end
    end
    assign vm_wr_req   = bq_avail != 0;
    assign vm_wr_addr  = wa[22:3];
    assign vm_wr_data  = bq_q;
    assign vm_wr_be    = 8'hFF;
    assign vm_wr_burst = 1'b1;
    assign vm_wr_last  = bt_n[1:0] == 2'd3;

    // nothing is read from video memory until the object-list walker and the TSP front end are built
    assign vm_rd_req = 1'b0; assign vm_rd_addr = '0; assign vm_rd_burst = 1'b0;
    assign irq_list_end = '0;

    // =====================================================================================================
    // Sync generator: a pixel every four clocks; line and frame lengths from SPG_LOAD (800 x 525 when zero)
    // =====================================================================================================
    logic [1:0] pdiv;
    logic [9:0] hc, vc;
    wire  [9:0] hmax = r_load[9:0]   != 0 ? r_load[9:0]   : 10'd799;
    wire  [9:0] vmax = r_load[25:16] != 0 ? r_load[25:16] : 10'd524;
    wire  [9:0] hbs  = r_hblank[9:0] != 0 ? r_hblank[9:0] : 10'd640;    // H-blank start, end
    wire  [9:0] hbe  = r_hblank[25:16];
    wire  [9:0] vbs  = r_vblank[9:0] != 0 ? r_vblank[9:0] : 10'd480;
    wire  [9:0] vbe  = r_vblank[25:16];
    wire  hblank = hc >= hbs || hc < hbe;
    wire  vblank = vc >= vbs || vc < vbe;
    assign sync_status = {18'd0, vblank, hblank, 2'd0, vc};     // interim layout: line 9:0, H-blank 12, V-blank 13
    always_ff @(posedge clk) begin
        irq_vblank_in <= 1'b0; irq_vblank_out <= 1'b0; irq_hblank <= 1'b0; vid_ce <= 1'b0;
        if (rst) begin pdiv <= '0; hc <= '0; vc <= '0; end
        else begin
            pdiv <= pdiv + 1'b1;
            if (pdiv == 2'd3) begin
                vid_ce <= 1'b1;
                hc <= (hc == hmax) ? 10'd0 : hc + 1'b1;
                if (hc == hmax) vc <= (vc == vmax) ? 10'd0 : vc + 1'b1;
                if (hc == 10'd0 && vc == r_vpos[9:0])   irq_vblank_in  <= 1'b1;
                if (hc == 10'd0 && vc == r_vpos[25:16]) irq_vblank_out <= 1'b1;
                if (hc == r_hpos[9:0]) irq_hblank <= 1'b1;
                vid_hs  <= hc >= hbs + 10'd16 && hc < hbs + 10'd112;
                vid_vs  <= vc >= vbs + 10'd10 && vc < vbs + 10'd12;
                vid_de  <= !hblank && !vblank;
                vid_rgb <= r_border[23:0];
            end
        end
    end
endmodule
