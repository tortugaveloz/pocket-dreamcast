// Execute stage (integer, single clock) of the incremental 200 MHz SH-4: operands and a one-hot control vector come from registers (prepared at RR).
//   Four result groups, registered separately (nothing behind the carry chain, at most two LUT levels in every other group); the consumers OR / select them:
//     res_s : the adder   (a + b + cin; operand preparation zero / invert / MSB flip inside the chain's input LUTs, carry-in as an extra LSB)
//     res_o : the logic group, one 4-bit truth table f(a_i, b_i) (and, or, xor, not, mov)
//     res_h : the fixed shifts / rotates (sources premerged by position: L1 R1 L2 R2 L8 R8 L16 R16 and the fills of bit 0 / 31)
//     res_p : the permutations (EXTU / EXTS / SWAP / XTRCT / MOVT)
//   Flags for the T bit, registered at the end of X: per-byte partials of the compares (the T unit joins them).
module bu2_x
  import bu2_pkg::*;
(
  input  logic        clk,
  input  logic [31:0] a, b,
  input  logic        cin,                        // carry in (a register: prepared at RR)
  input  logic        t_in,
  input  logic [31:0] sr_img,                     // SR (STC SR,Rn)
  input  logic [XCW-1:0] xc,
  output logic [31:0] res_s, res_o, res_h, res_p,
  output logic        t_c, o_ax31, o_bx31, o_a31, o_a0, alo1,
  output logic [3:0]  eqb, tstb, azb              // per byte: a == b, (a & b) == 0, a == 0
);
  wire [31:0] ax0 = xc[XC_ZERO] ? 32'd0 : a, bx0 = xc[XC_INV] ? ~b : b;                    // operand preparation: inside the carry chain's input LUTs (a, b, zero, inv, sgn)
  wire [31:0] ax = {ax0[31] ^ xc[XC_SGN], ax0[30:0]}, bx = {bx0[31] ^ xc[XC_SGN], bx0[30:0]};   // signed compare: flip the MSBs
  wire [33:0] sum2 = {1'b0, ax, 1'b1} + {1'b0, bx, cin};      // (the carry in enters as the extra LSB: one plain chain, no LUT in front of it)
  wire [32:0] sum = sum2[33:1];
  logic [31:0] lg, sh, pm;
  always_comb begin
    for (int i = 0; i < 32; i++) lg[i] = xc[XC_LT0 + {a[i], b[i]}];                           // f(a_i, b_i) from the 4 truth-table bits
    sh = '0;
    for (int i = 0; i < 32; i++) begin
      if (i >= 1)  sh[i] |= xc[XC_HL1] & a[i-1];
      if (i <= 30) sh[i] |= xc[XC_HR1] & a[i+1];
      if (i >= 2)  sh[i] |= xc[XC_HL2] & a[i-2];
      if (i <= 29) sh[i] |= xc[XC_HR2] & a[i+2];
      if (i >= 8)  sh[i] |= xc[XC_HL8] & a[i-8];
      if (i <= 23) sh[i] |= xc[XC_HR8] & a[i+8];
      if (i >= 16) sh[i] |= xc[XC_HL16] & a[i-16];
      if (i <= 15) sh[i] |= xc[XC_HR16] & a[i+16];
    end
    sh[0]  |= (xc[XC_HF0A31] & a[31]) | (xc[XC_HF0T] & t_in);
    sh[31] |= (xc[XC_HF31A31] & a[31]) | (xc[XC_HF31A0] & a[0]) | (xc[XC_HF31T] & t_in);
    pm = ({32{xc[XC_PM0]}} & {{24{b[7]}}, b[7:0]}) | ({32{xc[XC_PM1]}} & {{16{b[15]}}, b[15:0]}) | ({32{xc[XC_PM2]}} & {24'd0, b[7:0]}) | ({32{xc[XC_PM3]}} & {16'd0, b[15:0]})
       | ({32{xc[XC_PM4]}} & {b[31:16], b[7:0], b[15:8]}) | ({32{xc[XC_PM5]}} & {b[15:0], b[31:16]}) | ({32{xc[XC_PM6]}} & {b[15:0], a[31:16]}) | ({32{xc[XC_PM7]}} & {31'd0, t_in}) | ({32{xc[XC_SRRD]}} & sr_img);
  end
  always_ff @(posedge clk) begin
    res_s <= sum[31:0];
    res_o <= lg; res_h <= sh; res_p <= pm;
    t_c <= sum[32];
    o_ax31 <= ax[31]; o_bx31 <= bx[31];                        // (the overflow of the adder is formed in the T unit from these and res_s[31])
    o_a31 <= a[31]; o_a0 <= a[0];
    for (int k = 0; k < 4; k++) begin
      eqb[k]  <= (a[8*k +: 8] == b[8*k +: 8]);
      tstb[k] <= ((a[8*k +: 8] & b[8*k +: 8]) == 8'd0);
      azb[k]  <= (a[8*k +: 8] == 8'd0);
    end
    alo1 <= (a[7:0] == 8'd1);
  end
endmodule
