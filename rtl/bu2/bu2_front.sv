// Step 1 of the incremental 200 MHz SH-4: fetch (bu2_ifq: C0..C3) + two-stage decoder (bu2_dec: A match lines, B control registers), nothing else.
// `adv` is a register of the caller: when 0 the whole front end holds (it later comes from the issue stage's registered stall).
module bu2_front #(parameter int ISETB = 8) (
  input  logic        clk, rst,
  input  logic [2:0]  redir_vv, input logic [31:0] redir_pc,
  input  logic        adv,
  output logic        rd_req, output logic [28:0] rd_addr, input logic rd_ready, rd_valid, input logic [63:0] rd_data, input logic rd_last,
  output logic        u_v,
  output logic [4:0]  u_ra, u_rb, u_w0i,
  output logic        u_ua, u_ub, u_w0, u_late, u_bimm, u_wt, u_rt, u_unk,
  output logic [31:0] u_imm,
  output logic [bu2_pkg::XCW-1:0] u_xc,
  output logic [15:0] u_ts,
  output logic [31:0] u_pc
);
  logic        dq_v; logic [15:0] dq_ir; logic [31:0] dq_pc;
  bu2_ifq #(.ISETB(ISETB)) u_if (.clk, .rst, .redir_vv, .redir_pc, .dq_v, .dq_ir, .dq_pc, .dq_pop(adv), .rd_req, .rd_addr, .rd_ready, .rd_valid, .rd_data, .rd_last);
  logic [31:0] a_pc;
  always_ff @(posedge clk) if (adv) begin a_pc <= dq_pc; u_pc <= a_pc; end
  bu2_dec dec (.clk, .rst, .adv_a(adv), .adv_b(adv), .flush(redir_vv[1]), .ir(dq_ir), .ir_v(dq_v), .u_v, .u_ra, .u_rb, .u_w0i, .u_ua, .u_ub, .u_w0, .u_late, .u_bimm, .u_wt, .u_rt, .u_unk, .u_imm, .u_xc, .u_ts);
endmodule
