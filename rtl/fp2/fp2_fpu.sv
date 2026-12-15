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
// SH-4 FPU controller: 32 single-precision registers in two banks (FPR file in MLAB), FPSCR, FPUL, and the
// sequencing of the arithmetic units (sh4_fpu_fma / _divsqrt / _misc / _dot, sh4_fpu_cmp).
//
// Overlap (docs/cpu-perf.md): quick operations (FMOV loads / stores / moves, FNEG FABS FLDI FLDS FSTS) and the pipelined ones (FADD FSUB FMUL
// FMAC FLOAT FTRC, single precision, no exception possible) issue back to back as long as the FPRs and FPUL they touch are not written by an
// operation still in flight (scoreboard 'pend') and the write port is free in the clock their result lands (calendar 'cal').  Every other FP
// operation is exclusive: it waits for an idle FPU and blocks younger FP instructions until it is done, as before.  The integer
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
module fp2_fpu #(
  parameter bit FIPR_SER = 1'b1     // 1: FIPR / FTRV run serially on the FMA unit (no dot-product unit)
) (
  input  logic        clk,
  input  logic        rst,
  input  logic        flush,          // exception taken: forget a load that will never arrive
  // the FP-class micro-op in the E stage (fields are valid whenever it is there); 'go' once, when it advances
  input  logic        go,
  input  logic        go2,               // a copy of go for the decode of the starts
  input  logic [4:0]  g_fop,
  input  logic [4:0]  g_fn,
  input  logic [4:0]  g_fm,
  input  logic [1:0]  g_fvn,
  input  logic [1:0]  g_fvm,
  input  logic [31:0] g_pc,
  input  logic        kill,           // the micro-op in E is being flushed (exception, replay): ignore this cycle's 'go'
  input  logic [1:0]  g_cls, g_kind, g_fmaop,   // the micro-op in E: class (0 exclusive, 1 quick, 2 pipelined), unit (1 FMA, 2 FLOAT / FTRC), FMA operation: registered at issue
  input  logic        g_ftrc,
  input  logic        g_x, g_xc, g_xm,       // (g_x: the clock enable of qr; g_xc, g_xm: copies of it for the other operand registers)
  input  logic        g_sf, g_sm,   // registered at issue: exclusive FP micro-op in E (qr holds), pipelined FMA-unit op, pipelined FLOAT / FTRC op
  input  logic        g_ov,              // registered at issue: FP load / FLDI0 / FLDI1 in E (sh4_pkg ibe_t f_ov)
  output logic        pser_o,         // arithmetic cannot overlap (PR = 1 or exceptions possible): the issue stage decides the class with it
  input  logic        kill_rp,        // ... a cache-miss replay (kill is an exception or a replay): the load that missed is the micro-op that was issued three clocks ago
  // the FP-class micro-op in the issue stage (decided at decode, sh4_pkg::fp_class / fp_flags) and the hazard it sees
  input  logic [4:0]  i_fop,          // the op of the issue register (registered decodes of it are the decodes of g_fop one clock later)
  input  logic        i_cq, i_cp, i_cx, i_cd, i_cb,   // (i_cb: a divide / square root that runs in the background: PR = 0, no exception possible)
  //   // its class (one-hot: quick, pipelined, exclusive (classes 3 and 5), drain), decided when it was put in the issue register
  input  logic        i_ov,           // ... it is an FP load / FLDI0 / FLDI1 (reads no register, writes one) ...
  input  logic [1:0]  i_vx,           // ... or a FIPR / FTRV: {FTRV, either}, with its vector numbers
  input  logic [1:0]  i_fvn, i_fvm,
  input  logic        i_wn, i_wu, i_uf,          // it writes FRn / FPUL, it reads or writes FPUL
  input  logic [3:0]  i_wsh,             // its write slot, one-hot: 1, 2, 3 (FMA) or 4 (FLOAT / FTRC)
  input  logic [15:0] i_hm,              // its register hazard mask: FRn / FRm / FR0 as it reads or writes them (bank-insensitive: bit k = FR[k] or XF[k])
  input  logic [4:0]  i_fn, i_fm,
  input  logic        i_iss,          // it issues now
  output logic        hz,             // ... and cannot yet
  output logic [3:0]  dbg_hz,         // observation: why (an exclusive operation in flight, waiting to drain, register / FPUL hazard, write slot)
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
  output logic        fpul_busy,      // FPUL may still change: a write is pending or in flight, an exclusive operation runs, an operation was issued in the last clocks
  output logic        tpend,
  output logic        t_we,
  output logic        t_val,
  output logic        ser_needed,     // exceptions are possible: the issue logic serialises
  output logic        exc_v,
  output logic [31:0] exc_pc,
  input  logic        exc_ack,
  output logic [10:0] dbg_f,             // observation: {state, op, second pass of FSRRA, a load pending}
  output logic [87:0] dbg_xf             // observation (tied to 0): at the first FPU exception {DN, cause, enable, flags, op}, the FMA unit's operands A, B and its op
);
  (* dont_merge, preserve *) logic [5:0] rstv = {6{1'b1}}; always_ff @(posedge clk) rstv <= {6{rst}};      // bu2_rstsplit.py: 6 private copies of the reset for the uses of this module (fan-out)
  import sh4_pkg::*;
  import sh4_fp_pkg::*;
  `include "fp2_funcs.svh"
  import fp2_pkg::*;
  // the units' resets: registers of their own (the reset net of the whole design has hundreds of loads)
  (* dont_merge, preserve *) logic rst_fma, rst_u; always_ff @(posedge clk) begin rst_fma <= rstv[0]; rst_u <= rstv[0]; end
  localparam int CD = FMA_CD;         // cycles between two steps of a serial inner product (fp2_fma: FMA_CD)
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
  logic        fu_we;                                                           // FPUL's write (registered stage)
  logic        xw_we; logic [4:0] xw_wi; logic [31:0] xw_wd;                  // the exclusive operations' write, one register stage before the port
  logic        wr_we; logic [4:0] wr_wi; logic [31:0] wr_wd;                  // the write port, registered (the sources are muxed in the clock before: 200 MHz)
  always_ff @(posedge clk) begin wr_we <= we & ~rstv[0]; wr_wi <= wi; wr_wd <= wd; end
  genvar gi;
  generate for (gi = 0; gi < 4; gi++) begin : g_rd
    fp2_rfport p (.clk, .ra(ra_s[gi]), .rd(q[gi]), .we(wr_we), .wi(wr_wi), .wd(wr_wd));
  end endgenerate

  // ------------------------------------------------------------ sequencing state
  typedef enum logic [3:0] {S_IDLE, S_CVT, S_FMA, S_DS, S_MS, S_WR2, S_VEC, S_CVA, S_TRG, S_TW0, S_TW1, S_RES, S_CMP, S_CVB, S_WH, S_RES2} st_t;
  st_t st, st_n;
  logic [15:0] oh;                                   // the state, one-hot, registered from st_n (the decodes of st were slow, with a large fanout)
  logic [4:0]  c_fop, c_fn; logic [1:0] c_fvn, c_fvm; logic [31:0] c_pc;     // the micro-op (captured in E)
  logic        v_trv; logic [1:0] v_fvn, v_fvm;                                       // the FIPR / FTRV that is running (captured in E: a load or FLDI behind it passes through E meanwhile and overwrites c_*)
  logic        c_pr; logic [5:0] c_cf;                                         // PR at the start; conversion flags
  logic [2:0]  lo3;                                                            // low word of a widened result: {f[2:0], 29'd0}
  logic        go_r, kill_r, start;                                           // start: an exclusive operation starts (the others: start_p, start_q)
  logic        c_imm, c_mac, c_ftrc, c_fl; logic [1:0] c_fmaop; logic [31:0] imm_wd;   // decoded in E (registered selects)
  logic [1:0]  c_cls;                                                          // class in E: 0 exclusive, 1 quick, 2 pipelined
  logic [63:0] wide, wfpul;                                                   // widened results (s2d)
  (* preserve, dont_merge *) logic pr_cm;                                                  // a copy of PR for the operand selects above (the fan-out of pr)
  (* preserve *) logic [31:0] cm_al, cm_bh, cm_bl;                      // the double compare's operand halves, selected by PR when the registers are loaded
  logic [31:0] qr [4];                    // the operands the issue stage read: registered every clock, held in E and the start cycle of an exclusive operation; the sequencer's reads
  logic        sq_sel; logic [19:0] sq_ri;
  logic        ldw_v; logic [4:0] ldw_i; logic [31:0] ldw_d;
  logic        tpend_q;
  logic        t_we_x, t_val_x, tw_p, tw_p0, tw_p1, tv_p;               // T written by an exclusive FCMP (at its start) / by a pipelined one (the clock after E: its compare is done in E)
  assign t_we  = t_we_x | (tw_p & ~kill_r);
  assign t_val = tw_p ? tv_p : t_val_x;
  // class of the micro-op in E (the same decision as the issue stage's: sh4_pkg::fp_class, with PR / exceptions making arithmetic exclusive)
  logic        pser;                                                          // arithmetic cannot overlap: PR = 1 or exceptions possible
  assign pser = pr | ser_q;
  assign pser_o = pser;
  logic fz_ef, fz_ez; always_ff @(posedge clk) begin fz_ef <= (fpul[30:23] == 8'hFF); fz_ez <= (fpul[30:23] == 8'd0); end       // (the exponent classes of FPUL as registers: the widening below is one LUT level behind them)
  always_ff @(posedge clk) imm_wd <= fz_ez ? {fpul[31], 31'd0} : {fpul[31], fz_ef ? 11'h7FF : {fpul[30], ~fpul[30], ~fpul[30], ~fpul[30], fpul[29:23]}, fpul[22:3]};      // FCNVSD FPUL,DRn: high word (s2d: the exponent + 896)
  always_ff @(posedge clk) begin
    go_r <= go & ~rstv[0]; kill_r <= kill;
    if (go) begin
      c_fop <= g_fop; c_fn <= g_fn; c_fvn <= g_fvn; c_fvm <= g_fvm; c_pc <= g_pc; c_cls <= g_cls;
      c_mac <= (g_fop == F_MAC); c_ftrc <= (g_fop == F_FTRC); c_fl <= (g_fop == F_FLOAT);
`ifdef FPUSHARE_FTRC
      c_fmaop <= (g_fop == F_ADD || g_fop == F_FTRC) ? 2'd0 : (g_fop == F_SUB) ? 2'd1 : (g_fop == F_MUL) ? 2'd2 : 2'd3;   // (FTRC: x * 1.0 + 2^31)
`else
      c_fmaop <= (g_fop == F_ADD) ? 2'd0 : (g_fop == F_SUB) ? 2'd1 : (g_fop == F_MUL) ? 2'd2 : 2'd3;
`endif
      c_imm <= (g_fop == F_CNVSD);
      if (g_fop == F_IPR || g_fop == F_TRV) begin v_trv <= (g_fop == F_TRV); v_fvn <= g_fvn; v_fvm <= g_fvm; end
    end
  end
  // the start state of the operation in E and the state after the operand conversion, decided in the clock it goes to E (from the issue register's op and PR), so that the next-state logic is a mux of registers
  st_t c_t, c_u; logic c_resf; logic c_sca, c_srra, c_sqrtf, c_cnvds, c_cnvsd, c_rchg, c_schg;   // (decodes of c_fop, registered when the micro-op goes to E)
  logic p_dbl, p_fmu, p_ds, p_ms, p_vec;
  always_comb begin
    p_dbl = pr && (i_fop == F_ADD || i_fop == F_SUB || i_fop == F_MUL || i_fop == F_DIV || i_fop == F_SQRT || i_fop == F_FTRC || i_fop == F_CNVDS);
    p_fmu = (i_fop == F_ADD || i_fop == F_SUB || i_fop == F_MUL || i_fop == F_MAC);
`ifdef FPUSHARE_FTRC
    p_fmu = p_fmu | (i_fop == F_FTRC);
`endif
    p_ds  = (i_fop == F_DIV || i_fop == F_SQRT || i_fop == F_SRRA);
    p_ms  = (i_fop == F_FLOAT || i_fop == F_FTRC);
    p_vec = (i_fop == F_IPR) || (i_fop == F_TRV);
  end
  always_ff @(posedge clk) begin
    pd_c_t <= (i_fop == F_CMPEQ || i_fop == F_CMPGT) ? S_CMP : (i_fop == F_CNVSD) ? S_WR2 : p_dbl ? S_CVA : p_fmu ? S_FMA : p_ds ? S_DS : p_ms ? S_MS : p_vec ? S_VEC : (i_fop == F_SCA) ? S_TRG : S_IDLE;
    pd_c_u <= p_fmu ? S_FMA : p_ds ? S_DS : p_ms ? S_MS : S_IDLE;
    pd_c_toh <= 16'd1 << ((i_fop == F_CMPEQ || i_fop == F_CMPGT) ? S_CMP : (i_fop == F_CNVSD) ? S_WR2 : p_dbl ? S_CVA : p_fmu ? S_FMA : p_ds ? S_DS : p_ms ? S_MS : p_vec ? S_VEC : (i_fop == F_SCA) ? S_TRG : S_IDLE);
    pd_c_uoh <= 16'd1 << (p_fmu ? S_FMA : p_ds ? S_DS : p_ms ? S_MS : S_IDLE);
    pd_c_sca <= (i_fop == F_SCA); pd_c_srra <= (i_fop == F_SRRA); pd_c_sqrtf <= (i_fop == F_SQRT); pd_c_cnvds <= (i_fop == F_CNVDS); pd_c_cnvsd <= (i_fop == F_CNVSD); pd_c_rchg <= (i_fop == F_RCHG); pd_c_schg <= (i_fop == F_SCHG);
    pd_c_resf <= (i_fop == F_ADD || i_fop == F_SUB || i_fop == F_MUL || i_fop == F_MAC) | p_ds | (i_fop == F_FLOAT);
  end
  st_t pd_c_t, pd_c_u; logic [15:0] pd_c_toh, pd_c_uoh; logic pd_c_resf, pd_c_sca, pd_c_srra, pd_c_sqrtf, pd_c_cnvds, pd_c_cnvsd, pd_c_rchg, pd_c_schg;
  always_ff @(posedge clk) if (go) begin c_cnvds <= pd_c_cnvds; c_cnvsd <= pd_c_cnvsd; c_rchg <= pd_c_rchg; c_resf <= pd_c_resf; c_sca <= pd_c_sca; c_schg <= pd_c_schg; c_sqrtf <= pd_c_sqrtf; c_srra <= pd_c_srra; c_t <= pd_c_t; c_toh <= pd_c_toh; c_u <= pd_c_u; c_uoh <= pd_c_uoh; end
  logic g_isx, g_isp, g_isq, g_fmaop_v, g_msop_v, g_bdv;
  logic g_isb;
  assign g_isx = (g_cls == 2'd0);  assign g_isp = (g_cls == 2'd2);  assign g_isq = (g_cls == 2'd1);  assign g_isb = (g_cls == 2'd3);
  assign g_bdv = (g_fop == F_DIV || g_fop == F_SQRT) & ~pser;                  // a background divide / square root in E
  assign g_fmaop_v = (g_kind == 2'd1);
  assign g_msop_v  = (g_kind == 2'd2);
  logic c_x, c_p, c_q;
  assign c_x = (c_cls == 2'd0);  assign c_p = (c_cls == 2'd2);  assign c_q = (c_cls == 2'd1);
  logic start_c, start_q;                                                      // start_c: FCMP (pipelined: no unit), start_q: FRCHG / FSCHG
  logic go_pf, go_pm;                                                          // a pipelined FMA-class / FLOAT-class operation starts in E (a flush in the same clock stops it)
  // the start of an exclusive operation: registers, formed in E (the issue protocol guarantees the state is idle: xb)
  logic st_f, st_d, st_m, st_vec, st_sca, st_imm, st_cd0; logic [15:0] start_oh;
  wire  st_pre = go2 & ~kill & (g_isx | g_isb) & ~rstv[0];
  always_ff @(posedge clk) begin
    start <= st_pre;  start_oh <= {15{st_pre}} & pd_c_toh;
    st_f <= st_pre & ~pd_dbl & pd_op_fmu;  st_d <= st_pre & ~pd_dbl & pd_op_ds;  st_m <= st_pre & ~pd_dbl & pd_op_ms;
    st_vec <= st_pre & pd_op_vec;  st_sca <= st_pre & pd_c_sca;  st_imm <= st_pre & pd_c_cnvsd;  st_cd0 <= st_pre & pd_c_cnvds & ~pd_dbl;
  end
  assign start_q = go_r & ~kill_r & c_q;
  assign go_pf   = go & g_sf;                                     // (a flush in this clock is applied to the tag one clock later: the unit's result is then ignored)
  assign go_pm   = go & g_sm;
  assign dbg_f   = {st, c_fop, rs2, 1'b0};
  assign dbg_xf = 88'd0;
  assign tpend   = tpend_q;
  assign st_data = qr[0];
  assign exc_pc  = c_pc;

  // the read addresses are registers: formed a clock ahead from the issue register (stable for a clock before an issue: the adapter's d2_old) and the sequencer's next value (tsel / tri_r, set beside sq_sel / sq_ri)
  logic [4:0] ra_r [4]; (* dont_merge *) logic [4:0] ra_s [4][2];      // ra_s: the read address of every port in two copies (one per half word of the data: the address register of an MLAB drives 32 cells otherwise)
  always_comb for (int i = 0; i < 4; i++) ra[i] = ra_r[i];
  // (the sequencer's read: its address is a register (sq_sel / sq_ri) and reaches ra_r one clock later than the old combinational path: the unit start of the read is delayed by a clock (lv2 / lchq2))

  // ------------------------------------------------------------ operation classes
  logic op_fma, op_ds, op_ms, op_cmp, op_vec, op_trv, dbl, op_fmu;             // op_fmu: runs on the FMA unit
  logic m_op_fma, m_op_ds, m_op_ms, m_op_cmp, m_op_vec, m_op_trv, m_dbl, m_op_fmu; logic pd_op_fma, pd_op_ds, pd_op_ms, pd_op_cmp, pd_op_vec, pd_op_trv, pd_dbl, pd_op_fmu;
  always_comb begin
    m_op_fma = (i_fop == F_ADD || i_fop == F_SUB || i_fop == F_MUL || i_fop == F_MAC);
    m_op_ds  = (i_fop == F_DIV || i_fop == F_SQRT || i_fop == F_SRRA);
`ifdef FPUSHARE_FLOAT
    m_op_fma = m_op_fma | (i_fop == F_FLOAT);                                        // FLOAT is an operation of the FMA unit (sh4_fpu_fma in_fl)
`ifdef FPUSHARE_FTRC
    m_op_ms  = 1'b0;                                                               // ... and so is FTRC (in_ft; it writes FPUL, not an FPR: m_op_fma stays the FPR-writing operations)
`else
    m_op_ms  = (i_fop == F_FTRC);
`endif
`else
    m_op_ms  = (i_fop == F_FLOAT || i_fop == F_FTRC);
`endif
    m_op_cmp = (i_fop == F_CMPEQ || i_fop == F_CMPGT);
    m_op_fmu = m_op_fma;
`ifdef FPUSHARE_FTRC
    m_op_fmu = m_op_fma | (i_fop == F_FTRC);
`endif
    m_op_trv = (i_fop == F_TRV);
    m_op_vec = (i_fop == F_IPR) || m_op_trv;
    m_dbl  = pr && (i_fop == F_ADD || i_fop == F_SUB || i_fop == F_MUL || i_fop == F_DIV || i_fop == F_SQRT ||
                    i_fop == F_FTRC || i_fop == F_CNVDS);                       // operands converted first
  end
  always_ff @(posedge clk) begin pd_op_fma <= m_op_fma; pd_op_ds <= m_op_ds; pd_op_ms <= m_op_ms; pd_op_cmp <= m_op_cmp; pd_op_vec <= m_op_vec; pd_op_trv <= m_op_trv; pd_dbl <= m_dbl; pd_op_fmu <= m_op_fmu; end
  always_ff @(posedge clk) if (go) begin op_fma <= pd_op_fma; op_ds <= pd_op_ds; op_ms <= pd_op_ms; op_cmp <= pd_op_cmp; op_vec <= pd_op_vec; op_trv <= pd_op_trv; dbl <= pd_dbl; op_fmu <= pd_op_fmu; end
  assign start_c = go_r & ~kill_r & c_p & op_cmp;
  logic start_c1;  always_ff @(posedge clk) start_c1 <= start_c & ~rstv[0];
  logic lau;                                                                    // start a scalar unit from qr
  assign lau = (start & ~dbl) | (oh[S_CVT]);
  wire lau_f = st_f | (oh[S_CVT] & op_fmu), lau_d = st_d | (oh[S_CVT] & op_ds), lau_m = st_m | (oh[S_CVT] & op_ms);

  // ------------------------------------------------------------ operand conversion (PR = 1)
  // double -> single is lossy (d2s_l: truncation, no flags), in two register stages from qr (every clock: the values of the start clock are in cv1 in S_CVA,
  // in cvn / cvm in S_CVB, and are copied into qr there)
  logic [31:0] cvn, cvm;
  logic [37:0] cv1n, cv1m;                                      // {e == 7FF, e <= 896, e >= 1151, sign, exponent, top 23 fraction bits}
  function automatic logic [37:0] cv1f(input logic [63:0] d);
    logic [10:0] e; e = d[62:52];
    cv1f = {(e == 11'h7FF), (e <= 11'd896), (e >= 11'd1151), d[63], e, d[51:29]};
  endfunction
  function automatic logic [31:0] cv2f(input logic [37:0] c);
    if (c[37])      cv2f = {c[34], 8'hFF, c[22:0]};
    else if (c[36]) cv2f = {c[34], 31'd0};
    else if (c[35]) cv2f = {c[34], 31'h7F800000};
    else            cv2f = {c[34], ~c[30], c[29:23], c[22:0]};
  endfunction
  always_ff @(posedge clk) begin
    // (no hold: the issue register keeps its fields for two clocks after an issue and nothing else writes the register file while an exclusive operation is in flight, so the read of the next clock gives the same operands)
    for (int i = 0; i < 4; i++) qr[i] <= q[i];
    begin cm_al <= pr_cm ? q[1] : 32'd0; cm_bh <= pr_cm ? q[2] : q[1]; cm_bl <= pr_cm ? q[3] : 32'd0; end                       // (held while an exclusive operation is in E; a flushed one holds it a clock too many: harmless)
    cv1n <= cv1f({qr[0], qr[1]}); cv1m <= cv1f({qr[2], qr[3]});
    cvn <= cv2f(cv1n); cvm <= cv2f(cv1m);
    if (oh[S_CVB]) begin qr[0] <= cvn; qr[1] <= cvm; end
  end

  // ------------------------------------------------------------ units
  // (the inner product's unit starts come from fp2_vseq)
  //          // a unit start in this cycle (the read of the previous one); lchq: the chain code, 0 when there is no start (a register of its own: the FMA's first stage reads it)
  logic        fma_v, fma_ov, fma_ovn, ms_ovn; logic [1:0] fma_op, fma_ch; logic [31:0] fma_res; logic [5:0] fma_fl;
  assign fma_op = c_fmaop;
  // FSCA borrows the FMA unit for its six multiply-adds (sh4_fpu_trig): a * b + c
  logic        tr_v, tr_done; logic [31:0] tr_a, tr_b, tr_c, tr_sin, tr_cos;
  logic        tr_on;                                                          // oh[S_TRG], a register (it selects the FMA's 32-bit operands)
  // (st_n == S_TRG written out: FSCA starts it from IDLE and the state waits there until the unit is done; the next-state chain is deeper)
  always_ff @(posedge clk) tr_on <= ~rstv[0] & (st_sca | (oh[S_TRG] & ~tr_done));
  // the sine / cosine unit's operands are registered once more on their way to the FMA (FSCA is rare: a clock more per step)
  logic tr_vq; logic [31:0] tr_aq, tr_bq, tr_cq;
  always_ff @(posedge clk) begin tr_vq <= tr_v & ~rstv[1]; tr_aq <= tr_a; tr_bq <= tr_b; tr_cq <= tr_c; end
  fp2_fma fma (.clk, .rst(rst_fma), .in_v(fma_v | tr_vq), .in_op(tr_on ? 2'd3 : g_sf ? g_fmaop : fma_op), .in_chain(tr_on ? 2'd0 : fma_ch),
                   .in_a(tr_on ? tr_aq : qr[0]), .in_b(tr_on ? tr_bq : qr[1]), .in_c(tr_on ? tr_cq : qr[2]),
                   .in_rm(rm[0] & ~tr_on), .in_dn(dn),
`ifdef FPUSHARE_FLOAT
                   .in_fl(~tr_on & (g_sf ? g_kind[0] : c_fl)), .in_i(fpul),      // (g_kind: FLOAT, FTRC of a pipelined FMA-unit op)
`ifdef FPUSHARE_FTRC
                   .in_ft(~tr_on & (g_sf ? g_kind[1] : c_ftrc)),
`endif
`endif
                   .out_v(fma_ov), .out_vn(fma_ovn), .out_res(fma_res), .out_flags(fma_fl));       // (FSCA rounds to nearest whatever FPSCR.RM says)
  fp2_trig trg (.clk, .rst(rst_u), .start(st_sca), .angle(fpul[15:0]), .fma_v(tr_v), .fma_a(tr_a), .fma_b(tr_b), .fma_c(tr_c),
                    .fma_ov(fma_ov & tr_on), .fma_res, .done(tr_done), .o_sin(tr_sin), .o_cos(tr_cos));
  logic        ds_ov; logic [31:0] ds_res; logic [5:0] ds_fl;
  // FSRRA FRn = 1 / sqrt(FRn): the unit takes the square root, and when it is back, 1.0 / it (two roundings: within an ulp or two)
  logic        rs2;                                                            // the second pass (the division) has been started
  wire         rs1_done = (oh[S_DS]) & ds_ov & (c_srra) & ~rs2;
  logic        rs1_q;                                                          // (a clock after: the square root's result is held, and the decode of the state stays off the unit's inputs)
  always_ff @(posedge clk) rs1_q <= rs1_done & ~rstv[1];
  fp2_divsqrt dsq (.clk, .rst(rst_u), .in_v(lau_d | rs1_q), .in_sqrt((c_sqrtf) | ((c_srra) & ~rs2)),
                       .in_a(rs1_q ? 32'h3F800000 : qr[0]), .in_b(rs1_q ? ds_res : qr[1]), .in_rm(rm[0]), .in_dn(dn),
                       .busy(), .out_v(ds_ov), .out_res(ds_res), .out_flags(ds_fl));
  logic        ms_ov; logic [31:0] ms_res; logic [5:0] ms_fl;
`ifdef FPUSHARE_FTRC
  assign ms_ov = 1'b0;  assign ms_res = 32'd0;  assign ms_fl = 6'd0;           // (no FLOAT / FTRC unit: both on the FMA unit)
`else
  fp2_misc msc (.clk, .rst(rst_u), .in_v(lau_m | go_pm), .in_op(g_sm ? g_ftrc : c_ftrc), .in_a((g_sm ? g_ftrc : c_ftrc) ? qr[1] : fpul),
                    .in_rm(rm[0]), .out_v(ms_ov), .out_vn(ms_ovn), .out_res(ms_res), .out_flags(ms_fl));
`endif
  logic        cmp_t, cmp_v, cmp_tr, cmp_vr;                                   // FCMP, evaluated in E (qr holds the operands)
  fp2_cmp cmpu (.clk, .dbl(pr), .a({qr[0], cm_al}), .b({cm_bh, cm_bl}), .gt(g_fop == F_CMPGT),
                    .t(cmp_t), .v(cmp_v));
  assign cmp_tr = cmp_t; assign cmp_vr = cmp_v;                           // (formed from the registers of the compare's first stage, valid in the start clock)
  // (the pipelined FCMP's T, tv_p, comes from the same compare: with PR = 0 the operand registers hold {FRn, 0} / {FRm, 0}; the compare's result is valid two clocks after E)
  logic        cmp_t32; assign cmp_t32 = cmp_t;

  // inner products: positions p of the reads (one per cycle, the unit is started in the next cycle)
  //   FIPR_SER = 0: p = 0 (FIPR: FVm) or p = 0..3 (FTRV: row p of XMTRX); the dot unit gets qr and ys (FVn)
  //   FIPR_SER = 1: p = CD * k + r, step k of sum r (r < 1 or 4): port 0 FVn[k] / XF[r + 4k], port 1 FVm[k] / FVn[k]
  logic rr_go;                                                                    // the rerun of an FTRV (exceptions possible: a first pass without writes)
  logic        vres_v; logic [31:0] vres; logic [5:0] vfl;
  logic        vu_v; logic [1:0] vu_ch;
  fp2_vseq #(.CD(CD)) vseq (.clk, .rst(rst_u), .go(st_vec | rr_go), .trv(v_trv), .fvn(v_fvn), .fvm(v_fvm), .sel(sq_sel), .ri(sq_ri), .uv(vu_v), .uch(vu_ch));
  assign fma_v  = lau_f | vu_v | go_pf;
  assign fma_ch = vu_ch;
  assign vres_v = (oh[S_VEC]) & fma_ov; assign vres = fma_res; assign vfl = fma_fl;

  // ------------------------------------------------------------ results
  // unit results (FMA, divide / square root, FLOAT / FTRC)
  logic        du_v;
  // a background divide / square root (class 5, PR = 0, no exception possible): younger operations go through E meanwhile (c_fop, c_fn change),
  // so its destination is kept (bg_wi); its result takes the register file's port in a clock no other result does (bg_col: a load, a quick or a
  // pipelined result, a pipelined FCMP's flags), held by the unit until then (ds_hold); its scoreboard entry falls with the write
  logic        bg_v, bg_rdy, bg_wq, bg_cap, ds_hold, bg_col; logic [4:0] bg_wi; logic [31:0] bg_res; logic [5:0] bg_fl;
  logic        xv, xv_trv;  logic [1:0] xv_gn, xv_gm;  logic [4:0] xv_age;                    // a FIPR / FTRV in flight (FPU_OV): its vector numbers, the clocks since it issued
  assign bg_col = 1'b0;     // (p_mv also to FPUL: the port's mux takes the pipelined branch for it)
  // every result with flags: the units, FCMP (at the start), FCNVDS (at the start, or after the conversion): an AND-OR of the (one-hot) state with the units' registers
  logic        dv; logic [31:0] dres; logic [5:0] dfl;
  wire         s_f = oh[S_FMA], s_d = oh[S_DS], s_m = oh[S_MS], s_cv = oh[S_CVT] & c_cnvds, s_q = s_cv | st_cd0, s_c = oh[S_CMP] | start_c1;
  always_comb begin
    du_v = (s_f & fma_ov) | (s_d & ds_ov & ~(c_srra & ~rs2)) | (s_m & ms_ov);
    dv   = (du_v & ~(s_d & bg_v)) | s_q | s_c;                                  // (a background divide's result does not go through the exclusive operations' result stages)
    dres = ({32{s_f}} & fma_res) | ({32{s_d}} & ds_res) | ({32{s_m}} & ms_res) | ({32{s_q}} & qr[1]);          // (FCNVDS DRm,FPUL: the converted DRm / FRm)
    dfl  = ({6{s_f}} & (fma_fl | c_cf)) | ({6{s_d}} & (ds_fl | c_cf)) | ({6{s_m}} & (ms_fl | c_cf)) | ({6{s_cv}} & c_cf) | ({6{s_c}} & {1'b0, cmp_vr, 4'd0});   // (the compare has two register stages: its flags are valid in the second clock after E)
  end
  // the results of the exclusive operations pass through a register stage (rx: the result of a scalar unit or an immediate result, vq: the result of a step of an inner product) before they are consumed
  // (stage 1: rx_*, the flags; stage 2: rx2_*, with the exception decision: the state machine waits a clock in S_RES2 for it)
  logic        rx_v, rx_t, rx2_v, rx2_ex, rx2_t; logic [31:0] rx_res, rx2_res; logic [5:0] rx_fl; logic rx2_e0, rx2_eF;       // (rx2_e0 / rx2_eF: the exponent of rx2_res is 0 / 255, decided a stage earlier for the widening)
  always_ff @(posedge clk) begin
    rx_v <= dv & ~rstv[1]; rx_res <= dres; rx_fl <= dfl; rx_t <= cmp_tr;
    rx2_v <= rx_v & ~rstv[1]; rx2_res <= rx_res; rx2_e0 <= (rx_res[30:23] == 8'd0); rx2_eF <= (rx_res[30:23] == 8'hFF); rx2_t <= rx_t; rx2_ex <= rx_fl[FE] | (|(rx_fl[4:0] & enable));
  end
  logic        vq_v; logic [31:0] vq_res; logic [5:0] vq_fl;
  always_ff @(posedge clk) begin vq_v <= vres_v & ~rstv[1]; vq_res <= vres; vq_fl <= vfl; end
  logic [2:0] vgot; logic [5:0] facc, facc_n; logic vlast, vex, wr_on;
  assign facc_n = facc | vq_fl;
  assign vlast  = vq_v & (vgot == (v_trv ? 3'd3 : 3'd0));
  logic vq_vex; wire [5:0] facc_pre = facc | (vq_v ? vq_fl : 6'd0) | vfl;     // (the accumulated flags including this step, tested against the enables one stage earlier)
  always_ff @(posedge clk) vq_vex <= facc_pre[FE] | (|(facc_pre[4:0] & enable));
  assign vex    = vq_vex;
  logic res_fpr;                                                                // the result goes to FRn / DRn
  assign res_fpr = c_resf;

  function automatic logic [63:0] s2d_f(input logic [31:0] x, input logic e0, input logic eF);     // s2d with the exponent class given
    logic [10:0] ed; ed = {3'b000, x[30:23]} + 11'd896;
    if (eF) s2d_f = {x[31], 11'h7FF, x[22:0], 29'd0};
    else if (e0) s2d_f = {x[31], 63'd0};
    else s2d_f = {x[31], ed, x[22:0], 29'd0};
  endfunction
  logic [63:0] wide_r;  always_ff @(posedge clk) wide_r <= s2d_f(rx2_res, rx2_e0, rx2_eF);          // (a PR = 1 result is written in two clocks after the result stage, the high word first)
  assign wide  = s2d_f(rx2_res, rx2_e0, rx2_eF);
  assign wfpul = s2d(fpul);

  // ------------------------------------------------------------ overlap: scoreboard, write calendar, quick operations, pipelined results
  // The issue stage's view (class from sh4_pkg::fp_class; PR = 1 or exceptions possible make arithmetic exclusive).
  logic [4:0] i_phn, i_phm, i_ph0;
  assign i_phn = phys(i_fn, fr);  assign i_phm = phys(i_fm, fr);  assign i_ph0 = phys(5'd0, fr);
  logic i_isq, i_isp, i_isx, i_isb;
  // (the class decodes are registers: the micro-op is in the issue register a clock before it can issue (the adapter's d2_old), PR / exceptions-enable change well before)
  always_ff @(posedge clk) begin i_isq <= i_cq; i_isp <= i_cp & ~pser; i_isx <= i_cx | (i_cp & pser); i_isb <= i_cb; end
  logic bg_iss_q;                                  // one clock without issue after it: qr holds its operands for the start (the next micro-op in E would read them)
  logic [31:0] pend;                      // FPRs with a write in flight (set at issue, cleared when the write lands)
  logic        pend_u;                    // FPUL has a write in flight (LDS, FLDS: lands at issue + 2; FTRC: issue + 5)
  logic [FMA_LAT+1:0] cal;                       // cal[k]: the FPR write port is used k clocks from now (reserved at issue)
  logic        xb;                        // an exclusive operation has issued and is not done
  logic        hz_r, idle_all, x_fin;
  // The issue decision is three registers (hz_rq: the scoreboard look-up, hz_q1 / hz_q2: everything else), formed from the issue register one clock after it was loaded (d2_old); the state they look at is one clock old:
  // conservative, or exact where the calendar's index is advanced by one.  Nothing issues in the three clocks after an issue (the issue register is reloaded no earlier than that: two-phase hand-off), which is the
  // time the issue's effects (scoreboard: iss_r, pc16) need to reach the registers.
  logic hz_ra, hz_rb, hz_q1, hz_q2, iss_r;
  logic [15:0] pc16;                                                            // the scoreboard folded to the two banks' common register numbers (one clock late)
  always_ff @(posedge clk) pc16 <= pend[15:0] | pend[31:16];
  wire c_q_ = i_cq, c_p_ = i_cp & ~pser, c_x_ = i_cx | (i_cp & pser), c_d_ = i_cd | i_cb;      // (a background divide waits for an idle FPU like an exclusive operation, but does not block the ones behind it)
  wire hz_cn = (i_wsh[0] & cal[4]) | (i_wsh[1] & cal[3]) | (i_wsh[3] & cal[MISC_LAT+2]);   // the clock this result would land in is taken (the calendar one clock on)
  always_ff @(posedge clk) begin
    hz_ra  <= |(pc16[7:0] & i_hm[7:0]);  hz_rb <= |(pc16[15:8] & i_hm[15:8]);
    hz_q1  <= (xb | ((c_x_ | c_d_) & ~idle_all)) & ~rstv[1];
    hz_q2  <= ((c_q_ | c_p_) & ((i_uf & pend_u) | hz_cn)) & ~rstv[1];
  end
  // (|pend as a register, conservative by one clock: the OR of this clock's entries plus the one issued; an entry that ends shows one clock longer.
  // Only the exclusive operations look at it (they may start one clock late); the 32-input OR is off the issue decision's path and has no late input.)
  logic pnz_a, pnz_b; wire pend_nz = pnz_a | pnz_b;
  assign idle_all = ~pend_nz & ~pend_u;
  logic ov_pass;                                    // an exclusive FIPR / FTRV is in flight and this instruction may pass it (below)
  // the operation issued two clocks ago (a quick / pipelined one: the issue register is refilled in the clock after an issue): its destination is not yet in the scoreboard (pend -> pc16 take two clocks): a mask of its own
  logic [15:0] wm_h; logic hz_wa, hz_wb;
  always_ff @(posedge clk) begin wm_h <= {16{iss_r}} & (p_set_c[15:0] | p_set_c[31:16]); hz_wa <= |(wm_h[7:0] & i_hm[7:0]); hz_wb <= |(wm_h[15:8] & i_hm[15:8]); end
  assign hz = hz_q1 | hz_q2 | hz_ra | hz_rb | hz_wa | hz_wb;
  assign dbg_hz = 4'd0;
  assign x_fin = ~go & ~go_r & oh[S_IDLE] & ~wr_we & ~xw_we & ~fu_we & ~ldw_v & ~qw_v & ~rx_v & ~rx2_v & ~vq_v;          // (the next state: the exclusive operation is done in the clock its last state is left)
  logic i_fire, i_tag;
  assign i_fire = i_iss;                  // (the flush inputs are not used by the 200 MHz coprocessor: its commands are in program order, nothing is flushed)
  // the bookkeeping of an issue (scoreboard, calendar, exclusive flag) happens in the clock after it (iss_r): the issue register still holds the operation then, and the next one cannot issue for two clocks
  always_ff @(posedge clk) iss_r <= i_iss & ~rstv[2];
  assign i_tag  = iss_r & (i_isq | i_isp | i_isb);
`ifdef FPUOV
  // FPU_OV: a FIPR / FTRV runs alone in the FPU for 23 / 26 clocks, and the loads and FLDIs that follow it (the next vertex's coordinates, the 1.0 of the next
  // divide) wait for it for nothing: they read no register, and their write lands in the first clocks (issue + 2 / 3) while the sequencer writes its results only
  // from the 21st clock on (measured: xv_age 21 for a FIPR, 21 - 24 for a FTRV; xv_age counts the clocks since the vector operation issued; OVW keeps the write well before that). They must not write a register the
  // vector operation still reads or will write (its FVn, for FIPR also FVm; the other bank is the matrix) and the FPU must not be in the exceptions-enabled mode.
  localparam int OVW = 8;
  wire ov_pass_q = i_ov & xv & ~ser_q & (xv_age <= 5'(OVW)) &
                   ~((i_phn[4] ^ fr) | (i_phn[3:2] == xv_gn) | (~xv_trv & (i_phn[3:2] == xv_gm)));
  assign ov_pass = (FIPR_SER != 0) & ov_pass_q;                       // (with the dot-product unit the first write comes at the 12th clock: not measured, not used)
  always_ff @(posedge clk) begin
    if (rstv[2]) begin xv <= 1'b0; xv_age <= 5'd0; end
    else if (i_fire & i_isx & i_vx[0]) begin xv <= 1'b1; xv_trv <= i_vx[1]; xv_gn <= i_fvn; xv_gm <= i_fvm; xv_age <= 5'd0; end
    else begin
      if (x_fin) xv <= 1'b0;
      if (xv_age != 5'd31) xv_age <= xv_age + 5'd1;
    end
  end
`ifdef VERILATOR
  // the sequencer's writes (S_VEC) never share a clock with a load / quick write landing behind it
  always_ff @(posedge clk) if (!rstv[2] && (ldw_v | qw_v) && (vres_v & (v_trv ? wr_on : ~vex))) $error("sh4_fpu: a load / quick write landed in a clock of a FIPR / FTRV result");
`endif
`else
  assign ov_pass = 1'b0;
`endif
  // the three clocks after issue (E, M, W) of an operation with a write in flight: a flush has to take its scoreboard entry away
  logic        s1v, s2v, s3v, s1n, s2n, s3n, s1u, s2u, s3u;  logic [4:0] s1i, s2i, s3i;
  logic [31:0] s1m, s2m, s3m;             // s1i..s3i one-hot with their write flag (s*n), registered: a flush's clear is not behind a decoder
  logic        c1, c2, c3;
  assign c1 = 1'b0;         // in E: flushed, or killed in the issue-to-E step (a mispredicted branch's shadow)
  assign c2 = 1'b0;                 // in M
  assign c3 = 1'b0;              // the load that missed (an exception does not take the older operation in W with it)
  logic [31:0] clr_k; logic clr_ku;
  // the scoreboard's next value with the issue in the last level only: the entries kept (the clears, from registers) and the entry the operation
  // would set (from the issue register's fields) are formed apart (keep), the late issue decision only picks (the issue -> pend was the worst path of
  // the area-technique fits). The issued entry is never cleared in its own clock (its write lands 2 clocks or more later): the order does not matter
  (* keep *) logic [31:0] p_set, p_hold;
  logic [31:0] p_set_c;                         // (registered from the issue register: it is stable for a clock before an issue)
  logic p_cond; always_ff @(posedge clk) begin p_cond <= i_wn & (i_cq | (i_cp & ~pser) | i_cb); p_set_c <= p_cond ? (32'd1 << i_phn) : 32'd0; end   // (two steps: the issue register is stable for two clocks before an issue's bookkeeping)
  assign p_set  = p_set_c;
  logic dw_v, dg_v; logic [4:0] dw_i, dg_i;                                  // the scoreboard entry falls when the (registered) write lands
  always_ff @(posedge clk) begin dw_v <= (ldw_v | qw_v | p_wr) & ~rstv[2]; dw_i <= ldw_v ? ldw_i : qw_v ? qw_i : p_wi; dg_v <= bg_wr & ~rstv[2]; dg_i <= bg_wi;
  end
  assign p_hold = pend & ~({32{dw_v}} & (32'd1 << dw_i)) & ~({32{dg_v}} & (32'd1 << dg_i)) & ~clr_k;    // (the landing write's register: its index is a register, the decode is the last level)
  always_comb begin
    clr_k = 32'd0;
    clr_k = ({32{c1}} & s1m) | ({32{c2}} & s2m) | ({32{c3}} & s3m);
    clr_ku = (c1 & s1u) | (c2 & s2u) | (c3 & s3u);
  end
  // quick results: computed in E and written (FPR) at issue + 2; a load's data lands at issue + 3; FLDS writes FPUL at issue + 2
  logic [31:0] qimm;
  always_comb case (g_fop)
    F_NEG:   qimm = {~qr[0][31], qr[0][30:0]};
    F_ABS:   qimm = {1'b0, qr[0][30:0]};
    F_LDI0:  qimm = 32'd0;
    F_LDI1:  qimm = 32'h3F800000;
    F_STS:   qimm = fpul;
    default: qimm = qr[1];                 // FMOV, FLDS
  endcase
  logic g_qw, g_lds;
  assign g_qw  = go & ~kill & (g_fop == F_MOV || g_fop == F_NEG || g_fop == F_ABS || g_fop == F_LDI0 || g_fop == F_LDI1 || g_fop == F_STS);
  assign g_lds = go & ~kill & (g_fop == F_LDS);
  logic        qw_v, lds_v; logic [4:0] qw_i; logic [31:0] qw_d;
  always_ff @(posedge clk) begin
    qw_v <= g_qw & ~rstv[2];  qw_i <= phys(g_fn, fr);  qw_d <= qimm;
    lds_v <= g_lds & ~rstv[2];
  end
  // pipelined operations: the tag (destination, FTRC) runs beside the operation through the unit (7 stages FMA, 4 stages FLOAT / FTRC)
  logic [FMA_LAT-1:0] ft_v;  logic [4:0] ft_i [FMA_LAT];
`ifdef FPUSHARE_FTRC
  logic [6:0] ft_f;                                                             // FTRC on the FMA unit: the result goes to FPUL
  always_ff @(posedge clk) begin
    ft_f[0] <= g_ftrc;
    for (int k = 1; k < 7; k++) ft_f[k] <= ft_f[k-1];
  end
`endif
  logic [MISC_LAT-1:0] mt_v, mt_f;  logic [4:0] mt_i [MISC_LAT];
  always_ff @(posedge clk) begin
    ft_v[0] <= go_pf & ~rstv[3];  ft_i[0] <= phys(g_fn, fr);
    mt_v[0] <= go_pm & ~rstv[3];  mt_i[0] <= phys(g_fn, fr);  mt_f[0] <= g_ftrc;
    ft_v[1] <= ft_v[0] & ~rstv[3] & ~kill_r;  mt_v[1] <= mt_v[0] & ~rstv[3] & ~kill_r;        // (kill_r: the flush of the clock the operation was in E)
    ft_i[1] <= ft_i[0];  mt_i[1] <= mt_i[0];  mt_f[1] <= mt_f[0];
    for (int k = 2; k < FMA_LAT; k++) begin ft_v[k] <= ft_v[k-1] & ~rstv[3]; ft_i[k] <= ft_i[k-1]; end
    for (int k = 2; k < MISC_LAT; k++) begin mt_v[k] <= mt_v[k-1] & ~rstv[3]; mt_i[k] <= mt_i[k-1]; mt_f[k] <= mt_f[k-1]; end
  end
  logic        p_fv, p_mv, p_wr; logic [4:0] p_wi; logic [31:0] p_wd; logic [5:0] p_fl;
  logic        pw_v; logic [4:0] pw_i;                                          // the writes that can end a scoreboard entry (loads, quick results, pipelined results: not the exclusive operations', which never set one): shallow, no state decode
  // the pipelined results' valid flags are registers of their own (the unit's next valid with the tag one stage before): the write port and the scoreboard see one flop
  (* dont_merge, preserve *) logic p_fv_r, p_mv_r;
  always_ff @(posedge clk) begin p_fv_r <= fma_ovn & ft_v[FMA_LAT-2] & ~rstv[3]; p_mv_r <= ms_ovn & mt_v[MISC_LAT-2] & ~rstv[4]; end
  assign p_fv = p_fv_r;
  assign p_mv = p_mv_r;
`ifdef FPUSHARE_FTRC
  logic p_fu;                                                                   // an FTRC result lands (FPUL, no FPR)
  assign p_fu = p_fv & ft_f[6];
  assign p_wr = p_fv & ~ft_f[6];
`else
  assign p_wr = p_fv | (p_mv & ~mt_f[MISC_LAT-1]);
`endif
  assign p_wi = p_fv ? ft_i[FMA_LAT-1] : mt_i[MISC_LAT-1];
  assign p_wd = p_fv ? fma_res : ms_res;
  assign p_fl = p_fv ? fma_fl : ms_fl;
  // (st_ds = st == S_DS, a register of its own from st_n; du_v of S_DS spelled out: st -> its decode -> bg_wr -> the scoreboard was a worst path)
  logic  st_ds;
  // the background divide / square root (class 5 with PR = 0 and no exception possible): the unit's result is captured when it comes (bg_cap), the destination was kept at the start (bg_wi), and the result is
  // written through the exclusive operations' write stage (xw) in a clock the calendar leaves free (nothing was issued in the clock before: its reservation is not in the calendar yet); the scoreboard entry falls with the write
  assign bg_cap = oh[S_DS] & bg_v & ds_ov;
  wire   bg_go = bg_rdy & ~cal[1] & ~iss_r & ~rstv[4];
  wire   bg_wr = bg_wq;                                                           // (the clock of the xw write)
  assign pw_v = ldw_v | qw_v | p_wr | bg_wr;
  assign pw_i = ldw_v ? ldw_i : qw_v ? qw_i : bg_wr ? bg_wi : p_wi;
  assign fpul_busy = pend_u | xb | iss_r | go | go_r | fu_we | lds_v | fpul_wr;
  assign busy = bg_v | bg_rdy | xb | pend_nz | pend_u | go | go_r | (~oh[S_IDLE]) | iss_r | fq_v | ldw_v | qw_v | lds_v | wr_we | xw_we | fu_we | dw_v | dg_v | rx_v | rx2_v | vq_v;
`ifdef VERILATOR
  // the calendar must have promised every write that happens, and nothing else may write in the same clock
  always_ff @(posedge clk) if (!rstv[4]) begin
    if ((ldw_v | qw_v | p_wr) & ~cal[0]) $error("sh4_fpu: a write landed in a clock the calendar did not reserve");
    if (((ldw_v ? 1 : 0) + (qw_v ? 1 : 0) + (p_wr ? 1 : 0)) > 1) $error("sh4_fpu: two overlapped writes in one clock");
    if ((ldw_v | qw_v | p_wr) & (((st != S_IDLE) & ~((st == S_DS) & bg_v) & ~((st == S_VEC) & ~p_wr)) | start)) begin $error("sh4_fpu: an overlapped write during an exclusive operation"); end
    if (!rstv[4] && nx != (16'd1 << st_n)) $error("fp2_fpu: one-hot next state differs from the encoded one");
    if (bg_wr & (ldw_v | qw_v | p_wr)) $error("sh4_fpu: a background divide's write with another write");
    if (!rstv[4] && !pend_nz && (|pend)) $error("sh4_fpu: pend_nz 0 with pend %h", pend);
    if (bg_wr & ~pend[bg_wi]) $error("sh4_fpu: a background divide's write without its scoreboard entry");
  end
`endif

  // FPUL is written through a register stage (fu_*: the sources are selected one clock before the write)
  logic        fu_cvt, fu_msx, fu_rx; logic [31:0] fu_msd, fu_d;
  assign fu_cvt = oh[S_CVT] & c_cnvds & ~(c_cf[FE] | (|(c_cf[4:0] & enable)));
  (* dont_merge, preserve *) logic c_ftrc_f; always_ff @(posedge clk) if (go) c_ftrc_f <= (g_fop == F_FTRC);
  assign fu_rx  = rx2_v & ~rx2_ex & c_ftrc_f;
`ifdef FPUSHARE_FTRC
  assign fu_msx = p_fu;  assign fu_msd = fma_res;                               // FTRC through the pipelined path (FMA unit)
`else
  assign fu_msx = p_mv & mt_f[MISC_LAT-1];  assign fu_msd = ms_res;             // FTRC through the pipelined path
`endif
  always_ff @(posedge clk) begin
    fu_we <= (fpul_wr | lds_v | fu_msx | fu_rx | st_cd0 | fu_cvt) & ~rstv[4];
    fu_d  <= ({32{fpul_wr}} & cw_data) | ({32{lds_v}} & qw_d) | ({32{fu_msx}} & fu_msd) | ({32{fu_rx}} & rx2_res) | ({32{st_cd0 | fu_cvt}} & qr[1]);   // (FLDS: qw_d holds FRm)
    if (fu_we) fpul <= fu_d;
  end
  // the flags of a result (pipelined, scalar, or the end of an inner product) are collected in a register stage before they reach FPSCR (no two of these sources happen in one clock)
  logic        fq_v; logic [5:0] fq_c; wire fq_vl = vq_v & vlast;
  always_ff @(posedge clk) begin
    fq_v <= (p_fv | p_mv | rx_v | fq_vl | bg_cap) & ~rstv[4];
    fq_c <= ({6{p_fv}} & fma_fl) | ({6{p_mv}} & ms_fl) | ({6{rx_v}} & rx_fl) | ({6{fq_vl}} & facc_n) | ({6{bg_cap}} & ds_fl);
  end
  logic sl_ld, sl_q, sl_p, sl_i, sl_h, sl_2, sl_t0, sl_t1, sl_v, sl_r;
  // the write port: data and index chosen by registered state only (the load data is registered: ld_v only enables
  // the write in the next cycle); flags and the comparator only decide the enable
  // The exclusive operations' sources (immediate, widened halves, FSCA, the inner product's steps, scalar results) go through a register stage first (xw_*: the selects are the
  // state machine's, the AND-OR is wide): their write reaches the file one clock later than before; the overlapped sources (load, quick, pipelined) are the port's own.
  logic        sl_pf, sl_pm; logic xe; logic [4:0] xi; logic [31:0] xd;
  always_comb begin
    sl_ld = ldw_v; sl_q = qw_v; sl_pf = p_fv; sl_pm = p_mv; sl_p = p_fv | p_mv; sl_i = st_imm; sl_h = oh[S_WH]; sl_2 = oh[S_WR2]; sl_t0 = oh[S_TW0]; sl_t1 = oh[S_TW1];
    sl_v = vq_v & (v_trv ? wr_on : ~vex); sl_r = rx2_v & ~rx2_ex & res_fpr & ~c_pr;
    xe = sl_i | sl_r | sl_h | sl_2 | sl_t0 | sl_t1 | sl_v | bg_go;
    xi = ({5{sl_i}} & phys({c_fn[4:1], c_fn[0] & (~c_cnvsd)}, fr)) | ({5{sl_h}} & phys({c_fn[4:1], 1'b0}, fr)) | ({5{sl_2}} & phys({c_fn[4:1], 1'b1}, fr))
       | ({5{sl_t0}} & phys({c_fn[4:1], 1'b0}, fr)) | ({5{sl_t1}} & phys({c_fn[4:1], 1'b1}, fr))
       | ({5{sl_v}} & phys({1'b0, v_fvn, v_trv ? vgot[1:0] : 2'd3}, fr)) | ({5{sl_r}} & phys(c_fn, fr)) | ({5{bg_go}} & bg_wi);
    xd = ({32{sl_i}} & imm_wd) | ({32{sl_h}} & wide_r[63:32]) | ({32{sl_2}} & {lo3, 29'd0})
       | ({32{sl_t0}} & tr_sin) | ({32{sl_t1}} & tr_cos) | ({32{sl_v}} & vq_res) | ({32{sl_r}} & rx2_res) | ({32{bg_go}} & bg_res);
  end
  always_ff @(posedge clk) begin xw_we <= xe & ~rstv[4]; xw_wi <= xi; xw_wd <= xd; end
  always_comb begin
    we = sl_ld | sl_q | p_wr | xw_we;
    wi = ({5{sl_ld}} & ldw_i) | ({5{sl_q}} & qw_i) | ({5{p_fv}} & ft_i[FMA_LAT-1]) | ({5{p_mv}} & mt_i[MISC_LAT-1]) | xw_wi;
    wd = ({32{sl_ld}} & ldw_d) | ({32{sl_q}} & qw_d) | ({32{p_fv}} & fma_res) | ({32{p_mv}} & ms_res) | xw_wd;
  end

  // next state, one-hot (nx): written per source state; st_n (the encoded one, below) is only compared in the simulation
  logic [15:0] nx, c_toh, c_uoh;
  wire  wr2_go = ~rx2_ex & c_pr & c_resf;
  wire  vdone  = vlast & (~v_trv | wr_on | vex);
  always_comb begin
    nx = 16'd0;
    nx[S_IDLE] = (oh[S_IDLE] & ~start) | start_oh[S_IDLE] | oh[S_CMP] | oh[S_WR2] | oh[S_TW1] | (oh[S_RES2] & ~wr2_go) | (oh[S_VEC] & vdone) | (oh[S_CVT] & c_uoh[S_IDLE]) | (oh[S_DS] & bg_v & du_v);
    nx[S_CVA]  = start_oh[S_CVA];
    nx[S_CVB]  = oh[S_CVA];
    nx[S_CVT]  = oh[S_CVB];
    nx[S_FMA]  = start_oh[S_FMA] | (oh[S_CVT] & c_uoh[S_FMA]) | (oh[S_FMA] & ~du_v);
    nx[S_DS]   = start_oh[S_DS]  | (oh[S_CVT] & c_uoh[S_DS])  | (oh[S_DS] & ~du_v);
    nx[S_MS]   = start_oh[S_MS]  | (oh[S_CVT] & c_uoh[S_MS])  | (oh[S_MS] & ~du_v);
    nx[S_RES]  = (oh[S_FMA] | (oh[S_DS] & ~bg_v) | oh[S_MS]) & du_v;
    nx[S_RES2] = oh[S_RES];
    nx[S_WH]   = oh[S_RES2] & wr2_go;
    nx[S_WR2]  = start_oh[S_WR2] | oh[S_WH];
    nx[S_VEC]  = start_oh[S_VEC] | (oh[S_VEC] & ~vdone);
    nx[S_TRG]  = start_oh[S_TRG] | (oh[S_TRG] & ~tr_done);
    nx[S_TW0]  = oh[S_TRG] & tr_done;
    nx[S_TW1]  = oh[S_TW0];
    nx[S_CMP]  = start_oh[S_CMP];
  end
  always_comb begin
    st_n = st;
    case (st)
      S_IDLE: if (start) st_n = c_t;
      S_CVA: st_n = S_CVB;
      S_CVB: st_n = S_CVT;
      S_CVT: st_n = c_u;
      S_FMA, S_MS: if (du_v) st_n = S_RES;
      S_DS: if (du_v) st_n = bg_v ? S_IDLE : S_RES;
      S_RES: st_n = S_RES2;
      S_RES2: st_n = (!rx2_ex && c_pr && res_fpr) ? S_WH : S_IDLE;
      S_WH: st_n = S_WR2;
      S_WR2: st_n = S_IDLE;
      S_TRG: if (tr_done) st_n = S_TW0;
      S_TW0: st_n = S_TW1;
      S_TW1: st_n = S_IDLE;
      S_VEC: if (vlast && (!v_trv || wr_on || vex)) st_n = S_IDLE;
      default: st_n = S_IDLE;
    endcase
  end

  always_ff @(posedge clk) begin
    t_we_x <= 1'b0;
    rr_go <= 1'b0;
    tw_p0 <= go & g_isp & (g_fop == F_CMPEQ || g_fop == F_CMPGT) & ~rstv[5]; tw_p1 <= tw_p0; tw_p <= tw_p1;  tv_p <= cmp_t32;
    ldw_v <= ld_v & ~rstv[5]; ldw_i <= phys(ld_fn, fr); ldw_d <= ld_data;
    if (exc_ack) exc_v <= 1'b0;
    tpend_q <= ~rstv[5] & go & ~g_isp & (g_fop == F_CMPEQ || g_fop == F_CMPGT);       // (a pipelined FCMP writes T in the clock after E: nothing to wait for)
    if (rstv[5]) begin
      ser_q <= 1'b0; fr <= 1'b0; sz <= 1'b0; pr <= 1'b0; pr_cm <= 1'b0; dn <= 1'b1; cause <= 6'd0; enable <= 5'd0; flagr <= 5'd0; rm <= 2'b01;
      st <= S_IDLE; oh <= 16'd1 << S_IDLE; st_ds <= 1'b0; exc_v <= 1'b0; rs2 <= 1'b0; bg_v <= 1'b0; bg_rdy <= 1'b0; bg_wq <= 1'b0; ds_hold <= 1'b0; bg_iss_q <= 1'b0;
      pend <= 32'd0; pnz_a <= 1'b0; pnz_b <= 1'b0; pend_u <= 1'b0; cal <= '0; xb <= 1'b0; s1v <= 1'b0; s2v <= 1'b0; s3v <= 1'b0;
    end else begin
      st <= st_n; st_ds <= nx[S_DS]; oh <= nx;
      bg_wq <= bg_go;
      if (start && c_cls == 2'd3) begin bg_v <= 1'b1; bg_wi <= phys(c_fn, fr); end
      else if (bg_wq) bg_v <= 1'b0;
      if (bg_cap) begin bg_rdy <= 1'b1; bg_res <= ds_res; bg_fl <= ds_fl; end
      else if (bg_go) bg_rdy <= 1'b0;
      // ---- a background divide: started from E (its class: the same decision as the issue stage's, pser unchanged since), done at its write
      // ---- overlap bookkeeping (scoreboard, calendar, exclusive operation in flight)
      xb <= (iss_r & i_isx) | (xb & ~x_fin);
      bg_iss_q <= iss_r & i_isb;
      s1v <= i_tag & (i_wn | i_wu);  s1i <= i_phn;  s1n <= i_wn;  s1u <= i_wu;
      s2v <= s1v;  s2i <= s1i;  s2n <= s1n;  s2u <= s1u;
      s3v <= s2v;  s3i <= s2i;  s3n <= s2n;  s3u <= s2u;
      s1m <= i_wn ? (32'd1 << i_phn) : 32'd0;  s2m <= s1m;  s3m <= s2m;
      // (the background divide's write, late, only masks its register's bit: decoded from bg_wi, a register; the other writes share one decoder)
      pend <= p_hold | ({32{iss_r}} & p_set);
      // (the issued entry: a same-clock clear of its own register cannot happen, its write lands 2 clocks or more later; clr_k takes only older ones)
      pnz_a <= (|pend[15:0]) | (i_tag & i_wn); pnz_b <= |pend[31:16];
`ifdef FPUSHARE_FTRC
      pend_u <= (pend_u | (i_tag & i_wu)) & ~(fu_we | clr_ku);
`else
      pend_u <= (pend_u | (i_tag & i_wu)) & ~(fu_we | clr_ku);
`endif
      cal <= {1'b0, cal[FMA_LAT+1:1]} | ((i_tag & i_wsh[0]) ? (1 << 1) : 0) | ((i_tag & i_wsh[1]) ? (1 << 0) : 0) | ((i_tag & i_wsh[2]) ? (1 << (FMA_LAT - 1)) : 0) | ((i_tag & i_wsh[3]) ? (1 << (MISC_LAT - 1)) : 0);
      // ---- control register writes
      // FPUL: the selects are formed from registered state with as few terms as possible (start: one AND of registers)
      if (fq_v) begin cause <= fq_c; flagr <= flagr | fq_c[4:0]; end                // (the flags of a result reach FPSCR one clock after the result)
      if (fpscr_wr) begin
        fr <= cw_data[21]; sz <= cw_data[20]; pr <= cw_data[19]; pr_cm <= cw_data[19]; dn <= cw_data[18]; cause <= cw_data[17:12];
        enable <= cw_data[11:7]; flagr <= cw_data[6:2]; rm <= cw_data[1:0];
        ser_q <= ~cw_data[18] | (|cw_data[11:7]);
      end
      if (oh[S_CVB]) c_cf <= 6'd0;                 // (the conversion raises no flags)
      // ---- start
      if (start_q) begin                              // FRCHG / FSCHG: no operand, nothing in flight depends on them (the scoreboard holds physical registers; the decode waits for the commit)
        if (c_rchg) fr <= ~fr;
        if (c_schg) sz <= ~sz;
      end
      if (start) begin
        c_pr <= pr; c_cf <= 6'd0;
        vgot <= 3'd0; facc <= 6'd0; wr_on <= ~ser_q;
        case (c_fop)
          F_CNVSD: lo3 <= fz_ez ? 3'd0 : fpul[2:0];
          default: ;
        endcase
      end
      if (oh[S_WH]) lo3 <= wide_r[31:29];
      if (rs1_done) rs2 <= 1'b1;
      else if ((oh[S_DS]) & ds_ov & rs2) rs2 <= 1'b0;
      // ---- pipelined results: the flags of the operation (none can raise an exception: DN = 1, no enable bit)
      // ---- scalar results
      if (rx2_v) begin
        if (rx2_ex) exc_v <= 1'b1;
        else begin
          if (op_cmp & ~c_p) begin t_we_x <= 1'b1; t_val_x <= rx2_t; end
        end
      end
      // ---- inner products: reads, then the results (FTRV with exceptions possible: a first pass without writes)
      if (vq_v) begin
        facc <= facc_n; vgot <= vgot + 3'd1;
        if (vlast) begin
          if (!(v_trv && wr_on) && vex) exc_v <= 1'b1;
          else if (v_trv && !wr_on) begin                                   // no exception: run again, writing
            wr_on <= 1'b1; vgot <= 3'd0; facc <= 6'd0; rr_go <= 1'b1;   // (the first read of the rerun follows in the next clock: rr_go)
          end
        end
      end
    end
    for (int i = 0; i < 4; i++) begin ra_r[i] <= phys(sq_sel ? sq_ri[5*i +: 5] : i_ri[5*i +: 5], fr); for (int k = 0; k < 2; k++) ra_s[i][k] <= phys(sq_sel ? sq_ri[5*i +: 5] : i_ri[5*i +: 5], fr); end
  end
  // the rerun of FTRV: the first read happens in the cycle after the restart (st == S_VEC, rd_act, pc = 0)

endmodule

// one read port of the FPR file: a 32 x 32 MLAB array (written identically in every port), as two half-word slices with a read address register of their own each
module fp2_rfport (
  input  logic        clk,
  input  logic [4:0]  ra [2],        // the read address, one copy per half word
  output logic [31:0] rd,
  input  logic        we,
  input  logic [4:0]  wi,
  input  logic [31:0] wd
);
  genvar b;
  generate for (b = 0; b < 2; b++) begin : g_b
    fp2_rfbyte s (.clk, .ra(ra[b]), .rd(rd[16*b +: 16]), .we, .wi, .wd(wd[16*b +: 16]));
  end endgenerate
endmodule

module fp2_rfbyte (
  input  logic        clk,
  input  logic [4:0]  ra,
  output logic [15:0] rd,
  input  logic        we,
  input  logic [4:0]  wi,
  input  logic [15:0] wd
);
  (* ramstyle = "MLAB, no_rw_check" *) logic [15:0] m [0:31];
  always_ff @(posedge clk) if (we) m[wi] <= wd;
  assign rd = m[ra];
endmodule
