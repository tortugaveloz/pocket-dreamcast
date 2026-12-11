// vmu_video : the VMU's 48 x 32 LCD and its four icons on the Pocket's video output: 200 x 180 pixels (video.json), the LCD at 4 x (192 x 128), a row of
// four icons (file, game, clock, flash access: XRAM bank 2) under it, the body's colour around.  200 x 180 is the Pocket's 1600 x 1440 screen / 8.
// Pixel clock 6.1875 MHz (74.25 / 12), 330 x 312 total = 60.09 Hz.  The XRAM is read through its video port (1 clock of latency); the picture is delayed
// two clocks behind the counters.
module vmu_video (
    input  logic        clk_v,
    input  logic        lcd_on,        // VCCR bit 7 and MCR bit 3 (any clock domain: sampled here)
    input  logic [1:0]  pal,           // colour scheme: 0 green, 1 grey, 2 amber (any domain)
    output logic [8:0]  vx_a,
    input  logic [7:0]  vx_q,
    output logic [23:0] rgb,
    output logic        hs, vs, de
`ifdef VMU_DBG
    , input logic [511:0] dbg
`endif
);
  logic [8:0] hc; logic [8:0] vc;
  always_ff @(posedge clk_v) begin
    if (hc == 9'd329) begin hc <= 9'd0; vc <= (vc == 9'd311) ? 9'd0 : vc + 9'd1; end
    else hc <= hc + 9'd1;
  end
  // the control bits cross from the other clock domains
  logic on_a, on_b; logic [1:0] pal_a, pal_b;
  always_ff @(posedge clk_v) begin on_a <= lcd_on; on_b <= on_a; pal_a <= pal; pal_b <= pal_a; end
  logic [23:0] c_on, c_off, c_dark, c_ioff, c_body;
  always_comb begin
    c_body = 24'h2A2D31;
    case (pal_b)
      2'd1: begin c_on = 24'hC6C6C2; c_off = 24'hD2D2CE; c_dark = 24'h1E1E1E; c_ioff = 24'hA2A29E; end
      2'd2: begin c_on = 24'hD9A83C; c_off = 24'hE0B550; c_dark = 24'h2B1C05; c_ioff = 24'hB88A2C; end
      default: begin c_on = 24'hA6B895; c_off = 24'hB4BEA8; c_dark = 24'h1B2418; c_ioff = 24'h8C9A80; end
    endcase
  end

  // stage 0: where the pixel is
  wire in_lcd  = hc >= 9'd4 && hc < 9'd196 && vc >= 9'd14 && vc < 9'd142;
  wire [5:0] lx = (hc - 9'd4) >> 2;             // 0..47
  wire [4:0] ly = (vc - 9'd14) >> 2;            // 0..31
  wire in_icon_y = vc >= 9'd150 && vc < 9'd162;
  wire [1:0] ik = hc < 9'd54 ? 2'd0 : hc < 9'd100 ? 2'd1 : hc < 9'd146 ? 2'd2 : 2'd3;
  wire [8:0] ix0 = ik == 2'd0 ? 9'd8 : ik == 2'd1 ? 9'd54 : ik == 2'd2 ? 9'd100 : 9'd146;
  wire in_icon = in_icon_y && hc >= 9'd8 && hc < 9'd192 && (hc - ix0) < 9'd40;
  wire [3:0] boff = {3'd0, ly[0]} * 4'd6 + {1'b0, lx[5:3]};        // byte within the 16-address block of two lines
  wire [8:0] a_lcd = {1'b0, ly[4], ly[3:1], boff[3:0]};       // {bank (2 bits), block (3 bits), offset (4 bits)}
  logic [1:0] s1_kind, s2_kind; logic [2:0] s1_bit, s2_bit; logic [1:0] s1_ik, s2_ik; logic s1_hs, s1_vs, s1_de, s1_body_lcd, s2_hs, s2_vs, s2_de, s2_body_lcd;
  always_ff @(posedge clk_v) begin
    vx_a <= in_icon ? {2'd2, 7'd1 + {5'd0, ik}} : a_lcd;
    s1_kind <= in_lcd ? 2'd1 : in_icon ? 2'd2 : 2'd0;
    s1_bit <= ~lx[2:0];
    s1_ik <= ik;
    s1_body_lcd <= (hc >= 9'd2 && hc < 9'd198 && vc >= 9'd12 && vc < 9'd144) || (hc >= 9'd2 && hc < 9'd198 && vc >= 9'd146 && vc < 9'd166);
    s1_hs <= hc >= 9'd240 && hc < 9'd244;
    s1_vs <= vc >= 9'd200 && vc < 9'd203;
    s1_de <= hc < 9'd200 && vc < 9'd180;
  end
  // stage 2: the XRAM's output register takes the byte (the video port is registered itself); stage 3: the colour
  always_ff @(posedge clk_v) begin
    s2_kind <= s1_kind; s2_bit <= s1_bit; s2_ik <= s1_ik; s2_hs <= s1_hs; s2_vs <= s1_vs; s2_de <= s1_de; s2_body_lcd <= s1_body_lcd;
  end
  logic [23:0] c1;
  logic px_on;
  always_comb begin
    px_on = 1'b0;
    if (s2_kind == 2'd1) px_on = vx_q[s2_bit];
    else if (s2_kind == 2'd2) px_on = vx_q[s2_ik == 2'd0 ? 6 : s2_ik == 2'd1 ? 4 : s2_ik == 2'd2 ? 2 : 0];
  end
  always_ff @(posedge clk_v) begin
    if (s2_kind == 2'd1) c1 <= (on_b && px_on) ? c_dark : on_b ? c_on : c_off;
    else if (s2_kind == 2'd2) c1 <= (on_b && px_on) ? c_dark : c_ioff;
    else if (s2_body_lcd) c1 <= on_b ? c_on : c_off;
    else c1 <= c_body;
    hs <= s2_hs; vs <= s2_vs; de <= s2_de;
  end
`ifdef VMU_DBG
  // 16 rows of 32 squares (5 x 5 pixels, pitch 6) at the top of the picture: white = 1; the first square is the most significant bit
  logic [8:0] d_hc, d_vc, d_hc2, d_vc2; logic [8:0] d_hc3, d_vc3;
  always_ff @(posedge clk_v) begin d_hc <= hc; d_vc <= vc; d_hc2 <= d_hc; d_vc2 <= d_vc; d_hc3 <= d_hc2; d_vc3 <= d_vc2; end
  wire [8:0] ox = d_hc3 - 9'd4, oy = d_vc3 - 9'd1;
  wire ov_in = d_hc3 >= 9'd4 && d_hc3 < 9'd196 && d_vc3 >= 9'd1 && d_vc3 < 9'd97;
  wire [3:0] orow = oy / 9'd6; wire [4:0] ocol = ox / 9'd6;
  wire [2:0] ofx = ox % 9'd6, ofy = oy % 9'd6;
  wire ov_cell = ov_in && ofx < 3'd5 && ofy < 3'd5;
  wire ov_bit = dbg[{orow, 5'd0} + (5'd31 - ocol)];
  assign rgb = ov_cell ? (ov_bit ? 24'hFFFFFF : 24'h400000) : de ? c1 : 24'h000000;
`else
  assign rgb = de ? c1 : 24'h000000;
`endif
endmodule
