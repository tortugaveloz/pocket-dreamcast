// General register file: 32 physical entries (24 architectural: R0-R7 bank0/1, R8-R15; 2 sequencer temps),
// NR asynchronous read ports and two write ports built as a "live value table" of RAM sets.
// Each read port has its own pair of MLAB arrays (one per write port), written identically, because an
// inferred MLAB has a single read port; a 32-bit LVT (flops) picks the newer of the two copies.
module sh4_regfile #(
  parameter int NR = 6
) (
  input  logic              clk,
  input  logic [NR*5-1:0]   rd_idx,
  output logic [NR*32-1:0]  rd_data,
  input  logic [NR-1:0]     ls_ext,     // 1: the port's set select comes from ls (prepared by the reader a cycle earlier from lvt_nx)
  input  logic [NR-1:0]     ls,
  output logic [31:0]       lvt_nx,     // the live-value table after this clock's writes
  input  logic              we0,
  input  logic [4:0]        wi0,
  input  logic [31:0]       wd0,
  input  logic              we1,
  input  logic [4:0]        wi1,
  input  logic [31:0]       wd1
);
  logic [31:0] lvt;      // 1: set1 holds the newest value of the entry

  always_comb begin
    lvt_nx = lvt;
    if (we0) lvt_nx[wi0] = 1'b0;
    if (we1) lvt_nx[wi1] = 1'b1;   // port 1 is the younger write when both hit the same entry
  end
  always_ff @(posedge clk) lvt <= lvt_nx;

  genvar i;
  generate
    for (i = 0; i < NR; i++) begin : g_rd
      sh4_rfport p (.clk, .ra(rd_idx[i*5 +: 5]), .rd(rd_data[i*32 +: 32]), .lvt, .ls_ext(ls_ext[i]), .ls(ls[i]),
                    .we0, .wi0, .wd0, .we1, .wi1, .wd1);
    end
  endgenerate
endmodule

// one read port: two MLAB arrays at module scope (inference needs that) and the LVT select
module sh4_rfport (
  input  logic        clk,
  input  logic [4:0]  ra,
  output logic [31:0] rd,
  input  logic [31:0] lvt,
  input  logic        ls_ext, input logic ls,
  input  logic        we0, input logic [4:0] wi0, input logic [31:0] wd0,
  input  logic        we1, input logic [4:0] wi1, input logic [31:0] wd1
);
  (* ramstyle = "MLAB, no_rw_check" *) logic [31:0] s0 [0:31];
  (* ramstyle = "MLAB, no_rw_check" *) logic [31:0] s1 [0:31];
  always_ff @(posedge clk) begin
    if (we0) s0[wi0] <= wd0;
    if (we1) s1[wi1] <= wd1;
  end
  assign rd = (ls_ext ? ls : lvt[ra]) ? s1[ra] : s0[ra];
endmodule
