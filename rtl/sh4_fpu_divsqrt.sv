// FDIV and FSQRT (single precision): one bit-serial restoring engine, 27 (26) iterations, then one cycle of rounding.
// (NODIV4: the original bit-serial FDIV, 27 iterations.)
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
  // special operands: a result code {0 computed, 1 qNaN, 2 infinity, 3 zero} with the sign s_r, and flags
  logic [2:0] ka, kb;
  logic [1:0] sp_c; logic [5:0] sp_fl; logic s_r;
  always_comb begin
    ka = kind(in_a, in_dn); kb = kind(in_b, in_dn);
    s_r = in_sqrt ? in_a[31] : (in_a[31] ^ in_b[31]);
    sp_c = 2'd0; sp_fl = 6'd0;
    if (!in_sqrt) begin
      if (ka == 3'd4 || kb == 3'd4) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka == 3'd3 || kb == 3'd3) sp_c = 2'd1;
      else if (ka == 3'd5 || kb == 3'd5) begin sp_c = 2'd3; sp_fl[FE] = 1'b1; end
      else if ((ka == 3'd0 && kb == 3'd0) || (ka == 3'd2 && kb == 3'd2)) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka == 3'd2) sp_c = 2'd2;
      else if (kb == 3'd2) sp_c = 2'd3;
      else if (kb == 3'd0) begin sp_c = 2'd2; sp_fl[FZ] = 1'b1; end
      else if (ka == 3'd0) sp_c = 2'd3;
    end else begin
      if (ka == 3'd4) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka == 3'd3) sp_c = 2'd1;
      else if (ka == 3'd5) begin sp_c = 2'd3; sp_fl[FE] = 1'b1; end
      else if (ka == 3'd0) sp_c = 2'd3;                           // sqrt(+-0) = +-0
      else if (in_a[31]) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka == 3'd2) sp_c = 2'd2;                           // sqrt(+inf)
    end
  end

  typedef enum logic [1:0] {IDLE, RUN, FIN} st_t;
  st_t st;
  logic        sq, rm_r, s_q, rem_nz;
  logic [1:0]  spc; logic [5:0] spf;
  logic [4:0]  cnt;
  logic [27:0] rem;
`ifndef NODIV4
  logic [27:0] q;                    // quotient (FDIV, 28 bits: the last one is only a sticky) or root (FSQRT, bits 25:0)
  logic [25:0] d3;                   // 3 * the divisor
`else
  logic [26:0] q;                    // quotient (FDIV) or root (FSQRT, bits 25:0)
`endif
  logic [23:0] dv;
  logic [25:0] rad;                  // the radicand bits not consumed yet (two per iteration)
  logic signed [9:0] ex_r;
  assign busy = (st != IDLE);

`ifndef NODIV4
  // FDIV two quotient bits an iteration (14 iterations, 16 clocks with the load and the rounding; it was 29): X = 2R is compared with D, 2D and 3D by three
  // subtractors beside each other, the quotient digit is how many fit (what two restoring iterations make: bit-for-bit the same quotient and remainder), and
  // the new remainder is 2 * (X - digit * D).  FSQRT keeps the one-bit restoring iteration on the first subtractor (its borrow is the compare): the trial
  // root 4q + 1 is subtracted from the remainder with the next two radicand bits shifted in.
  logic [27:0] ax, trial, s0, s1, s2, r3, rem_n; logic b0, b1, b2, ge, nz_n; logic [1:0] dq, sel;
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
    nz_n  = (r3 != 28'd0);                             // the new remainder is not zero
  end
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
`ifndef NODIV4
      if (q[27]) begin m24 = q[27:4]; guard = q[3]; sticky = |q[2:0] | rem_nz; ex_f = ex_r; end
      else       begin m24 = q[26:3]; guard = q[2]; sticky = |q[1:0] | rem_nz; ex_f = ex_r - 10'sd1; end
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
        sq <= in_sqrt; rm_r <= in_rm; s_q <= s_r; spc <= sp_c; spf <= sp_fl;
`ifndef NODIV4
        cnt <= in_sqrt ? 5'd26 : 5'd14;
        d3 <= {2'b00, 1'b1, in_b[22:0]} + {1'b0, 1'b1, in_b[22:0], 1'b0};
`else
        cnt <= in_sqrt ? 5'd26 : 5'd27;
`endif
        rem <= in_sqrt ? 28'd0 : {4'd0, 1'b1, in_a[22:0]};
`ifndef NODIV4
        q <= 28'd0;
`else
        q <= 27'd0;
`endif
        dv <= {1'b1, in_b[22:0]};
        rad <= in_a[23] ? {2'b01, in_a[22:0], 1'b0} : {1'b1, in_a[22:0], 2'b00};
        // sqrt: biased result exponent k + 127 = (ea + 127) >> 1 (E' = ea - 127 = 2k or 2k+1)
        if (in_sqrt) ex_r <= $signed({2'b00, ({1'b0, in_a[30:23]} + 9'd127) >> 1});
        else         ex_r <= $signed({2'b00, in_a[30:23]}) - $signed({2'b00, in_b[30:23]}) + 10'sd127;
        st <= (sp_c == 2'd0) ? RUN : FIN;
      end
      RUN: begin
`ifndef NODIV4
        rem <= rem_n; q <= sq ? {q[26:0], ge} : {q[25:0], dq}; rad <= {rad[23:0], 2'b00};
        rem_nz <= nz_n;
`else
        rem <= rem_n; q <= {q[25:0], ge}; rad <= {rad[23:0], 2'b00};
        rem_nz <= nz_n;
`endif
        cnt <= cnt - 5'd1;
        if (cnt == 5'd1) st <= FIN;
      end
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
