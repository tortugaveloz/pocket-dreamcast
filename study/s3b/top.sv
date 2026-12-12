module dc_top #(parameter int ISETB = 9) (
  input  logic clk, x_v, input logic [31:0] x_a, x_b, input logic [1:0] x_sz, input logic x_sx,
  input  logic wr_v, input logic [ISETB+2:0] wr_ix, input logic [31:0] wr_d, input logic [3:0] wr_be,
  input  logic tf_v, input logic [ISETB-1:0] tf_ix, input logic [28-ISETB-5+1:0] tf_tag,
  output logic m2_v, m2_hit, output logic [31:0] m2_data, ea_o);
  logic r_xv, r_sx, r_wv, r_tv; logic [31:0] r_a, r_b, r_wd; logic [1:0] r_sz; logic [ISETB+2:0] r_wix; logic [3:0] r_be; logic [ISETB-1:0] r_tix; logic [28-ISETB-5+1:0] r_tt;
  always_ff @(posedge clk) begin r_xv<=x_v; r_a<=x_a; r_b<=x_b; r_sz<=x_sz; r_sx<=x_sx; r_wv<=wr_v; r_wix<=wr_ix; r_wd<=wr_d; r_be<=wr_be; r_tv<=tf_v; r_tix<=tf_ix; r_tt<=tf_tag; end
  logic o_v, o_h; logic [31:0] o_d, o_e;
  bu_dc #(.ISETB(ISETB)) u (.clk, .x_v(r_xv), .x_a(r_a), .x_b(r_b), .x_sz(r_sz), .x_sx(r_sx), .wr_v(r_wv), .wr_ix(r_wix), .wr_d(r_wd), .wr_be(r_be), .tf_v(r_tv), .tf_ix(r_tix), .tf_tag(r_tt), .m2_v(o_v), .m2_hit(o_h), .m2_data(o_d), .ea_o(o_e));
  always_ff @(posedge clk) begin m2_v<=o_v; m2_hit<=o_h; m2_data<=o_d; ea_o<=o_e; end
endmodule
