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
endpackage
