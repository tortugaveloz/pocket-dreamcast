// aica_sdpram: simple dual-port block RAM (one write port, one read port), one clock.
// The read address is taken at a clock edge where `re` is high and the word comes out after it (the M10K's address
// register, unregistered output); with `re` low the output keeps the last word read. A read of the word being written
// at the same edge returns the old word.
module aica_sdpram #(
    parameter int W  = 32,
    parameter int D  = 128,
    parameter int AW = $clog2(D)
) (
    input  logic          clk,
    input  logic          we,
    input  logic [AW-1:0] wa,
    input  logic [W-1:0]  wd,
    input  logic          re,
    input  logic [AW-1:0] ra,
    output logic [W-1:0]  q
);
    logic [W-1:0] mem [D] /* verilator public */;
    always_ff @(posedge clk) begin
        if (we) mem[wa] <= wd;
        if (re) q <= mem[ra];
    end
endmodule
