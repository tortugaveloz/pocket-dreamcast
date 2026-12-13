// 32 x 32 -> 64 multiplier of the incremental 200 MHz SH-4 (MUL.L, MULS.W, MULU.W, DMULS.L, DMULU.L), DSP blocks in 18x18 signed mode, pipelined:
//   s0 (inputs are registers of X): operand split a = {ah (signed or unsigned 16), al (unsigned 16)}, same for b, each as an 18-bit signed value
//   s1: the four partial products (DSP, input and output registers): pp00 = al*bl, pp01 = al*bh, pp10 = ah*bl, pp11 = ah*bh
//   s2: mid = pp01 + pp10 (and pp00, pp11 registered)
//   s3: t = pp00 + (mid << 16)
//   s4: result = t + (pp11 << 32)  -> p64 (the result is valid in the clock after `v4`)
// kind: 0 = MUL.L (low 32 bits), 1 = MULS.W (16 x 16 signed), 2 = MULU.W, 3 = DMULS.L, 4 = DMULU.L. The caller picks the half / the whole product.
module bu2_mul (
  input  logic        clk,
  input  logic        start,                    // a, b, kind valid (registers of the caller)
  input  logic [2:0]  kind,
  input  logic [31:0] a, b,
  output logic        v4,
  output logic [63:0] p64,
  output logic [2:0]  kind4
);
  // s0 -> s1: operand preparation (sign handling) feeds the DSP input registers
  logic signed [17:0] al, ah, bl, bh;
  wire sgn = (kind == 3'd1) | (kind == 3'd3);                       // the upper halves are signed (MULS.W / DMULS.L)
  logic [2:0] k1, k2, k3; logic v1, v2, v3;
  logic signed [35:0] pp00, pp01, pp10, pp11;
  always_ff @(posedge clk) begin
    case (kind)
      3'd1:    begin al <= {{2{a[15]}}, a[15:0]}; ah <= 18'sd0; bl <= {{2{b[15]}}, b[15:0]}; bh <= 18'sd0; end     // MULS.W: only the signed low halves
      3'd2:    begin al <= {2'b00, a[15:0]};      ah <= 18'sd0; bl <= {2'b00, b[15:0]};      bh <= 18'sd0; end     // MULU.W
      default: begin al <= {2'b00, a[15:0]};      ah <= {{2{a[31] & sgn}}, a[31:16]}; bl <= {2'b00, b[15:0]}; bh <= {{2{b[31] & sgn}}, b[31:16]}; end
    endcase
    v1 <= start; k1 <= kind;
  end
  // s1: DSP products (input registers above, output registers here)
  always_ff @(posedge clk) begin
    pp00 <= al * bl; pp01 <= al * bh; pp10 <= ah * bl; pp11 <= ah * bh;
    v2 <= v1; k2 <= k1;
  end
  // s2
  logic signed [36:0] mid; logic signed [35:0] q00, q11;
  always_ff @(posedge clk) begin
    mid <= pp01 + pp10; q00 <= pp00; q11 <= pp11;
    v3 <= v2; k3 <= k2;
  end
  // s3
  logic signed [63:0] t; logic signed [35:0] r11; logic v4q; logic [2:0] k4q;
  always_ff @(posedge clk) begin
    t <= q00 + (mid <<< 16); r11 <= q11;
    v4q <= v3; k4q <= k3;
  end
  // s4
  always_ff @(posedge clk) begin
    p64 <= t + (r11 <<< 32);
    v4 <= v4q; kind4 <= k4q;
  end
endmodule
