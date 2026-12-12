// fit harness: registered inputs and outputs around bu_ifq
module bu_ifq_top #(parameter int ISETB = 8) (
  input  logic clk, rst, redir_v, input logic [31:0] redir_pc, input logic dq_pop,
  output logic dq_v, output logic [15:0] dq_ir, output logic [31:0] dq_pc,
  output logic rd_req, output logic [28:0] rd_addr, input logic rd_ready, rd_valid, input logic [63:0] rd_data, input logic rd_last);
  logic r_rst, r_rv, r_pop, r_rdy, r_val, r_last; logic [31:0] r_rpc; logic [63:0] r_rd;
  always_ff @(posedge clk) begin r_rst<=rst; r_rv<=redir_v; r_rpc<=redir_pc; r_pop<=dq_pop; r_rdy<=rd_ready; r_val<=rd_valid; r_rd<=rd_data; r_last<=rd_last; end
  logic x_v; logic [15:0] x_ir; logic [31:0] x_pc; logic x_req; logic [28:0] x_a;
  bu_ifq #(.ISETB(ISETB)) u (.clk, .rst(r_rst), .redir_v(r_rv), .redir_pc(r_rpc), .dq_v(x_v), .dq_ir(x_ir), .dq_pc(x_pc), .dq_pop(r_pop),
    .rd_req(x_req), .rd_addr(x_a), .rd_ready(r_rdy), .rd_valid(r_val), .rd_data(r_rd), .rd_last(r_last));
  always_ff @(posedge clk) begin dq_v<=x_v; dq_ir<=x_ir; dq_pc<=x_pc; rd_req<=x_req; rd_addr<=x_a; end
endmodule
