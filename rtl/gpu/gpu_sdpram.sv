// gpu_sdpram: simple dual-port block RAM (one write port, one read port), one clock.
// The read address is taken at a clock edge and the word comes out after it (one cycle of latency; the M10K's
// address register, unregistered output). A read of the word being written at the same edge returns the old word.
// OREG = 1: the word comes out a clock later, from the M10K's output register (two cycles of latency; nearly two
// nanoseconds less from the clock to the word).
module gpu_sdpram #(
    parameter int W  = 40,
    parameter int D  = 256,
    parameter bit OREG = 1'b0,
    parameter int AW = $clog2(D)
) (
    input  logic          clk,
    input  logic          we,
    input  logic [AW-1:0] wa,
    input  logic [W-1:0]  wd,
    input  logic [AW-1:0] ra,
    output logic [W-1:0]  q
);
    logic [W-1:0] mem [D];
    logic [W-1:0] q1;
    always_ff @(posedge clk) begin
        if (we) mem[wa] <= wd;
        q1 <= mem[ra];
    end
    generate
        if (OREG) begin : g_oreg
            always_ff @(posedge clk) q <= q1;
        end else begin : g_noreg
            assign q = q1;
        end
    endgenerate
endmodule
