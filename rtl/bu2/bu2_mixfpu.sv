// MIXED measurement (docs/cpu-200mhz-incremental.md, session 7): the 100 MHz coprocessor of the wrapper (bu2_fpw with the existing 100 MHz FPU rtl/sh4_fpu*.sv) on a REAL half-rate clock (clk2 = clk / 2, a register
// used as a clock; the generated clock is declared in the SDC of the fit), behind a handshake bridge with the same ports as fp2_cop.  Every crossing is a toggle or a level sampled by a register of the other domain
// (clk and clk2 are phase related: the paths are 5.0 ns single cycle paths in both directions).
//   cw   : the 200 MHz side holds one command (req_t toggles); the 100 MHz side offers it to the FPU until it is taken (ack_t follows req_t).
//   sw   : the store data request: sw_v / sw_info sampled; sw_ack is passed as a toggle; the FPU's sw_have is masked until the 100 MHz side has finished with the ack.
//   fx   : the read request: fx_v / fx_ir sampled and masked after an answer until the request has gone; the answer (a pulse) comes back as a toggle with its data.
module bu2_mixfpu #(parameter int FIPR_SER = 1) (
  input  logic        clk, rst,
  input  logic        cw_v, input logic [15:0] cw_ir, input logic [31:0] cw_d, output logic cw_ready,
  input  logic        sw_v, input logic [7:0] sw_info, output logic sw_have, output logic [31:0] sw_data, input logic sw_ack,
  input  logic        fx_v, input logic [15:0] fx_ir, output logic fx_have, output logic [31:0] fx_data,
  output logic        fpe_v
);
  // ---------------------------------------------------------------- the half-rate clock
  (* preserve, dont_merge *) logic mixph = 1'b0;
  always_ff @(posedge clk) mixph <= ~mixph;
  wire clk2 = mixph;
  // ---------------------------------------------------------------- 200 MHz side
  logic req_t, ack_t_s, ack_t_q; logic [15:0] h_ir; logic [31:0] h_d;
  logic swack_t, swdn_t_s; logic fxh_t_s, fxh_t_q; logic [31:0] fxd_s; logic rst2_s;
  logic swh_s, fpe_s; logic [31:0] swd_s;
  logic ack_t, swdn_t, fxh_t; logic [31:0] fxd; logic sw_have_f; logic [31:0] sw_data_f; logic fpe_f;
  always_ff @(posedge clk) begin
    swh_s <= sw_have_f; swd_s <= sw_data_f; fpe_s <= fpe_f;
    ack_t_s <= ack_t; swdn_t_s <= swdn_t; fxh_t_s <= fxh_t; fxh_t_q <= fxh_t_s; fxd_s <= fxd;
    if (rst) begin req_t <= 1'b0; swack_t <= 1'b0; fxh_t_q <= 1'b0; end
    else begin
      if (cw_v & cw_ready) begin req_t <= ~req_t; h_ir <= cw_ir; h_d <= cw_d; end
      if (sw_ack) swack_t <= ~swack_t;
    end
  end
  assign cw_ready = (req_t == ack_t_s) & ~rst;
  wire   sw_wait = (swack_t != swdn_t_s);                                           // an ack is on its way to the 100 MHz side
  assign sw_have = swh_s & ~sw_wait;
  assign sw_data = swd_s;
  assign fx_have = (fxh_t_s != fxh_t_q);
  assign fx_data = fxd_s;
  assign fpe_v   = fpe_s;
  // ---------------------------------------------------------------- 100 MHz side
  logic rst2; logic swack_s, swack_q; logic sw_v_s, fx_v_s; logic [7:0] swi_s; logic [15:0] fxi_s; logic req_t_s;
  logic sw_done_f, fx_blk;
  logic cw_ready_f, fx_have_f; logic [31:0] fx_data_f;
  always_ff @(posedge clk2) begin
    rst2 <= rst; req_t_s <= req_t; swack_s <= swack_t; swack_q <= swack_s; sw_v_s <= sw_v & ~sw_wait; swi_s <= sw_info; fx_v_s <= fx_v; fxi_s <= fx_ir;
  end
  wire  cmd_pend = (req_t_s != ack_t);
  wire  sw_ack_f = (swack_s != swack_q);                                             // one 100 MHz clock
  always_ff @(posedge clk2) begin
    if (rst2) begin ack_t <= 1'b0; swdn_t <= 1'b0; fxh_t <= 1'b0; sw_done_f <= 1'b0; fx_blk <= 1'b0; end
    else begin
      if (cmd_pend & cw_ready_f) ack_t <= req_t_s;
      if (sw_ack_f) sw_done_f <= 1'b1; else if (~sw_v_s) sw_done_f <= 1'b0;
      swdn_t <= swack_q;                                                             // (one clock after the FPU has seen the ack: its sw_have has dropped)
      if (fx_have_f) begin fxh_t <= ~fxh_t; fxd <= fx_data_f; fx_blk <= 1'b1; end else if (~fx_v_s) fx_blk <= 1'b0;
    end
  end
  bu2_fpw #(.FIPR_SER(FIPR_SER), .FP2(1'b0)) fpw (.clk(clk2), .rst(rst2),
    .cw_v(cmd_pend), .cw_ir(h_ir), .cw_d(h_d), .cw_ready(cw_ready_f),
    .sw_v(sw_v_s & ~sw_done_f), .sw_info(swi_s), .sw_have(sw_have_f), .sw_data(sw_data_f), .sw_ack(sw_ack_f),
    .fx_v(fx_v_s & ~fx_blk), .fx_ir(fxi_s), .fx_have(fx_have_f), .fx_data(fx_data_f), .fpe_v(fpe_f));
endmodule
