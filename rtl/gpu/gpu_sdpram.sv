// gpu_sdpram: simple dual-port block RAM (one write port, one read port), one clock.
// The read address is taken at a clock edge and the word comes out after it (one cycle of latency; the M10K's
// address register, unregistered output). A read of the word being written at the same edge returns the old word.
module gpu_sdpram #(
    parameter int W  = 40,
    parameter int D  = 256,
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
    always_ff @(posedge clk) begin
        if (we) mem[wa] <= wd;
        q <= mem[ra];
    end
endmodule
