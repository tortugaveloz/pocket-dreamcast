// dc_vmem.sv : the video memory (8 MiB) in the Pocket's two PSRAMs. The two chips side by side are one memory of 32-bit
// words (psram.sv, from MIRLO64: calibrated synchronous bursts at the chips' clock `clkp`, 50 MHz, half of the system's
// clk with their rising edges together, a word a clkp). In front of it, the video-memory port of dc_top / dc_vram_arb
// (sh4_top's channel protocol, a request's address and its view v32; docs/soc.md 2.2).
//
// The 32-bit view of the console is the memory's own order: the view's byte A is word A[22:2]. (It was the 64-bit view's:
// the read-out of the picture and the write-back of the render are in the 32-bit view and read a span of 16 words for 8 useful; now
// they are runs of contiguous words, and the long read is 64 words, not 128.) The 64-bit view's byte offset B is the 32-bit view's
// {B[2], B[22:3], B[1:0]}: its word j (B[22:2]) is the memory's word {j[0], j[20:1]}, so the two words of a beat are 2^20 words apart (the
// two banks) and a line of eight words is two runs of four, 2^20 apart. A job is one burst of the chips: 8 words (a line of the 32-bit
// view), 2 (a beat of it), 4 (half a line of the 64-bit view: two jobs) or 1 (half a beat of it: two jobs).
//
// The jobs cross from clk to clkp as a level held until its answer (the clocks are one PLL's, edges together: the
// paths are of 10 ns); the words wait in two small RAMs, 16 words each: wram (the sys side writes the words of a write
// job, clkp reads them as psram pulls them) and rram (clkp writes the words a read job brings, the sys side builds
// the beats from them).
//
//   Writes  a beat is accepted into wram (two clocks), a burst's beats are collected and the job goes at its last beat;
//           the request is acknowledged when it is accepted (posted), the next access waits for the job to end.
//   Reads   one job (two for a single beat of the 32-bit view), then the beats out, one in 3 clocks.
//           A long read (vram_rd_long, with burst and the 32-bit view: the picture's read-out, 256-byte aligned) is 32 beats in one job of
//           128 words (the span of 64 words: the other bank's are dropped): the beats go out as their words arrive (the count of words
//           brought crosses to clk), so that the job's start-up and the hand-out are paid once and overlapped: about 8.5 clocks a
//           beat against 18 for bursts of four (the read-out needs one beat in 18.5 at VGA, and the bursts of four left nothing for
//           the render).
//           A long read whose address has bit 3 set (a long read is otherwise 256-byte aligned) is 12 beats from the start of that
//           address's line in one job of 24 words: the TSP's parameter record (tsp_front), which was three
//           bursts of four, each paying the job's start-up. The 24 words never cross a 128-byte block (the record is in the TA's).
//   A long write (vram_wr_long, with burst and the 32-bit view: the TA's triangle record) is 16 beats from the start of a 128-byte block
//           in one job of 32 words, asked for at its first beat: the beats are collected while the chips take the words (two clocks a beat
//           in, four clocks a beat out after the job's start-up), so the writer must present them back to back (the TA starts the burst
//           with the whole record in its queue). Four jobs of 8 words took about 184 clocks, the one job about 90.
// Assumptions: a write burst is the four beats of one 32-byte line (or a long write's 16 of a 128-byte block) (the beat's place in the line is its address's bits
// 4:3), a burst read starts at the line's beginning (as sh4_top's line fills and gpu_top's requests do).
`default_nettype none

module dc_vmem (
    input  wire         clk,
    input  wire         clkp,                   // clk / 2, rising edges together
    input  wire         rst,
    input  wire         wake,                   // the chips' power-up time (150 us) is over
    output logic        ready,
    output logic [15:0] dbg,                    // observation: {front end state, job requested, done, back end state, ps state, ready}
    // ---- the port
    input  wire         vram_rd_req,
    input  wire  [22:3] vram_rd_addr,
    input  wire         vram_rd_burst,
    input  wire         vram_rd_v32,
    input  wire         vram_rd_long,
    output logic        vram_rd_ready,
    output logic        vram_rd_valid,
    output logic [63:0] vram_rd_data,
    output logic        vram_rd_last,
    input  wire         vram_wr_req,
    input  wire  [22:3] vram_wr_addr,
    input  wire  [63:0] vram_wr_data,
    input  wire  [7:0]  vram_wr_be,
    input  wire         vram_wr_burst,
    input  wire         vram_wr_last,
    input  wire         vram_wr_v32,
    input  wire         vram_wr_long,
    output logic        vram_wr_ready,
    // ---- the chips' pins
    output wire  [21:16] cram0_a, cram1_a,
    inout  wire  [15:0] cram0_dq, cram1_dq,
    output wire         cram0_clk, cram1_clk,
    output wire         cram0_adv_n, cram1_adv_n,
    output wire         cram0_cre, cram1_cre,
    output wire         cram0_ce0_n, cram0_ce1_n, cram1_ce0_n, cram1_ce1_n,
    output wire         cram0_oe_n, cram1_oe_n,
    output wire         cram0_we_n, cram1_we_n,
    output wire         cram0_ub_n, cram0_lb_n, cram1_ub_n, cram1_lb_n
);
    localparam logic [1:0] T_64B = 2'd0, T_64S = 2'd1, T_32B = 2'd2, T_32S = 2'd3;

    // ---------------------------------------------------------------------------------------- the job (sys side)
    logic        j_req;                         // held until j_done (dropped as soon as j_done is seen: the chips' side finishes its handshake while the beats go out)
    logic        j_fin;                         // the job's j_done has been seen (kept until the next job is requested)
    logic        j_done;                        // (clkp) held until j_req falls
    logic        j_we;
    logic [1:0]  j_typ;
    logic [20:0] j_idx;
    logic [7:0]  j_len;
    logic [4:0]  j_dst;                         // a read job's first place in rram (1 for the second job of a single 32-bit beat; 16 for a 64-bit long read's)
    logic [3:0]  j_sv;                          // the slots of wram written (a slot is a beat of the line)

    // places of a beat's two words in the jobs' words (the same for wram and rram): a 32-bit line's beat s is words 2s, 2s+1 of its one job; a
    // 64-bit line's beat s is word s of the first job (its low word) and word s of the second (its high word), the second job's at 4
    function automatic logic [3:0] pos(input logic [1:0] typ, input logic [1:0] s, input logic hi);
        case (typ)
            T_32B:   return {1'b0, s, hi};
            T_64B:   return {1'b0, hi, s};
            default: return {3'b000, hi};
        endcase
    endfunction

    logic [35:0] wram [32];                     // {byte enables, word}
    logic [31:0] rram [128];
    logic        w_we;
    logic [4:0]  w_wa;
    logic [35:0] w_wd;
    logic [6:0]  r_ra;
    logic [31:0] r_q;
    always_ff @(posedge clk) begin
        if (w_we) wram[w_wa] <= w_wd;
        r_q <= rram[r_ra];
    end

    // ---------------------------------------------------------------------------------------- the front end
    typedef enum logic [3:0] { V_IDLE, V_W2, V_COL, V_RUN, V_NEXT, V_RB0, V_RB1, V_RB2, V_LW, V_LX } vst_t;
    vst_t        vst;
    logic        c_we;                          // the request in hand: a write, a burst, the view
    logic        c_burst, c_v32, c_long;
    logic        c_lx, lx_arm;
    logic [4:0]  ib;                            // the 64-bit long read's hand-out: the beat whose words are read next, which of them, the reads in flight
    logic        iph, x1v, x1h, x2v, x2h;                          // a long read of the 64-bit view (TC_BLK: a texture block of 16 beats, 128-byte aligned): the low words' job,
                                                // then the high words' (rram 0..15, 16..31); a beat goes out once its high word is in
    logic [22:3] c_addr;
    logic [1:0]  c_s;                           // a write beat's slot
    logic [35:0] c_hi;                          // the second word of the beat being written
    logic [4:0]  c_hia;
    logic        c_lw;                          // the write in hand is a long one (its job already asked for)
    logic        jobs2;                         // a second job follows
    logic [4:0]  bi;                            // beat out
    logic [4:0]  nb;                            // beats still to come after it
    logic [31:0] lo_q;
    logic        wr_launch;

    wire         idle   = vst == V_IDLE || vst == V_COL;
    assign vram_wr_ready = idle && ready;
    assign vram_rd_ready = vst == V_IDLE && ready && !vram_wr_req;
    wire         wr_in  = vram_wr_req && vram_wr_ready;
    wire         rd_in  = vram_rd_req && vram_rd_ready;

    logic [7:0]  kq;                            // the words brought so far (clkp's count), and whether it is of this job
    logic        kvq;
    wire  [7:0]  need = {2'b00, bi, 1'b0} + 8'd2;                   // the long read's beat bi is in the words up to 2 bi + 1
    function automatic logic [6:0] posl(input logic [4:0] b, input logic hi);
        return {1'b0, b, hi};
    endfunction

    // the first job of the request in hand (a read taken now, or the burst's first beat)
    task automatic set_job(input logic we, input logic burst, input logic v32, input logic [22:3] a);
        j_we <= we;
        j_dst <= 5'd0;
        if (v32) begin                                                   // the memory's own order: one job
            j_typ <= burst ? T_32B : T_32S;
            j_idx <= burst ? {a[22:5], 3'b000} : {a[22:3], 1'b0};
            j_len <= burst ? 8'd8 : 8'd2;
        end else begin                                                   // two jobs, the low words of the beats and then the high words (2^20 on)
            j_typ <= burst ? T_64B : T_64S;
            j_idx <= burst ? {1'b0, a[22:5], 2'b00} : {1'b0, a[22:3]};
            j_len <= burst ? 8'd4 : 8'd1;
        end
    endtask

    always_ff @(posedge clk) begin
        w_we <= 1'b0;
        vram_rd_valid <= 1'b0; vram_rd_last <= 1'b0;
        if (j_done) begin j_req <= 1'b0; j_fin <= 1'b1; end
        case (vst)
        V_IDLE, V_COL: begin
            if (wr_in) begin
                // the beat's two words go to wram in two clocks
                c_we <= 1'b1; c_burst <= vram_wr_burst; c_v32 <= vram_wr_v32; c_addr <= vram_wr_addr;
                c_lx <= 1'b0;                                                       // (a write after a texture block is not one: its high words' job from wram 4 / 1, not 16)
                begin
                    logic [1:0] s;
                    logic [3:0] plo, phi;
                    logic lw;
                    s = vram_wr_burst ? vram_wr_addr[4:3] : 2'd0;
                    lw = vst == V_IDLE ? vram_wr_long : c_lw;
                    plo = pos(vram_wr_burst ? (vram_wr_v32 ? T_32B : T_64B) : (vram_wr_v32 ? T_32S : T_64S), s, 1'b0);
                    phi = pos(vram_wr_burst ? (vram_wr_v32 ? T_32B : T_64B) : (vram_wr_v32 ? T_32S : T_64S), s, 1'b1);
                    w_we <= 1'b1; w_wa <= lw ? {vram_wr_addr[6:3], 1'b0} : {1'b0, plo}; w_wd <= {vram_wr_be[3:0], vram_wr_data[31:0]};
                    c_hi <= {vram_wr_be[7:4], vram_wr_data[63:32]}; c_hia <= lw ? {vram_wr_addr[6:3], 1'b1} : {1'b0, phi}; c_s <= s;
                end
                if (vst == V_IDLE) begin
                    set_job(1'b1, vram_wr_burst, vram_wr_v32, vram_wr_addr);
                    j_sv <= 4'd0;
`ifndef VMEM_OLD
                    if (!vram_wr_burst && vram_wr_v32) begin j_req <= 1'b1; j_fin <= 1'b0; jobs2 <= 1'b0; end        // (a single beat of the 32-bit view is one job, asked for now: the chips' side takes two clocks to see it and the second word is in wram long before it is pulled)
`endif
                    c_lw <= vram_wr_long;
                    if (vram_wr_long) begin                                     // the long write's one job goes now (see the header)
                        j_idx <= {vram_wr_addr[22:7], 5'b00000}; j_len <= 8'd32; j_sv <= 4'hF;
                        j_req <= 1'b1; j_fin <= 1'b0; jobs2 <= 1'b0;
                    end
                end
                j_sv[vram_wr_burst ? vram_wr_addr[4:3] : 2'd0] <= 1'b1;
                wr_launch <= !vram_wr_burst || vram_wr_last;
                vst <= V_W2;
            end else if (rd_in) begin
                c_we <= 1'b0; c_burst <= vram_rd_burst; c_v32 <= vram_rd_v32; c_addr <= vram_rd_addr;
                c_long <= vram_rd_burst && vram_rd_v32;                           // (every burst of the 32-bit view: its beats go out as their words arrive, the long read is one of them)
                c_lx <= 1'b0;
                set_job(1'b0, vram_rd_burst, vram_rd_v32, vram_rd_addr);
                j_req <= 1'b1; j_fin <= 1'b0;
                jobs2 <= !vram_rd_v32;
                bi <= 5'd0; nb <= vram_rd_burst ? (vram_rd_long && vram_rd_v32 ? (vram_rd_addr[3] ? 5'd11 : 5'd31) : 5'd3) : 5'd0;
`ifdef TC_BLK
                if (vram_rd_long && vram_rd_burst && !vram_rd_v32) begin                     // a texture block: 16 beats from its 128-byte block's start
                    j_idx <= {1'b0, vram_rd_addr[22:7], 4'b0000}; j_len <= 8'd16; nb <= 5'd15; c_lx <= 1'b1;
                end
`endif
                if (vram_rd_long && vram_rd_burst && vram_rd_v32 && !vram_rd_addr[3]) begin
                    j_idx <= {vram_rd_addr[22:8], 6'b000000}; j_len <= 8'd64;                // 32 beats: 64 words in a row
                    vst <= V_LW;
                end else begin
                    if (vram_rd_long && vram_rd_burst && vram_rd_v32) j_len <= 8'd24;      // 12 beats from the line's start (long with bit 3 set: see the header)
                    vst <= (vram_rd_burst && vram_rd_v32) ? V_LW : V_RUN;
                end
            end
        end
        V_W2: begin
            w_we <= 1'b1; w_wa <= c_hia; w_wd <= c_hi;
            if (wr_launch) begin
`ifdef VMEM_OLD
                if (!c_lw) begin j_req <= 1'b1; j_fin <= 1'b0; jobs2 <= !c_v32; end
`else
                if (!c_lw && !(!c_burst && c_v32)) begin j_req <= 1'b1; j_fin <= 1'b0; jobs2 <= !c_v32; end
`endif
                vst <= V_RUN;
            end else vst <= V_COL;
        end
        // a job is under way
        V_RUN: if (j_done || j_fin) begin
            j_req <= 1'b0;
            vst <= V_NEXT;
        end
        V_NEXT: if (!j_done) begin
            if (jobs2) begin
                // the 64-bit view's second job: the high words, 2^20 words on, their places after the low words'
                j_idx <= j_idx | 21'h100000; j_dst <= c_lx ? 5'd16 : c_burst ? 5'd4 : 5'd1; jobs2 <= 1'b0; j_req <= 1'b1; j_fin <= 1'b0;
                vst <= c_lx ? V_LX : V_RUN; lx_arm <= 1'b0; ib <= '0; iph <= 1'b0; x1v <= 1'b0; x2v <= 1'b0;
            end else if (c_we || c_long || c_lx) vst <= V_IDLE;
            else begin vst <= V_RB0; r_ra <= {3'b000, pos(c_burst ? (c_v32 ? T_32B : T_64B) : (c_v32 ? T_32S : T_64S), 2'd0, 1'b0)}; end
        end
        // a long read: beat bi goes out when its words are in
        V_LW: if (kvq && kq >= need) begin r_ra <= posl(bi, 1'b0); vst <= V_RB0; end
        // a 64-bit long read: beat bi once the high words' job has brought word bi (or is over: j_fin)
        //   (lx_arm: the count has been seen at 0 since the second job was asked for, so it is that job's and not the first's)
        //   The hand-out is pipelined: the low word and the high word of beat ib are read in two clocks in a row (the RAM answers two clocks after
        //   the read address is chosen: x1, x2 follow the reads), a beat goes out as its high word comes: a beat every two clocks, as fast as
        //   the high words arrive (a beat in four with V_RB0-2: the hand-out was 32 clocks behind the job at a block's end).
        V_LX: begin
            logic av;
            av = j_fin || (lx_arm && kvq && kq > {3'b000, ib});
            x1v <= 1'b0;
            if (!ib[4] && (iph || av)) begin
                r_ra <= iph ? {3'b001, ib[3:0]} : {3'b000, ib[3:0]};
                x1v <= 1'b1; x1h <= iph;
                if (iph) ib <= ib + 5'd1;
                iph <= !iph;
            end
            x2v <= x1v; x2h <= x1h;
            if (x2v && !x2h) lo_q <= r_q;
            if (x2v && x2h) begin
                vram_rd_valid <= 1'b1; vram_rd_data <= {r_q, lo_q}; vram_rd_last <= nb == 5'd0;
                if (nb == 5'd0) vst <= V_RUN; else nb <= nb - 5'd1;
            end
        end
        // a beat out: the two words of rram, one a clock, then the beat
        V_RB0: begin r_ra <= c_lx ? {3'b001, bi[3:0]} : c_long ? posl(bi, 1'b1) : {3'b000, pos(c_burst ? (c_v32 ? T_32B : T_64B) : (c_v32 ? T_32S : T_64S), bi[1:0], 1'b1)}; vst <= V_RB1; end
        V_RB1: begin lo_q <= r_q; vst <= V_RB2; end
        V_RB2: begin
            vram_rd_valid <= 1'b1; vram_rd_data <= {r_q, lo_q}; vram_rd_last <= nb == 5'd0;
            if (nb == 5'd0) vst <= (c_long || c_lx) ? V_RUN : V_IDLE;           // (a long read waits for the end of its job)
            else begin
                nb <= nb - 5'd1; bi <= bi + 5'd1;
                if (c_long) vst <= V_LW;
                else if (c_lx) vst <= V_LX;
                else begin r_ra <= {3'b000, pos(c_v32 ? T_32B : T_64B, bi[1:0] + 2'd1, 1'b0)}; vst <= V_RB0; end
            end
        end
        default: vst <= V_IDLE;
        endcase
        if (!kvq) lx_arm <= 1'b1;
        if (rst) begin vst <= V_IDLE; j_req <= 1'b0; j_fin <= 1'b0; vram_rd_valid <= 1'b0; end
    end

    // ---------------------------------------------------------------------------------------- the chips' side (clkp)
    logic        rstp;
    logic        wakep;
    always_ff @(posedge clkp) begin rstp <= rst; wakep <= wake; end
    logic        p_ready, p_cal;
    logic        b_valid, b_ready, b_wnext, b_rvalid;
    logic [31:0] b_wdata, b_rdata;
    logic [3:0]  b_wbe;
    logic [5:0]  o_a;
    logic [31:0] o_dq, i_dq;
    logic        o_dq_oe, o_adv_n, o_oe_n, o_we_n, o_cre, o_clk_en;
    logic [1:0]  o_ce_n;
    logic [3:0]  o_bm_n, p_cfg;
    psram #(.SYNC(1)) u_ps (.clk(clkp), .rst(rstp), .wake(wakep),
        .x_valid(1'b0), .x_we(1'b0), .x_addr(23'd0), .x_wdata(32'd0), .x_be(4'hF), .x_ack(), .x_rdata(),
        .b_valid, .b_we(p_we), .b_addr({2'b00, p_idx}), .b_len(p_len), .b_ready, .b_wnext, .b_wdata, .b_wbe, .b_rvalid, .b_rdata,
        .ready(p_ready), .cal_ok(p_cal), .cfg(p_cfg), .o_a, .o_dq, .o_dq_oe, .o_adv_n, .o_oe_n, .o_we_n, .o_cre,
        .o_ce_n, .o_bm_n, .o_clk_en, .i_dq);
    psram_phy u_phy (.clk(clkp), .clk2x(clk), .o_a, .o_dq, .o_dq_oe, .o_adv_n, .o_oe_n, .o_we_n, .o_cre, .o_ce_n, .o_bm_n,
        .clk_en(o_clk_en), .i_dq,
        .cram0_a, .cram1_a, .cram0_dq, .cram1_dq, .cram0_clk, .cram1_clk, .cram0_adv_n, .cram1_adv_n, .cram0_cre, .cram1_cre,
        .cram0_ce0_n, .cram0_ce1_n, .cram1_ce0_n, .cram1_ce1_n, .cram0_oe_n, .cram1_oe_n, .cram0_we_n, .cram1_we_n,
        .cram0_ub_n, .cram0_lb_n, .cram1_ub_n, .cram1_lb_n);

    // the job's fields as clkp sees them: copied when it starts (they are held while the job runs), so that the chips' side has no
    // path from the system side's registers into its logic (a hold check of a few ps, in a clock the placement was not kind to)
    logic        p_we;
    logic [20:0] p_idx;
    logic [7:0]  p_len;
`ifdef VMEM_OLD
    typedef enum logic [2:0] { C_IDLE, C_PRE, C_CMD, C_RUN, C_FIN } cst_t;      // (bisect switch: the clkp state and the late job request of before docs/prof-area.md)
`else
    typedef enum logic [2:0] { C_IDLE, C_CMD, C_RUN, C_FIN } cst_t;
`endif
    cst_t        cst;
    assign dbg = {vst, j_req, j_done, cst, vram_wr_req, vram_rd_req, ready, 4'd0};
    logic [7:0]  k;                             // words pulled / brought
    logic        kv;                            // k counts this job's words
    always_ff @(posedge clk) begin kq <= k; kvq <= kv; end
    wire         wlast = b_wnext && k == p_len - 8'd1;
    // the word the next pull needs: its place in wram (the RAM answers a clock later)
    wire  [7:0]  kn = k + {7'd0, b_wnext};
    wire  [4:0]  w_ra = kn[4:0] + j_dst;                                // (the second job of the 64-bit view starts at its places 4 or 1)
    logic [35:0] w_q;
    always_ff @(posedge clkp) w_q <= wram[w_ra];
    // is the word one that is to be written? (a slot of the line that was not written is not)
    wire  [1:0]  slot = j_typ == T_64B ? k[1:0] : k[2:1];
    wire         want = (j_typ == T_64B || j_typ == T_32B) ? j_sv[slot] : 1'b1;
    assign b_wdata = w_q[31:0];
    assign b_wbe   = want ? w_q[35:32] : 4'd0;
    wire  [6:0]  rwa = {2'b00, j_dst} + k[6:0];
    always_ff @(posedge clkp) begin
        if (b_rvalid) rram[rwa] <= b_rdata;
        case (cst)
`ifdef VMEM_OLD
        C_IDLE: if (j_req && !j_done) begin p_we <= j_we; p_idx <= j_idx; p_len <= j_len; cst <= C_PRE; end
        C_PRE: begin k <= 8'd0; kv <= 1'b1; b_valid <= 1'b1; cst <= C_CMD; end
`else
        C_IDLE: if (j_req && !j_done) begin p_we <= j_we; p_idx <= j_idx; p_len <= j_len; k <= 8'd0; kv <= 1'b1; b_valid <= 1'b1; cst <= C_CMD; end
`endif
        C_CMD: if (b_ready) begin b_valid <= 1'b0; cst <= C_RUN; end
        C_RUN: begin
            if (b_wnext) k <= k + 8'd1;
            if (b_rvalid) k <= k + 8'd1;
            if (p_we ? wlast : (b_rvalid && k == p_len - 8'd1)) begin j_done <= 1'b1; cst <= C_FIN; end
        end
        C_FIN: if (!j_req) begin j_done <= 1'b0; kv <= 1'b0; cst <= C_IDLE; end
        endcase
        if (rstp) begin cst <= C_IDLE; j_done <= 1'b0; b_valid <= 1'b0; kv <= 1'b0; end
    end
    always_ff @(posedge clk) ready <= p_ready;
endmodule
`default_nettype wire
