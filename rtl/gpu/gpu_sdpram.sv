// gpu_sdpram: simple dual-port block RAM (one write port, one read port), one clock.
// The read address is registered inside the RAM and the data comes out unregistered in the next cycle
// (one cycle of latency, M10K "unregistered output" mode). A read of the word being written in the same
// cycle returns undefined data: the users never do that (the ISP stalls on it).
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
    (* ramstyle = "M10K, no_rw_check" *) logic [W-1:0] mem [D];
    logic [AW-1:0] ra_r;
    always_ff @(posedge clk) begin
        if (we) mem[wa] <= wd;
        ra_r <= ra;
    end
    assign q = mem[ra_r];
endmodule
