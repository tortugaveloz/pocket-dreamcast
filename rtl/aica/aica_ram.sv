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

// A block RAM with a read enable: the word read stays until the next read. A read at the address being written
// gives the old word.
module aica_bram #(parameter AW = 7, parameter W = 16) (
    input  logic          clk,
    input  logic          re,
    input  logic [AW-1:0] ra,
    output logic [W-1:0]  q,
    input  logic          we,
    input  logic [AW-1:0] wa,
    input  logic [W-1:0]  d
);
    (* ramstyle = "M10K" *) logic [W-1:0] m [1 << AW];
    initial for (int i = 0; i < (1 << AW); i++) m[i] = '0;
    always_ff @(posedge clk) begin
        if (we) m[wa] <= d;
        if (re) q <= m[ra];
    end
endmodule

// The same with two byte enables, as one RAM a byte: with byte enables and a read enable in one RAM the tools add
// registers and compares around it to give the old word (some 20 to 40 ALMs a RAM); block RAMs are plentiful.
module aica_bram2 #(parameter AW = 7) (
    input  logic          clk,
    input  logic          re,
    input  logic [AW-1:0] ra,
    output logic [15:0]   q,
    input  logic [1:0]    be,
    input  logic [AW-1:0] wa,
    input  logic [15:0]   d
);
    genvar i;
    generate
        for (i = 0; i < 2; i++) begin : g
            aica_bram #(AW, 8) u (.clk, .re, .ra, .q(q[8*i +: 8]), .we(be[i]), .wa, .d(d[8*i +: 8]));
        end
    endgenerate
endmodule

// and with four
module aica_bram4 #(parameter AW = 7) (
    input  logic          clk,
    input  logic          re,
    input  logic [AW-1:0] ra,
    output logic [31:0]   q,
    input  logic [3:0]    be,
    input  logic [AW-1:0] wa,
    input  logic [31:0]   d
);
    genvar i;
    generate
        for (i = 0; i < 4; i++) begin : g
            aica_bram #(AW, 8) u (.clk, .re, .ra, .q(q[8*i +: 8]), .we(be[i]), .wa, .d(d[8*i +: 8]));
        end
    endgenerate
endmodule

// The sends to the effects' inputs: 16 buses of 20 bits, two pages. Port A sums into one page (its word is read
// every clock and written back with the send added), port B reads the other page and clears it afterwards. The two
// ports never meet at an address.
module aica_mixram (
    input  logic        clk,
    input  logic [4:0]  aa,
    output logic [19:0] aq,
    input  logic        awe,
    input  logic [19:0] ad,
    input  logic [4:0]  ba,
    output logic [19:0] bq,
    input  logic        bclr
);
    /* verilator lint_off MULTIDRIVEN */
    (* ramstyle = "M10K" *) logic [19:0] m [32];
    /* verilator lint_on MULTIDRIVEN */
    initial for (int i = 0; i < 32; i++) m[i] = '0;
    always_ff @(posedge clk) begin
        if (awe) begin m[aa] <= ad; aq <= ad; end
        else aq <= m[aa];
    end
    always_ff @(posedge clk) begin
        if (bclr) begin m[ba] <= '0; bq <= '0; end
        else bq <= m[ba];
    end
endmodule

// A 64-word block RAM of NL byte lanes, each lane with its own write enable: several narrow per-channel registers that are read at
// the same address share the M10K blocks that one RAM each would have filled to 10-20 % (docs/fps15.md 'sound back'). Built from
// blocks of five lanes (one M10K at 40 bits with its byte enables, the form of aica_ram4); a block whose lanes nothing reads is not built.
// A read at the address being written gives the old word.
module aica_ram5 #(parameter logic [39:0] INIT = '0) (
    input  logic        clk,
    input  logic [5:0]  ra,
    output logic [39:0] q,
    input  logic [4:0]  be,
    input  logic [5:0]  wa,
    input  logic [39:0] d
);
    logic [4:0][7:0] m [64];
    initial for (int i = 0; i < 64; i++) m[i] = INIT;
    wire we = |be;
    always_ff @(posedge clk) begin
        if (we) begin
            if (be[0]) m[wa][0] <= d[7:0];
            if (be[1]) m[wa][1] <= d[15:8];
            if (be[2]) m[wa][2] <= d[23:16];
            if (be[3]) m[wa][3] <= d[31:24];
            if (be[4]) m[wa][4] <= d[39:32];
        end
        q <= m[ra];
    end
endmodule

module aica_ramw #(parameter int NL = 5, parameter logic [NL*8-1:0] INIT = '0) (
    input  logic            clk,
    input  logic [5:0]      ra,
    output logic [NL*8-1:0] q,
    input  logic [NL-1:0]   be,
    input  logic [5:0]      wa,
    input  logic [NL*8-1:0] d
);
    localparam int NB = (NL + 4) / 5;
    localparam int WB = NB * 40;
    localparam logic [WB-1:0] IW = WB'(INIT);
    logic [WB-1:0] qq, dd;
    logic [NB*5-1:0] bb;
    assign dd = WB'(d);
    assign bb = (NB*5)'(be);
    assign q = qq[NL*8-1:0];
    genvar b;
    generate
        for (b = 0; b < NB; b++) begin : g_blk
            aica_ram5 #(IW[40*b +: 40]) u (.clk, .ra, .q(qq[40*b +: 40]), .be(bb[5*b +: 5]), .wa, .d(dd[40*b +: 40]));
        end
    endgenerate
endmodule

// the one-bit flavour of aica_ram, forced into an MLAB (a 64-bit RAM that would fill an M10K block to 1 %)
module aica_ram1 (
    input  logic       clk,
    input  logic [5:0] ra,
    output logic       q,
    input  logic       we,
    input  logic [5:0] wa,
    input  logic       d
);
    (* ramstyle = "MLAB" *) logic m [64];
    initial for (int i = 0; i < 64; i++) m[i] = 1'b0;
    always_ff @(posedge clk) begin
        if (we) m[wa] <= d;
        q <= m[ra];
    end
endmodule
