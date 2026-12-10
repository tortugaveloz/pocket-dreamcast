// dc_sdram.sv : the Pocket's SDR SDRAM (AS4C32M16: 64 MiB, 4 banks x 8192 rows x 1024 columns x 16 bits) at the
// system's 100 MHz, CL 3, burst length 1: one command and one 16-bit word a clock. Docs: docs/mem.md.
//
// Two lanes share the command bus, each with its own banks so that neither closes the other's rows:
//   S  the sound RAM (aica_top's port: 16-bit words, req held until ack; taken into registers in a clock), bank 3, 2 MiB. It
//      goes first at every choice (the effects DSP needs an answer in 12 clocks);
//   M  everything else, in 64-bit beats with `sh4_top`'s channel protocol, from two clients: A the CPU's main RAM and
//      B the others (the boot ROM and flash image, the DMA engines, the loader). B names the space with b_*_main: 1 the
//      main RAM (as A), 0 the "aux" space (bank 2: the images and the disc buffer).
//   main RAM, 16 MiB: byte A -> bank {0, A[11]}, row A[23:12], column A[10:1]; aux, 16 MiB: bank 2, row A[23:11].
// A beat is four words; a burst is four beats (a line, 32 bytes, in one row). Rows stay open until another row of the
// bank is wanted or a refresh needs them closed. The order of the commands is the order of the requests of a lane;
// the order between the lanes is not (they never touch the same bank).
//
// Timing, in clocks of 10 ns (AS4C32M16SB-7): tRCD 2, tRP 2, tRAS 5, tRRD 2, tRFC 7, tWR 3 (from the WRITE), a WRITE 4
// clocks after a READ (the data bus), a refresh every 700 clocks, 200 us of wait, the mode register 0x030 (CL 3, BL 1).
// The pads are registered here: a command decided in cycle d is on the pads in d+1, a read's word is back on pad_dq_i
// in d+4 and registered in d+5 (RL). Where the SDRAM's clock sits, and the capture, are the pads' business (docs/mem.md).
`default_nettype none

module dc_sdram #(
    parameter int T_INIT = 20000,
    parameter int T_REFI = 700,
    parameter int RL     = 6
) (
    input  wire         clk,
    input  wire         rst,
    output logic        ready,
    output logic [15:0] dbg,                    // {state, ready, refresh due, open banks, a sound request held, issued, the M lane's operation}
    // ---- S: the sound RAM
    input  wire         snd_req,
    input  wire         snd_we,
    input  wire  [1:0]  snd_be,
    input  wire  [19:0] snd_addr,
    input  wire  [15:0] snd_wdata,
    output logic        snd_ack,
    output logic [15:0] snd_rdata,
    // ---- M, client A: main RAM, the CPU's
    input  wire         a_rd_req,
    input  wire  [23:3] a_rd_addr,
    input  wire         a_rd_burst,
    input  wire         a_rd_kind,                  // SDR_SB: the read is the data cache's (1) or the instruction cache's (0)
    output logic        a_rd_ready,
    output logic        a_rd_valid,
    output logic [63:0] a_rd_data,
    output logic        a_rd_last,
    input  wire         a_wr_req,
    input  wire  [23:3] a_wr_addr,
    input  wire  [63:0] a_wr_data,
    input  wire  [7:0]  a_wr_be,
    output logic        a_wr_ready,
    // ---- M, client B: the others
    input  wire         b_rd_req,
    input  wire         b_rd_main,
    input  wire  [23:3] b_rd_addr,
    input  wire         b_rd_burst,
    output logic        b_rd_ready,
    output logic        b_rd_valid,
    output logic [63:0] b_rd_data,
    output logic        b_rd_last,
    input  wire         b_wr_req,
    input  wire         b_wr_main,
    input  wire  [23:3] b_wr_addr,
    input  wire  [63:0] b_wr_data,
    input  wire  [7:0]  b_wr_be,
    output logic        b_wr_ready,
    // ---- the pads (registered)
    output logic [12:0] pad_a,
    output logic [1:0]  pad_ba,
    output logic        pad_ras_n, pad_cas_n, pad_we_n, pad_cke,
    output logic [1:0]  pad_dqm,
    output logic [15:0] pad_dq_o,
    output logic        pad_dq_oe,
    input  wire  [15:0] pad_dq_i
);
    localparam logic [2:0] C_NOP = 3'b111, C_ACT = 3'b011, C_RD = 3'b101, C_WR = 3'b100, C_PRE = 3'b010,
                           C_REF = 3'b001, C_MRS = 3'b000;
    localparam logic [3:0] T_RCD = 4'd2, T_RP = 4'd2, T_RAS = 4'd5, T_RRD = 4'd2, T_WRP = 4'd3, T_R2W = 4'd4;
    localparam int         T_RFC = 7;

    // ---------------------------------------------------------------------------------------- state of the banks
    logic [3:0]  open;
    logic [12:0] row [4];
    logic [3:0]  ca [4];                        // clocks since the ACTIVATE, the PRECHARGE, the last WRITE of the bank
    logic [3:0]  cp [4];
    logic [3:0]  cw [4];
    logic [3:0]  cr, cact;                      // since a READ (any bank), since an ACTIVATE (any bank)
    function automatic logic [3:0] sat(input logic [3:0] v); return v == 4'hF ? v : v + 4'd1; endfunction
    // the timers' compares, registered: every decision below starts from these (the timers' next values are known a clock ahead)
    logic [3:0]  f_ras, f_rcd, f_rp, f_wrp;     // ca >= T_RAS, ca >= T_RCD, cp >= T_RP, cw >= T_WRP of each bank
    logic        f_r2w, f_rrd;                  // cr >= T_R2W, cact >= T_RRD
    // The timers do not see a command until the clock after it (they load from these registers, not from the decision: the
    // decision is the deepest path of the module and the timers and their compares were its longest tail). So in the clock
    // after a command the registered compares of the timer it restarts are stale: the commands' registers below mask them
    // (the masked flags, e_*, are the compares the decisions use, and are the compares of a timer that had loaded at once).
    logic [3:0]  act_q, pre_q, wr_q;            // the command of the last clock: an ACTIVATE, a PRECHARGE (or all), a WRITE, of the bank
    logic        rd_q, acta_q;                  // a READ, an ACTIVATE (any bank)
    wire  [3:0]  e_ras = f_ras & ~act_q, e_rcd = f_rcd & ~act_q, e_rp = f_rp & ~pre_q, e_wrp = f_wrp & ~wr_q;
    wire         e_r2w = f_r2w & ~rd_q, e_rrd = f_rrd & ~acta_q;

    // ---------------------------------------------------------------------------------------- the lanes' operations
    logic        s_v, m_v;
    logic        s_we, m_we;
    logic [12:0] s_row, m_row;
    logic [1:0]  m_bank;
    logic [9:0]  s_col, m_col;
    logic [15:0] s_wd, m_wd;
    logic [1:0]  s_dqm, m_dqm;
    logic        taken_s, taken_m;              // the operation goes out in this cycle (set below)

    // ---------------------------------------------------------------------------------------- init, refresh
    typedef enum logic [2:0] { S_POWER, S_REF1, S_REF2, S_MRS, S_RUN } st_t;
    st_t         st;
    logic [14:0] wait_c;                        // clocks left before the next command of the sequence
    logic [9:0]  refi_c;
    logic        ref_due;
    logic        wait_z;                        // wait_c == 0, a register (every command decision starts from it)
    wire         idle_ok = wait_z;
    logic        pwr_z;                         // the power-up wait is over (wait_c == 0), registered: wait_c only counts down in S_POWER
    wire         run_ok  = st == S_RUN && idle_ok;
    wire [3:0]   closable = {!open[3] || (e_ras[3] && e_wrp[3]), !open[2] || (e_ras[2] && e_wrp[2]),
                             !open[1] || (e_ras[1] && e_wrp[1]), !open[0] || (e_ras[0] && e_wrp[0])};
    wire         none_open = open == 4'd0;
    wire         all_pre   = &e_rp;

    // ---------------------------------------------------------------------------------------- command choice
    logic        s_rm_q;                                // row[3] == s_row, a register (below, next to the sound lane's request registers)
    wire         s_hit = open[3] && s_rm_q;
    wire         s_cas = run_ok && !ref_due && s_v && s_hit && e_rcd[3] && (!s_we || e_r2w);
    wire         s_pre = run_ok && !ref_due && s_v && open[3] && !s_hit && e_ras[3] && e_wrp[3];
    wire         s_act = run_ok && !ref_due && s_v && !open[3] && e_rp[3] && e_rrd;
    // (the open row of the bank asked, by a case: indexed by a variable Quartus made a RAM of the four registers, and its read
    //  was a path of the pads)
    // (the compare against each bank's row in parallel, the bank's pick after it: the row mux was in front of the 13-bit compare in the chain m_hit -> m_cas -> taken_m -> the beat's registers)
    wire  [3:0]  m_roweq = {row[3] == m_row, row[2] == m_row, row[1] == m_row, row[0] == m_row};
    wire         m_hit = open[m_bank] && m_roweq[m_bank];
    wire         m_cas = run_ok && !ref_due && m_v && m_hit && e_rcd[m_bank] && (!m_we || e_r2w);
    wire         m_pre = run_ok && !ref_due && m_v && open[m_bank] && !m_hit && e_ras[m_bank] && e_wrp[m_bank];
    wire         m_act = run_ok && !ref_due && m_v && !open[m_bank] && e_rp[m_bank] && e_rrd;
    wire         g_scas = s_cas;
    wire         g_sprep = !s_cas && (s_pre || s_act);
    wire         g_mcas = !s_cas && !g_sprep && m_cas;
    wire         g_mprep = !s_cas && !g_sprep && !m_cas && (m_pre || m_act);
    wire         g_rpre = run_ok && ref_due && !none_open && &closable;
    wire         g_rref = run_ok && ref_due && none_open && all_pre;
    assign taken_s = g_scas;
    assign taken_m = g_mcas;

    // the command of this cycle
    logic [2:0]  cmd;
    logic [12:0] cmd_a;
    logic [1:0]  cmd_ba;
    logic [15:0] cmd_wd;
    logic [1:0]  cmd_dqm;
    logic        cmd_wr, cmd_rd, cmd_act, cmd_pre1, cmd_preall, cmd_ref;
    logic [1:0]  cmd_bank;
    always_comb begin
        cmd = C_NOP; cmd_a = '0; cmd_ba = '0; cmd_wd = '0; cmd_dqm = '0;
        cmd_wr = 1'b0; cmd_rd = 1'b0; cmd_act = 1'b0; cmd_pre1 = 1'b0; cmd_preall = 1'b0; cmd_ref = 1'b0; cmd_bank = '0;
        if (idle_ok) case (st)
            S_REF1, S_REF2: begin cmd = C_REF; cmd_ref = 1'b1; end
            S_MRS:  begin cmd = C_MRS; cmd_a = 13'h030; end
            default: ;
        endcase
        if (st == S_POWER && pwr_z) begin cmd = C_PRE; cmd_a = 13'h400; cmd_preall = 1'b1; end
        if (g_scas) begin
            cmd = s_we ? C_WR : C_RD; cmd_ba = 2'd3; cmd_a = {3'b0, s_col}; cmd_wd = s_wd; cmd_dqm = s_dqm;
            cmd_wr = s_we; cmd_rd = !s_we; cmd_bank = 2'd3;
        end else if (g_sprep) begin
            cmd_ba = 2'd3; cmd_bank = 2'd3;
            if (s_pre) begin cmd = C_PRE; cmd_pre1 = 1'b1; end
            else begin cmd = C_ACT; cmd_a = s_row; cmd_act = 1'b1; end
        end else if (g_mcas) begin
            cmd = m_we ? C_WR : C_RD; cmd_ba = m_bank; cmd_a = {3'b0, m_col}; cmd_wd = m_wd; cmd_dqm = m_dqm;
            cmd_wr = m_we; cmd_rd = !m_we; cmd_bank = m_bank;
        end else if (g_mprep) begin
            cmd_ba = m_bank; cmd_bank = m_bank;
            if (m_pre) begin cmd = C_PRE; cmd_pre1 = 1'b1; end
            else begin cmd = C_ACT; cmd_a = m_row; cmd_act = 1'b1; end
        end else if (g_rpre) begin
            cmd = C_PRE; cmd_a = 13'h400; cmd_preall = 1'b1;
        end else if (g_rref) begin
            cmd = C_REF; cmd_ref = 1'b1;
        end
    end

    logic [2:0]  cmd_q;
    logic [12:0] cmd_a_q;
    logic [1:0]  cmd_ba_q, cmd_dqm_q;
    logic [15:0] cmd_wd_q;
    logic        cmd_wr_q;
    // next values of the timers: count, restarting the ones the last clock's command restarted (they load 2, not 1: the clock
    // of the command itself has gone by), and the compares of those values (the same compares as of timers loaded at once)
    logic [3:0]  ca_n [4], cp_n [4], cw_n [4];
    logic [3:0]  cr_n, cact_n;
    always_comb begin
        for (int b = 0; b < 4; b++) begin
            ca_n[b] = act_q[b] ? 4'd2 : sat(ca[b]);
            cp_n[b] = pre_q[b] ? 4'd2 : sat(cp[b]);
            cw_n[b] = wr_q[b]  ? 4'd2 : sat(cw[b]);
        end
        cr_n = rd_q ? 4'd2 : sat(cr);
        cact_n = acta_q ? 4'd2 : sat(cact);
    end
    always_ff @(posedge clk) begin
        for (int b = 0; b < 4; b++) begin
            f_ras[b] <= ca_n[b] >= T_RAS; f_rcd[b] <= ca_n[b] >= T_RCD; f_rp[b] <= cp_n[b] >= T_RP; f_wrp[b] <= cw_n[b] >= T_WRP;
            ca[b] <= ca_n[b]; cp[b] <= cp_n[b]; cw[b] <= cw_n[b];
            act_q[b] <= cmd_act && cmd_bank == 2'(b);
            pre_q[b] <= (cmd_pre1 && cmd_bank == 2'(b)) || cmd_preall;
            wr_q[b]  <= cmd_wr && cmd_bank == 2'(b);
        end
        f_r2w <= cr_n >= T_R2W; f_rrd <= cact_n >= T_RRD;
        cr <= cr_n; cact <= cact_n;
        rd_q <= cmd_rd; acta_q <= cmd_act;
        if (rst) begin
            f_ras <= '1; f_rcd <= '1; f_rp <= '1; f_wrp <= '1; f_r2w <= 1'b1; f_rrd <= 1'b1;
            act_q <= '0; pre_q <= '0; wr_q <= '0; rd_q <= 1'b0; acta_q <= 1'b0;
            for (int b = 0; b < 4; b++) begin ca[b] <= 4'hF; cp[b] <= 4'hF; cw[b] <= 4'hF; end
            cr <= 4'hF; cact <= 4'hF;
        end
    end

    always_ff @(posedge clk) begin
        // the pads
        // (the command goes through a register of its own before the pads: the decision above is several levels, and the pads' registers
        //  sit in the I/O cells -- the extra clock is in RL)
        cmd_q <= cmd; cmd_a_q <= cmd_a; cmd_ba_q <= cmd_ba; cmd_wd_q <= cmd_wd; cmd_wr_q <= cmd_wr; cmd_dqm_q <= cmd_dqm;
        pad_ras_n <= cmd_q[2]; pad_cas_n <= cmd_q[1]; pad_we_n <= cmd_q[0];
        pad_a <= cmd_a_q; pad_ba <= cmd_ba_q;
        pad_dq_o <= cmd_wd_q; pad_dq_oe <= cmd_wr_q; pad_dqm <= cmd_wr_q ? cmd_dqm_q : 2'b00;
        if (wait_c != 15'd0) wait_c <= wait_c - 15'd1;
        wait_z <= wait_c <= 15'd1;                              // (the loads below say 0 for it: they all load a non-zero count)
        pwr_z <= st == S_POWER && wait_c <= 15'd1 && !rst;
        if (refi_c != 10'd0 && st == S_RUN) refi_c <= refi_c - 10'd1;
        if (st == S_RUN && refi_c == 10'd0) ref_due <= 1'b1;
        // the row of a bank that is closed follows the candidate's (the one an ACT would open: the slave's for bank 3, else the master's): the
        // register is not read until the bank is open, and the ACT of this clock finds it written -- the decision chain is not in its path
        for (int b = 0; b < 4; b++)
            if (!open[b]) begin
                if (b == 3 && s_v) row[3] <= s_row;
                else if (m_bank == 2'(b)) row[b] <= m_row;
            end
        if (cmd_act) open[cmd_bank] <= 1'b1;
        if (cmd_pre1) open[cmd_bank] <= 1'b0;
        if (cmd_preall) open <= 4'd0;
        case (st)
            S_POWER: if (pwr_z) begin st <= S_REF1; wait_c <= 15'(T_RP - 1); wait_z <= 1'b0; end
            S_REF1: if (idle_ok) begin st <= S_REF2; wait_c <= 15'(T_RFC - 1); wait_z <= 1'b0; end
            S_REF2: if (idle_ok) begin st <= S_MRS; wait_c <= 15'(T_RFC - 1); wait_z <= 1'b0; end
            S_MRS:  if (idle_ok) begin st <= S_RUN; wait_c <= 15'd1; wait_z <= 1'b0; refi_c <= 10'(T_REFI); ready <= 1'b1; end
            default: ;
        endcase
        if (g_rref) begin ref_due <= 1'b0; refi_c <= 10'(T_REFI); wait_c <= 15'(T_RFC - 1); wait_z <= 1'b0; end
        if (rst) begin
            st <= S_POWER; wait_c <= 15'(T_INIT); wait_z <= 1'b0; open <= 4'd0; ready <= 1'b0; ref_due <= 1'b0; refi_c <= 10'(T_REFI);
            cmd_q <= C_NOP; cmd_wr_q <= 1'b0;
            pad_cke <= 1'b1; pad_ras_n <= 1'b1; pad_cas_n <= 1'b1; pad_we_n <= 1'b1; pad_dq_oe <= 1'b0; pad_dqm <= 2'b11;
        end
    end

    // ---------------------------------------------------------------------------------------- lane S: the sound RAM
    // The request is taken into registers first (a clock): the sound block's request is the output of its arbitration, a
    // path of several levels, and the decision below also reads the open rows.
    logic s_busy, s_wack;                       // issued and not answered; a write's answer is a clock after it goes out
    assign dbg = {st, ready, ref_due, open, s_have, s_busy, m_v, s_v, 3'd0};
    logic s_have, s_we_q;
    logic [1:0]  s_be_q;
    logic [19:0] s_addr_q;
    logic [15:0] s_wd_q;
    wire  s_take = snd_req && !s_have && !s_busy && ready;
    always_ff @(posedge clk) begin
        if (s_take) begin s_have <= 1'b1; s_we_q <= snd_we; s_be_q <= snd_be; s_addr_q <= snd_addr; s_wd_q <= snd_wdata; end
        if (taken_s) s_have <= 1'b0;
        if (rst) s_have <= 1'b0;
    end
    assign s_v   = s_have;
    // (row[3] == s_row as a register: its next value from the next values of both; the compare was in front of the whole decision)
    wire  [12:0] row3_n = !open[3] ? (s_v ? s_row : (m_bank == 2'd3 ? m_row : row[3])) : row[3];
    wire  [12:0] srow_n = s_take ? {3'b000, snd_addr[19:10]} : s_row;
    always_ff @(posedge clk) s_rm_q <= row3_n == srow_n;
`ifdef VERILATOR
    always_ff @(posedge clk) if (!rst && ready && s_rm_q != (row[3] == s_row)) $error("dc_sdram: the registered row compare of the sound lane disagrees");
`endif
    assign s_we  = s_we_q;
    assign s_row = {3'b000, s_addr_q[19:10]};
    assign s_col = s_addr_q[9:0];
    assign s_wd  = s_wd_q;
    assign s_dqm = ~s_be_q;

    // ---------------------------------------------------------------------------------------- lane M: the beats
    function automatic logic [22:0] map(input logic main, input logic [23:3] a);      // {bank, row, column of the beat}
        return main ? {1'b0, a[11], 1'b0, a[23:12], a[10:3]} : {2'd2, a[23:11], a[10:3]};
    endfunction
    // a write beat waits in pf until the expander has room
    logic        pf_v, pf_cl;
    logic [22:0] pf_m;
    logic [63:0] pf_d;
    logic [7:0]  pf_be;
    // the beat being turned into four words
    logic        q_run, q_we, q_cl;
    logic [22:0] q_m;                           // {bank, row, column of the beat (8 bits)}
    logic [1:0]  q_h, q_nb;                     // the word, the beats left after this one
    logic [63:0] q_d;
    logic [7:0]  q_be;
    logic        last_b;
    assign m_v    = q_run;
    assign m_we   = q_we;
    assign m_bank = q_m[22:21];
    assign m_row  = q_m[20:8];
    assign m_col  = {q_m[7:0], q_h};
    assign m_wd   = q_d[{q_h, 4'b0} +: 16];
    assign m_dqm  = ~q_be[{q_h, 1'b0} +: 2];

    wire         rd_free = ready && !q_run && !pf_v;
    wire         a_sel   = a_rd_req && (!b_rd_req || last_b);
`ifdef SDR_SB
    // ---------------------------------------------------------------------------------------- the stream buffers (SDR_SB)
    // The CPU's line fills are mostly runs of consecutive lines (the next line after an instruction fill is the next fill 53 % of the time, after a
    // data fill 30 %): after a fill of line L (or a hit on one) the controller reads line L + 1 into a buffer of its own (one for the instruction cache's fills, one for
    // the data cache's, 4 beats each in a block RAM) whenever the memory is idle, and a fill of that line is then answered from the buffer in a few clocks. A write to the
    // line (the CPU's or a DMA engine's) empties the buffer, a clock after the write was accepted: client A must not ask for a read within two clocks of a write it has had
    // taken (dc_top's read waits for its write queue to be empty, which is a clock after the write is taken, and its request is registered another clock). A prefetch is an ordinary read of the lane, only without a client: nothing waits for it but the next demand (up to
    // 25 clocks); a demand for the line that is on its way waits for it.
    logic [18:0] sb_ln [2];                     // the line each buffer holds / is to hold (beat address [23:5])
    logic [3:0]  sb_v  [2];                     // its beats that are in
    logic [1:0]  sb_want, sb_go, sb_kill;       // to be fetched; fetched (beats on their way); a write touched the line on its way
    logic        q_pf, pf_k;                    // the expander's operation is a prefetch; the buffer it fills
    logic        pf_abort;
    logic        dmq, hgq, kkq, hkq;            // a demand fill / a hit was taken in the last clock, its kind / buffer, its line and what it matched
    logic [18:0] a_ln_q;
    logic [1:0]  mt_q;
    logic        wr_acc_q;                      // a write to main RAM was accepted in the last clock, to line wr_ln_q
    logic [18:0] wr_ln_q;
    logic        pf_sel, pf_launch;             // the buffer to fetch, and a prefetch is loaded into the expander in this clock
    logic        pf_ab;                         // a prefetch was cut short for a demand: waiting for its words to leave the pipeline
    logic [1:0]  pb_n;                          // beats of it that are in
    logic        h_run, h_k, hs1, hl1;          // a hit is being answered: the buffer, the beat it started with, stages
    logic [1:0]  h_b, h_cnt;
    (* ramstyle = "M10K, no_rw_check" *) logic [63:0] sbm [8];
    logic [63:0] sbq;
    wire  [18:0] a_ln = a_rd_addr[23:5];
    wire  [1:0]  mt   = {sb_ln[1] == a_ln, sb_ln[0] == a_ln};
    wire  [1:0]  full = {sb_v[1] == 4'hF, sb_v[0] == 4'hF};
    wire         h_busy = h_run || hs1;
    wire         hit_go = ready && a_rd_req && a_rd_burst && !h_busy && |(mt & full);
    wire         hit_k  = !(mt[0] && full[0]);
    wire         blk_a  = a_rd_req && a_rd_burst && |(mt & sb_go & ~full);      // the line is on its way: wait for it
    wire         a_miss_ok = rd_free && a_sel && !blk_a && !hit_go;
    assign a_rd_ready = a_miss_ok || hit_go;
`else
    assign a_rd_ready = rd_free && a_sel;
`endif
    assign b_rd_ready = rd_free && b_rd_req && !a_sel;
    assign a_wr_ready = !pf_v && ready;
    assign b_wr_ready = !pf_v && ready && !a_wr_req;
    wire         a_wr_in = a_wr_req && a_wr_ready;
    wire         b_wr_in = b_wr_req && b_wr_ready;

    // ---------------------------------------------------------------------------------------- read data back
    logic [15:0] dq_q;
    logic [63:0] asm;
    // a tag: bit 6 valid, bit 5 lane M, bit 4 client B, bits 3:2 word, bit 1 last beat
    logic [6:0]  tg [RL];
`ifdef SDR_SB
    wire         SB_PF = q_pf;
`else
    wire         SB_PF = 1'b0;
`endif
    wire  [6:0]  t_new = g_scas && !s_we ? 7'b1000000 :
                         g_mcas && !m_we ? {1'b1, 1'b1, q_cl, q_h, q_nb == 2'd0, SB_PF} : 7'd0;
    wire  [6:0]  t_out = tg[RL-1];
    always_ff @(posedge clk) begin
        dq_q <= pad_dq_i;
        tg[0] <= t_new;
        for (int i = 1; i < RL; i++) tg[i] <= tg[i-1];
        if (t_out[6] && t_out[5] && t_out[3:2] != 2'd3) asm[{t_out[3:2], 4'b0} +: 16] <= dq_q;
`ifdef SDR_SB
        a_rd_valid <= hs1 || (t_out[6] && t_out[5] && !t_out[4] && !t_out[0] && t_out[3:2] == 2'd3);
        b_rd_valid <= t_out[6] && t_out[5] && t_out[4] && t_out[3:2] == 2'd3;
        a_rd_last  <= hs1 ? hl1 : t_out[1];
        b_rd_last  <= t_out[1];
        a_rd_data  <= hs1 ? sbq : {dq_q, asm[47:0]};
        b_rd_data  <= {dq_q, asm[47:0]};
`else
        a_rd_valid <= t_out[6] && t_out[5] && !t_out[4] && t_out[3:2] == 2'd3;
        b_rd_valid <= t_out[6] && t_out[5] && t_out[4] && t_out[3:2] == 2'd3;
        a_rd_last  <= t_out[1];
        b_rd_last  <= t_out[1];
        a_rd_data  <= {dq_q, asm[47:0]};
        b_rd_data  <= {dq_q, asm[47:0]};
`endif
        s_wack <= taken_s && s_we;
        if (taken_s) s_busy <= 1'b1;
        if (snd_ack) s_busy <= 1'b0;
        if (rst) begin
            for (int i = 0; i < RL; i++) tg[i] <= 7'd0;
            s_busy <= 1'b0; s_wack <= 1'b0; a_rd_valid <= 1'b0; b_rd_valid <= 1'b0;
        end
    end
    // The sound block's answer and word leave through registers of their own (a clock later than the pads' register has them): dq_q
    // fed the whole sound block (the channels, the CPU's register file and instruction register) as well as the other lane: -0.96 ns in a
    // whole-system fit, all of it wire. A sound access is one clock slower.
    logic        snd_ack_q;
    logic [15:0] snd_rdata_q;
    always_ff @(posedge clk) begin
        snd_ack_q   <= (s_wack || (t_out[6] && !t_out[5])) && !rst;
        snd_rdata_q <= dq_q;
    end
    assign snd_ack   = snd_ack_q;
    assign snd_rdata = snd_rdata_q;

    // ---------------------------------------------------------------------------------------- the expander
    // A write beat is only as long as its words with byte enables: a 32-bit store takes two clocks of the data bus, a byte one (the four words of an
    // all-enabled beat, a store-queue beat, take four). The words with no byte enable are skipped (no WRITE command: the chip keeps them).
    wire  [3:0]  q_wv = {|q_be[7:6], |q_be[5:4], |q_be[3:2], |q_be[1:0]};          // the beat's words with a byte enable
    wire  [3:0]  pf_wv = {|pf_be[7:6], |pf_be[5:4], |pf_be[3:2], |pf_be[1:0]};
    wire  [3:0]  q_after = q_wv & ~((4'd2 << q_h) - 4'd1);                          // ... after the current word
    wire         q_more = |q_after;
    wire  [1:0]  q_next = q_after[0] ? 2'd0 : q_after[1] ? 2'd1 : q_after[2] ? 2'd2 : 2'd3;
    wire  [1:0]  pf_first = pf_wv[0] ? 2'd0 : pf_wv[1] ? 2'd1 : pf_wv[2] ? 2'd2 : 2'd3;     // (a beat with no byte enable at all sends word 3: one clock, no change)
    task automatic load_write();
        q_run <= 1'b1; q_we <= 1'b1; q_cl <= pf_cl; q_m <= pf_m; q_d <= pf_d; q_be <= pf_be; q_h <= pf_first; pf_v <= 1'b0;
    endtask
    always_ff @(posedge clk) begin
        // a write beat is taken into pf
        if (a_wr_in) begin pf_v <= 1'b1; pf_cl <= 1'b0; pf_m <= map(1'b1, a_wr_addr); pf_d <= a_wr_data; pf_be <= a_wr_be; end
        else if (b_wr_in) begin pf_v <= 1'b1; pf_cl <= 1'b1; pf_m <= map(b_wr_main, b_wr_addr); pf_d <= b_wr_data; pf_be <= b_wr_be; end
        // the expander
        if (!q_run) begin
            if (pf_v) load_write();
`ifdef SDR_SB
            else if (a_rd_req && a_miss_ok) begin
`else
            else if (a_rd_req && a_rd_ready) begin
`endif
                q_run <= 1'b1; q_we <= 1'b0; q_cl <= 1'b0; q_m <= map(1'b1, a_rd_addr); q_h <= 2'd0; q_nb <= a_rd_burst ? 2'd3 : 2'd0; last_b <= 1'b0;
            end else if (b_rd_req && b_rd_ready) begin
                q_run <= 1'b1; q_we <= 1'b0; q_cl <= 1'b1; q_m <= map(b_rd_main, b_rd_addr); q_h <= 2'd0; q_nb <= b_rd_burst ? 2'd3 : 2'd0; last_b <= 1'b1;
            end
`ifdef SDR_SB
            else if (pf_launch) begin
                q_run <= 1'b1; q_we <= 1'b0; q_cl <= 1'b0; q_m <= map(1'b1, {sb_ln[pf_sel], 2'b00}); q_h <= 2'd0; q_nb <= 2'd3;
            end
`endif
        end else if (taken_m) begin
            if (q_we) begin
                if (q_more) q_h <= q_next;
                else if (pf_v) load_write(); else q_run <= 1'b0;
            end else begin
                q_h <= q_h + 2'd1;
                if (q_h == 2'd3) begin
                    if (q_nb != 2'd0) begin
                        q_nb <= q_nb - 2'd1; q_m[1:0] <= q_m[1:0] + 2'd1;     // (the line's beats wrap: a read may start at the beat it needs first)
                    end else q_run <= 1'b0;
                end
            end
        end
`ifdef SDR_SB
        if (pf_abort) q_run <= 1'b0;
`endif
        if (rst) begin q_run <= 1'b0; pf_v <= 1'b0; last_b <= 1'b0; end
    end
`ifdef SDR_SB
    // ---------------------------------------------------------------------------------------- the stream buffers' bookkeeping (SDR_SB)
    assign       pf_sel    = !sb_want[0];                       // the buffer to fetch: 0 first
    assign       pf_launch = !q_run && !pf_v && !(a_rd_req && a_miss_ok) && !(b_rd_req && b_rd_ready) && ready && |sb_want && sb_go == 2'd0 && !h_busy &&
                             !a_rd_req && !b_rd_req && !a_wr_req && !b_wr_req;
    wire         dm_miss   = a_rd_req && a_miss_ok && a_rd_burst;
    // a prefetch on its way gives way to anything else that wants the memory (not to a demand for the line it brings: that one waits for it)
    assign       pf_abort  = q_run && q_pf && !blk_a && (a_rd_req || b_rd_req || a_wr_req || b_wr_req || pf_v);
    logic        pf_tags;                                       // a prefetched word is on its way back
    always_comb begin
        pf_tags = t_new[6] && t_new[5] && t_new[0];
        for (int i = 0; i < RL; i++) pf_tags = pf_tags || (tg[i][6] && tg[i][5] && tg[i][0]);
    end
    wire         kk        = a_rd_kind;
    wire         wr_acc    = a_wr_in || (b_wr_in && b_wr_main);
    wire  [18:0] wr_ln     = a_wr_in ? a_wr_addr[23:5] : b_wr_addr[23:5];
    wire         pb_w      = t_out[6] && t_out[5] && t_out[0] && t_out[3:2] == 2'd3;       // a prefetched beat is complete (in dq_q and asm)
    always_ff @(posedge clk) begin
        // the block RAM: a prefetched beat in, the hit's beat out
        if (pb_w) sbm[{pf_k, pb_n}] <= {dq_q, asm[47:0]};
        sbq <= sbm[{h_k, h_b + h_cnt}];
        // a hit is answered
        hs1 <= h_run; hl1 <= h_cnt == 2'd3;
        if (h_run) begin h_cnt <= h_cnt + 2'd1; if (h_cnt == 2'd3) h_run <= 1'b0; end
        if (hit_go) begin h_run <= 1'b1; h_k <= hit_k; h_b <= a_rd_addr[4:3]; h_cnt <= 2'd0; end
        // a prefetch starts
        if (!q_run && (pf_v || (a_rd_req && a_miss_ok) || (b_rd_req && b_rd_ready))) q_pf <= 1'b0;
        if (pf_launch) begin q_pf <= 1'b1; pf_k <= pf_sel; sb_go[pf_sel] <= 1'b1; sb_want[pf_sel] <= 1'b0; sb_kill[pf_sel] <= 1'b0; sb_v[pf_sel] <= 4'd0; pb_n <= 2'd0; end
        // a prefetch cut short: when its last word has left, the buffer is free to be asked again (the beats that came in stay in the RAM but are not valid as a line)
        if (pf_abort) pf_ab <= 1'b1;
        if (pf_ab && !pf_tags && !pf_abort) begin pf_ab <= 1'b0; sb_go[pf_k] <= 1'b0; sb_kill[pf_k] <= 1'b0; sb_want[pf_k] <= 1'b1; sb_v[pf_k] <= 4'd0; end
        // its beats come in
        if (pb_w) begin
            pb_n <= pb_n + 2'd1;
            if (!sb_kill[pf_k]) sb_v[pf_k][pb_n] <= 1'b1;
            if (pb_n == 2'd3) begin sb_go[pf_k] <= 1'b0; sb_kill[pf_k] <= 1'b0; end
        end
        // a demand fill of line L asks for line L + 1 (the buffer of its kind), a hit does the same with the buffer it was served from: a clock after the
        // request was taken (the compare of the line and the decision are registered first: they were the longest path of the controller; the next request is two clocks away)
        dmq <= dm_miss; hgq <= hit_go; kkq <= kk; hkq <= hit_k; a_ln_q <= a_ln; mt_q <= mt;
        if (dmq) begin
            if (sb_go[kkq]) sb_kill[kkq] <= 1'b1;
            sb_ln[kkq] <= a_ln_q + 19'd1; sb_v[kkq] <= 4'd0; sb_want[kkq] <= 1'b1;
            if (mt_q[~kkq]) begin sb_v[~kkq] <= 4'd0; sb_want[~kkq] <= 1'b0; end
        end
        if (hgq) begin
            sb_ln[hkq] <= a_ln_q + 19'd1; sb_v[hkq] <= 4'd0; sb_want[hkq] <= 1'b1;
            if (mt_q[~hkq]) begin sb_v[~hkq] <= 4'd0; sb_want[~hkq] <= 1'b0; end
        end
        // a write to a line empties its buffer (and spoils what is on its way): a clock after it was accepted (the CPU's next read of the line is not asked for before
        // dc_top's write queue has emptied, which is a clock after the write was taken: it finds the buffer empty; registered, the write queue's head does not reach the buffers)
        wr_acc_q <= wr_acc; wr_ln_q <= wr_ln;
        if (wr_acc_q) for (int k = 0; k < 2; k++) if (sb_ln[k] == wr_ln_q) begin
            sb_v[k] <= 4'd0; if (sb_go[k]) sb_kill[k] <= 1'b1;
        end
        if (rst) begin
            h_run <= 1'b0; hs1 <= 1'b0; q_pf <= 1'b0; pf_ab <= 1'b0; wr_acc_q <= 1'b0; dmq <= 1'b0; hgq <= 1'b0; sb_go <= 2'd0; sb_want <= 2'd0; sb_kill <= 2'd0; sb_v[0] <= 4'd0; sb_v[1] <= 4'd0; pb_n <= 2'd0;
            sb_ln[0] <= '0; sb_ln[1] <= '0;
        end
    end
`endif
endmodule
`default_nettype wire
