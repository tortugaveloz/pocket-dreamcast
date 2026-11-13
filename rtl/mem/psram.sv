// The Pocket's two PSRAMs (cram0, cram1: AS1C8M16PL-70, each two 64 Mbit
// CellularRAM dies, address / data multiplexed) as one 32-bit memory of 8 M
// words, 32 MiB: a word's upper half on cram0, its lower half on cram1, both
// chips driven alike; the word's bit 22 is the die (CE0# or CE1#).
//
// Two ports, one access at a time (the pins are shared):
//   X  one word (the bridge, the PI's engine, the game CPU's reads of the ROM): x_valid held until x_ack, a read's data
//      with the ack, in that cycle only.
//   B  a run of words (1 to 128, within one row of the chips -- 128 words, the address's low seven bits -- the client splits): b_valid held
//      until b_ready (a cycle). A write's words are pulled: b_wnext is high in each cycle that takes b_wdata / b_wbe
//      (they must be valid then); a read's words come as b_rvalid / b_rdata, one a cycle at best, with no way to hold
//      them back. The command is a whole one: a client may not drop it. The port is for the synchronous mode (with the chips asynchronous
//      `cal_ok` is low and B is not to be used: a word of the run is all that is done).
// X goes first when both ask; a run under way is not broken into.
//
// SYNC = 1: the chips are put in synchronous mode (the bus configuration register, fixed latency code 4 -- the
// CellularRAM's, up to 66 MHz -- no wrap, continuous bursts) and every access is a burst, at one word a clock
// (62.5 MHz: 250 MB/s at best). A calibration at reset (below) finds the latencies; if it finds none the chips are
// put back in the asynchronous mode and the controller works so (an X word 11 cycles, B words one at a time); `cal_ok`
// says which it is. SYNC = 0: the asynchronous controller only.
//
// The chips' clock is gated (low outside a burst) and rises three quarters into clk's cycle, out of a DDR register
// on the doubled clock. What this drives at a rising edge of clk a chip takes 12 ns later and has 4 ns more of (tSP
// 3 ns, tHD 2 ns). What a chip puts out after its edge (tACLK <= 9 ns, held tKOH 2 ns past its next) comes back
// behind the clock's own way out to the pad, 3.8 ns: the pads' registers take it at clk's rising edge a period and a
// quarter after the chip's, the middle of the time it is there (some 3 ns either side: the timing analyser's figures,
// with projects/mirlo.sdc). A quarter of a period less and it is not there yet.
//
// A burst, in cycles of clk from the one its address goes out in:
//   0        CE#, ADV# low, the address, WE# low for a write
//   1        ADV# high (a read: the bus released; 2: OE# low)
//   L - 1    the first word taken; then one a cycle
//   a write  L = 4 + cfg[1:0]: word i's data and lane enables in cycle L + i
//   a read   L = 3 + cfg[3:2]: word i's data back in cycle L + i + 2
//   then CE# high for two cycles
// cfg = 5 (1 and 1) is the datasheet's. The datasheet is not exact about the clock count and the board's delays are not known, so the calibration at
// reset finds the two latencies one at a time against what an asynchronous access (the chips' own 70 ns, with their clock still) wrote and reads:
// eight words are written asynchronously in megabyte 0 of die 0, which nothing else uses; a four-word read is tried with the datasheet's latency and
// a clock either way until it gives words 2 to 5 of them; then a four-word write of other words over words 2 to 5 is tried likewise, and the eight words
// read back (with the read latency found) must be the first two, the four written, and the last two as they were -- a write a clock early or late
// would shift the words, and a read that is wrong the same way would hide it, which the unchanged neighbours show. If no latency does, the chips
// are put back in the asynchronous mode.
//
// An asynchronous access (70 ns parts; clk's period 16 ns): the address with ADV# low for a cycle, held another; a
// read's OE# low from cycle 2 and its data taken 6 periods (96 ns) after the address; a write's WE# low for four
// cycles (64 ns) with the data; then CE# high for two cycles. When `wake` rises (the SDRAM's own power-up wait,
// 200 us: more than the chips' 150) the two dies' BCRs are written (CRE high, the value on the address lines; an
// asynchronous access works with the chips in either mode), and their refresh registers with their power-up value
// (another core may have left a part of the array without refresh).
`default_nettype none

module psram #(
    parameter bit SYNC = 1
) (
    input  wire         clk,
    input  wire         rst,
    input  wire         wake,               // the chips' power-up time is over
    // ---- X: one word
    input  wire         x_valid,            // held until x_ack
    input  wire         x_we,
    input  wire  [22:0] x_addr,             // word
    input  wire  [31:0] x_wdata,
    input  wire  [3:0]  x_be,
    output wire         x_ack,              // a cycle; a read's data with it, in that cycle only
    output wire  [31:0] x_rdata,
    // ---- B: runs of words
    input  wire         b_valid,
    input  wire         b_we,
    input  wire  [22:0] b_addr,             // word
    input  wire  [7:0]  b_len,              // words, 1 to 128, none past the row's end
    output wire         b_ready,            // the command is taken
    output wire         b_wnext,            // a write's word is taken from b_wdata / b_wbe in this cycle
    input  wire  [31:0] b_wdata,
    input  wire  [3:0]  b_wbe,
    output wire         b_rvalid,           // a read's word is b_rdata in this cycle
    output wire  [31:0] b_rdata,
    // ---- state
    output logic        ready,              // the chips are set up (and, in SYNC, calibrated)
    output logic        cal_ok,             // the chips are synchronous
    output logic [3:0]  cfg,                // [1:0] a write's latency adjustment + 1, [3:2] a read's
    // ---- the pads' registers (psram_phy)
    output logic [5:0]  o_a,                // A[21:16]
    output logic [31:0] o_dq,               // {cram0, cram1}
    output logic        o_dq_oe,
    output logic        o_adv_n, o_oe_n, o_we_n, o_cre,
    output logic [1:0]  o_ce_n,             // [0] die 0, [1] die 1
    output logic [3:0]  o_bm_n,             // {cram0 UB#, LB#, cram1 UB#, LB#}
    output logic        o_clk_en,           // the chips' clock rises in this cycle
    input  wire  [31:0] i_dq                // the pads at the last rising edge
);
localparam logic [15:0] BCR_SYNC  = 16'h641F;   // synchronous, fixed latency code 4, WAIT high during the delay, no wrap, continuous
localparam logic [15:0] BCR_ASYNC = 16'h9D1F;   // the power-up value
localparam logic [15:0] RCR_ALL   = 16'h0010;   // the whole array refreshed, no deep power-down (the power-up value)
localparam logic [5:0]  A_BCR     = 6'b001000;  // A[19:18] = 10 (the RCR: 00)
localparam logic [22:0] CAL_A     = 23'h000010; // die 0, megabyte 0: the words 0x0E to 0x15 of a row

typedef enum logic [2:0] { S_INIT, S_IDLE, S_BURST, S_RE1, S_GAP, S_ASYNC, S_AEND } st_t;
st_t         st;
logic [2:0]  t;                             // the cycle within an asynchronous access
logic [2:0]  ph;                            // a burst's cycle, up to 7
logic        smode;                         // the chips are synchronous (and calibrated)
// ---- the command under way
logic [1:0]  src;                           // whose: 0 X, 1 B, 2 the calibration
logic        c_dir;                         // a write
logic [7:0]  left;                          // the command's words not yet taken
logic        a_cfg;                         // an asynchronous access is a register's write
wire         a_we = a_cfg || c_dir;
logic [2:0]  cfg_n;                         // the registers written: 0 BCR die 0, 1 BCR die 1, 2 RCR die 0, 3 RCR die 1, then (no
                                            // calibration) the BCRs back to asynchronous: 4, 5
logic        set_up;                        // 0 to 3 are written
logic        fb_pend;                       // 4 and 5 are to be
logic [2:0]  rsr;                           // a read word's data is back 3 cycles after its command
logic        ar_ev, wr_ev;                  // an asynchronous read's data is at the pads; a write is done
wire  [2:0]  LW = 3'd4 + {1'b0, cfg[1:0]};  // 5 with cfg[1:0] = 1
wire  [2:0]  LR = 3'd3 + {1'b0, cfg[3:2]};  // 4 with cfg[3:2] = 1
wire  [2:0]  L  = c_dir ? LW : LR;
wire         run  = ph >= L - 3'd1;         // the latency is over: a word a cycle
wire         take = st == S_BURST && run && left != 8'd0;     // a word is taken this cycle
wire         rd_ev = rsr[2] || ar_ev;       // a read word's data is i_dq in this cycle
assign x_rdata = i_dq;
assign b_rdata = i_dq;

// ---- the calibration
typedef enum logic [3:0] { K_OFF, K_PRE, K_PREW, K_R, K_RW, K_RCHK, K_W, K_WW, K_V, K_VW, K_VCHK, K_DONE } kst_t;
kst_t        kst;
logic [1:0]  ckr, ckw;                      // the settings tried (their place in the order: 1, 0, 2)
logic [3:0]  cw, cj;                        // the words written, the words back
logic        cbad, rd_ok;
function automatic logic [31:0] pre(input logic [3:0] i);          // what is there before a write trial (eight words, none the same)
    return {i, ~i, i ^ 4'h5, 4'hA, i, ~i, 4'h3, i ^ 4'hC} ^ 32'hA55A_3CC3;
endfunction
function automatic logic [31:0] qw(input logic [3:0] i);           // what a write trial writes (four words, none the same, and none of pre's)
    return ~{~i, i, 4'h9, i ^ 4'h6, ~i, 4'h2, i, i ^ 4'hB} ^ 32'h3CC3_A55A;
endfunction
function automatic logic [1:0] trial(input logic [1:0] k);         // 1 (the datasheet's), 0, 2
    return k == 2'd0 ? 2'd1 : k == 2'd1 ? 2'd0 : 2'd2;
endfunction
function automatic logic [31:0] expect_v(input logic [3:0] i);     // the eight words after a write trial: the first two and the last two as they were
    return (i >= 4'd2 && i < 4'd6) ? qw(i - 4'd2) : pre(i);
endfunction
wire         cal_v  = kst == K_PRE || kst == K_R || kst == K_W || kst == K_V;
wire         cal_as = kst == K_PRE;                                 // (an asynchronous write, the chips' own)

// ---- who is served: the registers first, then the calibration, a command under way, X, B
wire         cfg_pend = !set_up || fb_pend;
wire         idle_ok  = st == S_IDLE && !cfg_pend;
wire         go_cal   = idle_ok && cal_v;
wire         go_x     = idle_ok && ready && x_valid;
wire         go_b     = idle_ok && ready && !x_valid && b_valid;
wire         start    = go_cal || go_x || go_b;
assign b_ready = go_b;
// (the calibration runs with ready low: X and B wait for it)
wire  [22:0] v_addr = go_cal ? (kst == K_PRE ? CAL_A - 23'd2 + {19'd0, cw} : kst == K_V ? CAL_A - 23'd2 : CAL_A) : go_x ? x_addr : b_addr;
wire  [7:0]  v_len  = go_cal ? (kst == K_V ? 8'd8 : kst == K_PRE ? 8'd1 : 8'd4) : go_x ? 8'd1 : b_len;
wire         v_dir  = go_cal ? kst == K_W || kst == K_PRE : go_x ? x_we : b_we;
wire  [1:0]  v_src  = go_cal ? 2'd2 : go_x ? 2'd0 : 2'd1;
wire  [7:0]  nb = !smode ? 8'd1 : v_len;                // (asynchronous: a word)

// ---- the data a write takes
wire  [31:0] wd  = src == 2'd2 ? (kst == K_PRE || kst == K_PREW ? pre(cw) : qw(cw)) : src == 2'd1 ? b_wdata : x_wdata;
wire  [3:0]  wbe = src == 2'd2 ? 4'hF : src == 2'd1 ? b_wbe : x_be;
wire         wtake = c_dir && (take || (st == S_ASYNC && t == 3'd1 && !a_cfg));
assign b_wnext  = wtake && src == 2'd1;
assign b_rvalid = rd_ev && src == 2'd1 && !c_dir;
assign x_ack    = (rd_ev && !c_dir && src == 2'd0) || (wr_ev && src == 2'd0);

logic n_ce;
always_ff @(posedge clk) o_clk_en <= n_ce;

always_comb begin
    // the chips' clock through the cycle that follows: a burst's latency, and while its words go
    n_ce = 1'b0;
    if (start && smode && !(go_cal && cal_as)) n_ce = 1'b1;
    if (st == S_BURST) n_ce = !run || take;
end

wire  [15:0] cfg_val = (cfg_n == 3'd2 || cfg_n == 3'd3) ? RCR_ALL : (SYNC && cfg_n < 3'd2) ? BCR_SYNC : BCR_ASYNC;
wire  [5:0]  cfg_a   = (cfg_n == 3'd2 || cfg_n == 3'd3) ? 6'd0 : A_BCR;

always_ff @(posedge clk) begin
    ar_ev <= 1'b0; wr_ev <= 1'b0;
    rsr <= {rsr[1:0], take && !c_dir};
    if (rst) begin
        st <= S_INIT; t <= '0; ph <= '0; set_up <= 1'b0; fb_pend <= 1'b0; smode <= 1'b0; rsr <= '0; cfg_n <= 3'd0;
        c_dir <= 1'b0; src <= '0; left <= '0; a_cfg <= 1'b0;
        ready <= 1'b0; cal_ok <= 1'b0; cfg <= 4'd5;
        kst <= K_OFF; ckr <= '0; ckw <= '0; cw <= '0; cj <= '0; cbad <= 1'b0; rd_ok <= 1'b0;
        o_ce_n <= 2'b11; o_adv_n <= 1'b1; o_oe_n <= 1'b1; o_we_n <= 1'b1; o_cre <= 1'b0; o_dq_oe <= 1'b0;
        o_bm_n <= 4'h0; o_a <= '0; o_dq <= '0;
    end else begin
        // ---- the calibration's bookkeeping
        case (kst)
        K_PRE: if (go_cal) kst <= K_PREW;
        K_PREW: if (st == S_IDLE) begin
            cw <= cw + 4'd1;
            if (cw == 4'd7) begin cw <= 4'd0; cj <= 4'd0; cbad <= 1'b0; kst <= rd_ok ? K_W : K_R; end
            else kst <= K_PRE;
        end
        K_R: if (go_cal) kst <= K_RW;
        K_RW: begin
            if (rd_ev && src == 2'd2) begin
                cj <= cj + 4'd1;
                if (i_dq != pre(cj + 4'd2)) cbad <= 1'b1;
            end
            if (st == S_IDLE) kst <= K_RCHK;
        end
        K_RCHK: begin
            cj <= 4'd0; cbad <= 1'b0;
            if (!cbad && cj == 4'd4) begin rd_ok <= 1'b1; cw <= 4'd0; kst <= K_W; end            // the read's latency is right
            else if (ckr == 2'd2) begin cfg <= 4'd5; smode <= 1'b0; fb_pend <= 1'b1; kst <= K_DONE; end    // none: asynchronous
            else begin ckr <= ckr + 2'd1; cfg[3:2] <= trial(ckr + 2'd1); kst <= K_R; end
        end
        K_W: if (go_cal) kst <= K_WW;
        K_WW: if (st == S_IDLE) begin cj <= 4'd0; cbad <= 1'b0; kst <= K_V; end
        K_V: if (go_cal) kst <= K_VW;
        K_VW: begin
            if (rd_ev && src == 2'd2) begin
                cj <= cj + 4'd1;
                if (i_dq != expect_v(cj)) cbad <= 1'b1;
            end
            if (st == S_IDLE) kst <= K_VCHK;
        end
        K_VCHK: begin
            cw <= 4'd0;
            if (!cbad && cj == 4'd8) begin cal_ok <= 1'b1; ready <= 1'b1; kst <= K_DONE; end
            else if (ckw == 2'd2) begin cfg <= 4'd5; smode <= 1'b0; fb_pend <= 1'b1; kst <= K_DONE; end
            else begin ckw <= ckw + 2'd1; cfg[1:0] <= trial(ckw + 2'd1); kst <= K_PRE; end         // (the words are written again first)
        end
        default: ;
        endcase
        case (st)
        // ---- reset: the chips' power-up time
        S_INIT: if (wake) st <= S_IDLE;
        S_IDLE: begin
            t <= '0; ph <= 3'd0;
            o_bm_n <= 4'h0;
            if (!set_up || fb_pend) begin                        // a register's write
                a_cfg <= 1'b1;
                o_ce_n <= cfg_n[0] ? 2'b01 : 2'b10; o_adv_n <= 1'b0; o_cre <= 1'b1;
                o_a <= cfg_a; o_dq <= {2{cfg_val}}; o_dq_oe <= 1'b1;
                st <= S_ASYNC;
            end else if (start) begin
                a_cfg <= 1'b0;
                src <= v_src; c_dir <= v_dir; left <= nb;
                o_ce_n <= v_addr[22] ? 2'b01 : 2'b10; o_adv_n <= 1'b0;
                o_a <= v_addr[21:16]; o_dq <= {2{v_addr[15:0]}}; o_dq_oe <= 1'b1;
                if (smode && !(go_cal && cal_as)) begin o_we_n <= !v_dir; st <= S_BURST; end
                else st <= S_ASYNC;
            end
        end
        // ---- a burst
        S_BURST: begin
            if (ph != 3'd7) ph <= ph + 3'd1;
            o_adv_n <= 1'b1; o_we_n <= 1'b1;
            if (!c_dir) begin
                o_dq_oe <= 1'b0;
                if (ph != 3'd0) o_oe_n <= 1'b0;
            end
            if (take) begin
                left <= left - 8'd1;
                if (c_dir) begin
                    o_dq <= wd; o_bm_n <= ~wbe;
                    if (src == 2'd2) cw <= cw + 4'd1;
                end
            end else if (run) begin                      // nothing more: the clock has stopped
                if (c_dir) begin o_ce_n <= 2'b11; o_dq_oe <= 1'b0; wr_ev <= 1'b1; st <= S_GAP; end
                else st <= S_RE1;                        // (a read's last word is still on its way in)
            end
        end
        S_RE1: begin o_ce_n <= 2'b11; o_oe_n <= 1'b1; t <= '0; st <= S_GAP; end
        S_GAP: begin o_bm_n <= 4'h0; t <= t + 3'd1; if (t[0] || smode) st <= S_IDLE; end
        // ---- an asynchronous access (and a register's write: CRE high, its value on the address's lines throughout)
        S_ASYNC: begin
            t <= t + 3'd1;
            o_adv_n <= 1'b1;
            if (t == 3'd1) begin
                if (a_we) begin if (!a_cfg) begin o_dq <= wd; o_bm_n <= ~wbe; end o_we_n <= 1'b0; end
                else begin o_dq_oe <= 1'b0; o_oe_n <= 1'b0; end
            end
            if (t == 3'd5) o_we_n <= 1'b1;
            if (t == 3'd5 && !a_we) ar_ev <= 1'b1;         // (a read: its data is the pads' 6 periods after the address, i_dq
                                                           // in the cycle of the event)
            if (t == (a_we ? 3'd5 : 3'd6)) begin
                if (!a_we) begin o_oe_n <= 1'b1; o_ce_n <= 2'b11; end
                st <= S_AEND;
            end
        end
        S_AEND: begin
            o_ce_n <= 2'b11; o_dq_oe <= 1'b0; o_cre <= 1'b0; o_bm_n <= 4'h0;
            if (a_cfg) begin
                cfg_n <= cfg_n + 3'd1;
                if (cfg_n == 3'd3) begin
                    set_up <= 1'b1;
                    if (SYNC) begin smode <= 1'b1; kst <= K_PRE; cw <= '0; end else ready <= 1'b1;
                end
                if (cfg_n == 3'd5) begin fb_pend <= 1'b0; ready <= 1'b1; end
                st <= S_GAP; t <= '0;
            end else begin wr_ev <= c_dir; t <= '0; st <= S_GAP; end
        end
        default: st <= S_IDLE;
        endcase
    end
end

endmodule

// The pads: every output a register at its pad (the project's fast output /
// input register assignments on cram*), the bus's two directions, the clock
// from a DDR register on the doubled clock: high from three quarters into a
// cycle of clk in which clk_en is set to a quarter into the next.
module psram_phy (
    input  wire         clk,
    input  wire         clk2x,              // clk doubled, their rising edges together
    input  wire  [5:0]  o_a,
    input  wire  [31:0] o_dq,
    input  wire         o_dq_oe, o_adv_n, o_oe_n, o_we_n, o_cre,
    input  wire  [1:0]  o_ce_n,
    input  wire  [3:0]  o_bm_n,
    input  wire         clk_en,
    output logic [31:0] i_dq,
    output wire  [21:16] cram0_a, cram1_a,
    inout  wire  [15:0] cram0_dq, cram1_dq,
    output wire         cram0_clk, cram1_clk,
    output wire         cram0_adv_n, cram1_adv_n,
    output wire         cram0_cre, cram1_cre,
    output wire         cram0_ce0_n, cram0_ce1_n, cram1_ce0_n, cram1_ce1_n,
    output wire         cram0_oe_n, cram1_oe_n,
    output wire         cram0_we_n, cram1_we_n,
    output wire         cram0_ub_n, cram0_lb_n, cram1_ub_n, cram1_lb_n
);
assign cram0_a = o_a;            assign cram1_a = o_a;
assign cram0_adv_n = o_adv_n;    assign cram1_adv_n = o_adv_n;
assign cram0_cre = o_cre;        assign cram1_cre = o_cre;
assign cram0_ce0_n = o_ce_n[0];  assign cram1_ce0_n = o_ce_n[0];
assign cram0_ce1_n = o_ce_n[1];  assign cram1_ce1_n = o_ce_n[1];
assign cram0_oe_n = o_oe_n;      assign cram1_oe_n = o_oe_n;
assign cram0_we_n = o_we_n;      assign cram1_we_n = o_we_n;
assign {cram0_ub_n, cram0_lb_n, cram1_ub_n, cram1_lb_n} = o_bm_n;
assign cram0_dq = o_dq_oe ? o_dq[31:16] : 16'bz;
assign cram1_dq = o_dq_oe ? o_dq[15:0]  : 16'bz;
always_ff @(posedge clk) i_dq <= {cram0_dq, cram1_dq};
// The half of clk's cycle, as the doubled clock's edges see it: tg_d is tg
// from the middle of a cycle to its end. The DDR register's two halves: at
// the edge in the middle of a cycle, low then (clk_en) high; at the edge that
// ends it, (the clk_en of the cycle just over) high then low.
logic tg, tg_d;
always_ff @(posedge clk)   tg   <= ~tg;
always_ff @(posedge clk2x) tg_d <= tg;
wire second = tg_d == tg;
wire ck_h = clk_en && second;
wire ck_l = clk_en && !second;
`ifdef VERILATOR
logic q_h, q_l, q_ln;
initial tg = 1'b0;
always_ff @(posedge clk2x) begin q_h <= ck_h; q_l <= ck_l; end
always_ff @(negedge clk2x) q_ln <= q_l;
assign cram0_clk = clk2x ? q_h : q_ln;
assign cram1_clk = cram0_clk;
`else
ALTDDIO_OUT #(.WIDTH(2)) clk_out (.datain_h({2{ck_h}}), .datain_l({2{ck_l}}), .outclock(clk2x), .dataout({cram1_clk, cram0_clk}));
`endif
endmodule
`default_nettype wire
