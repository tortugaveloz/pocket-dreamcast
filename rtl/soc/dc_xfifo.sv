// dc_xfifo: a dual-clock FIFO (the clock crossing of dc_cpu2x, docs/soc200.md section 10).  Independent write and read clocks (any frequency ratio), a RAM written in the write clock's
// domain and read in the read clock's, gray-coded pointers through two flip-flop synchronisers (wg1/wg2: the write pointer into the read domain, rg1/rg2: the read pointer into the write
// domain).  The read side is "show ahead": `rq` is the oldest entry whenever `rv` is 1; `rpop` (a single-cycle pulse, only while rv is 1) removes it, `rq` / `rv` are those of the next entry
// in the clock after (the RAM's read address is rb + rpop, its output register is the M10K's own).  The write side: `wr` writes an entry (the caller never writes while `wfull`: it is a register).
// Reset: both sides must be reset (wrst in the write domain, rrst in the read domain) while nothing is written; the pointers restart at 0.
// Timing: the RAM's write -> read is not a timed path (the read of an entry happens at least two read clocks after its write); the gray pointers' hops are the only timed crossings (SDC: set_max_delay
// datapath only, hold not checked: core_constraints.sdc); a gray pointer changes one bit a step, so a pointer sampled in the middle of a change is the old or the new value.
module dc_xfifo #(
    parameter int W  = 8,
    parameter int AW = 4,
`ifdef XF_SLOW
    parameter bit FAST = 1'b0                                                          // 0: a registered flag (one read clock more of latency)
`else
    parameter bit FAST = 1'b1                                                          // 1: rv is the pointer compare itself (no register: one read clock less of latency)
`endif
) (
    input  logic          wclk, wrst,
    input  logic          wr,
    input  logic [W-1:0]  wd,
    output logic          wfull,
    input  logic          rclk, rrst,
    output logic          rv,
    output logic [W-1:0]  rq,
    input  logic          rpop
);
    (* ramstyle = "M10K, no_rw_check" *) logic [W-1:0] mem [0:(1 << AW) - 1];
    // ---- write side
    logic [AW:0] wb, wg;
    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED" *) logic [AW:0] rg1;
    logic [AW:0] rg2;
    logic [AW:0] rg;                                                                   // (read domain, below)
    wire  [AW:0] wbn = wb + 1'b1;
    wire  [AW:0] wgn = wbn ^ (wbn >> 1);
    always_ff @(posedge wclk) if (wr) mem[wb[AW-1:0]] <= wd;
    always_ff @(posedge wclk) begin
        rg1 <= rg; rg2 <= rg1;
        if (wrst) begin wb <= '0; wg <= '0; wfull <= 1'b0; end
        else begin
            if (wr) begin wb <= wbn; wg <= wgn; end
            wfull <= ((wr ? wgn : wg) == {~rg2[AW:AW-1], rg2[AW-2:0]});
        end
    end
    // ---- read side
    logic [AW:0] rb, wg2;
    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED" *) logic [AW:0] wg1;
    wire  [AW:0] ra  = rb + {{AW{1'b0}}, rpop};                                        // the entry shown in the next clock
    wire  [AW:0] rag = ra ^ (ra >> 1);
    always_ff @(posedge rclk) rq <= mem[ra[AW-1:0]];
    always_ff @(posedge rclk) begin
        wg1 <= wg; wg2 <= wg1;
        if (rrst) begin rb <= '0; rg <= '0; rv_q <= 1'b0; end
        else begin rb <= ra; rg <= rag; rv_q <= (rag != wg2); end
    end
    // (FAST: the entry shown is read from the RAM two read clocks at least after its write: the pointer that says it is there passes two flip-flops of the read clock; the RAM output register
    //  holds mem[rb] one clock after the address, so `rg != wg2` is exact in the clock after it was loaded)
    logic rv_q;
    assign rv = FAST ? (rg != wg2) : rv_q;
endmodule
