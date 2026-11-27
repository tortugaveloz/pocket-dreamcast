// SH-4 FPU controller: 32 single-precision registers in two banks (FPR file in MLAB), FPSCR, FPUL, and the
// sequencing of the arithmetic units (sh4_fpu_fma / _divsqrt / _misc / _dot, sh4_fpu_cmp).
//
// One FPU computation is in flight at a time (the issue logic of the core waits for 'busy'); the integer
// instructions keep running. FPSCR.PR = 1 operations convert their double operands to single, compute in single and
// widen the result back (docs/fpu.md); FCMP on doubles compares the 64 bits exactly.
//
// Timing of an operation (cycle 0 = the issue stage of the core):
//   0  the operands are read from the FPR file (four ports, indices i_ri) into qr
//   1  E stage ('go'): qr holds them
//   2  'go' registered: unless the micro-op was flushed (kill), the unit is started from qr, an immediate result is
//      written, a compare completes; PR = 1 operands are converted into qr[0..1] and the unit starts in cycle 3
//   .. the unit's result is written into the FPR file in the cycle it appears (the file has one write port: a double
//      result takes a second cycle); the next FP instruction can issue in the cycle after the write.
// FIPR / FTRV read their second vector / matrix rows through the same ports (sq_ri) while the core waits.
module sh4_fpu #(
  parameter bit FIPR_SER = 1'b0     // 1: FIPR / FTRV run serially on the FMA unit (no dot-product unit)
) (
  input  logic        clk,
  input  logic        rst,
  input  logic        flush,          // exception taken: forget a load that will never arrive
  // the FP-class micro-op in the E stage (fields are valid whenever it is there); 'go' once, when it advances
  input  logic        go,
  input  logic [4:0]  g_fop,
  input  logic [4:0]  g_fn,
  input  logic [4:0]  g_fm,
  input  logic [1:0]  g_fvn,
  input  logic [1:0]  g_fvm,
  input  logic [31:0] g_pc,
  input  logic        kill,           // the micro-op in E is being flushed (exception, replay): ignore this cycle's 'go'
  // the FP-class micro-op in the issue stage: its operands are read from the FPRs now and registered
  input  logic [19:0] i_ri,           // the four read indices (sh4_fp_pkg::fp_ri), decided at decode
  output logic [31:0] st_data,        // FPR[fm] read at issue: the data an FP store in E sends
  // FP load data (M stage commit)
  input  logic        ld_v,
  input  logic [4:0]  ld_fn,
  input  logic [31:0] ld_data,
  // FPUL / FPSCR as control registers (written at commit)
  input  logic        fpul_wr,
  input  logic        fpscr_wr,
  input  logic [31:0] cw_data,
  output logic [31:0] fpul_o,
  output logic [31:0] fpscr_o,
  // status
  output logic        busy,
  output logic        tpend,
  output logic        t_we,
  output logic        t_val,
  output logic        ser_needed,     // exceptions are possible: the issue logic serialises
  output logic        exc_v,
  output logic [31:0] exc_pc,
  input  logic        exc_ack,
  output logic [10:0] dbg_f,             // observation: {state, op, second pass of FSRRA, a load pending}
  output logic [87:0] dbg_xf             // observation (macro DBG_AUDPC): at the first FPU exception {DN, cause, enable, flags, op}, the FMA unit's operands A, B and its op
);
  import sh4_pkg::*;
  import sh4_fp_pkg::*;
  localparam int CD = 4;              // cycles between two steps of a serial inner product (sh4_fpu_fma CHAIN_D)
  // ------------------------------------------------------------ architectural state
  logic fr, sz, pr, dn; logic [5:0] cause; logic [4:0] enable, flagr; logic [1:0] rm;
  logic [31:0] fpul;
  assign fpscr_o = {10'd0, fr, sz, pr, dn, cause, enable, flagr, rm};
  assign fpul_o  = fpul;
  logic ser_q;                                   // registered copy of ~DN | any enable (decides serialisation at issue)
  assign ser_needed = ser_q;

  function automatic logic [4:0] phys(input logic [4:0] f, input logic frb);   // {other-bank, idx} -> FPR number
    phys = {f[4] ^ frb, f[3:0]};
  endfunction

  // ------------------------------------------------------------ FPR file: 4 read ports, 1 write port
  logic [4:0]  ra [4]; logic [31:0] q [4];
  logic        we; logic [4:0] wi; logic [31:0] wd;
  genvar gi;
  generate for (gi = 0; gi < 4; gi++) begin : g_rd
    sh4_fpu_rfport p (.clk, .ra(ra[gi]), .rd(q[gi]), .we, .wi, .wd);
  end endgenerate

  // ------------------------------------------------------------ sequencing state
  typedef enum logic [3:0] {S_IDLE, S_CVT, S_FMA, S_DS, S_MS, S_WR2, S_VEC, S_CVA, S_TRG, S_TW0, S_TW1} st_t;
  st_t st, st_n;
  logic [4:0]  c_fop, c_fn; logic [1:0] c_fvn, c_fvm; logic [31:0] c_pc;     // the micro-op (captured in E)
  logic        c_pr; logic [5:0] c_cf;                                         // PR at the start; conversion flags
  logic [2:0]  lo3;                                                            // low word of a widened result: {f[2:0], 29'd0}
  logic        go_r, kill_r, start;
  logic        c_imm, c_mac, c_ftrc; logic [1:0] c_fmaop; logic [31:0] imm_wd;   // decoded in E (registered selects)
  logic [63:0] wide, wfpul;                                                   // widened results (s2d)
  logic [31:0] qr [4];                    // FPR read data: the issue-stage operands, held in E; then the sequencer's reads
  logic        sq_sel; logic [19:0] sq_ri;
  logic        ldpend, ldpend_n, ldw_v; logic [4:0] ldw_i; logic [31:0] ldw_d;
  logic        busy_q, tpend_q;
  always_ff @(posedge clk) begin
    go_r <= go & ~rst; kill_r <= kill;
    if (go) begin
      c_fop <= g_fop; c_fn <= g_fn; c_fvn <= g_fvn; c_fvm <= g_fvm; c_pc <= g_pc;
      c_mac <= (g_fop == F_MAC); c_ftrc <= (g_fop == F_FTRC);
      c_fmaop <= (g_fop == F_ADD) ? 2'd0 : (g_fop == F_SUB) ? 2'd1 : (g_fop == F_MUL) ? 2'd2 : 2'd3;
      c_imm <= (g_fop == F_MOV || g_fop == F_NEG || g_fop == F_ABS || g_fop == F_LDI0 || g_fop == F_LDI1 ||
                g_fop == F_STS || g_fop == F_CNVSD);
      // the result of an immediate operation, from the operands held in E; written in the next cycle
      case (g_fop)
        F_MOV:   imm_wd <= qr[1];
        F_NEG:   imm_wd <= {~qr[0][31], qr[0][30:0]};
        F_ABS:   imm_wd <= {1'b0, qr[0][30:0]};
        F_LDI0:  imm_wd <= 32'd0;
        F_LDI1:  imm_wd <= 32'h3F800000;
        F_STS:   imm_wd <= fpul;
        default: imm_wd <= wfpul[63:32];                                       // FCNVSD FPUL,DRn: high word
      endcase
    end
  end
  assign start   = go_r & ~kill_r & (st == S_IDLE);
  assign busy    = busy_q;
  assign dbg_f   = {st, c_fop, rs2, ldpend};
`ifdef DBG_AUDPC
  logic exc_vq = 1'b0, frz = 1'b0; logic [21:0] xf = 22'd0; logic [31:0] la = 32'd0, lb = 32'd0; logic [1:0] lop = 2'd0;
  always_ff @(posedge clk) begin
    exc_vq <= exc_v;
    if (exc_v & ~exc_vq & ~frz) begin xf <= {dn, cause, enable, flagr, c_fop}; frz <= 1'b1; end   // the first exception: it and the operands before it are kept
    if (fma_v & ~tr_on & ~frz) begin la <= c_mac ? qr[2] : qr[0]; lb <= qr[1]; lop <= fma_op; end
  end
  assign dbg_xf = {xf, la, lb, lop};
`else
  assign dbg_xf = 88'd0;
`endif
  assign tpend   = tpend_q;
  assign st_data = qr[0];
  assign exc_pc  = c_pc;

  always_comb for (int i = 0; i < 4; i++) ra[i] = phys(sq_sel ? sq_ri[5*i +: 5] : i_ri[5*i +: 5], fr);

  // ------------------------------------------------------------ operation classes
  logic op_fma, op_ds, op_ms, op_cmp, op_vec, op_trv, dbl;
  always_comb begin
    op_fma = (c_fop == F_ADD || c_fop == F_SUB || c_fop == F_MUL || c_fop == F_MAC);
    op_ds  = (c_fop == F_DIV || c_fop == F_SQRT || c_fop == F_SRRA);
    op_ms  = (c_fop == F_FLOAT || c_fop == F_FTRC);
    op_cmp = (c_fop == F_CMPEQ || c_fop == F_CMPGT);
    op_trv = (c_fop == F_TRV);
    op_vec = (c_fop == F_IPR) || op_trv;
    dbl    = pr && (c_fop == F_ADD || c_fop == F_SUB || c_fop == F_MUL || c_fop == F_DIV || c_fop == F_SQRT ||
                    c_fop == F_FTRC || c_fop == F_CNVDS);                       // operands converted first
  end
  logic lau;                                                                    // start a scalar unit from qr
  assign lau = (start & ~dbl) | (st == S_CVT);

  // ------------------------------------------------------------ operand conversion (PR = 1)
  // the conversion in two halves: classification at the start (into cpa / cpb), rounding and packing in S_CVA (into qr)
  logic [37:0] cvn, cvm; logic [5:0] cvcf; logic [39:0] cpa, cpb;
  assign cvn = d2s_b(cpa, rm[0], dn);
  assign cvm = d2s_b(cpb, rm[0], dn);
  always_comb begin
    cvcf = cvn[37:32] | cvm[37:32];
    if (c_fop == F_SQRT) cvcf = cvn[37:32];
    if (c_fop == F_FTRC || c_fop == F_CNVDS) cvcf = cvm[37:32];
  end
  // the converted operands are registered (cv) and copied into qr one cycle later (S_CVA): the conversion is not in a loop
  // through qr and the FPR read
  always_ff @(posedge clk) begin
    if (!go) for (int i = 0; i < 4; i++) qr[i] <= q[i];
    if (start & dbl) begin cpa <= d2s_a({qr[0], qr[1]}, rm[0]); cpb <= d2s_a({qr[2], qr[3]}, rm[0]); end
    if (st == S_CVA) begin qr[0] <= cvn[31:0]; qr[1] <= cvm[31:0]; end
  end

  // ------------------------------------------------------------ units
  logic        fma_v, fma_ov; logic [1:0] fma_op, fma_ch; logic [31:0] fma_res; logic [5:0] fma_fl;
  assign fma_op = c_fmaop;
  // FSCA borrows the FMA unit for its six multiply-adds (sh4_fpu_trig): a * b + c
  logic        tr_v, tr_done; logic [31:0] tr_a, tr_b, tr_c, tr_sin, tr_cos;
  logic        tr_on;                                                          // st == S_TRG, a register (it selects the FMA's 32-bit operands)
  // (st_n == S_TRG written out: FSCA starts it from IDLE and the state waits there until the unit is done; the next-state chain is deeper)
  always_ff @(posedge clk) tr_on <= ~rst & ((start & c_fop == F_SCA) | (st == S_TRG & ~tr_done));
  sh4_fpu_fma fma (.clk, .rst, .in_v(fma_v | tr_v), .in_op(tr_on ? 2'd3 : fma_op), .in_chain(tr_on ? 2'd0 : fma_ch),
                   .in_a(tr_on ? tr_a : c_mac ? qr[2] : qr[0]), .in_b(tr_on ? tr_b : qr[1]), .in_c(tr_on ? tr_c : qr[0]),
                   .in_rm(rm[0] & ~tr_on), .in_dn(dn), .out_v(fma_ov), .out_res(fma_res), .out_flags(fma_fl));       // (FSCA rounds to nearest whatever FPSCR.RM says)
  sh4_fpu_trig trg (.clk, .rst, .start(start & (c_fop == F_SCA)), .angle(fpul[15:0]), .fma_v(tr_v), .fma_a(tr_a), .fma_b(tr_b), .fma_c(tr_c),
                    .fma_ov(fma_ov & tr_on), .fma_res, .done(tr_done), .o_sin(tr_sin), .o_cos(tr_cos));
  logic        ds_ov; logic [31:0] ds_res; logic [5:0] ds_fl;
  // FSRRA FRn = 1 / sqrt(FRn): the unit takes the square root, and when it is back, 1.0 / it (two roundings: within an ulp or two)
  logic        rs2;                                                            // the second pass (the division) has been started
  wire         rs1_done = (st == S_DS) & ds_ov & (c_fop == F_SRRA) & ~rs2;
  logic        rs1_q;                                                          // (a clock after: the square root's result is held, and the decode of the state stays off the unit's inputs)
  always_ff @(posedge clk) rs1_q <= rs1_done & ~rst;
  sh4_fpu_divsqrt dsq (.clk, .rst, .in_v((lau & op_ds) | rs1_q), .in_sqrt((c_fop == F_SQRT) | ((c_fop == F_SRRA) & ~rs2)),
                       .in_a(rs1_q ? 32'h3F800000 : qr[0]), .in_b(rs1_q ? ds_res : qr[1]), .in_rm(rm[0]), .in_dn(dn),
                       .busy(), .out_v(ds_ov), .out_res(ds_res), .out_flags(ds_fl));
  logic        ms_ov; logic [31:0] ms_res; logic [5:0] ms_fl;
  sh4_fpu_misc msc (.clk, .rst, .in_v(lau & op_ms), .in_op(c_ftrc), .in_a(c_ftrc ? qr[1] : fpul),
                    .in_rm(rm[0]), .out_v(ms_ov), .out_res(ms_res), .out_flags(ms_fl));
  logic        cmp_t, cmp_v, cmp_tr, cmp_vr;                                   // FCMP, evaluated in E (qr holds the operands)
  sh4_fpu_cmp cmpu (.dbl(pr), .a({qr[0], pr ? qr[1] : 32'd0}), .b(pr ? {qr[2], qr[3]} : {qr[1], 32'd0}), .gt(g_fop == F_CMPGT),
                    .t(cmp_t), .v(cmp_v));
  always_ff @(posedge clk) if (go) begin cmp_tr <= cmp_t; cmp_vr <= cmp_v; end

  // inner products: positions p of the reads (one per cycle, the unit is started in the next cycle)
  //   FIPR_SER = 0: p = 0 (FIPR: FVm) or p = 0..3 (FTRV: row p of XMTRX); the dot unit gets qr and ys (FVn)
  //   FIPR_SER = 1: p = CD * k + r, step k of sum r (r < 1 or 4): port 0 FVn[k] / XF[r + 4k], port 1 FVm[k] / FVn[k]
  logic        lv; logic [1:0] lch;                // a unit start in this cycle (the read of the previous one)
  logic [4:0]  pc; logic rd_act;
  logic        vres_v; logic [31:0] vres; logic [5:0] vfl;
  function automatic logic [19:0] vidx(input logic trv, input logic [1:0] fvn, input logic [1:0] fvm, input logic [4:0] p);
    logic [1:0] k, r;
    if (!FIPR_SER) begin
      for (int i = 0; i < 4; i++) vidx[5*i +: 5] = trv ? {1'b1, 2'(i), p[1:0]} : {1'b0, fvm, 2'(i)};
    end else begin
      k = 2'(p / CD); r = 2'(p % CD);
      vidx = {10'd0, trv ? {1'b0, fvn, k} : {1'b0, fvm, k}, trv ? {1'b1, k, r} : {1'b0, fvn, k}};
    end
  endfunction
  function automatic logic [4:0] vlast_p(input logic trv);
    vlast_p = FIPR_SER ? (trv ? 5'(3 * CD + 3) : 5'(3 * CD)) : (trv ? 5'd3 : 5'd0);
  endfunction
  function automatic logic vvalid(input logic trv, input logic [4:0] p);
    vvalid = FIPR_SER ? ((p % CD) < (trv ? 4 : 1)) : 1'b1;
  endfunction
  function automatic logic [1:0] vchain(input logic [4:0] p);
    vchain = (p < CD) ? 2'd1 : (p >= 3 * CD) ? 2'd3 : 2'd2;
  endfunction
  generate if (FIPR_SER) begin : g_ser
    assign fma_v  = (lau & op_fma) | lv;
    assign fma_ch = lv ? lch : 2'd0;
    assign vres_v = (st == S_VEC) & fma_ov; assign vres = fma_res; assign vfl = fma_fl;
  end else begin : g_par
    logic [31:0] ys [4];                         // FVn
    logic        dt_ov; logic [31:0] dt_res; logic [5:0] dt_fl;
    always_ff @(posedge clk) if (start) for (int i = 0; i < 4; i++) ys[i] <= qr[i];
    sh4_fpu_dot #(.PAR(4)) dot (.clk, .rst, .in_v(lv), .in_x({qr[3], qr[2], qr[1], qr[0]}), .in_y({ys[3], ys[2], ys[1], ys[0]}),
                     .in_rm(rm[0]), .in_dn(dn), .ready(), .out_v(dt_ov), .out_res(dt_res), .out_flags(dt_fl));
    assign fma_v  = lau & op_fma;
    assign fma_ch = 2'd0;
    assign vres_v = (st == S_VEC) & dt_ov; assign vres = dt_res; assign vfl = dt_fl;
  end endgenerate

  // ------------------------------------------------------------ results
  // unit results (FMA, divide / square root, FLOAT / FTRC)
  logic        du_v, du_ex; logic [31:0] du_res; logic [5:0] du_fl;
  always_comb begin
    case (st)
      S_FMA:   begin du_v = fma_ov; du_res = fma_res; du_fl = fma_fl | c_cf; end
      S_DS:    begin du_v = ds_ov & ~((c_fop == F_SRRA) & ~rs2); du_res = ds_res;  du_fl = ds_fl | c_cf; end
      default: begin du_v = (st == S_MS) & ms_ov; du_res = ms_res; du_fl = ms_fl | c_cf; end
    endcase
    du_ex = du_fl[FE] | (|(du_fl[4:0] & enable));
  end
  // every result with flags: the units, FCMP (at the start), FCNVDS (at the start, or after the conversion)
  logic        dv; logic [31:0] dres; logic [5:0] dfl; logic cur_ex;
  always_comb begin
    dv = du_v; dres = du_res; dfl = du_fl;
    if (st == S_CVT && c_fop == F_CNVDS) begin dv = 1'b1; dres = qr[1]; dfl = c_cf; end   // FCNVDS DRm,FPUL: the converted DRm
    if (start && c_fop == F_CNVDS && !dbl) begin dv = 1'b1; dres = qr[1]; dfl = 6'd0; end  // (PR = 0: FRm)
    if (start && op_cmp) begin dv = 1'b1; dfl = {1'b0, cmp_vr, 4'd0}; end
    cur_ex = dfl[FE] | (|(dfl[4:0] & enable));
  end
  logic [2:0] vgot; logic [5:0] facc, facc_n; logic vlast, vex, wr_on;
  assign facc_n = facc | vfl;
  assign vlast  = vres_v & (vgot == (op_trv ? 3'd3 : 3'd0));
  assign vex    = facc_n[FE] | (|(facc_n[4:0] & enable));
  logic res_fpr;                                                                // the result goes to FRn / DRn
  assign res_fpr = op_fma | op_ds | (c_fop == F_FLOAT);

  assign wide  = s2d(du_res);
  assign wfpul = s2d(fpul);

  // the write port: data and index chosen by registered state only (the load data is registered: ld_v only enables
  // the write in the next cycle); flags and the comparator only decide the enable
  always_comb begin
    we = ldw_v | (start & c_imm) | (du_v & ~du_ex & res_fpr) | (st == S_WR2) | (st == S_TW0) | (st == S_TW1) | (vres_v & (op_trv ? wr_on : ~vex));
    if (ldw_v) begin wi = ldw_i; wd = ldw_d; end
    else case (st)
      S_IDLE:  begin wi = phys({c_fn[4:1], c_fn[0] & (c_fop != F_CNVSD)}, fr); wd = imm_wd; end
      S_WR2:   begin wi = phys({c_fn[4:1], 1'b1}, fr); wd = {lo3, 29'd0}; end
      S_TW0:   begin wi = phys({c_fn[4:1], 1'b0}, fr); wd = tr_sin; end
      S_TW1:   begin wi = phys({c_fn[4:1], 1'b1}, fr); wd = tr_cos; end
      S_VEC:   begin wi = phys({1'b0, c_fvn, op_trv ? vgot[1:0] : 2'd3}, fr); wd = vres; end
      default: begin wi = phys({c_fn[4:1], c_fn[0] & ~c_pr}, fr); wd = c_pr ? wide[63:32] : du_res; end
    endcase
  end

  // next state
  always_comb begin
    st_n = st;
    case (st)
      S_IDLE: if (start) begin
        if (c_fop == F_CNVSD)           st_n = S_WR2;
        else if (dbl)                   st_n = S_CVA;
        else if (op_fma)                st_n = S_FMA;
        else if (op_ds)                 st_n = S_DS;
        else if (op_ms)                 st_n = S_MS;
        else if (op_vec)                st_n = S_VEC;
        else if (c_fop == F_SCA)        st_n = S_TRG;
      end
      S_CVA: st_n = S_CVT;
      S_CVT: st_n = op_fma ? S_FMA : op_ds ? S_DS : op_ms ? S_MS : S_IDLE;
      S_FMA, S_DS, S_MS: if (du_v) st_n = (!du_ex && c_pr && res_fpr) ? S_WR2 : S_IDLE;
      S_WR2: st_n = S_IDLE;
      S_TRG: if (tr_done) st_n = S_TW0;
      S_TW0: st_n = S_TW1;
      S_TW1: st_n = S_IDLE;
      S_VEC: if (vlast && (!op_trv || wr_on || vex)) st_n = S_IDLE;
      default: st_n = S_IDLE;
    endcase
    ldpend_n = ldpend;
    if (ld_v) ldpend_n = 1'b0;
    if (start && c_fop == F_LD) ldpend_n = ~ld_v;
    if (flush) ldpend_n = 1'b0;
  end

  always_ff @(posedge clk) begin
    t_we <= 1'b0; lv <= 1'b0;
    ldw_v <= ld_v & ~rst; ldw_i <= phys(ld_fn, fr); ldw_d <= ld_data;
    if (exc_ack) exc_v <= 1'b0;
    busy_q  <= ~rst & ((st_n != S_IDLE) | go | ldpend_n | ld_v);
    tpend_q <= ~rst & go & (g_fop == F_CMPEQ || g_fop == F_CMPGT);
    // sequencer reads: the first one is set up while the micro-op is in E
    if (go) begin sq_sel <= 1'b1; sq_ri <= vidx(g_fop == F_TRV, g_fvn, g_fvm, 5'd0); end
    else sq_sel <= 1'b0;
    if (rst) begin
      ser_q <= 1'b0; fr <= 1'b0; sz <= 1'b0; pr <= 1'b0; dn <= 1'b1; cause <= 6'd0; enable <= 5'd0; flagr <= 5'd0; rm <= 2'b01;
      st <= S_IDLE; ldpend <= 1'b0; exc_v <= 1'b0; rd_act <= 1'b0; sq_sel <= 1'b0; rs2 <= 1'b0;
    end else begin
      st <= st_n; ldpend <= ldpend_n;
      // ---- control register writes
      // FPUL: the selects are formed from registered state with as few terms as possible (start: one AND of registers)
      if (fpul_wr)  fpul <= cw_data;
      if (start & ((c_fop == F_LDS) | ((c_fop == F_CNVDS) & ~dbl))) fpul <= qr[1];
      if (du_v & ~du_ex & (c_fop == F_FTRC)) fpul <= du_res;
      if ((st == S_CVT) & (c_fop == F_CNVDS) & ~(c_cf[FE] | (|(c_cf[4:0] & enable)))) fpul <= qr[1];
      if (fpscr_wr) begin
        fr <= cw_data[21]; sz <= cw_data[20]; pr <= cw_data[19]; dn <= cw_data[18]; cause <= cw_data[17:12];
        enable <= cw_data[11:7]; flagr <= cw_data[6:2]; rm <= cw_data[1:0];
        ser_q <= ~cw_data[18] | (|cw_data[11:7]);
      end
      if (st == S_CVA) c_cf <= cvcf;                 // the conversion flags (PR = 1)
      // ---- start
      if (start) begin
        c_pr <= pr; c_cf <= 6'd0;
        vgot <= 3'd0; facc <= 6'd0; wr_on <= ~ser_q;
        case (c_fop)
          F_RCHG: fr <= ~fr;
          F_SCHG: sz <= ~sz;
          F_CNVSD: lo3 <= wfpul[31:29];
          default: ;
        endcase
      end
      if (rs1_done) rs2 <= 1'b1;
      else if ((st == S_DS) & ds_ov & rs2) rs2 <= 1'b0;
      // ---- scalar results
      if (dv) begin
        cause <= dfl; flagr <= flagr | dfl[4:0];
        if (cur_ex) exc_v <= 1'b1;
        else begin
          if (op_cmp) begin t_we <= 1'b1; t_val <= cmp_tr; end
          lo3 <= wide[31:29];
        end
      end
      // ---- inner products: reads, then the results (FTRV with exceptions possible: a first pass without writes)
      if ((start && op_vec) || (st == S_VEC && rd_act)) begin
        logic [4:0] p;
        p = start ? 5'd0 : pc;
        lv <= vvalid(op_trv, p); lch <= vchain(p);
        if (p == vlast_p(op_trv)) rd_act <= 1'b0;
        else begin rd_act <= 1'b1; sq_sel <= 1'b1; sq_ri <= vidx(op_trv, c_fvn, c_fvm, p + 5'd1); pc <= p + 5'd1; end
      end
      if (vres_v) begin
        facc <= facc_n; vgot <= vgot + 3'd1;
        if (vlast) begin
          cause <= facc_n; flagr <= flagr | facc_n[4:0];
          if (!(op_trv && wr_on) && vex) exc_v <= 1'b1;
          else if (op_trv && !wr_on) begin                                   // no exception: run again, writing
            wr_on <= 1'b1; vgot <= 3'd0; facc <= 6'd0; pc <= 5'd0; rd_act <= 1'b1;
            sq_sel <= 1'b1; sq_ri <= vidx(1'b1, c_fvn, c_fvm, 5'd0);
          end
        end
      end
    end
  end
  // the rerun of FTRV: the first read happens in the cycle after the restart (st == S_VEC, rd_act, pc = 0)

`ifndef SYNTHESIS
  always_ff @(posedge clk) if (!rst && ldw_v && (start || st != S_IDLE) && we && wi != ldw_i)
    $display("sh4_fpu: load write collides with an FPU write");
`endif
endmodule

// one read port of the FPR file: a 32 x 32 MLAB array (written identically in every port)
module sh4_fpu_rfport (
  input  logic        clk,
  input  logic [4:0]  ra,
  output logic [31:0] rd,
  input  logic        we,
  input  logic [4:0]  wi,
  input  logic [31:0] wd
);
  (* ramstyle = "MLAB, no_rw_check" *) logic [31:0] m [0:31];
  always_ff @(posedge clk) if (we) m[wi] <= wd;
  assign rd = m[ra];
endmodule
