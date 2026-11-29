// Dumps the decoder's view of all 65536 opcodes (for tools/check_decode.py)
module tb_decode;
  import sh4_pkg::*;
  logic [15:0] ir; uop_t u, us; logic last;
  sh4_decode dut(.ir(ir), .pc(32'h1000), .big_endian(1'b0), .up(u), .seq_step(3'd0), .us(us), .seq_last(last), .rel());
  integer i, f;
  initial begin
    f = $fopen("decode_dump.txt", "w");
    for (i = 0; i < 65536; i = i + 1) begin
      ir = i[15:0]; #1;
      $fwrite(f, "%04x %0d %0d %0d %0d %0d %0d\n", ir, u.ill, u.priv, u.grp, u.dly, u.br, u.noslot);
    end
    $fclose(f); $finish;
  end
endmodule
