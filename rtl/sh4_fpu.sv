// SH-4 FPU controller: 32 single-precision registers in two banks (FPR file in MLAB), FPSCR, FPUL, and the
// sequencing of the arithmetic units (sh4_fpu_fma / _divsqrt / _misc / _dot).
//
// One FPU computation is in flight at a time (the issue logic of the core waits for 'busy'); the integer
// instructions keep running. FPSCR.PR = 1 operations convert their double operands to single, compute in single and
// widen the result back (docs/fpu.md); FCMP on doubles compares the 64 bits exactly.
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
  input  logic        exc_ack
);
  import sh4_pkg::*;
  import sh4_fp_pkg::*;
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

  // ------------------------------------------------------------ FPR file: 4 read ports, 2 write ports
  logic [4:0]   ri [4];
  logic [127:0] rd_data; logic [19:0] rd_idx;
  logic         we0, we1; logic [4:0] wi0, wi1; logic [31:0] wd0, wd1;
  logic [31:0]  q0, q1, q2, q3;
  sh4_regfile #(.NR(4)) fpr (.clk, .rd_idx(rd_idx), .rd_data(rd_data), .we0, .wi0, .wd0, .we1, .wi1, .wd1);
  assign {q3, q2, q1, q0} = rd_data;
  assign rd_idx = {phys(ri[3], fr), phys(ri[2], fr), phys(ri[1], fr), phys(ri[0], fr)};

  // ------------------------------------------------------------ units
  logic        fma_v; logic [1:0] fma_op; logic [31:0] fma_a, fma_b, fma_c;
  logic        fma_ov; logic [31:0] fma_res; logic [5:0] fma_fl;
  sh4_fpu_fma fma (.clk, .rst, .in_v(fma_v), .in_op(fma_op), .in_a(fma_a), .in_b(fma_b), .in_c(fma_c), .in_rm(rm[0]), .in_dn(dn),
                   .out_v(fma_ov), .out_res(fma_res), .out_flags(fma_fl));
  logic        ds_v, ds_sqrt, ds_busy, ds_ov; logic [31:0] ds_a, ds_b, ds_res; logic [5:0] ds_fl;
  sh4_fpu_divsqrt dsq (.clk, .rst, .in_v(ds_v), .in_sqrt(ds_sqrt), .in_a(ds_a), .in_b(ds_b), .in_rm(rm[0]), .in_dn(dn),
                       .busy(ds_busy), .out_v(ds_ov), .out_res(ds_res), .out_flags(ds_fl));
  logic        ms_v; logic [1:0] ms_op; logic [31:0] ms_a, ms_b; logic ms_ov, ms_t; logic [31:0] ms_res; logic [5:0] ms_fl;
  sh4_fpu_misc msc (.clk, .rst, .in_v(ms_v), .in_op(ms_op), .in_a(ms_a), .in_b(ms_b), .in_rm(rm[0]), .in_dn(dn),
                    .out_v(ms_ov), .out_res(ms_res), .out_flags(ms_fl), .out_t(ms_t));
  logic        dt_v, dt_ov; logic [127:0] dt_x, dt_y; logic [31:0] dt_res; logic [5:0] dt_fl;
  sh4_fpu_dot #(.PAR(4)) dot (.clk, .rst, .in_v(dt_v), .in_x(dt_x), .in_y(dt_y), .in_rm(rm[0]), .in_dn(dn), .ready(),
                   .out_v(dt_ov), .out_res(dt_res), .out_flags(dt_fl));

  // ------------------------------------------------------------ sequencing state
  typedef enum logic [3:0] {S_IDLE, S_PRE, S_FMA, S_DS, S_MS, S_FIN, S_IPR, S_IPX, S_TRV, S_DOTW, S_WB1, S_WB2} st_t;
  st_t st;
  logic [4:0]  c_fop; logic [4:0] c_fn; logic c_pr; logic [31:0] c_pc; logic [5:0] c_cf;
  logic [1:0]  c_fvn; logic [1:0] c_fvm_r; logic [2:0] row; logic [2:0] got;
  logic        ph;                       // S_PRE: operands converted, launch next cycle
  logic [31:0] qr [4];                   // FPR read data, registered every cycle
  logic [31:0] qs [4];                   // ... the operands of the operation being started
  logic [31:0] opn_r, opm_r; logic [5:0] opcf_r;
  logic [31:0] ys [4];
  logic [31:0] ft [4];
  logic [5:0]  facc;
  logic [31:0] f_res; logic [5:0] f_fl; logic f_t;      // result of an immediate-with-flags operation (S_FIN)
  logic        ldpend;
  // the command of the micro-op in E is registered (cm_*) and acted on one cycle later, unless it was flushed
  logic        go_r, kill_r, go_q;
  logic [4:0]  cm_fop, cm_fn; logic [1:0] cm_fvn, cm_fvm; logic [31:0] cm_pc; logic [31:0] cm_q [4];
  always_ff @(posedge clk) begin
    go_r <= go & ~rst; kill_r <= kill;
    cm_fop <= g_fop; cm_fn <= g_fn; cm_fvn <= g_fvn; cm_fvm <= g_fvm; cm_pc <= g_pc;
    for (int i = 0; i < 4; i++) cm_q[i] <= qr[i];
  end
  assign go_q  = go_r & ~kill_r;
  assign busy  = (st != S_IDLE) | ldpend | we0 | we1 | go_r;   // a register write is still landing
  assign tpend = ((st != S_IDLE) && (c_fop == F_CMPEQ || c_fop == F_CMPGT)) || (go_r && (cm_fop == F_CMPEQ || cm_fop == F_CMPGT));

  // read-index selection: an instruction in the issue stage reads its operands (registered into qr); the sequencer's own
  // reads (second vector of FIPR, matrix rows of FTRV) take over while it is busy
  function automatic logic is_dbl(input logic p, input logic [4:0] op);
    is_dbl = p && (op == F_ADD || op == F_SUB || op == F_MUL || op == F_DIV || op == F_SQRT ||
                   op == F_CMPEQ || op == F_CMPGT || op == F_FTRC || op == F_CNVDS);
  endfunction
  always_comb begin
    for (int i = 0; i < 4; i++) ri[i] = i_ri[5*i +: 5];
    if (st == S_IPR) for (int i = 0; i < 4; i++) ri[i] = {1'b0, c_fvm_r, 2'(i)};             // FIPR: the vector FVm
    if (st == S_TRV) for (int i = 0; i < 4; i++) ri[i] = {1'b1, 2'(i), row[1:0]};            // XMTRX row: XF[row + 4i]
  end
  always_ff @(posedge clk) begin qr[0] <= q0; qr[1] <= q1; qr[2] <= q2; qr[3] <= q3; end
  assign st_data = qr[0];

  // converted operands for PR = 1 (double -> single), from the operands held at the start of the operation
  logic c_dbl;  assign c_dbl = is_dbl(c_pr, c_fop);
  logic [63:0] dn_v, dm_v; logic [37:0] cvn, cvm;
  assign dn_v = {qs[0], qs[1]}; assign dm_v = {qs[2], qs[3]};
  assign cvn = d2s(dn_v, rm[0], dn);
  assign cvm = d2s(dm_v, rm[0], dn);
  logic [31:0] ln, lm; logic [5:0] lcf;                                       // operands of the launch
  assign ln  = ph ? opn_r : qs[0];
  assign lm  = ph ? opm_r : qs[1];
  assign lcf = ph ? opcf_r : 6'd0;
  logic [5:0] cvcf;                                                           // flags of the conversions
  always_comb begin
    cvcf = cvn[37:32] | cvm[37:32];
    if (c_fop == F_SQRT) cvcf = cvn[37:32];
    if (c_fop == F_FTRC || c_fop == F_CNVDS) cvcf = cvm[37:32];
  end

  // exact 64-bit compare of two doubles (FCMP with PR = 1)
  logic        dc_nan, dc_snan, dc_eq, dc_gt; logic [62:0] da, db; logic dza, dzb;
  always_comb begin
    da = dn_v[62:0]; db = dm_v[62:0];
    dc_nan  = (da > 63'h7FF0_0000_0000_0000) | (db > 63'h7FF0_0000_0000_0000);
    dc_snan = ((da > 63'h7FF0_0000_0000_0000) & dn_v[51]) | ((db > 63'h7FF0_0000_0000_0000) & dm_v[51]);
    dza = (da == 63'd0); dzb = (db == 63'd0);
    dc_eq = (dza & dzb) | (dn_v == dm_v);
    if (dn_v[63] != dm_v[63]) dc_gt = ~dn_v[63] & ~(dza & dzb);
    else if (!dn_v[63])       dc_gt = (da > db);
    else                      dc_gt = (da < db);
  end

  // ------------------------------------------------------------ result handling
  logic        done_v; logic [31:0] done_res; logic [5:0] done_fl; logic done_t;
  always_comb begin
    done_v = 1'b0; done_res = 32'd0; done_fl = 6'd0; done_t = 1'b0;
    case (st)
      S_FMA: begin done_v = fma_ov; done_res = fma_res; done_fl = fma_fl | c_cf; end
      S_DS:  begin done_v = ds_ov;  done_res = ds_res;  done_fl = ds_fl | c_cf; end
      S_MS:  begin done_v = ms_ov;  done_res = ms_res;  done_fl = ms_fl | c_cf; done_t = ms_t; end
      S_FIN: begin done_v = 1'b1;   done_res = f_res;   done_fl = f_fl;         done_t = f_t; end
      default: ;
    endcase
  end
  logic        cur_ex; logic [5:0] eff_fl;
  assign eff_fl = (st == S_DOTW) ? facc : done_fl;
  assign cur_ex = eff_fl[FE] | (|(eff_fl[4:0] & enable));
  logic [63:0] wide;
  logic [5:0]  facc_n;
  assign facc_n = facc | dt_fl;
  assign wide = s2d(done_res);

  always_ff @(posedge clk) begin
    t_we <= 1'b0; we0 <= 1'b0; we1 <= 1'b0;
    fma_v <= 1'b0; ds_v <= 1'b0; ms_v <= 1'b0; dt_v <= 1'b0;
    if (exc_ack) exc_v <= 1'b0;
    if (rst) begin
      ser_q <= 1'b0; fr <= 1'b0; sz <= 1'b0; pr <= 1'b0; dn <= 1'b1; cause <= 6'd0; enable <= 5'd0; flagr <= 5'd0; rm <= 2'b01;
      st <= S_IDLE; ldpend <= 1'b0; exc_v <= 1'b0; got <= 3'd0; row <= 3'd0; ph <= 1'b0;
    end else begin
      // ---- control register writes
      if (fpul_wr)  fpul <= cw_data;
      if (fpscr_wr) begin
        fr <= cw_data[21]; sz <= cw_data[20]; pr <= cw_data[19]; dn <= cw_data[18]; cause <= cw_data[17:12];
        enable <= cw_data[11:7]; flagr <= cw_data[6:2]; rm <= cw_data[1:0];
        ser_q <= ~cw_data[18] | (|cw_data[11:7]);
      end
      // ---- FP load completes
      if (ld_v) begin we1 <= 1'b1; wi1 <= phys(ld_fn, fr); wd1 <= ld_data; ldpend <= 1'b0; end

      case (st)
      // ---------------------------------------------------------------- start
      S_IDLE: if (go_q) begin
        c_fop <= cm_fop; c_fn <= cm_fn; c_pr <= pr; c_pc <= cm_pc; c_cf <= 6'd0; c_fvn <= cm_fvn; c_fvm_r <= cm_fvm; got <= 3'd0; row <= 3'd0; facc <= 6'd0; ph <= 1'b0;
        for (int i = 0; i < 4; i++) qs[i] <= cm_q[i];
        case (cm_fop)
          F_ADD, F_SUB, F_MUL, F_MAC, F_DIV, F_SQRT, F_FLOAT, F_FTRC, F_CMPEQ, F_CMPGT, F_CNVDS, F_CNVSD: st <= S_PRE;
          F_IPR: begin for (int i = 0; i < 4; i++) ys[i] <= cm_q[i]; st <= S_IPR; end
          F_TRV: begin for (int i = 0; i < 4; i++) ys[i] <= cm_q[i]; st <= S_TRV; end
          // ---- immediate, no flags
          F_MOV:  begin we0 <= 1'b1; wi0 <= phys(cm_fn, fr); wd0 <= cm_q[1]; end
          F_NEG:  begin we0 <= 1'b1; wi0 <= phys(cm_fn, fr); wd0 <= {~cm_q[0][31], cm_q[0][30:0]}; end
          F_ABS:  begin we0 <= 1'b1; wi0 <= phys(cm_fn, fr); wd0 <= {1'b0, cm_q[0][30:0]}; end
          F_LDI0: begin we0 <= 1'b1; wi0 <= phys(cm_fn, fr); wd0 <= 32'd0; end
          F_LDI1: begin we0 <= 1'b1; wi0 <= phys(cm_fn, fr); wd0 <= 32'h3F800000; end
          F_STS:  begin we0 <= 1'b1; wi0 <= phys(cm_fn, fr); wd0 <= fpul; end
          F_LDS:  fpul <= cm_q[1];
          F_RCHG: fr <= ~fr;
          F_SCHG: sz <= ~sz;
          F_LD:   ldpend <= ~ld_v;
          default: ;
        endcase
      end
      // ---------------------------------------------------------------- operand conversion and launch
      S_PRE: begin
        if (c_dbl && !ph) begin opn_r <= cvn[31:0]; opm_r <= cvm[31:0]; opcf_r <= cvcf; ph <= 1'b1; end
        else begin
          c_cf <= lcf;
          case (c_fop)
            F_ADD, F_SUB, F_MUL: begin fma_v <= 1'b1; fma_op <= (c_fop == F_ADD) ? 2'd0 : (c_fop == F_SUB) ? 2'd1 : 2'd2;
                                       fma_a <= ln; fma_b <= lm; fma_c <= 32'd0; st <= S_FMA; end
            F_MAC:  begin fma_v <= 1'b1; fma_op <= 2'd3; fma_a <= qs[2]; fma_b <= qs[1]; fma_c <= qs[0]; st <= S_FMA; end
            F_DIV:  begin ds_v <= 1'b1; ds_sqrt <= 1'b0; ds_a <= ln; ds_b <= lm; st <= S_DS; end
            F_SQRT: begin ds_v <= 1'b1; ds_sqrt <= 1'b1; ds_a <= ln; ds_b <= 32'd0; st <= S_DS; end
            F_FLOAT: begin ms_v <= 1'b1; ms_op <= 2'd0; ms_a <= fpul; ms_b <= 32'd0; st <= S_MS; end
            F_FTRC:  begin ms_v <= 1'b1; ms_op <= 2'd1; ms_a <= lm; ms_b <= 32'd0; st <= S_MS; end
            F_CMPEQ, F_CMPGT: begin
              if (c_pr) begin
                f_fl <= 6'd0; f_fl[FV] <= dc_snan; f_t <= ~dc_nan & ((c_fop == F_CMPEQ) ? dc_eq : dc_gt); f_res <= 32'd0; st <= S_FIN;
              end else begin ms_v <= 1'b1; ms_op <= (c_fop == F_CMPEQ) ? 2'd2 : 2'd3; ms_a <= qs[0]; ms_b <= qs[1]; st <= S_MS; end
            end
            F_CNVDS: begin f_res <= lm; f_fl <= lcf; f_t <= 1'b0; st <= S_FIN; end            // DRm -> FPUL
            F_CNVSD: begin f_res <= fpul; f_fl <= 6'd0; f_t <= 1'b0; st <= S_FIN; end           // FPUL -> DRn
            default: st <= S_IDLE;
          endcase
        end
      end
      // ---------------------------------------------------------------- single-result units
      S_FMA, S_DS, S_MS, S_FIN: if (done_v) begin
        st <= S_IDLE;
        cause <= done_fl;
        flagr <= flagr | done_fl[4:0];
        if (cur_ex) begin exc_v <= 1'b1; end
        else begin
          case (c_fop)
            F_ADD, F_SUB, F_MUL, F_MAC, F_DIV, F_SQRT, F_FLOAT: begin
              if (c_pr) begin we0 <= 1'b1; wi0 <= phys({c_fn[4:1], 1'b0}, fr); wd0 <= wide[63:32];
                              we1 <= 1'b1; wi1 <= phys({c_fn[4:1], 1'b1}, fr); wd1 <= wide[31:0]; end
              else      begin we0 <= 1'b1; wi0 <= phys(c_fn, fr); wd0 <= done_res; end
            end
            F_FTRC, F_CNVDS: fpul <= done_res;
            F_CNVSD: begin we0 <= 1'b1; wi0 <= phys({c_fn[4:1], 1'b0}, fr); wd0 <= wide[63:32];
                           we1 <= 1'b1; wi1 <= phys({c_fn[4:1], 1'b1}, fr); wd1 <= wide[31:0]; end
            F_CMPEQ, F_CMPGT: begin t_we <= 1'b1; t_val <= done_t; end
            default: ;
          endcase
        end
      end
      // ---------------------------------------------------------------- FIPR / FTRV
      S_IPR: st <= S_IPX;                                          // FVm is being read
      S_IPX: begin dt_v <= 1'b1; dt_x <= {qr[3], qr[2], qr[1], qr[0]}; dt_y <= {ys[3], ys[2], ys[1], ys[0]}; st <= S_DOTW; end
      S_TRV: begin                                                  // row k is read in cycle k and issued in cycle k + 1
        if (row != 3'd0) begin dt_v <= 1'b1; dt_x <= {qr[3], qr[2], qr[1], qr[0]}; dt_y <= {ys[3], ys[2], ys[1], ys[0]}; end
        row <= row + 3'd1;
        if (row == 3'd4) st <= S_DOTW;
      end
      S_DOTW: begin
        if (dt_ov) begin
          ft[got[1:0]] <= dt_res; facc <= facc | dt_fl; got <= got + 3'd1;
          if (got == ((c_fop == F_IPR) ? 3'd0 : 3'd3)) begin
            cause <= facc_n; flagr <= flagr | facc_n[4:0];
            if (facc_n[FE] | (|(facc_n[4:0] & enable))) begin exc_v <= 1'b1; st <= S_IDLE; end
            else if (c_fop == F_IPR) begin
              we0 <= 1'b1; wi0 <= phys({1'b0, c_fvn, 2'd3}, fr); wd0 <= dt_res; st <= S_IDLE;
            end else begin
              we0 <= 1'b1; wi0 <= phys({1'b0, c_fvn, 2'd0}, fr); wd0 <= ft[0];
              we1 <= 1'b1; wi1 <= phys({1'b0, c_fvn, 2'd1}, fr); wd1 <= ft[1];
              st <= S_WB2;
            end
          end
        end
      end
      S_WB2: begin
        we0 <= 1'b1; wi0 <= phys({1'b0, c_fvn, 2'd2}, fr); wd0 <= ft[2];
        we1 <= 1'b1; wi1 <= phys({1'b0, c_fvn, 2'd3}, fr); wd1 <= ft[3];
        st <= S_IDLE;
      end
      default: st <= S_IDLE;
      endcase
      if (flush) ldpend <= 1'b0;
    end
  end
  assign exc_pc = c_pc;
  // a FTRV result needs the fourth value too: ft[3] is written in the last S_DOTW cycle, so S_WB2 reads it one cycle later
endmodule
