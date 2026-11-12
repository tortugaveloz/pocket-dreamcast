// aica_mix.sv : the AICA's output mixer for the DSP's 16 effect outputs and the CD's two channels. Each of the 18 has
// a level and a pan (0x2000-0x2044) that work as a channel's direct level and pan: a level under 15 and a pan away
// from a side each halve the value once a step, level 0 and pan 15 give nothing. The 18 are summed into a left and a
// right total, from which the channel engine starts its own sums of the next sample.
//
// The mix starts when the DSP's steps end and takes 40 clocks, one clock a term and side:
//   clock 1   the term's level, pan and effect output are addressed (block RAMs)
//   clock 2   the value and the power of two that its level and pan leave of it are taken
//   clock 3   their product (a DSP block instead of a shifter)
//   clock 4   added to its side's sum
// The two sums change places at every addition, so one adder serves both. docs/aica.md 6.
module aica_mix (
    input  logic        clk,
    input  logic        rst,
    input  logic        run,                    // the DSP's steps are being done: the mix starts when they end
    // writes of the register map from 0x2000 to 0x207f (the first 18 words are the levels and pans)
    input  logic        fx_we,
    input  logic [1:0]  be,
    input  logic [6:2]  addr,
    input  logic [15:0] wdata,
    input  logic        mono,
    // the DSP's effect outputs: the data in the clock after the address
    output logic [3:0]  ef_addr,
    input  logic [15:0] ef_data,
    // the CD's sample
    input  logic [15:0] cd_l,
    input  logic [15:0] cd_r,
    // the two sums: steady from 40 clocks after run falls until it falls again
    output logic signed [20:0] fx_l,
    output logic signed [20:0] fx_r
);
    logic       run_d, act;
    logic [5:0] j;                              // the term (0-15 the effect outputs, 16 and 17 the CD) and its side
    logic [3:0] sdl;
    logic [4:0] pan;
    aica_bram #(5, 4) u_lv (.clk, .re(1'b1), .ra(j[5:1]), .q(sdl), .we(fx_we && be[1]), .wa(addr), .d(wdata[11:8]));
    aica_bram #(5, 5) u_pn (.clk, .re(1'b1), .ra(j[5:1]), .q(pan), .we(fx_we && be[0]), .wa(addr), .d(wdata[4:0]));
    assign ef_addr = j[4:1];

    // the term addressed the clock before: it is one, the CD's, the CD's right one, for the right side
    logic       b_v, b_cd, b_r, b_s;
    wire [3:0]  att  = !mono && pan[4] == b_s ? pan[3:0] : 4'd0;
    wire        mute = sdl == 4'd0 || att == 4'd15;
    wire [4:0]  e    = {1'b0, sdl} - {1'b0, att};               // 15 keeps the value whole; under 0 nothing is left
    wire [15:0] val  = b_cd ? (b_r ? cd_r : cd_l) : ef_data;

    logic signed [15:0] vr;
    logic [15:0]        oh;
    logic signed [32:0] pr;
    logic               c_v, c_neg, d_v, d_neg;                 // neg: a negative value with nothing left is -1
    wire signed [15:0]  term = pr[30:15] | {16{d_neg}};

    always_ff @(posedge clk) begin
        vr <= val;
        oh <= mute || e[4] ? 16'd0 : 16'd1 << e[3:0];
        pr <= vr * $signed({1'b0, oh});
        run_d <= run;
        b_v <= act; b_cd <= j[5]; b_r <= j[1]; b_s <= j[0];
        c_v <= b_v; c_neg <= !mute && e[4] && val[15];
        d_v <= c_v; d_neg <= c_neg;
        if (act) begin
            j <= j + 6'd1;
            if (j == 6'd35) act <= 1'b0;
        end
        if (d_v) begin fx_l <= fx_r; fx_r <= fx_l + 21'(term); end
        if (run_d && !run) begin act <= 1'b1; j <= '0; fx_l <= '0; fx_r <= '0; end
        if (rst) begin
            run_d <= 1'b0; act <= 1'b0; b_v <= 1'b0; c_v <= 1'b0; d_v <= 1'b0; fx_l <= '0; fx_r <= '0;
        end
    end
endmodule
