// bu2_dc: a few loads / stores against a software model (hit path only)
module tb_dc;
  logic clk = 0, rst = 1; always #5 clk = ~clk;
  logic x_ld = 0, x_st = 0; logic [31:0] x_a = 0, x_b = 0, x_wdata = 0; logic [1:0] x_size = 0;
  logic f_dwe = 0, f_twe = 0; logic [11:0] f_dwa = 0; logic [31:0] f_dwd = 0; logic [8:0] f_twa = 0; logic [15:0] f_twd = 0;
  logic ld_v, ld_hit, st_v, st_hit; logic [31:0] ld_data, st_addr, st_data; logic [1:0] st_size;
  logic [31:0] m1_addr_in; always_ff @(posedge clk) m1_addr_in <= x_a + x_b;
  logic [31:0] lv_o;
  bu2_dc dut (.*);
  logic [31:0] model [0:4095]; int errs = 0, n = 0;
  logic [31:0] exp_q [$]; logic [1:0] sz_q [$]; logic [1:0] ea_q [$]; logic hit_q [$];
  function automatic logic [31:0] align(logic [31:0] w, logic [1:0] ea, logic [1:0] sz);
    case (sz) 0: align = {{24{w[8*ea+7]}}, w[8*ea +: 8]}; 1: align = ea[1] ? {{16{w[31]}}, w[31:16]} : {{16{w[15]}}, w[15:0]}; default: align = w; endcase
  endfunction
  always @(posedge clk) if (ld_v && exp_q.size() > 0) begin n++; if (ld_data !== exp_q[0] || !ld_hit) begin errs++; if (errs < 5) $display("MISMATCH: got %h want %h hit %b", ld_data, exp_q[0], ld_hit); end void'(exp_q.pop_front()); end
  initial begin
    repeat (3) @(posedge clk); rst = 0;
    // fill line index 5 (words 5*8 .. 5*8+7) with tag 0x1234, valid
    for (int i = 0; i < 8; i++) begin @(posedge clk); f_dwe <= 1; f_dwa <= 5*8 + i; f_dwd <= 32'hA5000000 + i * 32'h01010101 + 32'h80; model[5*8+i] = 32'hA5000000 + i * 32'h01010101 + 32'h80; end
    @(posedge clk); f_dwe <= 0; f_twe <= 1; f_twa <= 5; f_twd <= {1'b1, 15'h1234};
    @(posedge clk); f_twe <= 0;
    for (int i = 0; i < 2000; i++) begin
      logic [31:0] a; logic [1:0] sz; logic st;
      sz = $urandom % 3; st = ($urandom % 3) == 0;
      a = {3'b0, 15'h1234, 9'd5, 5'd0} + (($urandom % 8) * 4); a[1:0] = (sz == 0) ? $urandom : (sz == 1) ? {$urandom, 1'b0} : 2'b00;
      @(posedge clk); x_a <= a - 32'd12; x_b <= 32'd12; x_size <= sz; x_ld <= !st; x_st <= st; x_wdata <= $urandom;
      #1;
      if (st) begin
        // model: apply the store now (it lands in the array after M3; the next accesses below are spaced by gaps)
        logic [31:0] w; w = model[a[13:2]];
        case (sz) 0: w[8*a[1:0] +: 8] = x_wdata[7:0]; 1: begin if (a[1]) w[31:16] = x_wdata[15:0]; else w[15:0] = x_wdata[15:0]; end default: w = x_wdata; endcase
        model[a[13:2]] = w;
      end else begin exp_q.push_back(align(model[a[13:2]], a[1:0], sz)); end
      @(posedge clk); x_ld <= 0; x_st <= 0;
      repeat (4) @(posedge clk);                                       // gaps: no store -> load forwarding in the study
    end
    $display("bu2_dc: %0d loads checked, %0d errors", n, errs); $finish;
  end
endmodule
