// tb_xf.sv: a random test of dc_cpu2x's crossing (rtl/soc/dc_cpu2x.sv + dc_xfifo.sv) with a stub in place of bu2_top (module bu2_top below) and a model of dc_top's request side.
// The clocks are independent: clk 10000 ps, clk2 CK2_PS ps (tests/xfifo/run.sh: 6667 = 150 MHz, 6000, 5000, 8123 ...).
//   stub CPU (clk2): random writes (held until accepted) and reads (one outstanding, a rd_req only while no write is waiting: bu2_top's dd_ok); a write may follow a waiting read.  The ORDER
//     of acceptance (rd_req & rd_ready, wr_req & wr_ready) is the scoreboard; it checks the answers (address-dependent data, last beat, no rd_valid in two consecutive cycles) and the interrupt
//     bus (the code always belongs to the level: a coherent value) and counts oc_inv pulses (never two cycles in a row).
//   dc side (clk): random rd_ready (only while no write is at the port and no answer is in flight, like dc_top) / wr_ready; checks what it takes against the scoreboard (type, address,
//     data, byte enable); answers a read 3 - 20 clocks later with 4 beats, one a clock.
`timescale 1ps/1ps
module bu2_top #(parameter bit FPU=0, FIPR_SER=0, FP2=0, COP2=0, OBS=0, ORA=0) (
  input logic clk, rst_n, man_rst_n, oc_inv, big_endian, input logic irq_req, input logic [3:0] irq_lvl, input logic [11:0] irq_code, input logic nmi_req, nmi_bl_en,
  output logic irq_ack, irq_ack_nmi, sleeping,
  output logic rd_req, output logic [28:0] rd_addr, rd_addr_d, rd_addr_i, output logic rd_burst_d, rd_burst_i, rd_pick_d, rd_burst,
  input logic rd_ready, rd_valid, input logic [63:0] rd_data, input logic rd_last,
  output logic wr_req, output logic [28:0] wr_addr, output logic [63:0] wr_data, output logic [7:0] wr_be, output logic wr_burst, wr_last, input logic wr_ready,
  output logic [1:0] ret_n, output logic [31:0] dbg_pc, output logic [35:0] dbg_st, output logic trc_v, output logic [31:0] trc_pc);
  assign irq_ack = 0; assign irq_ack_nmi = 0; assign ret_n = 0; assign dbg_pc = 0; assign dbg_st = 0; assign trc_v = 0; assign trc_pc = 0; assign sleeping = 1'b0;
  logic rd_pick_q; logic [28:0] a_q;
  assign rd_addr_d = rd_addr; assign rd_addr_i = rd_addr; assign rd_burst_d = rd_burst; assign rd_burst_i = rd_burst; assign rd_pick_d = rd_pick_q;
  logic rdbusy, prev_v, prev_oc; integer beat, gap, ocn, err_irq;
  logic [63:0] exp_d;
  function automatic logic [63:0] dat(input logic [28:0] a, input integer k); dat = {35'd0, a} * 64'h9E3779B97F4A7C15 + k * 64'h0123456789ABCDEF; endfunction
  always_ff @(posedge clk) begin
    if (!rst_n) begin rd_req <= 0; wr_req <= 0; rdbusy <= 0; prev_v <= 0; gap <= 0; beat <= 0; ocn <= 0; prev_oc <= 0; end
    else begin
      prev_v <= rd_valid; prev_oc <= oc_inv;
      if (oc_inv) begin ocn <= ocn + 1; if (prev_oc) begin $display("TBXF ERR: oc_inv two cycles"); $root.tb_xf.err++; end end
      if (irq_req && irq_code != {irq_lvl, irq_lvl, irq_lvl}) begin $display("TBXF ERR: irq code %h with level %h", irq_code, irq_lvl); $root.tb_xf.err++; end
      if (rd_valid & prev_v) begin $display("TBXF ERR: rd_valid in two consecutive cycles"); $root.tb_xf.err++; end
      if (rd_valid) begin
        if (!rdbusy) begin $display("TBXF ERR: rd_valid without a read"); $root.tb_xf.err++; end
        if (rd_data !== dat(a_q, beat)) begin $display("TBXF ERR: answer %h expected %h (addr %h beat %0d)", rd_data, dat(a_q, beat), a_q, beat); $root.tb_xf.err++; end
        if (rd_last !== (beat == 3)) begin $display("TBXF ERR: last %b beat %0d", rd_last, beat); $root.tb_xf.err++; end
        beat <= (beat == 3) ? 0 : beat + 1; if (rd_last) begin rdbusy <= 0; $root.tb_xf.nans++; end
      end
      if (wr_req & wr_ready) begin
        wr_req <= 0;
        $root.tb_xf.sb_push(1'b1, wr_addr, wr_data, wr_be);
      end
      if (rd_req & rd_ready) begin
        rd_req <= 0; rdbusy <= 1; beat <= 0; a_q <= rd_addr;
        if (wr_req & wr_ready) $root.tb_xf.sb_swap();                       // (the DUT must not accept both: reported)
        $root.tb_xf.sb_push(1'b0, rd_addr, 64'd0, 8'd0);
      end
      if (gap > 0) gap <= gap - 1;
      else begin
        case ($urandom % 8)
          0, 1, 2, 3, 4: if (!wr_req || wr_ready) begin
              wr_req <= 1; wr_addr <= $urandom; wr_data <= {$urandom, $urandom}; wr_be <= $urandom; wr_burst <= $urandom; wr_last <= $urandom; gap <= $urandom % 3;
            end
          5, 6, 7: if (!rd_req && !rdbusy && !wr_req) begin
              rd_req <= 1; rd_addr <= $urandom; rd_burst <= 1; rd_pick_q <= $urandom; gap <= $urandom % 6;
            end
        endcase
      end
    end
  end
endmodule

module tb_xf;
  parameter int CK2_PS = 6667;
  parameter int NCYC = 200000;
  logic clk = 0, clk2 = 0, rst_n = 0, man_rst_n = 1;
  always #5000 clk = ~clk;
  always #(CK2_PS / 2) clk2 = ~clk2;
  integer err = 0, nans = 0, nrd = 0, nwr = 0;
  // scoreboard
  logic        sb_w [$]; logic [28:0] sb_a [$]; logic [63:0] sb_d [$]; logic [7:0] sb_b [$];
  function void sb_push(input logic w, input logic [28:0] a, input logic [63:0] d, input logic [7:0] b); sb_w.push_back(w); sb_a.push_back(a); sb_d.push_back(d); sb_b.push_back(b); endfunction
  function void sb_swap(); $display("TBXF ERR: a read and a write accepted in the same cycle"); err++; endfunction
  // interrupt bus (driven from clk)
  logic irq_req = 0, nmi_req = 0, oc_inv = 0; logic [3:0] irq_lvl = 0; logic [11:0] irq_code = 0; integer irq_n = 0, oc_n = 0, irq_t = 0;
  logic        rd_req, rd_burst_d, rd_burst_i, rd_pick_d, rd_burst, rd_ready, rd_valid, rd_last, wr_req, wr_burst, wr_last, wr_ready, sleeping, irq_ack, irq_ack_nmi;
  logic [28:0] rd_addr, rd_addr_d, rd_addr_i, wr_addr; logic [63:0] rd_data, wr_data; logic [7:0] wr_be; logic [1:0] ret_n; logic [31:0] dbg_pc;
  dc_cpu2x u_dut (.clk, .clk2, .rst_n, .man_rst_n, .oc_inv, .irq_req, .irq_lvl, .irq_code, .nmi_req, .irq_ack, .irq_ack_nmi, .sleeping,
    .rd_req, .rd_addr, .rd_addr_d, .rd_addr_i, .rd_burst_d, .rd_burst_i, .rd_pick_d, .rd_burst, .rd_ready, .rd_valid, .rd_data, .rd_last,
    .wr_req, .wr_addr, .wr_data, .wr_be, .wr_burst, .wr_last, .wr_ready, .ret_n, .dbg_pc);
  function automatic logic [63:0] dat(input logic [28:0] a, input integer k); dat = {35'd0, a} * 64'h9E3779B97F4A7C15 + k * 64'h0123456789ABCDEF; endfunction
  // dc side
  integer dly = -1, bt = 0; logic [28:0] ans_a; logic ans_go = 0; integer rd_lat_sum = 0, rd_lat_n = 0;
  logic wq_stall;
  logic rnd_r = 0; always_ff @(posedge clk) rnd_r <= ($urandom % 4 != 0);
  assign rd_ready = (dly < 0) && !ans_go && rnd_r && !wr_req;
  always_ff @(posedge clk) begin : dcside
    rd_valid <= 0; rd_last <= 0; rd_data <= 64'hx;
    wr_ready <= ($urandom % 4 != 0);
    if (!rst_n) begin dly <= -1; ans_go <= 0; end
    else begin
      if (wr_req & wr_ready) begin
        if (sb_w.size() == 0) begin $display("TBXF ERR: write taken with an empty scoreboard"); err++; end
        else begin
          if (!sb_w[0] || sb_a[0] !== wr_addr || sb_d[0] !== wr_data || sb_b[0] !== wr_be) begin $display("TBXF ERR: write %h %h %h but the scoreboard has w%b %h %h %h", wr_addr, wr_data, wr_be, sb_w[0], sb_a[0], sb_d[0], sb_b[0]); err++; end
          void'(sb_w.pop_front()); void'(sb_a.pop_front()); void'(sb_d.pop_front()); void'(sb_b.pop_front()); nwr++;
        end
      end
      if (rd_req & rd_ready) begin
        if (sb_w.size() == 0) begin $display("TBXF ERR: read taken with an empty scoreboard"); err++; end
        else begin
          if (sb_w[0] || sb_a[0] !== rd_addr) begin $display("TBXF ERR: read %h but the scoreboard has w%b %h", rd_addr, sb_w[0], sb_a[0]); err++; end
          void'(sb_w.pop_front()); void'(sb_a.pop_front()); void'(sb_d.pop_front()); void'(sb_b.pop_front()); nrd++;
        end
        ans_a <= rd_addr; dly <= 3 + $urandom % 18; bt <= 0;
      end
      if (dly > 0) dly <= dly - 1;
      else if (dly == 0) begin ans_go <= 1; dly <= -1; end
      if (ans_go) begin
        rd_valid <= 1; rd_data <= dat(ans_a, bt); rd_last <= (bt == 3); bt <= bt + 1;
        if (bt == 3) ans_go <= 0;
      end
    end
  end
  // the interrupt bus and oc_inv
  always_ff @(posedge clk) begin
    oc_inv <= 0;
    irq_t <= irq_t + 1;
    if (rst_n && irq_t % 29 == 0 && $urandom % 3 == 0) begin automatic logic [3:0] l = $urandom; irq_lvl <= l; irq_code <= {l, l, l}; irq_req <= $urandom; nmi_req <= $urandom; end
    if (rst_n && irq_t % 23 == 0 && $urandom % 2) begin oc_inv <= 1; oc_n <= oc_n + 1; end
  end
  initial begin
      repeat (30) @(posedge clk); rst_n = 1;
    repeat (NCYC) @(posedge clk);
    // let everything drain: stop new traffic is not possible in the stub, so just compare counts
    $display("TBXF clk2 %0d ps: %0d reads %0d writes taken, %0d answers, %0d / %0d oc_inv pulses seen, %0d errors", CK2_PS, nrd, nwr, nans, u_dut.u_cpu.ocn, oc_n, err);
    if (err == 0 && nrd > 1000 && nwr > 1000 && nans + 1 >= nrd - 1) $display("TBXF PASS"); else $display("TBXF FAIL");
    $finish;
  end
endmodule
