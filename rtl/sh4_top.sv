// SH-4 core with its operand and instruction caches and the shared read / separate write bus. This is the unit the
// peripherals attach to (docs/cpu.md, "system interface").
module sh4_top #(
  parameter bit FPU = 1'b1,
  parameter bit FIPR_SER = 1'b0,    // 1: FIPR / FTRV run serially on the FMA unit (no dot-product unit)
  parameter bit OBS = 1'b1          // observation outputs (ret_n, dbg_pc, trc_*) for a testbench / debugger; 0: tied off
) (
  input  logic        clk,
  input  logic        rst_n,
  input  logic        man_rst_n,
  input  logic        oc_inv,                // a pulse: invalidate the whole operand cache and the instruction cache (a DMA has written the RAM: code loaded from the disc)
  input  logic        big_endian,
  // interrupts
  input  logic        irq_req,
  input  logic [3:0]  irq_lvl,
  input  logic [11:0] irq_code,
  input  logic        nmi_req,
  input  logic        nmi_bl_en,
  output logic        irq_ack,
  output logic        irq_ack_nmi,
  output logic        sleeping,
  // bus read channel: one request at a time, data returned in order
  output logic        rd_req,
  output logic [28:0] rd_addr,
  output logic [28:0] rd_addr_d, rd_addr_i,                    // the two sources' own addresses and burst flags, and the choice (= rd_addr / rd_burst):
  output logic        rd_burst_d, rd_burst_i, rd_pick_d,       // the receiver decodes both and selects the decoded flags
  output logic        rd_burst,
  input  logic        rd_ready,
  input  logic        rd_valid,
  input  logic [63:0] rd_data,
  input  logic        rd_last,
  // bus write channel
  output logic        wr_req,
  output logic [28:0] wr_addr,
  output logic [63:0] wr_data,
  output logic [7:0]  wr_be,
  output logic        wr_burst,
  output logic        wr_last,
  input  logic        wr_ready,
  // observation
  output logic [1:0]  ret_n,
  output logic [31:0] dbg_pc,
  output logic [35:0] dbg_st,
  output logic        trc_v,
  output logic [31:0] trc_pc
);
  logic rst;
  assign rst = ~rst_n | ~man_rst_n;

`ifdef BTB
 `ifdef SH4_PIPE
  `define SH4_PIPE_BTB
 `endif
  localparam bit BTBE = 1'b1; localparam int TGW = 8;           // the fetch unit's branch target buffer (docs/fps15.md)
 `ifdef BTB_IB
  localparam int BTB_IB = `BTB_IB;
 `else
  localparam int BTB_IB = 7;
 `endif
`else
  localparam bit BTBE = 1'b0; localparam int TGW = 3; localparam int BTB_IB = 7;
`endif
  logic        if_req, if_ready, if_rvalid; logic [31:0] if_addr; logic [4:0] if_hx; logic [TGW-1:0] if_tag, if_rtag; logic [63:0] if_rdata;
`ifdef SH4_PIPE
  logic        if_redirect;
  logic [15:0] if_half0, if_half1;
  logic        if_second;
`endif
  logic        dr_regpg;
  logic        dr_req, dr_st, dr_mv, dr_done, dr_xflush, dr_miss, replay_hold; logic [31:0] dr_addr, dr_data; logic [1:0] dr_size;
  logic        dw_req, dw_full, dw_sqbusy, dw_sqsel; logic [31:0] dw_addr, dw_data; logic [3:0] dw_be; logic [2:0] dw_op;
  logic        creg_we, creg_re; logic [31:0] creg_addr, creg_wdata, creg_rdata;
  logic        ccr_ice, ici_pulse;

  logic [1:0] c_ret_n; logic [31:0] c_dbg_pc, c_trc_pc; logic [35:0] c_dbg_st; logic c_trc_v;
`ifdef WI_ICSB
  localparam int HXL = `WI_ICSB;                // (the hashed index's top bits: the core forms their hash before its address select)
`else
  localparam int HXL = 10;
`endif
  sh4_core #(.FPU(FPU), .FIPR_SER(FIPR_SER), .HXL(HXL), .BTBE(BTBE), .BTB_IB(BTB_IB), .TGW(TGW)) core (.clk, .rst_n, .man_rst_n, .big_endian,
`ifdef SH4_PIPE
    .if_redirect,
    .if_half0, .if_half1, .if_second,
`endif
`ifdef SH4_PIPE_BTB
`undef SH4_PIPE_BTB
    // The BTB remembers taken instructions across fetches. Keep it
    // invalid while instruction caching is off, even in P0 and P1.
    .if_req, .if_addr, .if_hx, .if_tag, .if_ready, .if_rvalid, .if_rdata, .if_rtag, .btb_inv(ici_pulse | oc_inv | ~ccr_ice),
`else
    .if_req, .if_addr, .if_hx, .if_tag, .if_ready, .if_rvalid, .if_rdata, .if_rtag, .btb_inv(ici_pulse | oc_inv),
`endif
    .dr_req, .dr_st, .dr_addr, .dr_size, .dr_regpg, .dr_mv, .dr_done, .dr_xflush, .dr_data, .dr_miss, .replay_hold,
    .dw_req, .dw_addr, .dw_data, .dw_be, .dw_op, .dw_full, .dw_sqbusy, .dw_sqsel,
    .creg_we, .creg_re, .creg_addr, .creg_wdata, .creg_rdata,
    .irq_req, .irq_lvl, .irq_code, .nmi_req, .nmi_bl_en, .irq_ack, .irq_ack_nmi, .sleeping,
    .ret_n(c_ret_n), .dbg_pc(c_dbg_pc), .trc_v(c_trc_v), .trc_pc(c_trc_pc), .dbg_st(c_dbg_st));
  // observation outputs, registered (one cycle late): they only feed a testbench or a debugger
  generate if (OBS) begin : g_obs
    always_ff @(posedge clk) begin ret_n <= c_ret_n; dbg_pc <= c_dbg_pc; dbg_st <= c_dbg_st; trc_v <= c_trc_v; trc_pc <= c_trc_pc; end
  end else begin : g_noobs
    assign ret_n = 2'd0; assign dbg_pc = 32'd0; assign dbg_st = 36'd0; assign trc_v = 1'b0; assign trc_pc = 32'd0;
  end endgenerate

  // ---- caches
  logic d_rd_req, d_rd_burst, d_rd_pf, d_rd_ready, d_rd_valid, d_rd_last; logic [28:0] d_rd_addr;
  logic i_rd_req, i_rd_burst, i_rd_ready, i_rd_valid, i_rd_last; logic [28:0] i_rd_addr;
  sh4_dcache dc (.clk, .rst, .oc_inv,
    .e_req(dr_req), .e_st(dr_st), .e_addr(dr_addr), .e_regpg(dr_regpg),
`ifdef SH4_PIPE
    .m_mv(dr_mv), .m_done(dr_done), .m_last(|c_ret_n), .x_flush(dr_xflush), .m_rdata(dr_data), .m_miss(dr_miss), .hold(replay_hold),
`else
    .m_mv(dr_mv), .m_done(dr_done), .m_last(c_ret_n[0]), .x_flush(dr_xflush), .m_rdata(dr_data), .m_miss(dr_miss), .hold(replay_hold),
`endif
    .w_req(dw_req), .w_addr(dw_addr), .w_data(dw_data), .w_be(dw_be), .w_op(dw_op), .w_full(dw_full), .sq_busy(dw_sqbusy), .sq_bsel(dw_sqsel),
    .creg_we, .creg_re, .creg_addr, .creg_wdata, .creg_rdata, .ccr_ice, .ici_pulse,
    .rd_req(d_rd_req), .rd_addr(d_rd_addr), .rd_burst(d_rd_burst), .rd_pf(d_rd_pf), .rd_ready(d_rd_ready),
    .rd_valid(d_rd_valid), .rd_data, .rd_last(d_rd_last),
    .wr_req, .wr_addr, .wr_data, .wr_be, .wr_burst, .wr_last, .wr_ready);
  localparam int ISETB = 7;                     // 2 ways x 128 sets = 8 KiB
  localparam bit IHASH = 1'b1;                  // the instruction cache's set index hashed (sh4_icache IHASH)
`ifdef SH4_PIPE
  localparam int IC_SETB = 9; localparam bit IC_HASH = 1'b0;
  localparam int IC_WAYS = 2;                   // two 16 KiB ways, same 32 KiB capacity
`else
`ifdef WI_ICSB
  // what-if (docs/fps15.md): WI_ICW ways (default 1) of 2^(ICSB+5) bytes, the hashed index with WI_ICH
 `ifdef WI_ICH
  localparam int IC_SETB = `WI_ICSB; localparam bit IC_HASH = 1'b1;
 `else
  localparam int IC_SETB = `WI_ICSB; localparam bit IC_HASH = 1'b0;
 `endif
`elsif WI_BIGI
  localparam int IC_SETB = 14; localparam bit IC_HASH = 1'b0;      // what-if (docs/fps100.md bounds): a 512 KiB instruction cache
`else
  localparam int IC_SETB = 10; localparam bit IC_HASH = IHASH;
`endif
`ifdef WI_ICW
  localparam int IC_WAYS = `WI_ICW;
`else
  localparam int IC_WAYS = 1;
`endif
`endif
  sh4_icache #(.IWAYS(IC_WAYS), .ISETB(IC_SETB), .IHASH(IC_HASH), .TGW(TGW)) ic (               // (experiment) direct mapped, 1024 sets = 32 KiB
    .clk, .rst, .ice(ccr_ice), .ici(ici_pulse | oc_inv),
`ifdef SH4_PIPE
    .if_redirect,
    .if_half0, .if_half1, .if_second,
`endif
    .if_req, .if_addr, .if_hx, .if_tag, .if_ready, .if_rvalid, .if_rdata, .if_rtag,
    .rd_req(i_rd_req), .rd_addr(i_rd_addr), .rd_burst(i_rd_burst), .rd_ready(i_rd_ready),
    .rd_valid(i_rd_valid), .rd_data, .rd_last(i_rd_last));

  // ---- read arbiter: data side first; one request outstanding
  logic rd_busy, rd_own_i;
  logic grant_d, grant_i;
  wire   d_first = d_rd_req && !(d_rd_pf && i_rd_req);                 // (a prefetch gives way to an instruction fetch)
  assign grant_d = !rd_busy && d_first;
  assign grant_i = !rd_busy && !d_first && i_rd_req;
  assign rd_req   = grant_d | grant_i;
  assign rd_addr  = grant_d ? d_rd_addr : i_rd_addr;
  assign rd_burst = grant_d ? d_rd_burst : i_rd_burst;
  assign rd_addr_d = d_rd_addr; assign rd_addr_i = i_rd_addr; assign rd_burst_d = d_rd_burst; assign rd_burst_i = i_rd_burst; assign rd_pick_d = grant_d;
  assign d_rd_ready = grant_d & rd_ready;
  assign i_rd_ready = grant_i & rd_ready;
  assign d_rd_valid = rd_valid & rd_busy & ~rd_own_i;
  assign i_rd_valid = rd_valid & rd_busy &  rd_own_i;
  assign d_rd_last  = rd_last;
  assign i_rd_last  = rd_last;
  always_ff @(posedge clk) begin
    if (rst) rd_busy <= 1'b0;
    else begin
      if (rd_req && rd_ready) begin rd_busy <= 1'b1; rd_own_i <= grant_i; end
      if (rd_valid && rd_last) rd_busy <= 1'b0;
    end
  end
endmodule
