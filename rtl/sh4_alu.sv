// Integer ALU for the SH-4 EX group (add/sub/logic/shift/extend/DIV1 ...).
module sh4_alu
  import sh4_pkg::*;
(
  input  logic [5:0]  op,
  input  logic [31:0] a,        // Rn operand
  input  logic [31:0] b,        // Rm operand or immediate
  input  logic        c_inv,       // adder controls (see adder_ctl in sh4_pkg)
  input  logic        c_zero,
  input  logic        c_ones,
  input  logic        c_div,
  input  logic        sh_neg,      // SHAD / SHLD shift amount, prepared at issue: Rm < 0 ...
  input  logic        sh_sgn,      // ... and SHAD (the sign fills the shift to the right: sh_neg && op == A_SHAD, also at issue)
  input  logic [4:0]  sh_amt,      // ... and the amount for the right shifter
  input  logic [1:0]  c_cin,
  input  logic        rs_shd,      // the result select of the shift / of the other ops (registered at issue): res_shd / res_oth are zero without it
  input  logic        rs_oth,
  input  logic        t_in,
  input  logic        m_in,
  input  logic        q_in,
  output logic [31:0] res,
  output logic [31:0] res_sum,     // the result groups, for a select outside (res = the one of op)
  output logic [31:0] res_shd,
  output logic [31:0] res_oth,
  output logic        t_out,
  output logic        t_sum,       // T of the adder group / of the other ops, for a select outside
  output logic        t_oth,
  output logic        t_c, t_v, t_dt, t_d1,   // carry out, overflow, DT zero, DIV1's T: for a one-hot select outside
  output logic        m_out,
  output logic        q_out
);
  // ---- one adder/subtractor serves ADD ADDC ADDV SUB SUBC SUBV NEG NEGC DT DIV1
  //      (the operand preparation is decided at issue: c_inv / c_zero / c_ones / c_cin / c_div arrive registered)
  logic [31:0] ax, bx;
  logic        cin, div_sub;
  logic [32:0] sum;
  logic        ovf;
  always_comb begin
    div_sub = (q_in == m_in);                       // DIV1 subtracts when the old Q equals M
    ax = c_div ? {a[30:0], t_in} : c_zero ? 32'd0 : a;
    bx = c_ones ? 32'hFFFF_FFFF : (c_inv | (c_div & div_sub)) ? ~b : b;
    case (c_cin)
      2'd0: cin = 1'b0;
      2'd1: cin = 1'b1;
      2'd2: cin = t_in;
      default: cin = ~t_in;
    endcase
    if (c_div) cin = div_sub;
    sum = {1'b0, ax} + {1'b0, bx} + {32'd0, cin};
    ovf = (ax[31] == bx[31]) && (sum[31] != ax[31]);
  end

  // ---- one right shifter serves SHAD / SHLD in both directions (left shift = reverse, shift, reverse)
  logic        neg, fill;
  logic [4:0]  amtx;
  logic [31:0] rin, rout, sh_res;
  logic signed [32:0] sx, sx1;
  function automatic logic [31:0] rev(input logic [31:0] x);
    for (int i = 0; i < 32; i++) rev[i] = x[31 - i];
  endfunction
  always_comb begin
    neg      = sh_neg;
    amtx     = sh_amt;                             // a right shift by 32 - n is a shift by 31 - n and one more bit
    fill     = sh_sgn && a[31];
    rin      = a;                                  // already reversed by A_SHPRE when the shift is to the left
    sx1      = $signed({fill, rin}) >>> amtx;
    sx       = neg ? (sx1 >>> 1) : sx1;
    rout     = sx[31:0];
    sh_res   = neg ? rout : rev(rout);
  end

  // result groups are formed in parallel and selected last (the selects come from the registered opcode, early)
  logic        sel_sum, sel_shd;
  logic [31:0] fres;  logic ft, fm, fq;
  logic        st_, sm_, sq_;
  always_comb begin
    sel_sum = (op == A_ADD) | (op == A_ADDC) | (op == A_ADDV) | (op == A_SUB) | (op == A_SUBC) | (op == A_SUBV) |
              (op == A_NEG) | (op == A_NEGC) | (op == A_DT) | (op == A_DIV1);
    sel_shd = (op == A_SHAD) | (op == A_SHLD);
    // flags of the adder group
    st_ = t_in; sm_ = m_in; sq_ = q_in;
    case (op)
      A_ADDC:  st_ = sum[32];
      A_SUBC, A_NEGC:  st_ = ~sum[32];
      A_ADDV, A_SUBV:  st_ = ovf;
      A_DT:    st_ = (a == 32'd1);                 // (Rn - 1 == 0, without waiting for the adder)
      A_DIV1: begin
        // tmp1 is the borrow (subtract) or carry (add); the new Q is tmp1 when (shifted-out MSB == M), else its inverse
        sq_ = (a[31] == m_in) ? (div_sub ? ~sum[32] : sum[32]) : (div_sub ? sum[32] : ~sum[32]);
        st_ = (sq_ == m_in);
      end
      default: ;
    endcase
    // everything else: the flags (T, M, Q) ...
    ft = t_in; fm = m_in; fq = q_in;
    case (op)
      A_DIV0S: begin fq = a[31]; fm = b[31]; ft = a[31] ^ b[31]; end
      A_DIV0U: begin fq = 1'b0; fm = 1'b0; ft = 1'b0; end
      A_SHLL:  ft = a[31];
      A_SHLR:  ft = a[0];
      A_SHAR:  ft = a[0];
      A_ROTL:  ft = a[31];
      A_ROTR:  ft = a[0];
      A_ROTCL: ft = a[31];
      A_ROTCR: ft = a[0];
      default: ;
    endcase
    // ... and the result: one AND-OR of the operand terms with one-hot selects (decoded from the registered opcode and the result select: early), not a
    // tree of selects on the opcode behind the operands
    fres = 32'd0;
    fres = fres | ({32{rs_oth & (op == A_AND)}}   & (a & b));
    fres = fres | ({32{rs_oth & (op == A_OR)}}    & (a | b));
    fres = fres | ({32{rs_oth & (op == A_XOR)}}   & (a ^ b));
    fres = fres | ({32{rs_oth & (op == A_NOT)}}   & ~b);
    fres = fres | ({32{rs_oth & (op == A_MOV)}}   & b);
    fres = fres | ({32{rs_oth & (op == A_EXTSB)}} & {{24{b[7]}}, b[7:0]});
    fres = fres | ({32{rs_oth & (op == A_EXTSW)}} & {{16{b[15]}}, b[15:0]});
    fres = fres | ({32{rs_oth & (op == A_EXTUB)}} & {24'd0, b[7:0]});
    fres = fres | ({32{rs_oth & (op == A_EXTUW)}} & {16'd0, b[15:0]});
    fres = fres | ({32{rs_oth & (op == A_SWAPB)}} & {b[31:16], b[7:0], b[15:8]});
    fres = fres | ({32{rs_oth & (op == A_SWAPW)}} & {b[15:0], b[31:16]});
    fres = fres | ({32{rs_oth & (op == A_XTRCT)}} & {b[15:0], a[31:16]});
    fres = fres | ({32{rs_oth & (op == A_MOVT)}}  & {31'd0, t_in});
    fres = fres | ({32{rs_oth & (op == A_SHLL)}}  & {a[30:0], 1'b0});
    fres = fres | ({32{rs_oth & (op == A_SHLR)}}  & {1'b0, a[31:1]});
    fres = fres | ({32{rs_oth & (op == A_SHAR)}}  & {a[31], a[31:1]});
    fres = fres | ({32{rs_oth & (op == A_ROTL)}}  & {a[30:0], a[31]});
    fres = fres | ({32{rs_oth & (op == A_ROTR)}}  & {a[0], a[31:1]});
    fres = fres | ({32{rs_oth & (op == A_ROTCL)}} & {a[30:0], t_in});
    fres = fres | ({32{rs_oth & (op == A_ROTCR)}} & {t_in, a[31:1]});
    fres = fres | ({32{rs_oth & (op == A_SHLL2)}} & {a[29:0], 2'b0});
    fres = fres | ({32{rs_oth & (op == A_SHLR2)}} & {2'b0, a[31:2]});
    fres = fres | ({32{rs_oth & (op == A_SHLL8)}} & {a[23:0], 8'b0});
    fres = fres | ({32{rs_oth & (op == A_SHLR8)}} & {8'b0, a[31:8]});
    fres = fres | ({32{rs_oth & (op == A_SHLL16)}} & {a[15:0], 16'b0});
    fres = fres | ({32{rs_oth & (op == A_SHLR16)}} & {16'b0, a[31:16]});
    fres = fres | ({32{rs_oth & (op == A_SHPRE)}} & (b[31] ? a : rev(a)));
    res   = sel_sum ? sum[31:0] : sel_shd ? sh_res : fres;     // (the group's result as the opcode picks it: fres is zero unless rs_oth)
    res_sum = sum[31:0]; res_shd = {32{rs_shd}} & sh_res; res_oth = fres; t_sum = st_; t_oth = ft;
    t_c = sum[32]; t_v = ovf; t_dt = (a == 32'd1);
    t_d1 = (((a[31] == m_in) ? (div_sub ? ~sum[32] : sum[32]) : (div_sub ? sum[32] : ~sum[32])) == m_in);
    t_out = sel_sum ? st_ : ft;
    m_out = sel_sum ? sm_ : fm;
    q_out = sel_sum ? sq_ : fq;
  end
endmodule

// MT group: moves and compares that produce only T (or pass a register).
module sh4_mt
  import sh4_pkg::*;
(
  input  logic [31:0] a,
  input  logic [31:0] b,
  input  logic        sgn,            // the ordering compares are signed (CMP/GE, CMP/GT)
  input  logic        strict,         // and strict (CMP/HI, CMP/GT): a > b, else a >= b
  output logic        c_eq, c_ge, c_pz, c_pl, c_str, c_tst    // the conditions, for a one-hot select outside
);
  // the four orderings from one carry chain: a + ~b + (strict ? 0 : 1) carries out iff a > b (or a >= b); the signed ones with the sign bits flipped
  logic [31:0] ax, bx;
  logic [32:0] cs;
  logic [3:0]  byt;
  always_comb begin
    ax = {a[31] ^ sgn, a[30:0]};
    bx = {b[31] ^ sgn, b[30:0]};
    cs = {1'b0, ax} + {1'b0, ~bx} + {32'd0, ~strict};
    c_ge = cs[32];
    byt  = {(a[31:24] == b[31:24]), (a[23:16] == b[23:16]), (a[15:8] == b[15:8]), (a[7:0] == b[7:0])};
    c_eq = (a == b); c_pz = ~a[31]; c_pl = ~a[31] & (a != 32'd0); c_str = |byt; c_tst = ((a & b) == 32'd0);
  end
endmodule
