// FPUSHARE = FPUSHARE_FLOAT + FPUSHARE_FTRC (docs/fpushare.md); FPUSHARE_FTRC implies FPUSHARE_FLOAT
`ifdef FPUSHARE
 `ifndef FPUSHARE_FLOAT
  `define FPUSHARE_FLOAT
 `endif
 `ifndef FPUSHARE_FTRC
  `define FPUSHARE_FTRC
 `endif
`endif
`ifdef FPUSHARE_FTRC
 `ifndef FPUSHARE_FLOAT
  `define FPUSHARE_FLOAT
 `endif
`endif
// FLOAT and FTRC (single precision). Four register stages (R2 is split in two):
//   R1  FLOAT: magnitude of the integer; FTRC: classification, mantissa and shift amount
//   R2  FLOAT: leading-zero count and normalising shift; FTRC: the right shift (truncation) and the sign
//   R3  FLOAT: rounding and packing; FTRC: saturation; result select
// FTRC: out of range / infinity / NaN saturate with V (manual 10.46); denormal inputs convert by value (to 0).
`ifdef FPUSHARE_FLOAT
// FPUSHARE: FLOAT runs on the FMA unit (sh4_fpu_fma, in_fl: docs/fpushare.md); this unit is FTRC alone (in_op is ignored).
module sh4_fpu_misc
  import sh4_fp_pkg::*;
(
  input  logic        clk,
  input  logic        rst,
  input  logic        in_v,
  input  logic        in_op,     // (unused: FTRC only)
  input  logic [31:0] in_a,
  input  logic        in_rm,     // (unused: FTRC truncates)
  output logic        out_v,
  output logic [31:0] out_res,
  output logic [5:0]  out_flags
);
  // ---------------------------------------------------------------- R1: classification, mantissa and shift amount
  logic        v1, fs1; logic [31:0] m1; logic [4:0] sa1; logic [2:0] cls1;
  logic [30:0] mg;
  always_comb mg = in_a[30:0];
  always_ff @(posedge clk) begin
    v1 <= in_v & ~rst; fs1 <= in_a[31];
    m1  <= {1'b1, in_a[22:0], 8'd0};
    sa1 <= 5'(8'd158 - in_a[30:23]);
    // class: 0 NaN, 1 too big (+inf), 2 too small (-inf, NaN), 3 below one, 4 in range
    if (!in_a[31] && mg > 31'h7F800000)      cls1 <= 3'd0;
    else if (!in_a[31] && mg > 31'h4EFFFFFF) cls1 <= 3'd1;
    else if (in_a[31] && mg > 31'h4F000000)  cls1 <= 3'd2;
    else if (in_a[30:23] < 8'd127)           cls1 <= 3'd3;
    else                                     cls1 <= 3'd4;
  end
  // ---------------------------------------------------------------- R2: the right shift (truncation), then the sign
  logic        va, fsa; logic [31:0] ta; logic [2:0] clsa;
  always_ff @(posedge clk) begin
    va <= v1 & ~rst; fsa <= fs1; clsa <= cls1; ta <= m1 >> sa1;
  end
  logic        v2; logic [31:0] r2; logic [2:0] cls2;
  always_ff @(posedge clk) begin
    v2 <= va & ~rst; cls2 <= clsa;
    r2 <= fsa ? (~ta + 32'd1) : ta;
  end
  // ---------------------------------------------------------------- R3: saturation
  always_ff @(posedge clk) begin
    out_v <= v2 & ~rst;
    out_flags <= 6'd0;
    case (cls2)
      3'd0, 3'd2: begin out_res <= 32'h80000000; out_flags[FV] <= 1'b1; end
      3'd1:       begin out_res <= 32'h7FFFFFFF; out_flags[FV] <= 1'b1; end
      3'd3:       out_res <= 32'd0;
      default:    out_res <= r2;
    endcase
  end
endmodule
`else
module sh4_fpu_misc
  import sh4_fp_pkg::*;
(
  input  logic        clk,
  input  logic        rst,
  input  logic        in_v,
  input  logic        in_op,     // 0 FLOAT (a = integer), 1 FTRC (a = float)
  input  logic [31:0] in_a,
  input  logic        in_rm,
  output logic        out_v,
  output logic [31:0] out_res,
  output logic [5:0]  out_flags
);
  // ---------------------------------------------------------------- R1
  logic        v1, op1, fs1, rm1, z1; logic [31:0] m1; logic [4:0] sa1; logic [2:0] cls1;
  logic [30:0] mg;
  always_comb mg = in_a[30:0];
  always_ff @(posedge clk) begin
    v1 <= in_v & ~rst; op1 <= in_op; rm1 <= in_rm; fs1 <= in_a[31]; z1 <= (in_a == 32'd0);
    // FLOAT: |integer|; FTRC: the mantissa with its leading one at bit 31, shifted right by 158 - exponent
    m1  <= in_op ? {1'b1, in_a[22:0], 8'd0} : (in_a[31] ? (~in_a + 32'd1) : in_a);
    sa1 <= 5'(8'd158 - in_a[30:23]);
    // FTRC class: 0 NaN, 1 too big (+inf), 2 too small (-inf, NaN), 3 below one, 4 in range
    if (!in_a[31] && mg > 31'h7F800000)      cls1 <= 3'd0;
    else if (!in_a[31] && mg > 31'h4EFFFFFF) cls1 <= 3'd1;
    else if (in_a[31] && mg > 31'h4F000000)  cls1 <= 3'd2;
    else if (in_a[30:23] < 8'd127)           cls1 <= 3'd3;
    else                                     cls1 <= 3'd4;
  end

  // ---------------------------------------------------------------- R2
  logic [5:0] lzc; logic [31:0] tv;
  always_comb begin
    lzc = 6'd32;
    for (int i = 0; i < 32; i++) if (m1[i]) lzc = 6'(31 - i);
    tv = m1 >> sa1;
  end
  // R2a: the leading-zero count / the truncating shift; R2b: the normalising shift / the sign (two stages for 100 MHz)
  logic        va, opa, fsa, rma, za; logic [31:0] ma, ta; logic [5:0] lza; logic [2:0] clsa;
  always_ff @(posedge clk) begin
    va <= v1 & ~rst; opa <= op1; fsa <= fs1; rma <= rm1; za <= z1; lza <= lzc; clsa <= cls1; ma <= m1; ta <= tv;
  end
  logic        v2, op2, fs2, rm2, z2; logic [31:0] r2; logic [5:0] lz2; logic [2:0] cls2;
  always_ff @(posedge clk) begin
    v2 <= va & ~rst; op2 <= opa; fs2 <= fsa; rm2 <= rma; z2 <= za; lz2 <= lza; cls2 <= clsa;
    r2 <= opa ? (fsa ? (~ta + 32'd1) : ta) : (ma << lza[4:0]);
  end

  // ---------------------------------------------------------------- R3
  logic [37:0] rp;
  always_comb begin
    rp = rnd_pack(fs2, (10'sd158 - $signed({4'd0, lz2})), r2[31:8], r2[7], |r2[6:0], rm2);   // 127 + (31 - lz)
    if (z2) rp = 38'd0;
  end
  always_ff @(posedge clk) begin
    out_v <= v2 & ~rst;
    out_flags <= 6'd0;
    if (!op2) begin out_res <= rp[31:0]; out_flags <= rp[37:32]; end
    else case (cls2)
      3'd0, 3'd2: begin out_res <= 32'h80000000; out_flags[FV] <= 1'b1; end
      3'd1:       begin out_res <= 32'h7FFFFFFF; out_flags[FV] <= 1'b1; end
      3'd3:       out_res <= 32'd0;
      default:    out_res <= r2;
    endcase
  end
endmodule
`endif

// FCMP/EQ and FCMP/GT, combinational: singles (dbl = 0: a = {FRn, 32'd0}, b = {FRm, 32'd0}) or doubles (the 64-bit
// patterns, exactly). NaN: unordered (T = 0), an sNaN sets V; +0 = -0; denormals compare by value.
module sh4_fpu_cmp (
  input  logic        dbl,
  input  logic [63:0] a,
  input  logic [63:0] b,
  input  logic        gt,
  output logic        t,
  output logic        v
);
  logic [62:0] ma, mb, df; logic na, nb, sa, sb, za, zb, eq, g, lt, em;
  always_comb begin
    ma = a[62:0]; mb = b[62:0];
    {lt, df} = {1'b0, ma} - {1'b0, mb};                      // one subtraction: |a| < |b|, |a| == |b|
    em = (ma == mb);
    if (dbl) begin
      na = (a[62:52] == 11'h7FF) && (a[51:0] != 52'd0); nb = (b[62:52] == 11'h7FF) && (b[51:0] != 52'd0);
      sa = na & a[51]; sb = nb & b[51];
    end else begin
      na = (a[62:55] == 8'hFF) && (a[54:32] != 23'd0); nb = (b[62:55] == 8'hFF) && (b[54:32] != 23'd0);
      sa = na & a[54]; sb = nb & b[54];
    end
    za = (ma == 63'd0); zb = (mb == 63'd0);
    eq = (za & zb) | (em & (a[63] == b[63]));
    if (a[63] != b[63]) g = ~a[63] & ~(za & zb);
    else if (!a[63])    g = ~lt & ~em;
    else                g = lt;
    t = (gt ? g : eq) & ~(na | nb);
    v = sa | sb;
  end
endmodule

`ifdef SH4_PIPE
module sh4_fpu_cmp_stage #(
  parameter int WIDTH = 32,
  parameter int FRAC = 23
) (
  input  logic             clk, en,
  input  logic [WIDTH-1:0] a, b,
  input  logic             gt,
  output logic             t, v
);
  localparam int GROUPS = WIDTH / 8;
  wire [WIDTH-1:0] magnitude_a = {1'b0, a[WIDTH-2:0]};
  wire [WIDTH-1:0] magnitude_b = {1'b0, b[WIDTH-2:0]};
  wire nan_a = (&a[WIDTH-2:FRAC]) && (|a[FRAC-1:0]);
  wire nan_b = (&b[WIDTH-2:FRAC]) && (|b[FRAC-1:0]);
  logic [GROUPS-1:0] equal_group, less_group;
  logic neg_a, same_sign, both_zero, ordered, greater_test;

  always_ff @(posedge clk) if (en) begin
    for (int group = 0; group < GROUPS; group++) begin
      equal_group[group] <= magnitude_a[8*group +: 8] == magnitude_b[8*group +: 8];
      less_group[group] <= magnitude_a[8*group +: 8] < magnitude_b[8*group +: 8];
    end
    neg_a <= a[WIDTH-1];
    same_sign <= a[WIDTH-1] == b[WIDTH-1];
    both_zero <= !(|{a[WIDTH-2:0], b[WIDTH-2:0]});
    ordered <= !(nan_a || nan_b);
    v <= (nan_a && a[FRAC-1]) || (nan_b && b[FRAC-1]);
    greater_test <= gt;
  end

  wire [GROUPS-1:0] first_less;
  genvar group;
  generate
    for (group = 0; group < GROUPS; group = group + 1) begin : g_compare
      if (group == GROUPS-1) assign first_less[group] = less_group[group];
      else assign first_less[group] = less_group[group] && (&equal_group[GROUPS-1:group+1]);
    end
  endgenerate
  wire equal_magnitude = &equal_group;
  wire less_magnitude = |first_less;
  wire equal_value = both_zero || (same_sign && equal_magnitude);
  wire greater_value = same_sign ? (neg_a ? less_magnitude : !less_magnitude && !equal_magnitude)
                                 : !neg_a && !both_zero;
  assign t = ordered && (greater_test ? greater_value : equal_value);
endmodule
`else
`ifdef FPU_FWD_MLAB
module sh4_fpu_cmp_stage #(
  parameter int WIDTH = 32,
  parameter int FRAC = 23
) (
  input  logic             clk, en,
  input  logic [WIDTH-1:0] a, b,
  input  logic             gt,
  output logic             t, v
);
  localparam int GROUPS = WIDTH / 8;
  wire [WIDTH-1:0] magnitude_a = {1'b0, a[WIDTH-2:0]};
  wire [WIDTH-1:0] magnitude_b = {1'b0, b[WIDTH-2:0]};
  wire nan_a = (&a[WIDTH-2:FRAC]) && (|a[FRAC-1:0]);
  wire nan_b = (&b[WIDTH-2:FRAC]) && (|b[FRAC-1:0]);
  logic [GROUPS-1:0] equal_group, less_group;
  logic neg_a, same_sign, both_zero, ordered, greater_test;

  always_ff @(posedge clk) if (en) begin
    for (int group = 0; group < GROUPS; group++) begin
      equal_group[group] <= magnitude_a[8*group +: 8] == magnitude_b[8*group +: 8];
      less_group[group] <= magnitude_a[8*group +: 8] < magnitude_b[8*group +: 8];
    end
    neg_a <= a[WIDTH-1];
    same_sign <= a[WIDTH-1] == b[WIDTH-1];
    both_zero <= !(|{a[WIDTH-2:0], b[WIDTH-2:0]});
    ordered <= !(nan_a || nan_b);
    v <= (nan_a && a[FRAC-1]) || (nan_b && b[FRAC-1]);
    greater_test <= gt;
  end

  wire [GROUPS-1:0] first_less;
  genvar group;
  generate
    for (group = 0; group < GROUPS; group = group + 1) begin : g_compare
      if (group == GROUPS-1) assign first_less[group] = less_group[group];
      else assign first_less[group] = less_group[group] && (&equal_group[GROUPS-1:group+1]);
    end
  endgenerate
  wire equal_magnitude = &equal_group;
  wire less_magnitude = |first_less;
  wire equal_value = both_zero || (same_sign && equal_magnitude);
  wire greater_value = same_sign ? (neg_a ? less_magnitude : !less_magnitude && !equal_magnitude)
                                 : !neg_a && !both_zero;
  assign t = ordered && (greater_test ? greater_value : equal_value);
endmodule
`endif
`endif
