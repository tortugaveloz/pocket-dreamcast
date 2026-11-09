// Multiply / multiply-accumulate unit: MUL.L MULS.W MULU.W DMULS.L DMULU.L MAC.W MAC.L CLRMAC.
// Three-stage in-order pipeline on one 33x33 signed multiplier (DSP blocks).
// MACH/MACL live here; other instructions touching them wait for 'busy' to drop.
module sh4_mul
  import sh4_pkg::*;
(
  input  logic        clk,
  input  logic        rst,
  input  logic        start,          // one micro-op enters the pipeline this cycle
  input  logic [3:0]  kind,
  input  logic [31:0] a,
  input  logic [31:0] b,
  input  logic        sbit,           // SR.S (saturation)
  // direct MAC register access from LDS/STS (only when !busy)
  input  logic        wr_h,
  input  logic        wr_l,
  input  logic [31:0] wdata,
  output logic [31:0] mach,
  output logic [31:0] macl,
  output logic        busy            // something in flight (excluding the op entering now)
);
  logic        v1, v2, vq, v3;
  logic [3:0]  k1, k2, kq, k3;
  logic signed [65:0] prod_q;
  logic [32:0] a1, b1;
  logic        s1, s2, sq, s3;
  logic signed [65:0] prod;
  logic signed [32:0] sa, sb;

  logic clr_q;
  always_ff @(posedge clk) clr_q <= start && kind == MU_CLR && !rst;
  assign busy = v1 | v2 | vq | v3;

  // stage 1: operand select / extension
  always_ff @(posedge clk) begin
    if (rst) begin v1 <= 1'b0; v2 <= 1'b0; vq <= 1'b0; v3 <= 1'b0; end
    else begin
      v1 <= start;
      v2 <= v1;
      vq <= v2;
      v3 <= vq;
    end
    k1 <= kind; s1 <= sbit;
    case (kind)
      MU_MULSW, MU_MACW: begin a1 <= {{17{a[15]}}, a[15:0]}; b1 <= {{17{b[15]}}, b[15:0]}; end
      MU_MULUW:          begin a1 <= {17'd0, a[15:0]};       b1 <= {17'd0, b[15:0]}; end
      MU_DMULU:          begin a1 <= {1'b0, a};              b1 <= {1'b0, b}; end
      default:           begin a1 <= {a[31], a};             b1 <= {b[31], b}; end   // signed 32
    endcase
  end

  // stage 2: product
  assign sa = $signed(a1);
  assign sb = $signed(b1);
  always_ff @(posedge clk) begin
    prod <= sa * sb;
    k2   <= k1; s2 <= s1;
  end

  // stage 3: the sums (the accumulate reads MACH / MACL here; two accumulating micro-ops are never issued back to back)
  logic signed [63:0] p64, acc, sum, sum_r, p64_r;
  logic signed [64:0] sum48, sum48_r;
  logic signed [32:0] w_ext_r;
  logic [31:0] n_h, n_l;
  logic        ovf;
  logic signed [31:0] w_sum;
  logic signed [32:0] w_ext;
  always_ff @(posedge clk) begin
    prod_q <= prod; kq <= k2; sq <= s2;
    sum_r <= {mach, macl} + prod_q[63:0];
    // (both operands signed: an unsigned concatenation here made the sum unsigned and zero-extended a negative accumulator)
    sum48_r <= $signed({{16{mach[15]}}, mach[15:0], macl}) + $signed({prod_q[63], prod_q[63:0]});
    w_ext_r <= $signed({macl[31], macl}) + $signed(prod_q[32:0]);
    p64_r <= prod_q[63:0];
    k3 <= kq; s3 <= sq;
  end

  // stage 4: select / saturate / write
  always_comb begin
    p64 = p64_r; sum = sum_r; sum48 = sum48_r; w_ext = w_ext_r;
    n_h = mach; n_l = macl; ovf = 1'b0;
    w_sum = w_ext[31:0];
    case (k3)
      MU_MULL, MU_MULSW, MU_MULUW: n_l = p64[31:0];
      MU_DMULS, MU_DMULU:          begin n_h = p64[63:32]; n_l = p64[31:0]; end
      MU_MACW: begin
        if (!s3) begin n_h = sum[63:32]; n_l = sum[31:0]; end
        else begin
          if (w_ext[32] != w_ext[31]) begin
            n_l = w_ext[32] ? 32'h8000_0000 : 32'h7FFF_FFFF;
            n_h = {mach[31:1], 1'b1};
          end else n_l = w_sum;
        end
      end
      MU_MACL: begin
        if (!s3) begin n_h = sum[63:32]; n_l = sum[31:0]; end
        else begin
          if (sum48 > 65'sh0000_7FFF_FFFF_FFFF) begin n_h = {mach[31:16], 16'h7FFF}; n_l = 32'hFFFF_FFFF; end
          else if (sum48 < -65'sh0000_8000_0000_0000) begin n_h = {mach[31:16], 16'h8000}; n_l = 32'h0; end
          else begin n_h = {mach[31:16], sum48[47:32]}; n_l = sum48[31:0]; end
        end
      end
      default: ;
    endcase
  end

  always_ff @(posedge clk) begin
    if (v3) begin
      if (k3 == MU_MULL || k3 == MU_MULSW || k3 == MU_MULUW) macl <= n_l;
      else if (k3 != MU_NONE) begin mach <= n_h; macl <= n_l; end
    end
    if (clr_q) begin mach <= 32'd0; macl <= 32'd0; end      // CLRMAC, one cycle after its start (the unit is busy meanwhile)
    if (wr_h) mach <= wdata;
    if (wr_l) macl <= wdata;
  end
endmodule
