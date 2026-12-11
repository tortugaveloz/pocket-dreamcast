// tb_vmem.sv : rtl/mem/dc_vmem.sv (the video-memory port on the two PSRAMs) with the pads and two behavioural chips with
// the datasheet's timings (cram_model.sv), in real time: clk 100 MHz, clkp 50 MHz, rising edges together. Reads and
// writes of both views, single beats and bursts, byte enables, random; every byte read is compared with a reference
// written from the console's two views of the memory (docs/soc.md 2.2: byte A of the 32-bit view is byte
// {A[21:2], A[22], A[1:0]} of the 64-bit view). Verilator --timing: sim/mem/Makefile (make vmem).
`timescale 1ns/1ps

module tb_vmem #(
    parameter int  N_RAND  = 600,
    parameter int  SKEW_R  = 0,
    parameter int  SKEW_W  = 0,
    parameter real D_OUT   = 4.0,
    parameter real D_CK    = 4.0,
    parameter real D_IN    = 2.0,
    parameter real D_FLY   = 0.5,
    parameter real T_ACLK  = 9.0
) ();
logic clk = 0, clkp = 0, rst = 1, wake = 0;
integer k = 0;
always begin
    #5;
    k++;
    clk  = (k % 2) == 0;
    clkp = (k % 4) < 2;
end

// ---- the DUT
logic        rd_req = 0, rd_burst = 0, rd_v32 = 0, rd_long = 0;
logic        lg_req = 0;                 // the next read is a long one
logic [23:3] rd_addr = 0;
wire         rd_ready, rd_valid, rd_last;
wire  [63:0] rd_data;
logic        wr_req = 0, wr_burst = 0, wr_last = 0, wr_v32 = 0, wr_long = 0;
logic        lg_wr = 0;                  // the next write burst is a long one (16 beats, 32-bit view, 128-byte block)
logic [23:3] wr_addr = 0;
logic [63:0] wr_data = 0;
logic [7:0]  wr_be = 0;
wire         wr_ready, ready;
wire [21:16] c0_a, c1_a;
wire [15:0]  c0_dq, c1_dq;
wire c0_clk, c1_clk, c0_adv, c1_adv, c0_cre, c1_cre, c0_ce0, c0_ce1, c1_ce0, c1_ce1, c0_oe, c1_oe, c0_we, c1_we, c0_ub, c0_lb, c1_ub, c1_lb;

dc_vmem dut (.clk, .clkp, .rst, .wake, .ready,
    .vram_rd_req(rd_req), .vram_rd_addr(rd_addr), .vram_rd_burst(rd_burst), .vram_rd_v32(rd_v32), .vram_rd_long(rd_long), .vram_rd_ready(rd_ready),
    .vram_rd_valid(rd_valid), .vram_rd_data(rd_data), .vram_rd_last(rd_last),
    .vram_wr_req(wr_req), .vram_wr_addr(wr_addr), .vram_wr_data(wr_data), .vram_wr_be(wr_be), .vram_wr_burst(wr_burst),
    .vram_wr_last(wr_last), .vram_wr_v32(wr_v32), .vram_wr_long(wr_long), .vram_wr_ready(wr_ready),
    .cram0_a(c0_a), .cram1_a(c1_a), .cram0_dq(c0_dq), .cram1_dq(c1_dq), .cram0_clk(c0_clk), .cram1_clk(c1_clk),
    .cram0_adv_n(c0_adv), .cram1_adv_n(c1_adv), .cram0_cre(c0_cre), .cram1_cre(c1_cre),
    .cram0_ce0_n(c0_ce0), .cram0_ce1_n(c0_ce1), .cram1_ce0_n(c1_ce0), .cram1_ce1_n(c1_ce1),
    .cram0_oe_n(c0_oe), .cram1_oe_n(c1_oe), .cram0_we_n(c0_we), .cram1_we_n(c1_we),
    .cram0_ub_n(c0_ub), .cram0_lb_n(c0_lb), .cram1_ub_n(c1_ub), .cram1_lb_n(c1_lb));

// ---- the pads' delays (transport): FPGA to chip
localparam real DO = D_OUT + D_FLY, DC = D_CK + D_FLY;
logic [5:0]  m_a;     logic m_adv, m_cre, m_ce0, m_ce1, m_oe, m_we, m_ck0, m_ck1;
logic m_ub0, m_lb0, m_ub1, m_lb1;
logic [31:0] m_dq;    logic m_dq_oe;
wire [31:0] o_dq = dut.o_dq; wire o_dq_oe = dut.o_dq_oe;
initial begin m_ce0 = 1; m_ce1 = 1; m_adv = 1; m_oe = 1; m_we = 1; m_cre = 0; m_ck0 = 0; m_ck1 = 0; m_ub0 = 0; m_lb0 = 0; m_ub1 = 0; m_lb1 = 0; m_dq_oe = 0; m_dq = 0; m_a = 0; end
always @(c0_a)   m_a   <= #(DO) c0_a;
always @(c0_adv) m_adv <= #(DO) c0_adv;
always @(c0_cre) m_cre <= #(DO) c0_cre;
always @(c0_ce0) m_ce0 <= #(DO) c0_ce0;
always @(c0_ce1) m_ce1 <= #(DO) c0_ce1;
always @(c0_oe)  m_oe  <= #(DO) c0_oe;
always @(c0_we)  m_we  <= #(DO) c0_we;
always @(c0_ub)  m_ub0 <= #(DO) c0_ub;
always @(c0_lb)  m_lb0 <= #(DO) c0_lb;
always @(c1_ub)  m_ub1 <= #(DO) c1_ub;
always @(c1_lb)  m_lb1 <= #(DO) c1_lb;
always @(c0_clk) m_ck0 <= #(DC) c0_clk;
always @(c1_clk) m_ck1 <= #(DC) c1_clk;
always @(o_dq or o_dq_oe) begin m_dq <= #(DO) o_dq; m_dq_oe <= #(DO) o_dq_oe; end

wire [15:0] ch0_do, ch1_do; wire ch0_oe, ch1_oe;
cram_model #(.NAME("cram0"), .SKEW_R(SKEW_R), .SKEW_W(SKEW_W), .T_ACLK(T_ACLK), .SEED(0)) chip0 (.clk(m_ck0), .ce0_n(m_ce0), .ce1_n(m_ce1),
    .adv_n(m_adv), .we_n(m_we), .oe_n(m_oe), .cre(m_cre), .ub_n(m_ub0), .lb_n(m_lb0), .a(m_a), .strict(ready), .dq_i(m_dq[31:16]), .dq_o(ch0_do), .dq_oe(ch0_oe));
cram_model #(.NAME("cram1"), .SKEW_R(SKEW_R), .SKEW_W(SKEW_W), .T_ACLK(T_ACLK), .SEED(77)) chip1 (.clk(m_ck1), .ce0_n(m_ce0), .ce1_n(m_ce1),
    .adv_n(m_adv), .we_n(m_we), .oe_n(m_oe), .cre(m_cre), .ub_n(m_ub1), .lb_n(m_lb1), .a(m_a), .strict(ready), .dq_i(m_dq[15:0]), .dq_o(ch1_do), .dq_oe(ch1_oe));
logic [15:0] p0_d, p1_d; logic p0_oe = 0, p1_oe = 0;
always @(ch0_do or ch0_oe) begin p0_d <= #(D_FLY + D_IN) ch0_do; p0_oe <= #(D_FLY + D_IN) ch0_oe; end
always @(ch1_do or ch1_oe) begin p1_d <= #(D_FLY + D_IN) ch1_do; p1_oe <= #(D_FLY + D_IN) ch1_oe; end
assign c0_dq = p0_oe ? p0_d : 16'bz;
assign c1_dq = p1_oe ? p1_d : 16'bz;
integer contention = 0;
always @(m_dq_oe or ch0_oe or ch1_oe) if (m_dq_oe && (ch0_oe || ch1_oe)) begin contention++; $display("ERROR %0t: bus contention", $time); end

// ---- the reference: the 64-bit view's words (as the chips were filled until written)
function automatic logic [15:0] init_h(input int idx, input int seed);
    return 16'(((idx + seed) * 32'h9E3779B1) >> 13);
endfunction
logic [31:0] refm [int];
// (the chips are filled by their physical word index; the 64-bit view's word j is the physical word {j[0], j[20:1]}: the 32-bit view is the memory's own order)
function automatic int phys_of(input int j);
    logic [20:0] x; x = 21'(j); return int'({x[0], x[20:1]});
endfunction
function automatic int j_of_phys(input int p);
    logic [20:0] x; x = 21'(p); return int'({x[19:0], x[20]});
endfunction
function automatic logic [31:0] rd_ref(input int w);
    if (refm.exists(w)) return refm[w];
    return {init_h(phys_of(w), 0), init_h(phys_of(w), 77)};
endfunction
// the 64-bit view's byte of a view's byte offset
function automatic int bview(input logic v32, input logic [22:0] a);
    return v32 ? int'({a[21:2], a[22], a[1:0]}) : int'(a);
endfunction
function automatic logic [7:0] ref_byte(input logic v32, input logic [22:0] a);
    int b; logic [31:0] w;
    b = bview(v32, a); w = rd_ref(b >> 2);
    return w[8 * (b & 3) +: 8];
endfunction
function automatic void ref_write(input logic v32, input logic [22:0] a, input logic [7:0] d);
    int b; logic [31:0] w;
    b = bview(v32, a); w = rd_ref(b >> 2);
    w[8 * (b & 3) +: 8] = d; refm[b >> 2] = w;
endfunction

integer errors = 0;
integer cyc = 0;
always @(posedge clk) cyc <= cyc + 1;
longint t_rd_sum = 0, t_wr_sum = 0; integer n_rd = 0, n_wr = 0;

// ---- the spill window (TA_SPILL, docs/ta-spill.md): video-memory addresses 0x800000 and up are outside the console's 8 MiB; what is written there (the 32-bit view, a long
// write of a 128-byte block) is kept apart from the same offset below, and read back; sp_d is what the test wrote there
logic [63:0] sp_d [16];
// ---- the clients
task automatic do_read(input logic v32, input logic burst, input logic [23:3] a);
    int beats, got, t0;
    logic [22:0] ba;
    beats = burst ? (lg_req && v32 ? 32 : 4) : 1; got = 0; t0 = cyc;
    @(negedge clk);
    rd_req = 1; rd_addr = a; rd_burst = burst; rd_v32 = v32; rd_long = lg_req;
    do @(posedge clk); while (!rd_ready);
    @(negedge clk); rd_req = 0;
    while (got < beats) begin
        @(posedge clk);
        if (rd_valid) begin
            ba = {a, 3'b0} + 23'(8 * got);
            for (int i = 0; i < 8; i++) if (rd_data[8*i +: 8] !== (a[23] ? sp_d[4'(a[6:3]) + 4'(got)][8*i +: 8] : ref_byte(v32, ba + 23'(i)))) begin
                errors++;
                if (errors < 20) $display("ERROR %0t: read v32=%0d burst=%0d addr %06x beat %0d byte %0d = %02x, expected %02x", $time, v32, burst, {a, 3'b0}, got, i, rd_data[8*i +: 8], ref_byte(v32, ba + 23'(i)));
            end
            got++;
            if ((got == beats) !== (rd_last === 1'b1)) begin errors++; $display("ERROR %0t: rd_last %b at beat %0d of %0d", $time, rd_last, got, beats); end
        end
        if (cyc - t0 > 4000) begin errors++; $display("ERROR %0t: a read does not end", $time); return; end
    end
    t_rd_sum += cyc - t0; n_rd++;
endtask
task automatic do_write(input logic v32, input logic burst, input logic [23:3] a, input logic partial);
    int beats, t0;
    logic [63:0] d; logic [7:0] be; logic [22:0] ba;
    beats = burst ? (lg_wr ? 16 : 4) : 1; t0 = cyc;
    for (int j = 0; j < beats; j++) begin
        d = {$urandom, $urandom}; be = partial ? 8'($urandom) : 8'hFF;
        if (a[23]) begin be = 8'hFF; sp_d[j] = d; end
        if (partial && $urandom_range(0, 3) == 0) be = 8'hFF;
        @(negedge clk);
        if (lg_wr && j != 0 && $urandom_range(0, 3) == 0) @(negedge clk);     // (a long write's beats: at most a clock apart, see dc_vmem's header)
        wr_req = 1; wr_addr = burst ? (lg_wr ? {a[23:7], 4'(j)} : {a[23:5], 2'(j)}) : a; wr_data = d; wr_be = be; wr_burst = burst; wr_last = (j == beats - 1); wr_v32 = v32;
        wr_long = lg_wr && j == 0;
        do @(posedge clk); while (!wr_ready);
        ba = {wr_addr, 3'b0};
        if (!a[23]) for (int i = 0; i < 8; i++) if (be[i]) ref_write(v32, ba + 23'(i), d[8*i +: 8]);
        @(negedge clk); wr_req = 0; wr_burst = 0; wr_last = 0; wr_long = 0;
    end
    t_wr_sum += cyc - t0; n_wr++;
endtask

initial begin : main
    logic [23:3] a;
    int kind;
    repeat (4) @(negedge clk);
    rst <= 0;
    #200000;
    @(negedge clk); wake <= 1;
    while (!ready) @(negedge clk);
    $display("ready at %0t", $time);
    if (!dut.p_cal) begin errors++; $display("ERROR: the chips are not synchronous"); end
    // (the calibration wrote the words 0x0E to 0x15 of die 0: video memory has no power-up contents to keep)
    for (int i = 0; i < 8; i++) refm[j_of_phys(32'h0E + i)] = {chip0.mem[32'h0E + i], chip1.mem[32'h0E + i]};
    // ---- directed
    begin integer t; t = cyc; lg_req = 1; do_read(1, 1, 20'h00100); lg_req = 0; $display("LAT long read: %0d clk (32 beats)", cyc - t); t = cyc; do_read(1, 1, 20'h00104); $display("LAT 4-beat 32-bit read: %0d clk", cyc - t); t = cyc; do_read(0, 1, 20'h00104); $display("LAT 4-beat 64-bit read: %0d clk", cyc - t); t = cyc; do_read(0, 0, 20'h00105); $display("LAT 1-beat 64-bit read: %0d clk", cyc - t); t = cyc; do_read(1, 0, 20'h00105); $display("LAT 1-beat 32-bit read: %0d clk", cyc - t); end
    do_read(0, 1, 20'h00000); do_read(1, 1, 20'h00000); do_read(0, 0, 20'h00001); do_read(1, 0, 20'h00001);
    do_write(0, 0, 20'h00010, 0); do_read(0, 0, 20'h00010); do_read(1, 0, 20'h00010);
    do_write(1, 0, 20'h00010, 0); do_read(1, 0, 20'h00010); do_read(0, 0, 20'h00010);
    do_write(0, 1, 20'h00020, 0); do_read(0, 1, 20'h00020); do_read(1, 1, 20'h00020); do_read(1, 1, 20'h40020);
    do_write(1, 1, 20'h00040, 0); do_read(1, 1, 20'h00040); do_read(0, 1, 20'h00040); do_read(1, 1, 20'h40040);
    do_write(1, 1, 20'h40040, 1); do_read(1, 1, 20'h40040); do_read(0, 1, 20'h00040); do_read(0, 1, 20'h40040);
    do_write(1, 1, 20'h80020, 0); do_read(1, 1, 20'h80020); do_read(0, 1, 20'h80020); do_read(1, 1, 20'h00020); do_write(1, 0, 20'h80011, 1); do_read(1, 0, 20'h80011); do_read(1, 0, 20'h00011);
    do_write(0, 1, 20'hFFFE0, 1); do_read(0, 1, 20'hFFFE0); do_read(1, 1, 20'h7FFE0);
    begin integer t; t = cyc; lg_wr = 1; do_write(1, 1, 20'h00080, 0); lg_wr = 0; $display("LAT long write: %0d clk to accept 16 beats", cyc - t);
        t = cyc; do_write(1, 1, 20'h00090, 0); do_write(1, 1, 20'h00094, 0); do_write(1, 1, 20'h00098, 0); do_write(1, 1, 20'h0009C, 0);
        $display("LAT four 4-beat writes: %0d clk to accept 16 beats", cyc - t);
        t = cyc; lg_wr = 1; do_write(1, 1, 20'h000A0, 0); lg_wr = 0; do_read(1, 1, 20'h000A0); $display("LAT long write then a read: %0d clk", cyc - t); end
    begin integer t; t = cyc; for (int i = 0; i < 9; i++) do_write(1, 0, 20'h00200 + 20'(64 * i), 0); $display("LAT nine single-beat writes of the 32-bit view (different lines): %0d clk to accept the last, %0d a write", cyc - t, (cyc - t) / 8);
        t = cyc; for (int i = 0; i < 5; i++) begin lg_wr = 1; do_write(1, 1, 20'h00400 + 20'(16 * i), 0); lg_wr = 0; end $display("LAT five long writes in a row: %0d clk to accept the last, %0d a write", cyc - t, (cyc - t) / 4); end
    // the spill window: a record written at 0x800400 and one at 0x000400, each read back from its own place (and the low one against the reference)
    begin
        lg_wr = 1; do_write(1, 1, {1'b1, 20'h00080}, 0); lg_wr = 0;
        for (int i = 0; i < 16; i += 4) do_read(1, 1, {1'b1, 20'h00080} + 21'(i));
        lg_wr = 1; do_write(1, 1, {1'b0, 20'h00080}, 0); lg_wr = 0;
        for (int i = 0; i < 16; i += 4) do_read(1, 1, {1'b1, 20'h00080} + 21'(i));       // (the spill record's beats are still the same: it did not alias the low block)
        for (int i = 0; i < 16; i += 4) do_read(1, 1, {1'b0, 20'h00080} + 21'(i));
    end
    for (int i = 0; i < 16; i += 4) begin do_read(1, 1, 20'h00080 + 20'(i)); do_read(0, 1, 20'h00080 + 20'(i)); do_read(1, 1, 20'h00090 + 20'(i)); end
    lg_req = 1; do_read(1, 1, 20'h00080); lg_req = 0;
    // ---- random: both views over the same few lines, so that one view reads what the other wrote
    for (int i = 0; i < N_RAND; i++) begin
        a = (($urandom_range(0, 3) == 0) ? $urandom_range(0, 32'hFFFFF) : ($urandom_range(0, 5) << 7 | $urandom_range(0, 127))) ;
        a = {a[19:2], 2'b00} | (a[1:0] & 2'b11);
        if ($urandom_range(0, 1)) a[19] = ~a[19];
        kind = $urandom_range(0, 9);
        case (kind)
        0, 1: do_read($urandom_range(0, 1), 1, {a[19:2], 2'b00});
        2:    do_read($urandom_range(0, 1), 0, a);
        3, 4: do_write($urandom_range(0, 1), 1, {a[19:2], 2'b00}, $urandom_range(0, 1));
        5:    do_write($urandom_range(0, 1), 0, a, $urandom_range(0, 1));
        8: begin lg_req = 1; do_read(1, 1, {a[19:5], 5'b00000}); lg_req = 0; end
        9: begin lg_wr = 1; do_write(1, 1, {a[19:4], 4'b0000}, $urandom_range(0, 3) == 0); lg_wr = 0; do_read($urandom_range(0, 1), 1, {a[19:2], 2'b00}); end
        default: begin do_write($urandom_range(0, 1), 1, {a[19:2], 2'b00}, 1); do_read($urandom_range(0, 1), 1, {a[19:2], 2'b00}); end
        endcase
    end
    errors += chip0.errors + chip1.errors + contention;
    $display("reads %0d (avg %0.1f clk), writes %0d (avg %0.1f clk to be accepted); chip bursts rd/wr %0d/%0d (words %0d/%0d)",
        n_rd, real'(t_rd_sum) / n_rd, n_wr, real'(t_wr_sum) / n_wr, chip0.n_burst_rd, chip0.n_burst_wr, chip0.n_words_rd, chip0.n_words_wr);
    if (errors == 0) $display("PASS"); else $display("FAIL: %0d errors", errors);
    $finish;
end
initial begin #400000000; $display("FAIL: timeout"); $finish; end
endmodule
