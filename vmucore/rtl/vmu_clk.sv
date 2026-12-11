// vmu_clk : the machine-cycle strobe of the VMU's CPU and the 32.768 kHz quartz tick count, from the 74.25 MHz clock (two phase accumulators).
// The CPU's oscillator is chosen by OCR (docs/vmucore.md 3.1): bits 5:4 = 00 the RC oscillator (600 kHz in the data sheet, 879 kHz in libElysianVMU), 01 or 11 the
// 6 MHz ceramic one, 10 the quartz; bit 7 = 1 divides by 6, 0 by 12.  The base timer counts the quartz whatever the CPU runs on, so its ticks are
// counted between strobes (qn, up to 12 when the CPU runs on the quartz divided by 12).
module vmu_clk #(parameter SPEED = 1) (
    input  logic       clk,
    input  logic       rst_n,
    input  logic [7:0] ocr,
    input  logic       rc_alt,         // the RC oscillator: 0 = 600 kHz (data sheet), 1 = 879 kHz (the reference emulator libElysianVMU's figure)
    output logic       mc,
    output logic [3:0] qn
);
  // phase increments: rate * 2^32 / 74.25 MHz
  logic [31:0] inc0, inc;
  assign inc = inc0 * SPEED;                    // (SPEED > 1 only in simulation: every oscillator that much faster)
  always_comb begin
    case ({ocr[5:4], ocr[7]})
      3'b000: inc0 = rc_alt ? 32'd4238260 : 32'd2892234;     // RC / 12
      3'b001: inc0 = rc_alt ? 32'd8476520 : 32'd5784468;     // RC / 6
      3'b010, 3'b110: inc0 = 32'd28922339;    // 6 MHz / 12
      3'b011, 3'b111: inc0 = 32'd57844677;    // 6 MHz / 6
      3'b100: inc0 = 32'd157955;      // quartz / 12
      default: inc0 = 32'd315909;     // quartz / 6
    endcase
  end
  logic [31:0] ph, qph;
  logic [4:0]  qacc;
  wire [32:0] ph_n = {1'b0, ph} + {1'b0, inc};
  wire [32:0] qph_n = {1'b0, qph} + 33'd1895454 * SPEED;
  always_ff @(posedge clk) begin
    mc <= 1'b0;
    if (!rst_n) begin ph <= 32'd0; qph <= 32'd0; qacc <= 5'd0; qn <= 4'd0; end
    else begin
      ph <= ph_n[31:0]; qph <= qph_n[31:0];
      if (qph_n[32] && qacc != 5'd31) qacc <= qacc + 5'd1;
      if (ph_n[32]) begin
        mc <= 1'b1;
        qn <= (qacc + (qph_n[32] ? 5'd1 : 5'd0) > 5'd15) ? 4'd15 : qacc[3:0] + (qph_n[32] ? 4'd1 : 4'd0);
        qacc <= 5'd0;
      end
    end
  end
endmodule
