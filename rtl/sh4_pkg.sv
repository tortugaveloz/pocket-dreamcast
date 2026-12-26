// FPUSHARE = FPUSHARE_FLOAT + FPUSHARE_FTRC (docs/fpushare.md); FPUSHARE_FTRC implies FPUSHARE_FLOAT
`ifdef FPUSHARE
 `ifndef FPUSHARE_FLOAT
  `define FPUSHARE_FLOAT
 `endif
 `ifndef FPUSHARE_FTRC
  `define FPUSHARE_FTRC
 `endif
`endif
`ifdef FPUSHARE_FTRC
 `ifndef FPUSHARE_FLOAT
  `define FPUSHARE_FLOAT
 `endif
`endif
// SH-4 (SH7091-class) CPU: shared definitions.
// Clean-room design from the Hitachi SH7750 Programming Manual (ADE-602-156B).
package sh4_pkg;

  // ---------------------------------------------------------------- groups
  // Issue groups of the real chip (Table 8.1 of the manual).
  localparam logic [2:0] G_MT = 3'd0;
  localparam logic [2:0] G_EX = 3'd1;
  localparam logic [2:0] G_BR = 3'd2;
  localparam logic [2:0] G_LS = 3'd3;
  localparam logic [2:0] G_FE = 3'd4;
  localparam logic [2:0] G_CO = 3'd5;

  // ---------------------------------------------------------------- ALU ops
  localparam logic [5:0] A_NOP   = 6'd0;
  localparam logic [5:0] A_ADD   = 6'd1;
  localparam logic [5:0] A_ADDC  = 6'd2;
  localparam logic [5:0] A_ADDV  = 6'd3;
  localparam logic [5:0] A_SUB   = 6'd4;
  localparam logic [5:0] A_SUBC  = 6'd5;
  localparam logic [5:0] A_SUBV  = 6'd6;
  localparam logic [5:0] A_NEG   = 6'd7;
  localparam logic [5:0] A_NEGC  = 6'd8;
  localparam logic [5:0] A_AND   = 6'd9;
  localparam logic [5:0] A_OR    = 6'd10;
  localparam logic [5:0] A_XOR   = 6'd11;
  localparam logic [5:0] A_NOT   = 6'd12;
  localparam logic [5:0] A_MOV   = 6'd13;   // result = b
  localparam logic [5:0] A_EXTSB = 6'd14;
  localparam logic [5:0] A_EXTSW = 6'd15;
  localparam logic [5:0] A_EXTUB = 6'd16;
  localparam logic [5:0] A_EXTUW = 6'd17;
  localparam logic [5:0] A_SWAPB = 6'd18;
  localparam logic [5:0] A_SWAPW = 6'd19;
  localparam logic [5:0] A_XTRCT = 6'd20;
  localparam logic [5:0] A_DIV0S = 6'd21;
  localparam logic [5:0] A_DIV0U = 6'd22;
  localparam logic [5:0] A_DIV1  = 6'd23;
  localparam logic [5:0] A_DT    = 6'd24;
  localparam logic [5:0] A_MOVT  = 6'd25;
  localparam logic [5:0] A_SHLL  = 6'd26;
  localparam logic [5:0] A_SHLR  = 6'd27;
  localparam logic [5:0] A_SHAR  = 6'd28;
  localparam logic [5:0] A_ROTL  = 6'd29;
  localparam logic [5:0] A_ROTR  = 6'd30;
  localparam logic [5:0] A_ROTCL = 6'd31;
  localparam logic [5:0] A_ROTCR = 6'd32;
  localparam logic [5:0] A_SHLL2 = 6'd33;
  localparam logic [5:0] A_SHLR2 = 6'd34;
  localparam logic [5:0] A_SHLL8 = 6'd35;
  localparam logic [5:0] A_SHLR8 = 6'd36;
  localparam logic [5:0] A_SHLL16= 6'd37;
  localparam logic [5:0] A_SHLR16= 6'd38;
  localparam logic [5:0] A_SHAD  = 6'd39;
  localparam logic [5:0] A_SHLD  = 6'd40;
  localparam logic [5:0] A_SHPRE = 6'd41;   // first half of SHAD / SHLD: the operand reversed unless the shift is to the right

  // MT-unit ops (compare / move class), share the aop field
  localparam logic [5:0] M_NOP   = 6'd0;
  localparam logic [5:0] M_MOV   = 6'd1;
  localparam logic [5:0] M_EQ    = 6'd2;
  localparam logic [5:0] M_HS    = 6'd3;
  localparam logic [5:0] M_GE    = 6'd4;
  localparam logic [5:0] M_HI    = 6'd5;
  localparam logic [5:0] M_GT    = 6'd6;
  localparam logic [5:0] M_PZ    = 6'd7;
  localparam logic [5:0] M_PL    = 6'd8;
  localparam logic [5:0] M_STR   = 6'd9;
  localparam logic [5:0] M_TST   = 6'd10;
  localparam logic [5:0] M_SETT  = 6'd11;
  localparam logic [5:0] M_CLRT  = 6'd12;

  // ---------------------------------------------------------------- memory addressing modes
  localparam logic [2:0] AM_REG   = 3'd0;  // @Rb
  localparam logic [2:0] AM_POST  = 3'd1;  // @Rb+
  localparam logic [2:0] AM_PRE   = 3'd2;  // @-Rb
  localparam logic [2:0] AM_DISP  = 3'd3;  // @(disp,Rb)
  localparam logic [2:0] AM_R0    = 3'd4;  // @(R0,Rb)
  localparam logic [2:0] AM_GBRD  = 3'd5;  // @(disp,GBR)
  localparam logic [2:0] AM_GBR0  = 3'd6;  // @(R0,GBR)
  localparam logic [2:0] AM_ABS   = 3'd7;  // absolute (PC-relative, address precomputed in imm)

  // special memory operations (mop)
  localparam logic [2:0] MO_NONE  = 3'd0;
  localparam logic [2:0] MO_OCBI  = 3'd1;  // invalidate operand cache block
  localparam logic [2:0] MO_PREF  = 3'd2;  // prefetch / store-queue burst
  localparam logic [2:0] MO_OCBP  = 3'd3;  // purge: write back and invalidate (under write-through: the invalidation, like OCBI)
  localparam logic [2:0] MO_OCBWB = 3'd4;  // write back (no-op under write-through)
  localparam logic [2:0] MO_MOVCA = 3'd5;  // store without fetch

  // ---------------------------------------------------------------- branch kinds
  localparam logic [3:0] B_NONE = 4'd0;
  localparam logic [3:0] B_BRA  = 4'd1;
  localparam logic [3:0] B_BSR  = 4'd2;
  localparam logic [3:0] B_BT   = 4'd3;
  localparam logic [3:0] B_BF   = 4'd4;
  localparam logic [3:0] B_JMP  = 4'd5;
  localparam logic [3:0] B_JSR  = 4'd6;
  localparam logic [3:0] B_RTS  = 4'd7;
  localparam logic [3:0] B_BRAF = 4'd8;
  localparam logic [3:0] B_BSRF = 4'd9;
  localparam logic [3:0] B_RTE  = 4'd10;
  localparam logic [3:0] B_TRAPA= 4'd11;

  // ---------------------------------------------------------------- control registers (cr field)
  localparam logic [3:0] CR_SR   = 4'd0;
  localparam logic [3:0] CR_GBR  = 4'd1;
  localparam logic [3:0] CR_VBR  = 4'd2;
  localparam logic [3:0] CR_SSR  = 4'd3;
  localparam logic [3:0] CR_SPC  = 4'd4;
  localparam logic [3:0] CR_SGR  = 4'd5;
  localparam logic [3:0] CR_DBR  = 4'd6;
  localparam logic [3:0] CR_MACH = 4'd7;
  localparam logic [3:0] CR_MACL = 4'd8;
  localparam logic [3:0] CR_PR   = 4'd9;
  localparam logic [3:0] CR_FPUL = 4'd10;
  localparam logic [3:0] CR_FPSCR= 4'd11;

  // ---------------------------------------------------------------- multiplier kinds
  localparam logic [3:0] MU_NONE  = 4'd0;
  localparam logic [3:0] MU_MULL  = 4'd1;  // MUL.L   32x32 -> MACL
  localparam logic [3:0] MU_MULSW = 4'd2;  // MULS.W
  localparam logic [3:0] MU_MULUW = 4'd3;  // MULU.W
  localparam logic [3:0] MU_DMULS = 4'd4;  // DMULS.L 32x32 -> MACH:MACL
  localparam logic [3:0] MU_DMULU = 4'd5;  // DMULU.L
  localparam logic [3:0] MU_MACW  = 4'd6;  // MAC.W accumulate (operands in temps)
  localparam logic [3:0] MU_MACL  = 4'd7;  // MAC.L accumulate
  localparam logic [3:0] MU_CLR   = 4'd8;  // CLRMAC

  // ---------------------------------------------------------------- sequence kinds (multi-uop instructions)
  localparam logic [3:0] SQ_NONE = 4'd0;
  localparam logic [3:0] SQ_MACW = 4'd1;
  localparam logic [3:0] SQ_MACL = 4'd2;
  localparam logic [3:0] SQ_TAS  = 4'd3;
  localparam logic [3:0] SQ_TSTB = 4'd4;
  localparam logic [3:0] SQ_ANDB = 4'd5;
  localparam logic [3:0] SQ_ORB  = 4'd6;
  localparam logic [3:0] SQ_XORB = 4'd7;
  localparam logic [3:0] SQ_LDCL = 4'd8;   // LDC.L/LDS.L @Rm+,cr
  localparam logic [3:0] SQ_STCL = 4'd9;   // STC.L/STS.L cr,@-Rn
  localparam logic [3:0] SQ_LDCB = 4'd10;  // LDC.L @Rm+,Rn_BANK
  localparam logic [3:0] SQ_STCB = 4'd11;  // STC.L Rm_BANK,@-Rn

  // ---------------------------------------------------------------- exception codes (EXPEVT / INTEVT values)
  localparam logic [11:0] EX_POWERON   = 12'h000;
  localparam logic [11:0] EX_MANUAL    = 12'h020;
  localparam logic [11:0] EX_ADERR_R   = 12'h0E0;  // also instruction address error
  localparam logic [11:0] EX_ADERR_W   = 12'h100;
  localparam logic [11:0] EX_TLBM_R    = 12'h040;
  localparam logic [11:0] EX_TLBM_W    = 12'h060;
  localparam logic [11:0] EX_TLBP_R    = 12'h0A0;
  localparam logic [11:0] EX_TLBP_W    = 12'h0C0;
  localparam logic [11:0] EX_IPW       = 12'h080;  // initial page write
  localparam logic [11:0] EX_ILLEGAL   = 12'h180;
  localparam logic [11:0] EX_SLOTILL   = 12'h1A0;
  localparam logic [11:0] EX_FPUDIS    = 12'h800;
  localparam logic [11:0] EX_SLOTFPU   = 12'h820;
  localparam logic [11:0] EX_TRAPA     = 12'h160;
  localparam logic [11:0] EX_FPU       = 12'h120;
  localparam logic [11:0] EX_MULTIHIT  = 12'h140;
  localparam logic [11:0] EX_NMI       = 12'h1C0;
  // The six codes of the general exceptions raised in the pipeline differ only in bits 11, 8, 7, 6 and 5: they travel down the
  // pipeline as those five bits.
  function automatic logic [4:0] ecode_c(input logic [11:0] c);  ecode_c = {c[11], c[8], c[7], c[6], c[5]};  endfunction
  function automatic logic [11:0] ecode_x(input logic [4:0] c);  ecode_x = {c[4], 2'b00, c[3], c[2], c[1], c[0], 5'd0};  endfunction

  // ---------------------------------------------------------------- FPU operations (uop.fop)
  localparam logic [4:0] F_NONE  = 5'd0;
  localparam logic [4:0] F_ADD   = 5'd1;
  localparam logic [4:0] F_SUB   = 5'd2;
  localparam logic [4:0] F_MUL   = 5'd3;
  localparam logic [4:0] F_DIV   = 5'd4;
  localparam logic [4:0] F_CMPEQ = 5'd5;
  localparam logic [4:0] F_CMPGT = 5'd6;
  localparam logic [4:0] F_FLOAT = 5'd7;
  localparam logic [4:0] F_FTRC  = 5'd8;
  localparam logic [4:0] F_SQRT  = 5'd9;
  localparam logic [4:0] F_MAC   = 5'd10;
  localparam logic [4:0] F_IPR   = 5'd11;
  localparam logic [4:0] F_TRV   = 5'd12;
  localparam logic [4:0] F_NEG   = 5'd13;
  localparam logic [4:0] F_ABS   = 5'd14;
  localparam logic [4:0] F_LDI0  = 5'd15;
  localparam logic [4:0] F_LDI1  = 5'd16;
  localparam logic [4:0] F_MOV   = 5'd17;   // FRm -> FRn (one word)
  localparam logic [4:0] F_LDS   = 5'd18;   // FRm -> FPUL
  localparam logic [4:0] F_STS   = 5'd19;   // FPUL -> FRn
  localparam logic [4:0] F_CNVSD = 5'd20;   // FPUL (single) -> DRn
  localparam logic [4:0] F_CNVDS = 5'd21;   // DRm -> FPUL (single)
  localparam logic [4:0] F_RCHG  = 5'd22;
  localparam logic [4:0] F_SCHG  = 5'd23;
  localparam logic [4:0] F_LD    = 5'd24;   // load a word into FRn (memory data from the M stage)
  localparam logic [4:0] F_ST    = 5'd25;   // store FRm (data read in E)
  localparam logic [4:0] F_SRRA  = 5'd26;   // FSRRA FRn: 1 / sqrt(FRn)
  localparam logic [4:0] F_SCA   = 5'd27;   // FSCA FPUL,DRn: sin to FR[n], cos to FR[n+1]

  // sequence kinds for SZ=1 FMOV (two micro-ops)
  localparam logic [3:0] SQ_SHD  = 4'd15;   // SHAD / SHLD in two micro-ops (A_SHPRE, then the shift)
  localparam logic [3:0] SQ_FMOVLD = 4'd12;
  localparam logic [3:0] SQ_FMOVST = 4'd13;
  localparam logic [3:0] SQ_FMOVRR = 4'd14;

  // ---------------------------------------------------------------- micro-op
  typedef struct packed {
    logic        ill;        // undefined instruction
    logic        priv;       // privileged instruction
    logic        fpu;        // FPU-class (SR.FD check)
    logic        noslot;     // may not sit in a delay slot
    logic [2:0]  grp;
    logic        seq;        // first uop of a sequence
    logic [3:0]  seqk;
    logic        br;         // changes the PC
    logic        dly;        // has a delay slot
    logic [3:0]  bk;
    logic        wpr;        // writes PR with the return address
    // register operands: {obank, tmp, idx[3:0]}
    logic [5:0]  ra, rb;
    logic        use_a, use_b, use_r0;
    logic [5:0]  wd0;  logic wr0;
    logic [5:0]  wd1;  logic wr1;   // load data destination
    // functional units
    logic        is_alu, is_mt;
    logic [5:0]  aop;
    logic [31:0] imm;
    logic        b_imm;      // operand B is the immediate
    logic        rd_t, wr_t, wr_mq;
    // memory
    logic        is_ld, is_st;
    logic [1:0]  sz;
    logic        sx;
    logic [2:0]  am;
    logic [2:0]  mop;
    logic        sd_r0;      // store data comes from R0
    // control registers
    logic [3:0]  cr;
    logic        crw, crr;
    logic [3:0]  mulk;
    logic        mac_rd;     // reads MACH/MACL (stall while multiplier busy)
    // system
    logic        sleep, ldtlb, clrs, sets, trapa;
    // FPU
    logic        fp;         // FPU-class: waits for the FPU, one at a time
    logic        fe;         // starts an FPU computation (busy until it completes)
    logic [4:0]  fop;
    logic [4:0]  fn, fm;     // FPR operands {other-bank, index}
    logic [1:0]  fvn, fvm;   // vector numbers (FIPR / FTRV)
    logic        fpl;        // load into an FPR
    logic        fps;        // store from an FPR
    logic        fmov2;      // FMOV that expands to two micro-ops when FPSCR.SZ = 1
  } uop_t;


  // register write port (M/S stage)
  typedef struct packed {
    logic        en;
    logic        ld;      // data comes from the load in the M stage
    logic [4:0]  idx;
    logic [31:0] data;
  } port_t;

  // decoded instruction waiting in the issue buffer (DEC -> ISS)
  typedef struct packed {
    logic        v;
    logic [31:0] pc;
    logic [15:0] ir;
    logic        pz;        // poisoned entry (instruction fetch fault)
    logic        ill;       // illegal (or illegal in a delay slot) whatever the mode
    logic        priv;      // privileged: illegal in user mode
    logic        fpud;      // FPU instruction: disabled when SR.FD
    logic [2:0]  frf;       // FPR read index selection of an FP-class micro-op: {vector, double, store}
    logic [11:0] crm;       // control registers the micro-op reads (one-hot mask)
    logic        h_tt, h_shd, h_srr, h_maca, h_macb, h_mf, h_stm;   // parts of the issue hazards that depend on the micro-op alone, formed at decode
    logic        srw;       // the instruction (any of its micro-ops) changes SR / FPSCR: later decode waits for it to commit
    logic        fsw;       // FSCHG (FPSCR.SZ toggles when it executes; the decode that follows it uses the toggled value at once: sh4_core sz_d)
    logic [2:0]  fc;        // FPU issue class (fp_class): 0 none, 1 quick, 2 pipelined, 3 exclusive, 4 drain
    logic        f_rn, f_rm, f_r0, f_wn, f_ru, f_wu;   // FPR / FPUL operands (fp_flags)
    logic [2:0]  f_ws;      // write slot of the FPR file: 0 none, 1 FP load (issue + 3), 2 quick result (issue + 2), 3 FMA (issue + 8), 4 FLOAT / FTRC (issue + 5)
    logic        f_mac;     // FMAC: FR0 on read port 0, FRn on port 2
`ifdef SH4_PIPE
    logic        f_ov;      // FP load / FLDI0 / FLDI1, or FSCHG with FPUOV_SZ, may pass a running vector
`else
    logic        f_ov;      // FP load / FLDI0 / FLDI1: reads no FPR, writes one: may issue behind a FIPR / FTRV in flight (FPU_OV)
`endif
    logic [1:0]  f_vx;      // FIPR / FTRV: {FTRV, either}
    logic [1:0]  agb;       // address generation: base 0 = register, 1 = GBR, 2 = zero
    logic [2:0]  agi;       // ... index 0 = zero, 1 = immediate, 2 = R0, 3 = minus size, 4 = plus size
    logic        ds;        // delay-slot instruction
    uop_t        u;
    logic [4:0]  pa, pb, pr, pw0, pw1;     // physical registers (bank resolved at decode)
    logic        pred;      // branch predicted taken
    logic        bf, bs;    // ... by the fetch unit's BTB (it followed the branch to its target); the entry was strong
    logic        sq;        // inside a multi-micro-op instruction
    logic [2:0]  sqstep;
    logic        sqlast;
  } ibe_t;

  // issue bundle (ISS -> EX)
  typedef struct packed {
    logic        v;
    uop_t        u;
    logic [31:0] pc;
    logic        isds;
    logic        last;
    logic        exc;
    logic [4:0]  ecode;          // ecode_c: the exception code with its constant bits dropped
    logic        pred;
    logic        bf, bs;         // ... by the BTB (the entry's strength)
    logic [4:0]  pw0, pw1;
    logic [2:0]  sqs;            // index of the micro-op within its instruction
    logic [11:0] cwm;            // control registers the micro-op writes
    logic [5:0]  adc;            // adder controls (adder_ctl)
    logic        shn;            // SHAD / SHLD: the amount register is negative (shift right) ...
    logic        shf;            // ... and, for SHAD only, the sign fills the vacated bits: shn && aop == A_SHAD (decided at issue)
    logic [4:0]  sha;            // ... and the right-shift amount less one bit (decided at issue)
    logic [5:0]  rs;             // result select, one-hot: 0 adder, 1 shifter, 2 other ALU ops (3-5 unused)
    logic [15:0] ts;             // T select, one-hot (decided at issue): 0 carry, 1 borrow, 2 overflow, 3 DT, 4 DIV1, 5 other ALU,
                                 // 6 EQ, 7 HS, 8 GE, 9 HI, 10 GT, 11 PZ, 12 PL, 13 STR, 14 TST, 15 SETT
    logic [7:0]  ef;             // flags used by the issue logic: 0 srw, 1 rte, 2 mul, 3 load, 4 load writes a register, 5 long FP, 6 FP, 7 FP compare
    logic [1:0]  fcl;            // FP micro-op: class in E (0 exclusive, 1 quick, 2 pipelined), decided at issue (PR / exceptions make arithmetic exclusive)
    logic [1:0]  fkd;            // ... pipelined: 1 FMA unit, 2 FLOAT / FTRC unit (0 FCMP: no unit)
    logic [1:0]  fmo;            // ... FMA operation 0 add, 1 sub, 2 mul, 3 mac
    logic        ftr;            // ... FTRC (else FLOAT)
    logic        fxq, fsf, fsm;  // registered selects for the FPU's E stage: exclusive FP micro-op (holds qr), pipelined FMA-unit op, pipelined FLOAT / FTRC op
`ifdef SH4_PIPE
    logic        fov;            // ... copy of ibe_t f_ov
`else
    logic        fov;            // ... FP load / FLDI0 / FLDI1 (ibe_t f_ov): its E stage leaves the FPU's captured micro-op alone
`endif
    logic        fsw;            // ... FSCHG
    logic [31:0] vba;            // the ALU's copy of vb: the control register read at issue (STC/STS), minus the size (@-Rn)
    logic [31:0] va, vb, vr;     // operands as read at issue (with the write-back bypass); vr is the address index of loads / stores
    logic [7:0]  sal, sbl;       // copies of sa / sb per byte lane of the ALU / compare operands (fan-out 8 each)
    logic [1:0]  sa2, sb2;       // copies of sa / sb for the address, branch and multiplier operands (less fan-out per select)
    logic [1:0]  sa, sb, sr;     // forwarding selects (registered): 0 register value, 1 M port 0, 2 W port 0, 3 W port 1
  } ebun_t;

  // M-stage bundle
  typedef struct packed {
    logic        v;
    logic [31:0] pc;
    logic        isds;
    logic        last;
    logic        exc;          // exception raised by this instruction (decode / address error)
    logic [4:0]  ecode;
    logic        trapa;
    logic [31:0] ea;           // effective address (memory operations) or the faulting PC (decode exceptions)
    logic [31:0] wdat;         // store data, or the register value written to a control register
    logic        st;           // store or maintenance operation presented at M
    logic [3:0]  st_be;
    logic [2:0]  st_op;        // 0 store, 1 OCBI, 2 PREF
    logic [11:0] cwm;          // control registers written
    logic        exany;        // exc | trapa
    logic [2:0]  sqs;          // index of the micro-op within its instruction (a replay resumes there)
    logic        memop;        // a load / store / maintenance access
    logic        mem_int;      // ... whose address is one of the registers owned by the core
    logic        creg;         // ... or one owned by the cache / store-queue block (classified in EX, registered)
    logic [4:0]  rsel;         // load source, one-hot, decided in EX: TEA, TRA, EXPEVT, INTEVT, cache-block register (else the data cache)
    logic        ld;
    logic [1:0]  ld_sz;
    logic [3:0]  lb0;          // load extraction (little endian), decided in EX: the byte for bits 7:0 (one-hot)
    logic [1:0]  lb1;          // ... bits 15:8 from byte 1 / byte 3 (neither: extension)
    logic        lhi;          // ... bits 31:16 from bytes 3:2 (else extension)
    logic [3:0]  lsb;          // ... the byte whose bit 7 is the sign (zero: zero extension)
    logic        ld_sx;
    logic        fpl;          // load into an FPR
    logic [4:0]  fn5;
    logic        t_we, t_val, mq_we, m_val, q_val;
    logic        cw;           // control-register write
    logic [3:0]  cr;
    logic        wpr;
    logic        rte, sets, clrs, sleep, ldtlb;
    logic        srw;
    logic        fsw;          // FSCHG
  } mbun_t;


  // ---------------------------------------------------------------- register operands, flat from the opcode
  // The logical read operands {other-bank, temp, index} of micro-op 'step' of instruction 'x' (SZ = 'sz'), written directly
  // from the opcode bits so that the issue register's read addresses do not wait for the full decode.  Only the value when
  // the operand is used (use_a / use_b) is defined; sim/decode/tb_regidx.sv checks it against sh4_decode for every opcode.
  function automatic logic [5:0] ra_of(input logic [15:0] x, input logic [2:0] step, input logic sz);
    logic [5:0] rn, rm, t1, r0;
    rn = {2'b00, x[11:8]}; rm = {2'b00, x[7:4]}; t1 = 6'b010000; r0 = 6'd0;
    ra_of = rn;
    case (x[15:12])
      4'h0: case (x[3:0])
              4'hC, 4'hD, 4'hE: ra_of = rm;                                         // MOV.x @(R0,Rm),Rn
              4'hF:             ra_of = (step == 3'd1 || step == 3'd4) ? rm : (step == 3'd2) ? t1 : rn;   // MAC.L
              default: ;
            endcase
      4'h4: case (x[3:0])
              4'hF:             ra_of = (step == 3'd1 || step == 3'd4) ? rm : (step == 3'd2) ? t1 : rn;   // MAC.W
              4'hC, 4'hD:       ra_of = (step == 3'd0) ? rn : t1;                   // SHAD / SHLD
              4'hB:             ra_of = (x[7:4] == 4'h1 && (step == 3'd1 || step == 3'd2)) ? t1 : rn;   // TAS.B
              4'h6, 4'h7:       ra_of = (step == 3'd0) ? rn : t1;                   // LDS.L / LDC.L
              default: ;
            endcase
      4'h5:  ra_of = rm;
      4'h6:  ra_of = rm;
      4'h8:  ra_of = (x[11:8] == 4'h8) ? r0 : rm;                                   // CMP/EQ #imm,R0 ; MOV.B/W @(disp,Rm)
      4'hC:  ra_of = (x[11:10] == 2'b10) ? r0 : t1;                                 // TST/AND/XOR/OR #imm,R0 ; the .B forms
      4'hF:  case (x[3:0])
               4'h6, 4'h8, 4'h9: ra_of = (sz && x[3:0] == 4'h6 && step != 3'd0) ? t1 : rm;
               4'h7:             ra_of = (sz && step != 3'd0) ? t1 : rn;
               default: ;
             endcase
      default: ;
    endcase
  endfunction
  function automatic logic [5:0] rb_of(input logic [15:0] x, input logic [2:0] step, input logic sz);
    logic [5:0] rn, rm, t1, t2, rbk;
    rn = {2'b00, x[11:8]}; rm = {2'b00, x[7:4]}; t1 = 6'b010000; t2 = 6'b010001; rbk = {3'b100, x[6:4]};
    rb_of = rm;
    case (x[15:12])
      4'h0: case (x[3:0])
              4'h2:  rb_of = rbk;                                                   // STC Rm_BANK,Rn
              4'hF:  rb_of = t2;                                                    // MAC.L (step 2)
              default: ;
            endcase
      4'h4: case (x[3:0])
              4'hE:       rb_of = rn;                                               // LDC Rm,Rn_BANK
              4'hF:       rb_of = t2;                                               // MAC.W (step 2)
              4'hB:       rb_of = t1;                                               // TAS.B (steps 1, 3)
              4'h6, 4'h7, 4'h2: rb_of = t1;                                         // LDC.L Rm+,Rn_BANK ; STS.L / STC.L
              4'h3:       rb_of = (x[7] && step == 3'd0) ? rbk : t1;                // STC.L (Rm_BANK)
              default: ;
            endcase
      4'hC:  rb_of = t1;                                                            // AND.B / XOR.B / OR.B (step 2)
      4'hF:  rb_of = 6'd0;                                                          // FMOV @(R0,Rm) / R0,@(R0,Rn) (step 0)
      default: ;
    endcase
  endfunction

  function automatic logic [11:0] cr_rmask(input uop_t u);
    logic [11:0] mk;
    mk = 12'd0;
    if (u.crr) mk = mk | (12'd1 << u.cr);
    if ((u.is_ld | u.is_st) && (u.am == AM_GBRD || u.am == AM_GBR0)) mk = mk | (12'd1 << CR_GBR);
    if (u.br && u.bk == B_RTS) mk = mk | (12'd1 << CR_PR);
    if (u.br && u.bk == B_RTE) mk = mk | (12'd1 << CR_SPC) | (12'd1 << CR_SSR);
    if (u.fp && (u.fop == F_FLOAT || u.fop == F_CNVSD || u.fop == F_STS)) mk = mk | (12'd1 << CR_FPUL);
    cr_rmask = mk;
  endfunction
  // ---------------------------------------------------------------- FPU issue classes (docs/cpu-perf.md, sh4_fpu.sv)
  //   1 quick: FMOV loads / stores / register moves, FNEG FABS FLDI0 FLDI1 FLDS FSTS, LDS / STS FPUL, FRCHG FSCHG: no unit, at most one FPR write (issue + 3)
  //   2 pipelined: FADD FSUB FMUL FMAC FLOAT FTRC FCMP (single precision, no FPU exception possible): the FMA / FLOAT unit takes one per clock (FCMP: no unit, no write)
  //   3 exclusive: everything else (FDIV FSQRT FIPR FTRV FSCA FCMP FCNV*, FRCHG FSCHG, FPSCR transfers, anything in PR = 1 or with exceptions enabled): alone in the FPU
  //   4 drain: the micro-ops of LDS.L / STS.L FPUL / FPSCR (wait for an idle FPU)
  function automatic logic [2:0] fp_class(input uop_t u);
    logic [2:0] c;
    c = 3'd0;
    if (u.fp) begin
      case (u.fop)
        F_ADD, F_SUB, F_MUL, F_MAC, F_FLOAT, F_FTRC, F_CMPEQ, F_CMPGT: c = 3'd2;
        F_LD, F_ST, F_MOV, F_NEG, F_ABS, F_LDI0, F_LDI1, F_STS, F_LDS, F_RCHG, F_SCHG: c = 3'd1;
        F_DIV, F_SQRT: c = 3'd5;                 // exclusive, or (PR = 0, no exception possible) run in the background: the FPU goes on with younger operations
        F_NONE:  c = (u.cr == CR_FPSCR) ? 3'd3 : 3'd1;
        default: c = 3'd3;
      endcase
    end else if ((u.crr | u.crw) && (u.cr == CR_FPUL || u.cr == CR_FPSCR)) c = 3'd4;
    fp_class = c;
  endfunction
  // {rn, rm, r0, wn, ru, wu, ws[1:0]}: reads FRn / FRm / FR0, writes FRn, reads / writes FPUL, write slot
  function automatic logic [9:0] fp_flags(input uop_t u);
    logic rn, rm, r0, wn, ru, wu, mac; logic [2:0] ws;
    rn = 1'b0; rm = 1'b0; r0 = 1'b0; wn = 1'b0; ru = 1'b0; wu = 1'b0; ws = 3'd0; mac = 1'b0;
    if (u.fp) begin
      case (u.fop)
`ifdef SH4_PIPE
        F_ADD, F_SUB: begin rn = 1'b1; rm = 1'b1; wn = 1'b1; ws = 3'd3; end
        F_MUL:        begin rn = 1'b1; rm = 1'b1; wn = 1'b1; ws = 3'd5; end
`else
        F_ADD, F_SUB, F_MUL: begin rn = 1'b1; rm = 1'b1; wn = 1'b1; ws = 3'd3; end
`endif
        F_MAC:   begin rn = 1'b1; rm = 1'b1; r0 = 1'b1; wn = 1'b1; ws = 3'd3; mac = 1'b1; end
`ifdef FPUSHARE_FLOAT
`ifdef SH4_PIPE
        F_FLOAT: begin ru = 1'b1; wn = 1'b1; ws = 3'd4; end
`else
        F_FLOAT: begin ru = 1'b1; wn = 1'b1; ws = 3'd3; end      // (on the FMA unit: the write slot of FADD)
`endif
`else
        F_FLOAT: begin ru = 1'b1; wn = 1'b1; ws = 3'd4; end
`endif
        F_CMPEQ, F_CMPGT: begin rn = 1'b1; rm = 1'b1; end
`ifdef FPUSHARE_FTRC
`ifdef SH4_PIPE
        F_FTRC:  begin rm = 1'b1; wu = 1'b1; ws = 3'd4; end
`else
        F_FTRC:  begin rm = 1'b1; wu = 1'b1; ws = 3'd3; end      // (on the FMA unit: the write slot of FADD)
`endif
`else
        F_FTRC:  begin rm = 1'b1; wu = 1'b1; ws = 3'd4; end
`endif
        F_DIV:   begin rn = 1'b1; rm = 1'b1; wn = 1'b1; end      // (no write slot: a background result takes the port when it is free)
        F_SQRT:  begin rn = 1'b1; wn = 1'b1; end
        F_LD:    begin wn = 1'b1; ws = 3'd1; end
        F_ST:    begin rm = 1'b1; end
        F_MOV:   begin rm = 1'b1; wn = 1'b1; ws = 3'd2; end
        F_NEG, F_ABS: begin rn = 1'b1; wn = 1'b1; ws = 3'd2; end
        F_LDI0, F_LDI1: begin wn = 1'b1; ws = 3'd2; end
        F_STS:   begin ru = 1'b1; wn = 1'b1; ws = 3'd2; end
        F_LDS:   begin rm = 1'b1; wu = 1'b1; end
        F_NONE:  begin ru = u.crr & (u.cr == CR_FPUL); wu = u.crw & (u.cr == CR_FPUL); end
        default: ;
      endcase
    end else begin
      ru = u.crr & (u.cr == CR_FPUL); wu = u.crw & (u.cr == CR_FPUL);
    end
    fp_flags = {rn, rm, r0, wn, ru, wu, ws, mac};
  endfunction
  // the same mask written flat from the opcode and the micro-op index (checked against cr_rmask by sim/decode/tb_regidx.sv)
  // The logical destination of write port 0, the same way; only the value when the micro-op writes (wr0) is defined
  function automatic logic [5:0] wd0_of(input logic [15:0] x, input logic [2:0] step, input logic sz);
    logic [5:0] rn, rm, t1, r0, rbk;
    rn = {2'b00, x[11:8]}; rm = {2'b00, x[7:4]}; t1 = 6'b010000; r0 = 6'd0; rbk = {3'b100, x[6:4]};
    wd0_of = rn;
    case (x[15:12])
      4'h0: if (x[3:0] == 4'hF) wd0_of = step[0] ? rn : rm;                         // MAC.L (steps 3, 4: the pointers)
      4'h4: case (x[3:0])
              4'h2, 4'h3, 4'hC, 4'hD: wd0_of = (step == 3'd0) ? t1 : rn;            // STS.L / STC.L, SHAD / SHLD
              4'h7:             wd0_of = (step == 3'd0) ? rn : rbk;                 // LDC.L @Rm+,Rn_BANK
              4'hB:             wd0_of = t1;                                        // TAS.B (step 2)
              4'hE:             wd0_of = rbk;                                       // LDC Rm,Rn_BANK
              4'hF:             wd0_of = step[0] ? rn : rm;                         // MAC.W
              default: ;
            endcase
      4'h6: if (x[3:0] == 4'h4 || x[3:0] == 4'h5 || x[3:0] == 4'h6) wd0_of = rm;    // MOV.x @Rm+,Rn: the pointer
      4'hC: wd0_of = (x[11:10] == 2'b11) ? t1 : r0;                                 // the .B forms ; MOVA, AND/XOR/OR #imm,R0
      4'hF: case (x[3:0])
              4'h9:             wd0_of = rm;                                        // FMOV @Rm+: the pointer
              4'h6, 4'h7:       wd0_of = t1;                                        // FMOV @(R0,Rx), SZ = 1: the address
              default: ;
            endcase
      default: ;
    endcase
  endfunction
  function automatic logic [11:0] crm_of(input logic [15:0] x, input logic [2:0] step);
    logic [11:0] mk; logic [3:0] cs, cl;
    mk = 12'd0;
    // STC cr / STC.L cr (SR GBR VBR SSR SPC by x[6:4]) ; STS / STS.L (MACH MACL PR SGR - FPUL FPSCR ... DBR by x[7:4])
    case (x[6:4]) 3'd0: cs = CR_SR; 3'd1: cs = CR_GBR; 3'd2: cs = CR_VBR; 3'd3: cs = CR_SSR; 3'd4: cs = CR_SPC; default: cs = 4'hF; endcase
    case (x[7:4]) 4'h0: cl = CR_MACH; 4'h1: cl = CR_MACL; 4'h2: cl = CR_PR; 4'h3: cl = CR_SGR; 4'h5: cl = CR_FPUL; 4'h6: cl = CR_FPSCR;
                  4'hF: cl = CR_DBR; default: cl = 4'hF; endcase
    case (x[15:12])
      4'h0: begin
        if (x[3:0] == 4'h2 && !x[7] && cs != 4'hF) mk[cs] = 1'b1;
        if (x[3:0] == 4'hA && cl != 4'hF) mk[cl] = 1'b1;
        if (x == 16'h000B) mk[CR_PR] = 1'b1;
        if (x == 16'h002B) begin mk[CR_SPC] = 1'b1; mk[CR_SSR] = 1'b1; end
      end
      4'h4: begin
        if (x[3:0] == 4'h2 && step == 3'd0 && cl != 4'hF) mk[cl] = 1'b1;
        if (x[3:0] == 4'h3 && step == 3'd0 && !x[7] && cs != 4'hF) mk[cs] = 1'b1;
      end
      4'hC: if ((x[11:8] <= 4'h2) || (x[11:8] >= 4'h4 && x[11:8] <= 4'h6) || (x[11:8] == 4'hC && step == 3'd0) ||
                (x[11:8] >= 4'hD && (step == 3'd0 || step == 3'd2))) mk[CR_GBR] = 1'b1;
      4'hF: if (x[3:0] == 4'hD && (x[7:4] == 4'h0 || x[7:4] == 4'h2 || x[7:4] == 4'hA)) mk[CR_FPUL] = 1'b1;
      default: ;
    endcase
    crm_of = mk;
  endfunction

  // Adder controls of an ALU op, decided at issue: {inv, zero, ones, div, cin[1:0]}   cin: 0 none, 1 one, 2 T, 3 not T
  function automatic logic [5:0] adder_ctl(input logic [5:0] op);
    case (op)
      A_ADDC:  adder_ctl = {1'b0, 1'b0, 1'b0, 1'b0, 2'd2};
      A_SUB, A_SUBV:  adder_ctl = {1'b1, 1'b0, 1'b0, 1'b0, 2'd1};
      A_SUBC:  adder_ctl = {1'b1, 1'b0, 1'b0, 1'b0, 2'd3};
      A_NEG:   adder_ctl = {1'b1, 1'b1, 1'b0, 1'b0, 2'd1};
      A_NEGC:  adder_ctl = {1'b1, 1'b1, 1'b0, 1'b0, 2'd3};
      A_DT:    adder_ctl = {1'b0, 1'b0, 1'b1, 1'b0, 2'd0};
      A_DIV1:  adder_ctl = {1'b0, 1'b0, 1'b0, 1'b1, 2'd0};
      default: adder_ctl = 6'd0;
    endcase
  endfunction
endpackage
