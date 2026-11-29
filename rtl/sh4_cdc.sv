// sh4_cdc.sv : the SH-4's bus channels (docs/cpu.md 3.6) between the CPU's own clock `cc` and the console's clock `sc`
// (docs/cpu-perf.md, "clock"). Both clocks come from one PLL but their ratio is not an integer, so every signal crosses
// through Gray-coded pointers and two-flop synchronisers (the groups are declared asynchronous in the SDC).
//
//   CPU -> console : ONE in-order command queue for reads and writes (a read stays behind the writes before it, exactly as
//                    the glue's "a read is taken only when no write is queued" rule requires). 104 bits wide: a read uses
//                    {addr, burst}, a write all of it. The console side takes the head through a register (o_*).
//   console -> CPU : the read response beats {last, data}, in order, no backpressure (one read is outstanding, a line is
//                    4 beats, the queue holds 16).
//   status         : interrupt request (req, level, code), NMI, the operand-cache invalidate pulse and `sleeping` get their
//                    own small crossings (below).
// Latency: about three clocks of the receiving side for each direction (two synchroniser stages and the output register).
`default_nettype none
module sh4_cdc #(parameter int AW = 4) (          // queue depth 2**AW (one entry stays unused)
    input  wire         cc, c_rst,                // CPU clock, reset (synchronous to cc)
    input  wire         sc, s_rst,                // console clock, reset (synchronous to sc)
    // ---- CPU side: sh4_top's bus ports
    input  wire         c_rd_req,
    input  wire  [28:0] c_rd_addr,
    input  wire         c_rd_burst,
    output logic        c_rd_ready,
    output logic        c_rd_valid,
    output logic [63:0] c_rd_data,
    output logic        c_rd_last,
    input  wire         c_wr_req,
    input  wire  [28:0] c_wr_addr,
    input  wire  [63:0] c_wr_data,
    input  wire  [7:0]  c_wr_be,
    input  wire         c_wr_burst, c_wr_last,
    output logic        c_wr_ready,
    // ---- console side: dc_top's CPU port
    output logic        s_rd_req,
    output logic [28:0] s_rd_addr,
    output logic        s_rd_burst,
    input  wire         s_rd_ready,
    input  wire         s_rd_valid,
    input  wire  [63:0] s_rd_data,
    input  wire         s_rd_last,
    output logic        s_wr_req,
    output logic [28:0] s_wr_addr,
    output logic [63:0] s_wr_data,
    output logic [7:0]  s_wr_be,
    output logic        s_wr_burst, s_wr_last,
    input  wire         s_wr_ready
);
    localparam int CW = 104;                      // {wr, burst, last, be[7:0], addr[28:0], data[63:0]}
    localparam int RW = 65;                       // {last, data}
    function automatic logic [AW:0] gray(input logic [AW:0] b); return b ^ (b >> 1); endfunction
    function automatic logic [AW:0] bin(input logic [AW:0] g);
        logic [AW:0] r; r[AW] = g[AW];
        for (int i = AW - 1; i >= 0; i--) r[i] = r[i + 1] ^ g[i];
        return r;
    endfunction

    // ================================================================================ command queue, CPU -> console
    (* ramstyle = "MLAB, no_rw_check" *) logic [CW-1:0] cmem [1 << AW];
    logic [AW:0] cwp, cwp_g;                       // CPU side: write pointer (binary and Gray, both registers)
    logic [AW:0] crp_g1, crp_g2;                   // the console's read pointer, two flops in cc
    logic [AW:0] crp, crp_g_q;                     // console side: read pointer (binary, Gray)
    logic        cfull;                            // a register: the queue holds >= 2**AW - 1 entries
    wire         cpush = c_wr_req ? !cfull : (c_rd_req && !cfull);
    assign c_wr_ready = !cfull;
    assign c_rd_ready = !cfull && !c_wr_req;
    wire  [CW-1:0] c_entry = c_wr_req ? {1'b1, c_wr_burst, c_wr_last, c_wr_be, c_wr_addr, c_wr_data}
                                      : {1'b0, c_rd_burst, 1'b0, 8'd0, c_rd_addr, 64'd0};
    wire  [AW:0] cwp_n = cwp + (cpush ? 1'b1 : 1'b0);
    wire  [AW:0] crp_b = bin(crp_g2);
    always_ff @(posedge cc) begin
        if (cpush) cmem[cwp[AW-1:0]] <= c_entry;
        crp_g1 <= crp_g_q; crp_g2 <= crp_g1;
        if (c_rst) begin cwp <= '0; cwp_g <= '0; cfull <= 1'b0; crp_g1 <= '0; crp_g2 <= '0; end
        else begin
            cwp <= cwp_n; cwp_g <= gray(cwp_n);
            cfull <= (cwp_n - crp_b) >= (AW + 1)'((1 << AW) - 1);
        end
    end
    // console side
    logic [AW:0] cwp_g1, cwp_g2;                   // the CPU's write pointer, two flops in sc
    logic        o_v;
    logic [CW-1:0] o_d;
    wire         c_empty = crp_g_q == cwp_g2;
    wire         o_wr    = o_d[CW-1];
    wire         o_take  = o_v && (o_wr ? s_wr_ready : s_rd_ready);
    wire         cload   = !c_empty && (!o_v || o_take);
    wire  [AW:0] crp_n   = crp + 1'b1;
    always_ff @(posedge sc) begin
        cwp_g1 <= cwp_g; cwp_g2 <= cwp_g1;
        if (s_rst) begin crp <= '0; crp_g_q <= '0; o_v <= 1'b0; cwp_g1 <= '0; cwp_g2 <= '0; end
        else begin
            if (cload) begin crp <= crp_n; crp_g_q <= gray(crp_n); o_v <= 1'b1; end
            else if (o_take) o_v <= 1'b0;
        end
        if (cload) o_d <= cmem[crp[AW-1:0]];
    end
    assign s_wr_req = o_v && o_wr;
    assign s_rd_req = o_v && !o_wr;
    assign {s_wr_burst, s_wr_last, s_wr_be, s_wr_addr, s_wr_data} = o_d[CW-2:0];
    assign s_rd_addr  = o_d[63+29:64];
    assign s_rd_burst = o_d[CW-2];

    // ================================================================================ response queue, console -> CPU
    (* ramstyle = "MLAB, no_rw_check" *) logic [RW-1:0] rmem [1 << AW];
    logic [AW:0] rwp, rwp_g;                       // console side
    always_ff @(posedge sc) begin
        if (s_rd_valid) rmem[rwp[AW-1:0]] <= {s_rd_last, s_rd_data};
        if (s_rst) begin rwp <= '0; rwp_g <= '0; end
        else if (s_rd_valid) begin rwp <= rwp + 1'b1; rwp_g <= gray(rwp + 1'b1); end
    end
    logic [AW:0] rrp, rrp_g;                       // CPU side
    logic [AW:0] rwp_g1, rwp_g2;
    wire         r_empty = rrp_g == rwp_g2;
    wire  [AW:0] rrp_n = rrp + 1'b1;
    always_ff @(posedge cc) begin
        rwp_g1 <= rwp_g; rwp_g2 <= rwp_g1;
        if (c_rst) begin rrp <= '0; rrp_g <= '0; c_rd_valid <= 1'b0; rwp_g1 <= '0; rwp_g2 <= '0; end
        else begin
            c_rd_valid <= !r_empty;
            if (!r_empty) begin rrp <= rrp_n; rrp_g <= gray(rrp_n); end
        end
        if (!r_empty) {c_rd_last, c_rd_data} <= rmem[rrp[AW-1:0]];
    end
endmodule

// A level (a request with its level and code, the NMI, `sleeping`) from the console clock to the CPU clock.
// Multi-bit payloads change only while the flag is low for long enough for the receiver to see it low (`HOLD` console clocks
// each side of a change), so the CPU never samples a mixture.
module sh4_cdc_irq #(parameter int HOLD = 6) (
    input  wire         sc, s_rst,
    input  wire         s_req,
    input  wire  [15:0] s_pay,                     // {level, code}
    input  wire         s_nmi,
    input  wire         s_inv,                     // a one-clock pulse: the operand cache's invalidate
    input  wire         cc, c_rst,
    output logic        c_req,
    output logic [15:0] c_pay,
    output logic        c_nmi,
    output logic        c_inv
);
    // ---- console side: the exported payload follows the input only after the flag has been low for HOLD clocks, and the flag
    //      rises only after the payload has been steady for HOLD clocks
    logic [15:0] x_pay;
    logic        x_req;
    logic [3:0]  cnt;
    always_ff @(posedge sc) begin
        if (s_rst) begin x_req <= 1'b0; x_pay <= '0; cnt <= '0; end
        else if (x_req) begin
            if (!s_req || s_pay != x_pay) begin x_req <= 1'b0; cnt <= 4'd0; end
        end else if (cnt != 4'(HOLD)) cnt <= cnt + 4'd1;
        else if (s_pay != x_pay) begin x_pay <= s_pay; cnt <= 4'd0; end
        else if (s_req) x_req <= 1'b1;
    end
    // the payload bits cross as they are (the flag decides when they count)
    logic [1:0] rq;
    logic [15:0] pay_q;
    always_ff @(posedge cc) begin
        rq <= {rq[0], x_req}; pay_q <= x_pay;
        if (c_rst) rq <= 2'b00;
    end
    assign c_req = rq[1];
    assign c_pay = pay_q;
    // ---- NMI and the pulse
    logic [1:0] nq;
    always_ff @(posedge cc) begin nq <= {nq[0], s_nmi}; if (c_rst) nq <= 2'b00; end
    assign c_nmi = nq[1];
    // the invalidate pulse is at least one console clock long and the CPU clock is not slower: a level through two flops
    logic [1:0] iq;
    logic       inv_q;
    always_ff @(posedge sc) inv_q <= s_inv;
    always_ff @(posedge cc) begin iq <= {iq[0], inv_q}; if (c_rst) iq <= 2'b00; end
    assign c_inv = iq[1];
endmodule

// `sleeping` (a status) from the CPU clock to the console clock.
module sh4_cdc_st (input wire sc, input wire d, output logic q);
    logic q1;
    always_ff @(posedge sc) begin q1 <= d; q <= q1; end
endmodule
`default_nettype wire
