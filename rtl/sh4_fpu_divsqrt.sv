// Restoring digit engine. DIV4 takes 14 divide steps and 26 square-root steps.
// DIV8 uses 9 divide steps and 13 square-root steps in that same controller.
// (without DIV4: the original bit-serial FDIV, 27 iterations.)
// Not pipelined: 'busy' is high from the cycle after in_v until the result. Special cases as in the manual (0/0,
// inf/inf, x/0 -> Z, sqrt of a negative ...).
module sh4_fpu_divsqrt
  import sh4_fp_pkg::*;
(
  input  logic        clk,
  input  logic        rst,
  input  logic        in_v,
  input  logic        in_sqrt,     // 0 FDIV: a / b (a = FRn, b = FRm), 1 FSQRT: sqrt(a)
  input  logic [31:0] in_a,
  input  logic [31:0] in_b,
  input  logic        in_rm,
  input  logic        in_dn,
  output logic        busy,
  output logic        out_v,
  output logic [31:0] out_res,
  output logic [5:0]  out_flags
);
`ifdef DIV8
`ifndef DIV4
  initial $error("DIV8 requires DIV4");
`endif
`endif
  // special operands: a result code {0 computed, 1 qNaN, 2 infinity, 3 zero} with the sign s_r, and flags
  logic [2:0] ka, kb;
  logic [1:0] sp_c; logic [5:0] sp_fl; logic s_r;
`ifdef DIV4
  // (DIV4: the operands' classes are registered when the operation is taken and the special result is decided in the first clock of the run, from those registers: the
  //  decision was a path from the FPU's operand register through the classification into the state and the special-result registers)
  logic [2:0] ka_q, kb_q; logic cls_p; logic sq_c, sg_c;
  wire  [2:0] ka_u = ka_q, kb_u = kb_q;
  wire        sq_u = sq_c, a31_u = sg_c;
`else
  wire  [2:0] ka_u = ka, kb_u = kb;
  wire        sq_u = in_sqrt, a31_u = in_a[31];
`endif
  always_comb begin
    ka = kind(in_a, in_dn); kb = kind(in_b, in_dn);
    s_r = in_sqrt ? in_a[31] : (in_a[31] ^ in_b[31]);
    sp_c = 2'd0; sp_fl = 6'd0;
    if (!sq_u) begin
      if (ka_u == 3'd4 || kb_u == 3'd4) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka_u == 3'd3 || kb_u == 3'd3) sp_c = 2'd1;
      else if (ka_u == 3'd5 || kb_u == 3'd5) begin sp_c = 2'd3; sp_fl[FE] = 1'b1; end
      else if ((ka_u == 3'd0 && kb_u == 3'd0) || (ka_u == 3'd2 && kb_u == 3'd2)) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka_u == 3'd2) sp_c = 2'd2;
      else if (kb_u == 3'd2) sp_c = 2'd3;
      else if (kb_u == 3'd0) begin sp_c = 2'd2; sp_fl[FZ] = 1'b1; end
      else if (ka_u == 3'd0) sp_c = 2'd3;
    end else begin
      if (ka_u == 3'd4) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka_u == 3'd3) sp_c = 2'd1;
      else if (ka_u == 3'd5) begin sp_c = 2'd3; sp_fl[FE] = 1'b1; end
      else if (ka_u == 3'd0) sp_c = 2'd3;                           // sqrt(+-0) = +-0
      else if (a31_u) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka_u == 3'd2) sp_c = 2'd2;                           // sqrt(+inf)
    end
  end

`ifdef DIV4
  typedef enum logic [1:0] {IDLE, RUN, FIN0, FIN} st_t;       // FIN0: the remainder's zero test (a register's output, not the end of the iteration's subtractors)
`else
  typedef enum logic [1:0] {IDLE, RUN, FIN} st_t;
`endif
  st_t st;
  logic        sq, rm_r, s_q, rem_nz;
  logic [1:0]  spc; logic [5:0] spf;
  logic [4:0]  cnt;
  logic [27:0] rem;
`ifdef DIV4
`ifdef DIV8
  logic [27:0] q;                    // FSQRT bits 25:0, FDIV bits 26:0
  logic [26:0] d5, d7;
`else
  logic [27:0] q;                    // quotient (FDIV, 28 bits: the last one is only a sticky) or root (FSQRT, bits 25:0)
`endif
  logic [25:0] d3;                   // 3 * the divisor
`else
  logic [26:0] q;                    // quotient (FDIV) or root (FSQRT, bits 25:0)
`endif
  logic [23:0] dv;
  logic [25:0] rad;                  // unread radicand bits
  logic signed [9:0] ex_r;
  assign busy = (st != IDLE);

`ifdef DIV4
`ifdef DIV8
  // Two restoring square-root steps at once. For current root Q,
  // remainder R and incoming nibble N, choose the largest k in [0,3]
  // with k*(8*Q+k) <= X = 16*R+N. Append k to Q and retain the
  // difference. The final step starts with Q < 2^24, R <= 2*Q.
  // The three thresholds are 8*Q+1, 16*Q+4 and 24*Q+9.
  // Division shares the subtractors. Its stored R is doubled after
  // each digit, including the last digit before sticky extraction.
  wire [25:0] three_q_plus_one = {2'b0, q[23:0]} + {1'b0, q[23:0], 1'b1};
  wire [28:0] ax = sq ? {rem[24:0], rad[25:22]} : {2'b0, rem[24:0], 2'b0};
  wire [28:0] t1 = sq ? {2'b0, q[23:0], 3'b001} : {5'b0, dv};
  wire [28:0] t2 = sq ? {1'b0, q[23:0], 4'b0100} : {4'b0, dv, 1'b0};
  wire [28:0] t3 = sq ? {three_q_plus_one, 3'b001} : {3'b0, d3};
  wire [28:0] t4 = {3'b0, dv, 2'b0};
  wire [28:0] t5 = {2'b0, d5};
  wire [28:0] t6 = {2'b0, d3, 1'b0};
  wire [28:0] t7 = {2'b0, d7};
  wire [29:0] diff1 = {1'b0, ax} - {1'b0, t1};
  wire fits1 = !diff1[29];
  wire [29:0] diff2 = {1'b0, ax} - {1'b0, t2};
  wire fits2 = !diff2[29];
  wire [29:0] diff3 = {1'b0, ax} - {1'b0, t3};
  wire fits3 = !diff3[29];
  wire [29:0] diff4 = {1'b0, ax} - {1'b0, t4};
  wire fits4 = !sq && !diff4[29];
  wire [29:0] diff5 = {1'b0, ax} - {1'b0, t5};
  wire fits5 = !sq && !diff5[29];
  wire [29:0] diff6 = {1'b0, ax} - {1'b0, t6};
  wire fits6 = !sq && !diff6[29];
  wire [29:0] diff7 = {1'b0, ax} - {1'b0, t7};
  wire fits7 = !sq && !diff7[29];
  wire take0 = !fits1;
  wire take1 = fits1 && !fits2;
  wire take2 = fits2 && !fits3;
  wire take3 = fits3 && !fits4;
  wire take4 = fits4 && !fits5;
  wire take5 = fits5 && !fits6;
  wire take6 = fits6 && !fits7;
  wire take7 = fits7;
  wire [28:0] residual = ({29{take0}} & ax)
                       | ({29{take1}} & diff1[28:0])
                       | ({29{take2}} & diff2[28:0])
                       | ({29{take3}} & diff3[28:0])
                       | ({29{take4}} & diff4[28:0])
                       | ({29{take5}} & diff5[28:0])
                       | ({29{take6}} & diff6[28:0])
                       | ({29{take7}} & diff7[28:0]);
  wire [2:0] digit = ({3{take1}} & 3'd1)
                   | ({3{take2}} & 3'd2)
                   | ({3{take3}} & 3'd3)
                   | ({3{take4}} & 3'd4)
                   | ({3{take5}} & 3'd5)
                   | ({3{take6}} & 3'd6)
                   | ({3{take7}} & 3'd7);
  wire [27:0] rem_n = sq ? residual[27:0] : {residual[26:0], 1'b0};
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst && st == RUN) begin
    if (|rem[27:25] || (sq && |q[27:24])) $error("divsqrt: step input overflow");
    if (sq && (|residual[28:27] || residual > {2'b0, q[23:0], digit[1:0], 1'b0}))
      $error("divsqrt: root remainder bound");
    if (!sq && residual >= {5'b0, dv}) $error("divsqrt: division remainder bound");
    if (!$onehot({take0, take1, take2, take3, take4, take5, take6, take7})) $error("divsqrt: digit selection");
  end
`endif
`else
  // FDIV two quotient bits an iteration (14 iterations, 16 clocks with the load and the rounding; it was 29): X = 2R is compared with D, 2D and 3D by three
  // subtractors beside each other, the quotient digit is how many fit (what two restoring iterations make: bit-for-bit the same quotient and remainder), and
  // the new remainder is 2 * (X - digit * D).  FSQRT keeps the one-bit restoring iteration on the first subtractor (its borrow is the compare): the trial
  // root 4q + 1 is subtracted from the remainder with the next two radicand bits shifted in.
  logic [27:0] ax, trial, s0, s1, s2, r3, rem_n; logic b0, b1, b2, ge; logic [1:0] dq, sel;
  always_comb begin
    if (!sq) begin ax = {rem[26:0], 1'b0};           trial = {4'd0, dv}; end
    else     begin ax = {rem[25:0], rad[25:24]};     trial = {q[25:0], 2'b01}; end
    {b0, s0} = {1'b0, ax} - {1'b0, trial};
    {b1, s1} = {1'b0, ax} - {3'd0, dv, 1'b0};
    {b2, s2} = {1'b0, ax} - {2'd0, d3};
    ge    = ~b0;
    dq    = ~b2 ? 2'd3 : ~b1 ? 2'd2 : ~b0 ? 2'd1 : 2'd0;
    sel   = sq ? {1'b0, ge} : dq;
    r3    = (sel == 2'd3) ? s2 : (sel == 2'd2) ? s1 : (sel == 2'd1) ? s0 : ax;
    rem_n = sq ? r3 : {r3[26:0], 1'b0};
  end
`endif
`else
  // one 28-bit subtractor for both operations (its borrow is the compare): FDIV subtracts the divisor from the remainder, FSQRT the
  // trial root 4q + 1 from the remainder with the next two radicand bits shifted in
  logic [27:0] ax, trial, df, pre, rem_n; logic nz_n;
  logic        ge, bo;
  always_comb begin
    if (!sq) begin ax = rem;                         trial = {4'd0, dv}; end
    else     begin ax = {rem[25:0], rad[25:24]};     trial = {q[25:0], 2'b01}; end
    {bo, df} = {1'b0, ax} - {1'b0, trial};
    ge    = ~bo;
    pre   = ge ? df : ax;                              // the new remainder (FDIV: before the shift)
    rem_n = sq ? pre : {pre[26:0], 1'b0};
    nz_n  = (pre != 28'd0);                            // the new remainder is not zero
  end
`endif

  logic [37:0] rp;
  logic        guard, sticky; logic [23:0] m24; logic signed [9:0] ex_f;
  always_comb begin
    if (!sq) begin
`ifdef DIV4
`ifdef DIV8
      if (q[26]) begin m24 = q[26:3]; guard = q[2]; sticky = |q[1:0] | rem_nz; ex_f = ex_r; end
      else       begin m24 = q[25:2]; guard = q[1]; sticky = q[0]    | rem_nz; ex_f = ex_r - 10'sd1; end
`else
      if (q[27]) begin m24 = q[27:4]; guard = q[3]; sticky = |q[2:0] | rem_nz; ex_f = ex_r; end
      else       begin m24 = q[26:3]; guard = q[2]; sticky = |q[1:0] | rem_nz; ex_f = ex_r - 10'sd1; end
`endif
`else
      if (q[26]) begin m24 = q[26:3]; guard = q[2]; sticky = |q[1:0] | rem_nz; ex_f = ex_r; end
      else       begin m24 = q[25:2]; guard = q[1]; sticky = q[0]    | rem_nz; ex_f = ex_r - 10'sd1; end
`endif
    end else begin
      m24 = q[25:2]; guard = q[1]; sticky = q[0] | rem_nz; ex_f = ex_r;
    end
    rp = rnd_pack(s_q, ex_f, m24, guard, sticky, rm_r);
  end

  always_ff @(posedge clk) begin
    out_v <= 1'b0;
    if (rst) st <= IDLE;
    else case (st)
      IDLE: if (in_v) begin
        sq <= in_sqrt; rm_r <= in_rm; s_q <= s_r;
`ifdef DIV4
        ka_q <= ka; kb_q <= kb; sq_c <= in_sqrt; sg_c <= in_a[31]; cls_p <= 1'b1;
`ifdef DIV8
        cnt <= in_sqrt ? 5'd13 : 5'd9;
`else
        cnt <= in_sqrt ? 5'd26 : 5'd14;
`endif
        d3 <= {2'b00, 1'b1, in_b[22:0]} + {1'b0, 1'b1, in_b[22:0], 1'b0};
`ifdef DIV8
        d5 <= {1'b0, 1'b1, in_b[22:0], 2'b0} + {3'b0, 1'b1, in_b[22:0]};
        d7 <= {1'b1, in_b[22:0], 3'b0} - {3'b0, 1'b1, in_b[22:0]};
`endif
`else
        cnt <= in_sqrt ? 5'd26 : 5'd27;
`endif
        rem <= in_sqrt ? 28'd0 : {4'd0, 1'b1, in_a[22:0]};
`ifdef DIV4
        q <= 28'd0;
`else
        q <= 27'd0;
`endif
        dv <= {1'b1, in_b[22:0]};
        rad <= in_a[23] ? {2'b01, in_a[22:0], 1'b0} : {1'b1, in_a[22:0], 2'b00};
        // sqrt: biased result exponent k + 127 = (ea + 127) >> 1 (E' = ea - 127 = 2k or 2k+1)
        if (in_sqrt) ex_r <= $signed({2'b00, ({1'b0, in_a[30:23]} + 9'd127) >> 1});
        else         ex_r <= $signed({2'b00, in_a[30:23]}) - $signed({2'b00, in_b[30:23]}) + 10'sd127;
`ifdef DIV4
        st <= RUN;
`else
        spc <= sp_c; spf <= sp_fl;
        st <= (sp_c == 2'd0) ? RUN : FIN;
`endif
      end
      RUN: begin
`ifdef DIV4
`ifdef DIV8
        rem <= rem_n; q <= sq ? {q[25:0], digit[1:0]} : {q[24:0], digit};
        rad <= {rad[21:0], 4'b0};
`else
        rem <= rem_n; q <= sq ? {q[26:0], ge} : {q[25:0], dq}; rad <= {rad[23:0], 2'b00};
`endif
`else
        rem <= rem_n; q <= {q[25:0], ge}; rad <= {rad[23:0], 2'b00};
        rem_nz <= nz_n;
`endif
        cnt <= cnt - 5'd1;
`ifdef DIV4
        if (cnt == 5'd1) st <= FIN0;
        if (cls_p) begin                          // the first clock: the special result (if any) is decided from the registered classes, and ends the run
          cls_p <= 1'b0; spc <= sp_c; spf <= sp_fl;
          if (sp_c != 2'd0) st <= FIN;
        end
`else
        if (cnt == 5'd1) st <= FIN;
`endif
      end
`ifdef DIV4
      FIN0: begin rem_nz <= (rem != 28'd0); st <= FIN; end
`endif
      FIN: begin                        // round and pack (or the special result)
        out_v <= 1'b1; st <= IDLE;
        case (spc)
          2'd0: begin out_res <= rp[31:0]; out_flags <= rp[37:32]; end
          2'd1: begin out_res <= QNAN; out_flags <= spf; end
          2'd2: begin out_res <= {s_q, 31'h7F800000}; out_flags <= spf; end
          default: begin out_res <= {s_q, 31'd0}; out_flags <= spf; end
        endcase
      end
      default: st <= IDLE;
    endcase
  end
endmodule
