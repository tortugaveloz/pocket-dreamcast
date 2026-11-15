// dc_resamp.sv : the sound block's 44,111 Hz samples (100 MHz / 2267) to the Pocket's 48 kHz, by linear interpolation between the
// last two input samples (the signal delayed by one input period: the output at a time t after the newest input sample s1 arrived
// is s0 + (s1 - s0) * t / 2267 clocks). The output ticks are exactly 48 kHz (an accumulator: += 48000, tick at 100,000,000). One
// multiplier, used twice in a tick. Linear interpolation attenuates about 3 dB at 20 kHz and folds a little of the band above 22 kHz
// back; for game audio that is inaudible (docs/remaining.md 5). If the input stops the last pair is held.
`default_nettype none
module dc_resamp (
    input  logic        clk,
    input  logic        rst,
    input  logic        in_valid,               // a pulse per input sample
    input  logic [15:0] in_l,
    input  logic [15:0] in_r,
    output logic        out_valid,              // a pulse per output sample, 48 kHz
    output logic [15:0] out_l,
    output logic [15:0] out_r
);
    localparam int unsigned PER = 2267;         // clocks per input sample
    localparam int unsigned KFR = 118408;       // 2^16 * 2^12 / 2267
    logic signed [15:0] s0l, s0r, s1l, s1r;     // the pair
    logic signed [15:0] a0l, a0r, a1l, a1r;     // the pair as the tick found it
    logic [11:0] ci;                            // clocks since the newest sample
    logic [26:0] acc;
    wire         tick = acc >= 27'd100000000 - 27'd48000;
    typedef enum logic [2:0] { T_IDLE, T_FRAC, T_L1, T_L2, T_L3, T_R2, T_R3 } t_t;
    t_t          st;
    logic [16:0] frac;
    logic signed [17:0] dd;
    logic signed [35:0] mp;
`ifdef AUD_HOLD
    // (docs/audio-cuts.md) the newest input sample is held and given at every output tick: no interpolation, no multiplier
    always_ff @(posedge clk) begin
        out_valid <= 1'b0;
        acc <= tick ? acc + 27'd48000 - 27'd100000000 : acc + 27'd48000;
        if (in_valid) begin s1l <= in_l; s1r <= in_r; end
        if (tick) begin out_l <= s1l; out_r <= s1r; out_valid <= 1'b1; end
        if (rst) begin acc <= '0; s1l <= '0; s1r <= '0; out_l <= '0; out_r <= '0; end
    end
`else
    always_ff @(posedge clk) begin
        out_valid <= 1'b0;
        acc <= tick ? acc + 27'd48000 - 27'd100000000 : acc + 27'd48000;
        if (ci != 12'hFFF) ci <= ci + 12'd1;
        if (in_valid) begin s1l <= in_l; s1r <= in_r; s0l <= s1l; s0r <= s1r; ci <= 12'd0; end
        case (st)
            T_IDLE: if (tick) begin
                a0l <= s0l; a0r <= s0r; a1l <= s1l; a1r <= s1r;
                frac <= 17'(((ci > 12'(PER) ? 32'(PER) : 32'(ci)) * KFR + 32'd2048) >> 12);
                st <= T_L1;
            end
            T_L1: begin dd <= 18'(a1l) - 18'(a0l); st <= T_L2; end
            T_L2: begin mp <= dd * $signed({1'b0, frac}); st <= T_L3; end
            T_L3: begin out_l <= 16'(a0l + 36'((mp + 36'sd32768) >>> 16)); dd <= 18'(a1r) - 18'(a0r); st <= T_R2; end
            T_R2: begin mp <= dd * $signed({1'b0, frac}); st <= T_R3; end
            T_R3: begin out_r <= 16'(a0r + 36'((mp + 36'sd32768) >>> 16)); out_valid <= 1'b1; st <= T_IDLE; end
            default: st <= T_IDLE;
        endcase
        if (rst) begin st <= T_IDLE; acc <= '0; ci <= 12'hFFF; s0l <= '0; s0r <= '0; s1l <= '0; s1r <= '0; out_l <= '0; out_r <= '0; end
    end
`endif
endmodule
`default_nettype wire
