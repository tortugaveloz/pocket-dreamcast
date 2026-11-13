// A behavioural model of one AS1C8M16PL-70BIN (128 Mbit: two 64 Mbit CellularRAM 1.5 AD-MUX dies, CE0# and CE1#, one
// 16-bit A/DQ bus) with the datasheet's timings (Rev 1.0, Aug 2018; the 83 MHz column of the burst tables unless noted)
// checked in real time. For Verilator --timing: two-state, so what a chip does not drive in time is a garbage word
// (the data complemented), not an X, and the bus is split in two (dq_i the pin as the chip sees it, dq_o / dq_oe what the
// chip drives).
//
// Modes by each die's BCR (bit 15): asynchronous (the power-up mode: 9D1F) or synchronous burst (fixed latency, any
// code, wrap off, continuous). An asynchronous access is allowed in either mode, with CLK static (the datasheet's mixed
// mode), the register writes (CRE high) in particular.
//
// The datasheet's latency convention (the burst begins at the clock edge that latches the address, E0): a read's
// word i is put out by edge E(LC - 1 + i) and is there tACLK after it until tKOH after the next; a write's word i is
// taken at edge E(LC + i). LC = BCR[13:11] + 1 clocks (codes 2, 3, 4, 5, 6 and 000 for 9). SKEW_R and SKEW_W shift
// these by whole clocks (the datasheet's wording is not exact about the count, and the controller's calibration finds
// the setting the silicon has: the bench runs it at -1, 0 and +1).
`timescale 1ns/1ps

module cram_model #(
    parameter string NAME   = "cram",
    parameter real   T_ACLK = 9.0,        // clock to output, max (ns): 9 at 83 MHz and 48 MHz, 7 at 108, 5.5 at 133
    parameter real   T_KOH  = 2.0,        // output held past the next clock edge, min
    parameter real   T_SP   = 3.0,        // setup to the clock
    parameter real   T_HD   = 2.0,        // hold after it
    parameter int    SKEW_R = 0,
    parameter int    SKEW_W = 0,
    parameter int    SEED   = 0,
    parameter bit    VERBOSE = 0
) (
    input  wire        clk,
    input  wire        ce0_n, ce1_n, adv_n, we_n, oe_n, cre, ub_n, lb_n,
    input  wire [5:0]  a,                 // A[21:16]
    input  wire        strict,            // the controller says it is set up: a burst over a row's end is an error from then on
    input  wire [15:0] dq_i,              // the bus as the chip sees it
    output logic [15:0] dq_o,
    output logic       dq_oe
);
localparam real T_PU   = 150000.0;        // ns
localparam real T_CEM  = 4000.0;
localparam real T_CBPH = 6.0;             // CE# high between bursts (6 at 83 MHz)
localparam real T_CPH  = 5.0;             // CE# high between asynchronous accesses
localparam real T_REFOP = 15.0;           // CE# high for longer than this is a refresh opportunity: ours always is
localparam real T_AA   = 70.0, T_CO = 70.0, T_OE = 20.0, T_AVS = 5.0, T_AVH = 2.0, T_VP = 5.0, T_HZ = 7.0;
localparam real T_WP   = 45.0, T_CW = 70.0, T_AW = 70.0, T_DW = 20.0;

logic [15:0] mem [0:2*4194304-1];         // {die, word}
logic [15:0] bcr [0:1];
logic [15:0] rcr [0:1];
integer errors = 0;
integer n_burst_rd = 0, n_burst_wr = 0, n_words_rd = 0, n_words_wr = 0, n_async_rd = 0, n_async_wr = 0, n_cfg = 0, n_refop = 0;
function automatic void err(input string s);
    errors++;
    $display("[%s] ERROR %0t: %s", NAME, $time, s);
endfunction
integer i_init;
initial begin
    dq_o = '0; dq_oe = 1'b0;
    bcr[0] = 16'h9D1F; bcr[1] = 16'h9D1F; rcr[0] = 16'h0010; rcr[1] = 16'h0010;
    for (i_init = 0; i_init < 2*4194304; i_init++) mem[i_init] = 16'(((i_init + SEED) * 32'h9E3779B1) >> 13);
end

wire sel0 = !ce0_n, sel1 = !ce1_n;
wire sel  = sel0 || sel1;
wire die  = sel1;
real t_chg_a = -1e9, t_chg_dq = -1e9, t_chg_adv = -1e9, t_chg_we = -1e9, t_chg_bm = -1e9, t_chg_oe = -1e9, t_chg_cre = -1e9;
real t_edge = -1e9, hold_until = -1e9;
logic [5:0] hold_mask;                    // [0] A, [1] DQ, [2] ADV#, [3] WE#, [4] UB#/LB#, [5] CRE
real t_ce_fall [0:1] = '{-1e9, -1e9};
real t_ce_rise [0:1] = '{-1e9, -1e9};
real t_adv_fall = -1e9, t_we_fall = -1e9, t_oe_fall = -1e9;
logic [21:0] aaddr;                       // an asynchronous access's word
logic        a_latched;

// ---- the time each pin last changed, and the hold windows
always @(a)    begin t_chg_a = $realtime;   if ($realtime < hold_until && hold_mask[0] && $realtime > t_edge) err("address changed inside tHD of the clock"); end
always @(dq_i) begin t_chg_dq = $realtime;  if ($realtime < hold_until && hold_mask[1] && $realtime > t_edge) err("A/DQ changed inside tHD of the clock"); end
always @(adv_n) begin t_chg_adv = $realtime; if ($realtime < hold_until && hold_mask[2] && $realtime > t_edge) err("ADV# changed inside tHD of the clock"); end
always @(we_n) begin t_chg_we = $realtime;  if ($realtime < hold_until && hold_mask[3] && $realtime > t_edge) err("WE# changed inside tHD of the clock"); end
always @(ub_n or lb_n) begin t_chg_bm = $realtime; if ($realtime < hold_until && hold_mask[4] && $realtime > t_edge) err("UB#/LB# changed inside tHD of the clock"); end
always @(cre)  begin t_chg_cre = $realtime; if ($realtime < hold_until && hold_mask[5] && $realtime > t_edge) err("CRE changed inside tHD of the clock"); end
always @(oe_n) begin t_chg_oe = $realtime; if (!oe_n) t_oe_fall = $realtime; end
always @(negedge adv_n) t_adv_fall = $realtime;
always @(negedge we_n) t_we_fall = $realtime;

task automatic setup_chk(input string what, input real t_chg);
    if ($realtime - t_chg < T_SP) err($sformatf("%s setup to the clock %0.2f ns (< %0.1f)", what, $realtime - t_chg, T_SP));
endtask

// ---- the burst
logic        burst;
logic        b_die, b_wr;
integer      b_lc;
logic [21:0] b_addr;
integer      b_ecnt;
integer      b_nrd, b_nwr;
logic [15:0] last_word;
real         t_b_start;

// ---- CE#
always @(negedge ce0_n) ce_fall(0);
always @(negedge ce1_n) ce_fall(1);
always @(posedge ce0_n) ce_rise(0);
always @(posedge ce1_n) ce_rise(1);
task automatic ce_fall(input int d);
    t_ce_fall[d] = $realtime;
    if ($realtime < T_PU) err("CE# low before the 150 us power-up time");
    if (!(d == 0 ? ce1_n : ce0_n)) err("both dies' CE# low");
    if ($realtime - t_ce_rise[d] < T_CBPH) err($sformatf("CE# high for %0.2f ns between accesses (< tCBPH)", $realtime - t_ce_rise[d]));
    if ($realtime - t_ce_rise[d] > T_REFOP) n_refop++;
    a_latched = 1'b0;
endtask
task automatic ce_rise(input int d);
    t_ce_rise[d] = $realtime;
    if ($realtime - t_ce_fall[d] > T_CEM) err($sformatf("CE# low for %0.1f ns (> tCEM 4 us)", $realtime - t_ce_fall[d]));
    if (burst && b_die == d[0]) begin
        burst = 1'b0;
        if (b_wr) n_burst_wr++; else n_burst_rd++;
    end
    // (the outputs go high-Z)
    dq_oe <= #(T_HZ) 1'b0;
endtask

// ---- a clock edge
always @(posedge clk) begin
    t_edge = $realtime;
    hold_until = $realtime + T_HD;
    hold_mask = '0;
    if (sel && bcr[die][15] == 1'b0) begin
        hold_mask[2] = 1'b1;                       // ADV# is looked at every edge
        if (!burst) begin
            if (!adv_n) begin                       // the burst's first edge
                hold_mask = 6'b111111;
                setup_chk("ADV#", t_chg_adv); setup_chk("address", t_chg_a); setup_chk("A/DQ", t_chg_dq);
                setup_chk("WE#", t_chg_we);
                if (cre) begin
                    err("a clocked register access (not modelled)");
                end else begin
                    case (bcr[die][13:11])
                    3'd2: b_lc = 3; 3'd3: b_lc = 4; 3'd4: b_lc = 5; 3'd5: b_lc = 6; 3'd6: b_lc = 7; 3'd0: b_lc = 9;
                    default: begin b_lc = 5; err("a reserved latency code"); end
                    endcase
                    if (!bcr[die][14]) err("variable latency is not modelled (BCR[14] = 0)");
                    burst = 1'b1; b_die = die; b_wr = !we_n; b_ecnt = 0; b_nrd = 0; b_nwr = 0; t_b_start = $realtime;
                    b_addr = {a, dq_i};
                end
            end
        end else begin
            b_ecnt++;
            if (!adv_n) err("ADV# low inside a burst");
            if (b_wr) begin
                if (b_ecnt >= b_lc + SKEW_W) begin
                    hold_mask[1] = 1'b1; hold_mask[4] = 1'b1;
                    setup_chk("write data", t_chg_dq); setup_chk("UB#/LB#", t_chg_bm);
                    begin : wr
                        logic [21:0] w;
                        integer j;
                        j = b_ecnt - (b_lc + SKEW_W);
                        w = b_addr + 22'(j);
                        if (j > 0 && w[6:0] == 7'd0 && strict) err($sformatf("burst crossed a row (word %06x)", w));
                        if (dq_oe) err("the chip drives the bus during a burst write");
                        if (!lb_n) mem[{b_die, w}][7:0]  = dq_i[7:0];
                        if (!ub_n) mem[{b_die, w}][15:8] = dq_i[15:8];
                        n_words_wr++;
                    end
                end
            end else if (b_ecnt >= b_lc - 1 + SKEW_R) begin
                begin : rd
                    logic [21:0] w;
                    integer j;
                    logic [15:0] dat;
                    j = b_ecnt - (b_lc - 1 + SKEW_R);
                    w = b_addr + 22'(j);
                    if (j > 0 && w[6:0] == 7'd0 && strict) err($sformatf("burst crossed a row (word %06x)", w));
                    if (oe_n) err("burst read with OE# high");
                    if (ub_n || lb_n) err("burst read with UB#/LB# high");
                    dat = mem[{b_die, w}];
                    // the previous word is held tKOH, then garbage, then the word from tACLK on
                    dq_oe <= 1'b1;
                    dq_o <= #(T_KOH) ~dat;
                    dq_o <= #(T_ACLK) dat;
                    n_words_rd++;
                end
            end
        end
    end
end

// ---- asynchronous accesses (BCR[15] = 1, or the register writes and the clockless accesses of the mixed mode)
always @(posedge adv_n) if (sel && !burst) begin
    aaddr = {a, dq_i};
    a_latched = 1'b1;
    if ($realtime - t_adv_fall < T_VP) err("ADV# pulse shorter than tVP");
    if ($realtime - t_chg_a < T_AVS) err("address setup to ADV# high < tAVS");
    if ($realtime - t_chg_dq < T_AVS && !(cre && !we_n)) err("A/DQ setup to ADV# high < tAVS");
    hold_until = $realtime + T_AVH; hold_mask = 6'b000011; t_edge = $realtime;
end

// an asynchronous read: OE# low with ADV# high, CE# low, WE# high
always @(negedge oe_n) if (sel && adv_n && we_n && !burst) begin
    real tv;
    logic [15:0] dat;
    tv = $realtime + T_OE;
    if (t_adv_fall + T_AA > tv) tv = t_adv_fall + T_AA;
    if (t_ce_fall[die] + T_CO > tv) tv = t_ce_fall[die] + T_CO;
    dat = cre ? reg_read(die) : mem[{die, aaddr}];
    dq_oe <= #3.0 1'b1;
    dq_o <= #3.0 ~dat;
    dq_o <= #(tv - $realtime) dat;
    n_async_rd++;
end
always @(posedge oe_n) begin dq_oe <= #(T_HZ) 1'b0; end
function automatic logic [15:0] reg_read(input logic d);
    case (aaddr[19:18])
    2'b10: return bcr[d];
    2'b00: return rcr[d];
    default: return 16'h0000;
    endcase
endfunction

// an asynchronous write ends at WE# or CE# rising
always @(posedge we_n) if (sel && !burst && a_latched) begin
    do_async_write();
end
task automatic do_async_write();
    real tw;
    tw = $realtime - t_we_fall;
    if (tw < T_WP) err($sformatf("WE# low for %0.1f ns (< tWP 45)", tw));
    if ($realtime - t_ce_fall[die] < T_CW) err("write less than tCW after CE# low");
    if ($realtime - t_adv_fall < T_AW) err("write less than tAW after the address");
    if ($realtime - t_chg_dq < T_DW && !cre) err("write data changed less than tDW before WE# rose");
    if (tw > T_CEM) err("WE# low longer than tCEM");
    if (cre) begin
        logic [15:0] v;
        v = dq_i;
        case (aaddr[19:18])
        2'b10: begin bcr[die] = v; if (VERBOSE) $display("[%s] die %0d BCR = %04x", NAME, die, v); end
        2'b00: begin rcr[die] = v; if (VERBOSE) $display("[%s] die %0d RCR = %04x", NAME, die, v); end
        default: err("a write to the DIDR");
        endcase
        n_cfg++;
    end else begin
        if (dq_oe) err("the chip drives the bus during a write");
        if (!lb_n) mem[{die, aaddr}][7:0]  = dq_i[7:0];
        if (!ub_n) mem[{die, aaddr}][15:8] = dq_i[15:8];
        n_async_wr++;
    end
endtask
endmodule
