// Data cache line fill of the incremental 200 MHz SH-4 (write-through, no write allocate: only loads fill): on a miss (`miss_q`: a load missed in M3, it is replayed by the core) the
// line is read from the bus (8 words in order) into a line buffer (one enable per word, a one-hot ring selects the word), and written into the arrays through a register
// (`wd_q`) in the clocks the store port is free; the tag is invalidated before the first word is written and set valid after the last one, unless a store hit the line meanwhile
// (then the line stays invalid and the next access fills it again).
module bu2_dfill (
  input  logic        clk, rst,
  input  logic        miss_q, input logic [31:0] miss_addr,       // a load missed (its address; only the line matters)
  input  logic        st_v, input logic [31:0] st_addr,           // the stores that go to memory (dirty check)
  input  logic        wb_empty,                                   // the write buffer is empty (a line is read only after the stores in front of it have been written)
  input  logic        store_busy,                                 // the array write port is used by a store of the core this clock (a register)
  output logic        dd_req, output logic [31:0] dd_addr, input logic dd_ready, dd_valid, input logic [31:0] dd_data, input logic dd_last,
  output logic        f_dwe, output logic [11:0] f_dwa, output logic [31:0] f_dwd,
  output logic        f_twe, output logic [8:0] f_twa, output logic [15:0] f_twd,
  output logic        busy
);
  typedef enum logic [4:0] {S_IDLE, S_REQ, S_FILL, S_INV, S_INV2, S_WR, S_SET, S_SET2, S_TAG, S_W1, S_W2, S_W3, S_W4, S_W5} st_t;
  st_t st;
  logic [31:0] lw [0:7]; logic [7:0] wsel, rsel; logic [8:0] lidx; logic [14:0] ltag; logic [3:0] sent; logic dirty;
  logic [31:0] wd_q; logic [11:0] wa_q; logic wv_q;
  logic st_eq_hi, st_eq_lo, st_v1, st_hit_line;                    // the dirty compare in two registered steps
  assign busy = (st != S_IDLE);
  assign dd_req = (st == S_REQ) & wb_empty;
  assign dd_addr = {3'b000, ltag, lidx, 5'd0};
  assign f_dwe = wv_q & ~store_busy;
  assign f_dwa = wa_q; assign f_dwd = wd_q;
  wire  watch = (st == S_W1) | (st == S_W2) | (st == S_W3) | (st == S_W4) | (st == S_W5);
  assign f_twe = (st == S_INV) | (st == S_TAG) | (watch & st_hit_line);          // (watch: a store whose tag read came before the tag was set valid and that reached the write path after the dirty check: the line is invalidated again)
  assign f_twa = lidx;
  assign f_twd = (st == S_TAG) ? {~dirty, ltag} : 16'd0;
  wire  accept = ~wv_q | f_dwe;                                    // the write register is free (or is written now)
  logic dv_q, dl_q; logic [31:0] dr_q;                              // the read data of the bus, registered (fan-out of the line buffer enables behind a register)
  always_ff @(posedge clk) begin dv_q <= dd_valid; dl_q <= dd_last; dr_q <= dd_data; end
  genvar i;
  generate for (i = 0; i < 8; i++) begin : g_w
    always_ff @(posedge clk) if ((st == S_FILL) & dv_q & wsel[i]) lw[i] <= dr_q;
  end endgenerate
  logic [31:0] rd;
  always_comb begin rd = '0; for (int k = 0; k < 8; k++) rd |= {32{rsel[k]}} & lw[k]; end
  always_ff @(posedge clk) begin st_eq_hi <= (st_addr[28:14] == ltag); st_eq_lo <= (st_addr[13:5] == lidx); st_v1 <= st_v; end
  always_ff @(posedge clk) st_hit_line <= st_v1 & st_eq_hi & st_eq_lo;
  // control: only the state, the write valid and the dirty flag are reset; the data path registers (index, tag, word selects, counters, write register) are not
  always_ff @(posedge clk) begin
    if (rst) begin st <= S_IDLE; wv_q <= 1'b0; dirty <= 1'b0; end
    else begin
      if (st != S_IDLE && st_hit_line) dirty <= 1'b1;
      case (st)
        S_IDLE: if (miss_q) begin dirty <= 1'b0; st <= S_REQ; end
        S_REQ:  if (dd_ready && wb_empty) st <= S_FILL;
        S_FILL: if (dv_q & dl_q) st <= S_INV;
        S_INV:  st <= S_INV2;                                 // (a store that read the old tag may still write the array two clocks later: the first fill word waits for it)
        S_INV2: st <= S_WR;
        S_WR:   begin
          if (f_dwe) wv_q <= 1'b0;
          if (accept && sent != 4'd8) wv_q <= 1'b1;
          if (sent == 4'd8 && (accept || !wv_q)) begin if (!wv_q || f_dwe) st <= S_SET; end
        end
        S_SET:  st <= S_SET2;
        S_SET2: st <= S_TAG;                                  // (one clock for the dirty compare of a store of the last moment)
        S_TAG:  st <= S_W1;
        S_W1:   st <= st_hit_line ? S_IDLE : S_W2;
        S_W2:   st <= st_hit_line ? S_IDLE : S_W3;
        S_W3:   st <= st_hit_line ? S_IDLE : S_W4;
        S_W4:   st <= st_hit_line ? S_IDLE : S_W5;
        S_W5:   st <= S_IDLE;
        default: st <= S_IDLE;
      endcase
    end
  end
  always_ff @(posedge clk) begin
    if (st == S_IDLE && miss_q) begin lidx <= miss_addr[13:5]; ltag <= miss_addr[28:14]; wsel <= 8'd1; end
    if (st == S_FILL && dv_q) begin wsel <= {wsel[6:0], wsel[7]}; if (dl_q) begin rsel <= 8'd1; sent <= 4'd0; end end
    if (st == S_WR && accept && sent != 4'd8) begin wd_q <= rd; wa_q <= {lidx, sent[2:0]}; rsel <= {rsel[6:0], rsel[7]}; sent <= sent + 4'd1; end
  end
endmodule
