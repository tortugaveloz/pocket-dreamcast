// Step 3 (memory): operand cache read path of the bottom-up 200 MHz SH-4, direct mapped, 32-byte lines, ISETB line index bits (9: 16 KiB).
//   X : ea = a + b (full adder -> ea_q); the RAM index (low sum, 2^(ISETB+3) words) goes straight into the M10K address registers
//   M1: the arrays read (tag RAM, data RAM), M10K output registers
//   M2: tag compare, byte / half select and extension -> m2_data; hit / miss registered at the end of M2
//   M3: (registered hit) the register file write enable; stores update the array from the M3 stage (write port, per byte lane RAMs: no M10K byte-enable mode)
module bu_dc #(parameter int ISETB = 9) (
  input  logic        clk,
  input  logic        x_v, input logic [31:0] x_a, x_b, input logic [1:0] x_sz, input logic x_sx,
  // array update (store hit at M3) and fill
  input  logic        wr_v, input logic [ISETB+2:0] wr_ix, input logic [31:0] wr_d, input logic [3:0] wr_be,
  input  logic        tf_v, input logic [ISETB-1:0] tf_ix, input logic [28-ISETB-5+1:0] tf_tag,       // tag + valid
  output logic        m2_v, output logic m2_hit, output logic [31:0] m2_data, output logic [31:0] ea_o
);
  localparam int IW = ISETB + 3;                    // word index bits
  localparam int TW = 28 - ISETB - 5 + 2;           // tag + valid
  // ---- X
  wire [31:0] ea  = x_a + x_b;
  wire [IW:0] lo  = {1'b0, x_a[IW+1:2]} + {1'b0, x_b[IW+1:2]} + {{IW{1'b0}}, ({1'b0, x_a[1:0]} + {1'b0, x_b[1:0]} > 3'd3)};   // word index of ea (the carry of the byte part)
  logic [31:0] ea_q1, ea_q2; logic [1:0] sz1, sz2; logic sx1, sx2; logic v1, v2;
  always_ff @(posedge clk) begin ea_q1 <= ea; ea_q2 <= ea_q1; sz1 <= x_sz; sz2 <= sz1; sx1 <= x_sx; sx2 <= sx1; v1 <= x_v; v2 <= v1; end
  // ---- arrays
  logic [31:0] dq; logic [TW-1:0] tq;
  logic [3:0]  wb;
  genvar g;
  generate for (g = 0; g < 4; g++) begin : g_b
    logic [7:0] qb;
    bu_ram #(.AW(IW), .DW(8), .OREG(1)) u (.clk, .we(wr_v & wr_be[g]), .wa(wr_ix), .wd(wr_d[8*g +: 8]), .ra(lo[IW-1:0]), .q(qb));
    assign dq[8*g +: 8] = qb;
  end endgenerate
  bu_ram #(.AW(ISETB), .DW(TW), .OREG(1)) u_t (.clk, .we(tf_v), .wa(tf_ix), .wd(tf_tag), .ra(lo[IW-1:3]), .q(tq));
  // ---- M2
  wire hit = tq[TW-1] & (tq[TW-2:0] == ea_q2[28:ISETB+5]) & ~(ea_q2[31:29] == 3'b101);
  logic [31:0] sel; logic [7:0] bsel; logic [15:0] hsel;
  always_comb begin
    bsel = dq[8*ea_q2[1:0] +: 8]; hsel = ea_q2[1] ? dq[31:16] : dq[15:0];
    case (sz2)
      2'd0: sel = {{24{sx2 & bsel[7]}}, bsel};
      2'd1: sel = {{16{sx2 & hsel[15]}}, hsel};
      default: sel = dq;
    endcase
  end
  always_ff @(posedge clk) begin m2_data <= sel; m2_hit <= hit; m2_v <= v2; ea_o <= ea_q2; end
endmodule
