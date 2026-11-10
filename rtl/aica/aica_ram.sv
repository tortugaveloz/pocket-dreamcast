// aica_ram.sv : a 64-word block RAM, one word a channel; a read at the address being written gives the old word
module aica_ram #(parameter W = 16, parameter logic [W-1:0] INIT = '0) (
    input  logic         clk,
    input  logic [5:0]   ra,
    output logic [W-1:0] q,
    input  logic         we,
    input  logic [5:0]   wa,
    input  logic [W-1:0] d
);
    logic [W-1:0] m [64];
    initial for (int i = 0; i < 64; i++) m[i] = INIT;
    always_ff @(posedge clk) begin
        if (we) m[wa] <= d;
        q <= m[ra];
    end
endmodule
