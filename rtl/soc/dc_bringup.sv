// dc_bringup.sv : a small console-less core for the first run on the Pocket (docs/apf.md): it uses what the board has never
// carried -- the PLLs, the SDRAM's clock phase, the two PSRAMs' calibration, the bridge's loading of the boot ROM, the video
// and sound outputs, the controller -- and shows the result on the screen as squares, so that a capture of the picture is the
// report. The memory controllers and the loader are the ones of dc_pocket; the console (CPU, GPU, AICA) is not in it.
//
//   dc_bringup_core   the test engine, the picture and the tone; behind abstract memory ports (verified in simulation:
//                     sim/mem/tb_bringup.cpp)
//   dc_bringup        dc_pocket's ports and wiring with the engine in place of dc_sys
//
// The picture (640 x 480, squares of 32 x 32 pixels, 20 columns, 15 rows; grey = not yet, green = good, red = bad, white = 1):
//   row 0  columns: 0 PLLs (always green), 1 SDRAM ready, 2 PSRAMs ready, 3 slots loaded, 4 boot ROM read back (green = its hash is
//          the expected one, red = it is not), 5-8 a pass of the SDRAM main RAM / aux / sound RAM / PSRAM done (green) or hung (red),
//          9-12 the same four: any error seen (red)
//   rows 2-5   the boot ROM's 64-bit hash (rotate-xor over its 64-bit beats), 16 squares a row, most significant first, from column 2
//   row 1      the loader's count of beats written (16 bits, the low ones); row 6 the top level's debug word (the audio FIFO's fill, 12 bits, and 4 slow bits counting the 48 kHz samples)
//   row 7      error count of the main RAM (client A), 16 bits; row 8 the aux space (client B), row 9 the sound RAM, row 10 the PSRAMs
//   row 11     passes done (8 bits each) of main RAM, aux, sound RAM, PSRAM: columns 2-9, 10-17 (the first two) -- row 12 the last two
//   row 13     the controller's 16 buttons; row 14 the two triggers (8 bits each: columns 2-9, 10-17)
// A 441 Hz square tone comes out as a sample every 2267 clocks (44.1 kHz).
`default_nettype none
module dc_bringup_core #(
    parameter logic [63:0] BIOS_HASH = 64'h0,       // the expected hash of the boot ROM (tools/bringup_hash.py)
    parameter int          HANG      = 1 << 21,     // clocks without an answer before a region counts as hung
    parameter int          N_PS      = 1 << 20,     // beats tested in the PSRAMs (8 MiB)
    parameter int          N_A       = 1 << 21,     // in the main RAM (16 MiB)
    parameter int          N_B       = 1 << 20,     // in the aux space (the upper 8 MiB)
    parameter int          N_S       = 1 << 20,     // 16-bit words of the sound RAM (2 MiB)
    parameter int          N_ROM     = 1 << 18      // beats of the boot ROM (2 MiB)
) (
    input  wire         clk,
    input  wire         rst,
    input  wire         run,                    // the loader is idle and every slot is loaded: the tests start
    input  wire         sdram_ready, vm_ready, slots_done,
    input  wire  [15:0] ld_cnt,                 // the loader's beats written to the memory (low 16 bits)
    input  wire  [15:0] dbg_in,                 // shown on row 6 (the top level's: the audio FIFO's fill and a slow count of the 48 kHz samples)
    // main RAM (client A of dc_sdram)
    output logic        a_rd_req,
    output logic [23:3] a_rd_addr,
    input  wire         a_rd_ready, a_rd_valid,
    input  wire  [63:0] a_rd_data,
    output logic        a_wr_req,
    output logic [23:3] a_wr_addr,
    output logic [63:0] a_wr_data,
    input  wire         a_wr_ready,
    // aux space (client B)
    output logic        b_rd_req,
    output logic [23:3] b_rd_addr,
    input  wire         b_rd_ready, b_rd_valid,
    input  wire  [63:0] b_rd_data,
    output logic        b_wr_req,
    output logic [23:3] b_wr_addr,
    output logic [63:0] b_wr_data,
    input  wire         b_wr_ready,
    // sound RAM
    output logic        snd_req,
    output logic        snd_we,
    output logic [19:0] snd_addr,
    output logic [15:0] snd_wdata,
    input  wire         snd_ack,
    input  wire  [15:0] snd_rdata,
    // video memory
    output logic        v_rd_req,
    output logic [22:3] v_rd_addr,
    input  wire         v_rd_ready, v_rd_valid,
    input  wire  [63:0] v_rd_data,
    output logic        v_wr_req,
    output logic [22:3] v_wr_addr,
    output logic [63:0] v_wr_data,
    input  wire         v_wr_ready,
    // the controller
    input  wire  [15:0] pad_btn,
    input  wire  [7:0]  pad_lt, pad_rt, pad_jx,
    // video (vid_ce: the pixel enable, 27/100 of clk) and sound
    output logic        vid_ce, vid_hs, vid_vs, vid_de,
    output logic [23:0] vid_rgb,
    output logic        aud_valid,
    output logic [15:0] aud_l, aud_r
);
    // ---------------------------------------------------------------------------------------- the pattern
    function automatic logic [63:0] pat(input logic [21:0] a, input logic [2:0] p, input logic [1:0] r);
        logic [63:0] x;
        x = {10'(p), 2'(r), 22'(a), 22'(a) ^ 22'h2AAAAA, 8'hA5} + 64'h9E3779B97F4A7C15;
        x = x ^ (x << 13); x = x ^ (x >> 7); x = x ^ (x << 17);
        case (p[1:0]) 2'd0: x = x; 2'd1: x = ~x; 2'd2: x = x ^ 64'h5555555555555555; default: x = x ^ 64'hAAAAAAAAAAAAAAAA; endcase
        return x;
    endfunction

    // ---------------------------------------------------------------------------------------- the engine
    typedef enum logic [3:0] { E_IDLE, E_ROM, E_ROMW, E_W, E_WW, E_R, E_RW, E_END } e_t;
    e_t          e;
    logic [1:0]  rg;                            // 0 main RAM, 1 aux, 2 sound RAM, 3 PSRAM
    logic [21:0] ad;
    logic [2:0]  pass;
    logic [63:0] hash, hacc, beat0;             // beat0: the first beat of the last boot ROM read
    logic [63:0] hash_dummy;                    // the ROM's hash of the last complete read, and the one being accumulated
    logic        rom_done, rom_ok;
    logic [15:0] errs [4];
    logic [7:0]  passes [4];
    logic [3:0]  hung, done_once;
    logic [21:0] hang_c;
    wire  [21:0] n_rg = rg == 2'd0 ? 22'(N_A) : rg == 2'd1 ? 22'(N_B) : rg == 2'd2 ? 22'(N_S) : 22'(N_PS);
    logic [63:0] want;                          // the pattern of the step, registered (it is stable in E_WW / E_RW: the states E_W / E_R before them take one clock)
    always_ff @(posedge clk) want <= pat(ad, pass, rg);
    logic [63:0] got;
    logic        rq_sent;                       // the request of the step has been accepted (a read waits for its data)
    wire         last = ad == n_rg - 22'd1;
    // the request of the step
    wire         rq_on = e == E_WW || e == E_RW || e == E_ROMW;
    always_comb begin
        a_rd_req = 1'b0; a_wr_req = 1'b0; b_rd_req = 1'b0; b_wr_req = 1'b0; snd_req = 1'b0; snd_we = 1'b0; v_rd_req = 1'b0; v_wr_req = 1'b0;
        a_rd_addr = ad[20:0]; a_wr_addr = ad[20:0]; b_rd_addr = e == E_ROMW ? 21'(ad[17:0]) : {1'b1, ad[19:0]}; b_wr_addr = {1'b1, ad[19:0]};
        v_rd_addr = ad[19:0]; v_wr_addr = ad[19:0]; snd_addr = ad[19:0];
        a_wr_data = want; b_wr_data = want; v_wr_data = want; snd_wdata = want[15:0];
        if (e == E_ROMW && !rq_sent) b_rd_req = 1'b1;
        if (e == E_WW && !rq_sent) case (rg)
            2'd0: a_wr_req = 1'b1;  2'd1: b_wr_req = 1'b1;  2'd2: begin snd_req = 1'b1; snd_we = 1'b1; end  default: v_wr_req = 1'b1;
        endcase
        if (e == E_RW && !rq_sent) case (rg)
            2'd0: a_rd_req = 1'b1;  2'd1: b_rd_req = 1'b1;  2'd2: snd_req = 1'b1;  default: v_rd_req = 1'b1;
        endcase
    end
    wire acc = (e == E_ROMW && b_rd_req && b_rd_ready) ||
               (e == E_WW && ((rg == 2'd0 && a_wr_req && a_wr_ready) || (rg == 2'd1 && b_wr_req && b_wr_ready) || (rg == 2'd3 && v_wr_req && v_wr_ready))) ||
               (e == E_RW && ((rg == 2'd0 && a_rd_req && a_rd_ready) || (rg == 2'd1 && b_rd_req && b_rd_ready) || (rg == 2'd3 && v_rd_req && v_rd_ready)));
    wire snd_done = e != E_IDLE && (e == E_WW || e == E_RW) && rg == 2'd2 && snd_req && snd_ack;
    wire rd_v = e == E_ROMW ? b_rd_valid : rg == 2'd0 ? a_rd_valid : rg == 2'd1 ? b_rd_valid : v_rd_valid;
    wire [63:0] rd_d = e == E_ROMW ? b_rd_data : rg == 2'd0 ? a_rd_data : rg == 2'd1 ? b_rd_data : v_rd_data;
    always_ff @(posedge clk) begin
        hang_c <= hang_c + 22'd1;
        if (acc || snd_done || rd_v) hang_c <= 22'd0;
        case (e)
            E_IDLE: if (run && sdram_ready && vm_ready) begin e <= E_ROM; ad <= '0; hacc <= '0; rq_sent <= 1'b0; end
            E_ROM: begin e <= E_ROMW; rq_sent <= 1'b0; end
            E_ROMW: begin
                if (acc) rq_sent <= 1'b1;
                if (rd_v) begin
                    if (ad == 22'd0) beat0 <= rd_d;
                    hacc <= {hacc[62:0], hacc[63]} ^ rd_d;
                    rq_sent <= 1'b0; ad <= ad + 22'd1;
                    if (ad == 22'(N_ROM - 1)) begin e <= E_W; rg <= 2'd0; ad <= '0; rom_done <= 1'b1; hash <= {hacc[62:0], hacc[63]} ^ rd_d; end
                end
                if (hang_c[21]) begin e <= E_W; rg <= 2'd0; ad <= '0; rom_done <= 1'b1; rq_sent <= 1'b0; hang_c <= '0; end   // (the hash is then the old one)
            end
            E_W: begin e <= E_WW; rq_sent <= 1'b0; end
            E_WW: begin
                if (acc || snd_done) begin
                    rq_sent <= 1'b0; ad <= ad + 22'd1;
                    if (last) begin e <= E_R; ad <= '0; end
                    else e <= E_W;
                end
                if (hang_c[21]) begin hung[rg] <= 1'b1; hang_c <= '0; e <= E_END; end
            end
            E_R: begin e <= E_RW; rq_sent <= 1'b0; end
            E_RW: begin
                if (acc) rq_sent <= 1'b1;
                if ((rg == 2'd2 ? snd_done : rd_v)) begin
                    rq_sent <= 1'b0; ad <= ad + 22'd1;
                    if ((rg == 2'd2 ? {48'd0, snd_rdata} != {48'd0, want[15:0]} : rd_d != want) && errs[rg] != 16'hFFFF) errs[rg] <= errs[rg] + 16'd1;
                    if (last) e <= E_END; else e <= E_R;
                end
                if (hang_c[21]) begin hung[rg] <= 1'b1; hang_c <= '0; e <= E_END; end
            end
            E_END: begin                                // the region is done: the next, and after the four a new pass
                done_once[rg] <= 1'b1; passes[rg] <= passes[rg] + 8'd1;
                ad <= '0; rq_sent <= 1'b0; e <= E_W; rg <= rg + 2'd1;
                if (rg == 2'd3) begin pass <= pass + 3'd1; e <= E_ROM; hacc <= '0; end      // (the boot ROM is read again every pass: the load may come late)
            end
            default: e <= E_IDLE;
        endcase
        if (rst) begin
            e <= E_IDLE; rg <= '0; ad <= '0; pass <= '0; hash <= '0; rom_done <= 1'b0; hacc <= '0; hung <= '0; done_once <= '0; hang_c <= '0; rq_sent <= 1'b0;
            for (int i = 0; i < 4; i++) begin errs[i] <= '0; passes[i] <= '0; end
        end
    end
    assign rom_ok = rom_done && hash == BIOS_HASH;

    // ---------------------------------------------------------------------------------------- the picture: 858 x 525, 640 x 480 active
    logic [9:0] hc, vc;
    logic [1:0] ph;                                 // 27/100: the pixel enable's pattern is a phase accumulator
    logic [6:0] acc27;
    wire  [7:0] acc27n = {1'b0, acc27} + 8'd27;
    wire        ce = acc27n >= 8'd100;
    always_ff @(posedge clk) begin
        acc27 <= ce ? 7'(acc27n - 8'd100) : acc27n[6:0];
        vid_ce <= ce;
        if (ce) begin
            hc <= hc == 10'd857 ? 10'd0 : hc + 10'd1;
            if (hc == 10'd857) vc <= vc == 10'd524 ? 10'd0 : vc + 10'd1;
        end
        if (rst) begin acc27 <= '0; hc <= '0; vc <= '0; end
    end
    wire [9:0] x = hc - 10'd122, y = vc - 10'd36;
    wire       act = hc >= 10'd122 && hc < 10'd762 && vc >= 10'd36 && vc < 10'd516;
    wire [4:0] cx = x[9:5], cy = y[8:5];
    logic [1:0] code;
    always_comb begin
        code = 2'd0;
        case (cy)
            4'd0: case (cx)
                5'd0: code = 2'd1;
                5'd1: code = sdram_ready ? 2'd1 : 2'd2;
                5'd2: code = vm_ready ? 2'd1 : 2'd2;
                5'd3: code = slots_done ? 2'd1 : 2'd2;
                5'd4: code = !rom_done ? 2'd0 : rom_ok ? 2'd1 : 2'd2;
                5'd5, 5'd6, 5'd7, 5'd8: code = hung[2'(cx - 5'd5)] ? 2'd2 : done_once[2'(cx - 5'd5)] ? 2'd1 : 2'd0;
                5'd9, 5'd10, 5'd11, 5'd12: code = errs[2'(cx - 5'd9)] != 16'd0 ? 2'd2 : done_once[2'(cx - 5'd9)] ? 2'd1 : 2'd0;
                default: ;
            endcase
            4'd1: if (cx >= 5'd2 && cx < 5'd18) code = ld_cnt[15 - (cx - 5'd2)] ? 2'd3 : 2'd0;
            4'd6: if (cx >= 5'd2 && cx < 5'd18) code = dbg_in[15 - (cx - 5'd2)] ? 2'd3 : 2'd0;
            4'd2, 4'd3, 4'd4, 4'd5: if (cx >= 5'd2 && cx < 5'd18) code = hash[63 - 16 * (cy - 4'd2) - (cx - 5'd2)] ? 2'd3 : 2'd0;
            4'd7, 4'd8, 4'd9, 4'd10: if (cx >= 5'd2 && cx < 5'd18) code = errs[2'(cy - 4'd7)][15 - (cx - 5'd2)] ? 2'd3 : 2'd0;
            4'd11: if (cx >= 5'd2 && cx < 5'd10) code = passes[0][7 - (cx - 5'd2)] ? 2'd3 : 2'd0;
                   else if (cx >= 5'd10 && cx < 5'd18) code = passes[1][7 - (cx - 5'd10)] ? 2'd3 : 2'd0;
            4'd12: if (cx >= 5'd2 && cx < 5'd10) code = passes[2][7 - (cx - 5'd2)] ? 2'd3 : 2'd0;
                   else if (cx >= 5'd10 && cx < 5'd18) code = passes[3][7 - (cx - 5'd10)] ? 2'd3 : 2'd0;
            4'd13: if (cx >= 5'd2 && cx < 5'd18) code = pad_btn[15 - (cx - 5'd2)] ? 2'd3 : 2'd0;
            4'd14: if (cx >= 5'd2 && cx < 5'd10) code = pad_lt[7 - (cx - 5'd2)] ? 2'd3 : 2'd0;
                   else if (cx >= 5'd10 && cx < 5'd18) code = pad_rt[7 - (cx - 5'd10)] ? 2'd3 : 2'd0;
            default: ;
        endcase
    end
    wire inner = x[4:0] >= 5'd2 && x[4:0] < 5'd30 && y[4:0] >= 5'd2 && y[4:0] < 5'd30;
    logic [1:0] code_q;
    always_ff @(posedge clk) code_q <= code;       // (the coordinates hold for 3 clocks or more: the decode has one to settle)
    always_ff @(posedge clk) if (ce) begin
        vid_de <= act;
        vid_hs <= hc < 10'd62;
        vid_vs <= vc < 10'd6;
        vid_rgb <= !act ? 24'h0 : !inner ? 24'h101010 :
                   code_q == 2'd0 ? 24'h383838 : code_q == 2'd1 ? 24'h20C020 : code_q == 2'd2 ? 24'hE02020 : 24'hF0F0F0;
    end

    // ---------------------------------------------------------------------------------------- the tone
    logic [11:0] tc;
    logic [6:0]  tn;
    logic        sq;
    always_ff @(posedge clk) begin
        aud_valid <= 1'b0;
        if (tc == 12'd2266) begin
            tc <= '0; aud_valid <= 1'b1;
            tn <= tn == 7'd49 ? 7'd0 : tn + 7'd1;
            if (tn == 7'd49) sq <= ~sq;
        end else tc <= tc + 12'd1;
        if (rst) begin tc <= '0; tn <= '0; sq <= 1'b0; end
    end
    assign aud_l = sq ? 16'h1000 : 16'hF000;
    assign aud_r = aud_l;
endmodule

// dc_bringup: dc_pocket's ports, the memory controllers and the loader of dc_pocket, the engine in place of the console.
module dc_bringup #(
    parameter bit FIPR_SER = 1'b1,
    parameter int T_INIT   = 20000,
    parameter int T_WAKE   = 15000,
    parameter logic [63:0] BIOS_HASH = 64'h0
) (
    input  wire         clk,
    input  wire         clkp,
    input  wire         clk_dram,
    input  wire         rst_n,
    input  wire         man_rst_n,
    input  wire         clk_74a,
    input  wire         slots_done,
    output wire  [12:0] dram_a,
    output wire  [1:0]  dram_ba,
    inout  wire  [15:0] dram_dq,
    output wire  [1:0]  dram_dqm,
    output wire         dram_clk,
    output wire         dram_cke, dram_ras_n, dram_cas_n, dram_we_n,
    output wire  [21:16] cram0_a, cram1_a,
    inout  wire  [15:0] cram0_dq, cram1_dq,
    output wire         cram0_clk, cram1_clk,
    output wire         cram0_adv_n, cram1_adv_n,
    output wire         cram0_cre, cram1_cre,
    output wire         cram0_ce0_n, cram0_ce1_n, cram1_ce0_n, cram1_ce1_n,
    output wire         cram0_oe_n, cram1_oe_n,
    output wire         cram0_we_n, cram1_we_n,
    output wire         cram0_ub_n, cram0_lb_n, cram1_ub_n, cram1_lb_n,
    input  wire         bridge_wr,
    input  wire  [31:0] bridge_addr,
    input  wire  [31:0] bridge_wr_data,
    input  wire  [15:0] dbg_in,
    input  wire         disc_present,
    output wire         disc_req,
    output wire  [23:0] disc_fad,
    output wire  [6:0]  disc_cnt,
    input  wire         disc_done,
    input  wire  [15:0] pad_btn,
    input  wire  [7:0]  pad_lt, pad_rt, pad_jx, pad_jy, pad_j2x, pad_j2y,
    input  wire         rtc_set,
    input  wire  [31:0] rtc_val,
    input  wire  [15:0] cd_l, cd_r,
    output wire         vid_ce, vid_hs, vid_vs, vid_de,
    output wire  [23:0] vid_rgb,
    output wire         vid_field, vid_il,
    output wire         aud_valid,
    output wire  [15:0] aud_l, aud_r,
    output wire         ready
);
    assign disc_req = 1'b0; assign disc_fad = '0; assign disc_cnt = '0; assign vid_field = 1'b0; assign vid_il = 1'b0;
    // ---- SDRAM
    wire [12:0] pad_a; wire [1:0] pad_ba, pad_dqm; wire pad_ras_n, pad_cas_n, pad_we_n, pad_cke, pad_dq_oe;
    wire [15:0] pad_dq_o, pad_dq_i;
    assign dram_a = pad_a; assign dram_ba = pad_ba; assign dram_dqm = pad_dqm;
    assign dram_ras_n = pad_ras_n; assign dram_cas_n = pad_cas_n; assign dram_we_n = pad_we_n; assign dram_cke = pad_cke;
    assign dram_dq = pad_dq_oe ? pad_dq_o : 16'bz;
    assign pad_dq_i = dram_dq;
`ifdef VERILATOR
    assign dram_clk = clk_dram;
`else
    ALTDDIO_OUT #(.WIDTH(1)) u_dclk (.datain_h(1'b1), .datain_l(1'b0), .outclock(clk_dram), .dataout(dram_clk));
`endif
    // ---- video memory
    wire        vram_rd_req, vram_rd_ready, vram_rd_valid, vram_rd_last;
    wire [22:3] vram_rd_addr;
    wire [63:0] vram_rd_data;
    wire        vram_wr_req, vram_wr_ready;
    wire [22:3] vram_wr_addr;
    wire [63:0] vram_wr_data;
    logic [14:0] wk;
    logic        wake;
    always_ff @(posedge clk) begin
        if (!rst_n) begin wk <= '0; wake <= 1'b0; end
        else if (wk == 15'(T_WAKE)) wake <= 1'b1;
        else wk <= wk + 15'd1;
    end
    wire vm_ready;
    dc_vmem u_vmem (.clk, .clkp, .rst(!rst_n), .wake, .ready(vm_ready), .dbg(), .vram_rd_long(1'b0),
        .vram_rd_req, .vram_rd_addr, .vram_rd_burst(1'b0), .vram_rd_v32(1'b0), .vram_rd_ready, .vram_rd_valid, .vram_rd_data, .vram_rd_last,
        .vram_wr_req, .vram_wr_addr, .vram_wr_data, .vram_wr_be(8'hFF), .vram_wr_burst(1'b0), .vram_wr_last(1'b1), .vram_wr_v32(1'b0), .vram_wr_long(1'b0), .vram_wr_ready,
        .cram0_a, .cram1_a, .cram0_dq, .cram1_dq, .cram0_clk, .cram1_clk, .cram0_adv_n, .cram1_adv_n, .cram0_cre, .cram1_cre,
        .cram0_ce0_n, .cram0_ce1_n, .cram1_ce0_n, .cram1_ce1_n, .cram0_oe_n, .cram1_oe_n, .cram0_we_n, .cram1_we_n,
        .cram0_ub_n, .cram0_lb_n, .cram1_ub_n, .cram1_lb_n);
    // ---- the loader and the start
    wire        ld_req, ld_main, ld_ready, ld_idle;
    wire [23:3] ld_addr;
    wire [63:0] ld_data;
    wire [7:0]  ld_be;
    dc_loader u_loader (.clk_74a, .clk, .rst(!rst_n), .bridge_wr, .bridge_addr, .bridge_wr_data,
        .ld_req, .ld_main, .ld_addr, .ld_data, .ld_be, .ld_ready, .idle(ld_idle), .pt_on(1'b0), .pt_word(22'd0), .pt_old(32'd0), .pt_new(32'd0),
        .gen_wr(1'b0), .gen_word(22'd0), .gen_data(32'd0));
    logic [1:0] done_s;
    always_ff @(posedge clk) done_s <= {done_s[0], slots_done};
    wire run = done_s[1] && ld_idle;
    // ---- the memory and the engine
    wire sd_ready;
    wire        a_rd_req, a_rd_ready, a_rd_valid, a_rd_last, a_wr_req, a_wr_ready;
    wire [23:3] a_rd_addr, a_wr_addr;
    wire [63:0] a_rd_data, a_wr_data;
    wire        b_rd_req, b_rd_ready, b_rd_valid, b_rd_last, b_wr_req_e, b_wr_ready;
    wire [23:3] b_rd_addr, b_wr_addr_e;
    wire [63:0] b_rd_data, b_wr_data_e;
    wire        snd_req, snd_we, snd_ack;
    wire [19:0] snd_addr;
    wire [15:0] snd_wdata, snd_rdata;
    wire b_wr_req = run ? b_wr_req_e : ld_req;
    wire b_wr_main = run ? 1'b0 : ld_main;
    wire [23:3] b_wr_addr = run ? b_wr_addr_e : ld_addr;
    wire [63:0] b_wr_data = run ? b_wr_data_e : ld_data;
    wire [7:0]  b_wr_be = run ? 8'hFF : ld_be;
    assign ld_ready = b_wr_ready && !run;
    dc_sdram #(.T_INIT(T_INIT)) u_sdram (.clk, .rst(!rst_n), .ready(sd_ready),
        .snd_req, .snd_we, .snd_be(2'b11), .snd_addr, .snd_wdata, .snd_ack, .snd_rdata,
        .a_rd_req, .a_rd_addr, .a_rd_burst(1'b0), .a_rd_kind(1'b0), .a_rd_ready, .a_rd_valid, .a_rd_data, .a_rd_last,
        .a_wr_req, .a_wr_addr, .a_wr_data, .a_wr_be(8'hFF), .a_wr_ready,
        .b_rd_req, .b_rd_main(1'b0), .b_rd_addr, .b_rd_burst(1'b0), .b_rd_ready, .b_rd_valid, .b_rd_data, .b_rd_last,
        .b_wr_req, .b_wr_main, .b_wr_addr, .b_wr_data, .b_wr_be, .b_wr_ready,
        .pad_a, .pad_ba, .pad_ras_n, .pad_cas_n, .pad_we_n, .pad_cke, .pad_dqm, .pad_dq_o, .pad_dq_oe, .pad_dq_i);
    logic [15:0] ld_cnt;
    always_ff @(posedge clk) begin if (!rst_n) ld_cnt <= '0; else if (ld_req && ld_ready) ld_cnt <= ld_cnt + 16'd1; end
    dc_bringup_core #(.BIOS_HASH(BIOS_HASH)) u_core (.clk, .rst(!rst_n), .run(run), .ld_cnt, .dbg_in, .sdram_ready(sd_ready), .vm_ready, .slots_done(done_s[1]),
        .a_rd_req, .a_rd_addr, .a_rd_ready, .a_rd_valid, .a_rd_data,
        .a_wr_req, .a_wr_addr, .a_wr_data, .a_wr_ready,
        .b_rd_req, .b_rd_addr, .b_rd_ready, .b_rd_valid, .b_rd_data,
        .b_wr_req(b_wr_req_e), .b_wr_addr(b_wr_addr_e), .b_wr_data(b_wr_data_e), .b_wr_ready,
        .snd_req, .snd_we, .snd_addr, .snd_wdata, .snd_ack, .snd_rdata,
        .v_rd_req(vram_rd_req), .v_rd_addr(vram_rd_addr), .v_rd_ready(vram_rd_ready), .v_rd_valid(vram_rd_valid), .v_rd_data(vram_rd_data),
        .v_wr_req(vram_wr_req), .v_wr_addr(vram_wr_addr), .v_wr_data(vram_wr_data), .v_wr_ready(vram_wr_ready),
        .pad_btn, .pad_lt, .pad_rt, .pad_jx,
        .vid_ce, .vid_hs, .vid_vs, .vid_de, .vid_rgb, .aud_valid, .aud_l, .aud_r);
    assign ready = sd_ready && vm_ready;
endmodule
`default_nettype wire
