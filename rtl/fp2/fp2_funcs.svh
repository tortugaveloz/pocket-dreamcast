// the helper functions of sh4_fp_pkg as module-scope functions (textually included by the fp2 modules: Quartus refuses to export a partition that calls functions declared in a package);
// regenerate with the function part of rtl/sh4_fp_pkg.sv when it changes

  // 0 zero  1 normal  2 infinity  3 quiet NaN  4 signalling NaN  5 denormal (only when DN = 0)
  function automatic logic [2:0] kind(input logic [31:0] x, input logic dn);
    logic [7:0] e; logic [22:0] f;
    e = x[30:23]; f = x[22:0];
    if (e == 8'hFF)      kind = (f == 0) ? 3'd2 : (f[22] ? 3'd4 : 3'd3);
    else if (e == 8'h00) kind = (f == 0) ? 3'd0 : (dn ? 3'd0 : 3'd5);
    else                 kind = 3'd1;
  endfunction

  // Special operands of a sum of products (FADD..FMAC: P + C; FIPR / FTRV: four products), summarised per term so that the
  // special result is decided at the end of a pipeline from 8 bits instead of a 38-bit result carried along:
  //   {snan, qnan, den, inv (inf * 0), pinf (a term is +inf), ninf, nz (a term is not zero), zs (every zero term is -0)}
  function automatic logic [7:0] term_info(input logic [2:0] kx, input logic [2:0] ky, input logic s);   // the term x * y
    logic inf, z;
    inf = (kx == 3'd2) || (ky == 3'd2); z = (kx == 3'd0) || (ky == 3'd0);
    term_info = {kx == 3'd4 || ky == 3'd4, kx == 3'd3 || ky == 3'd3, kx == 3'd5 || ky == 3'd5,
                 (kx == 3'd2 && ky == 3'd0) || (kx == 3'd0 && ky == 3'd2), inf & ~s, inf & s, ~z, ~z | s};
  endfunction
  localparam logic [7:0] INFO_NONE = 8'b0000_0001;          // no term
  function automatic logic [7:0] info_merge(input logic [7:0] a, input logic [7:0] b);
    info_merge = {a[7:1] | b[7:1], a[0] & b[0]};
  endfunction
  // the special result of a summary: {special, flags[5:0], result[31:0]} (special = 0: the datapath's result applies)
  function automatic logic [38:0] info_result(input logic [7:0] i);
    logic snan, qnan, den, inv, pinf, ninf, nz, zs;
    {snan, qnan, den, inv, pinf, ninf, nz, zs} = i;
    if (snan)                       info_result = {1'b1, 6'b010000, QNAN};
    else if (qnan)                  info_result = {1'b1, 6'b000000, QNAN};
    else if (den)                   info_result = {1'b1, 6'b100000, 32'd0};
    else if (inv | (pinf & ninf))   info_result = {1'b1, 6'b010000, QNAN};
    else if (pinf)                  info_result = {1'b1, 6'b000000, 32'h7F800000};
    else if (ninf)                  info_result = {1'b1, 6'b000000, 32'hFF800000};
    else if (!nz)                   info_result = {1'b1, 6'b000000, zs, 31'd0};
    else                            info_result = {1'b0, 6'b000000, 32'd0};
  endfunction

  // Round a 24-bit mantissa (bit 23 set) with guard and sticky bits at the biased exponent ex and pack it.
  // returns {flags[5:0], result[31:0]}
  function automatic logic [37:0] rnd_pack(input logic s, input logic signed [9:0] ex, input logic [23:0] m24,
                                          input logic guard, input logic sticky, input logic rm);
    // the rounding increment runs over {exponent, fraction} (a carry out of the fraction increments the exponent);
    // the range checks look at the unrounded exponent, beside the increment
    logic up, ovf, unf; logic [30:0] sm; logic [5:0] fl; logic [31:0] res;
    up  = ~rm & guard & (sticky | m24[0]);
    sm  = {ex[7:0], m24[22:0]} + {30'd0, up};
    ovf = (ex > 10'sd254) | ((ex == 10'sd254) & (sm[30:23] == 8'hFF));
    unf = (ex < 10'sd0)   | ((ex == 10'sd0) & (sm[30:23] == 8'h00));
    fl = 6'd0; res = 32'd0;
    if (unf) begin res = {s, 31'd0}; fl[FU] = 1'b1; fl[FI] = 1'b1; end
    else if (ovf) begin res = rm ? {s, 31'h7F7FFFFF} : {s, 31'h7F800000}; fl[FO] = 1'b1; fl[FI] = 1'b1; end
    else begin res = {s, sm}; fl[FI] = guard | sticky; end
    rnd_pack = {fl, res};
  endfunction

  // Double to single (FPSCR.PR = 1 operands): rounded per rm; exponent range and denormals as for singles.
  // returns {flags[5:0], single[31:0]}
  function automatic logic [37:0] d2s(input logic [63:0] d, input logic rm, input logic dn);
    logic s, up; logic [10:0] e; logic [51:0] f; logic [30:0] sm; logic [31:0] r; logic [5:0] fl;
    s = d[63]; e = d[62:52]; f = d[51:0];
    fl = 6'd0; r = 32'd0;
    if (e == 11'h7FF) begin
      if (f == 0) r = {s, 8'hFF, 23'd0};
      else begin r = {s, 8'hFF, f[51:29]}; if (f[51:29] == 23'd0) r[0] = 1'b1; end
    end else if (e == 11'd0) begin
      r = {s, 31'd0};                                   // zero or a double denormal (far below the single range)
      if (f != 0 && !dn) fl[FE] = 1'b1;
    end else begin
      // single exponent e - 1023 + 127 = e - 896: in range (1..254) its 8 bits are {~e[7], e[6:0]}; the rounding
      // increment runs over {exponent, fraction}, so a carry out of the fraction increments the exponent
      if (e >= 11'd1151) begin r = rm ? {s, 31'h7F7FFFFF} : {s, 31'h7F800000}; fl[FO] = 1'b1; fl[FI] = 1'b1; end
      else if (e <= 11'd896) begin r = {s, 31'd0}; fl[FU] = 1'b1; fl[FI] = 1'b1; end
      else begin
        up = ~rm & f[28] & ((|f[27:0]) | f[29]);
        sm = {~e[7], e[6:0], f[51:29]} + {30'd0, up};
        if (sm[30:23] == 8'hFF) begin r = {s, 31'h7F800000}; fl[FO] = 1'b1; fl[FI] = 1'b1; end     // (only when RN)
        else begin r = {s, sm}; fl[FI] = f[28] | (|f[27:0]); end
      end
    end
    d2s = {fl, r};
  endfunction

  // The same conversion in two halves (one register stage between): d2s_a classifies and prepares the rounding,
  // d2s_b increments and packs.  d2s_b(d2s_a(d, rm), rm, dn) == d2s(d, rm, dn).
  function automatic logic [39:0] d2s_a(input logic [63:0] d, input logic rm);
    logic [10:0] e; logic [51:0] f;
    e = d[62:52]; f = d[51:0];
`ifdef FPU_LOSSY
    d2s_a = {5'd0, d[63:29]};                                 // (the lossy conversion of the 200 MHz FPU, for the reference core of the comparison runs)
`else
    // {s, e==7FF, f==0, e==0, e>=1151, e<=896, up, inexact, ~e[7] e[6:0], f[51:29], fnan(f[51:29]==0)}
    d2s_a = {d[63], (e == 11'h7FF), (f == 52'd0), (e == 11'd0), (e >= 11'd1151), (e <= 11'd896),
             ~rm & f[28] & ((|f[27:0]) | f[29]), f[28] | (|f[27:0]), ~e[7], e[6:0], f[51:29], (f[51:29] == 23'd0)};
`endif
  endfunction
  function automatic logic [37:0] d2s_b(input logic [39:0] p, input logic rm, input logic dn);
`ifdef FPU_LOSSY
    d2s_b = {6'd0, d2s_l({p[34:0], 29'd0})};
`else
    logic s, emax, fz, ez, ebig, esml, up, inx, nz23; logic [30:0] sm; logic [31:0] r; logic [5:0] fl;
    {s, emax, fz, ez, ebig, esml, up, inx} = p[39:32];
    nz23 = p[0];
    fl = 6'd0; r = 32'd0;
    if (emax) begin
      if (fz) r = {s, 8'hFF, 23'd0};
      else begin r = {s, 8'hFF, p[23:1]}; if (nz23) r[0] = 1'b1; end
    end else if (ez) begin
      r = {s, 31'd0};
      if (!fz && !dn) fl[FE] = 1'b1;
    end else if (ebig) begin r = rm ? {s, 31'h7F7FFFFF} : {s, 31'h7F800000}; fl[FO] = 1'b1; fl[FI] = 1'b1; end
    else if (esml) begin r = {s, 31'd0}; fl[FU] = 1'b1; fl[FI] = 1'b1; end
    else begin
      sm = p[31:1] + {30'd0, up};
      if (sm[30:23] == 8'hFF) begin r = {s, 31'h7F800000}; fl[FO] = 1'b1; fl[FI] = 1'b1; end
      else begin r = {s, sm}; fl[FI] = inx; end
    end
    d2s_b = {fl, r};
`endif
  endfunction

  // Double to single, LOSSY and cheap (the 200 MHz FPU, user decision 2026-12-14): the sign, the rebiased exponent and the top 23 fraction bits, truncated;
  // exponent 7FF -> 255 (an infinity or a NaN by the top 23 fraction bits: a NaN whose top bits are zero becomes an infinity), exponent 0 or <= 896 (below the
  // single range, double denormals included) -> signed zero, exponent >= 1151 -> infinity; no flags, no rounding mode.
  function automatic logic [31:0] d2s_l(input logic [63:0] d);
    logic [10:0] e;
    e = d[62:52];
    if (e == 11'h7FF)       d2s_l = {d[63], 8'hFF, d[51:29]};
    else if (e <= 11'd896)  d2s_l = {d[63], 31'd0};
    else if (e >= 11'd1151) d2s_l = {d[63], 31'h7F800000};
    else                    d2s_l = {d[63], ~e[7], e[6:0], d[51:29]};
  endfunction

  // Single to double (exact): denormals are zeros
  function automatic logic [63:0] s2d(input logic [31:0] x);
    logic [7:0] e; logic [22:0] f; logic [10:0] ed;
    e = x[30:23]; f = x[22:0];
    if (e == 8'hFF) s2d = {x[31], 11'h7FF, f, 29'd0};
    else if (e == 8'd0) s2d = {x[31], 63'd0};
    else begin ed = {3'b000, e} + 11'd896; s2d = {x[31], ed, f, 29'd0}; end
  endfunction

  // FPR read indices of an FP-class micro-op (four read ports), decided when the instruction is decoded.
  // fop is one of the sh4_pkg F_* codes (passed as a number to keep this package independent of it).
  function automatic logic [19:0] fp_ri(input logic is_st, input logic is_dbl, input logic is_vec, input logic is_mac,
                                        input logic [4:0] fn, input logic [4:0] fm, input logic [1:0] fvn);
    logic [4:0] r0, r1, r2, r3;
    r0 = fn; r1 = fm; r2 = fn; r3 = 5'd0;                 // the FMA unit takes a, b, c from ports 0, 1, 2: FMAC reads FR0, FRm, FRn
    if (is_mac) r0 = 5'd0;
    if (is_st) r0 = fm;                                    // store data
    if (is_dbl) begin r0 = {fn[4:1], 1'b0}; r1 = {fn[4:1], 1'b1}; r2 = {fm[4:1], 1'b0}; r3 = {fm[4:1], 1'b1}; end
    if (is_vec) begin r0 = {1'b0, fvn, 2'd0}; r1 = {1'b0, fvn, 2'd1}; r2 = {1'b0, fvn, 2'd2}; r3 = {1'b0, fvn, 2'd3}; end
    fp_ri = {r3, r2, r1, r0};
  endfunction
