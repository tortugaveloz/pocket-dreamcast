// Data cache of the incremental 200 MHz SH-4, slice D1 (standalone study): 16 KiB direct mapped (512 lines of 32 bytes), M10K data (4 byte lanes of 4096 x 8) and tags
// (512 x 16), write-through, no write allocate (loads allocate on a miss: the fill port; a store only updates a line it hits). The array index comes from small 14-bit adders
// (one per byte lane and one for the tags, each with its own 4 RAM blocks to drive) on the operand registers of X, so the RAMs read in M1, their output registers hold the word and
// the tag in M2 and the load data is ready at the end of M2, as with the ideal memory of the core (no extra stage):
//   X   : index adders (opa + opb, bits 13:2) -> RAM address registers; the full adder result is registered as the address of M1
//   M1  : array read inside the M10K (address register -> output register)
//   M2  : tag compare (2 LUT levels) -> hit_q; byte / half select and sign extension of the word -> ld_data (registered at the end of M2)
//   M3  : a store hit writes the array (byte enables), the store goes to the write path in any case
module bu2_dcbyte (                   // 4096 x 8, one byte lane of the data array (the array at module scope)
  input  logic        clk,
  input  logic        we, input logic [11:0] wa, input logic [7:0] wd,
  input  logic [11:0] ra,
  output logic [7:0]  q
);
  (* ramstyle = "M10K, no_rw_check" *) logic [7:0] m [0:4095];
  logic [7:0] q0;
  always_ff @(posedge clk) begin
    if (we) m[wa] <= wd;
    q0 <= m[ra];
    q  <= q0;
  end
endmodule

module bu2_dctag (                    // 512 x 16: {valid, tag[14:0]}
  input  logic        clk,
  input  logic        we, input logic [8:0] wa, input logic [15:0] wd,
  input  logic [8:0]  ra,
  output logic [15:0] q
);
  (* ramstyle = "M10K, no_rw_check" *) logic [15:0] m [0:511];
  logic [15:0] q0;
  always_ff @(posedge clk) begin
    if (we) m[wa] <= wd;
    q0 <= m[ra];
    q  <= q0;
  end
endmodule

module bu2_dc (
  input  logic        clk, rst,
  // the request in X: the operand registers of the adder (address = a + b), the full sum registered by the caller's adder is recomputed here for the study
  input  logic        x_ld, x_st,
  input  logic [31:0] x_a, x_b, x_wdata,
  input  logic [1:0]  x_size,
  // line fill (from the bus side, ideal here): data words, then the tag with the valid bit
  input  logic        f_dwe, input logic [11:0] f_dwa, input logic [31:0] f_dwd,
  input  logic        f_twe, input logic [8:0] f_twa, input logic [15:0] f_twd,
  // M2 -> M3: the aligned load data, the hit flag (registers); the store that hit and writes the array in M3
  output logic        ld_v, ld_hit,
  output logic [31:0] ld_data,
  output logic        st_v, st_hit,
  output logic [31:0] st_addr, st_data, output logic [1:0] st_size       // the store for the write path (write buffer): always, hit or not
);
  // ---- X: the RAM index from small adders next to the RAM blocks they drive (4 lanes + tags)
  (* dont_merge, preserve *) logic [4:0][13:0] sum_c;
  always_comb for (int k = 0; k < 5; k++) sum_c[k] = x_a[13:0] + x_b[13:0];
  wire [31:0] x_sum = x_a + x_b;
  logic m1_ld, m1_st, m2_ld, m2_st, m3_st; logic [31:0] m1_addr, m2_addr, m3_addr, m1_wd, m2_wd, m3_wd; logic [1:0] m1_sz, m2_sz, m3_sz;
  always_ff @(posedge clk) begin
    if (rst) begin m1_ld <= 1'b0; m1_st <= 1'b0; m2_ld <= 1'b0; m2_st <= 1'b0; m3_st <= 1'b0; end
    else begin m1_ld <= x_ld; m1_st <= x_st; m2_ld <= m1_ld; m2_st <= m1_st; m3_st <= m2_st & tag_hit; end
    m1_addr <= x_sum; m2_addr <= m1_addr; m3_addr <= m2_addr; m1_wd <= x_wdata; m2_wd <= m1_wd; m3_wd <= m2_wd; m1_sz <= x_size; m2_sz <= m1_sz; m3_sz <= m2_sz;
  end
  // ---- M1/M2: the arrays
  logic [31:0] dq; logic [15:0] tq;
  wire tag_hit = tq[15] & (tq[14:0] == m2_addr[28:14]);
  logic [3:0] wbe; logic wen; logic hit_q;
  always_comb begin
    case (m3_sz)
      2'd0:    wbe = 4'b0001 << m3_addr[1:0];
      2'd1:    wbe = m3_addr[1] ? 4'b1100 : 4'b0011;
      default: wbe = 4'b1111;
    endcase
  end
  logic [31:0] swd;
  always_comb begin
    case (m3_sz)
      2'd0:    swd = {4{m3_wd[7:0]}};
      2'd1:    swd = {2{m3_wd[15:0]}};
      default: swd = m3_wd;
    endcase
  end
  assign wen = m3_st | f_dwe;                                                 // (m3_st already includes the hit of M2)
  logic [31:0] arr_wd; logic [11:0] arr_wa; logic [3:0] arr_be;
  assign arr_wa = f_dwe ? f_dwa : m3_addr[13:2];
  assign arr_wd = f_dwe ? f_dwd : swd;
  assign arr_be = f_dwe ? 4'b1111 : wbe;
  genvar k;
  generate for (k = 0; k < 4; k++) begin : g_l
    bu2_dcbyte lane (.clk, .we(wen & arr_be[k]), .wa(arr_wa), .wd(arr_wd[8*k +: 8]), .ra(sum_c[k][13:2]), .q(dq[8*k +: 8]));
  end endgenerate
  bu2_dctag tgs (.clk, .we(f_twe), .wa(f_twa), .wd(f_twd), .ra(sum_c[4][13:5]), .q(tq));
  // ---- M2: compare, select and extend, registered at the end of M2
  logic [31:0] lv; logic [7:0] lb; logic [15:0] lh;
  always_comb begin
    lb = dq[8*m2_addr[1:0] +: 8]; lh = m2_addr[1] ? dq[31:16] : dq[15:0];
    case (m2_sz)
      2'd0:    lv = {{24{lb[7]}}, lb};
      2'd1:    lv = {{16{lh[15]}}, lh};
      default: lv = dq;
    endcase
  end
  always_ff @(posedge clk) begin
    ld_v <= m2_ld; ld_hit <= tag_hit; ld_data <= lv; hit_q <= tag_hit;
    st_v <= m2_st; st_hit <= m2_st & tag_hit; st_addr <= m2_addr; st_data <= m2_wd; st_size <= m2_sz;
  end
endmodule
