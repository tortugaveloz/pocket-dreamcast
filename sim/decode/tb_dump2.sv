module tb_dump2;
  import sh4_pkg::*;
  logic [15:0] ir; uop_t u, us; logic last;
  sh4_decode dut(.ir(ir), .pc(32'h1000), .big_endian(1'b0), .up(u), .seq_step(3'd0), .us(us), .seq_last(last), .rel());
  integer i, f;
  initial begin
    f = $fopen("dec2.txt", "w");
    for (i = 0; i < 65536; i = i + 1) begin
      ir = i[15:0]; #1;
      $fwrite(f, "%04x %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d %0d\n", ir, u.ill, u.grp, u.br, u.dly, u.use_a, u.ra, u.use_b, u.rb, u.use_r0, u.wr0, u.wd0, u.wr1, u.wd1, u.is_ld, u.is_st, u.fp, u.fe, u.fn, u.fm, u.fpl, u.fps, u.rd_t, u.wr_t, u.crr, u.crw, u.cr, u.seq, u.fop, (u.mulk != 0), (u.mop != 0));
    end
    $fclose(f); $finish;
  end
endmodule
