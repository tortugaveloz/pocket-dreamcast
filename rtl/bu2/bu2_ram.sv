// simple dual port RAM, one read port with an address register and OREG output registers (0: none, 1: M10K output register), one write port; plain, no byte enables
module bu2_ram #(parameter int AW = 10, parameter int DW = 64, parameter int OREG = 1) (
  input  logic          clk,
  input  logic          we,
  input  logic [AW-1:0] wa,
  input  logic [DW-1:0] wd,
  input  logic [AW-1:0] ra,
  output logic [DW-1:0] q
);
  (* ramstyle = "M10K, no_rw_check" *) logic [DW-1:0] m [0:(1<<AW)-1];
  logic [DW-1:0] q0;
  always_ff @(posedge clk) begin
    if (we) m[wa] <= wd;
    q0 <= m[ra];
  end
  generate if (OREG) begin : g_o
    always_ff @(posedge clk) q <= q0;
  end else begin : g_n
    assign q = q0;
  end endgenerate
endmodule

// One byte lane of one bank of the wrapper's store queue: 8 entries of 8 bits (an MLAB: asynchronous read, write at the clock edge).
module bu2_sqlane (
  input  logic clk, we, input logic [2:0] wa, input logic [7:0] wd, input logic [2:0] ra, output logic [7:0] rd
);
  (* ramstyle = "MLAB, no_rw_check" *) logic [7:0] m [0:7];
  always_ff @(posedge clk) if (we) m[wa] <= wd;
  assign rd = m[ra];
endmodule

// Eight entries of W bits as an MLAB (asynchronous read, write at the clock edge; a read of the entry written in the same clock returns the old value).
module bu2_mlab8 #(parameter int W = 16) (
  input  logic clk, we, input logic [2:0] wa, input logic [W-1:0] wd, input logic [2:0] ra, output logic [W-1:0] rd
);
  (* ramstyle = "MLAB, no_rw_check" *) logic [W-1:0] m [0:7];
  always_ff @(posedge clk) if (we) m[wa] <= wd;
  assign rd = m[ra];
endmodule

// The branch target buffer's RAM: like bu2_ram with OREG = 0 (an address register next to the block, the read data registered by the RAM's own output stage), zero at power-up (a valid bit of 0 in every entry).
module bu2_btram #(parameter int AW = 6, parameter int DW = 62) (
  input  logic          clk,
  input  logic          we,
  input  logic [AW-1:0] wa,
  input  logic [DW-1:0] wd,
  input  logic [AW-1:0] ra,
  output logic [DW-1:0] q
);
  (* ramstyle = "M10K, no_rw_check" *) logic [DW-1:0] m [0:(1<<AW)-1];
  initial for (int i = 0; i < (1<<AW); i++) m[i] = '0;
  always_ff @(posedge clk) begin
    if (we) m[wa] <= wd;
    q <= m[ra];
  end
endmodule
