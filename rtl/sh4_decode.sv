// SH-4 instruction decoder: 16-bit opcode -> micro-op, plus micro-op sequences
// for the few multi-access instructions (MAC, TAS, xxx.B, LDC.L/STC.L ...).
// Purely combinational.
module sh4_decode
  import sh4_pkg::*;
(
  input  logic [15:0] ir,
  input  logic [31:0] pc,          // address of this instruction
  input  logic        big_endian,
  output uop_t        up,          // the instruction itself
  // sequence expansion: ir is the parent instruction, us the uop for step seq_step
  input  logic [2:0]  seq_step,
  output uop_t        us,
  output logic        seq_last,
  output logic [31:0] rel          // the PC-relative address of the branch / MOV.W,L @(disp,PC) / MOVA at ir (also what d.imm holds for them)
);

  function automatic logic [5:0] R(input logic [3:0] x);  R = {2'b00, x};  endfunction
  localparam logic [5:0] T1 = {2'b01, 4'd0};
  localparam logic [5:0] T2 = {2'b01, 4'd1};
  function automatic logic [5:0] RB(input logic [2:0] x); RB = {2'b10, 1'b0, x}; endfunction // other bank

  function automatic logic [31:0] sx8(input logic [7:0] x);  sx8  = {{24{x[7]}}, x};  endfunction
  function automatic logic [31:0] zx8(input logic [7:0] x);  zx8  = {24'd0, x};       endfunction
  function automatic logic [31:0] sx12(input logic [11:0] x);sx12 = {{20{x[11]}}, x}; endfunction

  // PC-relative addresses of every form, from one adder: branches (BT BF BT/S BF/S: 8-bit displacement, BRA BSR: 12 bit) and MOV.W @(disp,PC) are
  // relative to pc + 4; MOV.L @(disp,PC) and MOVA to (pc & ~3) + 4
  logic [31:0] rel_b, rel_a;
  always_comb begin
    case (ir[15:12])
      4'hA, 4'hB: rel_b = {{19{ir[11]}}, ir[11:0], 1'b0};
      4'h9:       rel_b = {23'd0, ir[7:0], 1'b0};
      4'hC, 4'hD: rel_b = {22'd0, ir[7:0], 2'b00};
      default:    rel_b = {{23{ir[7]}}, ir[7:0], 1'b0};
    endcase
    rel_a = (ir[15:13] == 3'b110) ? {pc[31:2], 2'b00} : pc;
    rel   = rel_a + 32'd4 + rel_b;
  end

  uop_t d;
  logic [3:0] n, m;
  logic [7:0] i8;
  assign n  = ir[11:8];
  assign m  = ir[7:4];
  assign i8 = ir[7:0];

  // ------------------------------------------------------------ primary decode
  always_comb begin
    d = '0;
    d.ill = 1'b1;
    d.grp = G_CO;
    case (ir[15:12])
    // ======================================================== 0xxx
    4'h0: begin
      case (ir[3:0])
      4'h2: begin  // STC cr,Rn  /  STC Rm_BANK,Rn
        d.ill = 1'b0; d.priv = 1'b1; d.grp = G_CO; d.wr0 = 1'b1; d.wd0 = R(n);
        if (ir[7]) begin
          d.is_alu = 1'b1; d.aop = A_MOV; d.use_b = 1'b1; d.rb = RB(ir[6:4]);
        end else begin
          d.crr = 1'b1;
          case (ir[6:4])
            3'd0: d.cr = CR_SR;
            3'd1: begin d.cr = CR_GBR; d.priv = 1'b0; end
            3'd2: d.cr = CR_VBR;
            3'd3: d.cr = CR_SSR;
            3'd4: d.cr = CR_SPC;
            default: begin d.ill = 1'b1; d.crr = 1'b0; d.wr0 = 1'b0; end
          endcase
        end
      end
      4'h3: begin
        case (ir[7:4])
        4'h0: begin d.ill = 1'b0; d.grp = G_CO; d.br = 1'b1; d.dly = 1'b1; d.bk = B_BSRF; d.wpr = 1'b1; d.use_a = 1'b1; d.ra = R(n); d.noslot = 1'b1; end
        4'h2: begin d.ill = 1'b0; d.grp = G_CO; d.br = 1'b1; d.dly = 1'b1; d.bk = B_BRAF; d.use_a = 1'b1; d.ra = R(n); d.noslot = 1'b1; end
        4'h8: begin d.ill = 1'b0; d.grp = G_LS; d.mop = MO_PREF;  d.use_a = 1'b1; d.ra = R(n); d.am = AM_REG; end
        4'h9: begin d.ill = 1'b0; d.grp = G_LS; d.mop = MO_OCBI;  d.use_a = 1'b1; d.ra = R(n); d.am = AM_REG; end
        4'hA: begin d.ill = 1'b0; d.grp = G_LS; d.mop = MO_OCBP;  d.use_a = 1'b1; d.ra = R(n); d.am = AM_REG; end
        4'hB: begin d.ill = 1'b0; d.grp = G_LS; d.mop = MO_OCBWB; d.use_a = 1'b1; d.ra = R(n); d.am = AM_REG; end
        4'hC: begin d.ill = 1'b0; d.grp = G_LS; d.mop = MO_MOVCA; d.is_st = 1'b1; d.sz = 2'd2; d.use_a = 1'b1; d.ra = R(n);
                    d.am = AM_REG; d.use_r0 = 1'b1; d.sd_r0 = 1'b1; end
        default: ;
        endcase
      end
      4'h4,4'h5,4'h6: begin  // MOV.x Rm,@(R0,Rn)
        d.ill = 1'b0; d.grp = G_LS; d.is_st = 1'b1; d.sz = ir[1:0];
        d.am = AM_R0; d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); d.use_r0 = 1'b1;
      end
      4'h7: begin d.ill = 1'b0; d.grp = G_CO; d.mulk = MU_MULL; d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); end
      4'h8: begin
        if (n == 4'd0) case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_CLRT; d.wr_t = 1'b1; end
          4'h1: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_SETT; d.wr_t = 1'b1; end
          4'h2: begin d.ill = 1'b0; d.grp = G_CO; d.mulk = MU_CLR; d.mac_rd = 1'b1; end
          4'h3: begin d.ill = 1'b0; d.grp = G_CO; d.priv = 1'b1; d.ldtlb = 1'b1; end
          4'h4: begin d.ill = 1'b0; d.grp = G_CO; d.clrs = 1'b1; end
          4'h5: begin d.ill = 1'b0; d.grp = G_CO; d.sets = 1'b1; end
          default: ;
        endcase
      end
      4'h9: begin
        if (ir[7:4] == 4'h0 && n == 4'd0) begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_NOP; end
        else if (ir[7:4] == 4'h1 && n == 4'd0) begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_DIV0U; d.wr_t = 1'b1; d.wr_mq = 1'b1; end
        else if (ir[7:4] == 4'h2) begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_MOVT; d.rd_t = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n); end
      end
      4'hA: begin  // STS / STC SGR,DBR
        d.grp = G_CO; d.wr0 = 1'b1; d.wd0 = R(n); d.crr = 1'b1;
        case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.cr = CR_MACH; d.mac_rd = 1'b1; end
          4'h1: begin d.ill = 1'b0; d.cr = CR_MACL; d.mac_rd = 1'b1; end
          4'h2: begin d.ill = 1'b0; d.cr = CR_PR; end
          4'h3: begin d.ill = 1'b0; d.cr = CR_SGR; d.priv = 1'b1; end
          4'h5: begin d.ill = 1'b0; d.cr = CR_FPUL; d.grp = G_LS; d.fpu = 1'b1; d.fp = 1'b1; end
          4'h6: begin d.ill = 1'b0; d.cr = CR_FPSCR; d.fpu = 1'b1; d.fp = 1'b1; end
          4'hF: begin d.ill = 1'b0; d.cr = CR_DBR; d.priv = 1'b1; end
          default: ;
        endcase
      end
      4'hB: begin
        if (n == 4'd0) case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.grp = G_CO; d.br = 1'b1; d.dly = 1'b1; d.bk = B_RTS; d.noslot = 1'b1; d.crr = 1'b1; d.cr = CR_PR; end
          4'h1: begin d.ill = 1'b0; d.grp = G_CO; d.priv = 1'b1; d.sleep = 1'b1; end
          4'h2: begin d.ill = 1'b0; d.grp = G_CO; d.priv = 1'b1; d.br = 1'b1; d.dly = 1'b1; d.bk = B_RTE; d.noslot = 1'b1; d.crr = 1'b1; d.cr = CR_SPC; end
          default: ;
        endcase
      end
      4'hC,4'hD,4'hE: begin  // MOV.x @(R0,Rm),Rn
        d.ill = 1'b0; d.grp = G_LS; d.is_ld = 1'b1; d.sx = 1'b1; d.sz = ir[1:0];
        d.am = AM_R0; d.use_a = 1'b1; d.ra = R(m); d.use_r0 = 1'b1; d.wr1 = 1'b1; d.wd1 = R(n);
      end
      4'hF: begin  // MAC.L @Rm+,@Rn+
        d.ill = 1'b0; d.grp = G_CO; d.seq = 1'b1; d.seqk = SQ_MACL; d.mac_rd = 1'b1;
      end
      default: ;
      endcase
    end
    // ======================================================== 1xxx  MOV.L Rm,@(disp,Rn)
    4'h1: begin
      d.ill = 1'b0; d.grp = G_LS; d.is_st = 1'b1; d.sz = 2'd2; d.am = AM_DISP;
      d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); d.imm = {26'd0, ir[3:0], 2'b00};
    end
    // ======================================================== 2xxx
    4'h2: begin
      case (ir[3:0])
      4'h0,4'h1,4'h2: begin d.ill = 1'b0; d.grp = G_LS; d.is_st = 1'b1; d.sz = ir[1:0]; d.am = AM_REG;
                              d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); end
      4'h4,4'h5,4'h6: begin d.ill = 1'b0; d.grp = G_LS; d.is_st = 1'b1; d.sz = ir[1:0]; d.am = AM_PRE;
                              d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'h7: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_DIV0S; d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); d.wr_t = 1'b1; d.wr_mq = 1'b1; end
      4'h8: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_TST; d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); d.wr_t = 1'b1; end
      4'h9: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_AND; d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hA: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_XOR; d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hB: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_OR;  d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hC: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_STR; d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); d.wr_t = 1'b1; end
      4'hD: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_XTRCT; d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hE: begin d.ill = 1'b0; d.grp = G_CO; d.mulk = MU_MULUW; d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); end
      4'hF: begin d.ill = 1'b0; d.grp = G_CO; d.mulk = MU_MULSW; d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m); end
      default: ;
      endcase
    end
    // ======================================================== 3xxx
    4'h3: begin
      d.use_a = 1'b1; d.ra = R(n); d.use_b = 1'b1; d.rb = R(m);
      case (ir[3:0])
      4'h0: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_EQ; d.wr_t = 1'b1; end
      4'h2: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_HS; d.wr_t = 1'b1; end
      4'h3: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_GE; d.wr_t = 1'b1; end
      4'h4: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_DIV1; d.rd_t = 1'b1; d.wr_t = 1'b1; d.wr_mq = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n); end
      4'h5: begin d.ill = 1'b0; d.grp = G_CO; d.mulk = MU_DMULU; end
      4'h6: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_HI; d.wr_t = 1'b1; end
      4'h7: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_GT; d.wr_t = 1'b1; end
      4'h8: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_SUB;  d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hA: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_SUBC; d.rd_t = 1'b1; d.wr_t = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hB: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_SUBV; d.wr_t = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hC: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_ADD;  d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hD: begin d.ill = 1'b0; d.grp = G_CO; d.mulk = MU_DMULS; end
      4'hE: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_ADDC; d.rd_t = 1'b1; d.wr_t = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hF: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_ADDV; d.wr_t = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n); end
      default: begin d.use_a = 1'b0; d.use_b = 1'b0; end
      endcase
    end
    // ======================================================== 4xxx
    4'h4: begin
      case (ir[3:0])
      4'h0: begin  // SHLL SHLR(1) ... DT : by ir[7:4]
        d.use_a = 1'b1; d.ra = R(n); d.grp = G_EX; d.is_alu = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n); d.wr_t = 1'b1;
        case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.aop = A_SHLL; end
          4'h1: begin d.ill = 1'b0; d.aop = A_DT; end
          4'h2: begin d.ill = 1'b0; d.aop = A_SHLL; end   // SHAL
          default: ;
        endcase
      end
      4'h1: begin
        d.use_a = 1'b1; d.ra = R(n); d.grp = G_EX; d.is_alu = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n); d.wr_t = 1'b1;
        case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.aop = A_SHLR; end
          4'h1: begin d.ill = 1'b0; d.grp = G_MT; d.is_alu = 1'b0; d.is_mt = 1'b1; d.aop = M_PZ; d.wr0 = 1'b0; end // CMP/PZ
          4'h2: begin d.ill = 1'b0; d.aop = A_SHAR; end
          default: ;
        endcase
      end
      4'h2: begin  // STS.L / STC.L
        d.seq = 1'b1; d.grp = G_CO;
        case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_MACH; d.mac_rd = 1'b1; end
          4'h1: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_MACL; d.mac_rd = 1'b1; end
          4'h2: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_PR; end
          4'h3: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_SGR; d.priv = 1'b1; end
          4'h5: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_FPUL; d.fpu = 1'b1; d.fp = 1'b1; end
          4'h6: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_FPSCR; d.fpu = 1'b1; d.fp = 1'b1; end
          4'hF: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_DBR; d.priv = 1'b1; end
          default: ;
        endcase
      end
      4'h3: begin  // STC.L
        d.seq = 1'b1; d.grp = G_CO; d.priv = 1'b1;
        if (ir[7]) begin d.ill = 1'b0; d.seqk = SQ_STCB; end
        else case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_SR; end
          4'h1: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_GBR; d.priv = 1'b0; end
          4'h2: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_VBR; end
          4'h3: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_SSR; end
          4'h4: begin d.ill = 1'b0; d.seqk = SQ_STCL; d.cr = CR_SPC; end
          default: ;
        endcase
      end
      4'h4,4'h5: begin  // ROTL ROTR / ROTCL ROTCR
        d.use_a = 1'b1; d.ra = R(n); d.grp = G_EX; d.is_alu = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n); d.wr_t = 1'b1;
        case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.aop = ir[0] ? A_ROTR : A_ROTL; end
          4'h2: begin d.ill = 1'b0; d.aop = ir[0] ? A_ROTCR : A_ROTCL; d.rd_t = 1'b1; end
          4'h1: if (ir[0]) begin d.ill = 1'b0; d.grp = G_MT; d.is_alu = 1'b0; d.is_mt = 1'b1; d.aop = M_PL; d.wr0 = 1'b0; end  // CMP/PL
          default: ;
        endcase
      end
      4'h6: begin  // LDS.L / LDC.L (non-SR... ) @Rm+
        d.seq = 1'b1; d.grp = G_CO;
        case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_MACH; d.mac_rd = 1'b1; end
          4'h1: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_MACL; d.mac_rd = 1'b1; end
          4'h2: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_PR; end
          4'h5: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_FPUL; d.fpu = 1'b1; d.fp = 1'b1; end
          4'h6: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_FPSCR; d.fpu = 1'b1; d.fp = 1'b1; end
          4'hF: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_DBR; d.priv = 1'b1; end
          default: ;
        endcase
      end
      4'h7: begin  // LDC.L
        d.seq = 1'b1; d.grp = G_CO; d.priv = 1'b1;
        if (ir[7]) begin d.ill = 1'b0; d.seqk = SQ_LDCB; end
        else case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_SR; d.noslot = 1'b1; end
          4'h1: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_GBR; d.priv = 1'b0; end
          4'h2: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_VBR; end
          4'h3: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_SSR; end
          4'h4: begin d.ill = 1'b0; d.seqk = SQ_LDCL; d.cr = CR_SPC; end
          default: ;
        endcase
      end
      4'h8,4'h9: begin  // SHLL2/8/16, SHLR2/8/16
        d.use_a = 1'b1; d.ra = R(n); d.grp = G_EX; d.is_alu = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n);
        case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.aop = ir[0] ? A_SHLR2 : A_SHLL2; end
          4'h1: begin d.ill = 1'b0; d.aop = ir[0] ? A_SHLR8 : A_SHLL8; end
          4'h2: begin d.ill = 1'b0; d.aop = ir[0] ? A_SHLR16 : A_SHLL16; end
          default: ;
        endcase
      end
      4'hA: begin  // LDS Rm,x
        d.grp = G_CO; d.crw = 1'b1; d.use_a = 1'b1; d.ra = R(n);
        case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.cr = CR_MACH; d.mac_rd = 1'b1; end
          4'h1: begin d.ill = 1'b0; d.cr = CR_MACL; d.mac_rd = 1'b1; end
          4'h2: begin d.ill = 1'b0; d.cr = CR_PR; end
          4'h5: begin d.ill = 1'b0; d.cr = CR_FPUL; d.grp = G_LS; d.fpu = 1'b1; d.fp = 1'b1; end
          4'h6: begin d.ill = 1'b0; d.cr = CR_FPSCR; d.fpu = 1'b1; d.fp = 1'b1; end
          4'hF: begin d.ill = 1'b0; d.cr = CR_DBR; d.priv = 1'b1; end
          default: ;
        endcase
      end
      4'hB: begin  // JSR JMP TAS.B
        case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.grp = G_CO; d.br = 1'b1; d.dly = 1'b1; d.bk = B_JSR; d.wpr = 1'b1; d.use_a = 1'b1; d.ra = R(n); d.noslot = 1'b1; end
          4'h1: begin d.ill = 1'b0; d.grp = G_CO; d.seq = 1'b1; d.seqk = SQ_TAS; d.wr_t = 1'b1; end
          4'h2: begin d.ill = 1'b0; d.grp = G_CO; d.br = 1'b1; d.dly = 1'b1; d.bk = B_JMP; d.use_a = 1'b1; d.ra = R(n); d.noslot = 1'b1; end
          default: ;
        endcase
      end
      4'hC, 4'hD: begin d.ill = 1'b0; d.grp = G_CO; d.seq = 1'b1; d.seqk = SQ_SHD; end
      4'hE: begin  // LDC Rm,x
        d.grp = G_CO; d.priv = 1'b1; d.crw = 1'b1; d.use_a = 1'b1; d.ra = R(n);
        if (ir[7]) begin d.ill = 1'b0; d.crw = 1'b0; d.cr = 4'hF; d.is_alu = 1'b1; d.aop = A_MOV; d.use_a = 1'b0; d.use_b = 1'b1; d.rb = R(n); d.wr0 = 1'b1; d.wd0 = RB(ir[6:4]); end
        else case (ir[7:4])
          4'h0: begin d.ill = 1'b0; d.cr = CR_SR; d.noslot = 1'b1; end
          4'h1: begin d.ill = 1'b0; d.cr = CR_GBR; d.priv = 1'b0; end
          4'h2: begin d.ill = 1'b0; d.cr = CR_VBR; end
          4'h3: begin d.ill = 1'b0; d.cr = CR_SSR; end
          4'h4: begin d.ill = 1'b0; d.cr = CR_SPC; end
          default: ;
        endcase
      end
      4'hF: begin d.ill = 1'b0; d.grp = G_CO; d.seq = 1'b1; d.seqk = SQ_MACW; d.mac_rd = 1'b1; end
      default: ;
      endcase
    end
    // ======================================================== 5xxx  MOV.L @(disp,Rm),Rn
    4'h5: begin
      d.ill = 1'b0; d.grp = G_LS; d.is_ld = 1'b1; d.sz = 2'd2; d.am = AM_DISP; d.use_a = 1'b1; d.ra = R(m);
      d.imm = {26'd0, ir[3:0], 2'b00}; d.wr1 = 1'b1; d.wd1 = R(n);
    end
    // ======================================================== 6xxx
    4'h6: begin
      case (ir[3:0])
      4'h0,4'h1,4'h2: begin d.ill = 1'b0; d.grp = G_LS; d.is_ld = 1'b1; d.sx = 1'b1; d.sz = ir[1:0]; d.am = AM_REG;
                              d.use_a = 1'b1; d.ra = R(m); d.wr1 = 1'b1; d.wd1 = R(n); end
      4'h3: begin d.ill = 1'b0; d.grp = G_MT; d.is_alu = 1'b1; d.aop = A_MOV; d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'h4,4'h5,4'h6: begin d.ill = 1'b0; d.grp = G_LS; d.is_ld = 1'b1; d.sx = 1'b1; d.sz = ir[1:0]; d.am = AM_POST;
                              d.aop = A_ADD; d.b_imm = 1'b1; d.imm = (ir[1:0] == 2'd0) ? 32'd1 : (ir[1:0] == 2'd1) ? 32'd2 : 32'd4;   // pointer + size on the ALU
                              d.use_a = 1'b1; d.ra = R(m); d.wr0 = 1'b1; d.wd0 = R(m); d.wr1 = 1'b1; d.wd1 = R(n); end
      4'h7: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_NOT;   d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'h8: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_SWAPB; d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'h9: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_SWAPW; d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hA: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_NEGC;  d.use_b = 1'b1; d.rb = R(m); d.rd_t = 1'b1; d.wr_t = 1'b1; d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hB: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_NEG;   d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hC: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_EXTUB; d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hD: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_EXTUW; d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hE: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_EXTSB; d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      4'hF: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_EXTSW; d.use_b = 1'b1; d.rb = R(m); d.wr0 = 1'b1; d.wd0 = R(n); end
      default: ;
      endcase
    end
    // ======================================================== 7xxx  ADD #imm,Rn
    4'h7: begin
      d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_ADD; d.use_a = 1'b1; d.ra = R(n); d.b_imm = 1'b1; d.imm = sx8(i8);
      d.wr0 = 1'b1; d.wd0 = R(n);
    end
    // ======================================================== 8xxx
    4'h8: begin
      case (ir[11:8])
      4'h0,4'h1: begin d.ill = 1'b0; d.grp = G_LS; d.is_st = 1'b1; d.sz = ir[8] ? 2'd1 : 2'd0; d.am = AM_DISP; d.use_a = 1'b1; d.ra = R(m);
                      d.use_r0 = 1'b1; d.sd_r0 = 1'b1; d.imm = ir[8] ? {27'd0, ir[3:0], 1'b0} : {28'd0, ir[3:0]}; end
      4'h4,4'h5: begin d.ill = 1'b0; d.grp = G_LS; d.is_ld = 1'b1; d.sx = 1'b1; d.sz = ir[8] ? 2'd1 : 2'd0; d.am = AM_DISP; d.use_a = 1'b1; d.ra = R(m);
                      d.imm = ir[8] ? {27'd0, ir[3:0], 1'b0} : {28'd0, ir[3:0]}; d.wr1 = 1'b1; d.wd1 = R(4'd0); end
      4'h8: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_EQ; d.use_a = 1'b1; d.ra = R(4'd0); d.b_imm = 1'b1; d.imm = sx8(i8); d.wr_t = 1'b1; end
      4'h9: begin d.ill = 1'b0; d.grp = G_BR; d.br = 1'b1; d.bk = B_BT; d.rd_t = 1'b1; d.noslot = 1'b1; d.imm = rel; end
      4'hB: begin d.ill = 1'b0; d.grp = G_BR; d.br = 1'b1; d.bk = B_BF; d.rd_t = 1'b1; d.noslot = 1'b1; d.imm = rel; end
      4'hD: begin d.ill = 1'b0; d.grp = G_BR; d.br = 1'b1; d.dly = 1'b1; d.bk = B_BT; d.rd_t = 1'b1; d.noslot = 1'b1; d.imm = rel; end
      4'hF: begin d.ill = 1'b0; d.grp = G_BR; d.br = 1'b1; d.dly = 1'b1; d.bk = B_BF; d.rd_t = 1'b1; d.noslot = 1'b1; d.imm = rel; end
      default: ;
      endcase
    end
    // ======================================================== 9xxx  MOV.W @(disp,PC),Rn
    4'h9: begin
      d.ill = 1'b0; d.grp = G_LS; d.is_ld = 1'b1; d.sx = 1'b1; d.sz = 2'd1; d.am = AM_ABS; d.noslot = 1'b1;
      d.imm = rel; d.wr1 = 1'b1; d.wd1 = R(n);
    end
    // ======================================================== Axxx BRA, Bxxx BSR
    4'hA: begin d.ill = 1'b0; d.grp = G_BR; d.br = 1'b1; d.dly = 1'b1; d.bk = B_BRA; d.noslot = 1'b1; d.imm = rel; end
    4'hB: begin d.ill = 1'b0; d.grp = G_BR; d.br = 1'b1; d.dly = 1'b1; d.bk = B_BSR; d.noslot = 1'b1; d.wpr = 1'b1; d.imm = rel; end
    // ======================================================== Cxxx
    4'hC: begin
      case (ir[11:8])
      4'h0,4'h1,4'h2: begin d.ill = 1'b0; d.grp = G_LS; d.is_st = 1'b1; d.sz = ir[9:8]; d.am = AM_GBRD; d.use_r0 = 1'b1; d.sd_r0 = 1'b1;
                              d.imm = (ir[9:8]==2'd0) ? {24'd0, i8} : (ir[9:8]==2'd1) ? {23'd0, i8, 1'b0} : {22'd0, i8, 2'b00}; end
      4'h3: begin d.ill = 1'b0; d.grp = G_CO; d.br = 1'b1; d.bk = B_TRAPA; d.trapa = 1'b1; d.b_imm = 1'b1; d.imm = zx8(i8); d.noslot = 1'b1; end   // (the trap number travels as the immediate: the store-data path carries it to MEM, m.wdat[7:0])
      4'h4,4'h5,4'h6: begin d.ill = 1'b0; d.grp = G_LS; d.is_ld = 1'b1; d.sx = 1'b1; d.sz = ir[9:8]; d.am = AM_GBRD; d.wr1 = 1'b1; d.wd1 = R(4'd0);
                              d.imm = (ir[9:8]==2'd0) ? {24'd0, i8} : (ir[9:8]==2'd1) ? {23'd0, i8, 1'b0} : {22'd0, i8, 2'b00}; end
      4'h7: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_MOV; d.b_imm = 1'b1; d.imm = rel;
                  d.wr0 = 1'b1; d.wd0 = R(4'd0); d.noslot = 1'b1; end
      4'h8: begin d.ill = 1'b0; d.grp = G_MT; d.is_mt = 1'b1; d.aop = M_TST; d.use_a = 1'b1; d.ra = R(4'd0); d.b_imm = 1'b1; d.imm = zx8(i8); d.wr_t = 1'b1; end
      4'h9: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_AND; d.use_a = 1'b1; d.ra = R(4'd0); d.b_imm = 1'b1; d.imm = zx8(i8); d.wr0 = 1'b1; d.wd0 = R(4'd0); end
      4'hA: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_XOR; d.use_a = 1'b1; d.ra = R(4'd0); d.b_imm = 1'b1; d.imm = zx8(i8); d.wr0 = 1'b1; d.wd0 = R(4'd0); end
      4'hB: begin d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_OR;  d.use_a = 1'b1; d.ra = R(4'd0); d.b_imm = 1'b1; d.imm = zx8(i8); d.wr0 = 1'b1; d.wd0 = R(4'd0); end
      4'hC: begin d.ill = 1'b0; d.grp = G_CO; d.seq = 1'b1; d.seqk = SQ_TSTB; d.wr_t = 1'b1; end
      4'hD: begin d.ill = 1'b0; d.grp = G_CO; d.seq = 1'b1; d.seqk = SQ_ANDB; end
      4'hE: begin d.ill = 1'b0; d.grp = G_CO; d.seq = 1'b1; d.seqk = SQ_XORB; end
      4'hF: begin d.ill = 1'b0; d.grp = G_CO; d.seq = 1'b1; d.seqk = SQ_ORB; end
      default: ;
      endcase
    end
    // ======================================================== Dxxx  MOV.L @(disp,PC),Rn
    4'hD: begin
      d.ill = 1'b0; d.grp = G_LS; d.is_ld = 1'b1; d.sz = 2'd2; d.am = AM_ABS; d.noslot = 1'b1;
      d.imm = rel; d.wr1 = 1'b1; d.wd1 = R(n);
    end
    // ======================================================== Exxx  MOV #imm,Rn
    4'hE: begin
      d.ill = 1'b0; d.grp = G_EX; d.is_alu = 1'b1; d.aop = A_MOV; d.b_imm = 1'b1; d.imm = sx8(i8); d.wr0 = 1'b1; d.wd0 = R(n);
    end
    4'hF: begin
      // ======================================================== Fxxx  floating point
      d.fpu = 1'b1; d.fp = 1'b1; d.ill = 1'b0; d.grp = G_FE;
      d.fn = {1'b0, n}; d.fm = {1'b0, m};
      case (ir[3:0])
        4'h0: begin d.fe = 1'b1; d.fop = F_ADD; end
        4'h1: begin d.fe = 1'b1; d.fop = F_SUB; end
        4'h2: begin d.fe = 1'b1; d.fop = F_MUL; end
        4'h3: begin d.fe = 1'b1; d.fop = F_DIV; end
        4'h4: begin d.fe = 1'b1; d.fop = F_CMPEQ; end
        4'h5: begin d.fe = 1'b1; d.fop = F_CMPGT; end
        4'h6: begin d.grp = G_LS; d.fpl = 1'b1; d.fop = F_LD; d.is_ld = 1'b1; d.sz = 2'd2; d.am = AM_R0; d.use_a = 1'b1; d.ra = R(m); d.use_r0 = 1'b1; d.fmov2 = 1'b1; end
        4'h7: begin d.grp = G_LS; d.fps = 1'b1; d.fop = F_ST; d.is_st = 1'b1; d.sz = 2'd2; d.am = AM_R0; d.use_a = 1'b1; d.ra = R(n); d.use_r0 = 1'b1; d.fmov2 = 1'b1; end
        4'h8: begin d.grp = G_LS; d.fpl = 1'b1; d.fop = F_LD; d.is_ld = 1'b1; d.sz = 2'd2; d.am = AM_REG; d.use_a = 1'b1; d.ra = R(m); d.fmov2 = 1'b1; end
        4'h9: begin d.grp = G_LS; d.fpl = 1'b1; d.fop = F_LD; d.is_ld = 1'b1; d.sz = 2'd2; d.am = AM_POST; d.use_a = 1'b1; d.ra = R(m); d.wr0 = 1'b1; d.wd0 = R(m); d.fmov2 = 1'b1;
                    d.aop = A_ADD; d.b_imm = 1'b1; d.imm = 32'd4; end
        4'hA: begin d.grp = G_LS; d.fps = 1'b1; d.fop = F_ST; d.is_st = 1'b1; d.sz = 2'd2; d.am = AM_REG; d.use_a = 1'b1; d.ra = R(n); d.fmov2 = 1'b1; end
        4'hB: begin d.grp = G_LS; d.fps = 1'b1; d.fop = F_ST; d.is_st = 1'b1; d.sz = 2'd2; d.am = AM_PRE; d.use_a = 1'b1; d.ra = R(n); d.wr0 = 1'b1; d.wd0 = R(n); d.fmov2 = 1'b1; end
        4'hC: begin d.grp = G_LS; d.fop = F_MOV; d.fmov2 = 1'b1; end
        4'hD: begin
          case (m)
            4'h0: begin d.grp = G_LS; d.fop = F_STS; end                               // FSTS FPUL,FRn
            4'h1: begin d.grp = G_LS; d.fop = F_LDS; d.fm = {1'b0, n}; end             // FLDS FRm,FPUL
            4'h2: begin d.fe = 1'b1; d.fop = F_FLOAT; end
            4'h3: begin d.fe = 1'b1; d.fop = F_FTRC; d.fm = {1'b0, n}; end
            4'h4: begin d.grp = G_LS; d.fop = F_NEG; end
            4'h5: begin d.grp = G_LS; d.fop = F_ABS; end
            4'h6: begin d.fe = 1'b1; d.fop = F_SQRT; end
            4'h7: begin d.fe = 1'b1; d.fop = F_SRRA; end                               // FSRRA FRn
            4'h8: begin d.grp = G_LS; d.fop = F_LDI0; end
            4'h9: begin d.grp = G_LS; d.fop = F_LDI1; end
            4'hA: begin if (n[0]) d.ill = 1'b1; d.fe = 1'b1; d.fop = F_CNVSD; end
            4'hB: begin if (n[0]) d.ill = 1'b1; d.fe = 1'b1; d.fop = F_CNVDS; d.fm = {1'b0, n}; end
            4'hE: begin d.fe = 1'b1; d.fop = F_IPR; d.fvn = ir[11:10]; d.fvm = ir[9:8]; end
            4'hF: begin
              if (ir[11:8] == 4'b0011)      begin d.fop = F_SCHG; end
              else if (ir[11:8] == 4'b1011) begin d.fop = F_RCHG; end
              else if (ir[9:8] == 2'b01)    begin d.fe = 1'b1; d.fop = F_TRV; d.fvn = ir[11:10]; end
              else if (!ir[8]) begin d.fe = 1'b1; d.fop = F_SCA; end        // FSCA FPUL,DRn (the Dreamcast's SH7091 has it; the BIOS uses it)
              else d.ill = 1'b1;                                  // 0xFFFD
            end
            default: d.ill = 1'b1;
          endcase
        end
        4'hE: begin d.fe = 1'b1; d.fop = F_MAC; end
        default: d.ill = 1'b1;
      endcase
      if (d.ill) begin d.fp = 1'b0; d.fe = 1'b0; d.fpu = 1'b0; end
    end
    default: ;
    endcase
  end

  // ------------------------------------------------------------ sequences
  // Each sequence step is a normal micro-op built from the parent's fields.
  uop_t s;
  always_comb begin
    s = '0; seq_last = 1'b0;
    s.grp = G_CO;               // sequences issue alone
    case (d.seqk)
    SQ_MACW, SQ_MACL: begin
      // 0: tmp1 <- @Rn   1: tmp2 <- @Rm (at Rn+size when Rm = Rn)   2: MAC   3: Rn += size   4: Rm += size
      // (pointers last, so that a replayed load leaves nothing half done)
      s.sz = (d.seqk == SQ_MACW) ? 2'd1 : 2'd2; s.sx = 1'b1; s.am = AM_REG;
      case (seq_step)
        3'd0: begin s.is_ld = 1'b1; s.use_a = 1'b1; s.ra = R(n); s.wr1 = 1'b1; s.wd1 = T1; end
        3'd1: begin s.is_ld = 1'b1; s.use_a = 1'b1; s.ra = R(m); s.wr1 = 1'b1; s.wd1 = T2;
                    if (m == n) begin s.am = AM_DISP; s.imm = (d.seqk == SQ_MACW) ? 32'd2 : 32'd4; end end
        3'd2: begin s.use_a = 1'b1; s.ra = T1; s.use_b = 1'b1; s.rb = T2; s.mulk = (d.seqk == SQ_MACW) ? MU_MACW : MU_MACL; s.mac_rd = 1'b1; end
        3'd3: begin s.grp = G_EX; s.is_alu = 1'b1; s.aop = A_ADD; s.use_a = 1'b1; s.ra = R(n); s.b_imm = 1'b1; s.imm = (d.seqk == SQ_MACW) ? 32'd2 : 32'd4; s.wr0 = 1'b1; s.wd0 = R(n); end
        default: begin s.grp = G_EX; s.is_alu = 1'b1; s.aop = A_ADD; s.use_a = 1'b1; s.ra = R(m); s.b_imm = 1'b1; s.imm = (d.seqk == SQ_MACW) ? 32'd2 : 32'd4; s.wr0 = 1'b1; s.wd0 = R(m); end
      endcase
      seq_last = (seq_step == 3'd4);
    end
    SQ_SHD: begin    // 0: T1 <- operand prepared for the right shifter   1: Rn <- shift
      s.grp = G_EX; s.is_alu = 1'b1; s.use_b = 1'b1; s.rb = R(m); s.use_a = 1'b1; s.wr0 = 1'b1;
      if (seq_step == 3'd0) begin s.aop = A_SHPRE; s.ra = R(n); s.wd0 = T1; end
      else begin s.aop = ir[0] ? A_SHLD : A_SHAD; s.ra = T1; s.wd0 = R(n); end
      seq_last = (seq_step == 3'd1);
    end
    SQ_TAS: begin
      case (seq_step)
        3'd0: begin s.is_ld = 1'b1; s.sz = 2'd0; s.sx = 1'b1; s.am = AM_REG; s.use_a = 1'b1; s.ra = R(n); s.wr1 = 1'b1; s.wd1 = T1; end
        3'd1: begin s.grp = G_MT; s.is_mt = 1'b1; s.aop = M_TST; s.use_a = 1'b1; s.ra = T1; s.use_b = 1'b1; s.rb = T1; s.wr_t = 1'b1; end
        3'd2: begin s.grp = G_EX; s.is_alu = 1'b1; s.aop = A_OR; s.use_a = 1'b1; s.ra = T1; s.b_imm = 1'b1; s.imm = 32'h80; s.wr0 = 1'b1; s.wd0 = T1; end
        default: begin s.is_st = 1'b1; s.sz = 2'd0; s.am = AM_REG; s.use_a = 1'b1; s.ra = R(n); s.use_b = 1'b1; s.rb = T1; end
      endcase
      seq_last = (seq_step == 3'd3);
    end
    SQ_TSTB: begin
      case (seq_step)
        3'd0: begin s.is_ld = 1'b1; s.sz = 2'd0; s.sx = 1'b1; s.am = AM_GBR0; s.use_r0 = 1'b1; s.wr1 = 1'b1; s.wd1 = T1; end
        default: begin s.grp = G_MT; s.is_mt = 1'b1; s.aop = M_TST; s.use_a = 1'b1; s.ra = T1; s.b_imm = 1'b1; s.imm = zx8(i8); s.wr_t = 1'b1; end
      endcase
      seq_last = (seq_step == 3'd1);
    end
    SQ_ANDB, SQ_ORB, SQ_XORB: begin
      case (seq_step)
        3'd0: begin s.is_ld = 1'b1; s.sz = 2'd0; s.sx = 1'b1; s.am = AM_GBR0; s.use_r0 = 1'b1; s.wr1 = 1'b1; s.wd1 = T1; end
        3'd1: begin s.grp = G_EX; s.is_alu = 1'b1; s.aop = (d.seqk==SQ_ANDB) ? A_AND : (d.seqk==SQ_ORB) ? A_OR : A_XOR;
                    s.use_a = 1'b1; s.ra = T1; s.b_imm = 1'b1; s.imm = zx8(i8); s.wr0 = 1'b1; s.wd0 = T1; end
        default: begin s.is_st = 1'b1; s.sz = 2'd0; s.am = AM_GBR0; s.use_r0 = 1'b1; s.use_b = 1'b1; s.rb = T1; end
      endcase
      seq_last = (seq_step == 3'd2);
    end
    SQ_LDCL: begin   // tmp <- @Rm+ ; cr <- tmp
      case (seq_step)
        3'd0: begin s.is_ld = 1'b1; s.sz = 2'd2; s.am = AM_POST; s.use_a = 1'b1; s.ra = R(n); s.wr0 = 1'b1; s.wd0 = R(n); s.wr1 = 1'b1; s.wd1 = T1;
                    s.aop = A_ADD; s.b_imm = 1'b1; s.imm = 32'd4; end
        default: begin s.crw = 1'b1; s.cr = d.cr; s.use_a = 1'b1; s.ra = T1; s.mac_rd = d.mac_rd; end
      endcase
      seq_last = (seq_step == 3'd1);
    end
    SQ_STCL: begin   // tmp <- cr ; @-Rn <- tmp
      case (seq_step)
        3'd0: begin s.crr = 1'b1; s.cr = d.cr; s.wr0 = 1'b1; s.wd0 = T1; s.mac_rd = d.mac_rd; end
        default: begin s.is_st = 1'b1; s.sz = 2'd2; s.am = AM_PRE; s.use_a = 1'b1; s.ra = R(n); s.use_b = 1'b1; s.rb = T1; s.wr0 = 1'b1; s.wd0 = R(n); end
      endcase
      seq_last = (seq_step == 3'd1);
    end
    SQ_LDCB: begin   // tmp <- @Rm+ ; Rn_BANK <- tmp
      case (seq_step)
        3'd0: begin s.is_ld = 1'b1; s.sz = 2'd2; s.am = AM_POST; s.use_a = 1'b1; s.ra = R(n); s.wr0 = 1'b1; s.wd0 = R(n); s.wr1 = 1'b1; s.wd1 = T1;
                    s.aop = A_ADD; s.b_imm = 1'b1; s.imm = 32'd4; end
        default: begin s.grp = G_EX; s.is_alu = 1'b1; s.aop = A_MOV; s.use_b = 1'b1; s.rb = T1; s.wr0 = 1'b1; s.wd0 = RB(ir[6:4]); end
      endcase
      seq_last = (seq_step == 3'd1);
    end
    SQ_STCB: begin   // tmp <- Rm_BANK ; @-Rn <- tmp
      case (seq_step)
        3'd0: begin s.grp = G_EX; s.is_alu = 1'b1; s.aop = A_MOV; s.use_b = 1'b1; s.rb = RB(ir[6:4]); s.wr0 = 1'b1; s.wd0 = T1; end
        default: begin s.is_st = 1'b1; s.sz = 2'd2; s.am = AM_PRE; s.use_a = 1'b1; s.ra = R(n); s.use_b = 1'b1; s.rb = T1; s.wr0 = 1'b1; s.wd0 = R(n); end
      endcase
      seq_last = (seq_step == 3'd1);
    end
    default: begin
      if (d.fmov2) begin
        // FMOV with SZ=1: two word accesses.  base register numbers of the pair
        logic [4:0] bn, bm, w_lo, w_hi, w0, w1;
        bn = {ir[8], ir[11:9], 1'b0};                 // DRn / XDn as destination (loads, register moves)
        bm = {ir[4], ir[7:5], 1'b0};                  // DRm / XDm as source (stores, register moves)
        s.grp = G_CO; s.fp = 1'b1; seq_last = (seq_step == 3'd1);
        case (ir[3:0])
          4'h6, 4'h8, 4'h9: begin   // loads: low address first; @Rm+ gets a final ADD (a replayed load must find the pointer unchanged)
            w_lo = big_endian ? (bn | 5'd1) : bn;  w_hi = big_endian ? bn : (bn | 5'd1);   // little-endian: the lower address goes to the even register (as on the console: Sonic Adventure's FMOV @Rm,DRn then FADD FRn needs it)
`ifdef SH4_PIPE
            seq_last = (ir[3:0] == 4'h6) ? (seq_step == 3'd2) : (seq_step == 3'd1);
            if (ir[3:0] == 4'h6 && seq_step == 3'd0) begin
`else
            seq_last = (ir[3:0] == 4'h9 || ir[3:0] == 4'h6) ? (seq_step == 3'd2) : (seq_step == 3'd1);
            if (ir[3:0] == 4'h9 && seq_step == 3'd2) begin
              s.fp = 1'b0; s.grp = G_EX; s.is_alu = 1'b1; s.aop = A_ADD; s.use_a = 1'b1; s.ra = R(m); s.b_imm = 1'b1; s.imm = 32'd8; s.wr0 = 1'b1; s.wd0 = R(m);
            end else if (ir[3:0] == 4'h6 && seq_step == 3'd0) begin   // @(R0,Rm): the address first (one adder in the load/store unit)
`endif
              s.fp = 1'b0; s.grp = G_EX; s.is_alu = 1'b1; s.aop = A_ADD; s.use_a = 1'b1; s.ra = R(m); s.use_b = 1'b1; s.rb = R(0); s.wr0 = 1'b1; s.wd0 = T1;
            end else begin
              s.fpl = 1'b1; s.fop = F_LD; s.is_ld = 1'b1; s.sz = 2'd2; s.use_a = 1'b1; s.ra = R(m);
              if (ir[3:0] == 4'h6) begin
                s.ra = T1; s.fn = (seq_step == 3'd1) ? w_lo : w_hi; s.am = (seq_step == 3'd1) ? AM_REG : AM_DISP; s.imm = 32'd4;
              end else begin
                s.fn = (seq_step == 3'd0) ? w_lo : w_hi;
                s.am = (seq_step == 3'd0) ? AM_REG : AM_DISP; s.imm = 32'd4;
`ifdef SH4_PIPE
                if (ir[3:0] == 4'h9 && seq_step == 3'd1) begin
                  s.aop = A_ADD; s.b_imm = 1'b1; s.imm = 32'd8;
                  s.wr0 = 1'b1; s.wd0 = R(m);
                end
`endif
              end
            end
          end
          4'h7, 4'hA, 4'hB: begin   // stores
            w_lo = big_endian ? (bm | 5'd1) : bm;  w_hi = big_endian ? bm : (bm | 5'd1);
            seq_last = (ir[3:0] == 4'h7) ? (seq_step == 3'd2) : (seq_step == 3'd1);
            if (ir[3:0] == 4'h7 && seq_step == 3'd0) begin
              s.fp = 1'b0; s.grp = G_EX; s.is_alu = 1'b1; s.aop = A_ADD; s.use_a = 1'b1; s.ra = R(n); s.use_b = 1'b1; s.rb = R(0); s.wr0 = 1'b1; s.wd0 = T1;
            end else begin
              s.fps = 1'b1; s.fop = F_ST; s.is_st = 1'b1; s.sz = 2'd2; s.use_a = 1'b1; s.ra = R(n);
              if (ir[3:0] == 4'hB) begin   // @-Rn: the first access is the high address
                s.fm = (seq_step == 3'd0) ? w_hi : w_lo; s.am = AM_PRE; s.wr0 = 1'b1; s.wd0 = R(n);
              end else if (ir[3:0] == 4'hA) begin
                s.fm = (seq_step == 3'd0) ? w_lo : w_hi; s.am = (seq_step == 3'd0) ? AM_REG : AM_DISP; s.imm = 32'd4;
              end else begin
                s.ra = T1; s.fm = (seq_step == 3'd1) ? w_lo : w_hi; s.am = (seq_step == 3'd1) ? AM_REG : AM_DISP; s.imm = 32'd4;
              end
            end
          end
          default: begin   // FMOV DRm/XDm, DRn/XDn: both words
            s.fop = F_MOV; s.fn = bn | {4'd0, seq_step[0]}; s.fm = bm | {4'd0, seq_step[0]};
          end
        endcase
      end
    end
    endcase
  end

  assign up = d;
  assign us = s;

endmodule
