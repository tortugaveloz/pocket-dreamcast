// General register file of the incremental 200 MHz SH-4: 32 physical entries, two asynchronous read ports (one MLAB array per port, written identically), ONE write port
// (all results are written at the end of M2; no live-value table is needed with one port).
// The read address is replicated (one register per 8-bit slice of the data, dont_merge in the caller): a single address register with 32 loads was the longest net of the stage.
module bu2_rfslice (                               // 32 x 8 MLAB, the array at module scope (inference needs that)
  input  logic        clk,
  input  logic [4:0]  ra,
  output logic [7:0]  rd,
  input  logic        we, input logic [4:0] wi, input logic [7:0] wd
);
  (* ramstyle = "MLAB, no_rw_check" *) logic [7:0] m [0:31];
  always_ff @(posedge clk) if (we) m[wi] <= wd;
  assign rd = m[ra];
endmodule

module bu2_rf (
  input  logic        clk,
  input  logic [4*5-1:0]  ra_idx, rb_idx, rc_idx,           // four copies each
  output logic [31:0] ra_data, rb_data, rc_data,
  input  logic [3:0]  we, input logic [4*5-1:0] wi, input logic [31:0] wd              // the write enable / index in four copies (one per data byte)
);
  genvar k;
  generate for (k = 0; k < 4; k++) begin : g_s
    bu2_rfslice sa (.clk, .ra(ra_idx[5*k +: 5]), .rd(ra_data[8*k +: 8]), .we(we[k]), .wi(wi[5*k +: 5]), .wd(wd[8*k +: 8]));
    bu2_rfslice sb (.clk, .ra(rb_idx[5*k +: 5]), .rd(rb_data[8*k +: 8]), .we(we[k]), .wi(wi[5*k +: 5]), .wd(wd[8*k +: 8]));
    bu2_rfslice sc (.clk, .ra(rc_idx[5*k +: 5]), .rd(rc_data[8*k +: 8]), .we(we[k]), .wi(wi[5*k +: 5]), .wd(wd[8*k +: 8]));
  end endgenerate
endmodule
