// fit harness: the existing combinational decoder between registers
module dec_top (
  input  logic clk, input logic [15:0] ir_i, input logic [31:0] pc_i, input logic [2:0] st_i,
  output logic [$bits(sh4_pkg::uop_t)-1:0] up_o, us_o, output logic sl_o, output logic [31:0] rel_o);
  import sh4_pkg::*;
  logic [15:0] ir; logic [31:0] pc; logic [2:0] st;
  uop_t up, us; logic sl; logic [31:0] rel;
  always_ff @(posedge clk) begin ir <= ir_i; pc <= pc_i; st <= st_i; end
  sh4_decode d (.ir, .pc, .big_endian(1'b0), .up, .seq_step(st), .us, .seq_last(sl), .rel);
  always_ff @(posedge clk) begin up_o <= up; us_o <= us; sl_o <= sl; rel_o <= rel; end
endmodule
