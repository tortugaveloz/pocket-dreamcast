// SHAD / SHLD (variable shifts) of the incremental 200 MHz SH-4, as one rotate plus a mask: for n = b[31:0], k = n & 31, the left rotate by k gives the result of a left shift (n >= 0:
// the low k bits are masked) and of a right shift by 32 - k (n < 0: only the low k bits of the rotated word stay, the others are the fill: the sign for SHAD, 0 for SHLD).
//   RR: the operands go into registers of their own (the shift amount in four copies, one per 8 bits of the word: no fan-out behind the register file)
//   X : two radix-4 rotate levels (k[1:0], k[3:2]: one 4:1 mux each), the mask / fill (from k, the direction, the valid flag) -> registers
//   M1: the last rotate level (k[4]: 0 / 16) and the mask / fill merge -> `res` (a register, valid in M2; zero when the micro-op is no shift)
// The result joins the pipeline in M2 (m3_r <= m2_r | res); every result is written at the end of M4, so it costs no wait. (Like the other X registers it is loaded in every
// clock, also while RR waits: only the copy of the clock in which the micro-op issues reaches a valid writer slot.)
module bu2_shd (
  input  logic        clk,
  input  logic [31:0] ra, rb,               // register file read data of RR
  input  logic        c_shad, c_shld,       // control bits of the micro-op in RR (registers)
  output logic [31:0] res
);
  logic [31:0] a_q, r2, mask; logic fill, k4_q; logic [31:0] r1;
  (* dont_merge, preserve *) logic [1:0][4:0] kq; (* dont_merge, preserve *) logic [1:0] dq; logic v_q, s_q; logic [3:0] a31q;
  always_ff @(posedge clk) begin
    a_q <= ra;
    for (int c = 0; c < 2; c++) begin kq[c] <= rb[4:0]; dq[c] <= rb[31]; end
    v_q <= c_shad | c_shld; s_q <= c_shad;
  end
  always_comb begin
    for (int i = 0; i < 32; i++) r1[i] = a_q[(i - kq[i / 16][1:0]) & 31];
  end
  always_ff @(posedge clk) begin
    for (int i = 0; i < 32; i++) r2[i] <= r1[(i - 4 * kq[i / 16][3:2]) & 31];
    for (int i = 0; i < 32; i++) mask[i] <= v_q & (dq[i / 16] ? (i < kq[i / 16]) : (i >= kq[i / 16]));
    fill <= v_q & s_q & dq[0] & a_q[31];
    k4_q <= kq[0][4];
    for (int i = 0; i < 32; i++) res[i] <= mask[i] ? (k4_q ? r2[(i - 16) & 31] : r2[i]) : fill;
  end
endmodule
