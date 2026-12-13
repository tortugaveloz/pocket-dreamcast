// Execute stage (integer, single clock) of the incremental 200 MHz SH-4: operands and a one-hot control vector come from registers (prepared at RR), nothing in front of the adder.
//   result = OR of group results gated by the one-hot selects; the adder takes its operand preparation (invert / zero / carry-in) inside the carry chain's LUTs.
//   (the logic is that of rtl/bu/bu_x.sv, which is equal to sh4_alu on 400,000 random vectors; here the controls are one vector `xc` indexed by bu2_pkg::XC_*)
module bu2_x
  import bu2_pkg::*;
(
  input  logic        clk,
  input  logic [31:0] a, b,
  input  logic        cin,                        // carry in (a register: prepared at RR)
  input  logic        t_in,
  input  logic [XCW-1:0] xc,
  output logic [31:0] res_s, res_o,           // adder result / everything else: registered separately, the select (the producer's type) is applied by the consumers
  output logic        t_c, o_ax31, o_bx31, t_eq, t_dt, t_str, t_tst, t_az, o_a31, o_a0, o_b31
);
  wire c_add = xc[XC_ADD];
  wire c_and = xc[XC_AND], c_or = xc[XC_OR], c_xor = xc[XC_XOR], c_not = xc[XC_NOT], c_mov = xc[XC_MOV];
  wire [31:0] ax0 = xc[XC_ZERO] ? 32'd0 : a, bx0 = xc[XC_INV] ? ~b : b;                    // operand preparation: inside the carry chain's input LUTs (a, b, zero, inv, sgn)
  wire [31:0] ax = {ax0[31] ^ xc[XC_SGN], ax0[30:0]}, bx = {bx0[31] ^ xc[XC_SGN], bx0[30:0]};   // signed compare: flip the MSBs
  wire [33:0] sum2 = {1'b0, ax, 1'b1} + {1'b0, bx, cin};      // (the carry in enters as the extra LSB: one plain chain, no LUT in front of it)
  wire [32:0] sum = sum2[33:1];
  wire [31:0] lg = ({32{c_and}} & (a & b)) | ({32{c_or}} & (a | b)) | ({32{c_xor}} & (a ^ b)) | ({32{c_not}} & ~b) | ({32{c_mov}} & b);
  logic [31:0] sh, pm;
  always_comb begin
    sh = ({32{xc[XC_SH0]}} & {a[30:0], 1'b0}) | ({32{xc[XC_SH1]}} & {1'b0, a[31:1]}) | ({32{xc[XC_SH2]}} & {a[31], a[31:1]}) | ({32{xc[XC_SH3]}} & {a[30:0], a[31]}) | ({32{xc[XC_SH4]}} & {a[0], a[31:1]})
       | ({32{xc[XC_SH5]}} & {a[30:0], t_in}) | ({32{xc[XC_SH6]}} & {t_in, a[31:1]}) | ({32{xc[XC_SH7]}} & {a[29:0], 2'b0}) | ({32{xc[XC_SH8]}} & {2'b0, a[31:2]})
       | ({32{xc[XC_SH9]}} & {a[23:0], 8'b0}) | ({32{xc[XC_SH10]}} & {8'b0, a[31:8]}) | ({32{xc[XC_SH11]}} & {a[15:0], 16'b0}) | ({32{xc[XC_SH12]}} & {16'b0, a[31:16]});
    pm = ({32{xc[XC_PM0]}} & {{24{b[7]}}, b[7:0]}) | ({32{xc[XC_PM1]}} & {{16{b[15]}}, b[15:0]}) | ({32{xc[XC_PM2]}} & {24'd0, b[7:0]}) | ({32{xc[XC_PM3]}} & {16'd0, b[15:0]})
       | ({32{xc[XC_PM4]}} & {b[31:16], b[7:0], b[15:8]}) | ({32{xc[XC_PM5]}} & {b[15:0], b[31:16]}) | ({32{xc[XC_PM6]}} & {b[15:0], a[31:16]}) | ({32{xc[XC_PM7]}} & {31'd0, t_in});
  end
  always_ff @(posedge clk) begin
    res_s <= sum[31:0];
    res_o <= lg | sh | pm;
    t_c <= sum[32];
    o_ax31 <= ax[31]; o_bx31 <= bx[31];                        // (the overflow of the adder is formed in M1 from these and res_s[31])
    t_eq <= (a == b);
    t_dt <= (a == 32'd1); t_az <= (a == 32'd0); t_tst <= ((a & b) == 32'd0);
    t_str <= (a[31:24] == b[31:24]) | (a[23:16] == b[23:16]) | (a[15:8] == b[15:8]) | (a[7:0] == b[7:0]);
    o_a31 <= a[31]; o_a0 <= a[0]; o_b31 <= b[31];
  end
endmodule
