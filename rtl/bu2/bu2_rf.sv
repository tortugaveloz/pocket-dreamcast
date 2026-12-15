// General register file of the incremental 200 MHz SH-4: 32 physical entries, two asynchronous read ports (one MLAB array per port, written identically), ONE write port
// (all results are written at the end of M2; no live-value table is needed with one port).
// The read address is replicated (one register per 16-bit slice of the data, dont_merge in the caller; a 32 x 8 slice wastes 12 of the 20 bits of an MLAB: two slices per port cost about 50 ALM less than four).
module bu2_rfslice (                               // 32 x 16 MLAB, the array at module scope (inference needs that)
  input  logic        clk,
  input  logic [4:0]  ra,
  output logic [15:0] rd,
  input  logic        we, input logic [4:0] wi, input logic [15:0] wd
);
  (* ramstyle = "MLAB, no_rw_check" *) logic [15:0] m [0:31];
  always_ff @(posedge clk) if (we) m[wi] <= wd;
  assign rd = m[ra];
endmodule

module bu2_rf (
  input  logic        clk,
  input  logic [2*5-1:0]  ra_idx, rb_idx, rc_idx,           // two copies each
  output logic [31:0] ra_data, rb_data, rc_data,
  input  logic [1:0]  we, input logic [2*5-1:0] wi, input logic [31:0] wd              // the write enable / index in two copies (one per data half word)
);
  genvar k;
  generate for (k = 0; k < 2; k++) begin : g_s
    bu2_rfslice sa (.clk, .ra(ra_idx[5*k +: 5]), .rd(ra_data[16*k +: 16]), .we(we[k]), .wi(wi[5*k +: 5]), .wd(wd[16*k +: 16]));
    bu2_rfslice sb (.clk, .ra(rb_idx[5*k +: 5]), .rd(rb_data[16*k +: 16]), .we(we[k]), .wi(wi[5*k +: 5]), .wd(wd[16*k +: 16]));
    bu2_rfslice sc (.clk, .ra(rc_idx[5*k +: 5]), .rd(rc_data[16*k +: 16]), .we(we[k]), .wi(wi[5*k +: 5]), .wd(wd[16*k +: 16]));
  end endgenerate
endmodule
