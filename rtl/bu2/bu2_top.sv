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
  parameter bit MIX = 1'b0,                  // 1: the 100 MHz coprocessor on a real half-rate clock behind a toggle bridge (bu2_mixfpu: a side measurement)
  parameter bit COP2 = 1'b0,                 // 1: the 200 MHz FPU coprocessor (fp2_cop: pipelined front end + fp2_fpu), the golden bu2_fpw otherwise                  // 1: the 200 MHz FPU (rtl/fp2) instead of the 100 MHz one
  parameter bit OBS = 1'b1,
  parameter bit ORA = 1'b1                   // 0: no operand cache as RAM (CCR.ORA reads as set but the window 0x7C000000 is plain uncached memory): drops the 8 M10K of ora_m0..3 (the 100 MHz sh4_top has none either)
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
  (* dont_merge, preserve *) logic [5:0] rstv = 6'h3F; always_ff @(posedge clk) rstv <= {6{~rst_n | ~man_rst_n}};      // (the reset is a vector of registers: one copy per block, the resets of the sources are combined and registered once)
  wire rst = rstv[2], rst_r = rstv[0], rst_t = rstv[1], rst_q = rstv[3], rst_p = rstv[4];                              // (rst: the coprocessor; rst_r: the read side; rst_t: the write side; rst_q: the response side; rst_p: the data side request stages)
  // ---------------------------------------------------------------- the core
  logic        i_rd_req, i_rd_ready, i_rd_valid, i_rd_last; logic [28:0] i_rd_addr;
  logic        dd_req, dd_single, dd_ready, dd_valid, dd_last; logic [31:0] dd_addr, dd_data;
  logic        c_wr_req, c_wr_ready; logic [31:0] c_wr_addr, c_wr_data; logic [1:0] c_wr_size;           // (the write requests behind the FPU filter, see below)
  logic        k_wr_req, k_wr_ready; logic [31:0] k_wr_data; logic [1:0] k_wr_size;                       // (the stored write of the second stage below: registers, decoded flags beside them)
  logic        core_wr_req, core_wr_ready; logic [31:0] core_wr_addr, core_wr_data; logic [1:0] core_wr_size;   // (the core's write buffer output)
  logic        c_ack; logic [11:0] expevt, intevt; logic [7:0] tra; logic [31:0] tea;
  logic        c_unk;
  logic        fpc_v, fpc_rdy; logic [15:0] fpc_ir; logic [31:0] fpc_d;                                   // the core's FPU command port (commands in program order, not through the write buffer)
  // EXPEVT after a POWER-ON reset reads 0x000 (SH7750), after a manual reset 0x020: the core resets it to 0x020 whatever the reset was (one reset signal inside), so the wrapper answers 0 until a manual reset
  // or an exception changes it (the Dreamcast boot ROM reads it first and takes another path for a manual reset)
  logic        pon; always_ff @(posedge clk) begin if (~rst_n) pon <= 1'b1; else if (~man_rst_n | (expevt != 12'h020)) pon <= 1'b0; end
  logic        ext_v, ext_all, ext_ack; logic [8:0] ext_idx;
  logic        wb_we_u; logic [4:0] wb_wi_u; logic [31:0] wb_wd_u;
`ifdef BU2_DBG
  logic        d_ret, d_redir; logic [31:0] d_pc, d_rpc, d_pr0, d_snr, d_snw, d_a, d_b, d_u; logic [5:0] d_fl;
`endif
  (* dont_merge, preserve *) logic rst_core = 1'b1; always_ff @(posedge clk) rst_core <= ~rst_n | ~man_rst_n;           // (the core's own copy of the reset)
  bu2_core #(.RESET_PC(32'hA0000000), .RESET_MD(1'b1), .RESET_RB(1'b1), .RESET_BL(1'b1)) core (.clk, .rst(rst_core),
    .rd_req(i_rd_req), .rd_addr(i_rd_addr), .rd_ready(i_rd_ready), .rd_valid(i_rd_valid), .rd_data, .rd_last(i_rd_last),
    .wb_we(wb_we_u), .wb_wi(wb_wi_u), .wb_wd(wb_wd_u),
    .dd_req, .dd_single, .dd_addr, .dd_ready, .dd_valid, .dd_data, .dd_last,
    .wr_req(core_wr_req), .wr_addr(core_wr_addr), .wr_data(core_wr_data), .wr_size(core_wr_size), .wr_ready(core_wr_ready), .halt(1'b0),
    .irq_req, .nmi_req, .irq_lvl, .irq_code, .irq_ack(c_ack), .u_unk_o(c_unk), .sleeping, .ext_v, .ext_all, .ext_idx, .ext_ack, .oc_flip(oc_inv), .sn_v, .sn_a,
    .o_expevt(expevt), .o_intevt(intevt), .o_tra(tra), .o_tea(tea), .fpc_v, .fpc_ir, .fpc_d, .fpc_rdy
`ifdef BU2_DBG
    , .dbg_ret(d_ret), .dbg_pc(d_pc), .dbg_redir(d_redir), .dbg_rpc(d_rpc), .dbg_pr0(d_pr0), .dbg_sn_r(d_snr), .dbg_sn_w(d_snw), .dbg_a(d_a), .dbg_b(d_b), .dbg_u(d_u), .dbg_fl(d_fl)
`endif
  );
  assign irq_ack = c_ack; assign irq_ack_nmi = c_ack & nmi_req; 

  // store snoop of the instruction cache (bu2_ifq): every write that the bus takes, as registers
  logic        sn_v; logic [23:0] sn_a;
  
  // ---------------------------------------------------------------- the core's write channel through two register stages: stage 1 takes the write buffer's output (one write at a time: `core_wr_ready` is a register),
  // stage 2 holds the write with its decoded flags (the address ranges, the byte enables and the shifted data are registers: everything behind it is a short path).  A write moves from stage 1 to stage 2 when
  // stage 2 is empty (so the flags see the on-chip registers as the previous write left them).  Reads from the bus wait until both stages are empty (the core's fill waits for its buffer only).
  logic        s1_v; logic [31:0] s1_a, s1_d; logic [1:0] s1_s;
  assign core_wr_ready = ~s1_v;
  logic [31:0] ccr; logic [4:2] qacr0, qacr1;
  wire         ora_on = ORA & ccr[5];
  logic        f_dbr;                                                                              // (the store of LDC Rm,DBR: the register of the debug base, kept here)
  logic        f_sfp, f_sq, f_pg, f_oc, f_p4, f_ora, f_pref, f_loc, f_lp, f_bus, f_ccrw, f_sqw; logic [3:0] f_bem; logic [31:0] f_d32; logic [10:0] f_oi; logic [3:0] f_wa;
  // the decode of stage 1 is formed every clock into registers (s1f_*: independent of the on-chip registers), and copied with the CCR-dependent terms when the write moves to stage 2
  logic        s1f_dbr; logic        s1f_sfp, s1f_sq, s1f_pg, s1f_p4m, s1f_oraa, s1f_pref, s1f_ccr; logic [3:0] s1f_bem; logic [31:0] s1f_d32; logic [3:0] s1f_wa; logic s1_rdy;
  always_ff @(posedge clk) begin
    s1f_dbr  <= (s1_a[31:18] == 14'h38FC) & (s1_s == 2'd2) & (s1_a[17:14] == 4'h4) & (s1_a[9:2] == 8'hFA);      // LDC Rm,DBR (opcode 0x4nFA in the window): not an FPU command
    s1f_sfp  <= FPU & (s1_s == 2'd3) & s1_d[31];
    s1f_sq   <= (s1_a[31:26] == 6'b111000);
    s1f_pg   <= (s1_a[31:16] == 16'hFF00);
    s1f_p4m  <= (s1_a[31:29] == 3'b111) & ~(s1_a[31:23] == 9'h1FF);
    s1f_oraa <= (s1_a[31:26] == 6'b011111);
    s1f_pref <= (s1_s == 2'd3) & ~(FPU & s1_d[31]);
    s1f_ccr  <= (s1_a[31:16] == 16'hFF00) & (s1_s == 2'd2);
    s1f_bem  <= (s1_s == 2'd0) ? (4'b0001 << s1_a[1:0]) : (s1_s == 2'd1) ? (4'b0011 << s1_a[1:0]) : 4'b1111;
    s1f_d32  <= s1_d << (8 * s1_a[1:0]);
    s1f_wa <= s1_a[5:2];
  end
  wire         s1_mv = s1_rdy & ~k_wr_req;
  always_ff @(posedge clk) begin
    s1_rdy <= s1_v & ~s1_mv & ~rst_t;
    if (rst_t) begin s1_v <= 1'b0; k_wr_req <= 1'b0; end
    else begin
      if (core_wr_req & ~s1_v) s1_v <= 1'b1; else if (s1_mv) s1_v <= 1'b0;
      if (s1_mv) k_wr_req <= 1'b1; else if (k_wr_req & k_wr_ready) k_wr_req <= 1'b0;
    end
    if (core_wr_req & ~s1_v) begin s1_a <= core_wr_addr; s1_d <= core_wr_data; s1_s <= core_wr_size; end
    if (s1_mv) begin
      c_wr_addr <= s1_a; k_wr_data <= s1_d; k_wr_size <= s1_s;
      f_dbr <= s1f_dbr; f_sfp <= s1f_sfp; f_sq <= s1f_sq; f_pg <= s1f_pg; f_pref <= s1f_pref; f_ccrw <= s1f_ccr; f_bem <= s1f_bem; f_d32 <= s1f_d32; f_wa <= s1f_wa;
      f_oc <= 1'b0; f_p4 <= s1f_p4m;
      f_ora  <= s1f_oraa & ora_on;
      f_loc  <= s1f_p4m | (s1f_oraa & ora_on);
      f_lp   <= s1f_p4m | (s1f_oraa & ora_on) | s1f_pref;
      f_bus  <= ~s1f_dbr & ~s1f_p4m & ~(s1f_oraa & ora_on) & ~s1f_pref;
      f_sqw  <= s1f_sq & ~s1f_pref & ~s1f_dbr;       // (the DBR store is addressed inside the store queue range 0xE3FCxxxx: it is no store queue data)
      f_oi   <= {ccr[7] ? s1_a[25] : s1_a[13], s1_a[11:2]};
    end
  end
  logic wr_idle;                                                                    // no write of the core is in the write stages or being offered (a register)
  always_ff @(posedge clk) wr_idle <= ~s1_v & ~k_wr_req & ~core_wr_req & ~s1_mv & ~rst_t;
  // ---------------------------------------------------------------- the FPU: commands (stores of the window 0xE3FC0000 | opcode << 2), FP store data (size 3 entries with data[31] = 1), FP reads (uncached loads of the window)
  logic        sw_have, sw_ack, fx_pend, fx_have, fx_havew, fpe_v; logic [31:0] sw_data, fx_data; logic [15:0] fx_irq;
  wire  w_sfp = f_sfp;
  assign c_wr_req  = k_wr_req & ~f_dbr & (~w_sfp | sw_have);
  assign c_wr_data = w_sfp ? sw_data : k_wr_data;
  assign c_wr_size = w_sfp ? 2'd2 : k_wr_size;
  assign k_wr_ready = f_dbr | (c_wr_ready & (~w_sfp | sw_have));
  logic [31:0] dbr; always_ff @(posedge clk) if (k_wr_req & f_dbr) dbr <= k_wr_data;       // DBR (read back through the on-chip register path: dq_cs[7])
  assign sw_ack = k_wr_req & w_sfp & sw_have & c_wr_ready;
  generate if (FPU) begin : g_fpw
    // the coprocessor: commands come through the core's command port (program order, not through the write buffer); the data of an FMOV store comes back in the order of its commands (sw_*)
    fp2_cop fpw (.clk, .rst_in(rst), .cw_v(fpc_v), .cw_ir(fpc_ir), .cw_d(fpc_d), .cw_ready(fpc_rdy),
      .sw_have, .sw_data, .sw_ack,
      .fx_v(fx_pend), .fx_ir(fx_irq), .fx_have, .fx_havew, .fx_data, .fpe_v);
  end else begin : g_nofpw
    assign fpc_rdy = 1'b1; assign sw_have = 1'b1; assign sw_data = 32'd0; assign fx_have = 1'b0; assign fx_havew = 1'b0; assign fx_data = 32'd0; assign fpe_v = 1'b0;
  end endgenerate
`ifdef BU2_FPCDBG
  integer fcyc = 0; always @(posedge clk) begin fcyc <= fcyc + 1;
    if (fpc_v) $display("FPC %0d ir=%04x d=%08x rdy=%b", fcyc, fpc_ir, fpc_d, fpc_rdy);
    if (sw_ack) $display("SWACK %0d data=%08x", fcyc, sw_data);
    if (k_wr_req & w_sfp & ~sw_have) $display("STFPWAIT %0d", fcyc);
    if (core_wr_req & core_wr_ready) $display("CWR %0d a=%08x s=%0d d=%08x", fcyc, core_wr_addr, core_wr_size, core_wr_data);
  end
`endif
  // ---------------------------------------------------------------- on-chip registers of the P4 window
  // the operand cache as RAM (CCR.ORA, bit 5): 0x7C000000-0x7FFFFFFF is an 8 KB RAM, offset {addr[13] (OIX = 0) or addr[25] (OIX = 1), addr[11:0]}; the core takes the region as uncached, the RAM is here
  (* ramstyle = "M10K, no_rw_check" *) logic [7:0] ora_m0 [0:2047]; (* ramstyle = "M10K, no_rw_check" *) logic [7:0] ora_m1 [0:2047];
  (* ramstyle = "M10K, no_rw_check" *) logic [7:0] ora_m2 [0:2047]; (* ramstyle = "M10K, no_rw_check" *) logic [7:0] ora_m3 [0:2047];   // four byte lanes (inferred as block RAM)
  logic [31:0] ora_rd;
  // ---------------------------------------------------------------- the core's data side request: two register stages (raw, then the decoded flags: the address ranges as registers)
  logic        da_v, da_single, da_fx, da_dbr, da_ora, da_p4, da_pgh; logic [6:0] da_csl; logic [31:0] da_addr;      // (da_*: the raw request with its address range flags, formed at the capture)
  assign dd_ready = ~da_v;                                                            // (a register: one request at a time, taken in the clock the core presents it)
  logic        dq_v, dq_single, dq_fx, dq_loc, dq_ora, dq_pg, dq_rd; logic [31:0] dq_addr; logic [10:0] dq_oi;
  wire         da_mv = da_v & ~dq_v;
  (* dont_merge, preserve *) logic [1:0] da_vc, dq_vc; wire [1:0] da_mvc = da_vc & ~dq_vc;       // (private copies of the two flags for the enables of the 32-bit address register and of the RAM index: da_mvc[0], da_mvc[1])
  wire         dd_ok = wr_idle;                                                       // the core's earlier writes have all left the write stages
  logic        loc_p, loc_ora; logic [31:0] loc_d;
  logic [31:0] creg_rd;
  logic [7:0] dq_cs;                                                                  // which on-chip register the request reads (one-hot, registered with the flags)
  assign creg_rd = ({32{dq_cs[0]}} & tea) | ({32{dq_cs[1]}} & ccr) | ({32{dq_cs[2]}} & {22'd0, tra, 2'b00}) | ({32{dq_cs[3]}} & {20'd0, pon ? 12'h000 : expevt}) | ({32{dq_cs[4]}} & {20'd0, intevt})
                 | ({32{dq_cs[5]}} & {27'd0, qacr0, 2'd0}) | ({32{dq_cs[6]}} & {27'd0, qacr1, 2'd0}) | ({32{dq_cs[7]}} & dbr);
  // ---------------------------------------------------------------- read arbiter (as sh4_top): the data side's request is the stage-2 register
  logic d_rd_req, d_rd_burst, d_rd_ready, d_rd_valid; logic [28:0] d_rd_addr;
  logic cand_d; always_ff @(posedge clk) cand_d <= dq_v & dq_rd & dd_ok & ~rst_r;          // (one clock stale: harmless, the request in flight keeps rd_busy up until it is answered)
  assign d_rd_req   = cand_d;
  assign d_rd_addr  = dq_addr[28:0];
  assign d_rd_burst = ~dq_single;
  logic rd_busy, rd_own_i;
  logic ia_v; logic [28:0] ia_addr;                                                  // the instruction side's request: one register stage too (the core sees `ready` as a register)
  // the request to the bus is a register stage of its own (rq_*, held until the bus takes it): data first, one request at a time
  logic rq_v, rq_i, rq_burst, rq_single, rq_half; logic [28:0] rq_addr;
  wire  rq_free = ~rq_v & ~rd_busy;
  wire  take_d  = rq_free & d_rd_req;                                                // (the data side request moves into the request register)
  wire  take_i  = rq_free & ~d_rd_req & ia_v;
  assign d_rd_ready = take_d;
  assign rd_req   = rq_v;
  assign rd_addr  = rq_addr;
  assign rd_burst = rq_burst;
  assign rd_addr_d = rq_addr; assign rd_addr_i = rq_addr; assign rd_burst_d = rq_burst; assign rd_burst_i = rq_burst; assign rd_pick_d = ~rq_i;
  assign i_rd_ready = ~ia_v;
  assign d_rd_valid = rd_valid & rd_busy & ~rd_own_i;
  assign i_rd_valid = rd_valid & rd_busy &  rd_own_i;
  assign i_rd_last  = rd_last;
  logic d_single_q, d_half_q;                                        // the data side request in flight: a single word, which half of the 64-bit beat
  wire  q_iss_fx  = dq_v & dq_fx & ~fx_pend;                                          // (a read of the FPU window: the commands are in the coprocessor's FIFO in program order, nothing to wait for in the write stages)                                 // the request is issued: to the FPU window, to the on-chip registers / the RAM, to the bus
  wire  q_iss_loc = dq_v & dq_loc & ~dq_fx & dd_ok & ~loc_p;
  wire  dq_done   = q_iss_fx | q_iss_loc | d_rd_ready; logic dq_done_q;
  always_ff @(posedge clk) begin
    if (rst_r) begin rd_busy <= 1'b0; rq_v <= 1'b0; da_v <= 1'b0; dq_v <= 1'b0; da_vc <= 2'b00; dq_vc <= 2'b00; ia_v <= 1'b0; dq_done_q <= 1'b0; end
    else begin
      if (take_d) begin rq_v <= 1'b1; rq_i <= 1'b0; rq_burst <= d_rd_burst; rq_single <= dq_single; rq_half <= dq_addr[2]; end
      else if (take_i) begin rq_v <= 1'b1; rq_i <= 1'b1; rq_burst <= 1'b1; rq_single <= 1'b0; rq_half <= 1'b0; end
      else if (rq_v & rd_ready) rq_v <= 1'b0;
      if (rq_v & rd_ready) begin rd_busy <= 1'b1; rd_own_i <= rq_i; d_single_q <= rq_single; d_half_q <= rq_half; end
      if (rd_valid && rd_last) rd_busy <= 1'b0;
      if (i_rd_req & ~ia_v) ia_v <= 1'b1; else if (take_i) ia_v <= 1'b0;
      if (dd_req & ~da_v) da_v <= 1'b1; else if (da_mv) da_v <= 1'b0;
      if (da_mv) dq_v <= 1'b1; else if (dq_done_q) dq_v <= 1'b0;
      for (int k = 0; k < 2; k++) begin if (dd_req & ~da_v) da_vc[k] <= 1'b1; else if (da_mv) da_vc[k] <= 1'b0; if (da_mv) dq_vc[k] <= 1'b1; else if (dq_done_q) dq_vc[k] <= 1'b0; end                     // (cleared one clock after the issue: the busy / pending flags it set block a second issue meanwhile)
      dq_done_q <= dq_done;
    end
    if (i_rd_req & ~ia_v) ia_addr <= i_rd_addr;
    if (take_d) rq_addr <= d_rd_addr; else if (take_i) rq_addr <= ia_addr;
    if (dd_req & ~da_v) begin
      da_addr <= dd_addr; da_single <= dd_single;
      da_dbr <= (dd_addr[31:18] == 14'h38FC) & (dd_addr[17:14] == 4'h0) & (dd_addr[9:2] == 8'hFA);                   // STC DBR,Rn (opcode 0x0nFA in the window)
      da_fx  <= (dd_addr[31:18] == 14'h38FC) & ~((dd_addr[17:14] == 4'h0) & (dd_addr[9:2] == 8'hFA));
      da_ora <= (dd_addr[31:26] == 6'b011111);
      da_p4  <= (dd_addr[31:29] == 3'b111) & ~(dd_addr[31:23] == 9'h1FF);
      da_pgh <= (dd_addr[31:16] == 16'hFF00);
      da_csl <= {dd_addr[7:2] == 6'h0F, dd_addr[7:2] == 6'h0E, dd_addr[7:2] == 6'h0A, dd_addr[7:2] == 6'h09, dd_addr[7:2] == 6'h08, dd_addr[7:2] == 6'h07, dd_addr[7:2] == 6'h03};
    end
    if (da_mvc[0]) begin dq_addr <= da_addr; dq_single <= da_single; end
    if (da_mvc[1]) dq_oi <= {ccr[7] ? da_addr[25] : da_addr[13], da_addr[11:2]};
    if (da_mv) begin
      dq_fx  <= FPU & da_single & da_fx;
      dq_ora <= da_single & da_ora & ora_on;
      dq_loc <= (da_single & da_p4) | (da_single & da_ora & ora_on);
      dq_rd  <= ~((da_single & da_p4) | (da_single & da_ora & ora_on));
      dq_pg  <= da_pgh | (da_dbr & da_single);
      dq_cs  <= {da_dbr & da_single, {7{da_pgh}} & da_csl};
    end
  end
  // data side: 64-bit beats -> 32-bit words (low word first).  A beat arrives at most every second clock (the 100 MHz bus of the SoC behind the 2:1 crossing, tb_top +bgap=2): the beat register `bt_*` holds it
  // for two clocks and the output register takes the low word, then the high word.  Local answers (one word, the clock after the request was issued) go through the same register.
  wire         w0v_i = loc_p | fx_have | d_rd_valid;
  wire  [32:0] w0d_i = loc_p ? {1'b1, loc_ora ? ora_rd : loc_d} : fx_havew ? {1'b1, fx_data} : d_single_q ? {1'b1, d_half_q ? rd_data[63:32] : rd_data[31:0]} : {1'b0, rd_data[31:0]};
  wire         w1v_i = d_rd_valid & ~loc_p & ~fx_have & ~d_single_q;
  logic        bt_v, bt_two, bt_last0, bt_lastb, bt_ph; logic [31:0] bt_lo, bt_hi;
  always_ff @(posedge clk) begin
    bt_v <= w0v_i & ~rst_q; bt_two <= w1v_i & ~rst_q; bt_lo <= w0d_i[31:0]; bt_last0 <= w0d_i[32]; if (w1v_i) begin bt_hi <= rd_data[63:32]; bt_lastb <= rd_last; end
    dd_valid <= 1'b0; dd_last <= 1'b0;
    if (rst_q) begin fx_pend <= 1'b0; loc_p <= 1'b0; bt_ph <= 1'b0; end
    else begin
      loc_p <= q_iss_loc;
      bt_ph <= 1'b0;
      if (bt_v) begin dd_valid <= 1'b1; dd_data <= bt_lo; dd_last <= bt_last0; bt_ph <= bt_two; end
      else if (bt_ph) begin dd_valid <= 1'b1; dd_data <= bt_hi; dd_last <= bt_lastb; end
    end
    if (fx_have) fx_pend <= 1'b0; else if (q_iss_fx) begin fx_pend <= 1'b1; fx_irq <= dq_addr[17:2]; end
    ora_rd <= {ora_m3[dq_oi], ora_m2[dq_oi], ora_m1[dq_oi], ora_m0[dq_oi]};                // (a registered read of the RAM every clock: the captured data is the one of the clock before)
    if (q_iss_loc) begin loc_d <= dq_pg ? creg_rd : 32'd0; loc_ora <= dq_ora; end
  end
  // ---------------------------------------------------------------- write path: store queues, on-chip registers, bus (everything is decided from the stage-2 registers and their flags)
  wire  w_pref = f_pref;
  wire  w_sq   = f_sq;
  wire  w_pg   = f_pg;
  wire  w_oc   = f_oc;
  wire  w_p4   = f_p4;
  wire  w_ora  = f_ora;
  wire  w_loc  = f_loc;                                                                       // consumed here (store queue, registers, dropped)
  logic sq_busy, sq_pre; logic [2:0] sq_ra;      // (sq_ra: the pair of words read next, {queue, pair 0..3})
  logic [1:0] sq_kk; logic [28:5] sq_dest; logic [63:0] sq_o;
  (* dont_merge, preserve *) logic sq_busy_s;       // a private copy of sq_busy for the snoop address mux (sq_busy has a fan-out of 115)
  always_ff @(posedge clk) begin
    if (rst_t) sq_busy_s <= 1'b0; else if (sq_pre) sq_busy_s <= 1'b1; else if (sq_busy & wr_ready & (sq_kk == 2'd3)) sq_busy_s <= 1'b0;
    sn_v <= wr_req & wr_ready & ~rst_t; sn_a <= sq_busy_s ? sq_dest : c_wr_addr[28:5];
  end
  // store queue storage: two queues of eight words, written by byte; a PREF copies the selected queue into a register that leaves as four beats.  Storage: two banks (even / odd words), each four byte lanes of 8 entries {queue, pair}
  // (MLABs, one write enable per lane: 512 flops and the 64-bit 7:1 beat multiplexer before); a beat is the pair {odd word, even word} at the read address sq_ra
  wire [1:0][31:0] sq_rd; wire [31:0] sq_re = sq_rd[0], sq_ro = sq_rd[1];
  genvar sqb, sql;
  generate for (sqb = 0; sqb < 2; sqb++) begin : g_sqb
    for (sql = 0; sql < 4; sql++) begin : g_sql
      bu2_sqlane ln (.clk, .we(sqw_v & (sqw_wa[0] == sqb) & sqw_be[sql]), .wa({sqw_wa[3], sqw_wa[2:1]}), .wd(sqw_d[8*sql +: 8]), .ra(sq_ra), .rd(sq_rd[sqb][8*sql +: 8]));
    end
  end endgenerate
  wire [3:0] w_bem = f_bem;
  wire [31:0] w_d32 = w_sfp ? sw_data : f_d32;
  (* keep *) wire [31:0] w_d32_q = w_sfp ? sw_data : f_d32, w_d32_o = ~w_sfp ? f_d32 : sw_data;   // (an FP store's data comes from the FPU; a private cone for each of the two registers behind it)
  wire  sq_go = k_wr_req & f_sqw & ~sq_busy & (~w_sfp | sw_have);
  logic sqw_v; logic [3:0] sqw_wa; logic [3:0] sqw_be; logic [31:0] sqw_d;              // (the store queue word written one clock after the write is consumed)
  always_ff @(posedge clk) begin sqw_v <= sq_go & ~rst_t; sqw_wa <= f_wa; sqw_be <= w_bem; sqw_d <= w_d32_q; end
  wire [10:0] w_oi = f_oi;
  logic ow_v; logic [10:0] ow_a; logic [3:0] ow_be; logic [31:0] ow_d;                  // (the RAM write one clock after the write is consumed: a read of the RAM waits for `wr_idle`, which is one clock later still)
  always_ff @(posedge clk) begin
    ow_v <= c_wr_req & c_wr_ready & w_ora & ~w_pref & ~rst_t; ow_a <= w_oi; ow_be <= w_bem; ow_d <= w_d32_o;
    if (ow_v) begin
      if (ow_be[0]) ora_m0[ow_a] <= ow_d[7:0];   if (ow_be[1]) ora_m1[ow_a] <= ow_d[15:8];
      if (ow_be[2]) ora_m2[ow_a] <= ow_d[23:16]; if (ow_be[3]) ora_m3[ow_a] <= ow_d[31:24];
    end
  end
  assign wr_req   = sq_busy | (k_wr_req & f_bus & (~w_sfp | sw_have));
  assign wr_addr  = sq_busy ? {sq_dest, sq_kk, 3'b000} : {c_wr_addr[28:3], 3'b000};
  assign wr_data  = sq_busy ? sq_o : {w_d32, w_d32};
  assign wr_be    = sq_busy ? 8'hFF : ({4'b0000, w_bem} << (4 * c_wr_addr[2]));
  assign wr_burst = sq_busy; assign wr_last = sq_busy & (sq_kk == 2'd3);
  wire  pref_sq   = c_wr_req & w_pref & w_sq;
  wire [63:0] sq_nd = {sq_ro, sq_re};      // (the beat at the read address)
  // data cache invalidation: (a store to the address array, 0xF4000000 + 32 * entry, is handled inside the core like OCBI); CCR.OCI and oc_inv drop all lines (the requests wait for the fill FSM to be idle)
  logic oci_p;
  assign ext_all = 1'b1; assign ext_idx = 9'd0; assign ext_v = 1'b0;
  assign c_wr_ready = ~sq_busy & (f_lp | wr_ready);
  always_ff @(posedge clk) begin
    if (rst_t) begin sq_busy <= 1'b0; sq_pre <= 1'b0; sq_kk <= 2'd0; ccr <= 32'd0; qacr0 <= 3'd0; qacr1 <= 3'd0; oci_p <= 1'b0; end
    else begin
      if (k_wr_req & c_wr_ready & f_ccrw) begin
        case (c_wr_addr[7:2])
          6'h07: ccr <= c_wr_data & ~32'h0000_0808;       // (CCR: the bits are kept; OCI / ICI read 0 and are pulses)
          6'h0E: qacr0 <= c_wr_data[4:2];
          6'h0F: qacr1 <= c_wr_data[4:2];
          default: ;
        endcase
      end
      sq_pre <= 1'b0;
      if (sq_pre) begin                                                               // (the queue is copied into the shift register one clock after the PREF was consumed)
        sq_busy <= 1'b1; sq_kk <= 2'd0;
        sq_o <= sq_nd; sq_ra[1:0] <= sq_ra[1:0] + 2'd1;
      end else if (!sq_busy) begin
        if (pref_sq) begin sq_ra <= {c_wr_addr[5], 2'b00}; sq_dest <= {(c_wr_addr[5] ? qacr1 : qacr0), c_wr_addr[25:5]}; sq_pre <= 1'b1; end
      end else if (wr_ready) begin
        sq_kk <= sq_kk + 2'd1; sq_o <= sq_nd; sq_ra[1:0] <= sq_ra[1:0] + 2'd1;
        if (sq_kk == 2'd3) sq_busy <= 1'b0;
      end
    end
  end
`ifdef BU2_TOPDBG
  always @(posedge clk) begin if (dd_valid) $display("DDV %08x last %b", dd_data, dd_last); if (rd_valid) $display("RDV %016x last %b busy %b own_i %b", rd_data, rd_last, rd_busy, rd_own_i); if (dd_req & dd_ready) $display("DDREQ %08x single %b", dd_addr, dd_single); end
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
