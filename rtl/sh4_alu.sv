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
  logic [32:0] sum, dif;
  logic [31:0] sh_l;
  logic [4:0]  amt;
  logic        neg;
  logic [31:0] d1a;
  logic        q_new, add_sel;
  logic [32:0] d1r;

  // adder with carry-in used for ADD/ADDC/SUB/SUBC/NEG...
  always_comb begin
    sum = {1'b0, a} + {1'b0, b};
    dif = {1'b0, a} - {1'b0, b};
  end

  // DIV1 one step
  always_comb begin
    q_new = a[31];
    d1a   = {a[30:0], t_in};
    add_sel = (q_in != m_in);                 // sub when old Q == M
    d1r   = add_sel ? ({1'b0, d1a} + {1'b0, b}) : ({1'b0, d1a} - {1'b0, b});
  end

  // dynamic shifts
  always_comb begin
    neg = b[31];
    amt = neg ? (~b[4:0] + 5'd1) : b[4:0];
    sh_l = a << b[4:0];
  end

  always_comb begin
    res = 32'd0; t_out = t_in; m_out = m_in; q_out = q_in;
    case (op)
      A_ADD:   res = sum[31:0];
      A_ADDC:  begin {t_out, res} = {1'b0, a} + {1'b0, b} + {32'd0, t_in}; end
      A_ADDV:  begin res = sum[31:0]; t_out = (a[31] == b[31]) && (res[31] != a[31]); end
      A_SUB:   res = dif[31:0];
      A_SUBC:  begin {t_out, res} = {1'b0, a} - {1'b0, b} - {32'd0, t_in}; end
      A_SUBV:  begin res = dif[31:0]; t_out = (a[31] != b[31]) && (res[31] != a[31]); end
      A_NEG:   res = 32'd0 - b;
      A_NEGC:  begin {t_out, res} = {1'b0, 32'd0} - {1'b0, b} - {32'd0, t_in}; end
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
        res   = d1r[31:0];
        q_out = (q_new == m_in) ? d1r[32] : ~d1r[32];
        m_out = m_in;
        t_out = (q_out == m_in);
      end
      A_DT:    begin res = a - 32'd1; t_out = (res == 32'd0); end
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
      A_SHAD: begin
        if (!neg) res = sh_l;
        else if (amt == 5'd0) res = {32{a[31]}};
        else res = $signed(a) >>> amt;
      end
      A_SHLD: begin
        if (!neg) res = sh_l;
        else if (amt == 5'd0) res = 32'd0;
        else res = a >> amt;
      end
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
