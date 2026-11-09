// SH-4 FPU controller: 32 single-precision registers in two banks (FPR file in MLAB), FPSCR, FPUL, and the
// sequencing of the arithmetic units (sh4_fpu_fma / _divsqrt / _misc / _dot).
//
// One FPU computation is in flight at a time (the issue logic of the core waits for 'busy'); the integer
// instructions keep running. FPSCR.PR = 1 operations convert their double operands to single, compute in single and
// widen the result back (docs/fpu.md); FCMP on doubles compares the 64 bits exactly.
module sh4_fpu
(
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
  output logic [31:0] st_data,        // FPR[g_fm]: the data an FP store in E sends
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
  assign ser_needed = ~dn | (|enable);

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
  typedef enum logic [3:0] {S_IDLE, S_FMA, S_DS, S_MS, S_FIN, S_IPR, S_TRV, S_DOTW, S_WB1, S_WB2} st_t;
  st_t st;
  logic [4:0]  c_fop; logic [4:0] c_fn; logic c_pr; logic [31:0] c_pc; logic [5:0] c_cf;
  logic [1:0]  c_fvn; logic [1:0] c_fvm_r; logic [1:0] row; logic [2:0] got;
  logic [31:0] ys [4];
  logic [31:0] ft [4];
  logic [5:0]  facc;
  logic [31:0] f_res; logic [5:0] f_fl; logic f_t;      // result of an immediate-with-flags operation (S_FIN)
  logic        ldpend;
  assign busy  = (st != S_IDLE) | ldpend;
  assign tpend = (st != S_IDLE) && (c_fop == F_CMPEQ || c_fop == F_CMPGT);

  // operand index selection
  logic [4:0] fn_e, fn_o, fm_e, fm_o;
  assign fn_e = {g_fn[4:1], 1'b0}; assign fn_o = {g_fn[4:1], 1'b1};
  assign fm_e = {g_fm[4:1], 1'b0}; assign fm_o = {g_fm[4:1], 1'b1};
  logic dbl_op;
  assign dbl_op = pr && (g_fop == F_ADD || g_fop == F_SUB || g_fop == F_MUL || g_fop == F_DIV || g_fop == F_SQRT ||
                         g_fop == F_CMPEQ || g_fop == F_CMPGT || g_fop == F_FTRC || g_fop == F_CNVDS);
  always_comb begin
    ri[0] = g_fn; ri[1] = g_fm; ri[2] = 5'd0; ri[3] = 5'd0;                 // FR0 on port 2 for FMAC
    if (g_fop == F_ST) ri[0] = g_fm;                                          // store data
    if (dbl_op) begin ri[0] = fn_e; ri[1] = fn_o; ri[2] = fm_e; ri[3] = fm_o; end
    if (st == S_IDLE && (g_fop == F_IPR || g_fop == F_TRV)) begin             // the 'y' vector FVn
      for (int i = 0; i < 4; i++) ri[i] = {1'b0, g_fvn, 2'(i)};
    end
    if (st == S_IPR) for (int i = 0; i < 4; i++) ri[i] = {1'b0, c_fvm_r, 2'(i)};             // FIPR: the 'x' vector FVm
    if (st == S_TRV) for (int i = 0; i < 4; i++) ri[i] = {1'b1, 2'(i), row};                 // XMTRX row: XF[row + 4i]
  end
  assign st_data = q0;

  // converted operands for PR = 1 (double -> single)
  logic [63:0] dn_v, dm_v; logic [37:0] cvn, cvm;
  assign dn_v = {q0, q1}; assign dm_v = {q2, q3};
  assign cvn = d2s(dn_v, rm[0], dn);
  assign cvm = d2s(dm_v, rm[0], dn);
  logic [31:0] opn, opm, opfr0; logic [5:0] opcf;
  always_comb begin
    if (dbl_op) begin opn = cvn[31:0]; opm = cvm[31:0]; opcf = cvn[37:32] | cvm[37:32]; end
    else        begin opn = q0;         opm = q1;         opcf = 6'd0; end
    opfr0 = q2;
    if (g_fop == F_SQRT || g_fop == F_CMPEQ || g_fop == F_CMPGT) opcf = dbl_op ? ((g_fop == F_SQRT) ? cvn[37:32] : (cvn[37:32] | cvm[37:32])) : 6'd0;
    if (g_fop == F_FTRC || g_fop == F_CNVDS) begin opm = dbl_op ? cvm[31:0] : q1; opcf = dbl_op ? cvm[37:32] : 6'd0; end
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
      fr <= 1'b0; sz <= 1'b0; pr <= 1'b0; dn <= 1'b1; cause <= 6'd0; enable <= 5'd0; flagr <= 5'd0; rm <= 2'b01;
      st <= S_IDLE; ldpend <= 1'b0; exc_v <= 1'b0; got <= 3'd0; row <= 2'd0;
    end else begin
      // ---- control register writes
      if (fpul_wr)  fpul <= cw_data;
      if (fpscr_wr) begin
        fr <= cw_data[21]; sz <= cw_data[20]; pr <= cw_data[19]; dn <= cw_data[18]; cause <= cw_data[17:12];
        enable <= cw_data[11:7]; flagr <= cw_data[6:2]; rm <= cw_data[1:0];
      end
      // ---- FP load completes
      if (ld_v) begin we1 <= 1'b1; wi1 <= phys(ld_fn, fr); wd1 <= ld_data; ldpend <= 1'b0; end
      if (flush) ldpend <= 1'b0;

      case (st)
      // ---------------------------------------------------------------- start
      S_IDLE: if (go) begin
        c_fop <= g_fop; c_fn <= g_fn; c_pr <= pr; c_pc <= g_pc; c_cf <= opcf; c_fvn <= g_fvn; c_fvm_r <= g_fvm; got <= 3'd0; row <= 2'd0; facc <= 6'd0;
        case (g_fop)
          F_ADD, F_SUB, F_MUL: begin fma_v <= 1'b1; fma_op <= (g_fop == F_ADD) ? 2'd0 : (g_fop == F_SUB) ? 2'd1 : 2'd2;
                                     fma_a <= opn; fma_b <= opm; fma_c <= 32'd0; st <= S_FMA; end
          F_MAC:  begin fma_v <= 1'b1; fma_op <= 2'd3; fma_a <= opfr0; fma_b <= q1; fma_c <= q0; st <= S_FMA; end
          F_DIV:  begin ds_v <= 1'b1; ds_sqrt <= 1'b0; ds_a <= opn; ds_b <= opm; st <= S_DS; end
          F_SQRT: begin ds_v <= 1'b1; ds_sqrt <= 1'b1; ds_a <= opn; ds_b <= 32'd0; st <= S_DS; end
          F_FLOAT: begin ms_v <= 1'b1; ms_op <= 2'd0; ms_a <= fpul; ms_b <= 32'd0; st <= S_MS; end
          F_FTRC:  begin ms_v <= 1'b1; ms_op <= 2'd1; ms_a <= opm; ms_b <= 32'd0; st <= S_MS; end
          F_CMPEQ, F_CMPGT: begin
            if (pr) begin
              f_fl <= 6'd0; f_fl[FV] <= dc_snan; f_t <= ~dc_nan & ((g_fop == F_CMPEQ) ? dc_eq : dc_gt); f_res <= 32'd0; st <= S_FIN;
            end else begin ms_v <= 1'b1; ms_op <= (g_fop == F_CMPEQ) ? 2'd2 : 2'd3; ms_a <= q0; ms_b <= q1; st <= S_MS; end
          end
          F_IPR, F_TRV: begin for (int i = 0; i < 4; i++) ys[i] <= (i == 0) ? q0 : (i == 1) ? q1 : (i == 2) ? q2 : q3;
                              st <= (g_fop == F_IPR) ? S_IPR : S_TRV; end
          F_CNVDS: begin f_res <= opm; f_fl <= cvm[37:32]; f_t <= 1'b0; st <= S_FIN; end            // DRm -> FPUL
          F_CNVSD: begin f_res <= fpul; f_fl <= 6'd0; f_t <= 1'b0; st <= S_FIN; end                   // FPUL -> DRn
          // ---- immediate, no flags
          F_MOV:  begin we0 <= 1'b1; wi0 <= phys(g_fn, fr); wd0 <= q1; end
          F_NEG:  begin we0 <= 1'b1; wi0 <= phys(g_fn, fr); wd0 <= {~q0[31], q0[30:0]}; end
          F_ABS:  begin we0 <= 1'b1; wi0 <= phys(g_fn, fr); wd0 <= {1'b0, q0[30:0]}; end
          F_LDI0: begin we0 <= 1'b1; wi0 <= phys(g_fn, fr); wd0 <= 32'd0; end
          F_LDI1: begin we0 <= 1'b1; wi0 <= phys(g_fn, fr); wd0 <= 32'h3F800000; end
          F_STS:  begin we0 <= 1'b1; wi0 <= phys(g_fn, fr); wd0 <= fpul; end
          F_LDS:  fpul <= q1;
          F_RCHG: fr <= ~fr;
          F_SCHG: sz <= ~sz;
          F_LD:   ldpend <= 1'b1;
          default: ;
        endcase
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
      S_IPR: begin dt_v <= 1'b1; dt_x <= {q3, q2, q1, q0}; dt_y <= {ys[3], ys[2], ys[1], ys[0]}; st <= S_DOTW; end
      S_TRV: begin
        dt_v <= 1'b1; dt_x <= {q3, q2, q1, q0}; dt_y <= {ys[3], ys[2], ys[1], ys[0]};
        row <= row + 2'd1;
        if (row == 2'd3) st <= S_DOTW;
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
    end
  end
  assign exc_pc = c_pc;
  // a FTRV result needs the fourth value too: ft[3] is written in the last S_DOTW cycle, so S_WB2 reads it one cycle later
endmodule
