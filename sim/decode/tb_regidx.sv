// Exhaustive check of sh4_pkg::ra_of / rb_of / wd0_of (the flat register-operand decode) against sh4_decode, for every opcode, every
// micro-op of a sequence and both FPSCR.SZ values: where the decoder uses an operand (or writes port 0), the flat value must be the same;
// and the control-register read mask crm_of against cr_rmask of the decoded micro-op.
module tb_regidx;
  import sh4_pkg::*;
  logic [15:0] ir; logic [2:0] st; logic sz; uop_t u, us, uu; logic last;
  sh4_decode dut(.ir(ir), .pc(32'h1000), .big_endian(1'b0), .up(u), .seq_step(st), .us(us), .seq_last(last), .rel());
  integer i, k, z, bad, n;
  initial begin
    bad = 0; n = 0;
    for (z = 0; z < 2; z = z + 1)
      for (i = 0; i < 65536; i = i + 1)
        for (k = 0; k < 5; k = k + 1) begin
          ir = i[15:0]; st = k[2:0]; sz = z[0]; #1;
          if (u.ill) continue;
          if (!(u.seq | (u.fmov2 & sz)) && k != 0) continue;
          uu = (u.seq | (u.fmov2 & sz)) ? us : u;
          n = n + 1;
          if (uu.use_a && ra_of(ir, st, sz) != uu.ra) begin bad = bad + 1; if (bad < 20) $display("ra %04x step %0d sz %0d: flat %h decoder %h", ir, k, z, ra_of(ir, st, sz), uu.ra); end
          if (uu.wr0 && wd0_of(ir, st, sz) != uu.wd0) begin bad = bad + 1; if (bad < 20) $display("wd0 %04x step %0d sz %0d: flat %h decoder %h", ir, k, z, wd0_of(ir, st, sz), uu.wd0); end
          if (uu.use_b && rb_of(ir, st, sz) != uu.rb) begin bad = bad + 1; if (bad < 20) $display("rb %04x step %0d sz %0d: flat %h decoder %h", ir, k, z, rb_of(ir, st, sz), uu.rb); end
          if (crm_of(ir, st) != cr_rmask(uu) && !(uu.fp && (uu.fop == F_FLOAT || uu.fop == F_CNVSD || uu.fop == F_STS) && 1'b0)) begin
            bad = bad + 1; if (bad < 20) $display("crm %04x step %0d sz %0d: flat %h decoder %h", ir, k, z, crm_of(ir, st), cr_rmask(uu)); end
          if (last && (u.seq | (u.fmov2 & sz))) k = 5;
        end
    $display("regidx: %0d micro-ops checked, %0d mismatches", n, bad);
    $finish;
  end
endmodule
