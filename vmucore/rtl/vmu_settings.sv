// vmu_settings : the core's settings (interact.json), written by the Pocket through the bridge at 0x1000_0100 + 4 * n:
//   n = 0 "LCD colour" (0 Green, 1 Grey, 2 Amber)   n = 1 "RC clock" (0 = 600 kHz, 1 = 879 kHz)   n = 2 "Clock" (0 = the Pocket's date and time, 1 = ask at every start)
//   n = 3 "Startup beep" (0 = off, 1 = on: the firmware's beep after a reset; vmu_sys silences it when off)
// The framework swaps the bytes of every bridge word when the core sets bridge_endian_little (it does, for the files' sake), so a value 1 arrives as 0x01000000 (core_bridge_cmd.v
// swaps them back for its own registers): this block takes the value from either end of the word (the values are 0..2, so the two readings cannot be mistaken).
// The Dreamcast core's own settings (Stick, D-pad) read bits 1:0 of the raw word; see docs/vmucore.md 4.5.
module vmu_settings (
    input  logic        clk,
    input  logic        bridge_wr,
    input  logic [31:0] bridge_addr,
    input  logic [31:0] bridge_wr_data,
    output logic [1:0]  pal,
    output logic        rc_alt,
    output logic        clk_manual,
    output logic        beep_on
);
  wire [7:0] v = bridge_wr_data[7:0] | bridge_wr_data[31:24];
  initial begin pal = 2'd0; rc_alt = 1'b0; clk_manual = 1'b0; beep_on = 1'b0; end
  always_ff @(posedge clk) if (bridge_wr && bridge_addr[31:8] == 24'h100001) begin
    case (bridge_addr[7:2])
      6'd0: pal <= v[1:0];
      6'd1: rc_alt <= v[0];
      6'd2: clk_manual <= v[0];
      6'd3: beep_on <= v[0];
      default: ;
    endcase
  end
endmodule
