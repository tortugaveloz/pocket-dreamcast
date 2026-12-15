// gpu_sdpram_be: simple dual-port block RAM with a write enable for each lane (N lanes of B bits: the M10K's byte enables, 8 or 9 bits a byte), one clock.
// Read as gpu_sdpram: the address is taken at the clock edge and the word comes out after it; a read of the word being written at the same edge returns the old one.
module gpu_sdpram_be #(
    parameter int N  = 8,
    parameter int B  = 9,
    parameter int D  = 16,
    parameter int AW = $clog2(D)
) (
    input  logic            clk,
    input  logic [N-1:0]    we,
    input  logic [AW-1:0]   wa,
    input  logic [N*B-1:0]  wd,
    input  logic [AW-1:0]   ra,
    output logic [N*B-1:0]  q
);
    (* ramstyle = "M10K" *) logic [N-1:0][B-1:0] mem [D];
    always_ff @(posedge clk) begin
        for (int i = 0; i < N; i++) if (we[i]) mem[wa][i] <= wd[i*B +: B];
        q <= mem[ra];
    end
endmodule
