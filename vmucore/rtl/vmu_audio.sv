// vmu_audio : the piezo's square wave as 48 kHz samples.  The drive is averaged over each sample period (a box filter: the tone is a few hundred Hz to
// 3 kHz and the buzzer's pulse train is far finer, so this is the average level, not an aliased sample), centred and scaled.
module vmu_audio (
    input  logic        clk,           // 74.25 MHz
    input  logic        rst_n,
    input  logic        buz_en,
    input  logic        buz,
    output logic        valid,
    output logic signed [15:0] sample
);
  logic [31:0] ph; logic [11:0] tot, hi;
  wire [32:0] ph_n = {1'b0, ph} + 33'd2776545;
  always_ff @(posedge clk) begin
    valid <= 1'b0;
    if (!rst_n) begin ph <= 0; tot <= 0; hi <= 0; sample <= 0; end
    else begin
      ph <= ph_n[31:0];
      if (ph_n[32]) begin
        valid <= 1'b1;
        // the period is 1546 or 1547 clocks: (2 * hi - tot) in -1547..1547, times 8 = about +-12,400 (a third of the full scale)
        sample <= buz_en ? $signed({{3{1'b0}}, hi, 1'b0} - {{3{1'b0}}, tot}) * 16'sd8 : 16'sd0;
        tot <= 12'd1; hi <= {11'd0, buz_en & buz};
      end else begin
        tot <= tot + 12'd1; if (buz_en & buz) hi <= hi + 12'd1;
      end
    end
  end
endmodule
