// Single-precision fused multiply-add pipeline for FADD, FSUB, FMUL and FMAC (one rounding).
//   FADD/FSUB: P = FRm * 1.0 (sign flipped for FSUB), C = FRn;  FMUL: P = FRn * FRm, no C;  FMAC: P = FR0 * FRm, C = FRn.
// Six register stages from the operands to the result:
//   R1 unpack and special cases   R2 24x24 product (DSP)   R3 product normalised, operands ordered
//   R4 alignment and add/subtract R5 normalisation        R6 rounding and packing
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

  // ---------------------------------------------------------------- R3: normalise the product, order the operands
  logic        v3, sp3, rm3, eff3, sl3;
  logic [31:0] spres3; logic [5:0] spfl3;
  logic [47:0] l3, s3;
  logic [9:0]  el3; logic [6:0] d3;
  logic [47:0] pn; logic signed [9:0] ep_n; logic [47:0] cn; logic swap; logic signed [9:0] dd; logic signed [9:0] ecx;
  always_comb begin
    pn   = pm2[47] ? pm2 : {pm2[46:0], 1'b0};
    ep_n = $signed(ep2) + $signed({9'd0, pm2[47]});
    cn   = {mc2, 24'd0};
    ecx  = {2'b00, ec2};
    swap = !cz2 && ((ecx > ep_n) || (ecx == ep_n && cn > pn));         // signed 10-bit exponents
    dd   = swap ? (ecx - ep_n) : (ep_n - ecx);
  end
  always_ff @(posedge clk) begin
    v3 <= v2 & ~rst; sp3 <= sp2; spres3 <= spres2; spfl3 <= spfl2; rm3 <= rm2;
    l3  <= swap ? cn : pn;
    s3  <= cz2 ? 48'd0 : (swap ? pn : cn);
    el3 <= swap ? ecx : ep_n;
    d3  <= (dd > 10'sd120) ? 7'd120 : dd[6:0];
    sl3 <= swap ? s_c2 : s_p2;
    eff3 <= s_p2 ^ s_c2;
  end

  // ---------------------------------------------------------------- R4: align and add
  logic        v4, sp4, rm4, sl4;
  logic [31:0] spres4; logic [5:0] spfl4;
  logic [100:0] d4; logic [9:0] el4;
  logic [99:0] s100, ssh; logic [99:0] lost_mask; logic stk;
  logic [100:0] ll, ss;
  always_comb begin
    s100 = {s3, 52'd0};
    ssh  = s100 >> d3;
    lost_mask = ~({100{1'b1}} << d3);            // the d3 low bits are shifted out
    stk  = |(s100 & lost_mask);
    ll   = {1'b0, l3, 52'd0};
    ss   = {1'b0, ssh[99:1], ssh[0] | stk};
  end
  always_ff @(posedge clk) begin
    v4 <= v3 & ~rst; sp4 <= sp3; spres4 <= spres3; spfl4 <= spfl3; rm4 <= rm3; sl4 <= sl3;
    el4 <= el3;
    d4 <= eff3 ? (ll - ss) : (ll + ss);
  end

  // ---------------------------------------------------------------- R5: normalise
  logic        v5, sp5, rm5, sl5, zero5;
  logic [31:0] spres5; logic [5:0] spfl5;
  logic [100:0] dn5; logic [9:0] ex5;
  logic [6:0]  lz;
  always_comb begin
    lz = 7'd101;
    for (int i = 0; i <= 100; i++) if (d4[i]) lz = 7'(100 - i);
  end
  always_ff @(posedge clk) begin
    v5 <= v4 & ~rst; sp5 <= sp4; spres5 <= spres4; spfl5 <= spfl4; rm5 <= rm4; sl5 <= sl4;
    zero5 <= (d4 == 101'd0);
    dn5 <= d4 << lz;
    ex5 <= el4 + 10'd1 - {3'd0, lz};         // biased exponent of the leading one (D bit 99 has weight 2^EL)
  end

  // ---------------------------------------------------------------- R6: round and pack
  logic [23:0] m24, mr; logic guard, sticky, up, carry;
  logic [9:0]  ex6; logic [31:0] res6; logic [5:0] fl6;
  always_comb begin
    m24 = dn5[100:77]; guard = dn5[76]; sticky = |dn5[75:0];
    up  = ~rm5 & guard & (sticky | m24[0]);
    {carry, mr} = {1'b0, m24} + {24'd0, up};
    ex6 = carry ? ex5 + 10'd1 : ex5;
    if (carry) mr = 24'h800000;
    fl6 = 6'd0; res6 = 32'd0;
    if (zero5) begin res6 = 32'd0; end
    else if ($signed(ex6) <= 0) begin res6 = {sl5, 31'd0}; fl6[FU] = 1'b1; fl6[FI] = 1'b1; end            // tiny: flushed
    else if ($signed(ex6) >= 255) begin
      res6 = rm5 ? {sl5, 31'h7F7FFFFF} : {sl5, 31'h7F800000}; fl6[FO] = 1'b1; fl6[FI] = 1'b1;
    end else begin
      res6 = {sl5, ex6[7:0], mr[22:0]}; fl6[FI] = guard | sticky;
    end
  end
  always_ff @(posedge clk) begin
    out_v <= v5 & ~rst;
    out_res   <= sp5 ? spres5 : res6;
    out_flags <= sp5 ? spfl5 : fl6;
  end
endmodule
