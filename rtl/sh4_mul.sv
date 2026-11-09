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
  logic [63:0] prod, prod_q;
  logic [32:0] a1, b1;
  logic        s1, s2, sq, s3;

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

  // stage 2: partial products in the DSP blocks (registered at their outputs), stage 3: their sum (the low 64 bits are all
  // that is used: |product| <= 2^64). With a = aH * 2^18 + aL (aH signed, aL unsigned 18 bits), same for b:
  //   a * b = aH*bH * 2^36 + (aH*bL + aL*bH) * 2^18 + aL*bL, and aL*bL < 2^36, so the first and the last are a concatenation.
  // (Written out so that the partial products are registered once, in the DSP blocks, instead of being carried through both
  // pipeline stages before a combined adder.)
  logic        [35:0] pp_ll;
  logic signed [29:0] pp_hh;
  logic signed [34:0] pp_m;
  always_ff @(posedge clk) begin
    pp_ll <= a1[17:0] * b1[17:0];
    pp_hh <= $signed(a1[32:18]) * $signed(b1[32:18]);
    pp_m  <= $signed(a1[32:18]) * $signed({1'b0, b1[17:0]}) + $signed({1'b0, a1[17:0]}) * $signed(b1[32:18]);
    k2   <= k1; s2 <= s1;
  end
  assign prod = {pp_hh[27:0], pp_ll} + {{11{pp_m[34]}}, pp_m, 18'd0};

  // stage 3: one 64-bit sum, product + prepared addend (the accumulate reads MACH / MACL here; two accumulating micro-ops are
  // never issued back to back). The addend is
  //   0                                   MUL.L, MULS.W, MULU.W, DMULS.L, DMULU.L (the sum is the product)
  //   MACH:MACL                           MAC.W, MAC.L with S = 0
  //   MACL sign-extended to 33 bits       MAC.W with S = 1 (32-bit saturation: overflow when sum[32] != sum[31]; the 16x16
  //                                       product is sign-extended, so sum[32:0] is exact and bits 63:33 are not looked at)
  //   MACH[15:0]:MACL sign-extended       MAC.L with S = 1 (48-bit saturation: overflow when sum[63:47] are not all equal; this
  //                                       cannot overflow 64 bits, |addend| < 2^47 and |product| <= 2^62, so bit 63 is the sign)
  // The addend mode is decided one stage early, from the kind and S (registers, not part of the MACH / MACL read).
  logic        az_q, aw_q, al_q;               // addend: zero / MAC.W with S / MAC.L with S
  logic [63:0] addend;
  logic signed [63:0] sum_r;
  logic [31:0] n_h, n_l;
  logic        ovf_w, ovf_l;
  always_comb begin
    addend[31:0]  = az_q ? 32'd0 : macl;
    addend[32]    = az_q ? 1'b0 : aw_q ? macl[31] : mach[0];
    addend[47:33] = az_q ? 15'd0 : mach[15:1];
    addend[63:48] = az_q ? 16'd0 : al_q ? {16{mach[15]}} : mach[31:16];
  end
  always_ff @(posedge clk) begin
    prod_q <= prod; kq <= k2; sq <= s2;
    az_q <= (k2 != MU_MACW) && (k2 != MU_MACL);
    aw_q <= (k2 == MU_MACW) && s2;
    al_q <= (k2 == MU_MACL) && s2;
    sum_r <= addend + prod_q;
    k3 <= kq; s3 <= sq;
  end

  // stage 4: select / saturate / write
  assign ovf_w = sum_r[32] != sum_r[31];
  assign ovf_l = !((&sum_r[63:47]) || !(|sum_r[63:47]));
  always_comb begin
    n_h = mach; n_l = macl;
    case (k3)
      MU_MULL, MU_MULSW, MU_MULUW: n_l = sum_r[31:0];
      MU_DMULS, MU_DMULU:          begin n_h = sum_r[63:32]; n_l = sum_r[31:0]; end
      MU_MACW: begin
        if (!s3) begin n_h = sum_r[63:32]; n_l = sum_r[31:0]; end
        else if (ovf_w) begin n_l = sum_r[32] ? 32'h8000_0000 : 32'h7FFF_FFFF; n_h = {mach[31:1], 1'b1}; end
        else n_l = sum_r[31:0];
      end
      MU_MACL: begin
        if (!s3) begin n_h = sum_r[63:32]; n_l = sum_r[31:0]; end
        else if (ovf_l) begin n_h = {mach[31:16], sum_r[63] ? 16'h8000 : 16'h7FFF}; n_l = sum_r[63] ? 32'h0 : 32'hFFFF_FFFF; end
        else begin n_h = {mach[31:16], sum_r[47:32]}; n_l = sum_r[31:0]; end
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
