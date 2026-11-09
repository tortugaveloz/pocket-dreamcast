// Integer ALU for the SH-4 EX group (add/sub/logic/shift/extend/DIV1 ...).
module sh4_alu
  import sh4_pkg::*;
(
  input  logic [5:0]  op,
  input  logic [31:0] a,        // Rn operand
  input  logic [31:0] b,        // Rm operand or immediate
  input  logic        t_in,
  input  logic        m_in,
  input  logic        q_in,
  output logic [31:0] res,
  output logic        t_out,
  output logic        m_out,
  output logic        q_out
);
  // ---- one adder/subtractor serves ADD ADDC ADDV SUB SUBC SUBV NEG NEGC DT DIV1
  logic [31:0] ax, bx;
  logic        cin, div_sub;
  logic [32:0] sum;
  logic        ovf;
  always_comb begin
    ax = a; bx = b; cin = 1'b0;
    div_sub = (q_in == m_in);                       // DIV1 subtracts when the old Q equals M
    case (op)
      A_ADDC:  cin = t_in;
      A_SUB, A_SUBV:  begin bx = ~b; cin = 1'b1; end
      A_SUBC:  begin bx = ~b; cin = ~t_in; end
      A_NEG:   begin ax = 32'd0; bx = ~b; cin = 1'b1; end
      A_NEGC:  begin ax = 32'd0; bx = ~b; cin = ~t_in; end
      A_DT:    begin bx = 32'hFFFF_FFFF; end
      A_DIV1:  begin ax = {a[30:0], t_in}; bx = div_sub ? ~b : b; cin = div_sub; end
      default: ;
    endcase
    sum = {1'b0, ax} + {1'b0, bx} + {32'd0, cin};
    ovf = (ax[31] == bx[31]) && (sum[31] != ax[31]);
  end

  // ---- one right shifter serves SHAD / SHLD in both directions (left shift = reverse, shift, reverse)
  logic        neg, fill, zero_amt;
  logic [4:0]  amt;
  logic [31:0] rin, rout, sh_res;
  logic signed [32:0] sx;
  function automatic logic [31:0] rev(input logic [31:0] x);
    for (int i = 0; i < 32; i++) rev[i] = x[31 - i];
  endfunction
  always_comb begin
    neg      = b[31];
    amt      = neg ? (~b[4:0] + 5'd1) : b[4:0];
    zero_amt = neg && (b[4:0] == 5'd0);             // a negative amount of 32 or 0 mod 32 shifts by 32
    fill     = (op == A_SHAD) && neg && a[31];
    rin      = a;                                  // already reversed by A_SHPRE when the shift is to the left
    sx       = $signed({fill, rin}) >>> amt;
    rout     = sx[31:0];
    sh_res   = zero_amt ? {32{fill}} : (neg ? rout : rev(rout));
  end

  logic [31:0] bb;
  always_comb begin
    res = 32'd0; t_out = t_in; m_out = m_in; q_out = q_in; bb = b;
    case (op)
      A_ADD, A_SUB, A_NEG:        res = sum[31:0];
      A_ADDC:  begin res = sum[31:0]; t_out = sum[32]; end
      A_SUBC, A_NEGC:  begin res = sum[31:0]; t_out = ~sum[32]; end
      A_ADDV, A_SUBV:  begin res = sum[31:0]; t_out = ovf; end
      A_AND:   res = a & b;
      A_OR:    res = a | b;
      A_XOR:   res = a ^ b;
      A_NOT:   res = ~b;
      A_MOV:   res = b;
      A_EXTSB: res = {{24{b[7]}}, b[7:0]};
      A_EXTSW: res = {{16{b[15]}}, b[15:0]};
      A_EXTUB: res = {24'd0, b[7:0]};
      A_EXTUW: res = {16'd0, b[15:0]};
      A_SWAPB: res = {b[31:16], b[7:0], b[15:8]};
      A_SWAPW: res = {b[15:0], b[31:16]};
      A_XTRCT: res = {b[15:0], a[31:16]};
      A_DIV0S: begin q_out = a[31]; m_out = b[31]; t_out = a[31] ^ b[31]; end
      A_DIV0U: begin q_out = 1'b0; m_out = 1'b0; t_out = 1'b0; end
      A_DIV1: begin
        res   = sum[31:0];
        // tmp1 is the borrow (subtract) or carry (add); the new Q is tmp1 when (shifted-out MSB == M), else its inverse
        q_out = (a[31] == m_in) ? (div_sub ? ~sum[32] : sum[32]) : (div_sub ? sum[32] : ~sum[32]);
        m_out = m_in;
        t_out = (q_out == m_in);
      end
      A_DT:    begin res = sum[31:0]; t_out = (sum[31:0] == 32'd0); end
      A_MOVT:  res = {31'd0, t_in};
      A_SHLL:  begin res = {a[30:0], 1'b0}; t_out = a[31]; end
      A_SHLR:  begin res = {1'b0, a[31:1]}; t_out = a[0]; end
      A_SHAR:  begin res = {a[31], a[31:1]}; t_out = a[0]; end
      A_ROTL:  begin res = {a[30:0], a[31]}; t_out = a[31]; end
      A_ROTR:  begin res = {a[0], a[31:1]}; t_out = a[0]; end
      A_ROTCL: begin res = {a[30:0], t_in}; t_out = a[31]; end
      A_ROTCR: begin res = {t_in, a[31:1]}; t_out = a[0]; end
      A_SHLL2: res = {a[29:0], 2'b0};
      A_SHLR2: res = {2'b0, a[31:2]};
      A_SHLL8: res = {a[23:0], 8'b0};
      A_SHLR8: res = {8'b0, a[31:8]};
      A_SHLL16:res = {a[15:0], 16'b0};
      A_SHLR16:res = {16'b0, a[31:16]};
      A_SHAD, A_SHLD: res = sh_res;
      A_SHPRE: res = b[31] ? a : rev(a);
      default: res = 32'd0;
    endcase
  end
endmodule

// MT group: moves and compares that produce only T (or pass a register).
module sh4_mt
  import sh4_pkg::*;
(
  input  logic [5:0]  op,
  input  logic [31:0] a,
  input  logic [31:0] b,
  output logic [31:0] res,
  output logic        t_out
);
  logic eq, lt_u, lt_s;
  logic [3:0] byt;
  always_comb begin
    eq   = (a == b);
    lt_u = (a < b);
    lt_s = ($signed(a) < $signed(b));
    byt  = {(a[31:24] == b[31:24]), (a[23:16] == b[23:16]), (a[15:8] == b[15:8]), (a[7:0] == b[7:0])};
    res  = b;
    t_out = 1'b0;
    case (op)
      M_EQ:   t_out = eq;
      M_HS:   t_out = ~lt_u;
      M_GE:   t_out = ~lt_s;
      M_HI:   t_out = ~lt_u & ~eq;
      M_GT:   t_out = ~lt_s & ~eq;
      M_PZ:   t_out = ~a[31];
      M_PL:   t_out = ~a[31] & (a != 32'd0);
      M_STR:  t_out = |byt;
      M_TST:  t_out = ((a & b) == 32'd0);
      M_SETT: t_out = 1'b1;
      M_CLRT: t_out = 1'b0;
      default: t_out = 1'b0;
    endcase
  end
endmodule
