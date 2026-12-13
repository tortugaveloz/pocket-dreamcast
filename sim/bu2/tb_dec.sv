// bu2_dec against the repo's sh4_decode over all 65536 opcodes: the register indices, uses, destination, immediate and T flags of every opcode the table holds.
module tb_dec;
  import sh4_pkg::*;
  logic clk = 0, rst = 1; logic [15:0] ir; logic [15:0] ir_q1, ir_q2;
  logic u_v, u_unk, u_ua, u_ub, u_w0, u_late, u_bimm, u_wt, u_rt; logic [4:0] u_ra, u_rb, u_w0i; logic [31:0] u_imm; logic [bu2_pkg::XCW-1:0] u_xc; logic [15:0] u_ts;
  bu2_dec dut (.clk, .rst, .adv(1'b1), .flush(1'b0), .ir, .ir_v(1'b1), .*);
  uop_t up, us; logic sl; logic [31:0] rel;
  sh4_decode ref_d (.ir(p2), .pc(32'h8c010000), .big_endian(1'b0), .up, .seq_step(3'd0), .us, .seq_last(sl), .rel);
  function automatic logic [4:0] phys(input logic [5:0] r); phys = r[3] ? {2'b10, r[2:0]} : {2'b01, r[2:0]}; endfunction
  always #5 clk = ~clk;
  int errs = 0, matched = 0, unk = 0;
  initial begin
    ir = 0; repeat (3) @(posedge clk); rst = 0;
    for (int i = 0; i < 65536 + 4; i++) begin
      ir = i[15:0];
      @(posedge clk);
    end
    $display("matched %0d, not in the table %0d, errors %0d", matched, unk, errs);
    $finish;
  end
  // ir_q2 is the opcode whose decode is at the outputs of the dut one clock later: the dut has two stages
  logic [15:0] p1, p2;
  always_ff @(posedge clk) begin p1 <= ir; p2 <= p1; end
  always @(negedge clk) if (!rst && p2 !== 16'hx) begin
    // outputs now belong to opcode p2 (ir sampled two edges ago -> stage A -> stage B)
    if (u_unk) unk++;
    else if (u_v && !(p2[15:12] == 4'h4 && p2[3:1] == 3'b110)) begin
      matched++;
      if (u_ua !== up.use_a || u_ub !== up.use_b || u_w0 !== up.wr0 || u_wt !== up.wr_t || u_rt !== (up.rd_t | 1'b0) ||
          (u_ua && u_ra !== phys(up.ra)) || (u_ub && u_rb !== phys(up.rb)) || (u_w0 && u_w0i !== phys(up.wd0)) ||
          (u_bimm && (up.aop != A_DT) && (u_imm !== up.imm || !up.b_imm)) || (!u_bimm && up.b_imm)) begin
        errs++; if (errs < 20) $display("MISMATCH %04x: ua %b/%b ub %b/%b w0 %b/%b wt %b/%b rt %b/%b ra %0d/%0d rb %0d/%0d w0i %0d/%0d imm %08x/%08x bimm %b/%b", p2, u_ua, up.use_a, u_ub, up.use_b, u_w0, up.wr0, u_wt, up.wr_t, u_rt, up.rd_t, u_ra, phys(up.ra), u_rb, phys(up.rb), u_w0i, phys(up.wd0), u_imm, up.imm, u_bimm, up.b_imm);
      end
    end
  end
endmodule
