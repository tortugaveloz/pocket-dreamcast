// 200 MHz FDIV and FSQRT (single precision): the bit-serial restoring engine of sh4_fpu_divsqrt (27 (26) iterations of one 28-bit subtract and select), with the operand classes registered when the
// operation is taken (the special result is decided in the first clock of the run from those registers), and the zero test of the remainder in a state of its own.  Bit-for-bit the same results.
// Not pipelined: 'busy' is high from the cycle after in_v until the result.
module fp2_divsqrt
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
  // classes of the operands, registered when the operation is taken
  logic [2:0] ka_q, kb_q; logic sq_c, sg_c, s_q, cls_p;
  logic [1:0] sp_c; logic [5:0] sp_fl;
  always_comb begin
    sp_c = 2'd0; sp_fl = 6'd0;
    if (!sq_c) begin
      if (ka_q == 3'd4 || kb_q == 3'd4) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka_q == 3'd3 || kb_q == 3'd3) sp_c = 2'd1;
      else if (ka_q == 3'd5 || kb_q == 3'd5) begin sp_c = 2'd3; sp_fl[FE] = 1'b1; end
      else if ((ka_q == 3'd0 && kb_q == 3'd0) || (ka_q == 3'd2 && kb_q == 3'd2)) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka_q == 3'd2) sp_c = 2'd2;
      else if (kb_q == 3'd2) sp_c = 2'd3;
      else if (kb_q == 3'd0) begin sp_c = 2'd2; sp_fl[FZ] = 1'b1; end
      else if (ka_q == 3'd0) sp_c = 2'd3;
    end else begin
      if (ka_q == 3'd4) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka_q == 3'd3) sp_c = 2'd1;
      else if (ka_q == 3'd5) begin sp_c = 2'd3; sp_fl[FE] = 1'b1; end
      else if (ka_q == 3'd0) sp_c = 2'd3;                           // sqrt(+-0) = +-0
      else if (sg_c) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (ka_q == 3'd2) sp_c = 2'd2;                           // sqrt(+inf)
    end
  end
  typedef enum logic [2:0] {IDLE, RUN, FIN0, FIN} st_t;
  st_t st;
  logic        sq, rm_r, rem_nz;
  logic [1:0]  spc; logic [5:0] spf;
  logic [4:0]  cnt;
  logic [27:0] rem;
  logic [26:0] q;                    // quotient (FDIV) or root (FSQRT, bits 25:0)
  logic [23:0] dv;
  logic [25:0] rad;                  // the radicand bits not consumed yet (two per iteration)
  logic signed [9:0] ex_r;
  assign busy = (st != IDLE);
  // one 28-bit subtractor for both operations (its borrow is the compare): FDIV subtracts the divisor from the remainder, FSQRT the trial root 4q + 1 from the remainder with the next two radicand bits shifted in
  logic [27:0] ax, trial, df, pre, rem_n;
  logic        ge, bo;
  always_comb begin
    if (!sq) begin ax = rem;                         trial = {4'd0, dv}; end
    else     begin ax = {rem[25:0], rad[25:24]};     trial = {q[25:0], 2'b01}; end
    {bo, df} = {1'b0, ax} - {1'b0, trial};
    ge    = ~bo;
    pre   = ge ? df : ax;                              // the new remainder (FDIV: before the shift)
    rem_n = sq ? pre : {pre[26:0], 1'b0};
  end
  logic [37:0] rp;
  logic        guard, sticky; logic [23:0] m24; logic signed [9:0] ex_f;
  always_comb begin
    if (!sq) begin
      if (q[26]) begin m24 = q[26:3]; guard = q[2]; sticky = |q[1:0] | rem_nz; ex_f = ex_r; end
      else       begin m24 = q[25:2]; guard = q[1]; sticky = q[0]    | rem_nz; ex_f = ex_r - 10'sd1; end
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
        sq <= in_sqrt; rm_r <= in_rm; s_q <= in_sqrt ? in_a[31] : (in_a[31] ^ in_b[31]);
        ka_q <= kind(in_a, in_dn); kb_q <= kind(in_b, in_dn); sq_c <= in_sqrt; sg_c <= in_a[31]; cls_p <= 1'b1;
        cnt <= in_sqrt ? 5'd26 : 5'd27;
        rem <= in_sqrt ? 28'd0 : {4'd0, 1'b1, in_a[22:0]};
        q <= 27'd0;
        dv <= {1'b1, in_b[22:0]};
        rad <= in_a[23] ? {2'b01, in_a[22:0], 1'b0} : {1'b1, in_a[22:0], 2'b00};
        // sqrt: biased result exponent k + 127 = (ea + 127) >> 1 (E' = ea - 127 = 2k or 2k+1)
        if (in_sqrt) ex_r <= $signed({2'b00, ({1'b0, in_a[30:23]} + 9'd127) >> 1});
        else         ex_r <= $signed({2'b00, in_a[30:23]}) - $signed({2'b00, in_b[30:23]}) + 10'sd127;
        st <= RUN;
      end
      RUN: begin
        rem <= rem_n; q <= {q[25:0], ge}; rad <= {rad[23:0], 2'b00};
        cnt <= cnt - 5'd1;
        if (cnt == 5'd1) st <= FIN0;
        if (cls_p) begin                          // the first clock: the special result (if any) is decided from the registered classes, and ends the run
          cls_p <= 1'b0; spc <= sp_c; spf <= sp_fl;
          if (sp_c != 2'd0) st <= FIN;
        end
      end
      FIN0: begin rem_nz <= (rem != 28'd0); st <= FIN; end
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
