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
// Single-precision fused multiply-add pipeline for FADD, FSUB, FMUL and FMAC (one rounding), and the steps of a serial
// inner product (FIPR / FTRV with FIPR_SER = 1).
//   FADD/FSUB: P = FRm * 1.0 (sign flipped for FSUB), C = FRn;  FMUL: P = FRn * FRm, no C;  FMAC: P = FR0 * FRm, C = FRn.
//   Inner-product step (in_chain != 0): P = a * b; C = nothing (first step) or the sum of the step issued CHAIN_D cycles
//   earlier, taken from the normalisation stage before rounding (48 bits, truncated); only the last step is rounded and
//   reported (out_v). Steps of up to CHAIN_D independent sums can be interleaved (FTRV: four rows).
// Seven register stages from the operands to the result (named after the eight of an earlier version):
//   R1 unpack, special-operand summary     R2 24x24 product (DSP)         R3 product normalised, order, exponent difference
//   R4 alignment (sticky)                  R6 add / subtract, leading zeros
//   R7 normalisation (the chained sum)     R8 rounding, packing, special results
// Datapath: the larger operand (48 bits) at bits 51:4 of a 53-bit field, the smaller one shifted right with a sticky bit.
// That is exact where cancellation can occur (exponent difference 0 or 1) and keeps guard and sticky bits otherwise.
// Denormals: DN=1 reads them as zero; DN=0 raises the FPU error (E) and writes nothing. Results below 2^-126 are
// flushed to zero (U and I). Flags: {E,V,Z,O,U,I}. Inner products set I for every finite result (manual: FIPR, FTRV).
module sh4_fpu_fma
  import sh4_fp_pkg::*;
(
  input  logic        clk,
  input  logic        rst,
  input  logic        in_v,
`ifdef SH4_PIPE
  input  logic        in_short,
`endif
  input  logic [1:0]  in_op,      // 0 add, 1 sub, 2 mul, 3 mac
  input  logic [1:0]  in_chain,   // 0 one operation; inner-product steps: 1 first, 2 middle, 3 last
  input  logic [31:0] in_a,
  input  logic [31:0] in_b,
  input  logic [31:0] in_c,
  input  logic        in_rm,      // 0 nearest even, 1 toward zero
  input  logic        in_dn,
`ifdef FPUSHARE_FLOAT
  input  logic        in_fl,      // FLOAT (docs/fpushare.md): in_i, an integer, is converted; in_a / in_b / in_c are ignored (in_op = 3, in_chain = 0)
  input  logic [31:0] in_i,
`ifdef FPUSHARE_FTRC
  input  logic        in_ft,      // FTRC: in_b, a float, is converted (in_op = 0, in_chain = 0); out_res is the integer, out_flags only V
`endif
`endif
  output logic        out_v,
  output logic [31:0] out_res,
  output logic [5:0]  out_flags
);
  localparam int CHAIN_D = 4;     // cycles between two steps of one inner product (R3 of a step uses R7 of the previous)
  // FLOAT through the datapath (FPUSHARE): the integer x is the exact sum of C = its unsigned 32-bit pattern (exponent 158: the pattern's bit 31 has
  // the weight 2^31, no hidden bit, positioned at bits 47:16 of the 48-bit field) and the product P = -2^32 * 1.0 when x < 0 (zero otherwise).
  // The adder is exact, the normaliser and the rounder are the datapath's: nothing of the integer-to-float conversion is built twice.
  // FTRC through the datapath (FPUSHARE_FTRC): x * 1.0 + 2^31 with the product truncated to an integer before the addition: the sum is the integer in offset
  // binary (bit 31 inverted), bits 51:20 of the adder's output; the saturating cases are decided from the operand's exponent beside the datapath.
`ifdef SH4_PIPE
  // The two conversions no longer use the multiplier or its addend.
  wire        fl = 1'b0, ft = 1'b0;
  wire [31:0] ii = 32'd0;
  logic trunc1, trunc2;
  logic [31:0] mag2;
`else
`ifdef FPUSHARE_FLOAT
  wire        fl = in_fl;
  wire [31:0] ii = in_i;
`else
  wire        fl = 1'b0;
  wire [31:0] ii = 32'd0;
`endif
`ifdef FPUSHARE_FTRC
  wire        ft = in_ft;
`else
  wire        ft = 1'b0;
`endif
`endif

  // ---------------------------------------------------------------- R1: unpack, special operands
  logic [31:0] pa, pb, cc;
  logic        has_c;

  always_comb begin
    pa = in_a; pb = in_b; cc = in_c; has_c = 1'b1;
    if (in_chain != 2'd0) has_c = 1'b0;
    else case (in_op)
      2'd0:    begin pa = in_b;                    pb = 32'h3F800000; cc = in_a; end
      2'd1:    begin pa = {~in_b[31], in_b[30:0]}; pb = 32'h3F800000; cc = in_a; end
      2'd2:    has_c = 1'b0;
      default: ;
    endcase
  end
  function automatic logic [2:0] kind_f(input logic [3:0] f, input logic dn);    // sh4_fp_pkg::kind from the flags {e0, e255, f0, f22}
    if (f[2])      kind_f = f[1] ? 3'd2 : (f[0] ? 3'd4 : 3'd3);
    else if (f[3]) kind_f = f[1] ? 3'd0 : (dn ? 3'd0 : 3'd5);
    else           kind_f = 3'd1;
  endfunction
  wire [2:0] ka2 = kind_f(fa1, dn1), kb2 = kind_f(fb1, dn1), kc2 = kind_f(fc1, dn1);
  logic        v1, rm1, sp1, sc1; logic [1:0] ch1;
  // the operands' special-value flags (exponent 0, exponent 255, fraction 0, fraction bit 22), each a shallow function of its operand: the kinds and
  // the summary (in2, pz2, cz2) are made from them in R2 (timing: in_op -> operand order -> kind -> summary was a long path into R1)
  logic [3:0]  fa1, fb1, fc1; logic dn1, hc1, fl1, ft1, xe1, xf1;
  logic [9:0]  ep1; logic [7:0] ec1; logic [23:0] ma1, mb1, mc1; logic [7:0] ml1;
`ifdef SH4_PIPE
  // Capture the selected operands at R1. Move exponent arithmetic,
  // special-value detection and zero masking to the product stage.
  // Keep the pipeline tags and the four-cycle chain distance unchanged.
  logic [30:0] raw_a, raw_b, raw_c;
  logic [31:0] raw_i;
  always_ff @(posedge clk) begin
    v1 <= in_v & ~rst & ~in_fl & ~in_ft & ~(in_short & ~in_op[1]);
    trunc1 <= in_v & ~rst & in_ft;
    ch1 <= in_chain; rm1 <= in_rm;
    sp1 <= fl ? ii[31] : pa[31] ^ pb[31]; sc1 <= ~fl & ~ft & cc[31];
    dn1 <= in_dn; hc1 <= has_c | fl | ft; fl1 <= fl; ft1 <= ft;
    raw_a <= pa[30:0]; raw_b <= pb[30:0]; raw_c <= cc[30:0]; raw_i <= ii;
  end
  always_comb begin
    fa1 = fl1 ? (raw_i[31] ? 4'b0000 : 4'b1010) : ft1 ? {raw_a[30:23] == 8'h00, 1'b0, raw_a[30:23] == 8'h00, 1'b0} :
                  {raw_a[30:23] == 8'h00, raw_a[30:23] == 8'hFF, raw_a[22:0] == 23'd0, raw_a[22]};   // (FLOAT: P normal / zero, C normal; FTRC: P zero or normal, its class beside: xe1, xf1)
    xe1 = raw_a[30:23] == 8'hFF; xf1 = raw_a[22:0] == 23'd0;
    fb1 = fl1 ? 4'b0000 : {raw_b[30:23] == 8'h00, raw_b[30:23] == 8'hFF, raw_b[22:0] == 23'd0, raw_b[22]};
    fc1 = (fl1 | ft1) ? 4'b0000 : {raw_c[30:23] == 8'h00, raw_c[30:23] == 8'hFF, raw_c[22:0] == 23'd0, raw_c[22]};
    ep1 = {2'b00, raw_a[30:23]} + {2'b00, raw_b[30:23]} - 10'd127;
    ec1 = raw_c[30:23];
    // zero operands have zero mantissas: a zero product or a missing addend then adds nothing in the datapath
    ma1 = fl1 ? {raw_i[31], 23'd0} : (raw_a[30:23] == 8'd0) ? 24'd0 : {1'b1, raw_a[22:0]};   // (a denormal: zero, or an E error)
    mb1 = fl1 ? 24'h800000 : (raw_b[30:23] == 8'd0) ? 24'd0 : {1'b1, raw_b[22:0]};
    mc1 = ft1 ? 24'h800000 : fl1 ? raw_i[31:8] : (~hc1 || raw_c[30:23] == 8'd0) ? 24'd0 : {1'b1, raw_c[22:0]};
    ml1 = fl1 ? raw_i[7:0] : 8'd0;
  end
`else
`ifdef FPU_FWD_MLAB
  // Capture the selected operands at R1. Move exponent arithmetic,
  // special-value detection and zero masking to the product stage.
  // Keep the pipeline tags and the four-cycle chain distance unchanged.
  logic [30:0] raw_a, raw_b, raw_c;
  logic [31:0] raw_i;
  always_ff @(posedge clk) begin
    v1 <= in_v & ~rst; ch1 <= in_chain; rm1 <= in_rm;
    sp1 <= fl ? ii[31] : pa[31] ^ pb[31]; sc1 <= ~fl & ~ft & cc[31];
    dn1 <= in_dn; hc1 <= has_c | fl | ft; fl1 <= fl; ft1 <= ft;
    raw_a <= pa[30:0]; raw_b <= pb[30:0]; raw_c <= cc[30:0]; raw_i <= ii;
  end
  always_comb begin
    fa1 = fl1 ? (raw_i[31] ? 4'b0000 : 4'b1010) : ft1 ? {raw_a[30:23] == 8'h00, 1'b0, raw_a[30:23] == 8'h00, 1'b0} :
                  {raw_a[30:23] == 8'h00, raw_a[30:23] == 8'hFF, raw_a[22:0] == 23'd0, raw_a[22]};   // (FLOAT: P normal / zero, C normal; FTRC: P zero or normal, its class beside: xe1, xf1)
    xe1 = raw_a[30:23] == 8'hFF; xf1 = raw_a[22:0] == 23'd0;
    fb1 = fl1 ? 4'b0000 : {raw_b[30:23] == 8'h00, raw_b[30:23] == 8'hFF, raw_b[22:0] == 23'd0, raw_b[22]};
    fc1 = (fl1 | ft1) ? 4'b0000 : {raw_c[30:23] == 8'h00, raw_c[30:23] == 8'hFF, raw_c[22:0] == 23'd0, raw_c[22]};
    ep1 = {2'b00, raw_a[30:23]} + {2'b00, raw_b[30:23]} - 10'd127;
    ec1 = raw_c[30:23];
    // zero operands have zero mantissas: a zero product or a missing addend then adds nothing in the datapath
    ma1 = fl1 ? {raw_i[31], 23'd0} : (raw_a[30:23] == 8'd0) ? 24'd0 : {1'b1, raw_a[22:0]};   // (a denormal: zero, or an E error)
    mb1 = fl1 ? 24'h800000 : (raw_b[30:23] == 8'd0) ? 24'd0 : {1'b1, raw_b[22:0]};
    mc1 = ft1 ? 24'h800000 : fl1 ? raw_i[31:8] : (~hc1 || raw_c[30:23] == 8'd0) ? 24'd0 : {1'b1, raw_c[22:0]};
    ml1 = fl1 ? raw_i[7:0] : 8'd0;
  end
`else
  always_ff @(posedge clk) begin
    v1 <= in_v & ~rst; ch1 <= in_chain; rm1 <= in_rm;
    sp1 <= fl ? ii[31] : pa[31] ^ pb[31]; sc1 <= ~fl & ~ft & cc[31];                 // (FLOAT: P is negative for a negative integer, C is the positive pattern)
    fa1 <= fl ? (ii[31] ? 4'b0000 : 4'b1010) : ft ? {pa[30:23] == 8'h00, 1'b0, pa[30:23] == 8'h00, 1'b0} :
                  {pa[30:23] == 8'h00, pa[30:23] == 8'hFF, pa[22:0] == 23'd0, pa[22]};   // (FLOAT: P normal / zero, C normal; FTRC: P zero or normal, its class beside: xe1, xf1)
    xe1 <= pa[30:23] == 8'hFF; xf1 <= pa[22:0] == 23'd0;
    fb1 <= fl ? 4'b0000 : {pb[30:23] == 8'h00, pb[30:23] == 8'hFF, pb[22:0] == 23'd0, pb[22]};
    fc1 <= (fl | ft) ? 4'b0000 : {cc[30:23] == 8'h00, cc[30:23] == 8'hFF, cc[22:0] == 23'd0, cc[22]};
    dn1 <= in_dn; hc1 <= has_c | fl | ft; fl1 <= fl; ft1 <= ft;
    ep1 <= {2'b00, pa[30:23]} + {2'b00, pb[30:23]} - 10'd127;
    ec1 <= cc[30:23];
    // zero operands have zero mantissas: a zero product or a missing addend then adds nothing in the datapath
    ma1 <= fl ? {ii[31], 23'd0} : (pa[30:23] == 8'd0) ? 24'd0 : {1'b1, pa[22:0]};   // (a denormal: zero, or an E error)
    mb1 <= fl ? 24'h800000 : (pb[30:23] == 8'd0) ? 24'd0 : {1'b1, pb[22:0]};
    mc1 <= ft ? 24'h800000 : fl ? ii[31:8] : (~has_c || cc[30:23] == 8'd0) ? 24'd0 : {1'b1, cc[22:0]};
    ml1 <= fl ? ii[7:0] : 8'd0;
  end
`endif
`endif

`ifdef SH4_PIPE
  // An unchained FMUL needs neither the accumulator alignment nor
  // addition. Its product already passes through the R2 normalizer.
  logic short1, short2;
  logic add1;
  // in_short on an ADD or SUB reserves R3 after R1. Its product
  // would have been exactly FRm times 1, including zero masking.
  // Keep R1 classification, R4 alignment and all rounding unchanged.
`ifndef SH4_COMPACT
  always_ff @(posedge clk)
    add1 <= !rst && in_v && in_short && !in_op[1];
`else
  assign add1 = 1'b0;
`endif
  always_ff @(posedge clk) begin
    short1 <= in_short && in_op[1] && in_v && !rst;
    short2 <= short1 && !rst;
  end
`ifndef SYNTHESIS
  always_ff @(posedge clk)
    if (!rst && in_v && in_short && (in_op == 2'd3 || in_chain != 0 || in_fl || in_ft))
      $error("sh4_fpu_fma: invalid short operation");
`endif
`endif
  // ---------------------------------------------------------------- R2: product
  logic        v2, rm2, sp2, sc2, pz2, cz2; logic [1:0] ch2; logic [7:0] in2;
  logic [9:0]  ep2; logic [7:0] ec2; logic [23:0] mc2; logic [7:0] ml2; logic [47:0] pm2;
  always_ff @(posedge clk) begin
    v2 <= v1 & ~rst; ch2 <= ch1; rm2 <= rm1; sp2 <= sp1; sc2 <= sc1;
    pz2 <= (ka2 == 3'd0) || (kb2 == 3'd0);
    cz2 <= ~hc1 || (kc2 == 3'd0);
    in2 <= info_merge(term_info(ka2, kb2, sp1), hc1 ? term_info(kc2, 3'd1, sc1) : INFO_NONE);
    ep2 <= fl1 ? 10'd159 : ep1; ec2 <= (fl1 | ft1) ? 8'd158 : ec1; mc2 <= mc1; ml2 <= ml1;
    pm2 <= ma1 * mb1;
  end

`ifdef FPUSHARE_FTRC
  // FTRC's class (from R1's registers: the exponent of the operand is ep1 = e): 0 in range, 1 too big (0x7FFFFFFF, V), 2 NaN / too small (0x80000000, V), 3 below one (0)
  logic ft2; logic [1:0] ct2;
`ifdef SH4_PIPE
  wire [7:0] te = raw_a[30:23];
  always_ff @(posedge clk) begin
    trunc2 <= trunc1 & ~rst;
    // For 127 <= e <= 158 the shift 158-e fits in five bits.
    // The other exponents saturate or produce zero using ct2.
    mag2 <= {1'b1, raw_a[22:0], 8'd0} >> (5'd30 - te[4:0]);
  end
`endif
  always_ff @(posedge clk) begin
    ft2 <= ft1;
    if (xe1 & ~xf1)                                  ct2 <= 2'd2;                      // NaN
`ifdef SH4_PIPE
    else if (te >= 8'd158 && (xe1 || !sp1 || te != 8'd158 || !xf1))   // (-2^31 is in range)
`else
    else if (ep1[7:0] >= 8'd158 && (xe1 || !sp1 || ep1[7:0] != 8'd158 || !xf1))   // (-2^31 is in range)
`endif
                                                     ct2 <= sp1 ? 2'd2 : 2'd1;
`ifdef SH4_PIPE
    else if (te < 8'd127)                      ct2 <= 2'd3;
`else
    else if (ep1[7:0] < 8'd127)                      ct2 <= 2'd3;
`endif
    else                                             ct2 <= 2'd0;
  end
`endif

  // ---------------------------------------------------------------- R3: normalise the product, order, exponent difference
  // the chained sum of the previous step (R7 registers, below)
  logic [47:0] acc_m; logic signed [9:0] acc_e; logic acc_s, acc_z; logic [7:0] acc_i;
  logic [47:0] pn, cn; logic signed [9:0] epn, ecn, dd, e0, e1, f0, f1, ecp, epc; logic scn, czn, sw, cgt; logic [7:0] inn;
  always_comb begin
    pn  = pm2[47] ? pm2 : {pm2[46:0], 1'b0};
    epn = $signed(ep2) + $signed({9'd0, pm2[47]});
    if (ch2[1]) begin cn = acc_m; ecn = acc_e; scn = acc_s; czn = acc_z; inn = info_merge(in2, acc_i); end
    else        begin cn = {mc2, ml2, 16'd0}; ecn = $signed({2'b00, ec2}); scn = sc2; czn = cz2; inn = in2; end
    // both exponent differences for both cases of the product normalisation, selected afterwards
    e0 = ecn - $signed(ep2); e1 = ecn - $signed(ep2) - 10'sd1;   // C - P
    f0 = $signed(ep2) - ecn; f1 = $signed(ep2) + 10'sd1 - ecn;   // P - C
    ecp = pm2[47] ? e1 : e0; epc = pm2[47] ? f1 : f0;
`ifdef SH4_PIPE
    // Use the normalized product and the selected addend. Only a
    // chained vector sum compares low bits. Keep the low and high
    // comparisons parallel instead of propagating a 48-bit carry.
    cgt = (cn[47:24] > pn[47:24]) |
          ((cn[47:24] == pn[47:24]) & ch2[1] & (acc_m[23:0] > pn[23:0]));
`else
    // C > P for both sources of C (the chained sum, or the addend: its low 24 bits are zero, so only the top 24 bits of P count), the
    // source chosen after the compares
    cgt = ch2[1] ? (pm2[47] ? (acc_m > pm2) : (acc_m > {pm2[46:0], 1'b0}))
                 : (pm2[47] ? (mc2 > pm2[47:24]) : (mc2 > pm2[46:23]));
`endif
    sw  = pz2 | (~czn & ((ecp > 10'sd0) | ((ecp == 10'sd0) & cgt)));
    // |difference| (the order only matters when it is 0 or when the smaller operand is zero), at most 63
    dd  = ecp[9] ? epc : ecp;
  end
`ifdef SH4_PIPE
  // The nonzero significand with the larger magnitude is placed
  // first. Zero exponent masks both mantissas even when an unflushed
  // denormal raises an exception. Preserve the order on equal zeros.
  wire [7:0] add_p = raw_a[30:23];
  wire [7:0] add_c = raw_c[30:23];
  wire [8:0] add_pc = {1'b0,add_p} - {1'b0,add_c};
  wire [7:0] add_cp = add_c - add_p;
  wire [7:0] add_gap = add_pc[8] ? add_cp : add_pc[7:0];
  wire add_sw = (ka2 == 3'd0) || ((kc2 != 3'd0) && (|add_c) && (raw_c > raw_a));
  wire [7:0] add_info = info_merge(term_info(ka2, 3'd1, sp1), term_info(kc2, 3'd1, sc1));
`endif
  logic        v3, rm3, sw3, sp3, sc3; logic [1:0] ch3; logic [7:0] in3;
  logic [47:0] pn3, cn3; logic signed [9:0] ep3, ec3; logic [5:0] d3;
  always_ff @(posedge clk) begin
`ifdef SH4_PIPE
    v3 <= v2 & ~rst & ~short2;
    ch3 <= ch2; rm3 <= rm2; sp3 <= sp2; sc3 <= scn; in3 <= inn;
`else
    v3 <= v2 & ~rst; ch3 <= ch2; rm3 <= rm2; sp3 <= sp2; sc3 <= scn; in3 <= inn;
`endif
    pn3 <= pn; cn3 <= cn; ep3 <= epn; ec3 <= ecn; sw3 <= sw;
    d3  <= (dd > 10'sd63) ? 6'd63 : dd[5:0];
`ifdef SH4_PIPE
    if (add1) begin
      v3 <= !rst;
      ch3 <= 2'd0; rm3 <= rm1; sp3 <= sp1; sc3 <= sc1; in3 <= add_info;
      pn3 <= {ma1,24'd0}; cn3 <= {mc1,24'd0};
      ep3 <= $signed({2'b00,add_p}); ec3 <= $signed({2'b00,add_c});
      sw3 <= add_sw; d3 <= (|add_gap[7:6]) ? 6'd63 : add_gap[5:0];
    end
`endif
  end

`ifdef FPUSHARE_FTRC
  logic ft3; logic [1:0] ct3;
  always_ff @(posedge clk) begin ft3 <= ft2; ct3 <= ct2; end
`endif
  // ---------------------------------------------------------------- R4: align the smaller operand
  logic [47:0] lo, so; logic [51:0] s52, ssh; logic stk;
  always_comb begin
    lo  = sw3 ? cn3 : pn3;
    so  = sw3 ? pn3 : cn3;                    // (zero when that operand is zero)
    s52 = {so, 4'd0};
    ssh = s52 >> d3;
    stk = |(s52 & ~({52{1'b1}} << d3));       // the bits shifted out
  end
  logic        v4, rm4, sl4, eff4; logic [1:0] ch4; logic [7:0] in4;
  logic [52:0] ll4, ss4; logic signed [9:0] el4;
  always_ff @(posedge clk) begin
    v4 <= v3 & ~rst; ch4 <= ch3; rm4 <= rm3; in4 <= in3;
    sl4 <= sw3 ? sc3 : sp3; eff4 <= sp3 ^ sc3;
    el4 <= sw3 ? ec3 : ep3;
    ll4 <= {1'b0, lo, 4'd0};
`ifdef FPUSHARE_FTRC
    ss4 <= {1'b0, ssh[51:1], ssh[0] | stk} & ~(ft3 ? 53'hFFFFF : 53'd0);      // (FTRC: the product's integer part only: truncation)
`else
    ss4 <= {1'b0, ssh[51:1], ssh[0] | stk};
`endif
`ifdef SH4_PIPE
    // FLOAT enters at R4. At exponent 158, bit 51 weighs 2^31.
    // For a negative integer x, |x| = 2^31 - x[30:0]. The shared
    // adder handles INT_MIN too. Normalisation and rounding are unchanged.
    // An operation in R3 owns the adder. Otherwise only FLOAT can
    // supply data. Keep cancellation and opcode decode on the tag
    // alone, so they need not drive the mantissa and exponent muxes.
    if (!v3) begin
      v4 <= in_v && in_fl && !rst; ch4 <= 2'd0; rm4 <= in_rm; in4 <= 8'b0000_0011;  // finite, use z7 for zero
      sl4 <= in_i[31]; eff4 <= in_i[31]; el4 <= 10'sd158;
      ll4 <= {1'b0, in_i[31], 51'd0};
      ss4 <= {2'b0, in_i[30:0], 20'd0};
    end
`endif
  end
`ifdef FPUSHARE_FTRC
  logic ft4; logic [1:0] ct4;
  always_ff @(posedge clk) begin ft4 <= ft3; ct4 <= ct3; end
`endif

  // ---------------------------------------------------------------- R5: add / subtract (the larger operand first: no sign
  // change), leading zeros
  logic [52:0] sm5; logic [5:0] lz;
  always_comb begin
    sm5 = eff4 ? (ll4 - ss4) : (ll4 + ss4);
    lz = 6'd53;
    for (int i = 0; i <= 52; i++) if (sm5[i]) lz = 6'(52 - i);
  end
  logic        v6, rm6, sl6, z6; logic [1:0] ch6; logic [7:0] in6;
  logic [52:0] sm6; logic signed [9:0] el6; logic [5:0] lz6;
  always_ff @(posedge clk) begin
    v6 <= v4 & ~rst; ch6 <= ch4; rm6 <= rm4; in6 <= in4; sl6 <= sl4; el6 <= el4;
    sm6 <= sm5; lz6 <= lz; z6 <= eff4 ? (ll4 == ss4) : ((ll4 | ss4) == 53'd0);   // zero, beside the adder
  end

`ifdef FPUSHARE_FTRC
  logic ft6; logic [1:0] ct6;
  always_ff @(posedge clk) begin ft6 <= ft4; ct6 <= ct4; end         // (R5 takes the clock of the adder: the tags wait one stage)
`endif
  // ---------------------------------------------------------------- R7: normalise (leading one at bit 52)
  logic        v7, rm7, sl7, z7; logic [1:0] ch7; logic [7:0] in7;
  logic [52:0] nm7; logic signed [9:0] ex7;
  always_ff @(posedge clk) begin
    v7 <= v6 & ~rst; ch7 <= ch6; rm7 <= rm6; in7 <= in6; sl7 <= sl6; z7 <= z6;
`ifdef SH4_PIPE
    if (trunc2) begin v7 <= !rst; ch7 <= 2'd0; end
    if (short2) begin
      v7 <= v2 & ~rst; ch7 <= 2'd0; rm7 <= rm2; in7 <= in2;
      sl7 <= sp2; z7 <= pz2; nm7 <= {pn, 5'd0}; ex7 <= epn;
    end else begin
      nm7 <= sm6 << lz6;
      ex7 <= el6 + 10'sd1 - $signed({4'd0, lz6});
    end
`else
    nm7 <= sm6 << lz6;
    ex7 <= el6 + 10'sd1 - $signed({4'd0, lz6});      // bit 51 of the field has the weight of the larger operand's leading one
`endif
  end
`ifdef SH4_PIPE
`ifndef SYNTHESIS
  always_ff @(posedge clk)
    if (!rst && short2 && v6)
      $error("sh4_fpu_fma: multiple products at R7");
`endif
`endif
`ifdef FPUSHARE_FTRC
  logic ft7; logic [1:0] ct7; logic [31:0] iv7;
`ifdef SH4_PIPE
  // FTRC shares the R1 operand, sign and classification logic. Supply
  // the truncated integer to the existing saturating output stage.
  always_ff @(posedge clk) begin
    ft7 <= trunc2;
    ct7 <= ct2;
    iv7 <= sp2 ? -mag2 : mag2;
  end
`ifndef SYNTHESIS
  always_ff @(posedge clk) if (!rst) begin
    if (add1 && v2 && !short2)
      $error("sh4_fpu_fma: two results need R3");
    if (add1 && (raw_b != 31'h3f800000 || ch1 != 0 || !hc1))
      $error("sh4_fpu_fma: invalid scalar add operands");
    if (in_v && (in_fl || in_ft) && (in_short || in_chain != 0 || (in_fl && in_ft) || (in_ft && in_op != 0)))
      $error("sh4_fpu_fma: invalid conversion");
    if (v2 && ch2[1] && (!v7 || ft7 || (ch7 != 1 && ch7 != 2)))
      $error("sh4_fpu_fma: inner product consumed an absent chain");
    if (in_v && in_fl && v3) $error("sh4_fpu_fma: FLOAT collision at R4");
    if (trunc2 && (short2 || v6)) $error("sh4_fpu_fma: FTRC collision at R7");
  end
`endif
`else
  always_ff @(posedge clk) begin ft7 <= ft6; ct7 <= ct6; iv7 <= {~sm6[51], sm6[50:20]}; end     // FTRC: the integer, bit 31 back (the sum was in offset binary)
`endif
`endif
  assign acc_m = nm7[52:5]; assign acc_e = ex7; assign acc_s = sl7; assign acc_z = z7; assign acc_i = in7;

  // ---------------------------------------------------------------- R8: round and pack, special results
  logic [37:0] rp; logic [38:0] sr; logic chn;
  always_comb begin
    rp  = rnd_pack(sl7, ex7, nm7[52:29], nm7[28], |nm7[27:0], rm7);
    sr  = info_result(in7);
    chn = (ch7 != 2'd0);
  end
  always_ff @(posedge clk) begin
    out_v <= v7 & ~rst & (ch7 == 2'd0 || ch7 == 2'd3);
`ifdef FPUSHARE_FTRC
    if (ft7) case (ct7)
      2'd0:    begin out_res <= iv7;        out_flags <= 6'd0; end
      2'd1:    begin out_res <= 32'h7FFFFFFF; out_flags <= 6'b010000; end
      2'd2:    begin out_res <= 32'h80000000; out_flags <= 6'b010000; end
      default: begin out_res <= 32'd0;      out_flags <= 6'd0; end
    endcase
    else
`endif
    if (sr[38])   begin out_res <= sr[31:0]; out_flags <= sr[37:32]; end
    else if (z7)  begin out_res <= 32'd0;    out_flags <= {5'd0, chn}; end            // exact cancellation: +0
    else          begin out_res <= rp[31:0]; out_flags <= rp[37:32] | {5'd0, chn}; end
  end
endmodule
