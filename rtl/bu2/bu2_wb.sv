// Write buffer of the incremental 200 MHz SH-4 (write-through data cache): the stores of M4 are pushed into a 4-entry FIFO and leave it on the write bus (`wr_*`, one store per
// handshake). `full` and `empty` are registers (formed from the next count): a store that finds the buffer full is replayed by the core, the line fill waits for `empty`.
// A free entry takes the store port every clock (its enable is its own valid bit, a register); the entry becomes valid when the store is pushed (one-hot write / read pointers).
module bu2_wb (
  input  logic        clk, rst,
  input  logic        push, input logic [31:0] p_addr, p_data, input logic [1:0] p_size,       // a store of M4 (the caller has checked `full`)
  output logic        full, empty, full_nx,
  input  logic        wr_hold,                                    // the output waits (a store through the uncached alias must not overtake the read of the line a fill is reading)
  output logic        wr_req, output logic [31:0] wr_addr, wr_data, output logic [1:0] wr_size, input logic wr_ready
);
  logic [31:0] ea [0:3]; logic [31:0] ed [0:3]; logic [1:0] es [0:3];
  logic [3:0] ev, wph, rph; (* dont_merge, preserve *) logic [3:0] rph_a, rph_d; logic [2:0] cnt; logic cnt3;      // (private copies of the read pointer for the address and the data multiplexers: 66 loads on one net were a worst-path family)
  wire  pop = wr_req & wr_ready;
  assign wr_req  = ~empty & ~wr_hold;
  always_comb begin
    wr_addr = '0; wr_data = '0; wr_size = '0;
    for (int k = 0; k < 4; k++) begin wr_addr |= {32{rph_a[k]}} & ea[k]; wr_data |= {32{rph_d[k]}} & ed[k]; wr_size |= {2{rph[k]}} & es[k]; end
  end
  wire [2:0] cnt_nx = cnt + {2'b0, push} - {2'b0, pop};
  assign full_nx = (full & (push ~^ pop)) | (cnt3 & push & ~pop);      // (the next `full` from the registered count flags: cnt == 4 or cnt == 3, push and pop: no adder / subtractor in front of the compare)
  always_ff @(posedge clk) begin
    for (int k = 0; k < 4; k++) if (~ev[k]) begin ea[k] <= p_addr; ed[k] <= p_data; es[k] <= p_size; end      // (a free entry takes the store port in every clock: it only becomes valid when `push` says so)
    if (rst) begin ev <= 4'b0; wph <= 4'b0001; rph <= 4'b0001; rph_a <= 4'b0001; rph_d <= 4'b0001; cnt <= 3'd0; cnt3 <= 1'b0; full <= 1'b0; empty <= 1'b1; end
    else begin
      ev <= (ev | ({4{push}} & wph)) & ~({4{pop}} & rph);
      if (push) wph <= {wph[2:0], wph[3]};
      if (pop) begin rph <= {rph[2:0], rph[3]}; rph_a <= {rph_a[2:0], rph_a[3]}; rph_d <= {rph_d[2:0], rph_d[3]}; end
      cnt <= cnt_nx; cnt3 <= (cnt_nx == 3'd3); full <= (cnt_nx == 3'd4); empty <= (cnt_nx == 3'd0);
    end
  end
endmodule
