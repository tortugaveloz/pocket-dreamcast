// Step 1 of the bottom-up 200 MHz SH-4: the fetch stage alone. PC register, next-PC mux, direct-mapped I-cache (tag RAM + data RAM in M10K), output register.
//   F0: npc = redirect ? target : pc + 8 (64-bit windows); the RAMs' address registers load npc
//   F1: RAM arrays read (output registers of the M10K blocks)
//   F2: tag compare, window register
module bu_if #(
  parameter int ISETB = 8,           // line index bits: 2^ISETB lines of 32 bytes (8: 8 KiB, 10: 32 KiB)
  parameter int OREG  = 1
) (
  input  logic        clk,
  input  logic        rst,
  input  logic        redir_v,
  input  logic [31:0] redir_pc,
  // fill port (miss handler)
  input  logic        wd_v,  input logic [ISETB+1:0] wd_a, input logic [63:0] wd_d,
  input  logic        wt_v,  input logic [ISETB-1:0] wt_a, input logic [28-ISETB-5:0] wt_tag, input logic wt_val,
  // output: one 64-bit window per clock
  output logic        o_v,
  output logic        o_hit,
  output logic [31:0] o_pc,
  output logic [63:0] o_data
);
  localparam int TW = 28 - ISETB - 5 + 2;     // tag bits (physical 28 : 5+ISETB) + valid
  logic [28:0] pc_q;                          // window address (bits 31:3)
  logic [28:0] npc;
  wire  [28:0] inc = pc_q + 29'd1;
  always_comb npc = redir_v ? redir_pc[31:3] : inc;
  always_ff @(posedge clk) begin
    if (rst) pc_q <= 29'h14000000; else pc_q <= npc;
  end
  logic [63:0] dq; logic [TW-1:0] tq;
  bu_ram #(.AW(ISETB+2), .DW(64), .OREG(OREG)) u_d (.clk, .we(wd_v), .wa(wd_a), .wd(wd_d), .ra(npc[ISETB+1:0]), .q(dq));
  bu_ram #(.AW(ISETB),   .DW(TW), .OREG(OREG)) u_t (.clk, .we(wt_v), .wa(wt_a), .wd({wt_val, wt_tag}), .ra(npc[ISETB+1:2]), .q(tq));
  // pipeline of the window address next to the RAMs
  logic [28:0] pc1;
  logic        f0v, v1;
  always_ff @(posedge clk) begin
    pc1 <= pc_q;
    f0v <= ~rst; v1 <= f0v & ~redir_v;     // (a redirect kills the windows behind the one it replaces)
  end
  wire [28:0] pcx = OREG ? pc1 : pc_q;
  wire        hit = tq[TW-1] & (tq[TW-2:0] == pcx[25:ISETB+2]);
  always_ff @(posedge clk) begin
    o_hit  <= hit;
    o_v    <= (OREG ? v1 : f0v) & ~redir_v;
    o_pc   <= {pcx, 3'b000};
    o_data <= dq;
  end
endmodule
