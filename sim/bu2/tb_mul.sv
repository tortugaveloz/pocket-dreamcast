// bu2_mul against SystemVerilog products
module tb_mul;
  logic clk = 0; always #5 clk = ~clk;
  logic start = 0; logic [2:0] kind; logic [31:0] a, b; logic v4; logic [63:0] p64; logic [2:0] kind4;
  bu2_mul dut (.*);
  logic [63:0] exp_q [$]; logic [2:0] ek [$]; int errs = 0, n = 0;
  always @(posedge clk) if (v4) begin
    n++; if ((kind4 < 3 ? {32'd0, p64[31:0]} : p64) !== exp_q[0] || kind4 !== ek[0]) begin errs++; if (errs < 6) $display("MISMATCH kind %0d: got %h want %h", kind4, p64, exp_q[0]); end
    void'(exp_q.pop_front()); void'(ek.pop_front());
  end
  initial begin
    repeat (200000) begin
      logic [63:0] e; logic [2:0] k;
      @(posedge clk); a <= $urandom; b <= $urandom; kind <= $urandom % 5; start <= 1;
      case ($urandom % 6) 0: a <= 32'hFFFFFFFF; 1: b <= 32'h80000000; 2: a <= 32'h80000000; default: ; endcase
      #1;
      k = kind;
      case (k)
        3'd0: e = {32'd0, 32'(a * b)};
        3'd1: begin logic signed [31:0] pr; pr = $signed({{16{a[15]}}, a[15:0]}) * $signed({{16{b[15]}}, b[15:0]}); e = {32'd0, pr}; end
        3'd2: begin logic [31:0] pu; pu = {16'd0, a[15:0]} * {16'd0, b[15:0]}; e = {32'd0, pu}; end
        3'd3: e = $signed(a) * $signed(b);
        default: e = {32'd0, a} * {32'd0, b};
      endcase
      if (k < 3) e = {32'd0, e[31:0]};
      exp_q.push_back(e); ek.push_back(k);
    end
    @(posedge clk); start <= 0; repeat (10) @(posedge clk);
    $display("bu2_mul: %0d products checked, %0d errors", n, errs); $finish;
  end
endmodule
