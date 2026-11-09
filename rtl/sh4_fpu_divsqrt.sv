// FDIV and FSQRT (single precision): one bit-serial restoring engine, 27 cycles. Not pipelined: 'busy' is high
// from the cycle after in_v until out_v. Special cases as in the manual (0/0, inf/inf, x/0 -> Z, sqrt of a negative ...).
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
  logic [2:0] ka, kb;
  logic       sp_v; logic [31:0] sp_res; logic [5:0] sp_fl;
  logic       s_r;
  always_comb begin
    ka = kind(in_a, in_dn); kb = kind(in_b, in_dn);
    s_r = in_sqrt ? in_a[31] : (in_a[31] ^ in_b[31]);
    sp_v = 1'b1; sp_res = 32'd0; sp_fl = 6'd0;
    if (!in_sqrt) begin
      if (ka == 3'd4 || kb == 3'd4) begin sp_res = QNAN; sp_fl[FV] = 1'b1; end
      else if (ka == 3'd3 || kb == 3'd3) sp_res = QNAN;
      else if (ka == 3'd5 || kb == 3'd5) sp_fl[FE] = 1'b1;
      else if ((ka == 3'd0 && kb == 3'd0) || (ka == 3'd2 && kb == 3'd2)) begin sp_res = QNAN; sp_fl[FV] = 1'b1; end
      else if (ka == 3'd2) sp_res = {s_r, 31'h7F800000};
      else if (kb == 3'd2) sp_res = {s_r, 31'd0};
      else if (kb == 3'd0) begin sp_res = {s_r, 31'h7F800000}; sp_fl[FZ] = 1'b1; end
      else if (ka == 3'd0) sp_res = {s_r, 31'd0};
      else sp_v = 1'b0;
    end else begin
      if (ka == 3'd4) begin sp_res = QNAN; sp_fl[FV] = 1'b1; end
      else if (ka == 3'd3) sp_res = QNAN;
      else if (ka == 3'd5) sp_fl[FE] = 1'b1;
      else if (ka == 3'd0) sp_res = {in_a[31], 31'd0};
      else if (in_a[31]) begin sp_res = QNAN; sp_fl[FV] = 1'b1; end
      else if (ka == 3'd2) sp_res = in_a;
      else sp_v = 1'b0;
    end
  end

  typedef enum logic [2:0] {IDLE, RUN, DONE0, DONE, OUT} st_t;
  st_t st;
  logic        sq, rm_r, s_q, rem_nz;
  logic [4:0]  cnt;
  logic [27:0] rem;
  logic [26:0] q;
  logic [23:0] dv;
  logic [51:0] rad;
  logic signed [9:0] ex_r;
  logic [25:0] root;
  assign busy = (st == RUN);

  logic [27:0] trial, rem_n;
  logic        ge;
  logic [26:0] q_n; logic [25:0] root_n;
  always_comb begin
    if (!sq) begin
      ge    = (rem >= {4'd0, dv});
      rem_n = (ge ? rem - {4'd0, dv} : rem) << 1;
      q_n   = {q[25:0], ge};
      root_n = root; trial = 28'd0;
    end else begin
      trial  = {root[25:0], 2'b01};
      ge     = (({rem[25:0], rad[51:50]}) >= trial);
      rem_n  = ge ? ({rem[25:0], rad[51:50]} - trial) : {rem[25:0], rad[51:50]};
      root_n = {root[24:0], ge};
      q_n = q;
    end
  end

  logic [37:0] rp;
  logic        guard, sticky; logic [23:0] m24; logic signed [9:0] ex_f;
  always_comb begin
    if (!sq) begin
      if (q[26]) begin m24 = q[26:3]; guard = q[2]; sticky = |q[1:0] | rem_nz; ex_f = ex_r; end
      else       begin m24 = q[25:2]; guard = q[1]; sticky = q[0]    | rem_nz; ex_f = ex_r - 10'sd1; end
    end else begin
      m24 = root[25:2]; guard = root[1]; sticky = root[0] | rem_nz; ex_f = ex_r;
    end
    rp = rnd_pack(s_q, ex_f, m24, guard, sticky, rm_r);
  end

  logic [31:0] res_r, res_o; logic [5:0] fl_r, fl_o;
  always_ff @(posedge clk) begin
    out_v <= 1'b0;
    if (rst) st <= IDLE;
    else case (st)
      IDLE: if (in_v) begin
        sq <= in_sqrt; rm_r <= in_rm; s_q <= s_r;
        if (sp_v == 1'b0) begin
          st <= RUN; cnt <= in_sqrt ? 5'd26 : 5'd27;
          rem <= in_sqrt ? 28'd0 : {4'd0, 1'b1, in_a[22:0]};
          q <= 27'd0; root <= 26'd0;
          dv <= {1'b1, in_b[22:0]};
          if (in_sqrt) begin
            rad <= in_a[23] ? ({28'd0, 1'b1, in_a[22:0]} << 27) : ({28'd0, 1'b1, in_a[22:0]} << 28);
            // biased result exponent k + 127 = (ea + 127) >> 1 (E' = ea - 127 = 2k or 2k+1)
            ex_r <= $signed({2'b00, ({1'b0, in_a[30:23]} + 9'd127) >> 1});
          end else
            ex_r <= $signed({2'b00, in_a[30:23]}) - $signed({2'b00, in_b[30:23]}) + 10'sd127;
        end else begin
          res_r <= sp_res; fl_r <= sp_fl; st <= DONE;
        end
      end
      RUN: begin
        rem <= rem_n; q <= q_n; root <= root_n;
        if (sq) rad <= {rad[49:0], 2'b00};
        cnt <= cnt - 5'd1;
        if (cnt == 5'd1) st <= DONE0;
      end
      DONE0: begin rem_nz <= (rem != 28'd0); st <= DONE; end
      DONE: begin                       // round and pack into registers, present the result next cycle
        res_o <= spec ? res_r : rp[31:0]; fl_o <= spec ? fl_r : rp[37:32]; st <= OUT;
      end
      OUT: begin
        out_v <= 1'b1; st <= IDLE;
      end
      default: st <= IDLE;
    endcase
  end
  // result registers: special results are latched when the operation starts, computed ones when the loop ends
  logic        spec;
  always_ff @(posedge clk) begin
    if (st == IDLE && in_v && sp_v) spec <= 1'b1;
    else if (st == IDLE && in_v) spec <= 1'b0;
  end
  assign out_res   = res_o;
  assign out_flags = fl_o;
endmodule
