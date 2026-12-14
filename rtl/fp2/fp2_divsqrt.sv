// 200 MHz FDIV and FSQRT (single precision): the bit-serial restoring engine of sh4_fpu_divsqrt (27 (26) iterations of one 28-bit subtract and select), bit-for-bit the same results.
//   The iteration: both operands of the subtractor are registers (ax_r, trial_r: the next ones are formed from the borrow with one LUT each); the operation is taken into registers (IDLE), classified
//   (P1: class flags, P2: kinds, exponent, first values), iterated (RUN), the remainder tested (FIN0) and rounded in four registered steps (FIN1 .. FIN4).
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
  `include "fp2_funcs.svh"
  typedef enum logic [3:0] {IDLE, P1, P2, RUN, FIN0, FIN1, FIN2, FIN3, FIN4} st_t;
  st_t st;
  logic [31:0] ia, ib; logic isq, irm, idn;
  logic [3:0]  fa1, fb1; logic dn1;                                                // class flags {e0, e255, f0, f22} of the operands (P1)
  function automatic logic [2:0] kind_f(input logic [3:0] f, input logic dn);
    if (f[2])      kind_f = f[1] ? 3'd2 : (f[0] ? 3'd4 : 3'd3);
    else if (f[3]) kind_f = f[1] ? 3'd0 : (dn ? 3'd0 : 3'd5);
    else           kind_f = 3'd1;
  endfunction
  logic [2:0] ka_q, kb_q; logic sq_c, sg_c, s_q, cls_p, cls_q, sq, rm_r;
  logic [1:0] sp_c; logic [5:0] sp_fl;
  // the operand classes as flags (registers, one clock after the kinds: state P3), the special case from the flags
  logic k4, k3, k5, k00, a2, b2, b0, a0, a4, a3, a5;
  always_comb begin
    sp_c = 2'd0; sp_fl = 6'd0;
    if (!sq_c) begin
      if (k4) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (k3) sp_c = 2'd1;
      else if (k5) begin sp_c = 2'd3; sp_fl[FE] = 1'b1; end
      else if (k00) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (a2) sp_c = 2'd2;
      else if (b2) sp_c = 2'd3;
      else if (b0) begin sp_c = 2'd2; sp_fl[FZ] = 1'b1; end
      else if (a0) sp_c = 2'd3;
    end else begin
      if (a4) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (a3) sp_c = 2'd1;
      else if (a5) begin sp_c = 2'd3; sp_fl[FE] = 1'b1; end
      else if (a0) sp_c = 2'd3;                           // sqrt(+-0) = +-0
      else if (sg_c) begin sp_c = 2'd1; sp_fl[FV] = 1'b1; end
      else if (a2) sp_c = 2'd2;                           // sqrt(+inf)
    end
  end
  logic [1:0]  spc; logic [5:0] spf; logic spc_v;
  logic [4:0]  cnt;
  logic [27:0] rem, ax_r, trial_r;
  logic [26:0] q;                    // quotient (FDIV) or root (FSQRT, bits 25:0)
  logic [23:0] dv;
  logic [25:0] rad;                  // the radicand bits not consumed yet (two per iteration)
  logic signed [9:0] ex_r;
  logic        rem_nz; logic [9:0] ex_t; logic gtA, e254A, negA, e0A, gtB, e254B, negB, e0B; logic [7:0] exA, exB;
  assign busy = (st != IDLE);
  // the iteration: ax_r - trial_r; the borrow decides
  logic [27:0] df; logic bo, ge;
  // an iteration takes two clocks: phase A subtracts into dfr / ger (registers), phase B selects and shifts (one LUT level)
  logic [27:0] dfr; logic ger, ph;
  always_comb begin {bo, df} = {1'b0, ax_r} - {1'b0, trial_r}; ge = ~bo; end
  wire  [27:0] pre   = ger ? dfr : ax_r;
  // the next ax_r: one LUT after the subtractor (the borrow, the difference bits and registered terms only): A is the no-subtract choice (also the first value), selected when the run is not on (runq = 0)
  logic        p2q, runq;
  logic [27:0] ax_a, ax_d, ax_n, tr_n;
  always_comb begin
    ax_a = p2q ? (sq ? {26'd0, rad[25:24]} : {4'd0, 1'b1, ia[22:0]}) : (sq ? {ax_r[25:0], rad[25:24]} : {ax_r[26:0], 1'b0});
    ax_d = sq ? {dfr[25:0], rad[25:24]} : {dfr[26:0], 1'b0};
    ax_n = (ger & runq) ? ax_d : ax_a;
    tr_n = p2q ? (sq ? 28'd1 : {4'd0, dv}) : (sq ? {q[24:0], ger, 2'b01} : {4'd0, dv});
  end
  // rounding in registered steps (FIN1: the mantissa choice, round-up, range flags / FIN2: increment / FIN3: overflow, underflow / FIN4: pack)
  logic        up1, inx1, gt1, e254_1, neg1, e0_1; logic [23:0] m1; logic [7:0] ex8_1;
  logic        up2, inx2, gt2, e254_2, neg2, e0_2; logic [30:0] sm2;
  logic        ovf3, unf3, inx3; logic [30:0] sm3;
  // the iteration registers run in every state but P2 (the values after RUN are only read in FIN0: rem; no enable on them)
  always_ff @(posedge clk) begin
    dfr <= df; ger <= ge; ph <= runq & ~ph & ~rst;
    if (~runq | ph) begin ax_r <= ax_n; trial_r <= tr_n; rem <= pre; end
    p2q <= (st == P1) & ~rst;
    if (rst | (st == IDLE)) runq <= 1'b0;
    else if (st == P2) runq <= 1'b1;
    else if (st == RUN && ((ph && cnt == 5'd1) || (cls_q && spc != 2'd0))) runq <= 1'b0;
  end
  always_ff @(posedge clk) begin
    out_v <= 1'b0;
    if (rst) st <= IDLE;
    else case (st)
      IDLE: if (in_v) begin ia <= in_a; ib <= in_b; isq <= in_sqrt; irm <= in_rm; idn <= in_dn; st <= P1; end
      P1: begin
        fa1 <= {ia[30:23] == 8'h00, ia[30:23] == 8'hFF, ia[22:0] == 23'd0, ia[22]}; fb1 <= {ib[30:23] == 8'h00, ib[30:23] == 8'hFF, ib[22:0] == 23'd0, ib[22]}; dn1 <= idn;
        sq <= isq; rm_r <= irm; s_q <= isq ? ia[31] : (ia[31] ^ ib[31]); sq_c <= isq; sg_c <= ia[31]; cls_p <= 1'b1; cls_q <= 1'b0;
        cnt <= isq ? 5'd26 : 5'd27;
        dv <= {1'b1, ib[22:0]};
        rad <= ia[23] ? {2'b01, ia[22:0], 1'b0} : {1'b1, ia[22:0], 2'b00};
        // sqrt: biased result exponent k + 127 = (ea + 127) >> 1 (E' = ea - 127 = 2k or 2k+1)
        ex_t <= isq ? {2'b00, 8'(({1'b0, ia[30:23]} + 9'd127) >> 1)} : ({2'b00, ia[30:23]} + 10'd127);
        st <= P2;
      end
      P2: begin
        ka_q <= kind_f(fa1, dn1); kb_q <= kind_f(fb1, dn1);
        k4 <= (kind_f(fa1, dn1) == 3'd4) | (kind_f(fb1, dn1) == 3'd4); k3 <= (kind_f(fa1, dn1) == 3'd3) | (kind_f(fb1, dn1) == 3'd3); k5 <= (kind_f(fa1, dn1) == 3'd5) | (kind_f(fb1, dn1) == 3'd5);
        k00 <= ((kind_f(fa1, dn1) == 3'd0) & (kind_f(fb1, dn1) == 3'd0)) | ((kind_f(fa1, dn1) == 3'd2) & (kind_f(fb1, dn1) == 3'd2));
        a2 <= (kind_f(fa1, dn1) == 3'd2); b2 <= (kind_f(fb1, dn1) == 3'd2); b0 <= (kind_f(fb1, dn1) == 3'd0); a0 <= (kind_f(fa1, dn1) == 3'd0); a4 <= (kind_f(fa1, dn1) == 3'd4); a3 <= (kind_f(fa1, dn1) == 3'd3); a5 <= (kind_f(fa1, dn1) == 3'd5);
        ex_r <= sq ? $signed(ex_t) : $signed(ex_t) - $signed({2'b00, ib[30:23]});
        rad <= {rad[23:0], 2'b00};
        q <= 27'd0;
        st <= RUN;
      end
      RUN: begin
        if (ph) begin q <= {q[25:0], ger}; rad <= {rad[23:0], 2'b00}; cnt <= cnt - 5'd1; end
        if (ph && cnt == 5'd1) st <= FIN0;
        if (cls_p) begin                          // the first clock: the special result (if any) is decided from the registered classes, and ends the run
          cls_p <= 1'b0; spc <= sp_c; spf <= sp_fl; cls_q <= 1'b1;
        end
        if (cls_q) begin                          // the second clock: the registered decision ends the run (the iteration of the first clocks is dropped)
          cls_q <= 1'b0;
          if (spc != 2'd0) st <= FIN4;
        end
      end
      FIN0: begin
        rem_nz <= (rem != 28'd0);
        // the exponent range tests for both cases of the quotient's first bit (ex_r, ex_r - 1), a stage before they are chosen
        gtA <= (ex_r > 10'sd254); e254A <= (ex_r == 10'sd254); negA <= ex_r[9]; e0A <= (ex_r == 10'sd0); exA <= ex_r[7:0];
        gtB <= (ex_r > 10'sd255); e254B <= (ex_r == 10'sd255); negB <= (ex_r < 10'sd1); e0B <= (ex_r == 10'sd1); exB <= (ex_r - 10'sd1);      // (compares against shifted constants: no subtract in front of them)
        st <= FIN1;
      end
      FIN1: begin
        if (!sq && !q[26]) begin m1 <= q[25:2]; up1 <= ~rm_r & q[1] & (q[0] | rem_nz | q[2]); inx1 <= q[1] | q[0] | rem_nz; ex8_1 <= exB; gt1 <= gtB; e254_1 <= e254B; neg1 <= negB; e0_1 <= e0B; end
        else if (!sq)          begin m1 <= q[26:3]; up1 <= ~rm_r & q[2] & ((|q[1:0]) | rem_nz | q[3]); inx1 <= q[2] | (|q[1:0]) | rem_nz; ex8_1 <= exA; gt1 <= gtA; e254_1 <= e254A; neg1 <= negA; e0_1 <= e0A; end
        else                   begin m1 <= q[25:2]; up1 <= ~rm_r & q[1] & (q[0] | rem_nz | q[2]); inx1 <= q[1] | q[0] | rem_nz; ex8_1 <= exA; gt1 <= gtA; e254_1 <= e254A; neg1 <= negA; e0_1 <= e0A; end
        st <= FIN2;
      end
      FIN2: begin sm2 <= {ex8_1, m1[22:0]} + {30'd0, up1}; inx2 <= inx1; gt2 <= gt1; e254_2 <= e254_1; neg2 <= neg1; e0_2 <= e0_1; st <= FIN3; end
      FIN3: begin sm3 <= sm2; inx3 <= inx2; ovf3 <= gt2 | (e254_2 & (sm2[30:23] == 8'hFF)); unf3 <= neg2 | (e0_2 & (sm2[30:23] == 8'h00)); st <= FIN4; end
      FIN4: begin                        // pack (or the special result)
        out_v <= 1'b1; st <= IDLE;
        case (spc)
          2'd0: begin
            if (unf3)      begin out_res <= {s_q, 31'd0}; out_flags <= 6'b000011; end
            else if (ovf3) begin out_res <= rm_r ? {s_q, 31'h7F7FFFFF} : {s_q, 31'h7F800000}; out_flags <= 6'b000101; end
            else           begin out_res <= {s_q, sm3}; out_flags <= {5'd0, inx3}; end
          end
          2'd1: begin out_res <= QNAN; out_flags <= spf; end
          2'd2: begin out_res <= {s_q, 31'h7F800000}; out_flags <= spf; end
          default: begin out_res <= {s_q, 31'd0}; out_flags <= spf; end
        endcase
      end
      default: st <= IDLE;
    endcase
  end
endmodule
