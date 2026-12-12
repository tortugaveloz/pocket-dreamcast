// Step 3 (execute): the integer X stage written for 200 MHz: operands and a one-hot control vector come from registers (prepared at RR), nothing in front of the adder.
//   result = OR of group results gated by the one-hot selects; the adder takes its operand preparation (invert / zero / carry-in) inside the carry chain's LUTs.
module bu_x (
  input  logic        clk,
  input  logic [31:0] a, b,
  input  logic        t_in,
  // one-hot control
  input  logic        c_add, c_inv, c_zero, c_cin1, c_cint, c_cinnt,       // adder result and its operand preparation
  input  logic        c_and, c_or, c_xor, c_not, c_mov,                    // logic group
  input  logic [12:0] c_sh,                                                // fixed shifts / rotates: 0 shll, 1 shlr, 2 shar, 3 rotl, 4 rotr, 5 rotcl, 6 rotcr, 7 shll2, 8 shlr2, 9 shll8, 10 shlr8, 11 shll16, 12 shlr16
  input  logic [7:0]  c_pm,                                                // 0 extsb, 1 extsw, 2 extub, 3 extuw, 4 swapb, 5 swapw, 6 xtrct, 7 movt
  output logic [31:0] res,
  output logic        t_c, t_v, t_eq                                       // carry out, overflow, a == b (for the T select a stage later)
);
  wire [31:0] ax = c_zero ? 32'd0 : a;
  wire [31:0] bx = c_inv ? ~b : b;
  wire        cin = c_cin1 | (c_cint & t_in) | (c_cinnt & ~t_in);
  wire [32:0] sum = {1'b0, ax} + {1'b0, bx} + {32'd0, cin};
  wire [31:0] lg = ({32{c_and}} & (a & b)) | ({32{c_or}} & (a | b)) | ({32{c_xor}} & (a ^ b)) | ({32{c_not}} & ~b) | ({32{c_mov}} & b);
  logic [31:0] sh, pm;
  always_comb begin
    sh = ({32{c_sh[0]}} & {a[30:0], 1'b0}) | ({32{c_sh[1]}} & {1'b0, a[31:1]}) | ({32{c_sh[2]}} & {a[31], a[31:1]}) | ({32{c_sh[3]}} & {a[30:0], a[31]}) | ({32{c_sh[4]}} & {a[0], a[31:1]})
       | ({32{c_sh[5]}} & {a[30:0], t_in}) | ({32{c_sh[6]}} & {t_in, a[31:1]}) | ({32{c_sh[7]}} & {a[29:0], 2'b0}) | ({32{c_sh[8]}} & {2'b0, a[31:2]})
       | ({32{c_sh[9]}} & {a[23:0], 8'b0}) | ({32{c_sh[10]}} & {8'b0, a[31:8]}) | ({32{c_sh[11]}} & {a[15:0], 16'b0}) | ({32{c_sh[12]}} & {16'b0, a[31:16]});
    pm = ({32{c_pm[0]}} & {{24{b[7]}}, b[7:0]}) | ({32{c_pm[1]}} & {{16{b[15]}}, b[15:0]}) | ({32{c_pm[2]}} & {24'd0, b[7:0]}) | ({32{c_pm[3]}} & {16'd0, b[15:0]})
       | ({32{c_pm[4]}} & {b[31:16], b[7:0], b[15:8]}) | ({32{c_pm[5]}} & {b[15:0], b[31:16]}) | ({32{c_pm[6]}} & {b[15:0], a[31:16]}) | ({32{c_pm[7]}} & {31'd0, t_in});
  end
  always_ff @(posedge clk) begin
    res <= ({32{c_add}} & sum[31:0]) | lg | sh | pm;
    t_c <= sum[32];
    t_v <= (ax[31] == bx[31]) && (sum[31] != ax[31]);
    t_eq <= (a == b);
  end
endmodule
