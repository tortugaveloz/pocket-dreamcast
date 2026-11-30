// Lockstep equivalence wrapper: the working-tree sh4_dcache / sh4_icache / sh4_mul against reference copies (ref_*, taken
// from a git revision by tools/eq_check.sh) on the same inputs. tb_eq.cpp drives random inputs and compares the outputs.
module eq_top
  import sh4_pkg::*;
(
  input  logic        clk,
  input  logic        rst,
  // dcache inputs
  input  logic        e_req, e_st, m_mv, m_done, m_last, x_flush,
  input  logic [31:0] e_addr,
  input  logic        w_req,
  input  logic [31:0] w_addr, w_data,
  input  logic [3:0]  w_be,
  input  logic [2:0]  w_op,
  input  logic        creg_we, creg_re,
  input  logic [31:0] creg_addr, creg_wdata,
  input  logic        d_rd_ready, d_rd_valid, d_rd_last,
  input  logic [63:0] rd_data,
  input  logic        wr_ready,
  // icache inputs
  input  logic        ice, ici, if_req,
  input  logic [31:0] if_addr,
  input  logic [2:0]  if_tag,
  input  logic        i_rd_ready, i_rd_valid, i_rd_last,
  // mul inputs
  input  logic        mu_start,
  input  logic [3:0]  mu_kind,
  input  logic [31:0] mu_a, mu_b, mu_wdata,
  input  logic        mu_sbit, mu_wr_h, mu_wr_l,
  // results: one bit per compared output group (1 = mismatch)
  output logic [15:0] bad
);
  typedef struct packed {
    logic [31:0] m_rdata; logic m_miss, hold, w_full; logic [31:0] creg_rdata; logic ccr_ice, ici_pulse;
    logic rd_req; logic [28:0] rd_addr; logic rd_burst;
    logic wr_req; logic [28:0] wr_addr; logic [63:0] wr_data; logic [7:0] wr_be; logic wr_burst, wr_last;
  } dco_t;
  dco_t dn, dr;
  sh4_dcache dut_d (.clk, .rst, .e_req, .e_st, .e_addr, .e_regpg(e_addr[31:8] == 24'hFF0000), .m_mv, .m_done, .m_last, .x_flush,
    .m_rdata(dn.m_rdata), .m_miss(dn.m_miss), .hold(dn.hold),
    .w_req, .w_addr, .w_data, .w_be, .w_op, .w_full(dn.w_full),
    .creg_we, .creg_re, .creg_addr, .creg_wdata, .creg_rdata(dn.creg_rdata), .ccr_ice(dn.ccr_ice), .ici_pulse(dn.ici_pulse),
    .rd_req(dn.rd_req), .rd_addr(dn.rd_addr), .rd_burst(dn.rd_burst), .rd_ready(d_rd_ready), .rd_valid(d_rd_valid),
    .rd_data, .rd_last(d_rd_last),
    .wr_req(dn.wr_req), .wr_addr(dn.wr_addr), .wr_data(dn.wr_data), .wr_be(dn.wr_be), .wr_burst(dn.wr_burst),
    .wr_last(dn.wr_last), .wr_ready);
  ref_dcache ref_d (.clk, .rst, .e_req, .e_st, .e_addr, .m_mv, .m_done, .m_last, .x_flush,
    .m_rdata(dr.m_rdata), .m_miss(dr.m_miss), .hold(dr.hold),
    .w_req, .w_addr, .w_data, .w_be, .w_op, .w_full(dr.w_full),
    .creg_we, .creg_re, .creg_addr, .creg_wdata, .creg_rdata(dr.creg_rdata), .ccr_ice(dr.ccr_ice), .ici_pulse(dr.ici_pulse),
    .rd_req(dr.rd_req), .rd_addr(dr.rd_addr), .rd_burst(dr.rd_burst), .rd_ready(d_rd_ready), .rd_valid(d_rd_valid),
    .rd_data, .rd_last(d_rd_last),
    .wr_req(dr.wr_req), .wr_addr(dr.wr_addr), .wr_data(dr.wr_data), .wr_be(dr.wr_be), .wr_burst(dr.wr_burst),
    .wr_last(dr.wr_last), .wr_ready);

  logic        in_ready, in_rvalid, ir_ready, ir_rvalid, in_rd_req, ir_rd_req, in_rd_burst, ir_rd_burst;
  logic [63:0] in_rdata, ir_rdata; logic [2:0] in_rtag, ir_rtag; logic [28:0] in_rd_addr, ir_rd_addr;
`ifndef EQ_IWAYS
`define EQ_IWAYS 2
`define EQ_ISETB 7
`endif
  sh4_icache #(.IWAYS(`EQ_IWAYS), .ISETB(`EQ_ISETB)) dut_i (.clk, .rst, .ice, .ici, .if_req, .if_addr, .if_tag, .if_ready(in_ready), .if_rvalid(in_rvalid),
    .if_rdata(in_rdata), .if_rtag(in_rtag), .rd_req(in_rd_req), .rd_addr(in_rd_addr), .rd_burst(in_rd_burst),
    .rd_ready(i_rd_ready), .rd_valid(i_rd_valid), .rd_data, .rd_last(i_rd_last));
  ref_icache ref_i (.clk, .rst, .ice, .ici, .if_req, .if_addr, .if_tag, .if_ready(ir_ready), .if_rvalid(ir_rvalid),
    .if_rdata(ir_rdata), .if_rtag(ir_rtag), .rd_req(ir_rd_req), .rd_addr(ir_rd_addr), .rd_burst(ir_rd_burst),
    .rd_ready(i_rd_ready), .rd_valid(i_rd_valid), .rd_data, .rd_last(i_rd_last));

  logic [31:0] mn_h, mn_l, mr_h, mr_l; logic mn_busy, mr_busy;
  sh4_mul dut_m (.clk, .rst, .start(mu_start), .kind(mu_kind), .a(mu_a), .b(mu_b), .sbit(mu_sbit), .wr_h(mu_wr_h),
    .wr_l(mu_wr_l), .wdata(mu_wdata), .mach(mn_h), .macl(mn_l), .busy(mn_busy));
  ref_mul ref_m (.clk, .rst, .start(mu_start), .kind(mu_kind), .a(mu_a), .b(mu_b), .sbit(mu_sbit), .wr_h(mu_wr_h),
    .wr_l(mu_wr_l), .wdata(mu_wdata), .mach(mr_h), .macl(mr_l), .busy(mr_busy));

  always_comb begin
    bad = '0;
    // dcache: control outputs always; data only where the receiver looks at it
    bad[0] = {dn.m_miss, dn.hold, dn.w_full, dn.ccr_ice, dn.ici_pulse, dn.rd_req, dn.wr_req}
          != {dr.m_miss, dr.hold, dr.w_full, dr.ccr_ice, dr.ici_pulse, dr.rd_req, dr.wr_req};
    bad[1] = m_mv && !dr.m_miss && (dn.m_rdata != dr.m_rdata);
    bad[2] = dn.creg_rdata != dr.creg_rdata;
    bad[3] = dr.rd_req && {dn.rd_addr, dn.rd_burst} != {dr.rd_addr, dr.rd_burst};
    bad[4] = dr.wr_req && {dn.wr_addr, dn.wr_data, dn.wr_be, dn.wr_burst, dn.wr_last}
                       != {dr.wr_addr, dr.wr_data, dr.wr_be, dr.wr_burst, dr.wr_last};
    // icache
    bad[5] = {in_ready, in_rvalid, in_rd_req} != {ir_ready, ir_rvalid, ir_rd_req};
    bad[6] = ir_rvalid && {in_rdata, in_rtag} != {ir_rdata, ir_rtag};
    bad[7] = ir_rd_req && {in_rd_addr, in_rd_burst} != {ir_rd_addr, ir_rd_burst};
    // mul
    bad[8] = {mn_h, mn_l, mn_busy} != {mr_h, mr_l, mr_busy};
    // informational (not failures): unqualified data outputs differ
    bad[12] = dn.m_rdata != dr.m_rdata;
    bad[13] = {dn.wr_addr, dn.wr_data, dn.wr_be, dn.wr_burst, dn.wr_last} != {dr.wr_addr, dr.wr_data, dr.wr_be, dr.wr_burst, dr.wr_last};
    bad[14] = {dn.rd_addr, dn.rd_burst} != {dr.rd_addr, dr.rd_burst};
    bad[15] = {in_rdata, in_rtag, in_rd_addr, in_rd_burst} != {ir_rdata, ir_rtag, ir_rd_addr, ir_rd_burst};
  end
  // the first few mismatches, for debugging
  int nshow = 0;
  always_ff @(posedge clk) if (|bad[11:0] && nshow < 4) begin
    nshow <= nshow + 1;
    $display("mismatch bits %b: mul new %h:%h busy %b ref %h:%h busy %b", bad[11:0], mn_h, mn_l, mn_busy, mr_h, mr_l, mr_busy);
  end
endmodule
