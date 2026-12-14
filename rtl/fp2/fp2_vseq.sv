// The read sequencer of FIPR / FTRV on the 200 MHz FPU (fp2_fpu): one read position per clock, step k of the inner product every CD clocks.
//   FIPR: step k = 0..3 reads FVn[k] (port 0) and FVm[k] (port 1) in the first clock of the step;  FTRV: step k reads XF[4k + r] (port 0) and FVn[k] (port 1) in the first four clocks (r = 0..3).
// Everything that leaves the module is a register: the read address (sel / ri: one clock after the position's counter state), the unit start (uv / uch: three clocks after it: the address register, the file's read
// address register, the operand register, so that the start meets the operands).  The counters are the only state: (ck, cr) = the position being decided, act = positions left.
module fp2_vseq #(
  parameter int CD = 14
) (
  input  logic        clk, rst,
  input  logic        go,                   // one clock: the first position (0, 0) is decided in the next clock
  input  logic        trv,
  input  logic [1:0]  fvn, fvm,
  output logic        sel,                  // the register file's read address is ri in this clock
  output logic [19:0] ri,
  output logic        uv,                   // a unit start (the operands are in the operand registers)
  output logic [1:0]  uch                   // its chain code (1 first, 2 middle, 3 last of the inner product), 0 when there is no start
);
  logic act, tq; logic [1:0] ck, nq, mq; logic [3:0] cr;
  logic [1:0] cc;
  wire  rlast = (ck == 2'd3) & (cr == (tq ? 4'd3 : 4'd0));
  always_ff @(posedge clk) begin
    if (rst) act <= 1'b0;
    else if (go) act <= 1'b1;
    else if (act & rlast) act <= 1'b0;
    if (go) begin ck <= 2'd0; cr <= 4'd0; tq <= trv; nq <= fvn; mq <= fvm; end
    else if (act) begin
      if (cr == 4'(CD - 1)) begin cr <= 4'd0; ck <= ck + 2'd1; end else cr <= cr + 4'd1;
    end
  end
  // the decision of this position, then the start two clocks later
  logic uv1; logic [1:0] uc1;
  always_ff @(posedge clk) begin
    sel <= act & (tq ? (cr[3:2] == 2'd0) : (cr == 4'd0)) & ~rst;
    ri  <= {10'd0, tq ? {1'b0, nq, ck} : {1'b0, mq, ck}, tq ? {1'b1, ck, cr[1:0]} : {1'b0, nq, ck}};
    cc  <= (ck == 2'd0) ? 2'd1 : (ck == 2'd3) ? 2'd3 : 2'd2;
    uv1 <= sel & ~rst; uc1 <= cc;
    uv  <= uv1 & ~rst; uch <= uv1 ? uc1 : 2'd0;
  end
endmodule
