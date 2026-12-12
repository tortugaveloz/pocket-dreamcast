// fit harness: registered inputs and outputs around bu_if
module bu_if_top #(parameter int ISETB = 8, parameter int OREG = 1) (
  input  logic clk, rst, redir_v, input logic [31:0] redir_pc,
  input  logic wd_v, input logic [ISETB+1:0] wd_a, input logic [63:0] wd_d,
  input  logic wt_v, input logic [ISETB-1:0] wt_a, input logic [28-ISETB-5:0] wt_tag, input logic wt_val,
  output logic o_v, o_hit, output logic [31:0] o_pc, output logic [63:0] o_data);
  logic r_rst, r_rv; logic [31:0] r_rpc; logic r_wdv; logic [ISETB+1:0] r_wda; logic [63:0] r_wdd;
  logic r_wtv; logic [ISETB-1:0] r_wta; logic [28-ISETB-5:0] r_wtt; logic r_wtval;
  always_ff @(posedge clk) begin r_rst<=rst; r_rv<=redir_v; r_rpc<=redir_pc; r_wdv<=wd_v; r_wda<=wd_a; r_wdd<=wd_d; r_wtv<=wt_v; r_wta<=wt_a; r_wtt<=wt_tag; r_wtval<=wt_val; end
  logic x_v, x_hit; logic [31:0] x_pc; logic [63:0] x_d;
  bu_if #(.ISETB(ISETB), .OREG(OREG)) u (.clk, .rst(r_rst), .redir_v(r_rv), .redir_pc(r_rpc), .wd_v(r_wdv), .wd_a(r_wda), .wd_d(r_wdd), .wt_v(r_wtv), .wt_a(r_wta), .wt_tag(r_wtt), .wt_val(r_wtval),
    .o_v(x_v), .o_hit(x_hit), .o_pc(x_pc), .o_data(x_d));
  always_ff @(posedge clk) begin o_v<=x_v; o_hit<=x_hit; o_pc<=x_pc; o_data<=x_d; end
endmodule
