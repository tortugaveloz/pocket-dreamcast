// aica_cdmix.sv : the CD's two inputs of the output mixer, for the build without the effects DSP (aica_top FX = 0, docs/cdda.md).
// aica_mix gives each of the CD's channels (the words 0x2040 and 0x2044 of the register map: EFSDL in bits 11-8, EFPAN in bits 4-0) a level and a pan that work as a
// channel's direct level and pan: level 15 leaves the value whole, each step under it halves it, level 0 gives nothing; a pan of 0x01-0x0f halves the left side once
// a step, 0x11-0x1f the right, 15 steps give nothing; MONO makes the pans do nothing. The four terms (a channel's value to a side) are summed into a left and a right
// total that the channel engine starts its sums of the next sample from (fx_l, fx_r). aica_mix does that for 18 terms with a multiplier and two block RAMs; here there
// are four, the sample comes once in 2267 clocks, and each term takes at most 18: a 16-bit register shifted one place a clock (arithmetic: a value shifted out whole is
// -1 or 0, as aica_mix's product bits 30-15 give it) and one adder, the two sums changing places at every addition (aica_mix's trick).
// Protocol: `go` is a pulse. With `val` the CD's sample is in q (64 bits, two stereo samples, L first: the sector's bytes as the ring holds them; `odd` picks the second),
// and q must stay as it is while `busy` is up (about 80 clocks); without it the sums are cleared (the CD is not playing). The sums change while it is up, so the caller
// gives `go` away from the sample's start (dc_g1 does it 7 clocks after the tick): the channel engine takes fx_l / fx_r in the first clocks of its step.
`default_nettype none
module aica_cdmix (
    input  logic        clk,
    input  logic        rst,
    // writes of the register map from 0x2000 to 0x207f (aica_reg's fx_we; the bus's byte enables, word and data)
    input  logic        fx_we,
    input  logic [1:0]  be,
    input  logic [6:2]  addr,
    input  logic [15:0] wdata,
    input  logic        mono,
    // the sample
    input  logic        go,
    input  logic        val,
    input  logic        odd,
    input  logic [63:0] q,
    // the two sums (17 bits, sign-extended)
    output logic        busy,                   // working on a sample (q has to stay as it is)
    output logic signed [20:0] fx_l,
    output logic signed [20:0] fx_r
);
    logic [3:0] sdl [2];
    logic [4:0] pan [2];
    always_ff @(posedge clk) begin
        for (int i = 0; i < 2; i++) if (fx_we && addr == 5'd16 + 5'(i)) begin
            if (be[1]) sdl[i] <= wdata[11:8];
            if (be[0]) pan[i] <= wdata[4:0];
        end
        if (rst) for (int i = 0; i < 2; i++) begin sdl[i] <= '0; pan[i] <= '0; end
    end

    typedef enum logic [2:0] { S_IDLE, S_LD, S_SH, S_ADD } st_t;
    st_t         st;
    logic [1:0]  t;                             // the term: t[0] the side (0 left), t[1] the channel
    logic        mt;                            // the term is muted
    logic [3:0]  cnt;
    logic signed [15:0] v;
    logic signed [16:0] al, ar;
    // the shift of the term t: 15 - level + attenuation of the side, 15 at most (a value shifted out whole)
    wire  [3:0] lv  = sdl[t[1]];
    wire  [4:0] pn  = pan[t[1]];
    wire  [3:0] att = !mono && pn[4] == t[0] ? pn[3:0] : 4'd0;
    wire  [4:0] shs = {1'b0, ~lv} + {1'b0, att};
    wire  [3:0] sh  = shs[4] ? 4'd15 : shs[3:0];
    wire        mut = lv == 4'd0 || att == 4'd15;
    always_ff @(posedge clk) begin
        case (st)
            S_IDLE: if (go) begin
                al <= '0; ar <= '0; t <= '0;
                if (val) st <= S_LD;
            end
            S_LD: begin v <= q[16 * {odd, t[1]} +: 16]; cnt <= sh; mt <= mut; st <= S_SH; end
            S_SH: if (cnt != 4'd0) begin v <= v >>> 1; cnt <= cnt - 4'd1; end else st <= S_ADD;
            default: begin                                                              // S_ADD
                al <= ar; ar <= al + (mt ? 17'sd0 : 17'(v));
                t <= t + 2'd1;
                st <= t == 2'd3 ? S_IDLE : S_LD;
            end
        endcase
        if (rst) begin st <= S_IDLE; al <= '0; ar <= '0; end
    end
    assign busy = st != S_IDLE;
    assign fx_l = 21'(al);
    assign fx_r = 21'(ar);
endmodule
`default_nettype wire
