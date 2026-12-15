// gpu_spg: the sync pulse generator (docs/gpu.md 5g). One 100 MHz clock; the pixel clock is an enable.
//
//   Pixel enable    27 MHz = 27/100 of the clock: an accumulator adds 27 every clock and gives an enable when it
//                   passes 100 (exactly 27 enables every 100 clocks, 3 or 4 clocks apart); 13.5 MHz is every other
//                   one (FB_R_CTRL bit 23 = 1 selects 27 MHz).
//   Counters        hc 0 .. SPG_LOAD.hcount in pixels. vc 0 .. SPG_LOAD.vcount, stepped at the end of a line and,
//                   when interlaced (SPG_CONTROL bit 4), also in the middle of it (after pixel hcount >> 1): vc counts
//                   half lines, and with an odd number of them every other field starts in the middle of a line.
//                   lc counts whole lines since the field's start (for VO_STARTY); the field number toggles at vc's
//                   wrap when interlaced and is 0 otherwise.
//   Outputs         for the pixel at position (hc, vc), registered with the enable `ce`:
//                   H-blank set at hc == hbstart and cleared at hc == hbend (SPG_HBLANK), V-blank the same with vc
//                   (SPG_VBLANK); hsync while hc <= SPG_WIDTH.hswidth; vsync while vc < vswidth lines (twice as many
//                   half lines when interlaced).
//   Interrupts      one-clock pulses, in the clock after `ce`: V-blank in / out at the first pixel of the half line
//                   vc == SPG_VBLANK_INT's two values; H-blank at pixel hc == SPG_HBLANK_INT[25:16] of: mode 0 the
//                   line vc == [9:0]; mode 1 every [9:0] lines (a counter restarted at the field's start); mode 2
//                   every line.
//   SPG_STATUS      {vsync 15, hsync 14, vblank 13, hblank 12, blank 11, field 10, vc 9:0} of the last pixel given.
//
// Every compare of a counter with a register is registered a clock before the enable uses it (the enables are at
// least three clocks apart), so no path is longer than a 10-bit compare or increment.
module gpu_spg #(
    parameter bit POL = 1'b0,                   // 1: hs / vs take VO_CONTROL's polarity bits; 0: always active high
    parameter int XSH = 0                       // extra lines at the end of the frame, inside the vertical blanking: SPG_LOAD.vcount >> XSH (0: none). The console's CPU is slower than the
                                                // original's, and a game's per-frame routine that starts at V-blank-in must be over before the line a frame-sync loop waits for
                                                // (found with Sonic Adventure: its movie start waits for line 0 and never sees it; the reference emulator with a CPU twice as slow
                                                // stalls the same way, and passes with 1/16 extra lines).
                                                // Only the CPU sees them (status, interrupts: a second vertical count, on the same lines and pixel enable); the picture and its
                                                // syncs keep the standard frame (the Pocket's scaler wants a steady 525-line, 59.94 Hz signal).
) (
    input  logic        clk,
    input  logic        rst,
    input  logic        reg_we,                 // a write to 0x000-0x7FC
    input  logic [8:0]  reg_addr,
    input  logic [31:0] reg_wdata,
    input  logic        xs_on,                  // with XSH: this frame has the extra lines (taken at the frame's start; tie to 1 for always)
    // ---- to the read-out, with ce: the position being taken and what happens after it
    output logic        ce,
    output logic [9:0]  hc,
    output logic [9:0]  lc,
    output logic        field,
    output logic        field_nx,               // the field after ev_field
    output logic        ev_line,                // the position is the last of its line
    output logic        ev_field,               // the position is the last of its field
    output logic        blank_n,                // the position is blanked (what o_hbl | o_vbl will be: o_vbl is the picture's vertical blanking, a line at a time)
    // ---- registered outputs for the position taken (valid the clock after ce)
    output logic        o_hs,
    output logic        o_vs,
    output logic        o_hbl,
    output logic        o_vbl,                  // the vertical blanking of the picture: the same for the whole line (see vbl_o)
    output logic        o_vblp,                 // RGB480I: the vertical blanking ending one line (a field line) earlier: the black line before each picture (the Pocket drops an interlaced field's first line)
    output logic        o_field,
    output logic        o_il,
    output logic [31:0] status,
    output logic        irq_vin,
    output logic        irq_vout,
    output logic        irq_hbl
);
    // ---- registers (reset values: the console's, from memory of public descriptions; docs/gpu.md 5g)
    logic        r_vclk, r_il, r_hpol, r_vpol;
    logic [9:0]  r_hcount, r_vcount, r_hbs, r_hbe, r_vbs, r_vbe, r_vin, r_vout, r_lcv, r_hbi;
    logic [1:0]  r_hmode;
    logic [6:0]  r_hsw;
    logic [3:0]  r_vsw;
    always_ff @(posedge clk) begin
        if (rst) begin
            r_vclk <= 1'b0; r_il <= 1'b0; r_hpol <= 1'b0; r_vpol <= 1'b0;
            r_hcount <= 10'h359; r_vcount <= 10'h106; r_hbs <= 10'h345; r_hbe <= 10'h07E; r_vbs <= 10'h104; r_vbe <= 10'h015;
            r_vin <= 10'h104; r_vout <= 10'h015; r_lcv <= '0; r_hmode <= '0; r_hbi <= 10'h31D; r_hsw <= 7'h3F; r_vsw <= 4'h3;
        end else if (reg_we) case (reg_addr)
            9'h011: r_vclk <= reg_wdata[23];                                                // 0x044 FB_R_CTRL
            9'h032: begin r_lcv <= reg_wdata[9:0]; r_hmode <= reg_wdata[13:12]; r_hbi <= reg_wdata[25:16]; end  // 0x0C8 SPG_HBLANK_INT
            9'h033: begin r_vin <= reg_wdata[9:0]; r_vout <= reg_wdata[25:16]; end          // 0x0CC SPG_VBLANK_INT
            9'h034: r_il <= reg_wdata[4];                                                   // 0x0D0 SPG_CONTROL
            9'h035: begin r_hbs <= reg_wdata[9:0]; r_hbe <= reg_wdata[25:16]; end           // 0x0D4 SPG_HBLANK
            9'h036: begin r_hcount <= reg_wdata[9:0]; r_vcount <= reg_wdata[25:16]; end     // 0x0D8 SPG_LOAD
            9'h037: begin r_vbs <= reg_wdata[9:0]; r_vbe <= reg_wdata[25:16]; end           // 0x0DC SPG_VBLANK
            9'h038: begin r_hsw <= reg_wdata[6:0]; r_vsw <= reg_wdata[11:8]; end            // 0x0E0 SPG_WIDTH
            9'h03A: begin r_hpol <= reg_wdata[0]; r_vpol <= reg_wdata[1]; end               // 0x0E8 VO_CONTROL
            default: ;
        endcase
    end

    // ---- the pixel enable
    logic [6:0] acc;
    logic       ph;
    wire  [7:0] accs = {1'b0, acc} + 8'd27;
    wire        t27  = accs >= 8'd100;
    always_ff @(posedge clk) begin
        if (rst) begin acc <= '0; ph <= 1'b0; ce <= 1'b0; end
        else begin
            acc <= t27 ? 7'(accs - 8'd100) : accs[6:0];
            ce  <= t27 && (r_vclk || ph);
            if (t27) ph <= ~ph;
        end
    end

    // ---- counters and their compares
    logic [9:0] vc, cnt;
    logic       vnew, hbl, vbl;
    logic       f_hmax, f_half, f_vmax, f_hbs, f_hbe, f_vbs, f_vbe, f_hs, f_vs, f_vin, f_vout, f_hbi, f_lcv, f_c1;
    wire  [4:0] vsw = r_il ? {r_vsw, 1'b0} : {1'b0, r_vsw};
    always_ff @(posedge clk) begin
        f_hmax <= hc == r_hcount; f_half <= hc == {1'b0, r_hcount[9:1]}; f_vmax <= vc == vmax;
        f_hbs  <= hc == r_hbs;    f_hbe  <= hc == r_hbe;  f_vbs <= vc == r_vbs;  f_vbe <= vc == r_vbe;
        f_hs   <= hc <= {3'b0, r_hsw};
        f_vs   <= vc < {5'b0, vsw};
        f_vin  <= vc == vin_c;    f_vout <= vc == vout_c; f_hbi <= hc == r_hbi;  f_lcv <= vc == r_lcv;
        f_c1   <= cnt <= 10'd1;
    end
    wire [9:0]  vmax = r_vcount;
    // SPG_VBLANK_INT's lines are field lines (a line a step of the count), SPG_VBLANK's are the interlaced frame's (two steps a line): KallistiOS writes 0x104 / 0x15 for 480i
    // and for 240p (the V-blank-in interrupt just after the picture's last line, 258) and 0x204 / 0x24 to SPG_VBLANK. Taken as half lines, the V-blank-in interrupt came in the
    // middle of the picture (docs/sa2-tear.md).
    wire [9:0]  vin_c  = r_il ? {r_vin[8:0],  1'b0} : r_vin;
    wire [9:0]  vout_c = r_il ? {r_vout[8:0], 1'b0} : r_vout;
    wire vstep = f_hmax || (r_il && f_half);
    wire hbl_n = f_hbs ? 1'b1 : f_hbe ? 1'b0 : hbl;
    wire vbl_n = f_vbs ? 1'b1 : f_vbe ? 1'b0 : vbl;
    // The picture's vertical blanking changes only between lines (docs/top-line.md). The status register and the interrupts follow vbl_n, the half-line steps of an interlaced
    // frame, as the console's; but a field that starts in the middle of a line (an odd number of half lines a field) has its V-blank end and begin in the middle of a line, and
    // the data enable of that line was then 375 pixels of 640 on the first picture line and 265 on the line after the last: the Pocket's scaler (one frame for each field, 240p)
    // put the first line's pixels at its left (the right part of the picture's first row, cut) or, in the next field, started the line where the partial one ended (the first row
    // 132 pixels to the right with a black bar on the left). A line is blanked, from its first pixel, if the V-blank is on at the end of it: the state after the half-line step
    // (vc + 1), taken at the line's first pixel. Frames without interlace step only at the line's start: nothing changes there.
    logic f_vbs1, f_vbe1, ls_q, vbl_l;
    wire [9:0] vc_nx = f_vmax ? 10'd0 : vc + 10'd1;
    always_ff @(posedge clk) begin f_vbs1 <= vc_nx == r_vbs; f_vbe1 <= vc_nx == r_vbe; end
    wire vbl_m = r_il ? (f_vbs1 ? 1'b1 : f_vbe1 ? 1'b0 : vbl_n) : vbl_n;
    wire vbl_o = ls_q ? vbl_m : vbl_l;
    // the same blanking one line earlier (a line is two half-line steps of vc when interlaced): its end is the black line the Pocket's weave drops
    logic f_vbep, vblp;
    wire [9:0] vbep = r_vbe - (r_il ? 10'd2 : 10'd1);
    always_ff @(posedge clk) f_vbep <= vc == vbep;
    wire vblp_n = f_vbs ? 1'b1 : f_vbep ? 1'b0 : vblp;
    assign ev_line  = f_hmax;
    assign ev_field = vstep && f_vmax;
    assign field_nx = r_il && !field;
    assign blank_n  = hbl_n || vbl_o;
    wire hfire = f_hbi && (r_hmode == 2'd2 || (r_hmode == 2'd0 && f_lcv) || (r_hmode == 2'd1 && f_c1));
    logic        b_vin, b_vout, b_hbl;
    logic [31:0] b_status;
    always_ff @(posedge clk) begin
        b_vin <= 1'b0; b_vout <= 1'b0; b_hbl <= 1'b0;
        if (rst) begin
            hc <= '0; vc <= '0; lc <= '0; field <= 1'b0; vnew <= 1'b0; hbl <= 1'b0; vbl <= 1'b0; vblp <= 1'b0; o_vblp <= 1'b0; ls_q <= 1'b1; vbl_l <= 1'b0; cnt <= '0;
            o_hs <= 1'b0; o_vs <= 1'b0; o_hbl <= 1'b0; o_vbl <= 1'b0; o_field <= 1'b0; o_il <= 1'b0; b_status <= '0;
        end else if (ce) begin
            hc <= f_hmax ? 10'd0 : hc + 1'b1;
            if (vstep) vc <= f_vmax ? 10'd0 : vc + 1'b1;
            vnew <= vstep;
            if (ev_field) begin field <= field_nx; lc <= '0; end
            else if (f_hmax) lc <= lc + 1'b1;
            hbl <= hbl_n; vbl <= vbl_n; vblp <= vblp_n; o_vblp <= vblp_n; ls_q <= f_hmax; vbl_l <= vbl_o;
            if (ev_field || (f_hbi && f_c1)) cnt <= r_lcv;
            else if (f_hbi) cnt <= cnt - 1'b1;
            b_vin <= vnew && f_vin; b_vout <= vnew && f_vout; b_hbl <= hfire;
            o_hs <= POL ? ~(f_hs ^ r_hpol) : f_hs;
            o_vs <= POL ? ~(f_vs ^ r_vpol) : f_vs;
            o_hbl <= hbl_n; o_vbl <= vbl_o; o_field <= field; o_il <= r_il;
            b_status <= {16'd0, f_vs, f_hs, vbl_n, hbl_n, hbl_n || vbl_n, field, vc};
        end
    end
    assign irq_vin = XSH != 0 ? x_vin : b_vin; assign irq_vout = XSH != 0 ? x_vout : b_vout; assign irq_hbl = XSH != 0 ? x_hbl : b_hbl;
    assign status = XSH != 0 ? x_status : b_status;

    // ---- the CPU's frame with the extra lines (XSH != 0): its own vertical count, blanking, field and line interrupts on the
    // same pixel enable and horizontal count (the lines are the same; the frame has more of them)
    logic        x_vin, x_vout, x_hbl;
    logic [31:0] x_status;
    generate if (XSH != 0) begin : g_x
        logic [9:0] xvc, xcnt, xvmax;
        logic       xvnew, xvbl, xfield, xs_l, xvin_s;      // xvin_s: the V-blank-in interrupt has come in this frame
        logic       xf_vmax, xf_vbs, xf_vbe, xf_vs, xf_vin, xf_vout, xf_lcv, xf_c1;
        wire [10:0] xvmax_w = {1'b0, r_vcount} + (!xs_l ? 11'd0 : ({1'b0, r_vcount} >> XSH));     // (kept below 1024)
        always_ff @(posedge clk) begin
            xvmax <= xvmax_w[10] ? 10'h3FF : xvmax_w[9:0];
            xf_vmax <= xvc == xvmax; xf_vbs <= xvc == r_vbs; xf_vbe <= xvc == r_vbe; xf_vs <= xvc < {5'b0, vsw};
            xf_vin <= xvc == vin_c; xf_vout <= xvc == vout_c; xf_lcv <= xvc == r_lcv; xf_c1 <= xcnt <= 10'd1;
        end
        // A frame without the extra lines ends with the picture's field, wherever the CPU's count is: the frames before it were longer and left it behind by some half lines,
        // and the V-blank-in interrupt (and the game's swap of the frame buffers and the start of the next render, docs/sa2-tear.md) then came in the middle of the picture
        // that was still being shown. The frame that ends early is shorter by the lag; the next ones are in step with the picture again.
        wire xrelock   = !xs_l && f_vmax;
        wire xev_field = vstep && (xf_vmax || xrelock);
        wire xvbl_n = xf_vbs ? 1'b1 : xf_vbe ? 1'b0 : xvbl;
        wire xhfire = f_hbi && (r_hmode == 2'd2 || (r_hmode == 2'd0 && xf_lcv) || (r_hmode == 2'd1 && xf_c1));
        always_ff @(posedge clk) begin
            x_vin <= 1'b0; x_vout <= 1'b0; x_hbl <= 1'b0;
            if (rst) begin
                xvc <= '0; xfield <= 1'b0; xvnew <= 1'b0; xvbl <= 1'b0; xcnt <= '0; xs_l <= 1'b1; xvin_s <= 1'b0; x_status <= '0;
            end else if (ce) begin
                if (vstep) xvc <= (xf_vmax || xrelock) ? 10'd0 : xvc + 1'b1;
                xvnew <= vstep;
                if (xev_field) begin xfield <= xrelock ? field_nx : (r_il && !xfield); xs_l <= xs_on; end
                xvbl <= xvbl_n;
                if (xev_field || (f_hbi && xf_c1)) xcnt <= r_lcv;
                else if (f_hbi) xcnt <= xcnt - 1'b1;
                // (the frame cut short by the relock has not reached the V-blank-in line: the interrupt comes at its end, the picture's end, instead of being lost)
                x_vin <= (xvnew && xf_vin) || (xev_field && xrelock && !xf_vmax && !xvin_s); x_vout <= xvnew && xf_vout; x_hbl <= xhfire;
                if (xvnew && xf_vin) xvin_s <= 1'b1;
                if (xev_field) xvin_s <= 1'b0;
                x_status <= {16'd0, xf_vs, f_hs, xvbl_n, hbl_n, hbl_n || xvbl_n, xfield, xvc};
            end
        end
    end else begin : g_nx
        assign x_vin = 1'b0; assign x_vout = 1'b0; assign x_hbl = 1'b0; assign x_status = '0;
    end endgenerate
endmodule
