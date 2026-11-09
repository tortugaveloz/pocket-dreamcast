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
  logic        v1, v2;
  logic [3:0]  k1, k2;
  logic [32:0] a1, b1;
  logic        s1, s2;
  logic signed [65:0] prod;
  logic signed [32:0] sa, sb;

  assign busy = v1 | v2;

  // stage 1: operand select / extension
  always_ff @(posedge clk) begin
    if (rst) begin v1 <= 1'b0; v2 <= 1'b0; end
    else begin
      v1 <= start;
      v2 <= v1;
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

  // stage 3: accumulate / write
  logic signed [63:0] p64, acc, sum;
  logic signed [64:0] sum48;
  logic [31:0] n_h, n_l;
  logic        ovf;
  logic signed [31:0] w_sum;
  logic signed [32:0] w_ext;
  always_comb begin
    p64 = prod[63:0];
    acc = {mach, macl};
    sum = acc + p64;
    n_h = mach; n_l = macl; ovf = 1'b0;
    sum48 = $signed({{16{mach[15]}}, mach[15:0], macl}) + {p64[63], p64};
    w_ext = $signed({macl[31], macl}) + $signed(prod[32:0]);
    w_sum = w_ext[31:0];
    case (k2)
      MU_MULL, MU_MULSW, MU_MULUW: n_l = prod[31:0];
      MU_DMULS, MU_DMULU:          begin n_h = prod[63:32]; n_l = prod[31:0]; end
      MU_MACW: begin
        if (!s2) begin n_h = sum[63:32]; n_l = sum[31:0]; end
        else begin
          if (w_ext[32] != w_ext[31]) begin
            n_l = w_ext[32] ? 32'h8000_0000 : 32'h7FFF_FFFF;
            n_h = {mach[31:1], 1'b1};
          end else n_l = w_sum;
        end
      end
      MU_MACL: begin
        if (!s2) begin n_h = sum[63:32]; n_l = sum[31:0]; end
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
    if (v2) begin
      if (k2 == MU_MULL || k2 == MU_MULSW || k2 == MU_MULUW) macl <= n_l;
      else if (k2 != MU_NONE) begin mach <= n_h; macl <= n_l; end
    end
    if (start && kind == MU_CLR) begin mach <= 32'd0; macl <= 32'd0; end   // CLRMAC: only issued when !busy
    if (wr_h) mach <= wdata;
    if (wr_l) macl <= wdata;
  end
endmodule
