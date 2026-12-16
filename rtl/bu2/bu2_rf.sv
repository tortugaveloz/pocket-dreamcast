// General register file of the incremental 200 MHz SH-4: 32 physical entries, two asynchronous read ports (one MLAB array per port, written identically), ONE write port
// (all results are written at the end of M2; no live-value table is needed with one port).
// The read address is replicated (one register per 16-bit slice of the data, dont_merge in the caller; a 32 x 8 slice wastes 12 of the 20 bits of an MLAB: two slices per port cost about 50 ALM less than four).
module bu2_rfslice #(parameter int W = 16) (                 // 32 x W MLAB, the array at module scope (inference needs that)
  input  logic        clk,
  input  logic [4:0]  ra,
  output logic [W-1:0] rd,
  input  logic        we, input logic [4:0] wi, input logic [W-1:0] wd
);
  (* ramstyle = "MLAB, no_rw_check" *) logic [W-1:0] m [0:31];
  always_ff @(posedge clk) if (we) m[wi] <= wd;
  assign rd = m[ra];
endmodule

module bu2_rf (
  input  logic        clk,
  input  logic [bu2_pkg::RF_NS*5-1:0]  ra_idx, rb_idx, rc_idx,           // one copy per slice
  output logic [31:0] ra_data, rb_data, rc_data,
  input  logic [1:0]  we, input logic [2*5-1:0] wi, input logic [31:0] wd              // the write enable / index in two copies (one per data half word)
);
  genvar k;
  localparam int NS = bu2_pkg::RF_NS, SW = 32 / bu2_pkg::RF_NS;
  generate for (k = 0; k < NS; k++) begin : g_s
    bu2_rfslice #(.W(SW)) sa (.clk, .ra(ra_idx[5*k +: 5]), .rd(ra_data[SW*k +: SW]), .we(we[k*2/NS]), .wi(wi[5*(k*2/NS) +: 5]), .wd(wd[SW*k +: SW]));
    bu2_rfslice #(.W(SW)) sb (.clk, .ra(rb_idx[5*k +: 5]), .rd(rb_data[SW*k +: SW]), .we(we[k*2/NS]), .wi(wi[5*(k*2/NS) +: 5]), .wd(wd[SW*k +: SW]));
    bu2_rfslice #(.W(SW)) sc (.clk, .ra(rc_idx[5*k +: 5]), .rd(rc_data[SW*k +: SW]), .we(we[k*2/NS]), .wi(wi[5*(k*2/NS) +: 5]), .wd(wd[SW*k +: SW]));
  end endgenerate
endmodule
