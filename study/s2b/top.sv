// fit harness: the existing combinational decoder with two register stages behind it (for the fitter's register retiming), all registers with an enable (stall)
module dec_top (
  input  logic clk, en_i, input logic [15:0] ir_i, input logic [31:0] pc_i, input logic [2:0] st_i,
  output logic [$bits(sh4_pkg::uop_t)-1:0] up_o, us_o, output logic sl_o, output logic [31:0] rel_o);
  import sh4_pkg::*;
  logic en; logic [15:0] ir; logic [31:0] pc; logic [2:0] st;
  uop_t up, us; logic sl; logic [31:0] rel;
  logic [$bits(uop_t)-1:0] up1, us1, up2, us2; logic sl1, sl2; logic [31:0] rel1, rel2;
  always_ff @(posedge clk) begin en <= en_i; ir <= ir_i; pc <= pc_i; st <= st_i; end
  sh4_decode d (.ir, .pc, .big_endian(1'b0), .up, .seq_step(st), .us, .seq_last(sl), .rel);
  always_ff @(posedge clk) if (en) begin up1 <= up; us1 <= us; sl1 <= sl; rel1 <= rel; end
  always_ff @(posedge clk) if (en) begin up2 <= up1; us2 <= us1; sl2 <= sl1; rel2 <= rel1; end
  always_ff @(posedge clk) begin up_o <= up2; us_o <= us2; sl_o <= sl2; rel_o <= rel2; end
endmodule
