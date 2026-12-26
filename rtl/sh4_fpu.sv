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
// FPU_FWD_MLAB uses FPU_FWD's early scoreboard clear with a registered FPR address.
`ifdef FPU_FWD_MLAB
 `ifndef FPU_FWD
  `define FPU_FWD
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
module sh4_fpu #(
  parameter bit FIPR_SER = 1'b0     // 1: FIPR / FTRV run serially on the FMA unit (no dot-product unit)
) (
  input  logic        clk,
  input  logic        rst,
  input  logic        flush,          // exception taken: forget a load that will never arrive
`ifdef WI_FPUFAST
  input  logic        go_lv,          // 'go' as a level over the whole E clock (go itself is a pulse of one fast tick)
  input  logic        ftick0,         // what-if (docs/fps15.md): the first of the N fast ticks of a core clock (the issue stage's operand read is registered then only)
`endif
  // the FP-class micro-op in the E stage (fields are valid whenever it is there); 'go' once, when it advances
  input  logic        go,
  input  logic [4:0]  g_fop,
  input  logic [4:0]  g_fn,
  input  logic [4:0]  g_fm,
  input  logic [1:0]  g_fvn,
  input  logic [1:0]  g_fvm,
  input  logic [31:0] g_pc,
  input  logic        kill,           // the micro-op in E is being flushed (exception, replay): ignore this cycle's 'go'
  input  logic [1:0]  g_cls, g_kind, g_fmaop,   // the micro-op in E: class (0 exclusive, 1 quick, 2 pipelined), unit (1 FMA, 2 FLOAT / FTRC), FMA operation: registered at issue
  input  logic        g_ftrc,
  input  logic        g_x, g_sf, g_sm,   // registered at issue: exclusive FP micro-op in E (qr holds), pipelined FMA-unit op, pipelined FLOAT / FTRC op
  input  logic        g_ov,              // registered at issue: FP load / FLDI0 / FLDI1 in E (sh4_pkg ibe_t f_ov)
  output logic        pser_o,         // arithmetic cannot overlap (PR = 1 or exceptions possible): the issue stage decides the class with it
  input  logic        kill_rp,        // ... a cache-miss replay (kill is an exception or a replay): the load that missed is the micro-op that was issued three clocks ago
  // the FP-class micro-op in the issue stage (decided at decode, sh4_pkg::fp_class / fp_flags) and the hazard it sees
  input  logic [2:0]  i_cls,
  input  logic        i_ov,           // ... it is an FP load / FLDI0 / FLDI1 (reads no register, writes one) ...
  input  logic [1:0]  i_vx,           // ... or a FIPR / FTRV: {FTRV, either}, with its vector numbers
  input  logic [1:0]  i_fvn, i_fvm,
  input  logic        i_rn, i_rm, i_r0, i_wn, i_ru, i_wu,
`ifdef FPST_E
  input  logic        i_st,           // ... it is an FP store (FPST_E: its data is read in E, a clock after the issue)
`endif
`ifdef FPU_HZQ
  // FPU_HZQ: the register hazard of the issue register is formed a clock ahead (the scoreboard of the next clock against the fields the issue register will hold): n_* = the entry the decode hands over
  // (n_take: it is loaded now), else the issue register's own fields hold
  input  logic        n_take, i_v, n_rn, n_rm, n_r0, n_wn,    // i_v: the issue register holds an instruction (the decode hands over a new one only when it issues: n_take & i_v)    // i_v: the issue register holds an instruction (the decode hands over a new one only when it issues: n_take & i_v)
  input  logic [4:0]  n_fn, n_fm,
`endif
  input  logic [2:0]  i_ws,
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
`ifdef WI_FPUFAST
  output logic        qsc,            // what-if: the FPU has nothing left to do by itself (the testbench stops ticking its clock)
`endif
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
  import sh4_pkg::*;
  import sh4_fp_pkg::*;
`ifdef SH4_PIPE
`ifndef FPU_FWD_MLAB
  initial $error("SH4_PIPE requires FPU_FWD_MLAB");
`endif
`ifndef FPU_HZQ
  initial $error("SH4_PIPE requires FPU_HZQ");
`endif
`ifndef FPST_E
  initial $error("SH4_PIPE requires FPST_E");
`endif
`ifndef FPUSHARE_FTRC
  initial $error("SH4_PIPE requires FPUSHARE_FTRC");
`endif
`endif
  localparam int CD = 4;              // cycles between two steps of a serial inner product (sh4_fpu_fma CHAIN_D)
`ifdef SH4_PIPE
`ifdef WI_FPUFAST
  localparam bit V_EARLY = 1'b0;
`else
  localparam bit V_EARLY = (FIPR_SER != 0);
`endif
  logic vec_e, vec_m;
`endif
  // ------------------------------------------------------------ architectural state
  logic fr, sz, pr, dn; logic [5:0] cause; logic [4:0] enable, flagr; logic [1:0] rm;
  logic [31:0] fpul;
  assign fpscr_o = {10'd0, fr, sz, pr, dn, cause, enable, flagr, rm};
`ifdef SH4_PIPE
  logic u_bypass;
`else
  assign fpul_o  = fpul;
`endif
  logic ser_q;                                   // registered copy of ~DN | any enable (decides serialisation at issue)
  assign ser_needed = ser_q;

  function automatic logic [4:0] phys(input logic [4:0] f, input logic frb);   // {other-bank, idx} -> FPR number
    phys = {f[4] ^ frb, f[3:0]};
  endfunction

  // ------------------------------------------------------------ FPR file: 4 read ports, 1 write port
  logic [4:0]  ra [4]; logic [31:0] q [4]; logic [31:0] qb [4];     // qb: what the issue stage's reads see (FPU_FWD: a result landing in this cycle is taken from the write data)
  logic        we; logic [4:0] wi; logic [31:0] wd;
`ifdef SH4_PIPE
  // An exclusive operation keeps its operands for the start cycle.
`ifdef WI_FPUFAST
  wire take_read = !g_x && (ftick0 || sq_sel);
`else
  wire take_read = !g_x || vec_e;      // an early serial vector consumes its first operands in E
`endif
`else
`ifdef FPU_FWD_MLAB
  wire take_read;
`endif
`endif
  genvar gi;
  generate for (gi = 0; gi < 4; gi++) begin : g_rd
`ifdef SH4_PIPE
    sh4_fpu_rfport p (.clk, .ra(ra[gi]), .rd(q[gi]), .we, .wi, .wd
`ifdef FPU_FWD_MLAB
                      , .take_read
`endif
                      );
`else
`ifdef FPU_FWD_MLAB
    sh4_fpu_rfport p (.clk, .ra(ra[gi]), .rd(q[gi]), .we, .wi, .wd, .take_read);
`else
    sh4_fpu_rfport p (.clk, .ra(ra[gi]), .rd(q[gi]), .we, .wi, .wd);
`endif
`endif
  end endgenerate

  // ------------------------------------------------------------ sequencing state
  typedef enum logic [3:0] {S_IDLE, S_CVT, S_FMA, S_DS, S_MS, S_WR2, S_VEC, S_CVA, S_TRG, S_TW0, S_TW1} st_t;
  st_t st, st_n;
  logic [4:0]  c_fop, c_fn; logic [1:0] c_fvn, c_fvm; logic [31:0] c_pc;     // the micro-op (captured in E)
  logic        v_trv; logic [1:0] v_fvn, v_fvm;                                       // the FIPR / FTRV that is running (captured in E: a load or FLDI behind it passes through E meanwhile and overwrites c_*)
  logic        c_pr; logic [5:0] c_cf;                                         // PR at the start; conversion flags
  logic [2:0]  lo3;                                                            // low word of a widened result: {f[2:0], 29'd0}
  logic        go_r, kill_r, start;                                           // start: an exclusive operation starts (the others: start_p, start_q)
  logic        c_imm, c_mac, c_ftrc, c_fl; logic [1:0] c_fmaop; logic [31:0] imm_wd;   // decoded in E (registered selects)
  logic [1:0]  c_cls;                                                          // class in E: 0 exclusive, 1 quick, 2 pipelined
  logic [63:0] wide, wfpul;                                                   // widened results (s2d)
  logic [31:0] qr [4];                    // the operands the issue stage read: registered every clock, held in E and the start cycle of an exclusive operation; the sequencer's reads
  logic        sq_sel; logic [19:0] sq_ri;
`ifndef SH4_PIPE
`ifdef FPU_FWD_MLAB
  // An exclusive operation keeps its operands for the start cycle.
`ifdef WI_FPUFAST
  assign take_read = !g_x && (ftick0 || sq_sel);
`else
  assign take_read = !g_x;
`endif
`endif
`endif
  logic        ldw_v; logic [4:0] ldw_i; logic [31:0] ldw_d;
  logic        tpend_q;
  logic        t_we_x, t_val_x, tw_p, tv_p;               // T written by an exclusive FCMP (at its start) / by a pipelined one (the clock after E: its compare is done in E)
  assign t_we  = t_we_x | (tw_p & ~kill_r);
  assign t_val = tw_p ? tv_p : t_val_x;
  // class of the micro-op in E (the same decision as the issue stage's: sh4_pkg::fp_class, with PR / exceptions making arithmetic exclusive)
  logic        pser;                                                          // arithmetic cannot overlap: PR = 1 or exceptions possible
  assign pser = pr | ser_q;
  assign pser_o = pser;
`ifdef SH4_PIPE
  // Read step 0 at issue. Keep the late issue and kill decisions off
  // the address mux. Only an accepted, surviving E op may start a chain.
  wire vec_sel = V_EARLY && i_vx[0] && !pser;
  wire vec_issue = vec_sel && i_iss;
  wire vec_first = vec_e && go && !kill && !rst;
  always_ff @(posedge clk) begin
    vec_e <= vec_issue && !rst;
    vec_m <= vec_first;
  end
`endif
  always_ff @(posedge clk) begin
    go_r <= go & ~rst; kill_r <= kill;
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
      imm_wd <= wfpul[63:32];                                                  // FCNVSD FPUL,DRn: high word
    end
  end
  logic g_isx, g_isp, g_isq, g_fmaop_v, g_msop_v, g_bdv;
  assign g_isx = (g_cls == 2'd0);  assign g_isp = (g_cls == 2'd2);  assign g_isq = (g_cls == 2'd1);
  assign g_bdv = (g_fop == F_DIV || g_fop == F_SQRT) & ~pser;                  // a background divide / square root in E
  assign g_fmaop_v = (g_kind == 2'd1);
  assign g_msop_v  = (g_kind == 2'd2);
  logic c_x, c_p, c_q;
  assign c_x = (c_cls == 2'd0);  assign c_p = (c_cls == 2'd2);  assign c_q = (c_cls == 2'd1);
  logic start_c, start_q;                                                      // start_c: FCMP (pipelined: no unit), start_q: FRCHG / FSCHG
  logic go_pf, go_pm;                                                          // a pipelined FMA-class / FLOAT-class operation starts in E (a flush in the same clock stops it)
  assign start   = go_r & ~kill_r & c_x & (st == S_IDLE);
  assign start_q = go_r & ~kill_r & c_q;
`ifdef FPU_HZQ
  wire        fr_nx = (start_q && c_fop == F_RCHG) ? ~fr : fpscr_wr ? cw_data[21] : fr;                        // FR of the next clock (the update below)
`endif
  assign go_pf   = go & g_sf;                                     // (a flush in this clock is applied to the tag one clock later: the unit's result is then ignored)
  assign go_pm   = go & g_sm;
  assign dbg_f   = {st, c_fop, rs2, 1'b0};
  assign dbg_xf = 88'd0;
  assign tpend   = tpend_q;
`ifndef FPST_E
  assign st_data = qr[0];
`endif
  assign exc_pc  = c_pc;

`ifdef SH4_PIPE
  wire [19:0] issue_ri = vec_sel ? vidx(i_vx[1], i_fvn, i_fvm, 5'd0) : i_ri;
  always_comb for (int i = 0; i < 4; i++) ra[i] = phys(sq_sel ? sq_ri[5*i +: 5] : issue_ri[5*i +: 5], fr);
`else
  always_comb for (int i = 0; i < 4; i++) ra[i] = phys(sq_sel ? sq_ri[5*i +: 5] : i_ri[5*i +: 5], fr);
`endif

  // ------------------------------------------------------------ operation classes
  logic op_fma, op_ds, op_ms, op_cmp, op_vec, op_trv, dbl, op_fmu;             // op_fmu: runs on the FMA unit
  always_comb begin
    op_fma = (c_fop == F_ADD || c_fop == F_SUB || c_fop == F_MUL || c_fop == F_MAC);
    op_ds  = (c_fop == F_DIV || c_fop == F_SQRT || c_fop == F_SRRA);
`ifdef FPUSHARE_FLOAT
    op_fma = op_fma | (c_fop == F_FLOAT);                                        // FLOAT is an operation of the FMA unit (sh4_fpu_fma in_fl)
`ifdef FPUSHARE_FTRC
    op_ms  = 1'b0;                                                               // ... and so is FTRC (in_ft; it writes FPUL, not an FPR: op_fma stays the FPR-writing operations)
`else
    op_ms  = (c_fop == F_FTRC);
`endif
`else
    op_ms  = (c_fop == F_FLOAT || c_fop == F_FTRC);
`endif
    op_cmp = (c_fop == F_CMPEQ || c_fop == F_CMPGT);
    op_fmu = op_fma;
`ifdef FPUSHARE_FTRC
    op_fmu = op_fma | (c_fop == F_FTRC);
`endif
    op_trv = (c_fop == F_TRV);
    op_vec = (c_fop == F_IPR) || op_trv;
    dbl    = pr && (c_fop == F_ADD || c_fop == F_SUB || c_fop == F_MUL || c_fop == F_DIV || c_fop == F_SQRT ||
                    c_fop == F_FTRC || c_fop == F_CNVDS);                       // operands converted first
  end
  assign start_c = go_r & ~kill_r & c_p & op_cmp;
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
`ifdef FPU_FWD_MLAB
  logic [31:0] cv_n, cv_m;
  always_ff @(posedge clk)
    if (start & dbl) begin cpa <= d2s_a({cv_n, cv_m}, rm[0]); cpb <= d2s_a({q[2], q[3]}, rm[0]); end
  // Double-precision conversion replaces the first two operands for S_CVT.
  logic converted;
  always_ff @(posedge clk) begin
    if (take_read || st == S_CVA) converted <= (st == S_CVA);
    if (st == S_CVA) begin cv_n <= cvn[31:0]; cv_m <= cvm[31:0]; end
    // Exclusive operations start one clock after E. Save the operands
    // for conversion and division here, reusing the S_CVT registers.
    else if (g_x) begin cv_n <= q[0]; cv_m <= q[1]; end
`ifdef VERILATOR
    // Single-precision square root and FSRRA consume only the first operand.
    if (!rst && ((start && dbl) || (lau && op_ds)) &&
        ((cv_n !== qr[0]) || (((start && dbl) || c_fop == F_DIV) && (cv_m !== qr[1]))))
      $error("sh4: exclusive operands differ");
    if (!rst && go && (g_fop == F_CMPEQ || g_fop == F_CMPGT) && converted)
      $error("sh4: compare held a converted operand");
`endif
  end
  assign qr[0] = converted ? cv_n : q[0];
  assign qr[1] = converted ? cv_m : q[1];
  assign qr[2] = q[2];
  assign qr[3] = q[3];
`else
`ifdef SH4_PIPE
  always_ff @(posedge clk)
    if (start & dbl) begin cpa <= d2s_a({qr[0], qr[1]}, rm[0]); cpb <= d2s_a({qr[2], qr[3]}, rm[0]); end
`else
  // the converted operands are registered (cv) and copied into qr one cycle later (S_CVA): the conversion is not in a loop
  // through qr and the FPR read
`endif
  always_ff @(posedge clk) begin
`ifdef SH4_PIPE
    if (take_read) for (int i = 0; i < 4; i++) qr[i] <= qb[i];
`else
`ifdef WI_FPUFAST
    if (!g_x && (ftick0 || sq_sel)) for (int i = 0; i < 4; i++) qr[i] <= qb[i];
`else
    if (!g_x) for (int i = 0; i < 4; i++) qr[i] <= qb[i];
`endif                       // (held while an exclusive operation is in E; a flushed one holds it a clock too many: harmless)
    if (start & dbl) begin cpa <= d2s_a({qr[0], qr[1]}, rm[0]); cpb <= d2s_a({qr[2], qr[3]}, rm[0]); end
`endif
    if (st == S_CVA) begin qr[0] <= cvn[31:0]; qr[1] <= cvm[31:0]; end
  end
`endif

  // ------------------------------------------------------------ units
  logic        lv; logic [1:0] lch, lchq;          // a unit start in this cycle (the read of the previous one); lchq: the chain code, 0 when there is no start (a register of its own: the FMA's first stage reads it)
  logic        fma_v, fma_ov; logic [1:0] fma_op, fma_ch; logic [31:0] fma_res; logic [5:0] fma_fl;
  assign fma_op = c_fmaop;
  // FSCA borrows the FMA unit for its six multiply-adds (sh4_fpu_trig): a * b + c
  logic        tr_v, tr_done; logic [31:0] tr_a, tr_b, tr_c, tr_sin, tr_cos;
  logic        tr_on;                                                          // st == S_TRG, a register (it selects the FMA's 32-bit operands)
  // (st_n == S_TRG written out: FSCA starts it from IDLE and the state waits there until the unit is done; the next-state chain is deeper)
  always_ff @(posedge clk) tr_on <= ~rst & ((start & c_fop == F_SCA) | (st == S_TRG & ~tr_done));
`ifdef SH4_PIPE
  // FMA_E_BYPASS: a scalar recurrence can issue a clock before its producer
  // writes the file. Use that registered result directly in E. g_sf is the
  // accepted pipelined op, so stalls cannot change a vector or exclusive input.
  logic [31:0] fma_a, fma_c;
  // Keep FCMP, conversion and exclusive inputs on their original paths.
  // These selects belong only to the operation actually issued into E.
  logic [2:0] e_fwd;
  logic [1:0] e_as, e_bs;
  logic [31:0] fma_b;
  // A four-way select fits one 6-input LUT per bit. Do not put a
  // forwarded-word mux behind the double-precision conversion mux.
  always_comb begin
    case (e_as)
      2'd0: fma_a = q[0];
      2'd1: fma_a = cv_n;
      2'd2: fma_a = fma_res;
      default: fma_a = ldw_d;
    endcase
    case (e_bs)
      2'd0: fma_b = q[1];
      2'd1: fma_b = cv_m;
      2'd2: fma_b = fma_res;
      default: fma_b = ldw_d;
    endcase
  end
  assign e_fwd[1:0] = {e_bs[1], e_as[1]};
  assign fma_c = e_fwd[2] ? fma_res : qr[2];
  logic g_short, g_add6, add6_r;
  sh4_fpu_fma fma (.clk, .rst, .in_v(fma_v | tr_v),
      .in_short(go_pf && (g_short || g_add6) && !(|g_kind)),
      .in_op(tr_on ? 2'd3 : g_sf ? g_fmaop : fma_op), .in_chain(tr_on ? 2'd0 : fma_ch),
                   .in_a(tr_on ? tr_a : fma_a), .in_b(tr_on ? tr_b : fma_b), .in_c(tr_on ? tr_c : fma_c),
`else
  sh4_fpu_fma fma (.clk, .rst, .in_v(fma_v | tr_v), .in_op(tr_on ? 2'd3 : g_sf ? g_fmaop : fma_op), .in_chain(tr_on ? 2'd0 : fma_ch),
                   .in_a(tr_on ? tr_a : qr[0]), .in_b(tr_on ? tr_b : qr[1]), .in_c(tr_on ? tr_c : qr[2]),
`endif
                   .in_rm(rm[0] & ~tr_on), .in_dn(dn),
`ifdef FPUSHARE_FLOAT
`ifdef SH4_PIPE
                   .in_fl(~tr_on & ~vec_e & (g_sf ? g_kind[0] : c_fl)), .in_i(fpul),
`else
                   .in_fl(~tr_on & (g_sf ? g_kind[0] : c_fl)), .in_i(fpul),      // (g_kind: FLOAT, FTRC of a pipelined FMA-unit op)
`endif
`ifdef FPUSHARE_FTRC
`ifdef SH4_PIPE
                   .in_ft(~tr_on & ~vec_e & (g_sf ? g_kind[1] : c_ftrc)),
`else
                   .in_ft(~tr_on & (g_sf ? g_kind[1] : c_ftrc)),
`endif
`endif
`endif
                   .out_v(fma_ov), .out_res(fma_res), .out_flags(fma_fl));       // (FSCA rounds to nearest whatever FPSCR.RM says)
  sh4_fpu_trig trg (.clk, .rst, .start(start & (c_fop == F_SCA)), .angle(fpul[15:0]), .fma_v(tr_v), .fma_a(tr_a), .fma_b(tr_b), .fma_c(tr_c),
                    .fma_ov(fma_ov & tr_on), .fma_res, .done(tr_done), .o_sin(tr_sin), .o_cos(tr_cos));
  logic        ds_ov; logic [31:0] ds_res; logic [5:0] ds_fl;
  // FSRRA FRn = 1 / sqrt(FRn): the unit takes the square root, and when it is back, 1.0 / it (two roundings: within an ulp or two)
  logic        rs2;                                                            // the second pass (the division) has been started
  wire         rs1_done = (st == S_DS) & ds_ov & (c_fop == F_SRRA) & ~rs2;
  logic        rs1_q;                                                          // (a clock after: the square root's result is held, and the decode of the state stays off the unit's inputs)
  always_ff @(posedge clk) rs1_q <= rs1_done & ~rst;
  sh4_fpu_divsqrt dsq (.clk, .rst, .in_v((lau & op_ds) | rs1_q), .in_sqrt((c_fop == F_SQRT) | ((c_fop == F_SRRA) & ~rs2)),
`ifdef FPU_FWD_MLAB
                       .in_a(rs1_q ? 32'h3F800000 : cv_n), .in_b(rs1_q ? ds_res : cv_m), .in_rm(rm[0]), .in_dn(dn),
`else
                       .in_a(rs1_q ? 32'h3F800000 : qr[0]), .in_b(rs1_q ? ds_res : qr[1]), .in_rm(rm[0]), .in_dn(dn),
`endif
                       .busy(), .out_v(ds_ov), .out_res(ds_res), .out_flags(ds_fl));
  logic        ms_ov; logic [31:0] ms_res; logic [5:0] ms_fl;
`ifdef FPUSHARE_FTRC
  assign ms_ov = 1'b0;  assign ms_res = 32'd0;  assign ms_fl = 6'd0;           // (no FLOAT / FTRC unit: both on the FMA unit)
`else
  sh4_fpu_misc msc (.clk, .rst, .in_v((lau & op_ms) | go_pm), .in_op(g_sm ? g_ftrc : c_ftrc), .in_a((g_sm ? g_ftrc : c_ftrc) ? qr[1] : fpul),
                    .in_rm(rm[0]), .out_v(ms_ov), .out_res(ms_res), .out_flags(ms_fl));
`endif
`ifdef SH4_PIPE
  // Compare the operand groups in E and reduce the registered terms
  // during the existing M-stage result and flag cycle.
  logic cmp_t32, cmp_v32, cmp_t64, cmp_v64, cmp_tr, cmp_vr, cmp_pr;
  wire compare_greater = g_fop == F_CMPGT;
`endif
`ifdef FPU_FWD_MLAB
`ifndef SH4_PIPE
  // Compare the operand groups in E and reduce the registered terms
  // during the existing M-stage result and flag cycle.
  logic cmp_t32, cmp_v32, cmp_t64, cmp_v64, cmp_tr, cmp_vr, cmp_pr;
  wire compare_greater = g_fop == F_CMPGT;
`endif
  wire [31:0] cmp_a = q[0], cmp_b = q[1];
`ifndef SH4_PIPE
  sh4_fpu_cmp_stage #(.WIDTH(32), .FRAC(23)) cmpu32 (
      .clk, .en(go), .a(cmp_a), .b(cmp_b), .gt(compare_greater), .t(cmp_t32), .v(cmp_v32));
  sh4_fpu_cmp_stage #(.WIDTH(64), .FRAC(52)) cmpu64 (
      .clk, .en(go), .a({cmp_a, cmp_b}), .b({qr[2], qr[3]}), .gt(compare_greater),
      .t(cmp_t64), .v(cmp_v64));
  always_ff @(posedge clk) if (go) cmp_pr <= pr;
  assign {cmp_tr, cmp_vr} = cmp_pr ? {cmp_t64, cmp_v64} : {cmp_t32, cmp_v32};
  assign tv_p = cmp_t32;
`endif
`else
`ifdef SH4_PIPE
  wire [31:0] cmp_a = qr[0], cmp_b = qr[1];
`else
  logic        cmp_t, cmp_v, cmp_tr, cmp_vr;                                   // FCMP, evaluated in E (qr holds the operands)
  sh4_fpu_cmp cmpu (.dbl(pr), .a({qr[0], pr ? qr[1] : 32'd0}), .b(pr ? {qr[2], qr[3]} : {qr[1], 32'd0}), .gt(g_fop == F_CMPGT),
                    .t(cmp_t), .v(cmp_v));
  always_ff @(posedge clk) if (go) begin cmp_tr <= cmp_t; cmp_vr <= cmp_v; end
  // the pipelined FCMP's T (tv_p): only single precision issues pipelined (PR = 1 makes the FP arithmetic exclusive, pser), so it has a
  // compare of its own without the double-precision operand muxes (timing: qr -> the shared compare -> tv_p failed in two of six seeds)
  logic        cmp_t32;
  sh4_fpu_cmp cmpu32 (.dbl(1'b0), .a({qr[0], 32'd0}), .b({qr[1], 32'd0}), .gt(g_fop == F_CMPGT), .t(cmp_t32), .v());
`endif
`endif
`ifdef SH4_PIPE
  sh4_fpu_cmp_stage #(.WIDTH(32), .FRAC(23)) cmpu32 (
      .clk, .en(go), .a(cmp_a), .b(cmp_b), .gt(compare_greater), .t(cmp_t32), .v(cmp_v32));
  sh4_fpu_cmp_stage #(.WIDTH(64), .FRAC(52)) cmpu64 (
      .clk, .en(go), .a({cmp_a, cmp_b}), .b({qr[2], qr[3]}), .gt(compare_greater),
      .t(cmp_t64), .v(cmp_v64));
  always_ff @(posedge clk) if (go) cmp_pr <= pr;
  assign {cmp_tr, cmp_vr} = cmp_pr ? {cmp_t64, cmp_v64} : {cmp_t32, cmp_v32};
  assign tv_p = cmp_t32;
`endif

  // inner products: positions p of the reads (one per cycle, the unit is started in the next cycle)
  //   FIPR_SER = 0: p = 0 (FIPR: FVm) or p = 0..3 (FTRV: row p of XMTRX); the dot unit gets qr and ys (FVn)
  //   FIPR_SER = 1: p = CD * k + r, step k of sum r (r < 1 or 4): port 0 FVn[k] / XF[r + 4k], port 1 FVm[k] / FVn[k]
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
`ifdef SH4_PIPE
    assign fma_v  = (lau & op_fmu) | lv | go_pf | vec_first;
    assign fma_ch = vec_e ? 2'd1 : lchq;
`else
    assign fma_v  = (lau & op_fmu) | lv | go_pf;
    assign fma_ch = lchq;
`endif
    assign vres_v = (st == S_VEC) & fma_ov; assign vres = fma_res; assign vfl = fma_fl;
  end else begin : g_par
    logic [31:0] ys [4];                         // FVn
    logic        dt_ov; logic [31:0] dt_res; logic [5:0] dt_fl;
    always_ff @(posedge clk) if (start) for (int i = 0; i < 4; i++) ys[i] <= qr[i];
    sh4_fpu_dot #(.PAR(4)) dot (.clk, .rst, .in_v(lv), .in_x({qr[3], qr[2], qr[1], qr[0]}), .in_y({ys[3], ys[2], ys[1], ys[0]}),
                     .in_rm(rm[0]), .in_dn(dn), .ready(), .out_v(dt_ov), .out_res(dt_res), .out_flags(dt_fl));
    assign fma_v  = (lau & op_fmu) | go_pf;
    assign fma_ch = 2'd0;
    assign vres_v = (st == S_VEC) & dt_ov; assign vres = dt_res; assign vfl = dt_fl;
  end endgenerate

  // ------------------------------------------------------------ results
  // unit results (FMA, divide / square root, FLOAT / FTRC)
  logic        du_v, du_ex; logic [31:0] du_res; logic [5:0] du_fl;
  // a background divide / square root (class 5, PR = 0, no exception possible): younger operations go through E meanwhile (c_fop, c_fn change),
  // so its destination is kept (bg_wi); its result takes the register file's port in a clock no other result does (bg_col: a load, a quick or a
  // pipelined result, a pipelined FCMP's flags), held by the unit until then (ds_hold); its scoreboard entry falls with the write
  logic        bg_v, ds_hold, bg_col; logic [4:0] bg_wi;
  logic        xv, xv_trv;  logic [1:0] xv_gn, xv_gm;  logic [4:0] xv_age;                    // a FIPR / FTRV in flight (FPU_OV): its vector numbers, the clocks since it issued
  assign bg_col = ldw_v | qw_v | p_fv | p_mv | start_c;     // (p_mv also to FPUL: the port's mux takes the pipelined branch for it)
  always_comb begin
    case (st)
      S_FMA:   begin du_v = fma_ov; du_res = fma_res; du_fl = fma_fl | c_cf; end
      S_DS:    if (bg_v) begin du_v = (ds_ov | ds_hold) & ~bg_col; du_res = ds_res; du_fl = ds_fl; end
               else begin du_v = ds_ov & ~((c_fop == F_SRRA) & ~rs2); du_res = ds_res;  du_fl = ds_fl | c_cf; end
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
    if ((start || start_c) && op_cmp) begin dv = 1'b1; dfl = {1'b0, cmp_vr, 4'd0}; end
    cur_ex = dfl[FE] | (|(dfl[4:0] & enable));
  end
  logic [2:0] vgot; logic [5:0] facc, facc_n; logic vlast, vex, wr_on;
  assign facc_n = facc | vfl;
  assign vlast  = vres_v & (vgot == (v_trv ? 3'd3 : 3'd0));
  assign vex    = facc_n[FE] | (|(facc_n[4:0] & enable));
  logic res_fpr;                                                                // the result goes to FRn / DRn
  assign res_fpr = op_fma | op_ds | (c_fop == F_FLOAT) | ((st == S_DS) & bg_v);

  assign wide  = s2d(du_res);
  assign wfpul = s2d(fpul);

  // ------------------------------------------------------------ overlap: scoreboard, write calendar, quick operations, pipelined results
  // The issue stage's view (class from sh4_pkg::fp_class; PR = 1 or exceptions possible make arithmetic exclusive).
  logic [4:0] i_phn, i_phm, i_ph0;
  assign i_phn = phys(i_fn, fr);  assign i_phm = phys(i_fm, fr);  assign i_ph0 = phys(5'd0, fr);
  logic i_isq, i_isp, i_isx, i_isd;
  assign i_isq = (i_cls == 3'd1);
  assign i_isp = (i_cls == 3'd2) & ~pser;
  logic i_isb;                                     // a divide / square root that runs in the background (class 5, arithmetic may overlap)
  logic bg_iss_q;                                  // one clock without issue after it: qr holds its operands for the start (the next micro-op in E would read them)
  assign i_isb = (i_cls == 3'd5) & ~pser;
  assign i_isx = (i_cls == 3'd3) | ((i_cls == 3'd2) & pser) | ((i_cls == 3'd5) & pser);
  assign i_isd = (i_cls == 3'd4);
  logic [31:0] pend;                      // FPRs with a write in flight (set at issue, cleared when the write lands)
  logic        pend_u;                    // FPUL has a write in flight (LDS, FLDS: lands at issue + 2; FTRC: issue + 5)
`ifdef SH4_PIPE
`ifndef FPUSHARE_FTRC
  initial $error("SH4_PIPE requires FPUSHARE_FTRC");
`endif
  // Never pass a previously issued, pipelined result. Reserve issue+5
  // instead of issue+8 only when there are no older slots in the way.
  // An occupied slot uses the full FMA without stalling issue.
  logic i_short, short3;
`endif
  logic [8:0]  cal;                       // cal[k]: the FPR write port is used k clocks from now (reserved at issue)
`ifdef SH4_PIPE
  // With short conversions and multiplies, slot class 3 contains
  // FADD, FSUB and FMAC. Only FMAC reads FR0. At issue, cal[7]
  // excludes any older result due on the shortened write clock.
  // On collision keep the full latency and the normal write slot.
`ifndef SH4_COMPACT
  wire i_add6 = (i_ws == 3'd3) && !i_r0 && !cal[7];
`else
  wire i_add6 = 1'b0;
`endif
`endif
  logic        xb;                        // an exclusive operation has issued and is not done
`ifdef SH4_PIPE
  // cal[5] covers both the final write and insertion into ft_v[3].
  // A background divide waits for the result port. Cause is tagged
  // at issue so a later multiply may also overtake a longer operation.
  // Conversions always use the short slot. hz_c stalls a conversion
  // when issue+5 is occupied. A multiply can still use the long path.
  assign i_short = (i_ws == 3'd4) || ((i_ws == 3'd5) && !cal[5]);
  always_ff @(posedge clk) begin
    g_short <= i_short && !rst;
    g_add6 <= i_add6 && !rst;
    add6_r <= go_pf && g_add6 && !rst;
    short3 <= go_pf && g_short && !rst;
  end
`endif
  logic        hz_r, hz_u, hz_c, idle_all, x_fin;
  logic [31:0] fn_oh;                                    // FPU_FWD: the register that lands in the next clock (one-hot): pend drops it a clock early (see p_hold), so that it is no hazard in the landing clock (without FPU_FWD: 0)
  wire  [31:0] pend_h = pend;
`ifdef FPU_HZQ
  logic hzq_n, hzq_m, hzq_0;                                  // registered: the scoreboard lookups of this clock, made in the clock before (below, next to p_hold)
  logic hz_r_old;                                             // (the lookup of this clock, for the simulation's check)
`ifdef FPST_E
  logic        fn2q_v; logic [4:0] fn2q_i;
  wire         st_early = i_st & fn2q_v & (fn2q_i == i_fm);                        // (fn2q_i: the landing register as a number relative to the FR bit of this clock: no FR in the compare)
`ifdef SH4_PIPE
  // Reuse FPST_E's destination in the next visible bank. Exclude
  // FCMP and FPUL. FMAC takes FRn through port 2.
  logic e_valid, fma_next_v;
  // The single-precision FTRC and quick FLDS also consume FRm
  // through fma_b at E. A comparison still reads its own ports.
  wire two_port = e_valid && !i_r0 && (i_wn || i_wu);
  wire use_n = i_isp && i_rn && i_wn && (two_port || fma_next_v) && fn2q_i == i_fn;
  wire use_m = two_port && i_rm && (i_isp || i_isq) && fn2q_i == i_fm;
  assign hz_r = (hzq_n & ~use_n) | (hzq_m & ~(use_m | st_early)) | hzq_0;
  assign hz_r_old = ((i_rn | i_wn) & pend_h[i_phn] & ~use_n) | (i_rm & pend_h[i_phm] & ~(use_m | st_early)) | (i_r0 & pend_h[i_ph0]);
  // FMAC reads FRn on port 2. The other selectors follow the
  // register file's hold and conversion rules alongside 'converted'.
  always_ff @(posedge clk)
    e_fwd[2] <= i_iss && use_n && i_r0;
`else
  assign hz_r = hzq_n | (hzq_m & ~st_early) | hzq_0;
  assign hz_r_old = ((i_rn | i_wn) & pend_h[i_phn]) | (i_rm & pend_h[i_phm] & ~st_early) | (i_r0 & pend_h[i_ph0]);
`endif
`else
  assign hz_r = hzq_n | hzq_m | hzq_0;
  assign hz_r_old = ((i_rn | i_wn) & pend_h[i_phn]) | (i_rm & pend_h[i_phm]) | (i_r0 & pend_h[i_ph0]);
`endif
`else
`ifdef FPST_E
  // an FP store (it reads its data in E, a clock after the issue) does not wait for the register that lands in the next clock: a compare with the registered landing (a load or a pipelined result,
  // predicted two clocks ahead: fn2q_*), in parallel with the scoreboard's 32:1 selection
  logic        fn2q_v; logic [4:0] fn2q_i;
  wire         st_early = i_st & fn2q_v & (fn2q_i == i_phm);
  assign hz_r = ((i_rn | i_wn) & pend_h[i_phn]) | (i_rm & pend_h[i_phm] & ~st_early) | (i_r0 & pend_h[i_ph0]);
`else
  assign hz_r = ((i_rn | i_wn) & pend_h[i_phn]) | (i_rm & pend_h[i_phm]) | (i_r0 & pend_h[i_ph0]);
`endif
`endif
`ifdef SH4_PIPE
  // A background divide can finish after a younger compare or FMA.
  // The newest live arithmetic operation owns FPSCR.Cause. Its tag
  // moves to writeback with the result. Keep accumulating sticky flags
  // from every operation. Commit ownership only past the replay point.
  logic [5:0] cause_pipe;
  logic cause_bg;
  wire cause_short = op_ms || short3;
  always_ff @(posedge clk) begin
    if (rst) begin
      cause_bg <= 1'b0;
      cause_pipe <= '0;
    end else if (go_r && !kill_r && c_p) begin
      cause_bg <= 1'b0;
      cause_pipe <= op_cmp ? 6'd0 : cause_short ? 6'd4 : add6_r ? 6'd16 : 6'd32;
    end else if (start && op_ds && !pser) begin
      cause_bg <= 1'b1;
      cause_pipe <= '0;
    end else begin
      cause_pipe <= {1'b0, cause_pipe[5:1]};
    end
  end
  // Permit a reader to issue as the older write lands. A quick
  // integer LDS supplies FLOAT/FSTS in E, while STS reads at issue
  // and must wait for the integer control-register hazard to clear.
  // Keep WAW exclusion through the end of the writeback clock.
  logic qu1, qu2;
  assign hz_u = pend_u && (i_wu || (i_ru && !(u_bypass || (i_wn && qu2))));
`else
  assign hz_u = (i_ru | i_wu) & pend_u;
`endif
`ifdef WI_FPUFAST
  assign hz_c = 1'b0;
`else
  assign hz_c = ((i_ws == 3'd1) & cal[3]) | ((i_ws == 3'd2) & cal[2]) | ((i_ws == 3'd3) & cal[8]) | ((i_ws == 3'd4) & cal[5]);   // the clock this result would land in is taken
`endif
  // (|pend as a register, conservative by one clock: the OR of this clock's entries plus the one issued; an entry that ends shows one clock longer.
  // Only the exclusive operations look at it (they may start one clock late); the 32-input OR is off the issue decision's path and has no late input.)
  logic pend_nz;
`ifdef SH4_PIPE
  // A fast FIPR/FTRV can read its first operands on the final quick
  // write. All four FPR ports explicitly return NEW_DATA on collision.
  // Only relax the one-cycle scoreboard summary, never the other fences.
`ifndef FPU_FWD_MLAB
  initial $error("SH4_PIPE requires FPU_FWD_MLAB");
`endif
`ifndef FDIV_ND
  initial $error("SH4_PIPE requires FDIV_ND");
`endif
  logic vec_clear_q;
  always_ff @(posedge clk)
    vec_clear_q <= !rst && !(|(pend & ~fn_oh)) && !(i_tag && i_wn);
  wire vec_qw = vec_sel && vec_clear_q && qw_v && !pend_u && !xb &&
                !bg_iss_q && !bgs2 && !bg_v && st == S_IDLE &&
                take_read && !sq_sel && !(|cal[8:1]);
`ifndef SYNTHESIS
  always_ff @(posedge clk) if (!rst) begin
    if (vec_clear_q && |pend)
      $error("sh4_fpu: predicted empty scoreboard has live entries");
    if (vec_issue && pend_nz && !kill &&
          (!vec_qw || !we || wi != qw_i || wd != qw_d || cal != 9'd1 || pser))
      $error("sh4_fpu: invalid quick-result grant");
  end
`endif
  assign idle_all = (~pend_nz | vec_qw) & ~pend_u;
  logic ov_pass, ov_done;                           // may pass the vector / final vector result (below)
`else
  assign idle_all = ~pend_nz & ~pend_u;
  logic ov_pass;                                    // an exclusive FIPR / FTRV is in flight and this instruction may pass it (below)
`endif
`ifdef FDIV_ND
  // FDIV_ND (docs/fps15.md): a background divide / square root does not wait for an idle FPU: its operands and its destination are checked in the scoreboard (hz_r) and the
  // divider must be free (bgs2: started a clock ago, bg_v: running); the pipelined operations in flight go on beside it (the write port's arbitration, bg_col, is the same as for younger ones)
  logic bgs2;
  always_ff @(posedge clk) bgs2 <= bg_iss_q & ~kill & ~rst;
  assign hz = (i_cls != 3'd0) & ((xb & ~ov_pass) | bg_iss_q | ((i_isx | i_isd) & ~idle_all) | (i_isb & (hz_r | bgs2 | bg_v)) | ((i_isq | i_isp) & (hz_r | hz_u | hz_c)));
`else
  assign hz = (i_cls != 3'd0) & ((xb & ~ov_pass) | bg_iss_q | ((i_isx | i_isd | i_isb) & ~idle_all) | ((i_isq | i_isp) & (hz_r | hz_u | hz_c)));
`endif
  assign dbg_hz = {hz_c & (i_isq | i_isp) & ~hz_r & ~hz_u & ~xb, (hz_r | hz_u) & (i_isq | i_isp) & ~xb, (i_isx | i_isd | i_isb) & ~idle_all & ~xb, xb & (i_cls != 3'd0)};
`ifdef WI_FPUFAST
  assign x_fin = ~go_lv & ~go_r & (st_n == S_IDLE);
`else
`ifdef SH4_PIPE
  // A younger overlapping quick operation or load can be in E or M
  // when the vector finishes. It has its own tag and cannot own xb.
  assign x_fin = ((~go & ~go_r) | ov_done) & (st_n == S_IDLE);
`else
  assign x_fin = ~go & ~go_r & (st_n == S_IDLE);
`endif
`endif          // (the next state: the exclusive operation is done in the clock its last state is left)
  logic i_fire, i_tag;
  assign i_fire = i_iss & ~kill;          // (an operation issued in the clock a flush starts is discarded with it)
  assign i_tag  = i_fire & (i_isq | i_isp | i_isb);
`ifdef FPUOV
  // FPU_OV: a FIPR / FTRV runs alone in the FPU for 23 / 26 clocks, and the loads and FLDIs that follow it (the next vertex's coordinates, the 1.0 of the next
  // divide) wait for it for nothing: they read no register, and their write lands in the first clocks (issue + 2 / 3) while the sequencer writes its results only
  // from the 21st clock on (measured: xv_age 21 for a FIPR, 21 - 24 for a FTRV; xv_age counts the clocks since the vector operation issued; OVW keeps the write well before that). They must not write a register the
  // vector operation still reads or will write (its FVn, for FIPR also FVm; the other bank is the matrix) and the FPU must not be in the exceptions-enabled mode.
`ifdef SH4_PIPE
  // FPU_VEC_EARLY moves those serial writes to ages 19 and 19 - 22.
  // An overlapping load issued at age 8 still lands by age 11.
`endif
`ifdef FPUOV_DOT
  localparam int OVW = (FIPR_SER != 0) ? 8 : 6;       // FPUOV_DOT: also with the dot-product unit (its first write comes at the 12th clock: a load issued up to 6 clocks after it lands by the 9th)
`else
  localparam int OVW = 8;
`endif
`ifdef SH4_PIPE
`ifdef WI_FPUFAST
  wire ov_move = 1'b0;
  wire ov_tail = 1'b0;
  assign ov_done = 1'b0;
`else
  // Follow the last serial launch through the seven FMA stages.
  // The load (+3) or FLDI (+2) must land strictly AFTER the last
  // vector write, even for the same destination. Keep all the normal
  // issue, serialization, calendar and replay checks.
  logic [6:0] ov_end;
  wire ov_last = (FIPR_SER != 0) & lv & ~rd_act & (st == S_VEC);
  always_ff @(posedge clk)
    ov_end <= rst ? '0 : {ov_end[5:0], ov_last};
  assign ov_done = ov_end[6];
  wire ov_tail = ov_end[6] | ov_end[5] | (ov_end[4] & (i_ws == 3'd1));
  // The final serial launch uses the previous RF read. The RF is now
  // free, including the matrix and FIPR source. Relative to this launch
  // the vector writes at +4..7 (FTRV) or +7 (FIPR). FMOV writes at
  // issue +2, so allow issue at 0..1 (FIPR 0..4) and 6..7 only.
  // Only F_MOV is a quick FRm reader that writes FRn. Reject both RAW
  // and WAW with the vector output, per word, in the current FR bank.
  wire mov_raw = ~i_fm[4] & (i_fm[3:2] == xv_gn) & (xv_trv | (&i_fm[1:0]));
  wire mov_waw = ~i_fn[4] & (i_fn[3:2] == xv_gn) & (xv_trv | (&i_fn[1:0]));
  wire mov_slot = ov_last | ov_end[0] | (~xv_trv & (|ov_end[3:1])) | ov_end[5] | ov_end[6];
  wire ov_move = xv & ~pser & i_isq & i_rm & i_wn & mov_slot & ~mov_raw & ~mov_waw;
`ifdef VERILATOR
  logic mov_e;
  always_ff @(posedge clk) begin
    mov_e <= !rst && i_fire && ov_move;
    if (!rst && i_fire && ov_move && (sq_sel || rd_act || !take_read || ra[1] != i_phm || i_ws != 3'd2))
      $error("sh4_fpu: invalid overlapping FMOV read");
    if (!rst && mov_e && go && (g_fop != F_MOV || lv))
      $error("sh4_fpu: invalid overlapping FMOV execution");
  end
`endif
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst && (FIPR_SER != 0) && ov_done != vlast)
    $error("sh4_fpu: final serial FMA tag disagrees with vector completion");
`endif
`endif
  wire ov_safe = ov_tail | ((xv_age <= 5'(OVW)) &
                 ~((i_phn[4] ^ fr) | (i_phn[3:2] == xv_gn) | (~xv_trv & (i_phn[3:2] == xv_gm))));
  // FSCHG is the only non-writer in i_ov. It toggles the move size
  // without using the RF, switching banks or affecting the vector.
  wire ov_pass_q = i_ov & xv & ~ser_q & (ov_safe | ~i_wn);
`else
  wire ov_pass_q = i_ov & xv & ~ser_q & (xv_age <= 5'(OVW)) &
                   ~((i_phn[4] ^ fr) | (i_phn[3:2] == xv_gn) | (~xv_trv & (i_phn[3:2] == xv_gm)));
`endif
`ifdef FPUOV_DOT
`ifdef SH4_PIPE
  assign ov_pass = ov_pass_q | ov_move;
`else
  assign ov_pass = ov_pass_q;
`endif
`else
`ifdef SH4_PIPE
  assign ov_pass = (FIPR_SER != 0) & (ov_pass_q | ov_move);
`else
  assign ov_pass = (FIPR_SER != 0) & ov_pass_q;
`endif
`endif                       // (with the dot-product unit the first write comes at the 12th clock: not measured, not used)
  always_ff @(posedge clk) begin
    if (rst) begin xv <= 1'b0; xv_age <= 5'd0; end
    else if (i_fire & i_isx & i_vx[0]) begin xv <= 1'b1; xv_trv <= i_vx[1]; xv_gn <= i_fvn; xv_gm <= i_fvm; xv_age <= 5'd0; end
    else begin
      if (x_fin) xv <= 1'b0;
      if (xv_age != 5'd31) xv_age <= xv_age + 5'd1;
    end
  end
`ifdef VERILATOR
  // the sequencer's writes (S_VEC) never share a clock with a load / quick write landing behind it
  always_ff @(posedge clk) if (!rst && (ldw_v | qw_v) && (vres_v & (v_trv ? wr_on : ~vex))) $error("sh4_fpu: a load / quick write landed in a clock of a FIPR / FTRV result");
`endif
`else
  assign ov_pass = 1'b0;
`ifdef SH4_PIPE
  assign ov_done = 1'b0;
`endif
`endif
  // the three clocks after issue (E, M, W) of an operation with a write in flight: a flush has to take its scoreboard entry away
  logic        s1v, s2v, s3v, s1n, s2n, s3n, s1u, s2u, s3u;  logic [4:0] s1i, s2i, s3i;
  logic [31:0] s1m, s2m, s3m;             // s1i..s3i one-hot with their write flag (s*n), registered: a flush's clear is not behind a decoder
  logic        c1, c2, c3;
`ifdef WI_FPUFAST
  assign c1 = s1v & ftick0 & (kill | ~go_lv);
  assign c2 = s2v & ftick0 & kill;
  assign c3 = s3v & ftick0 & kill_rp;
`else
  assign c1 = s1v & (kill | ~go);         // in E: flushed, or killed in the issue-to-E step (a mispredicted branch's shadow)
  assign c2 = s2v & kill;                 // in M
  assign c3 = s3v & kill_rp;              // the load that missed (an exception does not take the older operation in W with it)
`endif
  logic [31:0] clr_k; logic clr_ku;
  // the scoreboard's next value with the issue in the last level only: the entries kept (the clears, from registers) and the entry the operation
  // would set (from the issue register's fields) are formed apart (keep), the late issue decision only picks (the issue -> pend was the worst path of
  // the area-technique fits). The issued entry is never cleared in its own clock (its write lands 2 clocks or more later): the order does not matter
  (* keep *) logic [31:0] p_set, p_hold;
  assign p_set  = ((i_isq | i_isp | i_isb) & i_wn) ? (32'd1 << i_phn) : 32'd0;
`ifdef FPU_FWD_MLAB
  // The early clear has already removed the entry by writeback. Only a
  // background divide has an unpredictable landing and clears it there.
  assign p_hold = pend & ~fn_oh & ~({32{bg_wr}} & (32'd1 << bg_wi)) & ~clr_k;
`else
  assign p_hold = pend & ~((ldw_v | qw_v | p_wr) ? (32'd1 << (ldw_v ? ldw_i : qw_v ? qw_i : p_wi)) : 32'd0) & ~({32{bg_wr}} & (32'd1 << bg_wi)) & ~clr_k
`ifdef FPU_FWD
                  & ~fn_oh                 // (FPU_FWD: the register that lands in the next clock is cleared a clock early, the landing's own clear stays)
`endif
                  ;
`endif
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
`ifdef SH4_PIPE
    default: qimm = fma_b;                 // FMOV, FLDS
`else
    default: qimm = qr[1];                 // FMOV, FLDS
`endif
  endcase
  logic g_qw, g_lds;
  assign g_qw  = go & ~kill & (g_fop == F_MOV || g_fop == F_NEG || g_fop == F_ABS || g_fop == F_LDI0 || g_fop == F_LDI1 || g_fop == F_STS);
  assign g_lds = go & ~kill & (g_fop == F_LDS);
  logic        qw_v, lds_v; logic [4:0] qw_i; logic [31:0] qw_d;
  always_ff @(posedge clk) begin
    qw_v <= g_qw & ~rst;  qw_i <= phys(g_fn, fr);  qw_d <= qimm;
    lds_v <= g_lds & ~rst;
  end
  // pipelined operations: the tag (destination, FTRC) runs beside the operation through the unit (7 stages FMA, 4 stages FLOAT / FTRC)
  logic [6:0] ft_v;  logic [4:0] ft_i [7];
`ifdef FPUSHARE_FTRC
  logic [6:0] ft_f;                                                             // FTRC on the FMA unit: the result goes to FPUL
  always_ff @(posedge clk) begin
    ft_f[0] <= g_ftrc;
    for (int k = 1; k < 7; k++) ft_f[k] <= ft_f[k-1];
`ifdef SH4_PIPE
    if (go_pf && g_short) ft_f[3] <= g_ftrc;
    if (go_pf && g_add6) ft_f[1] <= 1'b0;
`endif
  end
`endif
  logic [3:0] mt_v, mt_f;  logic [4:0] mt_i [4];
  always_ff @(posedge clk) begin
    ft_v[0] <= go_pf & ~rst;  ft_i[0] <= phys(g_fn, fr);
    mt_v[0] <= go_pm & ~rst;  mt_i[0] <= phys(g_fn, fr);  mt_f[0] <= g_ftrc;
    ft_v[1] <= ft_v[0] & ~rst & ~kill_r;  mt_v[1] <= mt_v[0] & ~rst & ~kill_r;        // (kill_r: the flush of the clock the operation was in E)
    ft_i[1] <= ft_i[0];  mt_i[1] <= mt_i[0];  mt_f[1] <= mt_f[0];
    for (int k = 2; k < 7; k++) begin ft_v[k] <= ft_v[k-1] & ~rst; ft_i[k] <= ft_i[k-1]; end
`ifdef SH4_PIPE
    // The short product enters the tag pipe at index 3. Its kill
    // window is still the clock after execution, just as for index 0.
    if (go_pf && g_short) begin
      ft_v[0] <= 1'b0;
      ft_v[3] <= !rst;
      ft_i[3] <= phys(g_fn, fr);
    end
    if (short3 && kill_r) ft_v[4] <= 1'b0;
    // Skip tag 0. The flush still kills this instruction on the
    // edge after execute, before forwarding or a result is possible.
    if (go_pf && g_add6) begin
      ft_v[0] <= 1'b0;
      ft_v[1] <= !rst;
      ft_i[1] <= phys(g_fn, fr);
    end
    if (add6_r && kill_r) ft_v[2] <= 1'b0;
`endif
    for (int k = 2; k < 4; k++) begin mt_v[k] <= mt_v[k-1] & ~rst; mt_i[k] <= mt_i[k-1]; mt_f[k] <= mt_f[k-1]; end
  end
`ifdef SH4_PIPE
  always_ff @(posedge clk)
    fma_next_v <= ft_v[4] & ~ft_f[4] & ~rst;
`endif
  logic        p_fv, p_mv, p_wr; logic [4:0] p_wi; logic [31:0] p_wd; logic [5:0] p_fl;
  logic        pw_v; logic [4:0] pw_i;                                          // the writes that can end a scoreboard entry (loads, quick results, pipelined results: not the exclusive operations', which never set one): shallow, no state decode
  assign p_fv = fma_ov & ft_v[6];
  assign p_mv = ms_ov & mt_v[3];
`ifdef FPUSHARE_FTRC
  logic p_fu;                                                                   // an FTRC result lands (FPUL, no FPR)
  assign p_fu = p_fv & ft_f[6];
`ifdef SH4_PIPE
  always_ff @(posedge clk) begin
    qu1 <= !rst && i_tag && i_isq && i_wu;
    qu2 <= !rst && qu1 && go && !kill;
  end
  // p_fu is the live FTRC, past its replay window. FLDS from
  // the quick unit can also feed STS in its writeback clock.
  assign u_bypass = p_fu || lds_v;
  assign fpul_o = p_fu ? fma_res : lds_v ? qw_d : fpul;
`endif
  assign p_wr = p_fv & ~ft_f[6];
`else
  assign p_wr = p_fv | (p_mv & ~mt_f[3]);
`endif
  assign p_wi = p_fv ? ft_i[6] : mt_i[3];
  assign p_wd = p_fv ? fma_res : ms_res;
  assign p_fl = p_fv ? fma_fl : ms_fl;
`ifdef FPU_FWD
  // FPU_FWD: result forwarding (docs/fps15.md): a load / quick / pipelined result that lands in this cycle is what the issue stage reads for the register it writes, and the register is
  // not hazardous for the issue in this cycle: every dependent link of an FP chain is one clock shorter. The landing is known one clock ahead from tags that are registers (a
  // pipelined result: the tag one stage before the end; a quick result: the operation in E; a load: the one issued two clocks ago, a hit): the register that lands (cleared from pend a clock early), its
  // number and the source of the data are registers of their own, so the issue decision (hz) and the read bypass see flip-flops, not the write port's decode. A prediction that fails
  // (the quick operation or the load is flushed / replayed in this clock: kill) is harmless: the instruction that would have used it is flushed in the same clock.
  logic        fwd_v; logic [4:0] fwd_i; logic [1:0] fwd_s; logic [31:0] fwd_d;          // fwd_s: 0 load, 1 quick, 2 pipelined
  logic        s1l, s2l;                                                                   // a load issued 1 / 2 clocks ago
  logic        fn_v; logic [4:0] fn_i; logic [1:0] fn_s;                                   // the landing of the next clock
`ifdef FPU_FWD_Q1
  logic        s1q;                                                                         // a quick operation with a destination FPR issued one clock ago (= the operation in E): a register, as s1l is
  wire         fn_q = s1q;                                                                  // (not 'go & the opcode's decode': e.u.fop -> fn_q -> the one-hot -> pend was a worst path; a flushed operation's consumer is flushed too)
`else
  wire         fn_q = go & (g_fop == F_MOV || g_fop == F_NEG || g_fop == F_ABS || g_fop == F_LDI0 || g_fop == F_LDI1 || g_fop == F_STS);   // (a quick result with a destination FPR, not FLDS; without kill: a late signal, and a flushed operation's consumer is flushed too)
`endif
`ifdef FPUSHARE_FTRC
  wire         fn_p = ft_v[5] & ~ft_f[5];  wire [4:0] fn_pi = ft_i[5];
`else
  wire         fn_p = ft_v[5] | (mt_v[2] & ~mt_f[2]);  wire [4:0] fn_pi = ft_v[5] ? ft_i[5] : mt_i[2];
`endif
  always_comb begin
    fn_v = s2l | fn_q | fn_p;
`ifdef FPU_FWD_Q1
    fn_i = s2l ? s2i : fn_q ? s1i : fn_pi;
    fn_oh = ({32{s2l}} & s2m) | ({32{fn_q}} & s1m) | ({32{fn_p}} & (32'd1 << fn_pi));       // (the one-hots of the issue stage's registers: no decoder behind the select)
`else
    fn_i = s2l ? s2i : fn_q ? phys(g_fn, fr) : fn_pi;
    fn_oh = fn_v ? (32'd1 << fn_i) : 32'd0;
`endif
    fn_s = s2l ? 2'd0 : fn_q ? 2'd1 : 2'd2;
  end
  always_ff @(posedge clk) begin
`ifdef FPU_FWD_Q1
    s1q <= i_tag & i_wn & (i_ws == 3'd2) & ~rst;
`endif
    s1l <= i_tag & i_wn & (i_ws == 3'd1) & ~rst;  s2l <= s1l & ~(kill | ~go) & ~rst;
    fwd_v <= fn_v & ~rst;  fwd_i <= fn_i;  fwd_s <= fn_s;
  end
  assign fwd_d = (fwd_s == 2'd0) ? ldw_d : (fwd_s == 2'd1) ? qw_d : p_wd;
`ifndef FPU_FWD_MLAB
  always_comb for (int i = 0; i < 4; i++) qb[i] = (fwd_v && fwd_i == ra[i]) ? fwd_d : q[i];
`endif
`ifdef FPST_E
  // FPST_E: the register that lands in the clock after next (a load issued one clock ago, a pipelined result two stages before its end; a quick result is known one clock ahead only): the stores' scoreboard drops it
`ifdef FPUSHARE_FTRC
  wire         fn2_p = ft_v[4] & ~ft_f[4];  wire [4:0] fn2_pi = ft_i[4];
`else
  wire         fn2_p = ft_v[4] | (mt_v[1] & ~mt_f[1]);  wire [4:0] fn2_pi = ft_v[4] ? ft_i[4] : mt_i[1];
`endif
  wire         fn2_v = s1l | fn2_p;  wire [4:0] fn2_i = s1l ? s1i : fn2_pi;
`ifdef FPU_HZQ
  always_ff @(posedge clk) begin fn2q_v <= fn2_v & ~rst; fn2q_i <= {fn2_i[4] ^ fr_nx, fn2_i[3:0]}; end
`ifdef SH4_PIPE
  // fn2_p is past replay and names the single scheduled producer.
  // On a load miss, the consumer is replayed with the load.
  always_ff @(posedge clk)
    e_valid <= (fn2_p | (s1l & go & ~kill)) & ~rst;
  always_ff @(posedge clk) if (take_read || st == S_CVA) begin
    e_as <= (st == S_CVA) ? 2'd1 : (i_iss && use_n && !i_r0) ? {1'b1, s2l} : 2'd0;
    e_bs <= (st == S_CVA) ? 2'd1 : (i_iss && use_m) ? {1'b1, s2l} : 2'd0;
  end
`endif
`else
  always_ff @(posedge clk) begin fn2q_v <= fn2_v & ~rst; fn2q_i <= fn2_i; end
`endif
`endif
`ifdef FPST_E
  // FPST_E (docs/fps15.md): the FP store's data is read in E (a fifth read port at the register the issue stage named, with the write data of a result that lands in this clock): a store
  // issues one clock earlier than its source register is in the file (hz_r: a store does not wait for the register that lands in the next clock)
  logic [4:0]  st_ra; logic [31:0] q5;
  always_ff @(posedge clk) st_ra <= ra[0];
`ifdef FPU_FWD_MLAB
`ifdef SH4_PIPE
  // Port 0 already reads the store's data in E. A store cannot issue
`else
  // Port 0 already holds the store's FPR address in E. A store cannot issue
`endif
  // while an exclusive operation holds that port.
  assign q5 = q[0];
`else
  sh4_fpu_rfport p5 (.clk, .ra(st_ra), .rd(q5), .we, .wi, .wd);
`endif
  assign st_data = (fwd_v && fwd_i == st_ra) ? fwd_d : q5;
`endif
`else
  always_comb for (int i = 0; i < 4; i++) qb[i] = q[i];
  assign fn_oh = 32'd0;
`ifdef FPST_E
  initial $error("FPST_E needs FPU_FWD");
`endif
`endif
`ifndef SH4_PIPE
`ifdef FPU_FWD_MLAB
  // Earlier issue can move a younger compare ahead of an older multiply
  // or background divide. The older flags still contribute to Flag.
  // The newest live arithmetic operation owns FPSCR.Cause. Its tag
  // moves to writeback with the result. Keep accumulating sticky flags
  // from every operation. Commit ownership only past the replay point.
  // From this point compare writes immediately, the misc unit
  // takes three clocks, and FMA takes six.
  logic [5:0] cause_pipe;
  logic cause_bg;
  always_ff @(posedge clk) begin
    if (rst) begin
      cause_bg <= 1'b0;
      cause_pipe <= '0;
    end else if (go_r && !kill_r && c_p) begin
      cause_bg <= 1'b0;
      cause_pipe <= op_cmp ? 6'd0 : op_ms ? 6'd4 : 6'd32;
    end else if (start && op_ds && !pser) begin
      cause_bg <= 1'b1;
      cause_pipe <= '0;
    end else begin
      cause_pipe <= {1'b0, cause_pipe[5:1]};
    end
  end
`endif
`endif
  // (st_ds = st == S_DS, a register of its own from st_n; du_v of S_DS spelled out: st -> its decode -> bg_wr -> the scoreboard was a worst path)
  logic  st_ds;
  wire   bg_wr = st_ds & bg_v & (ds_ov | ds_hold) & ~bg_col;                     // = (st == S_DS) & bg_v & du_v (only in a clock without another write: bg_col)
  assign pw_v = ldw_v | qw_v | p_wr | bg_wr;
`ifdef FPU_HZQ
  // the scoreboard of the next clock without the flush's clears (the clears are late: a flush leaves the issue register empty, and the clock after it the lookup is made on the cleared scoreboard): never fewer
  // bits than pend will have, so a hazard is never missed (checked in the simulation)
  function automatic logic [4:0] phys_n(input logic [4:0] f, input logic frb); phys_n = {f[4] ^ frb, f[3:0]}; endfunction
  wire [4:0]  h_pn = phys_n(i_fn, fr_nx), h_pm = phys_n(i_fm, fr_nx), h_p0 = phys_n(5'd0, fr_nx);          // the issue register's fields if it stays
  wire [4:0]  w_pn = phys_n(n_fn, fr_nx), w_pm = phys_n(n_fm, fr_nx);                                     // the decode's entry if it is loaded (R0: h_p0)
  wire [4:0]  o_dst = i_phn;
  // the lookup of a register in the scoreboard of the next clock: its bit, and no write clears it (the compares run beside the 32:1 selection: no decoder in front of it)
  function automatic logic lkp(input logic [4:0] x);
`ifdef FPU_FWD_MLAB
    lkp = pend[x] & ~((fn_v & (fn_i == x)) | (bg_wr & (bg_wi == x)));
`else
    lkp = pend[x] & ~((ldw_v & (ldw_i == x)) | (qw_v & (qw_i == x)) | (p_wr & (p_wi == x)) | (bg_wr & (bg_wi == x))
`ifdef FPU_FWD
                      | (fn_v & (fn_i == x))
`endif
                      );
`endif
  endfunction
  // (the two candidates are formed apart (keep), the late n_take only chooses)
  wire        o_cs = i_v & (i_isq | i_isp | i_isb) & i_wn;                                                     // (o_set without n_take)
  (* keep *) logic hq_nn, hq_nm, hq_n0, hq_hn, hq_hm, hq_h0;
  assign hq_nn = (n_rn | n_wn) & (lkp(w_pn) | (o_cs & (w_pn == o_dst)));
  assign hq_nm = n_rm & (lkp(w_pm) | (o_cs & (w_pm == o_dst)));
  assign hq_n0 = n_r0 & (lkp(h_p0) | (o_cs & (h_p0 == o_dst)));
`ifdef SH4_PIPE
  // A live issue entry that stalls cannot issue a new writer. Its two
  // hazard bits can only clear. FRCHG and writes of FPSCR drain decode
  // through srw_pend. A flushed entry does not survive to issue.
  function automatic logic still_pending(input logic h, input logic [4:0] x);
    return h && !(fn_v && fn_i == x) && !(bg_wr && bg_wi == x);
  endfunction
  assign hq_hn = still_pending(hzq_n,h_pn);
  assign hq_hm = still_pending(hzq_m,h_pm);
`ifdef VERILATOR
  // Compare every live hazard against the original two independent
  // scoreboard reads, including the clock immediately after a flush.
  logic ref_hz_n, ref_hz_m;
  always_ff @(posedge clk) begin
    ref_hz_n <= !rst && (n_take ? hq_nn : ((i_rn || i_wn) && lkp(h_pn)));
    ref_hz_m <= !rst && (n_take ? hq_nm : (i_rm && lkp(h_pm)));
    if (!rst && i_v && {ref_hz_n,ref_hz_m} !== {hzq_n,hzq_m})
      $error("sh4_fpu: held hazard changed n %d m %d expected %b got %b",i_fn,i_fm,
             {ref_hz_n,ref_hz_m},{hzq_n,hzq_m});
  end
`endif
`else
  assign hq_hn = (i_rn | i_wn) & lkp(h_pn);
  assign hq_hm = i_rm & lkp(h_pm);
`endif
  assign hq_h0 = i_r0 & lkp(h_p0);
  always_ff @(posedge clk) begin
    hzq_n <= ~rst & (n_take ? hq_nn : hq_hn);
    hzq_m <= ~rst & (n_take ? hq_nm : hq_hm);
    hzq_0 <= ~rst & (n_take ? hq_n0 : hq_h0);
  end
`endif
  assign pw_i = ldw_v ? ldw_i : qw_v ? qw_i : bg_wr ? bg_wi : p_wi;
`ifdef WI_FPUFAST
  assign qsc = (st == S_IDLE) & ~go_r & ~(|ft_v) & ~(|mt_v) & ~ldw_v & ~qw_v & ~lds_v & ~tw_p & ~t_we_x & ~rs1_q & ~tr_on & ~bg_v & ~ds_hold & ~rd_act & ~sq_sel & ~lv & ~(|lchq) & ~st_ds;
  assign busy = xb | (|pend) | pend_u | go_lv | go_r | (st != S_IDLE) | ldw_v | qw_v | lds_v;
`else
  assign busy = xb | (|pend) | pend_u | go | go_r | (st != S_IDLE) | ldw_v | qw_v | lds_v;
`endif
`ifdef VERILATOR
  // the calendar must have promised every write that happens, and nothing else may write in the same clock
  always_ff @(posedge clk) if (!rst) begin
`ifdef WI_FPUFAST
    // (the calendar counts ticks from the issue; the operation starts a core clock later: not used)
`else
`ifdef SH4_PIPE
    if (go_pf && g_add6 && (g_short || ft_v[0] || g_fmaop[1] ||
                              (g_fop != F_ADD && g_fop != F_SUB) || (|g_kind)))
      $error("sh4_fpu: invalid short add tag or collision");
    if (add6_r && (!ft_v[1] || ft_f[1]))
      $error("sh4_fpu: missing add tag before cancellation");
    if (go_pf && (|g_kind) && !g_short) $error("sh4_fpu: conversion missing its tag");
    if (go_pf && g_short && ft_v[2]) $error("sh4_fpu: conversion or multiply tag collision");
    if (p_fu && !cal[0]) $error("sh4_fpu: FTRC missing its reservation");
    if (ft_v[6] && !fma_ov) $error("sh4_fpu: missing arithmetic result");
    if (i_fire && i_ru && pend_u && !kill && !(u_bypass || (i_wn && fpul_wr)))
      $error("sh4_fpu: FPUL source issued without its write");
    if (i_fire && i_wu && pend_u && !kill)
      $error("sh4_fpu: FPUL WAW hazard");
    if ((p_fu && (lds_v || fpul_wr)) || (lds_v && fpul_wr))
      $error("sh4_fpu: multiple writes to FPUL");
`endif
    if ((ldw_v | qw_v | p_wr) & ~cal[0]) $error("sh4_fpu: a write landed in a clock the calendar did not reserve");
`ifdef SH4_PIPE
    if (vec_first && (!g_x || pser || !sq_sel || st != S_IDLE || go_pf || go_pm || tr_on || lv ||
                      (g_fop != F_IPR && g_fop != F_TRV)))
      $error("sh4_fpu: invalid early vector launch");
    if (vec_m && (!start || !op_vec || lv != v_trv || !sq_sel || sq_ri != vidx(v_trv, v_fvn, v_fvm, 5'd2)))
      $error("sh4_fpu: early vector launch disagrees with exclusive start");
`endif
`endif
    if (((ldw_v ? 1 : 0) + (qw_v ? 1 : 0) + (p_wr ? 1 : 0)) > 1) $error("sh4_fpu: two overlapped writes in one clock");
    if ((ldw_v | qw_v | p_wr) & (((st != S_IDLE) & ~((st == S_DS) & bg_v) & ~((st == S_VEC) & ~p_wr)) | (start & ~((c_fop == F_DIV || c_fop == F_SQRT) & ~pser)))) $error("sh4_fpu: an overlapped write during an exclusive operation");
    if (st_ds != (st == S_DS) || bg_wr != ((st == S_DS) & bg_v & du_v)) $error("sh4_fpu: st_ds / bg_wr disagree with the state");
    if (bg_wr & (ldw_v | qw_v | p_wr)) $error("sh4_fpu: a background divide's write with another write");
    if (!rst && !pend_nz && (|pend)) $error("sh4_fpu: pend_nz 0 with pend %h", pend);
`ifdef FPU_FWD_MLAB
`ifdef SH4_PIPE
    if ((!e_fwd[0] && fma_a != qr[0]) || (!e_fwd[1] && fma_b != qr[1])) $error("sh4_fpu: scalar operand changed without forwarding");
    if (go && !kill && (|e_fwd) && !(p_wr || ldw_v)) $error("sh4_fpu: missing scalar bypass result");
    if (pw_v && !bg_wr && pend[pw_i] && !(s1v && s1n && s1i == pw_i && (e_fwd[2] || e_fwd[0])))
`else
    if (!rst && pw_v && !bg_wr && pend[pw_i])
`endif
      $error("sh4_fpu: ordinary writeback to FR%0d missed its early clear", pw_i);
`endif
    if (bg_wr & ~pend[bg_wi]) $error("sh4_fpu: a background divide's write without its scoreboard entry");
  end
`endif

`ifdef WI_FPUFAST
`ifdef VERILATOR
  // the fast ticks must have finished every operation by the core's next edge
  integer nidle_warn = 0;
  always @(posedge clk) if (ftick0 && !rst && st != S_IDLE && nidle_warn < 5) begin nidle_warn <= nidle_warn + 1; $display("WI_FPUFAST: the FPU is not idle at the core's edge (st %0d, op %0d)", st, c_fop); end
`endif
`endif
`ifdef WI_FPUDBG
  integer dbg_cc = 0; logic [31:0] fpul_dbg;
`ifdef WI_FPUFAST
  wire DBGQR = ftick0;
`else
  wire DBGQR = 1'b1;
`endif
  always @(posedge clk) begin
`ifdef WI_FPUFAST
    if (ftick0) dbg_cc <= dbg_cc + 1;
`else
    dbg_cc <= dbg_cc + 1;
`endif
    if (ld_v) $display("c%0d LDV fn=%0d d=%h fr=%b", dbg_cc, ld_fn, ld_data, fr);
    if (we) $display("c%0d W wi=%0d wd=%h", dbg_cc, wi, wd);
    if (go) $display("c%0d GO fop=%0d fn=%0d fm=%0d", dbg_cc, g_fop, g_fn, g_fm);
    if (i_iss) $display("c%0d ISS cls=%0d fn=%0d fm=%0d", dbg_cc, i_cls, i_fn, i_fm);
    if (p_fu | fpul_wr | lds_v) $display("c%0d FPUL p_fu=%b fpul_wr=%b lds=%b res=%h pend_u=%b", dbg_cc, p_fu, fpul_wr, lds_v, fma_res, pend_u);
    if (pend_u != 0 || i_tag) $display("c%0d t=%0d pend_u=%b i_tag=%b i_cls=%0d xb=%b st=%0d", dbg_cc, $time, pend_u, i_tag, i_cls, xb, st);
    if (DBGQR && dbg_cc >= 88 && dbg_cc <= 92) $display("c%0d QR q0=%h q1=%h qr0=%h qr1=%h ra0=%0d ra1=%0d sq_sel=%b g_x=%b i_ri=%h", dbg_cc, q[0], q[1], qr[0], qr[1], ra[0], ra[1], sq_sel, g_x, i_ri);
    if (dbg_cc >= 91 && dbg_cc <= 92 && (|ft_v || fma_ov || fma_v)) $display("c%0d FMA fma_v=%b ov=%b ft_v=%b go_pf=%b g_sf=%b kind=%b res=%h ft_f=%b kill_r=%b", dbg_cc, fma_v, fma_ov, ft_v, go_pf, g_sf, g_kind, fma_res, ft_f, kill_r);
    if (fpul != fpul_dbg) $display("c%0d FPULCHG %h -> %h p_fu=%b st=%0d c_fop=%0d du_v=%b", dbg_cc, fpul_dbg, fpul, p_fu, st, c_fop, du_v);
    fpul_dbg <= fpul;
    if (fpscr_wr | (go & g_fop == F_SCHG)) $display("c%0d FPSCR sz=%b fpscr_wr=%b", dbg_cc, sz, fpscr_wr);
  end
`endif
  // the write port: data and index chosen by registered state only (the load data is registered: ld_v only enables
  // the write in the next cycle); flags and the comparator only decide the enable
  always_comb begin
    we = ldw_v | qw_v | p_wr | (start & c_imm) | (du_v & ~du_ex & res_fpr) | (st == S_WR2) | (st == S_TW0) | (st == S_TW1) | (vres_v & (v_trv ? wr_on : ~vex));
    if (ldw_v) begin wi = ldw_i; wd = ldw_d; end
    else if (qw_v) begin wi = qw_i; wd = qw_d; end
    else if (p_fv | p_mv) begin wi = p_wi; wd = p_wd; end
    else case (st)
      S_IDLE:  begin wi = phys({c_fn[4:1], c_fn[0] & (c_fop != F_CNVSD)}, fr); wd = imm_wd; end
      S_WR2:   begin wi = phys({c_fn[4:1], 1'b1}, fr); wd = {lo3, 29'd0}; end
      S_TW0:   begin wi = phys({c_fn[4:1], 1'b0}, fr); wd = tr_sin; end
      S_TW1:   begin wi = phys({c_fn[4:1], 1'b1}, fr); wd = tr_cos; end
      S_VEC:   begin wi = phys({1'b0, v_fvn, v_trv ? vgot[1:0] : 2'd3}, fr); wd = vres; end
      default: if (bg_v) begin wi = bg_wi; wd = du_res; end                       // (a background divide: S_DS)
               else begin wi = phys({c_fn[4:1], c_fn[0] & ~c_pr}, fr); wd = c_pr ? wide[63:32] : du_res; end
    endcase
  end

  // next state
  always_comb begin
    st_n = st;
    case (st)
      S_IDLE: if (start) begin
        if (c_fop == F_CNVSD)           st_n = S_WR2;
        else if (dbl)                   st_n = S_CVA;
        else if (op_fmu)                st_n = S_FMA;
        else if (op_ds)                 st_n = S_DS;
        else if (op_ms)                 st_n = S_MS;
        else if (op_vec)                st_n = S_VEC;
        else if (c_fop == F_SCA)        st_n = S_TRG;
      end
      S_CVA: st_n = S_CVT;
      S_CVT: st_n = op_fmu ? S_FMA : op_ds ? S_DS : op_ms ? S_MS : S_IDLE;
      S_FMA, S_DS, S_MS: if (du_v) st_n = (!du_ex && c_pr && res_fpr) ? S_WR2 : S_IDLE;
      S_WR2: st_n = S_IDLE;
      S_TRG: if (tr_done) st_n = S_TW0;
      S_TW0: st_n = S_TW1;
      S_TW1: st_n = S_IDLE;
      S_VEC: if (vlast && (!v_trv || wr_on || vex)) st_n = S_IDLE;
      default: st_n = S_IDLE;
    endcase
  end

  always_ff @(posedge clk) begin
`ifdef SH4_PIPE
    // The exclusive compare data is observed only on a valid T write.
    // Keep the enable on t_we_x and off the data-register feedback path.
    t_val_x <= cmp_tr;
`endif
    t_we_x <= 1'b0; lv <= 1'b0; lchq <= 2'd0;
    tw_p <= go & g_isp & (g_fop == F_CMPEQ || g_fop == F_CMPGT) & ~rst;
`ifndef SH4_PIPE
`ifndef FPU_FWD_MLAB
    tv_p <= cmp_t32;
`endif
`endif
    ldw_v <= ld_v & ~rst; ldw_i <= phys(ld_fn, fr); ldw_d <= ld_data;
    if (exc_ack) exc_v <= 1'b0;
    tpend_q <= ~rst & go & ~g_isp & (g_fop == F_CMPEQ || g_fop == F_CMPGT);       // (a pipelined FCMP writes T in the clock after E: nothing to wait for)
`ifdef SH4_PIPE
    // Early serial path: step 0 launches in E. Read step 1 in E
    // (FIPR has a bubble), then let the usual sequencer take step 2.
    if (go && (g_fop == F_IPR || g_fop == F_TRV)) begin
      sq_sel <= 1'b1;
      sq_ri <= vidx(g_fop == F_TRV, g_fvn, g_fvm, vec_e ? 5'd2 : 5'd0);
      if (vec_first && g_fop == F_TRV) begin lv <= 1'b1; lch <= 2'd1; lchq <= 2'd1; end
    end else begin
      sq_sel <= vec_issue;
      if (vec_sel) sq_ri <= vidx(i_vx[1], i_fvn, i_fvm, 5'd1);
    end
`else
    // sequencer reads: the first one is set up while the micro-op is in E
    if (go && (g_fop == F_IPR || g_fop == F_TRV)) begin sq_sel <= 1'b1; sq_ri <= vidx(g_fop == F_TRV, g_fvn, g_fvm, 5'd0); end
    else sq_sel <= 1'b0;
`endif
    if (rst) begin
      ser_q <= 1'b0; fr <= 1'b0; sz <= 1'b0; pr <= 1'b0; dn <= 1'b1; cause <= 6'd0; enable <= 5'd0; flagr <= 5'd0; rm <= 2'b01;
      st <= S_IDLE; st_ds <= 1'b0; exc_v <= 1'b0; rd_act <= 1'b0; sq_sel <= 1'b0; rs2 <= 1'b0; bg_v <= 1'b0; ds_hold <= 1'b0; bg_iss_q <= 1'b0;
      pend <= 32'd0; pend_nz <= 1'b0; pend_u <= 1'b0; cal <= 9'd0; xb <= 1'b0; s1v <= 1'b0; s2v <= 1'b0; s3v <= 1'b0;
    end else begin
      st <= st_n; st_ds <= st_n == S_DS;
      // ---- a background divide: started from E (its class: the same decision as the issue stage's, pser unchanged since), done at its write
      if (start && (c_fop == F_DIV || c_fop == F_SQRT) && !pser) begin bg_v <= 1'b1; bg_wi <= phys(c_fn, fr); end
      else if (bg_wr) bg_v <= 1'b0;
      if (bg_v && st == S_DS && ds_ov && bg_col) ds_hold <= 1'b1;
      else if (bg_wr) ds_hold <= 1'b0;
      // ---- overlap bookkeeping (scoreboard, calendar, exclusive operation in flight)
      xb <= (i_fire & i_isx) | (xb & ~x_fin);
`ifdef WI_FPUFAST
      if (ftick0) bg_iss_q <= i_fire & i_isb;
`else
      bg_iss_q <= i_fire & i_isb;
`endif
`ifdef WI_FPUFAST
      if (ftick0) begin                       // (the E / M / W tracking steps once per core clock)
`endif
      s1v <= i_tag & (i_wn | i_wu);  s1i <= i_phn;  s1n <= i_wn;  s1u <= i_wu;
      s2v <= s1v;  s2i <= s1i;  s2n <= s1n;  s2u <= s1u;
      s3v <= s2v;  s3i <= s2i;  s3n <= s2n;  s3u <= s2u;
      s1m <= i_wn ? (32'd1 << i_phn) : 32'd0;  s2m <= s1m;  s3m <= s2m;
`ifdef WI_FPUFAST
      end
`endif
      // (the background divide's write, late, only masks its register's bit: decoded from bg_wi, a register; the other writes share one decoder)
      pend <= p_hold | ({32{i_fire}} & p_set);
      // (the issued entry: a same-clock clear of its own register cannot happen, its write lands 2 clocks or more later; clr_k takes only older ones)
      pend_nz <= (|pend) | (i_tag & i_wn);
`ifdef FPUSHARE_FTRC
      pend_u <= (pend_u | (i_tag & i_wu)) & ~(fpul_wr | lds_v | p_fu | clr_ku);
`else
      pend_u <= (pend_u | (i_tag & i_wu)) & ~(fpul_wr | lds_v | (p_mv & mt_f[3]) | clr_ku);
`endif
`ifdef SH4_PIPE
      cal <= {1'b0, cal[8:1]} | (i_tag & (i_ws == 3'd1) ? 9'd4 : 9'd0) | (i_tag & (i_ws == 3'd2) ? 9'd2 : 9'd0) | (i_tag & (i_ws == 3'd3) ? (i_add6 ? 9'd64 : 9'd128) : 9'd0)
             | (i_tag & (i_ws == 3'd5) ? (i_short ? 9'd16 : 9'd128) : 9'd0)
             | (i_tag & (i_ws == 3'd4) ? 9'd16 : 9'd0);
`else
      cal <= {1'b0, cal[8:1]} | (i_tag & (i_ws == 3'd1) ? 9'd4 : 9'd0) | (i_tag & (i_ws == 3'd2) ? 9'd2 : 9'd0) | (i_tag & (i_ws == 3'd3) ? 9'd128 : 9'd0) | (i_tag & (i_ws == 3'd4) ? 9'd16 : 9'd0);
`endif
      // ---- control register writes
      // FPUL: the selects are formed from registered state with as few terms as possible (start: one AND of registers)
      if (fpul_wr)  fpul <= cw_data;
      if (lds_v)    fpul <= qw_d;                                 // FLDS FRm,FPUL (issue + 2; the quick result register holds FRm)
`ifdef FPUSHARE_FTRC
      if (p_fu) fpul <= fma_res;                                  // FTRC through the pipelined path (FMA unit)
`else
      if (p_mv & mt_f[3]) fpul <= ms_res;                         // FTRC through the pipelined path
`endif
      if (start & (c_fop == F_CNVDS) & ~dbl) fpul <= qr[1];
      if (du_v & ~du_ex & (c_fop == F_FTRC) & ~bg_wr) fpul <= du_res;          // (bg_wr: the result is a background divide's, c_fop a younger operation's)
      if ((st == S_CVT) & (c_fop == F_CNVDS) & ~(c_cf[FE] | (|(c_cf[4:0] & enable)))) fpul <= qr[1];
      if (fpscr_wr) begin
        fr <= cw_data[21]; sz <= cw_data[20]; pr <= cw_data[19]; dn <= cw_data[18]; cause <= cw_data[17:12];
        enable <= cw_data[11:7]; flagr <= cw_data[6:2]; rm <= cw_data[1:0];
        ser_q <= ~cw_data[18] | (|cw_data[11:7]);
      end
      if (st == S_CVA) c_cf <= cvcf;                 // the conversion flags (PR = 1)
      // ---- start
      if (start_q) begin                              // FRCHG / FSCHG: no operand, nothing in flight depends on them (the scoreboard holds physical registers; the decode waits for the commit)
        if (c_fop == F_RCHG) fr <= ~fr;
        if (c_fop == F_SCHG) sz <= ~sz;
      end
      if (start) begin
        c_pr <= pr; c_cf <= 6'd0;
        vgot <= 3'd0; facc <= 6'd0; wr_on <= ~ser_q;
        case (c_fop)
          F_CNVSD: lo3 <= wfpul[31:29];
          default: ;
        endcase
      end
      if (rs1_done) rs2 <= 1'b1;
      else if ((st == S_DS) & ds_ov & rs2) rs2 <= 1'b0;
      // ---- pipelined results: the flags of the operation (none can raise an exception: DN = 1, no enable bit)
`ifdef SH4_PIPE
      if (p_fv | p_mv) begin
        if (cause_pipe[0]) cause <= p_fl;
        flagr <= flagr | p_fl[4:0];
      end
`else
`ifdef FPU_FWD_MLAB
      if (p_fv | p_mv) begin
        if (cause_pipe[0]) cause <= p_fl;
        flagr <= flagr | p_fl[4:0];
      end
`else
      if (p_fv | p_mv) begin cause <= p_fl; flagr <= flagr | p_fl[4:0]; end
`endif
`endif
      // ---- scalar results
      if (dv) begin
`ifdef SH4_PIPE
        if (!bg_wr || cause_bg) cause <= dfl;
        flagr <= flagr | dfl[4:0] | ((p_fv | p_mv) ? p_fl[4:0] : 5'd0);
`else
`ifdef FPU_FWD_MLAB
        if (!bg_wr || cause_bg) cause <= dfl;
        flagr <= flagr | dfl[4:0] | ((p_fv | p_mv) ? p_fl[4:0] : 5'd0);
`else
        cause <= dfl; flagr <= flagr | dfl[4:0] | ((p_fv | p_mv) ? p_fl[4:0] : 5'd0);
`endif
`endif
        if (cur_ex) exc_v <= 1'b1;
        else begin
`ifdef SH4_PIPE
          if (op_cmp & ~c_p & ~bg_wr) t_we_x <= 1'b1;
`else
          if (op_cmp & ~c_p & ~bg_wr) begin t_we_x <= 1'b1; t_val_x <= cmp_tr; end
`endif
          lo3 <= wide[31:29];
        end
      end
      // ---- inner products: reads, then the results (FTRV with exceptions possible: a first pass without writes)
      if ((start && op_vec) || (st == S_VEC && rd_act)) begin
        logic [4:0] p;
`ifdef SH4_PIPE
        p = start ? (vec_m ? 5'd2 : 5'd0) : pc;
`else
        p = start ? 5'd0 : pc;
`endif
        lv <= vvalid(v_trv, p); lch <= vchain(p); lchq <= vvalid(v_trv, p) ? vchain(p) : 2'd0;
        if (p == vlast_p(v_trv)) rd_act <= 1'b0;
        else begin rd_act <= 1'b1; sq_sel <= 1'b1; sq_ri <= vidx(v_trv, v_fvn, v_fvm, p + 5'd1); pc <= p + 5'd1; end
      end
      if (vres_v) begin
        facc <= facc_n; vgot <= vgot + 3'd1;
        if (vlast) begin
          cause <= facc_n; flagr <= flagr | facc_n[4:0];
          if (!(v_trv && wr_on) && vex) exc_v <= 1'b1;
          else if (v_trv && !wr_on) begin                                   // no exception: run again, writing
            wr_on <= 1'b1; vgot <= 3'd0; facc <= 6'd0; pc <= 5'd0; rd_act <= 1'b1;
            sq_sel <= 1'b1; sq_ri <= vidx(1'b1, v_fvn, v_fvm, 5'd0);
          end
        end
      end
    end
  end
  // the rerun of FTRV: the first read happens in the cycle after the restart (st == S_VEC, rd_act, pc = 0)

endmodule

// one read port of the FPR file: a 32 x 32 MLAB array (written identically in every port)
module sh4_fpu_rfport (
`ifdef FPU_FWD_MLAB
  input  logic        take_read,
`endif
  input  logic        clk,
  input  logic [4:0]  ra,
  output logic [31:0] rd,
  input  logic        we,
  input  logic [4:0]  wi,
  input  logic [31:0] wd
);
`ifdef FPU_FWD_MLAB
  // A dependent issue may read the register written on this edge. Request
  // NEW_DATA explicitly. Inferring this behavior on Quartus 25.1 can
  // expand each 32 x 32 array into 1,024 registers.
`ifndef VERILATOR
  altsyncram #(
    .operation_mode("DUAL_PORT"), .intended_device_family("Cyclone V"),
    .ram_block_type("MLAB"), .read_during_write_mode_mixed_ports("NEW_DATA"),
    .width_a(32), .widthad_a(5), .numwords_a(32), .width_byteena_a(1),
    .width_b(32), .widthad_b(5), .numwords_b(32), .width_byteena_b(1),
    .address_reg_b("CLOCK0"), .outdata_reg_b("UNREGISTERED"),
    .power_up_uninitialized("TRUE")
  ) mem (
    .clock0(clk), .wren_a(we), .address_a(wi), .data_a(wd), .address_b(ra),
    .addressstall_b(~take_read), .q_b(rd), .clocken0(1'b1), .clocken1(1'b1),
    .clocken2(1'b1), .clocken3(1'b1), .byteena_a(1'b1), .byteena_b(1'b1),
    .clock1(1'b1), .rden_a(1'b1), .rden_b(1'b1), .data_b(32'd0),
    .addressstall_a(1'b0), .aclr0(1'b0), .aclr1(1'b0), .wren_b(1'b0)
  );
`else
  logic [4:0] read_addr;
  logic [31:0] m [0:31];
  always_ff @(posedge clk) begin
    if (we) m[wi] <= wd;
    if (take_read) read_addr <= ra;
  end
  assign rd = m[read_addr];
`endif
`else
  (* ramstyle = "MLAB, no_rw_check" *) logic [31:0] m [0:31];
  always_ff @(posedge clk) if (we) m[wi] <= wd;
  assign rd = m[ra];
`endif
endmodule
