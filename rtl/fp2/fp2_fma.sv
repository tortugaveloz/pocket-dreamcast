// 200 MHz single precision fused multiply-add pipeline (FADD, FSUB, FMUL, FMAC and the steps of a serial inner product): bit-for-bit the algorithm of rtl/sh4_fpu_fma.sv
// (the 100 MHz unit: the same function, the stages cut into pieces of at most about two LUT levels or one carry chain).  Fully pipelined, one operation per clock.
//   R1  operand selection (FADD / FSUB / FMUL / FMAC)        R2  signs, class flags, exponent sum, mantissas
//   R3  kinds, product (DSP, first register)                 R4  term summaries, product (second register)
//   R5  product normalised, order operands (the chain's accumulator joins here)
//   R6  exponent differences, magnitude compare              R7  swap decision, shift amount
//   R8  larger / smaller operand                             R9..R11  align the smaller (coarse, fine, sticky)
//   R12..R13  add / subtract (two chunks)                    R14..R18  leading zeros, normalise (the accumulator leaves here)
//   R19..R22  round, increment, overflow / underflow, pack, special results
// FLOAT and FTRC run on this datapath (the 100 MHz unit's FPUSHARE, docs/fpushare.md): FLOAT = C + P with C the unsigned 32-bit pattern of the integer (exponent 158, no hidden bit) and P = -2^32 for a negative
// integer; FTRC = x * 1.0 + 2^31 with the aligned product truncated to an integer (the 20 low bits of the shifted operand cleared in R11); the sum is the integer in offset binary (bit 31 inverted), it
// travels through the normaliser stages untouched (their shift amounts are forced to 0) and leaves in the rounder's mantissa field, the class (in range, +big, NaN / -big, below one) in the exponent field.
// FMA_CD: the clocks between two steps of one inner product (R5 .. R18) = 14; FMA_LAT = 25 (R0, R0b, R1 .. R22, one more for the rounding decision).


module fp2_fma
  import sh4_fp_pkg::*;
(
  input  logic        clk,
  input  logic        rst,
  input  logic        in_v,
  input  logic [1:0]  in_op,      // 0 add, 1 sub, 2 mul, 3 mac
  input  logic [1:0]  in_chain,   // 0 one operation; inner-product steps: 1 first, 2 middle, 3 last
  input  logic [31:0] in_a,
  input  logic [31:0] in_b,
  input  logic [31:0] in_c,
  input  logic        in_rm,      // 0 nearest even, 1 toward zero
  input  logic        in_dn,
  input  logic        in_fl,      // FLOAT (FPUSHARE): in_i, an integer, is converted; in_a / in_b / in_c are ignored (in_op = 3, in_chain = 0)
  input  logic [31:0] in_i,
  input  logic        in_ft,      // FTRC: in_b, a float, is converted (in_op = 0, in_chain = 0); out_res is the integer, out_flags only V
  output logic        out_v,
  output logic        out_vn,     // the value out_v takes in the next clock (the controller registers its own copy with the tag of the operation)
  output logic [31:0] out_res,
  output logic [5:0]  out_flags
);
  `include "fp2_funcs.svh"
  // ---------------------------------------------------------------- R0: the inputs registered (the operand multiplexers of the controller end here)
  logic r0_v, r0_rm, r0_dn, r0_fl, r0_ft; logic [1:0] r0_op, r0_chain; logic [31:0] r0_a, r0_b, r0_c, r0_i;
  always_ff @(posedge clk) begin r0_v <= in_v & ~rst; r0_op <= in_op; r0_chain <= in_chain; r0_a <= in_a; r0_b <= in_b; r0_c <= in_c; r0_rm <= in_rm; r0_dn <= in_dn; r0_fl <= in_fl; r0_ft <= in_ft; r0_i <= in_i; end
  // ---------------------------------------------------------------- R0b: the class flags of the three operands ({e == 0, e == 255, f == 0, f[22]}), the operands passed on
  function automatic logic [3:0] flg(input logic [31:0] x);
    flg = {x[30:23] == 8'h00, x[30:23] == 8'hFF, x[22:0] == 23'd0, x[22]};
  endfunction
  logic        r0b_v, r0b_rm, r0b_dn, r0b_fl, r0b_ft; logic [1:0] r0b_op, r0b_chain; logic [31:0] r0b_a, r0b_b, r0b_c, r0b_i; logic [3:0] f0b_a, f0b_b, f0b_c;
  always_ff @(posedge clk) begin
    r0b_v <= r0_v & ~rst; r0b_op <= r0_op; r0b_chain <= r0_chain; r0b_rm <= r0_rm; r0b_dn <= r0_dn; r0b_a <= r0_a; r0b_b <= r0_b; r0b_c <= r0_c; r0b_fl <= r0_fl & (r0_chain == 2'd0); r0b_ft <= r0_ft & (r0_chain == 2'd0); r0b_i <= r0_i;       // (the controller's start registers of the last operation stay set while an inner product runs: its steps are no FLOAT / FTRC)
    f0b_a <= flg(r0_a); f0b_b <= flg(r0_b); f0b_c <= flg(r0_c);
  end
  // ---------------------------------------------------------------- R1: operand selection
  logic        v1, rm1, dn1, hc1, fl1, ft1, xe1, xf1; logic [1:0] ch1; logic [31:0] pa1, pb1, cc1; logic [3:0] fa1, fb1, fc1;
  always_ff @(posedge clk) begin
    v1 <= r0b_v & ~rst; ch1 <= r0b_chain; rm1 <= r0b_rm; dn1 <= r0b_dn; fl1 <= r0b_fl; ft1 <= r0b_ft; xe1 <= f0b_b[2]; xf1 <= f0b_b[1];
    pa1 <= r0b_a; pb1 <= r0b_b; cc1 <= r0b_c; hc1 <= 1'b1; fa1 <= f0b_a; fb1 <= f0b_b; fc1 <= f0b_c;
    if (r0b_chain != 2'd0) hc1 <= 1'b0;
    else case (r0b_op)
      2'd0:    begin pa1 <= r0b_b;                     pb1 <= 32'h3F800000; cc1 <= r0b_a; fa1 <= f0b_b; fb1 <= 4'b0010; fc1 <= f0b_a; end
      2'd1:    begin pa1 <= {~r0b_b[31], r0b_b[30:0]}; pb1 <= 32'h3F800000; cc1 <= r0b_a; fa1 <= f0b_b; fb1 <= 4'b0010; fc1 <= f0b_a; end
      2'd2:    hc1 <= 1'b0;
      default: ;
    endcase
    if (r0b_fl) begin       // FLOAT: P = -2^32 * 1.0 (a negative integer; zero otherwise: the sign of pa1 and the flags), C = the pattern (cc1: the integer itself, taken apart in R2)
      pa1 <= {r0b_i[31], 31'd0}; pb1 <= 32'd0; cc1 <= r0b_i; hc1 <= 1'b1;
      fa1 <= r0b_i[31] ? 4'b0000 : 4'b1010; fb1 <= 4'b0000; fc1 <= 4'b0000;
    end
    if (r0b_ft) begin       // FTRC: x * 1.0 (a zero or a normal operand: its class is decided on the side) + 2^31
      cc1 <= 32'h4F000000; hc1 <= 1'b1; fa1 <= {f0b_b[3], 1'b0, f0b_b[3], 1'b0}; fc1 <= 4'b0000;
    end
  end
  // ---------------------------------------------------------------- R2: signs, class flags, exponent sum, mantissas
  logic        v2, rm2, dn2, hc2, sp2, sc2, ge2, eq2, lt2, xe2, xf2, sg2; logic [1:0] ch2; logic [3:0] fa2, fb2, fc2; logic signed [9:0] ep2; logic [7:0] ec2; logic [23:0] ma2, mb2, mc2; logic [7:0] ml2;
  always_ff @(posedge clk) begin
    v2 <= v1 & ~rst; ch2 <= ch1; rm2 <= rm1; dn2 <= dn1; hc2 <= hc1;
    sp2 <= pa1[31] ^ pb1[31]; sc2 <= cc1[31] & ~fl1;
    ge2 <= (pa1[30:23] >= 8'd158); eq2 <= (pa1[30:23] == 8'd158); lt2 <= (pa1[30:23] < 8'd127); xe2 <= xe1; xf2 <= xf1; sg2 <= pa1[31];       // (FTRC: the class of the operand, decided in R3)
    fa2 <= fa1; fb2 <= fb1; fc2 <= fc1;
    ep2 <= fl1 ? 10'sd286 : {2'b00, pa1[30:23]} + {2'b00, pb1[30:23]};      // (FLOAT: 159 + 127)     // (the bias 127 is taken off in R5, together with the carry of the product normalisation: a plain two-operand add here)
    ec2 <= fl1 ? 8'd158 : cc1[30:23];
    ma2 <= fa1[3] ? 24'd0 : {v1, pa1[22:0]};     // (the hidden bit is v1: a result of a clock without a valid micro-op is never used; the LUT gives the DSP's input register a hold margin)
    mb2 <= fb1[3] ? 24'd0 : {v1, pb1[22:0]};
    mc2 <= fl1 ? cc1[31:8] : (~hc1 || fc1[3]) ? 24'd0 : {1'b1, cc1[22:0]};
    ml2 <= fl1 ? cc1[7:0] : 8'd0;
  end
  // ---------------------------------------------------------------- R3: kinds, product (first register of the DSP block)
  function automatic logic [2:0] kind_f(input logic [3:0] f, input logic dn);    // sh4_fp_pkg::kind from the flags {e0, e255, f0, f22}
    if (f[2])      kind_f = f[1] ? 3'd2 : (f[0] ? 3'd4 : 3'd3);
    else if (f[3]) kind_f = f[1] ? 3'd0 : (dn ? 3'd0 : 3'd5);
    else           kind_f = 3'd1;
  endfunction
  logic        v3, rm3, hc3, sp3, sc3; logic [1:0] ch3, ct3; logic [2:0] ka3, kb3, kc3; logic signed [9:0] ep3; logic [7:0] ec3; logic [23:0] mc3; logic [7:0] ml3; logic [47:0] pm3;
  always_ff @(posedge clk) begin
    v3 <= v2 & ~rst; ch3 <= ch2; rm3 <= rm2; hc3 <= hc2; sp3 <= sp2; sc3 <= sc2;
    ka3 <= kind_f(fa2, dn2); kb3 <= kind_f(fb2, dn2); kc3 <= kind_f(fc2, dn2);
    ep3 <= ep2; ec3 <= ec2; mc3 <= mc2; ml3 <= ml2;
    // FTRC's class: 0 in range, 1 too big (0x7FFFFFFF, V), 2 NaN / too small (0x80000000, V), 3 below one (0); -2^31 is in range
    if (xe2 & ~xf2)                                   ct3 <= 2'd2;
    else if (ge2 & (xe2 | ~sg2 | ~eq2 | ~xf2))        ct3 <= sg2 ? 2'd2 : 2'd1;
    else if (lt2)                                     ct3 <= 2'd3;
    else                                              ct3 <= 2'd0;
    pm3 <= ma2 * mb2;
  end
  // ---------------------------------------------------------------- R4: term summaries, product (second register)
  logic        v4, rm4, sp4, sc4, pz4, cz4; logic [1:0] ch4, ct4; logic [7:0] tp4, tc4; logic signed [9:0] ep4; logic [7:0] ec4; logic [23:0] mc4; logic [7:0] ml4; logic [47:0] pm4;
  always_ff @(posedge clk) begin
    v4 <= v3 & ~rst; ch4 <= ch3; rm4 <= rm3; sp4 <= sp3; sc4 <= sc3;
    pz4 <= (ka3 == 3'd0) || (kb3 == 3'd0);
    cz4 <= ~hc3 || (kc3 == 3'd0);
    tp4 <= term_info(ka3, kb3, sp3);
    tc4 <= hc3 ? term_info(kc3, 3'd1, sc3) : INFO_NONE;
    ep4 <= ep3; ec4 <= ec3; mc4 <= mc3; ml4 <= ml3; ct4 <= ct3;
    pm4 <= pm3;
  end
  // the FTRC tag follows the operation (ftq[k]: the operation in stage Rk is an FTRC), its class (ct) to R8
  logic [22:2] ftq; logic [1:0] ct5, ct6, ct7;
  always_ff @(posedge clk) begin
    ftq[2] <= ft1; for (int k = 3; k <= 22; k++) ftq[k] <= ftq[k-1];      // (ftq[k]: the operation in stage Rk of the numbering of the header; the rounder's extra stage R20a makes the last registers R22)
    ct5 <= ct4; ct6 <= ct5; ct7 <= ct6;
  end
  // ---------------------------------------------------------------- R5: product normalised, operand order set up; the accumulator of an inner product (the result of the step CD clocks ago) joins here
  logic [47:0] acc_m; logic signed [9:0] acc_e; logic acc_s, acc_z; logic [7:0] acc_i;       // R18
  logic        v5, rm5, sp5, sc5, pz5, cz5; logic [1:0] ch5; logic [7:0] in5; logic [47:0] pn5, cn5; logic signed [9:0] ep5, ec5;
  wire         useacc = ch4[1];
  wire  [7:0]  ain = useacc ? acc_i : INFO_NONE;
  always_ff @(posedge clk) begin
    v5 <= v4 & ~rst; ch5 <= ch4; rm5 <= rm4; sp5 <= sp4; pz5 <= pz4;
    pn5 <= pm4[47] ? pm4 : {pm4[46:0], 1'b0};
    ep5 <= ep4 + $signed({8'b11100000, pm4[47], ~pm4[47]});       // = ep4 - 127 + pm4[47]
    if (useacc) begin cn5 <= acc_m; ec5 <= acc_e; sc5 <= acc_s; cz5 <= acc_z; end
    else        begin cn5 <= {mc4, ml4, 16'd0}; ec5 <= $signed({2'b00, ec4}); sc5 <= sc4; cz5 <= cz4; end
    in5 <= info_merge(info_merge(tp4, tc4), ain);
  end
  // ---------------------------------------------------------------- R6: exponent differences, magnitude compare
  logic        v6, rm6, sp6, sc6, pz6, cz6, gx6, ezx6, gh6, eh6, gm6, em6, gl6; logic [1:0] ch6; logic [7:0] in6; logic [47:0] pn6, cn6; logic signed [9:0] ep6, ec6, ecp6, epc6;
  wire signed [9:0] ecd5 = ec5 - ep5;
  always_ff @(posedge clk) begin
    v6 <= v5 & ~rst; ch6 <= ch5; rm6 <= rm5; sp6 <= sp5; sc6 <= sc5; pz6 <= pz5; cz6 <= cz5; in6 <= in5; pn6 <= pn5; cn6 <= cn5; ep6 <= ep5; ec6 <= ec5;
    ecp6 <= ecd5; epc6 <= ep5 - ec5; gh6 <= (cn5[47:32] > pn5[47:32]); eh6 <= (cn5[47:32] == pn5[47:32]); gm6 <= (cn5[31:16] > pn5[31:16]); em6 <= (cn5[31:16] == pn5[31:16]); gl6 <= (cn5[15:0] > pn5[15:0]);   // (the 48-bit compare in three 16-bit pieces: a 24-bit compare was a 3-LAB carry chain)
    gx6 <= ~cz5 & ~ecd5[9] & (ec5 != ep5); ezx6 <= ~cz5 & (ec5 == ep5);   // (the exponent cases of the swap decision with the addend-zero flag folded in: one LUT behind the registers in the next stage)
  end
  // ---------------------------------------------------------------- R7: swap decision (the addend is the larger operand), alignment shift
  logic        v7, rm7, sp7, sc7; (* dont_merge, preserve *) logic [5:0] sw7v;      // sw7v: six private copies of the swap decision (each drives a part of the 48 + 48-bit operand muxes)
  logic [1:0] ch7; logic [7:0] in7; logic [47:0] pn7, cn7; logic signed [9:0] ep7, ec7; logic [5:0] d7;
  wire  signed [9:0] dd6 = ecp6[9] ? epc6 : ecp6;
  wire  signed [9:0] ctm1 = $signed({8'b0, ct7}) - 10'sd1;       // (FTRC: the class - 1 travels in the exponent field: the normaliser's exponent step adds 1 back, with no leading zeros counted)
  always_ff @(posedge clk) begin
    v7 <= v6 & ~rst; ch7 <= ch6; rm7 <= rm6; sp7 <= sp6; sc7 <= sc6; in7 <= in6; pn7 <= pn6; cn7 <= cn6; ep7 <= ep6; ec7 <= ec6;
    for (int k = 0; k < 6; k++) sw7v[k] <= pz6 | gx6 | (ezx6 & (gh6 | (eh6 & (gm6 | (em6 & gl6)))));
    d7  <= (dd6 > 10'sd63) ? 6'd63 : dd6[5:0];
  end
  // ---------------------------------------------------------------- R8: the larger and the smaller operand
  logic        v8, rm8, sl8, eff8; logic [1:0] ch8; logic [7:0] in8; logic [47:0] lo8, so8; logic signed [9:0] el8; logic [5:0] d8; (* dont_merge, preserve *) logic [2:0] d8b;
  always_ff @(posedge clk) begin
    v8 <= v7 & ~rst; ch8 <= ch7; rm8 <= rm7; in8 <= in7; d8 <= d7;
    d8b <= d7[5:3];
    for (int k = 0; k < 4; k++) begin lo8[12*k +: 12] <= sw7v[k] ? cn7[12*k +: 12] : pn7[12*k +: 12]; so8[12*k +: 12] <= sw7v[k] ? pn7[12*k +: 12] : cn7[12*k +: 12]; end
    sl8 <= sw7v[4] ? sc7 : sp7; eff8 <= sp7 ^ sc7; el8 <= ftq[7] ? ctm1 : sw7v[5] ? ec7 : ep7;
  end
  // ---------------------------------------------------------------- R9 .. R11: shift the smaller operand right by d (coarse: 8 * d[5:3], fine: d[2:0]) with the sticky bit of what falls off
  logic        v9, rm9, sl9, eff9; logic [1:0] ch9; logic [7:0] in9; logic [47:0] lo9; logic signed [9:0] el9; logic [5:0] d9; logic [51:0] xc9; logic [6:0] g9; (* dont_merge, preserve *) logic [2:0] d9b;
  wire  [51:0] x8 = {so8, 4'd0}; wire [55:0] x8p = {4'd0, x8};
  wire  [51:0] xs_a = x8 >> {d8[5:3], 3'b000}, xs_b = x8 >> {d8b, 3'b000};          // (the two halves of the coarse shifter have their own copy of the shift amount)
  always_ff @(posedge clk) begin
    d9b <= d8[2:0];
    v9 <= v8 & ~rst; ch9 <= ch8; rm9 <= rm8; in9 <= in8; d9 <= d8; lo9 <= lo8; sl9 <= sl8; eff9 <= eff8; el9 <= el8;
    xc9 <= {xs_a[51:26], xs_b[25:0]};
    for (int j = 0; j < 7; j++) g9[j] <= |x8p[8*j +: 8];
  end
  wire  [51:0] xf_a = xc9 >> d9[2:0], xf_b = xc9 >> d9b;
  logic        v10, rm10, sl10, eff10; logic [1:0] ch10; logic [7:0] in10; logic [47:0] lo10; logic signed [9:0] el10; logic [5:0] d10; logic [51:0] xf10; logic [7:1] prc10, prf10;
  always_ff @(posedge clk) begin
    v10 <= v9 & ~rst; ch10 <= ch9; rm10 <= rm9; in10 <= in9; d10 <= d9; lo10 <= lo9; sl10 <= sl9; eff10 <= eff9; el10 <= el9;
    xf10 <= {xf_a[51:26], xf_b[25:0]};
    for (int k = 1; k < 8; k++) begin prc10[k] <= |(g9 & ((7'd1 << k) - 7'd1)); prf10[k] <= |(xc9 & ((52'd1 << k) - 52'd1)); end
  end
  logic        v11, rm11, sl11, eff11; logic [1:0] ch11; logic [7:0] in11; logic [47:0] lo11; logic signed [9:0] el11; logic [52:0] ss11;
  wire         stk10 = ((d10[5:3] != 3'd0) ? prc10[d10[5:3]] : 1'b0) | ((d10[2:0] != 3'd0) ? prf10[d10[2:0]] : 1'b0);
  always_ff @(posedge clk) begin
    v11 <= v10 & ~rst; ch11 <= ch10; rm11 <= rm10; in11 <= in10; lo11 <= lo10; sl11 <= sl10; eff11 <= eff10; el11 <= el10;
    ss11 <= ({1'b0, xf10[51:1], xf10[0] | stk10} & ~(ftq[10] ? 53'hFFFFF : 53'd0)) ^ {53{eff10}};      // (FTRC: the product's integer part only: truncation)                    // (the complement for a subtraction is formed here: the adder's input is a register)
  end
  // ---------------------------------------------------------------- R12 .. R13: add / subtract (the larger operand first: no sign change), two chunks
  logic        v12, rm12, sl12, eff12, c12; logic [1:0] ch12; logic [7:0] in12; logic signed [9:0] el12; logic [26:0] slo12; logic [25:0] llh12, sbh12;
  wire  [52:0] ll11 = {1'b0, lo11, 4'd0};
  wire  [52:0] sb11 = ss11;
  logic [27:0] lo_sum;
  always_comb lo_sum = {1'b0, ll11[26:1], eff11} + {1'b0, sb11[26:0]};     // (ll11[3:0] = 0: the carry-in of a subtraction goes into bit 0 of the operand: one two-operand adder, not a three-operand one)
  always_ff @(posedge clk) begin
    v12 <= v11 & ~rst; ch12 <= ch11; rm12 <= rm11; in12 <= in11; sl12 <= sl11; eff12 <= eff11; el12 <= el11;
    slo12 <= lo_sum[26:0]; c12 <= lo_sum[27]; llh12 <= ll11[52:27]; sbh12 <= sb11[52:27];
  end
  logic        v13, rm13, sl13; logic [1:0] ch13; logic [7:0] in13; logic signed [9:0] el13; logic [52:0] sm13;
  always_ff @(posedge clk) begin
    v13 <= v12 & ~rst; ch13 <= ch12; rm13 <= rm12; in13 <= in12; sl13 <= sl12; el13 <= el12;
    sm13 <= {llh12 + sbh12 + {25'd0, c12}, slo12};
  end
  // ---------------------------------------------------------------- R14 .. R18: leading zero count and normalisation (a 56 bit field: three zeros appended at the bottom)
  logic        v14, rm14, sl14; logic [1:0] ch14; logic [7:0] in14; logic signed [9:0] el14; logic [55:0] sm14; logic [6:0] any14;
  wire  [55:0] sm56 = {sm13, 3'b000};
  always_ff @(posedge clk) begin
    v14 <= v13 & ~rst; ch14 <= ch13; rm14 <= rm13; in14 <= in13; sl14 <= sl13; el14 <= el13; sm14 <= sm56;
    for (int g = 0; g < 7; g++) any14[g] <= |sm56[55 - 8*g -: 8];
  end
  logic        v15, rm15, sl15, z15; logic [1:0] ch15; logic [7:0] in15; logic signed [9:0] el15; logic [55:0] sm15; logic [2:0] gi15;
  always_ff @(posedge clk) begin
    v15 <= v14 & ~rst; ch15 <= ch14; rm15 <= rm14; in15 <= in14; sl15 <= sl14; el15 <= el14; sm15 <= sm14;
    z15 <= ~(|any14);
    gi15 <= (ftq[14] | any14[0]) ? 3'd0 : any14[1] ? 3'd1 : any14[2] ? 3'd2 : any14[3] ? 3'd3 : any14[4] ? 3'd4 : any14[5] ? 3'd5 : 3'd6;
  end
  logic        v16, rm16, sl16, z16; logic [1:0] ch16; logic [7:0] in16; logic signed [9:0] el16; logic [55:0] sm16; logic [2:0] gi16;
  always_ff @(posedge clk) begin
    v16 <= v15 & ~rst; ch16 <= ch15; rm16 <= rm15; in16 <= in15; sl16 <= sl15; el16 <= el15; z16 <= z15; gi16 <= gi15;
    sm16 <= sm15 << {gi15, 3'b000};
  end
  logic        v17, rm17, sl17, z17; logic [1:0] ch17; logic [7:0] in17; logic signed [9:0] el17; logic [55:0] sm17; logic [2:0] gi17, lz17; logic [5:0] lzf17; logic signed [9:0] elp17;
  always_ff @(posedge clk) begin
    v17 <= v16 & ~rst; ch17 <= ch16; rm17 <= rm16; in17 <= in16; sl17 <= sl16; el17 <= el16; z17 <= z16; gi17 <= gi16; sm17 <= sm16;
    elp17 <= el16 + 10'sd1;
    lzf17 <= ftq[16] ? 6'd0 : z16 ? 6'd53 : {gi16, (sm16[55] ? 3'd0 : sm16[54] ? 3'd1 : sm16[53] ? 3'd2 : sm16[52] ? 3'd3 : sm16[51] ? 3'd4 : sm16[50] ? 3'd5 : sm16[49] ? 3'd6 : 3'd7)};
    lz17 <= (ftq[16] | sm16[55]) ? 3'd0 : sm16[54] ? 3'd1 : sm16[53] ? 3'd2 : sm16[52] ? 3'd3 : sm16[51] ? 3'd4 : sm16[50] ? 3'd5 : sm16[49] ? 3'd6 : 3'd7;
  end
  logic        v18, rm18, sl18, z18; logic [1:0] ch18; logic [7:0] in18; logic signed [9:0] ex18; logic [52:0] nm18;
  always_ff @(posedge clk) begin
    v18 <= v17 & ~rst; ch18 <= ch17; rm18 <= rm17; in18 <= in17; sl18 <= sl17; z18 <= z17;
    nm18 <= (sm17 << lz17) >> 3;
    ex18 <= elp17 - $signed({4'd0, lzf17});
  end
  assign acc_m = nm18[52:5]; assign acc_e = ex18; assign acc_s = sl18; assign acc_z = z18; assign acc_i = in18;
  // ---------------------------------------------------------------- R19: exponent range flags, the special result, the sticky bits in two pieces
  logic        v19, rm19, sl19, z19, rd19, l19, stA19, stB19, gt254_19, eq254_19, neg19, eq0_19, chn19; logic [1:0] ch19; logic [23:0] m24_19; logic [7:0] ex8_19; logic [38:0] sr19; logic [8:0] lw19;
  always_ff @(posedge clk) begin
    v19 <= v18 & ~rst; ch19 <= ch18; rm19 <= rm18; sl19 <= sl18; z19 <= z18; chn19 <= (ch18 != 2'd0);
    m24_19 <= nm18[52:29]; ex8_19 <= ex18[7:0]; lw19 <= nm18[28:20];       // (FTRC: the integer's low nine bits)
    rd19 <= nm18[28]; l19 <= nm18[29]; stA19 <= |nm18[27:14]; stB19 <= |nm18[13:0];
    gt254_19 <= (ex18 > 10'sd254); eq254_19 <= (ex18 == 10'sd254); neg19 <= ex18[9]; eq0_19 <= (ex18 == 10'sd0);
    sr19 <= info_result(in18);
  end
  // ---------------------------------------------------------------- R20: rounding decision
  logic        v20a, rm20a, sl20a, z20a, up20a, inx20a, gt254_20a, eq254_20a, neg20a, eq0_20a, chn20a; logic [1:0] ch20a; logic [23:0] m24_20a; logic [7:0] ex8_20a; logic [38:0] sr20a; logic [8:0] lw20a;
  always_ff @(posedge clk) begin
    v20a <= v19 & ~rst; ch20a <= ch19; rm20a <= rm19; sl20a <= sl19; z20a <= z19; chn20a <= chn19; m24_20a <= m24_19; ex8_20a <= ex8_19;
    lw20a <= lw19;
    up20a <= ~rm19 & rd19 & (stA19 | stB19 | l19) & ~ftq[19];
    inx20a <= rd19 | stA19 | stB19;
    gt254_20a <= gt254_19; eq254_20a <= eq254_19; neg20a <= neg19; eq0_20a <= eq0_19; sr20a <= sr19;
  end
  // ---------------------------------------------------------------- R21: round (increment of {exponent, fraction})
  logic        v20, rm20, sl20, z20, inx20, gt254_20, eq254_20, neg20, eq0_20, chn20; logic [1:0] ch20; logic [30:0] sm20; logic [38:0] sr20; logic [8:0] lw20;
  always_ff @(posedge clk) begin
    lw20 <= lw20a;
    v20 <= v20a & ~rst; ch20 <= ch20a; rm20 <= rm20a; sl20 <= sl20a; z20 <= z20a; chn20 <= chn20a; inx20 <= inx20a; sr20 <= sr20a;
    gt254_20 <= gt254_20a; eq254_20 <= eq254_20a; neg20 <= neg20a; eq0_20 <= eq0_20a;
    sm20 <= {ex8_20a, m24_20a[22:0]} + {30'd0, up20a};
  end

  // ---------------------------------------------------------------- R21: overflow / underflow
  logic        v21, rm21, sl21, z21, inx21, ovf21, unf21, chn21; logic [1:0] ch21; logic [30:0] sm21; logic [38:0] sr21; logic [8:0] lw21;
  always_ff @(posedge clk) begin
    lw21 <= lw20;
    v21 <= v20 & ~rst; ch21 <= ch20; rm21 <= rm20; sl21 <= sl20; z21 <= z20; chn21 <= chn20; inx21 <= inx20; sr21 <= sr20; sm21 <= sm20;
    ovf21 <= gt254_20 | (eq254_20 & (sm20[30:23] == 8'hFF));
    unf21 <= neg20 | (eq0_20 & (sm20[30:23] == 8'h00));
  end
  // ---------------------------------------------------------------- R22: pack, special results
  assign out_vn = v21 & ~rst & (ch21 == 2'd0 || ch21 == 2'd3);
  always_ff @(posedge clk) begin
    out_v <= out_vn;
    if (ftq[22]) case (sm21[24:23])                  // FTRC: the integer, offset binary in the mantissa field (+ the low nine bits), the class in the exponent field
      2'd0:    begin out_res <= {~sm21[22], sm21[21:0], lw21}; out_flags <= 6'd0; end
      2'd1:    begin out_res <= 32'h7FFFFFFF;                  out_flags <= 6'b010000; end
      2'd2:    begin out_res <= 32'h80000000;                  out_flags <= 6'b010000; end
      default: begin out_res <= 32'd0;                         out_flags <= 6'd0; end
    endcase
    else if (sr21[38])      begin out_res <= sr21[31:0];  out_flags <= sr21[37:32]; end
    else if (z21)      begin out_res <= 32'd0;       out_flags <= {5'd0, chn21}; end
    else if (unf21)    begin out_res <= {sl21, 31'd0}; out_flags <= {1'b0, 1'b0, 1'b0, 1'b0, 1'b1, 1'b1} | {5'd0, chn21}; end                                     // {U, I}
    else if (ovf21)    begin out_res <= rm21 ? {sl21, 31'h7F7FFFFF} : {sl21, 31'h7F800000}; out_flags <= 6'b000101 | {5'd0, chn21}; end                      // {O, I}
    else               begin out_res <= {sl21, sm21}; out_flags <= {5'd0, inx21 | chn21}; end
  end
endmodule
