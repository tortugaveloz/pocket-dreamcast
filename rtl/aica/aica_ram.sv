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

// the same with four byte enables: two 16-bit registers of a channel in a word
module aica_ram4 (
    input  logic        clk,
    input  logic [5:0]  ra,
    output logic [31:0] q,
    input  logic [3:0]  be,
    input  logic [5:0]  wa,
    input  logic [31:0] d
);
    logic [3:0][7:0] m [64];
    initial for (int i = 0; i < 64; i++) m[i] = '0;
    wire we = |be;
    always_ff @(posedge clk) begin                      // the form the tools take as one memory with byte enables
        if (we) begin
            if (be[0]) m[wa][0] <= d[7:0];
            if (be[1]) m[wa][1] <= d[15:8];
            if (be[2]) m[wa][2] <= d[23:16];
            if (be[3]) m[wa][3] <= d[31:24];
        end
        q <= m[ra];
    end
endmodule

// The registers as they were written, for reading back: 4096 words of two bytes (0x0000-0x3fff). A read at the
// address being written gives the old word.
module aica_regram (
    input  logic        clk,
    input  logic [11:0] ra,
    output logic [15:0] q,
    input  logic [1:0]  be,
    input  logic [11:0] wa,
    input  logic [15:0] d
);
    logic [1:0][7:0] m [4096];
    initial for (int i = 0; i < 4096; i++) m[i] = '0;
    wire we = |be;
    always_ff @(posedge clk) begin
        if (we) begin
            if (be[0]) m[wa][0] <= d[7:0];
            if (be[1]) m[wa][1] <= d[15:8];
        end
        q <= m[ra];
    end
endmodule
