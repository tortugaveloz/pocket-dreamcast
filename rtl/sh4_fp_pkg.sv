// Shared single-precision helpers for the FPU units.
package sh4_fp_pkg;
  localparam logic [31:0] QNAN = 32'h7FBFFFFF;
  localparam int FE = 5, FV = 4, FZ = 3, FO = 2, FU = 1, FI = 0;

  // 0 zero  1 normal  2 infinity  3 quiet NaN  4 signalling NaN  5 denormal (only when DN = 0)
  function automatic logic [2:0] kind(input logic [31:0] x, input logic dn);
    logic [7:0] e; logic [22:0] f;
    e = x[30:23]; f = x[22:0];
    if (e == 8'hFF)      kind = (f == 0) ? 3'd2 : (f[22] ? 3'd4 : 3'd3);
    else if (e == 8'h00) kind = (f == 0) ? 3'd0 : (dn ? 3'd0 : 3'd5);
    else                 kind = 3'd1;
  endfunction

  // Round a 24-bit mantissa (bit 23 set) with guard and sticky bits at the biased exponent ex and pack it.
  // returns {flags[5:0], result[31:0]}
  function automatic logic [37:0] rnd_pack(input logic s, input logic signed [9:0] ex, input logic [23:0] m24,
                                          input logic guard, input logic sticky, input logic rm);
    logic up, carry; logic [23:0] mr; logic signed [9:0] e6; logic [5:0] fl; logic [31:0] res;
    up = ~rm & guard & (sticky | m24[0]);
    {carry, mr} = {1'b0, m24} + {24'd0, up};
    e6 = carry ? ex + 10'sd1 : ex;
    if (carry) mr = 24'h800000;
    fl = 6'd0; res = 32'd0;
    if (e6 <= 0) begin res = {s, 31'd0}; fl[FU] = 1'b1; fl[FI] = 1'b1; end
    else if (e6 >= 255) begin res = rm ? {s, 31'h7F7FFFFF} : {s, 31'h7F800000}; fl[FO] = 1'b1; fl[FI] = 1'b1; end
    else begin res = {s, e6[7:0], mr[22:0]}; fl[FI] = guard | sticky; end
    rnd_pack = {fl, res};
  endfunction

  // Double to single (FPSCR.PR = 1 operands): rounded per rm; exponent range and denormals as for singles.
  // returns {flags[5:0], single[31:0]}
  function automatic logic [37:0] d2s(input logic [63:0] d, input logic rm, input logic dn);
    logic s; logic [10:0] e; logic [51:0] f; logic signed [12:0] ex; logic [37:0] rp; logic [31:0] r; logic [5:0] fl;
    s = d[63]; e = d[62:52]; f = d[51:0];
    fl = 6'd0; r = 32'd0;
    if (e == 11'h7FF) begin
      if (f == 0) r = {s, 8'hFF, 23'd0};
      else begin r = {s, 8'hFF, f[51:29]}; if (f[51:29] == 23'd0) r[0] = 1'b1; end
    end else if (e == 11'd0) begin
      r = {s, 31'd0};                                   // zero or a double denormal (far below the single range)
      if (f != 0 && !dn) fl[FE] = 1'b1;
    end else begin
      ex = $signed({2'b00, e}) - 13'sd896;              // e - 1023 + 127
      if (ex >= 13'sd255) begin r = rm ? {s, 31'h7F7FFFFF} : {s, 31'h7F800000}; fl[FO] = 1'b1; fl[FI] = 1'b1; end
      else if (ex <= 13'sd0) begin r = {s, 31'd0}; fl[FU] = 1'b1; fl[FI] = 1'b1; end
      else begin rp = rnd_pack(s, ex[9:0], {1'b1, f[51:29]}, f[28], |f[27:0], rm); r = rp[31:0]; fl = rp[37:32]; end
    end
    d2s = {fl, r};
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
  function automatic logic [19:0] fp_ri(input logic is_st, input logic is_dbl, input logic is_vec,
                                        input logic [4:0] fn, input logic [4:0] fm, input logic [1:0] fvn);
    logic [4:0] r0, r1, r2, r3;
    r0 = fn; r1 = fm; r2 = 5'd0; r3 = 5'd0;               // FR0 on port 2 for FMAC
    if (is_st) r0 = fm;                                    // store data
    if (is_dbl) begin r0 = {fn[4:1], 1'b0}; r1 = {fn[4:1], 1'b1}; r2 = {fm[4:1], 1'b0}; r3 = {fm[4:1], 1'b1}; end
    if (is_vec) begin r0 = {1'b0, fvn, 2'd0}; r1 = {1'b0, fvn, 2'd1}; r2 = {1'b0, fvn, 2'd2}; r3 = {1'b0, fvn, 2'd3}; end
    fp_ri = {r3, r2, r1, r0};
  endfunction
endpackage
