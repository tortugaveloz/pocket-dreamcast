// SoC wrapper of the incremental 200 MHz SH-4 (bu2_core): the port list of sh4_top (rtl/sh4_top.sv), so that the system tests (tests/asm, tools/run_sys.sh with sim/tb_top.cpp) and the SoC can use it
// in place of the 100 MHz core. Little endian only (big_endian is ignored).
//   * the read channel: the instruction fetch of the core (4 x 64 bit lines) and its data cache fill (8 x 32 bit words, or ONE word for an uncached access) share it as in sh4_top: data first, one request
//     at a time; the 64-bit beats of the data side are split into two 32-bit words (the bus gives a beat at most every second clock)
//   * on-chip registers of the P4 window (CCR, QACR0/1, TEA, TRA, EXPEVT, INTEVT) are answered here (an uncached read of 0xFF00xxxx is not sent to the bus), the other P4 addresses outside the on-chip
//     peripherals (0xFF800000 and up, which go to the bus as 0x1F800000...) read 0 and drop their writes
//   * stores: the write buffer of the core delivers 8 / 16 / 32 bit writes (data right aligned) which are put on the 64-bit write channel with byte enables; the store queues (0xE0000000-0xE3FFFFFF:
//     two queues of 32 bytes) are kept here, a PREF (a write of size 3) at a store queue address sends the queue as a burst of four 64-bit beats to the address {QACRn.AREA, address[25:5]}
module bu2_top #(
  parameter bit FPU = 1'b0,
  parameter bit FIPR_SER = 1'b0,
  parameter bit FP2 = 1'b0,
  parameter bit COP2 = 1'b0,                 // 1: the 200 MHz FPU coprocessor (fp2_cop: pipelined front end + fp2_fpu), the golden bu2_fpw otherwise                  // 1: the 200 MHz FPU (rtl/fp2) instead of the 100 MHz one
  parameter bit OBS = 1'b1
) (
  input  logic        clk,
  input  logic        rst_n,
  input  logic        man_rst_n,
  input  logic        oc_inv,
  input  logic        big_endian,
  input  logic        irq_req,
  input  logic [3:0]  irq_lvl,
  input  logic [11:0] irq_code,
  input  logic        nmi_req,
  input  logic        nmi_bl_en,
  output logic        irq_ack,
  output logic        irq_ack_nmi,
  output logic        sleeping,
  output logic        rd_req,
  output logic [28:0] rd_addr,
  output logic [28:0] rd_addr_d, rd_addr_i,
  output logic        rd_burst_d, rd_burst_i, rd_pick_d,
  output logic        rd_burst,
  input  logic        rd_ready,
  input  logic        rd_valid,
  input  logic [63:0] rd_data,
  input  logic        rd_last,
  output logic        wr_req,
  output logic [28:0] wr_addr,
  output logic [63:0] wr_data,
  output logic [7:0]  wr_be,
  output logic        wr_burst,
  output logic        wr_last,
  input  logic        wr_ready,
  output logic [1:0]  ret_n,
  output logic [31:0] dbg_pc,
  output logic [35:0] dbg_st,
  output logic        trc_v,
  output logic [31:0] trc_pc
);
  logic rst; assign rst = ~rst_n | ~man_rst_n;
  // ---------------------------------------------------------------- the core
  logic        i_rd_req, i_rd_ready, i_rd_valid, i_rd_last; logic [28:0] i_rd_addr;
  logic        dd_req, dd_single, dd_ready, dd_valid, dd_last; logic [31:0] dd_addr, dd_data;
  logic        c_wr_req, c_wr_ready; logic [31:0] c_wr_addr, c_wr_data; logic [1:0] c_wr_size;           // (the write requests behind the FPU filter, see below)
  logic        k_wr_req, k_wr_ready; logic [31:0] k_wr_data; logic [1:0] k_wr_size;                       // (the stored write of the second stage below: registers, decoded flags beside them)
  logic        core_wr_req, core_wr_ready; logic [31:0] core_wr_addr, core_wr_data; logic [1:0] core_wr_size;   // (the core's write buffer output)
  logic        c_ack; logic [11:0] expevt, intevt; logic [7:0] tra; logic [31:0] tea;
  logic        c_unk;
  logic        ext_v, ext_all, ext_ack; logic [8:0] ext_idx;
  logic        wb_we_u; logic [4:0] wb_wi_u; logic [31:0] wb_wd_u;
`ifdef BU2_DBG
  logic        d_ret, d_redir; logic [31:0] d_pc, d_rpc, d_pr0, d_snr, d_snw, d_a, d_b, d_u; logic [5:0] d_fl;
`endif
  bu2_core #(.RESET_PC(32'hA0000000), .RESET_MD(1'b1), .RESET_RB(1'b1), .RESET_BL(1'b1)) core (.clk, .rst,
    .rd_req(i_rd_req), .rd_addr(i_rd_addr), .rd_ready(i_rd_ready), .rd_valid(i_rd_valid), .rd_data, .rd_last(i_rd_last),
    .wb_we(wb_we_u), .wb_wi(wb_wi_u), .wb_wd(wb_wd_u),
    .dd_req, .dd_single, .dd_addr, .dd_ready, .dd_valid, .dd_data, .dd_last,
    .wr_req(core_wr_req), .wr_addr(core_wr_addr), .wr_data(core_wr_data), .wr_size(core_wr_size), .wr_ready(core_wr_ready), .halt(1'b0),
    .irq_req, .nmi_req, .irq_lvl, .irq_code, .irq_ack(c_ack), .u_unk_o(c_unk), .sleeping, .ext_v, .ext_all, .ext_idx, .ext_ack, .oc_flip(oc_inv),
    .o_expevt(expevt), .o_intevt(intevt), .o_tra(tra), .o_tea(tea)
`ifdef BU2_DBG
    , .dbg_ret(d_ret), .dbg_pc(d_pc), .dbg_redir(d_redir), .dbg_rpc(d_rpc), .dbg_pr0(d_pr0), .dbg_sn_r(d_snr), .dbg_sn_w(d_snw), .dbg_a(d_a), .dbg_b(d_b), .dbg_u(d_u), .dbg_fl(d_fl)
`endif
  );
  assign irq_ack = c_ack; assign irq_ack_nmi = c_ack & nmi_req; 

  // ---------------------------------------------------------------- the core's write channel through two register stages: stage 1 takes the write buffer's output (one write at a time: `core_wr_ready` is a register),
  // stage 2 holds the write with its decoded flags (the address ranges, the byte enables and the shifted data are registers: everything behind it is a short path).  A write moves from stage 1 to stage 2 when
  // stage 2 is empty (so the flags see the on-chip registers as the previous write left them).  Reads from the bus wait until both stages are empty (the core's fill waits for its buffer only).
  logic        s1_v; logic [31:0] s1_a, s1_d; logic [1:0] s1_s;
  assign core_wr_ready = ~s1_v;
  logic        f_cmd, f_sfp, f_sq, f_pg, f_oc, f_p4, f_ora, f_pref; logic [3:0] f_bem; logic [31:0] f_d32; logic [10:0] f_oi; logic [31:0] f_ccr_q;
  wire         s1_mv = s1_v & ~k_wr_req;
  always_ff @(posedge clk) begin
    if (rst) begin s1_v <= 1'b0; k_wr_req <= 1'b0; end
    else begin
      if (core_wr_req & ~s1_v) s1_v <= 1'b1; else if (s1_mv) s1_v <= 1'b0;
      if (s1_mv) k_wr_req <= 1'b1; else if (k_wr_req & k_wr_ready) k_wr_req <= 1'b0;
    end
    if (core_wr_req & ~s1_v) begin s1_a <= core_wr_addr; s1_d <= core_wr_data; s1_s <= core_wr_size; end
    if (s1_mv) begin
      c_wr_addr <= s1_a; k_wr_data <= s1_d; k_wr_size <= s1_s;
      f_cmd  <= FPU & (s1_a[31:18] == 14'h38FC) & (s1_s == 2'd2);
      f_sfp  <= FPU & (s1_s == 2'd3) & s1_d[31];
      f_sq   <= (s1_a[31:26] == 6'b111000);
      f_pg   <= (s1_a[31:16] == 16'hFF00);
      f_oc   <= (s1_a[31:23] == 9'h1FF);
      f_p4   <= (s1_a[31:29] == 3'b111);
      f_ora  <= (s1_a[31:26] == 6'b011111) & ccr[5];
      f_pref <= (s1_s == 2'd3) & ~(FPU & s1_d[31]);
      f_bem  <= (s1_s == 2'd0) ? (4'b0001 << s1_a[1:0]) : (s1_s == 2'd1) ? (4'b0011 << s1_a[1:0]) : 4'b1111;
      f_d32  <= s1_d << (8 * s1_a[1:0]);
      f_oi   <= {ccr[7] ? s1_a[25] : s1_a[13], s1_a[11:2]};
    end
  end
  // ---------------------------------------------------------------- the FPU: commands (stores of the window 0xE3FC0000 | opcode << 2), FP store data (size 3 entries with data[31] = 1), FP reads (uncached loads of the window)
  logic        cw_v, cw_ready, sw_have, sw_ack, fx_pend, fx_have, fpe_v; logic [31:0] sw_data, fx_data; logic [15:0] fx_irq;
  wire  w_cmd = f_cmd;
  wire  w_sfp = f_sfp;
  assign c_wr_req  = k_wr_req & ~w_cmd & (~w_sfp | sw_have);
  assign c_wr_data = w_sfp ? sw_data : k_wr_data;
  assign c_wr_size = w_sfp ? 2'd2 : k_wr_size;
  assign k_wr_ready = w_cmd ? cw_ready : (c_wr_ready & (~w_sfp | sw_have));
  assign cw_v   = k_wr_req & w_cmd;
  assign sw_ack = k_wr_req & w_sfp & sw_have & c_wr_ready;
  wire  d_fx = FPU & dd_single & (dd_addr[31:18] == 14'h38FC);
  generate if (FPU) begin : g_fpw
    if (COP2) begin : g_cop2
      fp2_cop fpw (.clk, .rst, .cw_v, .cw_ir(c_wr_addr[17:2]), .cw_d(k_wr_data), .cw_ready,
        .sw_v(k_wr_req & w_sfp), .sw_info(k_wr_data[7:0]), .sw_have, .sw_data, .sw_ack,
        .fx_v(fx_pend), .fx_ir(fx_irq), .fx_have, .fx_data, .fpe_v);
    end else begin : g_cop1
      bu2_fpw #(.FIPR_SER(FIPR_SER), .FP2(FP2)) fpw (.clk, .rst, .cw_v, .cw_ir(c_wr_addr[17:2]), .cw_d(k_wr_data), .cw_ready,
      .sw_v(k_wr_req & w_sfp), .sw_info(k_wr_data[7:0]), .sw_have, .sw_data, .sw_ack,
      .fx_v(fx_pend), .fx_ir(fx_irq), .fx_have, .fx_data, .fpe_v);
    end
  end else begin : g_nofpw
    assign cw_ready = 1'b1; assign sw_have = 1'b1; assign sw_data = 32'd0; assign fx_have = 1'b0; assign fx_data = 32'd0; assign fpe_v = 1'b0;
  end endgenerate
  // ---------------------------------------------------------------- on-chip registers of the P4 window
  logic [31:0] ccr; logic [4:2] qacr0, qacr1;
  wire  d_pg = (dd_addr[31:16] == 16'hFF00);                                       // 0xFF00xxxx: the on-chip registers of the core and of the cache block
  wire  d_oc = (dd_addr[31:23] == 9'h1FF);                                         // 0xFF800000 and up: the peripherals (on the bus as 0x1F800000...)
  wire  d_p4 = (dd_addr[31:29] == 3'b111);
  // the operand cache as RAM (CCR.ORA, bit 5): 0x7C000000-0x7FFFFFFF is an 8 KB RAM, offset {addr[13] (OIX = 0) or addr[25] (OIX = 1), addr[11:0]}; the core takes the region as uncached, the RAM is here
  (* ramstyle = "M10K, no_rw_check" *) logic [7:0] ora_m0 [0:2047]; (* ramstyle = "M10K, no_rw_check" *) logic [7:0] ora_m1 [0:2047];
  (* ramstyle = "M10K, no_rw_check" *) logic [7:0] ora_m2 [0:2047]; (* ramstyle = "M10K, no_rw_check" *) logic [7:0] ora_m3 [0:2047];   // four byte lanes (inferred as block RAM)
  logic [31:0] ora_rd;
  wire  d_ora = dd_single & (dd_addr[31:26] == 6'b011111) & ccr[5];
  wire  [10:0] d_oi = {ccr[7] ? dd_addr[25] : dd_addr[13], dd_addr[11:2]};
  wire  d_loc = (dd_single & d_p4 & ~d_oc) | d_ora;                                // answered here
  logic [31:0] creg_rd;
  always_comb begin
    creg_rd = 32'd0;
    if (d_pg) case (dd_addr[7:2])
      6'h03: creg_rd = tea;
      6'h07: creg_rd = ccr;
      6'h08: creg_rd = {22'd0, tra, 2'b00};
      6'h09: creg_rd = {20'd0, expevt};
      6'h0A: creg_rd = {20'd0, intevt};
      6'h0E: creg_rd = {27'd0, qacr0, 2'd0};
      6'h0F: creg_rd = {27'd0, qacr1, 2'd0};
      default: creg_rd = 32'd0;
    endcase
  end
  // ---------------------------------------------------------------- read arbiter (as sh4_top)
  logic d_rd_req, d_rd_burst, d_rd_ready, d_rd_valid; logic [28:0] d_rd_addr;
  wire  dd_ok = ~s1_v & ~k_wr_req;                                                  // the core's earlier writes have all left the write stages
  assign d_rd_req   = dd_req & ~d_loc & dd_ok;
  assign d_rd_addr  = dd_addr[28:0];
  assign d_rd_burst = ~dd_single;
  logic rd_busy, rd_own_i, grant_d, grant_i;
  assign grant_d = !rd_busy && d_rd_req;
  assign grant_i = !rd_busy && !d_rd_req && i_rd_req;
  assign rd_req   = grant_d | grant_i;
  assign rd_addr  = grant_d ? d_rd_addr : i_rd_addr;
  assign rd_burst = grant_d ? d_rd_burst : 1'b1;
  assign rd_addr_d = d_rd_addr; assign rd_addr_i = i_rd_addr; assign rd_burst_d = d_rd_burst; assign rd_burst_i = 1'b1; assign rd_pick_d = grant_d;
  assign d_rd_ready = grant_d & rd_ready;
  assign i_rd_ready = grant_i & rd_ready;
  assign d_rd_valid = rd_valid & rd_busy & ~rd_own_i;
  assign i_rd_valid = rd_valid & rd_busy &  rd_own_i;
  assign i_rd_last  = rd_last;
  logic d_single_q, d_half_q;                                        // the data side request in flight: a single word, which half of the 64-bit beat
  always_ff @(posedge clk) begin
    if (rst) rd_busy <= 1'b0;
    else begin
      if (rd_req && rd_ready) begin rd_busy <= 1'b1; rd_own_i <= grant_i; d_single_q <= dd_single; d_half_q <= dd_addr[2]; end
      if (rd_valid && rd_last) rd_busy <= 1'b0;
    end
  end
  // data side: 64-bit beats -> 32-bit words (low word first) through a small FIFO of words (a beat may follow the previous one in the next clock: two words per beat in, one word per clock out; a line is at most 8 words);
  // local answers (one word, the clock after the request was accepted) go through the same output
  logic loc_p, loc_ora; logic [31:0] loc_d;
  assign dd_ready = dd_ok & (d_fx ? ~fx_pend : (d_loc ? ~loc_p : d_rd_ready));
  logic [32:0] wf [0:7]; logic [3:0] wf_n; logic [2:0] wf_r, wf_w;
  wire  [1:0] ins = (loc_p | fx_have) ? 2'd1 : d_rd_valid ? (d_single_q ? 2'd1 : 2'd2) : 2'd0;
  wire        outp = (wf_n != 4'd0);
  always_ff @(posedge clk) begin
    dd_valid <= 1'b0; dd_last <= 1'b0;
    if (rst) begin fx_pend <= 1'b0; loc_p <= 1'b0; wf_n <= 4'd0; wf_r <= 3'd0; wf_w <= 3'd0; end
    else begin
      loc_p <= dd_req & dd_ok & d_loc & ~d_fx & ~loc_p;
      if (loc_p) begin wf[wf_w] <= {1'b1, loc_ora ? ora_rd : loc_d}; wf_w <= wf_w + 3'd1; end
      else if (fx_have) begin wf[wf_w] <= {1'b1, fx_data}; wf_w <= wf_w + 3'd1; end
      else if (d_rd_valid) begin
        if (d_single_q) begin wf[wf_w] <= {1'b1, d_half_q ? rd_data[63:32] : rd_data[31:0]}; wf_w <= wf_w + 3'd1; end
        else begin wf[wf_w] <= {1'b0, rd_data[31:0]}; wf[wf_w + 3'd1] <= {rd_last, rd_data[63:32]}; wf_w <= wf_w + 3'd2; end
      end
      if (outp) begin dd_valid <= 1'b1; dd_data <= wf[wf_r][31:0]; dd_last <= wf[wf_r][32]; wf_r <= wf_r + 3'd1; end
      wf_n <= wf_n + {2'b00, ins} - {3'b000, outp};
    end
    if (fx_have) fx_pend <= 1'b0; else if (dd_req & dd_ok & d_fx & ~fx_pend & ~rst) begin fx_pend <= 1'b1; fx_irq <= dd_addr[17:2]; end
    ora_rd <= {ora_m3[d_oi], ora_m2[d_oi], ora_m1[d_oi], ora_m0[d_oi]};                // (a registered read of the RAM every clock: the captured data is the one of the clock before)
    if (dd_req & dd_ok & d_loc & ~loc_p) begin loc_d <= d_pg ? creg_rd : 32'd0; loc_ora <= d_ora; end
  end
  // ---------------------------------------------------------------- write path: store queues, on-chip registers, bus
  wire  w_pref = f_pref;
  wire  w_sq   = f_sq;
  wire  w_pg   = f_pg;
  wire  w_oc   = f_oc;
  wire  w_p4   = f_p4;
  wire  w_ora  = f_ora;
  wire  w_loc  = (w_p4 & ~w_oc) | w_ora;                                                      // consumed here (store queue, registers, dropped)
  typedef enum logic [2:0] {SQ_IDLE, SQ_B0, SQ_B1, SQ_B2, SQ_B3} sq_t;
  sq_t sq_st; logic sq_sel; logic [28:5] sq_dest;
  wire  sq_busy = (sq_st != SQ_IDLE);
  // store queue storage: two queues of eight words, written by byte
  logic [31:0] sq_m [0:15];
  wire [3:0] w_bem = f_bem;
  wire [31:0] w_d32 = w_sfp ? sw_data : f_d32;                                       // (an FP store's data comes from the FPU)
  wire  sq_wr = c_wr_req & w_sq & ~w_pref & ~sq_busy;
  wire [10:0] w_oi = f_oi;
  always_ff @(posedge clk) begin
    if (c_wr_req & c_wr_ready & w_ora & ~w_pref) begin
      if (w_bem[0]) ora_m0[w_oi] <= w_d32[7:0];   if (w_bem[1]) ora_m1[w_oi] <= w_d32[15:8];
      if (w_bem[2]) ora_m2[w_oi] <= w_d32[23:16]; if (w_bem[3]) ora_m3[w_oi] <= w_d32[31:24];
    end
  end
  always_ff @(posedge clk) begin
    if (sq_wr) for (int b = 0; b < 4; b++) if (w_bem[b]) sq_m[{c_wr_addr[5], c_wr_addr[4:2]}][8*b +: 8] <= w_d32[8*b +: 8];
  end
  wire  [1:0]  sq_k = (sq_st == SQ_B0) ? 2'd0 : (sq_st == SQ_B1) ? 2'd1 : (sq_st == SQ_B2) ? 2'd2 : 2'd3;
  wire  [63:0] sq_beat = {sq_m[{sq_sel, sq_k, 1'b1}], sq_m[{sq_sel, sq_k, 1'b0}]};
  wire  b_ok = ~sq_busy;                                                            // the plain write path is free
  assign wr_req   = sq_busy ? 1'b1 : (c_wr_req & ~w_loc & ~w_pref);
  assign wr_addr  = sq_busy ? {sq_dest, sq_k, 3'b000} : {c_wr_addr[28:3], 3'b000};
  assign wr_data  = sq_busy ? sq_beat : {w_d32, w_d32};
  assign wr_be    = sq_busy ? 8'hFF : ({4'b0000, w_bem} << (4 * c_wr_addr[2]));
  assign wr_burst = sq_busy; assign wr_last = (sq_st == SQ_B3);
  wire  pref_sq   = c_wr_req & w_pref & w_sq;
  // data cache invalidation: (a store to the address array, 0xF4000000 + 32 * entry, is handled inside the core like OCBI); CCR.OCI and oc_inv drop all lines (the requests wait for the fill FSM to be idle)
  wire  w_aa = (c_wr_addr[31:24] == 8'hF4);
  logic oci_p;
  assign ext_all = 1'b1; assign ext_idx = 9'd0; assign ext_v = 1'b0;
  assign c_wr_ready = sq_busy ? 1'b0 : ((w_loc | w_pref) ? 1'b1 : wr_ready);
  always_ff @(posedge clk) begin
    if (rst) begin sq_st <= SQ_IDLE; ccr <= 32'd0; qacr0 <= 3'd0; qacr1 <= 3'd0; oci_p <= 1'b0; end
    else begin
      if (c_wr_req & c_wr_ready & w_p4 & ~w_oc & ~w_pref & w_pg & (c_wr_size == 2'd2)) begin
        case (c_wr_addr[7:2])
          6'h07: ccr <= c_wr_data & ~32'h0000_0808;       // (CCR: the bits are kept; OCI / ICI read 0 and are pulses)
          6'h0E: qacr0 <= c_wr_data[4:2];
          6'h0F: qacr1 <= c_wr_data[4:2];
          default: ;
        endcase
      end
      case (sq_st)
        SQ_IDLE: if (pref_sq) begin sq_sel <= c_wr_addr[5]; sq_dest <= {(c_wr_addr[5] ? qacr1 : qacr0), c_wr_addr[25:5]}; sq_st <= SQ_B0; end
        SQ_B0: if (wr_ready) sq_st <= SQ_B1;
        SQ_B1: if (wr_ready) sq_st <= SQ_B2;
        SQ_B2: if (wr_ready) sq_st <= SQ_B3;
        SQ_B3: if (wr_ready) sq_st <= SQ_IDLE;
        default: sq_st <= SQ_IDLE;
      endcase
    end
  end
`ifdef BU2_TOPDBG
  integer cyc = 0; always @(posedge clk) begin cyc <= cyc + 1; if (c_wr_req & c_wr_ready) $display("WR %0d %08x size %0d data %08x ext_v=%b ack=%b", cyc, c_wr_addr, c_wr_size, c_wr_data, ext_v, ext_ack); if (ext_ack) $display("EXTACK %0d idx %0d all %b", cyc, ext_idx, ext_all); if (dd_req & dd_ready) $display("DD %0d %08x single %b", cyc, dd_addr, dd_single); end
`endif
  // ---------------------------------------------------------------- observation
  generate if (OBS) begin : g_obs
`ifdef BU2_DBG
    always_ff @(posedge clk) begin ret_n <= {1'b0, d_ret}; dbg_pc <= d_pc; dbg_st <= 36'd0; trc_v <= d_ret; trc_pc <= d_pc; end
`else
    assign ret_n = 2'd0; assign dbg_pc = 32'd0; assign dbg_st = 36'd0; assign trc_v = 1'b0; assign trc_pc = 32'd0;
`endif
  end else begin : g_noobs
    assign ret_n = 2'd0; assign dbg_pc = 32'd0; assign dbg_st = 36'd0; assign trc_v = 1'b0; assign trc_pc = 32'd0;
  end endgenerate
endmodule
