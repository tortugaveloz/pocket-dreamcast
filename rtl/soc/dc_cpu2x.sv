// dc_cpu2x: the 200 MHz SH-4 (bu2_top, rtl/bu2) behind a synchronous 2:1 clock crossing, with the port list of sh4_top on the 100 MHz side (docs/soc-cpu200.md).
//
//   clk   100 MHz, the SoC's clock
//   clk2  200 MHz, the CPU's clock: the SAME PLL, one VCO, the rising edges of clk are rising edges of clk2 (a clk2 edge every 5 ns, every second one coincides with a clk edge).
//
// Time is split into cycles of clk2.  An "aligned" edge E0 / E2 / ... is a clk2 edge that is also a clk edge, the edge in between E1 / E3 / ... is the "mid" edge.
// `alq` (clk2 domain) is 1 during the cycle that ENDS at an aligned edge ([E1,E2)) and 0 during the cycle that ends at a mid edge ([E0,E1)).  It is formed from a toggle flop
// of the 100 MHz domain (p100) and its copy in the 200 MHz domain (s_p): after the toggle at E0 the first differs from the second until E1.  That is the only phase information
// the crossing needs, and it is derived from the clocks themselves (there is no phase counter that could be wrong after a reset).
//
// Every channel is a plain register-to-register hop; the STA sees both clocks as related (one PLL) and checks every hop against the 5 ns of the closest edge pair:
//   * 100 -> 200 : direct hops of registers of the 100 MHz domain into registers of the 200 MHz domain (irq_*, nmi, oc_inv, the read answers): 5 ns paths, no exception.  The answer
//     (rd_valid) is sampled at the MID edge only (a 100 MHz register is stable for two clk2 edges: the valid flag of two consecutive beats must not be seen as one), so rd_valid is a
//     one clk2 pulse and a beat comes at most every second CPU clock (bu2_top needs that: its 64 -> 32 bit splitting).
//   * 200 -> 100 : the read and the write request are held in register stages (x2o_*) that are loaded at ALIGNED edges only (rdr / wrr are 1 only in the cycle before an aligned edge,
//     when the stage is empty or dc_top takes its content at that edge), so dc_top sees them for a whole 100 MHz cycle: multicycle path 2 counted from the launch edge (10 ns,
//     core_constraints.sdc); one beat every 100 MHz cycle, the rate dc_top takes them.  The CPU's rd_ready / wr_ready are rdr / wrr (the stage accepted the request).
//   * order: dc_top takes a read only when no write is queued and `wr_req` (= x2o_wv) is 0, so a read the CPU issues behind its writes (bu2_top: `dd_ok`, the write has left the
//     CPU's stages = it is in x2o_w*) is taken after them, as with the 100 MHz CPU.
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
    // ================================================================================== phase
    logic p100;                                   // toggles every clk edge
    always_ff @(posedge clk) p100 <= ~p100;
    logic s_p, alq;                               // clk2 domain
    always_ff @(posedge clk2) begin s_p <= p100; alq <= p100 ^ s_p; end
    wire  nxa = p100 ^ s_p;                       // (the cycle that is running now is the one before the coming aligned edge's cycle: alq is its copy a clk2 later)

    // ================================================================================== the CPU's inputs (clk2 domain)
    logic [1:0] rn_s, mn_s;
    logic       irq_q, nmi_q, oc_s, oc_p, oc_f; logic [3:0] lvl_q; logic [11:0] code_q;
    always_ff @(posedge clk2) begin
        rn_s <= {rn_s[0], rst_n}; mn_s <= {mn_s[0], man_rst_n};
        irq_q <= irq_req; lvl_q <= irq_lvl; code_q <= irq_code; nmi_q <= nmi_req;
        oc_s <= oc_inv; oc_p <= oc_s; oc_f <= oc_s & ~oc_p;            // (oc_inv is a clk pulse: it is seen on two clk2 edges; the CPU flips its cache epoch on EVERY clk2 cycle it is high)
    end
    wire rst2 = ~rn_s[1];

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
    // (bu2_top's three read addresses / burst flags are one register each: the stage keeps one copy)
    assign irq_ack = 1'b0; assign irq_ack_nmi = 1'b0;            // (dc_top does not use them)
    always_ff @(posedge clk) sleeping <= c_sleeping;

    // ================================================================================== requests: clk2 -> clk through stages loaded at aligned edges (x2o_*)
    // A stage is loaded only in the clk2 cycle that ends at an aligned edge (`rdr` / `wrr` are 1 only then), so its content is stable for a whole clk cycle and dc_top (clk) samples it
    // at the next aligned edge: a 200 -> 100 path with 10 ns (multicycle path 2 counted from the launch edge, core_constraints.sdc).  `rdr` / `wrr` = the CPU's rd_ready / wr_ready:
    // the stage is empty, or dc_top takes its content at the coming aligned edge (dc_top's rd_ready / wr_ready are flop-driven and stable from E0 to E2, so their value sampled at the
    // mid edge E1 is the value at E2: a request that is in the stage is accepted at E2 exactly when `rd_req & rd_ready`, `wr_req & wr_ready` of dc_top say so).
    logic rdr, wrr;
    logic x2o_rv; logic [28:0] x2o_ra; logic x2o_rb, x2o_rp;
    logic x2o_wv; logic [28:0] x2o_wa; logic [63:0] x2o_wd; logic [7:0] x2o_wbe; logic x2o_wb, x2o_wl;
    always_ff @(posedge clk2) begin
        rdr <= ~rst2 & nxa & (~x2o_rv | rd_ready);
        wrr <= ~rst2 & nxa & (~x2o_wv | wr_ready);
        if (rst2) begin x2o_rv <= 1'b0; x2o_wv <= 1'b0; end
        else begin
            if (rdr) x2o_rv <= c_rd_req;                         // (a request that was in the stage was taken at this aligned edge, or the stage was empty)
            if (wrr) x2o_wv <= c_wr_req;
        end
        if (rdr) begin x2o_ra <= c_rd_addr; x2o_rb <= c_rd_burst; x2o_rp <= c_rd_pick; end
        if (wrr) begin x2o_wa <= c_wr_addr; x2o_wd <= c_wr_data; x2o_wbe <= c_wr_be; x2o_wb <= c_wr_burst; x2o_wl <= c_wr_last; end
    end
    assign c_rd_ready = rdr; assign c_wr_ready = wrr;
    assign rd_req = x2o_rv; assign rd_addr = x2o_ra; assign rd_addr_d = x2o_ra; assign rd_addr_i = x2o_ra;
    assign rd_burst = x2o_rb; assign rd_burst_d = x2o_rb; assign rd_burst_i = x2o_rb; assign rd_pick_d = x2o_rp;
    assign wr_req = x2o_wv; assign wr_addr = x2o_wa; assign wr_data = x2o_wd; assign wr_be = x2o_wbe; assign wr_burst = x2o_wb; assign wr_last = x2o_wl;

    // ================================================================================== read answer: clk -> clk2 (sampled at the mid edge)
    logic rv, rl; logic [63:0] rdat;
    always_ff @(posedge clk2) begin rv <= ~alq & rd_valid; rl <= rd_last; rdat <= rd_data; end
    assign c_rd_valid = rv; assign c_rd_last = rl; assign c_rd_data = rdat;

    // ================================================================================== observation (simulation: BU2_DBG gives bu2_top the retire trace)
`ifdef BU2_DBG
    logic u0, u1; logic [31:0] pc0, pcs;
    always_ff @(posedge clk2) begin u0 <= c_ret_n[0]; u1 <= u0; if (c_ret_n[0]) pc0 <= c_dbg_pc; end      // (two successive CPU clocks per clk edge, none counted twice)
    always_ff @(posedge clk) begin ret_n <= {1'b0, u0} + {1'b0, u1}; dbg_pc <= pc0; end
`else
    assign ret_n = 2'd0; assign dbg_pc = 32'd0;
`endif
endmodule
