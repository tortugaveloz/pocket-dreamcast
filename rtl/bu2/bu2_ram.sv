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
