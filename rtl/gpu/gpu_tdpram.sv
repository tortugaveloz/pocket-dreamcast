// gpu_tdpram: true dual-port block RAM (two ports, each reads or writes), one clock. Each port's read data comes out the
// clock after its address (registered address, as gpu_sdpram). A read of the word being written on the other port at
// the same edge is undefined (the users never do it).
module gpu_tdpram #(
    parameter int W  = 20,
    parameter int D  = 512,
    parameter int AW = $clog2(D)
) (
    input  logic          clk,
    input  logic          we_a,
    input  logic [AW-1:0] a_a,
    input  logic [W-1:0]  d_a,
    output logic [W-1:0]  q_a,
    input  logic          we_b,
    input  logic [AW-1:0] a_b,
    input  logic [W-1:0]  d_b,
    output logic [W-1:0]  q_b
);
    (* ramstyle = "M10K, no_rw_check" *) logic [W-1:0] mem [D];
    always_ff @(posedge clk) begin
        if (we_a) mem[a_a] <= d_a;
        q_a <= mem[a_a];
    end
    always_ff @(posedge clk) begin
        if (we_b) mem[a_b] <= d_b;
        q_b <= mem[a_b];
    end
endmodule

// gpu_sdpram_m: gpu_sdpram forced into M10K blocks (shallow, wide buffers that Quartus would otherwise put in MLABs).
module gpu_sdpram_m #(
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
    always_ff @(posedge clk) begin
        if (we) mem[wa] <= wd;
        q <= mem[ra];
    end
endmodule
