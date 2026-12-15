// gpu_fbread (gpu-new, slice V1): the frame-buffer read-out (docs/gpu.md 5g), cycle for cycle the v0.2 module's outputs (sim/gpun: tb_vcmp) with less state:
//   - the FIFO's RAM is written in the clock of the push (no 68-bit staging register), `avail` is cnt less the two pushes still on their way (no counter of its own),
//   - the line's last beat is found by a count of the beats left (no 21-bit end address, no 20-bit equality / subtraction), the line step is computed where it is used (no register),
//   - the observation snapshot (`dbg_uf`, 48 flip-flops and compares; dc_top uses it only with OBS) is gone: the port reads 0.
// (original header:) It follows gpu_spg's position and gives the colour of every
// pixel: black while blanked, the frame buffer's pixel inside the display window, VO_BORDER_COL elsewhere.
//
//   Window      a field's picture starts on the line lc == VO_STARTY (the field's half of the register; lc counts whole
//               lines since the field's start, so VO_STARTY >= 1) and on each line at pixel hc == VO_STARTX. It is
//               FB_R_SIZE.y + 1 lines (each shown twice with line double) of FB_R_SIZE.x + 1 32-bit words: two pixels a
//               word (0555, 565), one (0888) or four in three words (888 packed, bytes B G R upwards). A line ends
//               with its last pixel or at the end of the scan line, a picture with its last line or with the field.
//               Pixel double (VO_CONTROL bit 8) shows every pixel for two pixel enables.
//   Fetch       one line before the picture's first (the line event after which lc + 1 == VO_STARTY) the fetcher starts
//               at FB_R_SOF1 or 2 (VO_CONTROL's field mode: 0 the SPG's field, 1 the other one, 2 SOF1, 3 SOF2) and
//               reads the whole picture, line after line, through the read channel in bursts of four 64-bit beats into a
//               FIFO of 256 beats, as long as a burst fits. A line's beats are those that hold its words (the first and
//               the last may be half used; beats of a burst beyond the line are dropped); the next line starts
//               FB_R_SIZE.x + modulus words after this one's start (modulus 1: the lines touch).
//               Addresses are linear in the 64-bit view, like the write-back's.
//   Unpack      FIFO head -> 32-bit word -> pixel, each stage filled when it is empty: a pixel every three clocks at
//               most, which is the shortest distance of two pixel enables.
//   Underflow   a pixel of the window that is not there in time is shown in the border colour and `underflow` is set
//               (until reset); the rest of a line that the scan line cut is dropped from the FIFO before the next
//               line's window opens (two clocks a word), and `underflow` is also set when that is not done in time.
module gpu_fbread #(
    parameter int FD  = 256,                    // the FIFO's depth in beats (a power of two)
    parameter int URG = 64,                     // the channel is asked with priority below this many beats in the FIFO
    parameter bit LONG = 1'b0                   // ask for 32-beat reads (vm_long) where a line allows: the Pocket's memory is slow per request (dc_vmem)
) (
    input  logic        clk,
    input  logic        rst,
    input  logic        reg_we,
    input  logic [8:0]  reg_addr,
    input  logic [31:0] reg_wdata,
    input  logic        rs_x,                   // (the 240p build, gpu_top): the picture was drawn at half its width: half of each line's words are
    input  logic        rs_y,                   // read, each pixel shown twice; at half its height: the lines follow each other at half the step, both fields from FB_R_SOF1
    // ---- from gpu_spg
    input  logic        ce,
    input  logic [9:0]  hc,
    input  logic [9:0]  lc,
    input  logic        field,
    input  logic        field_nx,
    input  logic        ev_line,
    input  logic        ev_field,
    input  logic        blank_n,
    // ---- read channel (one request at a time; vm_valid only for this block's beats)
    output logic        vm_req,
    output logic [22:3] vm_addr,
    output logic        vm_urgent,
    output logic        vm_long,            // the request is 32 beats, 256-byte aligned (only with LONG)
    input  logic        vm_ready,
    input  logic        vm_valid,
    input  logic [63:0] vm_data,
    input  logic        vm_last,
    // ---- the pixel, valid the clock after ce
    output logic [23:0] rgb,
    output logic        underflow,
    output logic        uf_pulse,           // a pixel of the window is not there in time (a clock of the pixel enable): observation
    output logic        pic_de,                 // the picture's columns: from VO_STARTX for 640 pixels (registered like rgb), whatever SPG_HBLANK says
    output logic [31:0] dbg_uf              // observation: the state at the first late pixel of the last run: {line, pixel clock count, fetcher state, vact lact drain wv pv hv, FIFO fill / 256}
);
    // ---- registers
    logic        r_en, r_ld, r_blankv, r_pd;
    logic [1:0]  r_depth;
    logic [2:0]  r_concat;
    logic [20:0] r_sof1, r_sof2;
    logic [9:0]  r_xs, r_ys, r_mod, r_startx, r_sy1, r_sy2;
    logic [9:0]  pde_n;                         // pixels of pic_de left
    logic [3:0]  r_fmode;
    logic [23:0] r_border;
    always_ff @(posedge clk) begin
        if (rst) begin
            r_en <= 1'b0; r_ld <= 1'b0; r_blankv <= 1'b1; r_pd <= 1'b1; r_depth <= '0; r_concat <= '0; r_sof1 <= '0;
            r_sof2 <= '0; r_xs <= '0; r_ys <= '0; r_mod <= '0; r_startx <= 10'h09D; r_sy1 <= 10'h015; r_sy2 <= 10'h015;
            r_fmode <= '0; r_border <= '0;
        end else if (reg_we) case (reg_addr)
            9'h010: r_border <= reg_wdata[23:0];                                            // 0x040 VO_BORDER_COL
            9'h011: begin r_en <= reg_wdata[0]; r_ld <= reg_wdata[1]; r_depth <= reg_wdata[3:2]; r_concat <= reg_wdata[6:4]; end
            9'h014: r_sof1 <= reg_wdata[22:2];                                              // 0x050 FB_R_SOF1
            9'h015: r_sof2 <= reg_wdata[22:2];                                              // 0x054 FB_R_SOF2
            9'h017: begin r_xs <= reg_wdata[9:0]; r_ys <= reg_wdata[19:10]; r_mod <= reg_wdata[29:20]; end  // 0x05C FB_R_SIZE
            9'h03A: begin r_blankv <= reg_wdata[3]; r_fmode <= reg_wdata[7:4]; r_pd <= reg_wdata[8]; end    // 0x0E8 VO_CONTROL
            9'h03B: r_startx <= reg_wdata[9:0];                                             // 0x0EC VO_STARTX
            9'h03C: begin r_sy1 <= reg_wdata[9:0]; r_sy2 <= reg_wdata[25:16]; end           // 0x0F0 VO_STARTY
            default: ;
        endcase
    end

    // ---- compares, a clock ahead of the enable that uses them
    logic f_sx, m_cur, m_f0;
    always_ff @(posedge clk) begin
        f_sx  <= hc == r_startx;
        m_cur <= lc + 10'd2 == (field ? r_sy2 : r_sy1);
        m_f0  <= (field_nx ? r_sy2 : r_sy1) == 10'd1;
    end
    wire lev   = ce && (ev_line || ev_field);
    wire match = r_en && (ev_field ? m_f0 : m_cur);
    wire f_new = ev_field ? field_nx : field;
    logic flush, fsel;
    always_ff @(posedge clk) begin
        flush <= !rst && lev && match;
        if (lev && match) fsel <= r_fmode == 4'd1 ? !f_new : r_fmode == 4'd2 ? 1'b0 : r_fmode == 4'd3 ? 1'b1 : f_new;
    end

    // ---- the FIFO: {eof, last, hi valid, lo valid, beat}
    localparam int AW = $clog2(FD);
    logic [AW-1:0] wp, rp;
    logic [AW:0]   cnt;
    logic        fw_we, fw_we1, fw_lst, room;       // fw_we / fw_we1: a push one / two clocks ago; fw_lst: it was a line's last beat
    logic [67:0] fw_d, fq;
    logic        pop;
    wire         push;
    gpu_sdpram #(.W(68), .D(FD)) u_fifo (.clk, .we(push), .wa(wp), .wd(fw_d), .ra(pop ? rp + 1'b1 : rp), .q(fq));
    wire         hv = cnt != (AW+1)'({1'b0, fw_we} + {1'b0, fw_we1});       // beats readable: those pushed more than two clocks ago

    // ---- the fetcher
    typedef enum logic [2:0] {F_IDLE, F_LINE, F_REQ, F_DATA, F_NEXT, F_PRE} fst_t;
    fst_t        st;
    localparam fst_t F_ASK = LONG ? F_PRE : F_REQ;      // (with LONG a clock to decide the request's size)
    logic        lg, room_l;
    logic        f_start, first, ldone_f, rep;
    logic [20:0] la;
    logic [19:0] ba;
    logic [10:0] rb;                            // beats left in the line: the line's last beat (le >> 1) less ba; below zero (wrapped) beyond the line
    logic        le0;                           // the line's last word is odd
    logic [9:0]  lines;
    wire         b_last = rb == 11'd0;
    logic [10:0] xsm;                           // one line to the next: FB_R_SIZE.x + modulus words, halved at half height (both registered, as the v0.2 module's step was)
    logic        rsy_q;
    wire  [20:0] l_step = rsy_q ? 21'({1'b0, xsm} >> 1) : 21'(xsm);
    always_ff @(posedge clk) begin xsm <= 11'(r_xs) + 11'(r_mod); rsy_q <= rs_y; end
    wire  [10:0] xsw    = rs_x ? 11'({1'b0, r_xs[9:1]}) : 11'(r_xs);      // the line's words less one
    wire  [10:0] xsl    = xsw + 11'(la[0]);
    assign fw_d = {b_last && lines == 0 && (rep || !r_ld), b_last, !(b_last && !le0), !(first && la[0]), vm_data};
    assign push = st == F_DATA && vm_valid && !ldone_f && !f_start && !flush;
    // beats in the FIFO, counted when they are taken from the channel (a clock before they are written), so that `room`
    // is right in the clock after a burst's last beat
    wire [AW:0] cnt_n = cnt + (push ? (AW+1)'(1) : (AW+1)'(0)) - (pop ? (AW+1)'(1) : (AW+1)'(0));
    wire [AW:0] cnt_q = cnt - (pop ? (AW+1)'(1) : (AW+1)'(0));          // = cnt_n without the push (never below 0: pop only with a beat in)
    assign vm_req  = st == F_REQ && (lg ? room_l : room) && !f_start;
    assign vm_long = lg;
    assign vm_addr = ba;
    always_ff @(posedge clk) begin
        fw_we <= push; fw_lst <= push && b_last;
        // (the compares for both values of push, push picks last: the channel's owner -> push -> the count -> the compares was a path)
        room  <= push ? (cnt_q <= (AW+1)'(FD - 5))  : (cnt_q <= (AW+1)'(FD - 4));
        room_l <= push ? (cnt_q <= (AW+1)'(FD - 37)) : (cnt_q <= (AW+1)'(FD - 36));
        vm_urgent <= st != F_IDLE && (push ? (cnt_q < (AW+1)'(URG - 1)) : (cnt_q < (AW+1)'(URG)));
        if (flush) f_start <= 1'b1;
        case (st)
            F_LINE: begin rb <= xsl >> 1; le0 <= la[0] ^ xsw[0]; ba <= la[20:1]; first <= 1'b1; ldone_f <= 1'b0; st <= F_ASK; end
            F_PRE:  begin lg <= LONG && ba[4:0] == 5'd0 && rb >= 11'd31; st <= F_REQ; end
            F_REQ:  if (vm_req && vm_ready) st <= F_DATA;
            F_DATA: if (vm_valid) begin
                ba <= ba + 1'b1; rb <= rb - 1'b1;
                if (push) begin first <= 1'b0; if (b_last) ldone_f <= 1'b1; end
                if (vm_last) begin st <= f_start ? F_IDLE : (ldone_f || (push && b_last)) ? F_NEXT : F_ASK; lg <= 1'b0; end
            end
            F_NEXT: begin
                if (r_ld && !rep) begin rep <= 1'b1; st <= F_LINE; end
                else if (lines == 0) st <= F_IDLE;
                else begin lines <= lines - 1'b1; rep <= 1'b0; la <= la + l_step; st <= F_LINE; end
            end
            default: ;
        endcase
        if (f_start && st != F_DATA && !(st == F_REQ && vm_req)) begin
            f_start <= flush; la <= (fsel && !rs_y) ? r_sof2 : r_sof1; lines <= r_ys; rep <= 1'b0; st <= F_LINE;
        end
        if (rst) begin st <= F_IDLE; f_start <= 1'b0; fw_we <= 1'b0; lg <= 1'b0; end
    end

    // ---- display state and the unpack stages
    logic        armed, vact, lact, ldone, drain, pdp;
    logic        wv, w_last, w_eof, hsel;       // the 32-bit word
    logic [31:0] wd;
    logic        pv, p_last, p_eof, sub;        // the pixel
    logic [1:0]  ph;
    logic [15:0] keep;
    logic [23:0] px;
    // the word's pixel
    wire [15:0] p16 = sub ? wd[31:16] : wd[15:0];
    wire [23:0] c16 = r_depth[0] ? {p16[15:11], r_concat, p16[10:5], r_concat[1:0], p16[4:0], r_concat}
                                 : {p16[14:10], r_concat, p16[9:5], r_concat, p16[4:0], r_concat};
`ifndef NO_CUTS
    // (docs/audio-cuts.md: no 888 packed mode, four pixels in three words: a frame buffer set to it is shown as 0888)
    wire [23:0] c24 = wd[23:0];
    wire        wtake = !r_depth[1] ? sub : 1'b1;                                // the pixel is the word's last
`else
    wire [23:0] c24 = ph == 2'd0 ? wd[23:0] : ph == 2'd1 ? {wd[15:0], keep[7:0]} : ph == 2'd2 ? {wd[7:0], keep} : wd[31:8];
    wire        wtake = !r_depth[1] ? sub : r_depth[0] ? 1'b1 : ph != 2'd2;     // the pixel is the word's last
`endif
    wire        use_hi = hsel || !fq[64];
    wire        popb   = use_hi || !fq[65];
    wire        wfill  = !wv && hv && !flush;
    assign pop = wfill && popb;
    wire        win  = lact || (vact && f_sx);
    wire        show = win && pv && !drain;
    // ---- concealment: a line is shown only when its last beat is already in the FIFO (the whole line is there: nothing can run dry in it);
    // otherwise the last line shown is repeated for the whole line and this line's beats are dropped as they come (`drain`). The screen then
    // shows a doubled line where it would have shown a black or a shifted one.
    logic [AW:0] nlast;                         // lines in the FIFO whose last beat has been pushed and not yet taken
    logic        cl, pdx, nl0;                  // the line in the window is the repeated one; the pixel-double phase of its window; no line shown yet in this picture
    logic [9:0]  xi, lw;                        // the pixel index in the line; the width in pixels of the last whole line shown
    logic [23:0] lb_q;
    wire         ls     = ce && win && !lact;   // the first pixel enable of a line's window
    wire         fits   = {1'b0, r_xs[9:1]} + 11'd10 <= 11'(FD - 40);      // a line (in beats, with the half beats at its ends) fits the FIFO with room to spare
    wire         worth  = r_xs[9:5] != 5'd0;                                  // (a line of 32 words or more: a shorter one is over before a repeat could matter)
    wire         clx    = ls ? (fits && worth && !nl0 && (nlast == '0 || drain)) : cl;
    wire         pdx_c  = ls ? 1'b0 : pdx;
    wire         pd_e   = r_pd || rs_x;
    wire         xi_step = ce && win && (!pd_e || pdx_c);
    wire         cl_end = clx && (lw == 10'd0 || (xi_step && xi + 10'd1 >= lw));
    wire         lb_we  = ce && win && !clx && show;
    gpu_sdpram #(.W(24), .D(1024)) u_lb (.clk, .we(lb_we), .wa(xi), .wd(px), .ra(xi), .q(lb_q));
    wire         show_e = clx ? win : show;
    wire [23:0]  px_e   = clx ? lb_q : px;
    assign uf_pulse = ce && win && (clx || !show);
    assign dbg_uf = 32'd0;                      // (observation, not built)
    wire        take = ce && show && !clx && (!pd_e || pdp);
    always_ff @(posedge clk) begin
        // FIFO pointers
        fw_we1 <= fw_we;
        if (push) wp <= wp + 1'b1;
        if (pop) rp <= rp + 1'b1;
        cnt   <= cnt_n;
        nlast <= nlast + (fw_lst ? (AW+1)'(1) : (AW+1)'(0)) - ((pop && fq[66]) ? (AW+1)'(1) : (AW+1)'(0));
        // word stage
        if (wfill) begin
            wv <= 1'b1; wd <= use_hi ? fq[63:32] : fq[31:0];
            w_last <= fq[66] && popb; w_eof <= fq[67] && popb; hsel <= !popb;
        end
        // pixel stage
        if (!pv && wv && !drain && !lev) begin
            pv <= 1'b1; px <= r_depth[1] ? c24 : c16; p_last <= wtake && w_last; p_eof <= wtake && w_eof;
            if (wtake) wv <= 1'b0;
            sub  <= !sub && !(wtake && w_last);
`ifndef NO_CUTS
            ph   <= 2'd0;
`else
            ph   <= (wtake && w_last) || r_depth != 2'd2 ? 2'd0 : ph + 1'b1;
`endif
            keep <= ph == 2'd0 ? {8'd0, wd[31:24]} : wd[31:16];
            if (r_depth[1]) sub <= 1'b0;
        end
        // dropping the rest of a line
        if (drain) begin
            pv <= 1'b0; sub <= 1'b0; ph <= '0;
            if (wv) begin
                wv <= 1'b0;
                if (w_last) begin drain <= 1'b0; if (w_eof) vact <= 1'b0; end
            end
        end
        // the pixel
        if (ce) begin
            if (f_sx) begin pic_de <= 1'b1; pde_n <= 10'd639; end else if (pde_n != 10'd0) pde_n <= pde_n - 10'd1; else pic_de <= 1'b0;
            rgb <= (blank_n || r_blankv) ? 24'd0 : show_e ? px_e : r_border;
            if (win) begin
                lact <= 1'b1;
                pdx  <= !pdx_c;
                if (ls) nl0 <= 1'b0;
                if (ls) cl <= clx;
                if (clx) begin
                    underflow <= 1'b1;
                    if (ls && !drain) begin drain <= 1'b1; pv <= 1'b0; sub <= 1'b0; ph <= '0; end     // (this line's own beats are dropped as they come)
                    if (cl_end) begin lact <= 1'b0; ldone <= 1'b1; end
                end
                else if (!show) underflow <= 1'b1;
                else if (!take) pdp <= 1'b1;
                else begin
                    pv <= 1'b0; pdp <= 1'b0;
                    if (p_last) begin lact <= 1'b0; ldone <= 1'b1; lw <= xi + 10'd1; if (p_eof) vact <= 1'b0; end
                end
            end
            if (xi_step) xi <= xi + 10'd1;
            if (lev) begin
                xi <= '0;
                lact <= 1'b0; ldone <= 1'b0; pdp <= 1'b0;
                if (vact && !ldone && !(take && p_last)) begin
                    if (drain) underflow <= 1'b1;
                    if (pv && p_last && !drain) begin pv <= 1'b0; if (p_eof) vact <= 1'b0; end
                    else begin drain <= 1'b1; pv <= 1'b0; sub <= 1'b0; ph <= '0; end
                end
                if (ev_field) begin vact <= 1'b0; armed <= 1'b0; end
                else if (armed) begin vact <= 1'b1; armed <= 1'b0; end
                if (match) begin armed <= 1'b1; vact <= 1'b0; end
            end
        end
        if (flush || rst) begin
            wp <= '0; rp <= '0; cnt <= '0; fw_we1 <= 1'b0; wv <= 1'b0; pv <= 1'b0; hsel <= 1'b0; sub <= 1'b0;
            ph <= '0; drain <= 1'b0; lact <= 1'b0; ldone <= 1'b0; pdp <= 1'b0; nlast <= '0; cl <= 1'b0; xi <= '0; pdx <= 1'b0; nl0 <= 1'b1;
        end
        if (rst) begin armed <= 1'b0; vact <= 1'b0; underflow <= 1'b0; rgb <= '0; lw <= '0; end
    end
endmodule
