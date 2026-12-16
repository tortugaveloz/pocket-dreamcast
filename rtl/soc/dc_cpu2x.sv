// dc_cpu2x: the incremental SH-4 (bu2_top, rtl/bu2) on its own clock `clk2` behind an ASYNCHRONOUS crossing to the SoC's clock `clk`, with the port list of sh4_top on the clk side
// (docs/soc200.md section 10).
//
//   clk   100 MHz, the SoC's clock
//   clk2  the CPU's clock, 150 - 167 MHz: another output of the same PLL, but the crossing does not use that: no phase, no ratio, only dual-clock FIFOs with gray pointers and toggle handshakes
//
//   * requests (clk2 -> clk): ONE in-order FIFO of read and write requests (u_rq).  A word is {write, burst, pick, last, be, addr, data}; a read puts its address in `addr`.  Program order
//     is the FIFO's order, so a read that the CPU issues behind its writes (bu2_top: `dd_ok`, the write has left the CPU = it is in the FIFO) is taken by dc_top after them.  If a read and a
//     write are presented in the same clk2 cycle the write goes first (dc_top's rule: a read is taken only when no write is at its port).  The CPU's wr_ready is the FIFO's not-full register;
//     rd_ready is the same and "no write request this cycle".  On the clk side the FIFO's output is a register stage (o_*): dc_top's rd_req / wr_req come from registers.
//   * answers (clk -> clk2): a FIFO (u_ra) of {last, data} written with every rd_valid beat (no flow control: the CPU has one read outstanding and the FIFO holds 32 beats); the clk2 side
//     hands the beats to bu2_top as a one-cycle rd_valid pulse with at least one idle cycle between two pulses (bu2_top's 64 -> 32 bit split takes a beat every second clock).
//   * interrupts: {nmi, irq_req, irq_lvl, irq_code} cross as ONE bus (a coherent value): the clk side holds a copy (ib_tx) that changes only after a toggle (ib_t) has gone over, at most every
//     8 clk cycles; the clk2 side takes the copy when it sees the toggle through two flip-flops.  oc_inv (a one-cycle pulse) is a toggle too; `sleeping` and the resets are two-flop synchronisers.
//   Latency (clk2 -> clk about 2.5 clk cycles, clk -> clk2 about 2.5 clk2 cycles) is what the gray pointers cost: two flip-flops of the destination clock and the pointer compare.
//   SDC (pocket/target/core_constraints.sdc): the gray pointer hops and the toggles are max-delay paths without hold check, the bus copy ib_tx and the synchronisers are false paths.
module dc_cpu2x #(
    parameter bit FPU      = 1'b1,
    parameter bit FIPR_SER = 1'b1,
    parameter bit OBS      = 1'b0,
    parameter bit ORA      = 1'b0                  // the operand cache as RAM (CCR.ORA): the 100 MHz CPU has none, so the SoC drops its 8 M10K
) (
    input  logic        clk,
    input  logic        clk2,
    input  logic        rst_n,                     // clk domain (dc_top: synchronised)
    input  logic        man_rst_n,
    input  logic        oc_inv,
    input  logic        irq_req,
    input  logic [3:0]  irq_lvl,
    input  logic [11:0] irq_code,
    input  logic        nmi_req,
    output logic        irq_ack,
    output logic        irq_ack_nmi,
    output logic        sleeping,
    output logic        rd_req,
    output logic [28:0] rd_addr, rd_addr_d, rd_addr_i,
    output logic        rd_burst_d, rd_burst_i, rd_pick_d, rd_burst,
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
    output logic [1:0]  ret_n,                     // observation (simulation with BU2_DBG): the instructions retired in the last two CPU clocks and the last retired pc
    output logic [31:0] dbg_pc
);
    // ================================================================================== resets (clk2 domain)
    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED" *) logic [1:0] rn_s, mn_s;
    always_ff @(posedge clk2) begin rn_s <= {rn_s[0], rst_n}; mn_s <= {mn_s[0], man_rst_n}; end
    wire rst2 = ~rn_s[1];
    wire rstc = ~rst_n;

    // ================================================================================== interrupts and oc_inv: clk -> clk2
    logic [17:0] ib_tx;                           // {nmi, req, lvl, code}: the copy, changes only behind a toggle
    logic        ib_t; logic [2:0] ib_w;
    wire  [17:0] ib_now = {nmi_req, irq_req, irq_lvl, irq_code};
    logic        oc_t;
    always_ff @(posedge clk) begin
        if (rstc) begin ib_tx <= '0; ib_t <= 1'b0; ib_w <= 3'd0; oc_t <= 1'b0; end
        else begin
            if (ib_w != 3'd0) ib_w <= ib_w - 3'd1;
            else if (ib_now != ib_tx) begin ib_tx <= ib_now; ib_t <= ~ib_t; ib_w <= 3'd7; end
            if (oc_inv) oc_t <= ~oc_t;
        end
    end
    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED" *) logic [2:0] ib_s, oc_s;                       // clk2: two synchronising flip-flops and the previous value
    logic       irq_q, nmi_q, oc_f; logic [3:0] lvl_q; logic [11:0] code_q;
    always_ff @(posedge clk2) begin
        ib_s <= {ib_s[1:0], ib_t}; oc_s <= {oc_s[1:0], oc_t};
        oc_f <= oc_s[2] ^ oc_s[1];                // (a one-cycle pulse: the CPU flips its cache epoch on EVERY cycle it is high)
        if (rst2) begin irq_q <= 1'b0; nmi_q <= 1'b0; lvl_q <= '0; code_q <= '0; end
        else if (ib_s[2] ^ ib_s[1]) {nmi_q, irq_q, lvl_q, code_q} <= ib_tx;
    end

    // ================================================================================== the CPU
    logic        c_rd_req, c_rd_burst, c_rd_pick, c_sleeping;
    logic [28:0] c_rd_addr;
    logic        c_rd_ready, c_rd_valid, c_rd_last; logic [63:0] c_rd_data;
    logic        c_wr_req, c_wr_burst, c_wr_last, c_wr_ready; logic [28:0] c_wr_addr; logic [63:0] c_wr_data; logic [7:0] c_wr_be;
    logic        c_ack, c_ack_nmi;
    logic [1:0]  c_ret_n; logic [31:0] c_dbg_pc; logic [35:0] c_dbg_st; logic c_trc_v; logic [31:0] c_trc_pc;
    logic [28:0] c_rd_addr_d, c_rd_addr_i; logic c_rd_burst_d, c_rd_burst_i;
`ifdef CPU_VQM
    // (the CPU as a mapped netlist synthesized on its own with the speed technique of the CPU campaign, tools/cpu200_vqm.sh: FPU 1, FIPR_SER 1, FP2 1, COP2 1, OBS 0, ORA 0)
    bu2_cpu u_cpu (
        .clk(clk2), .rst_n(rn_s[1]), .man_rst_n(mn_s[1]), .oc_inv(oc_f),
        .irq_req(irq_q), .irq_lvl(lvl_q), .irq_code(code_q), .nmi_req(nmi_q), .irq_ack(c_ack), .irq_ack_nmi(c_ack_nmi), .sleeping(c_sleeping),
        .rd_req(c_rd_req), .rd_addr(c_rd_addr), .rd_addr_d(c_rd_addr_d), .rd_addr_i(c_rd_addr_i), .rd_burst_d(c_rd_burst_d), .rd_burst_i(c_rd_burst_i), .rd_pick_d(c_rd_pick), .rd_burst(c_rd_burst),
        .rd_ready(c_rd_ready), .rd_valid(c_rd_valid), .rd_data(c_rd_data), .rd_last(c_rd_last),
        .wr_req(c_wr_req), .wr_addr(c_wr_addr), .wr_data(c_wr_data), .wr_be(c_wr_be), .wr_burst(c_wr_burst), .wr_last(c_wr_last), .wr_ready(c_wr_ready));
    assign c_ret_n = 2'd0; assign c_dbg_pc = 32'd0;
`else
    bu2_top #(.FPU(FPU), .FIPR_SER(FIPR_SER), .FP2(1'b1), .COP2(1'b1), .OBS(OBS), .ORA(ORA)) u_cpu (
        .clk(clk2), .rst_n(rn_s[1]), .man_rst_n(mn_s[1]), .big_endian(1'b0), .oc_inv(oc_f),
        .irq_req(irq_q), .irq_lvl(lvl_q), .irq_code(code_q), .nmi_req(nmi_q), .nmi_bl_en(1'b0), .irq_ack(c_ack), .irq_ack_nmi(c_ack_nmi), .sleeping(c_sleeping),
        .rd_req(c_rd_req), .rd_addr(c_rd_addr), .rd_addr_d(c_rd_addr_d), .rd_addr_i(c_rd_addr_i), .rd_burst_d(c_rd_burst_d), .rd_burst_i(c_rd_burst_i), .rd_pick_d(c_rd_pick), .rd_burst(c_rd_burst),
        .rd_ready(c_rd_ready), .rd_valid(c_rd_valid), .rd_data(c_rd_data), .rd_last(c_rd_last),
        .wr_req(c_wr_req), .wr_addr(c_wr_addr), .wr_data(c_wr_data), .wr_be(c_wr_be), .wr_burst(c_wr_burst), .wr_last(c_wr_last), .wr_ready(c_wr_ready),
        .ret_n(c_ret_n), .dbg_pc(c_dbg_pc), .dbg_st(c_dbg_st), .trc_v(c_trc_v), .trc_pc(c_trc_pc));
`endif
    // (bu2_top's three read addresses / burst flags are one register each: the FIFO keeps one copy)
    assign irq_ack = 1'b0; assign irq_ack_nmi = 1'b0;            // (dc_top does not use them)
    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED" *) logic [1:0] slp_s;
    always_ff @(posedge clk) begin slp_s <= {slp_s[0], c_sleeping}; sleeping <= slp_s[1]; end

    // ================================================================================== requests: clk2 -> clk, one in-order FIFO
    // word = {wr, burst, pick, last, be[7:0], addr[28:0], data[63:0]}  (a read: wr 0, burst, pick, addr; the rest 0)
    localparam int RQW = 1 + 1 + 1 + 1 + 8 + 29 + 64;
    logic          rq_full;                       // clk2 domain register
    wire           rq_pw = c_wr_req & ~rq_full;                      // a write goes in
    wire           rq_pr = ~c_wr_req & c_rd_req & ~rq_full;          // a read goes in (when no write is presented)
    wire  [RQW-1:0] rq_wd = c_wr_req ? {1'b1, c_wr_burst, 1'b0, c_wr_last, c_wr_be, c_wr_addr, c_wr_data}
                                     : {1'b0, c_rd_burst, c_rd_pick, 1'b0, 8'd0, c_rd_addr, 64'd0};
    logic          fo_v; logic [RQW-1:0] fo_d;                       // the FIFO's output (clk domain)
    logic          fo_pop;
    dc_xfifo #(.W(RQW), .AW(5)) u_rq (
        .wclk(clk2), .wrst(rst2), .wr(rq_pw | rq_pr), .wd(rq_wd), .wfull(rq_full),
        .rclk(clk), .rrst(rstc), .rv(fo_v), .rq(fo_d), .rpop(fo_pop));
    assign c_wr_ready = ~rq_full;
    assign c_rd_ready = ~rq_full & ~c_wr_req;

    // the register stage towards dc_top
    logic          o_v, o_w, o_b, o_p, o_l; logic [7:0] o_be; logic [28:0] o_a; logic [63:0] o_d;
    wire           o_take = o_v & (o_w ? wr_ready : rd_ready);
    wire           o_free = ~o_v | o_take;
    assign fo_pop = fo_v & o_free;
    always_ff @(posedge clk) begin
        if (rstc) o_v <= 1'b0;
        else if (o_free) o_v <= fo_v;
        if (o_free & fo_v) {o_w, o_b, o_p, o_l, o_be, o_a, o_d} <= fo_d;
    end
    assign rd_req = o_v & ~o_w; assign rd_addr = o_a; assign rd_addr_d = o_a; assign rd_addr_i = o_a;
    assign rd_burst = o_b; assign rd_burst_d = o_b; assign rd_burst_i = o_b; assign rd_pick_d = o_p;
    assign wr_req = o_v & o_w; assign wr_addr = o_a; assign wr_data = o_d; assign wr_be = o_be; assign wr_burst = o_b; assign wr_last = o_l;

    // ================================================================================== read answers: clk -> clk2
    logic          ra_v, ra_l; logic [64:0] ra_q; logic ra_pop;
    wire           ra_full_unused;
    dc_xfifo #(.W(65), .AW(5)) u_ra (
        .wclk(clk), .wrst(rstc), .wr(rd_valid), .wd({rd_last, rd_data}), .wfull(ra_full_unused),
        .rclk(clk2), .rrst(rst2), .rv(ra_v), .rq(ra_q), .rpop(ra_pop));
    logic rvq; logic rl; logic [63:0] rdat;
    assign ra_pop = ra_v & ~rvq;                                     // (a beat goes out at most every second clk2 cycle)
    always_ff @(posedge clk2) begin
        rvq <= ra_pop & ~rst2;
        if (ra_pop) begin rl <= ra_q[64]; rdat <= ra_q[63:0]; end
    end
    assign c_rd_valid = rvq; assign c_rd_last = rl; assign c_rd_data = rdat;

    // ================================================================================== observation (simulation: BU2_DBG gives bu2_top the retire trace; clk2 counters read by the clk side, no timing meaning)
`ifdef BU2_DBG
    logic [1:0] rcnt, rcnt_p; logic [31:0] pc0;
    always_ff @(posedge clk2) begin if (c_ret_n[0]) begin rcnt <= rcnt + 2'd1; pc0 <= c_dbg_pc; end end
    always_ff @(posedge clk) begin rcnt_p <= rcnt; ret_n <= rcnt - rcnt_p; dbg_pc <= pc0; end
`else
    assign ret_n = 2'd0; assign dbg_pc = 32'd0;
`endif
endmodule
