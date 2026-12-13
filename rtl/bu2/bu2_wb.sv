// Write buffer of the incremental 200 MHz SH-4 (write-through data cache): the stores of M4 are pushed into a 4-entry FIFO and leave it on the write bus (`wr_*`, one store per
// handshake). `full` and `empty` are registers (formed from the next count): a store that finds the buffer full is replayed by the core, the line fill waits for `empty`.
module bu2_wb (
  input  logic        clk, rst,
  input  logic        push, input logic [31:0] p_addr, p_data, input logic [1:0] p_size,       // a store of M4 (the caller has checked `full`)
  output logic        full, empty,
  output logic        wr_req, output logic [31:0] wr_addr, wr_data, output logic [1:0] wr_size, input logic wr_ready
);
  (* ramstyle = "logic" *) logic [31:0] ea [0:3]; (* ramstyle = "logic" *) logic [31:0] ed [0:3]; (* ramstyle = "logic" *) logic [1:0] es [0:3];
  logic [1:0] wp, rp; logic [2:0] cnt;
  wire  pop = wr_req & wr_ready;
  assign wr_req  = ~empty;
  assign wr_addr = ea[rp]; assign wr_data = ed[rp]; assign wr_size = es[rp];
  wire [2:0] cnt_nx = cnt + {2'b0, push} - {2'b0, pop};
  always_ff @(posedge clk) begin
    if (rst) begin wp <= 2'd0; rp <= 2'd0; cnt <= 3'd0; full <= 1'b0; empty <= 1'b1; end
    else begin
      if (push) begin ea[wp] <= p_addr; ed[wp] <= p_data; es[wp] <= p_size; wp <= wp + 2'd1; end
      if (pop) rp <= rp + 2'd1;
      cnt <= cnt_nx; full <= (cnt_nx == 3'd4); empty <= (cnt_nx == 3'd0);
    end
  end
endmodule
