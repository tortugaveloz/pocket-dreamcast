// Single-precision fused multiply-add pipeline for FADD, FSUB, FMUL and FMAC (one rounding).
//   FADD/FSUB: P = FRm * 1.0 (sign flipped for FSUB), C = FRn;  FMUL: P = FRn * FRm, no C;  FMAC: P = FR0 * FRm, C = FRn.
// Nine register stages from the operands to the result:
//   R1 unpack and special cases   R2 24x24 product (DSP)   R3 product normalised, order and exponent difference
//   R3b operands ordered          R4 alignment             R4b add / subtract
//   R5a leading zeros             R5 normalisation         R6 rounding and packing
// Denormals: DN=1 reads them as zero; DN=0 raises the FPU error (E) and writes nothing. Results below 2^-126 are
// flushed to zero (U and I). Flags: {E,V,Z,O,U,I}.
module sh4_fpu_fma (
  input  logic        clk,
  input  logic        rst,
  input  logic        in_v,
  input  logic [1:0]  in_op,      // 0 add, 1 sub, 2 mul, 3 mac
  input  logic [31:0] in_a,
  input  logic [31:0] in_b,
  input  logic [31:0] in_c,
  input  logic        in_rm,      // 0 nearest even, 1 toward zero
  input  logic        in_dn,
  output logic        out_v,
  output logic [31:0] out_res,
  output logic [5:0]  out_flags
);
  localparam logic [31:0] QNAN = 32'h7FBFFFFF;
  localparam int FE = 5, FV = 4, FZ = 3, FO = 2, FU = 1, FI = 0;

  // ---------------------------------------------------------------- R1: unpack / special cases
  function automatic logic [2:0] kind(input logic [31:0] x, input logic dn);   // 0 zero 1 norm 2 inf 3 qnan 4 snan 5 denorm
    logic [7:0] e; logic [22:0] f;
    e = x[30:23]; f = x[22:0];
    if (e == 8'hFF)      kind = (f == 0) ? 3'd2 : (f[22] ? 3'd4 : 3'd3);
    else if (e == 8'h00) kind = (f == 0) ? 3'd0 : (dn ? 3'd0 : 3'd5);
    else                 kind = 3'd1;
  endfunction

  logic [31:0] pa, pb, cc;
  logic        has_c;
  logic [2:0]  ka, kb, kc;
  logic        sp_v;
  logic [31:0] sp_res;
  logic [5:0]  sp_fl;
  logic        sp_s, sc_s;
  always_comb begin
    case (in_op)
      2'd0:    begin pa = in_b;                         pb = 32'h3F800000; cc = in_a; has_c = 1'b1; end
      2'd1:    begin pa = {~in_b[31], in_b[30:0]};      pb = 32'h3F800000; cc = in_a; has_c = 1'b1; end
      2'd2:    begin pa = in_a;                         pb = in_b;         cc = 32'd0; has_c = 1'b0; end
      default: begin pa = in_a;                         pb = in_b;         cc = in_c;  has_c = 1'b1; end
    endcase
    ka = kind(pa, in_dn); kb = kind(pb, in_dn); kc = has_c ? kind(cc, in_dn) : 3'd0;
    sp_s = pa[31] ^ pb[31]; sc_s = cc[31];
    sp_v = 1'b1; sp_res = 32'd0; sp_fl = 6'd0;
    if (ka == 3'd4 || kb == 3'd4 || kc == 3'd4) begin sp_res = QNAN; sp_fl[FV] = 1'b1; end
    else if (ka == 3'd3 || kb == 3'd3 || kc == 3'd3) sp_res = QNAN;
    else if (ka == 3'd5 || kb == 3'd5 || kc == 3'd5) sp_fl[FE] = 1'b1;
    else if ((ka == 3'd2 && kb == 3'd0) || (ka == 3'd0 && kb == 3'd2)) begin sp_res = QNAN; sp_fl[FV] = 1'b1; end
    else if (ka == 3'd2 || kb == 3'd2) begin
      if (kc == 3'd2 && sc_s != sp_s) begin sp_res = QNAN; sp_fl[FV] = 1'b1; end
      else sp_res = {sp_s, 31'h7F800000};
    end
    else if (kc == 3'd2) sp_res = {sc_s, 31'h7F800000};
    else if (ka == 3'd0 || kb == 3'd0) begin
      if (!has_c)          sp_res = {sp_s, 31'd0};
      else if (kc == 3'd0) sp_res = {sp_s & sc_s, 31'd0};
      else                 sp_res = cc;
    end
    else sp_v = 1'b0;                   // finite, product non-zero: the datapath
  end

  logic        v1, sp1, rm1;
  logic [31:0] spres1;
  logic [5:0]  spfl1;
  logic        s_p1, s_c1, cz1;
  logic [9:0]  ep1;
  logic [7:0]  ec1;
  logic [23:0] ma1, mb1, mc1;
  always_ff @(posedge clk) begin
    v1 <= in_v & ~rst; sp1 <= sp_v; spres1 <= sp_res; spfl1 <= sp_fl; rm1 <= in_rm;
    s_p1 <= sp_s; s_c1 <= sc_s; cz1 <= (kc == 3'd0);
    ep1 <= {2'b00, pa[30:23]} + {2'b00, pb[30:23]} - 10'd127;
    ec1 <= cc[30:23];
    ma1 <= {1'b1, pa[22:0]}; mb1 <= {1'b1, pb[22:0]}; mc1 <= {1'b1, cc[22:0]};
  end

  // ---------------------------------------------------------------- R2: product
  logic        v2, sp2, rm2, s_p2, s_c2, cz2;
  logic [31:0] spres2; logic [5:0] spfl2;
  logic [9:0]  ep2; logic [7:0] ec2; logic [23:0] mc2;
  logic [47:0] pm2;
  always_ff @(posedge clk) begin
    v2 <= v1 & ~rst; sp2 <= sp1; spres2 <= spres1; spfl2 <= spfl1; rm2 <= rm1;
    s_p2 <= s_p1; s_c2 <= s_c1; cz2 <= cz1; ep2 <= ep1; ec2 <= ec1; mc2 <= mc1;
    pm2 <= ma1 * mb1;
  end

  // ---------------------------------------------------------------- R3: normalise the product
  logic        v3a, sp3a, rm3a, cz3a, s_p3a, s_c3a;
  logic [31:0] spres3a; logic [5:0] spfl3a;
  logic [47:0] pn3a, cn3a; logic signed [9:0] ep3a, ec3a;
  always_ff @(posedge clk) begin
    v3a <= v2 & ~rst; sp3a <= sp2; spres3a <= spres2; spfl3a <= spfl2; rm3a <= rm2; cz3a <= cz2; s_p3a <= s_p2; s_c3a <= s_c2;
    pn3a <= pm2[47] ? pm2 : {pm2[46:0], 1'b0};
    ep3a <= $signed(ep2) + $signed({9'd0, pm2[47]});
    cn3a <= {mc2, 24'd0};
    ec3a <= {2'b00, ec2};
  end

  // ---------------------------------------------------------------- R3c: decide the order, exponent difference
  logic        v3, sp3, rm3, cz3, sw3;
  logic [31:0] spres3; logic [5:0] spfl3;
  logic [47:0] pn3, cn3;
  logic [9:0]  ep3, ec3; logic [6:0] d3; logic s_p3, s_c3;
  logic swap; logic signed [9:0] dd; logic signed [9:0] dd_a, dd_b;
  always_comb begin
    swap = !cz3a && ((ec3a > ep3a) || (ec3a == ep3a && cn3a > pn3a));         // signed 10-bit exponents
    dd_a = ec3a - ep3a; dd_b = ep3a - ec3a;
    dd   = swap ? dd_a : dd_b;
  end
  always_ff @(posedge clk) begin
    v3 <= v3a & ~rst; sp3 <= sp3a; spres3 <= spres3a; spfl3 <= spfl3a; rm3 <= rm3a;
    pn3 <= pn3a; cn3 <= cn3a; ep3 <= ep3a; ec3 <= ec3a; sw3 <= swap; cz3 <= cz3a; s_p3 <= s_p3a; s_c3 <= s_c3a;
    d3  <= (dd > 10'sd120) ? 7'd120 : dd[6:0];
  end

  // ---------------------------------------------------------------- R3b: order the operands
  logic        v3b, sp3b, rm3b, eff3b, sl3b;
  logic [31:0] spres3b; logic [5:0] spfl3b;
  logic [47:0] l3b, s3b; logic [9:0] el3b; logic [6:0] d3b;
  always_ff @(posedge clk) begin
    v3b <= v3 & ~rst; sp3b <= sp3; spres3b <= spres3; spfl3b <= spfl3; rm3b <= rm3;
    l3b  <= sw3 ? cn3 : pn3;
    s3b  <= cz3 ? 48'd0 : (sw3 ? pn3 : cn3);
    el3b <= sw3 ? ec3 : ep3;
    d3b  <= d3;
    sl3b <= sw3 ? s_c3 : s_p3;
    eff3b <= s_p3 ^ s_c3;
  end

  // ---------------------------------------------------------------- R4: align the smaller operand
  logic        v4, sp4, rm4, sl4, eff4;
  logic [31:0] spres4; logic [5:0] spfl4;
  logic [100:0] ll4, ss4; logic [9:0] el4;
  logic [99:0] s100, ssh; logic [99:0] lost_mask; logic stk;
  always_comb begin
    s100 = {s3b, 52'd0};
    ssh  = s100 >> d3b;
    lost_mask = ~({100{1'b1}} << d3b);            // the d3b low bits are shifted out
    stk  = |(s100 & lost_mask);
  end
  always_ff @(posedge clk) begin
    v4 <= v3b & ~rst; sp4 <= sp3b; spres4 <= spres3b; spfl4 <= spfl3b; rm4 <= rm3b; sl4 <= sl3b; eff4 <= eff3b;
    el4 <= el3b;
    ll4 <= {1'b0, l3b, 52'd0};
    ss4 <= {1'b0, ssh[99:1], ssh[0] | stk};
  end

  // ---------------------------------------------------------------- R4b: add / subtract
  logic        v4b, sp4b, rm4b, sl4b;
  logic [31:0] spres4b; logic [5:0] spfl4b;
  logic [100:0] d4b; logic [9:0] el4b;
  always_ff @(posedge clk) begin
    v4b <= v4 & ~rst; sp4b <= sp4; spres4b <= spres4; spfl4b <= spfl4; rm4b <= rm4; sl4b <= sl4; el4b <= el4;
    d4b <= eff4 ? (ll4 - ss4) : (ll4 + ss4);
  end

  // ---------------------------------------------------------------- R5: leading zeros, then normalise
  logic        v5a, sp5a, rm5a, sl5a;
  logic [31:0] spres5a; logic [5:0] spfl5a;
  logic [100:0] d5a; logic [9:0] el5a; logic [6:0] lz5a;
  logic [6:0]  lz;
  always_comb begin
    lz = 7'd101;
    for (int i = 0; i <= 100; i++) if (d4b[i]) lz = 7'(100 - i);
  end
  always_ff @(posedge clk) begin
    v5a <= v4b & ~rst; sp5a <= sp4b; spres5a <= spres4b; spfl5a <= spfl4b; rm5a <= rm4b; sl5a <= sl4b;
    d5a <= d4b; el5a <= el4b; lz5a <= lz;
  end
  logic        v5, sp5, rm5, sl5, zero5;
  logic [31:0] spres5; logic [5:0] spfl5;
  logic [100:0] dn5; logic [9:0] ex5;
  always_ff @(posedge clk) begin
    v5 <= v5a & ~rst; sp5 <= sp5a; spres5 <= spres5a; spfl5 <= spfl5a; rm5 <= rm5a; sl5 <= sl5a;
    zero5 <= (d5a == 101'd0);
    dn5 <= d5a << lz5a;
    ex5 <= el5a + 10'd1 - {3'd0, lz5a[6:0]};         // biased exponent of the leading one (D bit 99 has weight 2^EL)
  end

  // ---------------------------------------------------------------- R6a: mantissa, guard and sticky bits
  logic        v6a, sp6a, rm6a, sl6a, zero6a;
  logic [31:0] spres6a; logic [5:0] spfl6a;
  logic [23:0] m24_6a; logic guard6a, sticky6a; logic [9:0] ex6a;
  always_ff @(posedge clk) begin
    v6a <= v5 & ~rst; sp6a <= sp5; spres6a <= spres5; spfl6a <= spfl5; rm6a <= rm5; sl6a <= sl5; zero6a <= zero5;
    m24_6a <= dn5[100:77]; guard6a <= dn5[76]; sticky6a <= |dn5[75:0]; ex6a <= ex5;
  end

  // ---------------------------------------------------------------- R6: round and pack
  logic [23:0] m24, mr; logic guard, sticky, up, carry;
  logic [9:0]  ex6; logic [31:0] res6; logic [5:0] fl6;
  always_comb begin
    m24 = m24_6a; guard = guard6a; sticky = sticky6a;
    up  = ~rm6a & guard & (sticky | m24[0]);
    {carry, mr} = {1'b0, m24} + {24'd0, up};
    ex6 = carry ? ex6a + 10'd1 : ex6a;
    if (carry) mr = 24'h800000;
    fl6 = 6'd0; res6 = 32'd0;
    if (zero6a) begin res6 = 32'd0; end
    else if ($signed(ex6) <= 0) begin res6 = {sl6a, 31'd0}; fl6[FU] = 1'b1; fl6[FI] = 1'b1; end            // tiny: flushed
    else if ($signed(ex6) >= 255) begin
      res6 = rm6a ? {sl6a, 31'h7F7FFFFF} : {sl6a, 31'h7F800000}; fl6[FO] = 1'b1; fl6[FI] = 1'b1;
    end else begin
      res6 = {sl6a, ex6[7:0], mr[22:0]}; fl6[FI] = guard | sticky;
    end
  end
  always_ff @(posedge clk) begin
    out_v <= v6a & ~rst;
    out_res   <= sp6a ? spres6a : res6;
    out_flags <= sp6a ? spfl6a : fl6;
  end
endmodule
