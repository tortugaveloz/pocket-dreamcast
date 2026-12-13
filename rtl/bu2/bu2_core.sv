// Incremental 200 MHz SH-4 integer core. Step 2: fetch (bu2_ifq) -> decode A (match lines) -> decode B (control registers) -> RR (bu2_rr) -> X (bu2_x) -> M1 -> M2 (register write).
// No branches, no memory, no T bit yet: straight-line code of MOV #imm / MOV / ADD / SUB / AND / OR / XOR / NOT / NOP.
module bu2_core
  import bu2_pkg::*;
#(parameter int ISETB = 8, parameter logic [31:0] RESET_PC = 32'hA0000000) (
  input  logic        clk, rst,
  output logic        rd_req, output logic [28:0] rd_addr, input logic rd_ready, rd_valid, input logic [63:0] rd_data, input logic rd_last,
  output logic        wb_we, output logic [4:0] wb_wi, output logic [31:0] wb_wd,
  output logic        dr_req, output logic [31:0] dr_addr, output logic [1:0] dr_size, input logic [31:0] dr_data,
  output logic        dw_req, output logic [31:0] dw_addr, dw_data, output logic [1:0] dw_size,
  output logic        u_unk_o
`ifdef BU2_DBG
  , output logic dbg_ret, output logic [31:0] dbg_pc, output logic dbg_redir, output logic [31:0] dbg_rpc, dbg_pr0, output logic [31:0] dbg_sn_r, dbg_sn_w, output logic [31:0] dbg_a, dbg_b, dbg_u, output logic [5:0] dbg_fl
`endif
);
  // reset: registered copies, one per block (the reset input of a block has 100+ loads)
  (* dont_merge, preserve *) logic [3:0] rst_c;
  always_ff @(posedge clk) rst_c <= {4{rst}};
  logic [2:0]  redir_vv; logic [31:0] redir_pc;                 // from RR (taken branches)
  logic        dq_v; logic [15:0] dq_ir; logic [31:0] dq_pc;
  logic        stall_q; logic [5:0] stall_c;
  bu2_ifq #(.ISETB(ISETB), .RESET_PC(RESET_PC)) u_if (.clk, .rst(rst_c[0]), .redir_vv, .redir_pc, .dq_v, .dq_ir, .dq_pc, .dq_pop(~stall_c[0]), .rd_req, .rd_addr, .rd_ready, .rd_valid, .rd_data, .rd_last);
  logic        u_v, u_ua, u_ub, u_w0, u_late, u_bimm, u_wt, u_rt, u_unk, u_adja, u_adjb, u_m1a, u_m1b, u_wp11, u_wp13, u_wp2, u_wp3, u_ld, u_pcimm, u_seq, u_sec, seq_nxo, d_ld, x_w0, x_ld, x_ldv, d_w0, d_wt, sr_t, sr_tb, u_m2a, u_m2b, u_m3a, u_m3b, u_m2c, u_m3c, m1_w0, m1_ldf, u_br, u_bt, u_bf, u_dly, u_wpr, u_ind, u_rts, u_uc, u_st, u_adjc, u_m1c; logic [31:0] u_tgt, u_pc4; logic [1:0] u_sz; logic [4:0] u_rc; logic [4:0] d_w0i, x_w0i, m1_w0i; logic [31:0] ld_val; logic [4:0] u_ra, u_rb, u_w0i; logic [31:0] u_imm; logic [XCW-1:0] u_xc; logic [bu2_pkg::TSW-1:0] u_ts;
  bu2_dec dec (.clk, .rst(rst_c[1]), .adv_a(~stall_c[1]), .adv_b(~stall_c[1]), .adv_c(~stall_c[2]), .flush(redir_vv[1]), .ir(dq_ir), .ir_v(dq_v), .ir_pc(dq_pc[31:1]), .*);
  assign u_unk_o = u_unk;
  logic        x_st; logic [1:0] x_sz; logic [31:0] opc;
  logic        x_v, x_cin; logic [31:0] opa, opb, m1_r, m1_s, m1_o; logic m1_add; logic [XCW-1:0] x_xc;
  logic        t_c, o_ax31, o_bx31, o_a31, o_a0, alo1; logic [3:0] eqb, tstb, azb; logic [31:0] m1_h, m1_p;
  bu2_rr rr (.seq_nx(seq_nxo), .u_uc, .u_st, .u_adjc, .u_m1c, .u_sz, .u_rc, .x_st, .x_sz, .opc, .clk, .rst(rst_c[2]), .flush(redir_vv[1]), .redir_vv, .redir_pc, .u_br, .u_bt, .u_bf, .u_dly, .u_wpr, .u_ind, .u_rts, .u_tgt, .u_pc4, .stall_q, .stall_c, .u_v, .u_ua, .u_ub, .u_w0, .u_bimm, .u_adja, .u_adjb, .u_m1a, .u_m1b, .u_m2a, .u_m2b, .u_m3a, .u_m3b, .u_m2c, .u_m3c, .u_wp11, .u_wp13, .u_wp2, .u_wp3, .u_ld, .u_pcimm, .u_sec, .u_wt, .u_ts, .d_w0_o(d_w0), .d_wt_o(d_wt), .d_ld_o(d_ld), .x_w0_o(x_w0), .x_ld_o(x_ld), .x_w0i_o(x_w0i), .m1_w0_o(m1_w0), .m1_ld_o(m1_ldf), .m1_w0i_o(m1_w0i), .x_ldv, .ld_val, .d_w0i_o(d_w0i), .sr_t, .sr_tb, .x_wt, .x_ts, .u_ra, .u_rb, .u_w0i, .u_imm, .u_xc, .m1_s, .m1_o, .m1_h, .m1_p, .m1_add, .m1_r, .x_v, .opa, .opb, .x_cin, .x_xc, .wb_we, .wb_wi, .wb_wd);
  logic x_wt; logic [bu2_pkg::TSW-1:0] x_ts;
  bu2_tflag tf (.clk, .rst(rst_c[3]), .x_wt, .x_ts, .t_c, .o_ax31, .o_bx31, .o_a31, .o_a0, .alo1, .eqb, .tstb, .azb, .s31(m1_s[31]), .sr_t, .sr_tb, .m1_wt_o());
  bu2_x  alu (.clk, .a(opa), .b(opb), .cin(x_cin), .t_in(sr_t), .xc(x_xc), .res_s(m1_s), .res_o(m1_o), .res_h(m1_h), .res_p(m1_p), .*);
  // memory port: stores at M1 (the address is the adder's result register, the data the operand c register)
  logic m1_st; logic [1:0] m1_sz; logic [31:0] m1_c;
  always_ff @(posedge clk) begin m1_st <= x_st; m1_sz <= x_sz; m1_c <= opc; end
  // loads: request at M1 (address = the adder result), the data comes back in M2 (a register of the caller / the cache's output), is aligned and sign-extended here and written at the end of M2
  logic m1_ld; logic [1:0] m1_ldsz, m2_sz; logic [1:0] m2_ea;
  always_ff @(posedge clk) begin m1_ld <= x_ldv; m1_ldsz <= x_sz; m2_sz <= m1_ldsz; m2_ea <= m1_s[1:0]; end
  assign dr_req = m1_ld; assign dr_addr = m1_s; assign dr_size = m1_ldsz;
  logic [7:0] lb_; logic [15:0] lh_;
  always_comb begin
    lb_ = dr_data[8*m2_ea +: 8]; lh_ = m2_ea[1] ? dr_data[31:16] : dr_data[15:0];
    case (m2_sz)
      2'd0:    ld_val = {{24{lb_[7]}}, lb_};
      2'd1:    ld_val = {{16{lh_[15]}}, lh_};
      default: ld_val = dr_data;
    endcase
  end
  assign dw_req = m1_st; assign dw_addr = m1_s; assign dw_data = m1_c; assign dw_size = m1_sz;
`ifdef BU2_DBG
  // retire trace: the pc of the micro-op travels with it
  logic [31:0] a_pc, b_pc, u_pc, d_pc, x_pc, m1_pc, m2_pc, m3_pc; logic m1_vv, m2_vv, m3_vv; logic d_s1, x_s1, m1_s1, m2_s1, m3_s1; logic [31:0] sn_c, x_sn, m1_sn, m2_sn, m3_sn;
  always_ff @(posedge clk) begin
    if (~stall_c[1]) begin a_pc <= dq_pc; b_pc <= a_pc; end
    if (~stall_c[2] & ~u_seq) u_pc <= b_pc;
    if (~stall_c[3]) d_pc <= u_pc;
    x_pc <= d_pc; m1_pc <= x_pc;
    if (~stall_c[3]) d_s1 <= u_seq; x_s1 <= d_s1; m1_s1 <= x_s1; m2_s1 <= m1_s1; m3_s1 <= m2_s1;
    m1_vv <= x_v; m2_vv <= m1_vv; m2_pc <= m1_pc; m3_vv <= m2_vv; m3_pc <= m2_pc;
    if (rst) sn_c <= 32'd0; else if (x_v) sn_c <= sn_c + 32'd1;
    m1_sn <= sn_c; m2_sn <= m1_sn; m3_sn <= m2_sn;
  end
  assign dbg_a = a_pc; assign dbg_b = b_pc; assign dbg_u = u_pc; assign dbg_fl = {u_seq, u_v, stall_c[1], stall_c[2], dec.b_v, dec.a_v};
  assign dbg_ret = m3_vv & ~m3_s1; assign dbg_pc = m3_pc; assign dbg_sn_r = m3_sn; assign dbg_sn_w = m3_sn; assign dbg_redir = redir_vv[0]; assign dbg_rpc = redir_pc;
`endif
endmodule
