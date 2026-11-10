// gpu_delay: a delay line of N clocks (3 <= N <= 17) in a block RAM: what comes in at cycle t comes out at cycle t + N,
// as N registers in a row would give, for a pipeline that never stops. The RAM is a circular buffer read N - 2 entries
// behind the one written, and its word goes through one register (the RAM's output is not on a logic path). Its
// contents need no reset (the pipeline's valid bits are registers).
module gpu_delay #(
    parameter int W = 8,
    parameter int N = 4
) (
    input  logic         clk,
    input  logic [W-1:0] d,
    output logic [W-1:0] q
);
    (* ramstyle = "M10K, no_rw_check" *) logic [W-1:0] mem [16];
    logic [3:0] wp;
    logic [W-1:0] r;
    always_ff @(posedge clk) begin
        mem[wp] <= d;
        r <= mem[4'(wp - 4'(N - 2))];
        q <= r;
        wp <= wp + 1'b1;
    end
endmodule
