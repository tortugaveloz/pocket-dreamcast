// Fetch front end of the incremental 200 MHz SH-4: PC / next-PC mux, direct-mapped I-cache (M10K tags + data), a 4-slot window FIFO with credit flow control,
// the halfword register `dq_*` the decoder takes from, and the miss / fill FSM. Every register is reached through at most two LUT levels (see docs/cpu-200mhz-incremental.md).
//   S0  the window address is in (ln_q, w_q); the RAM address registers load npc_* at the same edge as ln_q / w_q
//   S1  M10K output registers: tag and data; pc1; tag compare (2 levels) -> hit_q, window staged in w2_*
//   S2  FIFO write (a free slot takes the staged window every clock; sv says when it is valid), miss detection from hit_q
//   S3  dq_ir <= halfword select of the head slot (one-hot ring over 4 slots x 4 halfwords)
// The sequential PC is split: the 2 low bits of the window address count on their own, the line part (27 bits) takes its +1 from a register (lninc_q, valid one clock after any
// change of the line part: `inc_ok`). Not here (added with the core): uncached fetch (P2), ICE, ICI, address errors.
module bu2_ifq #(
  parameter int ISETB = 8,                      // 2^ISETB lines of 32 bytes
  parameter logic [31:0] RESET_PC = 32'hA0000000,  // 8-byte aligned
  parameter bit SNOOP = 1'b1                    // store snoop: a copy of the tag RAM read at the address of the stores (1 M10K) and an invalidation write
) (
  input  logic        clk,
  input  logic        rst,
  input  logic [4:0]  redir_vv,                 // a registered redirect, in three copies of one register (dont_merge in the caller): everything fetched so far is dropped
                                                // [0] the PC / address group, [1] the kill group (valid bits, FIFO), [2] the control group (credits, FSM)
  input  logic [31:0] redir_pc,
  output logic        dq_v, output logic dq_pt, dq_pk,       // dq_pt: the halfword is the last one of a taken segment predicted by the branch target buffer
  output logic [15:0] dq_ir, dq_irf, dq_irg, dq_irh, dq_ir1, dq_ir2, dq_ir3,   // dq_irf: a copy (its own index register) for the floating point match lines of the decoder
  output logic [31:0] dq_pc,
  input  logic        dq_pop,                   // the consumer takes dq_* this clock (from a register)
  input  logic        bt_we, bt_v, input logic [2:0] bt_kind, input logic [31:1] bt_pc, bt_tgt,   // bt_kind = {call, ret, indirect}
  input  logic        ptq_pop, output logic [30:0] ptq_hd,   // predicted indirect targets (in program order): the core pops one when the slot of a predicted indirect branch issues (a registered signal)   // training of the branch target buffer: the pc of the last micro-op of a taken segment (the delay slot, or the branch itself) and the target; bt_v = 0 invalidates
  input  logic        sn_v, input logic [23:0] sn_a,   // store snoop (registers of the wrapper): a write to the bus (byte address bits 28:5): the instruction line it hits is invalidated (the SH-4 never fetches that far ahead of a copy loop; this core does)
  input  logic        ep_i, ic_flip,         // the epoch of the instruction cache (a line whose epoch differs is invalid: CCR.ICI / oc_inv flips it); a flip starts the sweep of the stale lines
  output logic        isw_busy,              // the sweep is pending or running (a second flip waits)
  output logic        rd_req,
  output logic [28:0] rd_addr,
  input  logic        rd_ready,
  input  logic        rd_valid,
  input  logic [63:0] rd_data,
  input  logic        rd_last
);
  (* dont_merge, preserve *) logic [3:0] rstv = {4{1'b1}}; always_ff @(posedge clk) rstv <= {4{rst}};      // bu2_rstsplit.py: 4 private copies of the reset for the uses of this module (fan-out)
  localparam int TW = 28 - ISETB - 5 + 3;       // tag bits + valid + epoch
  localparam int NS = 4;                        // FIFO slots
  typedef enum logic [2:0] {S_RUN, S_REQ, S_FILL, S_CHK, S_REF} st_t;
  st_t st;
  wire rv_p = redir_vv[0], rv_k = redir_vv[1], rv_c = redir_vv[2], rv_a = redir_vv[3], rv_t = redir_vv[4];       // (rv_a / rv_t: copies for the RAM address registers)
  logic        run_q, ref_q, soft_q, kill_q, sw;   // state flags as registers (soft_q: the branch target buffer redirects the fetch behind the window that was just written, one clock after the decision: kill_q;
                                                   // sw: the redirect waits for a free FIFO slot for the target window)
  logic        refx_q;                              // = ref_q | soft_q, a register (it selects the next window address)
  wire         ref_x = refx_q;
  wire         killing = kill_q | sw | soft_q;     // the windows behind the one that was cut are dropped
  logic        rpend;                           // a redirect arrived while a fill was running: its window is fetched after the fill
  logic [28:0] raddr;
  // ---- S0: the PC
  logic [28:0] maddr;                           // the window that missed
  (* preserve *) logic [26:0] ln_x; logic [26:0] lninc_q; (* preserve *) logic [1:0] w_x; (* preserve *) logic inc_ok, cr_nz, adv;           // (ln_x / w_x are the window address XOR the reset value: the reset is then a plain clear)
  wire  [26:0] ln_q = ln_x ^ RESET_PC[31:5]; wire [1:0] w_q = w_x ^ RESET_PC[4:3];
  wire         w3  = (w_q == 2'd3);
  // adv (a register, formed a clock ahead below): the next window of the stream is fetched = run_q & cr_nz & inc_ok
  logic [26:0] npc_ln; logic [1:0] npc_w;
  logic run_nx, inc_nx, cr0_nx;
  always_comb begin
    npc_ln = rv_p ? redir_pc[31:5] : ref_x ? maddr[28:2] : (adv & w3) ? lninc_q : ln_q;
    npc_w  = rv_p ? redir_pc[4:3]  : ref_x ? maddr[1:0]  : adv ? (w_q + 2'd1) : w_q;
  end
  always_ff @(posedge clk) begin
    if (rstv[0]) begin ln_x <= 27'd0; w_x <= 2'd0; end else begin ln_x <= npc_ln ^ RESET_PC[31:5]; w_x <= npc_w ^ RESET_PC[4:3]; end
    lninc_q <= ln_q + 27'd1;
    inc_ok  <= inc_nx;
    adv     <= run_nx & inc_nx & cr0_nx & ~kill_q & ~sw;
  end
  logic [63:0] dq_data; logic [TW-1:0] tq;
  logic wdq_v; logic [ISETB+1:0] wdq_a; logic [63:0] wdq_d;
  logic        inv_go_w;
  logic        wd_v, wt_v; logic [ISETB+1:0] wd_a; logic [ISETB-1:0] wt_a; logic [TW-1:0] wt_d; logic [63:0] wd_d;
  (* keep *) logic [ISETB-1:0] npc_lnr; (* keep *) logic [1:0] npc_wr; (* keep *) logic [ISETB-1:0] npc_lnt;      // private copies of the next-address cone for the RAM address registers
  always_comb begin
    npc_lnr = rv_a ? redir_pc[ISETB+4:5] : ref_x ? maddr[ISETB+1:2] : (adv & w3) ? lninc_q[ISETB-1:0] : ln_q[ISETB-1:0];
    npc_lnt = rv_t ? redir_pc[ISETB+4:5] : ref_x ? maddr[ISETB+1:2] : (adv & w3) ? lninc_q[ISETB-1:0] : ln_q[ISETB-1:0];
    npc_wr  = rv_a ? redir_pc[4:3]  : ref_x ? maddr[1:0]  : adv ? (w_q + 2'd1) : w_q;
  end
  wire  [ISETB+1:0] ra_d = {npc_lnr, npc_wr};
  (* dont_merge, preserve *) logic [ISETB+1:0] ra_q; (* dont_merge, preserve *) logic [ISETB-1:0] rt_q;     // the RAM addresses are registers next to the RAM blocks (the M10K address setup is long: no logic in front of the pins)
  always_ff @(posedge clk) begin ra_q <= ra_d; rt_q <= npc_lnt; end
  (* dont_merge, preserve *) logic wdq_vh;       // a copy of wdq_v that gates the RAM data: a real LUT in front of the RAM data input (hold margin of register -> RAM, fast corner)
  always_ff @(posedge clk) wdq_vh <= wd_v & ~rstv[2];
  bu2_ram #(.AW(ISETB+2), .DW(64), .OREG(1)) u_d (.clk, .we(wdq_v), .wa(wdq_a), .wd(wdq_d & {64{wdq_vh}}), .ra(ra_q), .q(dq_data));
  bu2_ram #(.AW(ISETB),   .DW(TW), .OREG(1)) u_t (.clk, .we(wt_v), .wa(wt_a), .wd(wt_d), .ra(rt_q), .q(tq));
  // valid / start halfword with the window address
  logic        fv0, fvm, fv1, fv2, miss3;
  logic [28:0] pcm, pc1, pc2; logic [1:0] ss0, ssm, ss1, ss2, mss, rss;      // ss*: the halfword the stream starts at in the window (the target of a redirect)
  always_ff @(posedge clk) begin
    if (rstv[0]) begin fv0 <= 1'b1; fvm <= 1'b0; fv1 <= 1'b0; fv2 <= 1'b0; end
    else begin
      fv0 <= (rv_k & (run_q | ref_q)) | ((ref_x | adv) & ~miss3);        // (a redirect during a fill only leaves its target behind: rpend)
      fvm <= fv0 & ~rv_k & ~miss3 & ~killing;
      fv1 <= fvm & ~rv_k & ~miss3 & ~killing;
      fv2 <= fv1 & ~rv_k & ~miss3 & ~killing;
    end
    pcm <= {ln_q, w_q}; pc1 <= pcm;
    ss0 <= rstv[0] ? 2'd0 : rv_p ? redir_pc[2:1] : ref_x ? mss : adv ? 2'd0 : ss0; ssm <= ss0; ss1 <= ssm; ss2 <= ss1;
  end
  // ---- S1: compare (two LUT levels), stage the window
  logic        hit_q; logic [63:0] w2_d;
  wire         hit = tq[TW-2] & (tq[TW-1] == ep_i) & (tq[TW-3:0] == pc1[25:ISETB+2]);
  always_ff @(posedge clk) begin
    hit_q <= hit; w2_d <= dq_data; pc2 <= pc1;
  end
  assign miss3 = fv2 & ~hit_q & ~rv_c & ~killing;
  logic [NS-1:0] sv; logic [1:0] wp, rp, hc; (* dont_merge, preserve *) logic [1:0] hcm, hcm2, hcm3, hcm4, hcm5, hcm6, hcm7;     // rp: the slot that moves into the head window next; hc: the halfword the next load takes
  wire ge2 = (sv[3] & sv[2]) | (sv[3] & sv[1]) | (sv[3] & sv[0]) | (sv[2] & sv[1]) | (sv[2] & sv[0]) | (sv[1] & sv[0]);                 // at least 2 slots in use
  wire ge3 = (sv[3] & sv[2] & sv[1]) | (sv[3] & sv[2] & sv[0]) | (sv[3] & sv[1] & sv[0]) | (sv[2] & sv[1] & sv[0]);                     // at least 3
  // ---- branch target buffer: 16 entries (MLAB) keyed by the window address of the LAST micro-op of a taken segment (the delay slot, or the branch itself): {tag(25), end halfword(2), target window(29), target halfword(2), valid}.
  //      Read at S0 (registered at S1), compared at S1 in partial equalities (registered at S2), used at S2 when the window is written into the FIFO: the window is cut after its end halfword (the slot carries the end
  //      flag), the windows behind it (in flight) are dropped and the fetch continues at the target (soft_q: the same path as the refetch after a miss). The core verifies every prediction at RR.
  localparam int BTW = 3 + 25 + 2 + 29 + 2 + 1;     // {call, ret, ind, tag, end halfword, target window, target halfword, valid}
  localparam int BTI = 6;
  logic bt_we_q; logic [BTI-1:0] bt_wa_q; logic [BTW-1:0] bt_wd_q;
  always_ff @(posedge clk) begin
    bt_we_q <= bt_we & ~rstv[0]; bt_wa_q <= bt_pc[BTI+2:3]; bt_wd_q <= {bt_kind, bt_pc[31:7], bt_pc[2:1], bt_tgt[31:3], bt_tgt[2:1], bt_v};
  end
  // the entries are in an M10K block (2 blocks of 64 x 31 bits): the read address is a register next to the block, loaded with the next window address (the same cone as the instruction RAM's address register: ra_d[BTI-1:0] =
  // {line[3:0], word}), the block's output register is the stage bt1
  (* dont_merge, preserve *) logic [BTI-1:0] rb_q; always_ff @(posedge clk) rb_q <= ra_d[BTI-1:0];
  logic [BTW-1:0] bt1, btm, bt2;
  bu2_btram #(.AW(BTI), .DW(BTW)) u_bt (.clk, .we(bt_we_q), .wa(bt_wa_q), .wd(bt_wd_q), .ra(rb_q), .q(bt1)); logic [8:0] btp; logic [30:0] mtg;
  wire bt_ind = bt2[59], bt_ret = bt2[60], bt_call = bt2[61];
  logic [30:0] rtop; always_ff @(posedge clk) mtg <= bt_ret ? rtop : bt2[31:1];      // the target of the hit: the top of the return address stack for a return
  always_ff @(posedge clk) begin
    btm <= bt1; bt2 <= btm;               // (the cache data arrives one clock later than the entry: the RAM address is a register)
    for (int g = 0; g < 8; g++) btp[g] <= (btm[34 + 3*g +: 3] == pc1[4 + 3*g +: 3]);
    btp[8] <= (btm[58] == pc1[28]);
  end
  wire bth = (&btp) & bt2[0];
  wire [1:0] bte2 = bt2[33:32];
  wire bth_u = bth & hit_q & (bte2 >= ss2);                      // (the end halfword lies at or behind the start of the stream in this window)
  // soft_d (the hit cuts the window): four partial terms (level 1) and a PRIVATE last LUT for every register that takes it (level 2: a LUT that feeds two registers leaves one on the slow asdata input)
  (* keep *) wire sdp1 = &btp[5:0], sdp2 = (&btp[8:6]) & bt2[0] & hit_q, sdp3 = (bte2 >= ss2) & run_q & ~ref_q, sdp4 = ~kill_q & ~sw & ~soft_q & fv2 & ~rv_k;
  (* keep *) wire [3:0] sd_v, sd_k; (* keep *) wire sd_kq, sd_ki, sd_kr, sd_kc;
  assign sd_v[0] = sdp1 & sdp2 & sdp3 & sdp4; assign sd_v[1] = sdp4 & sdp3 & sdp2 & sdp1; assign sd_v[2] = sdp2 & sdp4 & sdp1 & sdp3; assign sd_v[3] = sdp3 & sdp1 & sdp4 & sdp2;
  assign sd_k[0] = sdp1 & sdp2 & sdp3 & sdp4 & bt_ind; assign sd_k[1] = bt_ind & sdp4 & sdp3 & sdp2 & sdp1; assign sd_k[2] = sdp2 & bt_ind & sdp4 & sdp1 & sdp3; assign sd_k[3] = sdp3 & sdp1 & bt_ind & sdp4 & sdp2;
  assign sd_kq = sdp4 & sdp1 & sdp3 & sdp2; assign sd_ki = sdp1 & sdp3 & sdp2 & bt_ind & sdp4; assign sd_kr = sdp3 & sdp2 & sdp1 & bt_ret & sdp4; assign sd_kc = sdp2 & sdp1 & sdp4 & bt_call & sdp3;
  wire soft_d = bth_u & run_q & ~ref_q & ~killing & fv2 & ~rv_k;                       // (the window is written and the stream is cut after its end halfword)  // (the window is written and the stream is cut after its end halfword)
`ifdef BU2_EVT
  integer cyi = 0; always @(posedge clk) begin cyi <= cyi + 1; if (wr) $display("WR %0d win=%h ss=%0d soft=%b e=%0d", cyi, {pc2, 3'b0}, ss2, soft_d, bte2); if (soft_d) $display("BTH %0d win=%h e=%0d ss=%0d tgt=%h", cyi, {pc2, 3'b0}, bte2, ss2, {bt2[31:3], bt2[2:1], 1'b0}); end
`endif
  // ---- S2: FIFO write
  (* ramstyle = "logic" *) logic [63:0] sd [0:NS-1]; (* ramstyle = "logic" *) logic [28:0] sp [0:NS-1]; logic [1:0] ssl [0:NS-1]; logic [NS-1:0] sev, sek; logic [1:0] sei [0:NS-1];
  logic        wr, popw;
  assign wr = fv2 & hit_q & ~rv_k & ~killing;
  always_ff @(posedge clk) begin
    for (int k = 0; k < NS; k++) if (~sv[k]) begin sd[k] <= w2_d; sp[k] <= pc2; ssl[k] <= ss2; sev[k] <= sd_v[k]; sek[k] <= sd_k[k]; sei[k] <= bte2; end   // (a free slot takes the window every clock: it only becomes valid when wr says so)
  end
  // ---- S3: next window and head window registers, halfword register
  //      A slot that has been visible for a clock moves into the next-window register `hw1` (when it is empty: its enable comes from registers only); `hw1` moves into the head window `hw` when the head is empty or its last halfword
  //      is being taken (one LUT of registers). The halfwords are taken from `hw` (one 4:1 LUT level, `hc`); `hl` (a register) says that the halfword at `hc` is the last one of the head window: the end of the window, or the end of a
  //      predicted taken segment (the slot is freed when it moves into hw1).
  logic [NS-1:0] vis;                       // a slot can be moved one clock after it was written (sv = occupied): its start halfword is then a stable register value
  logic [63:0] hw, hw1; logic [28:0] hwp, hw1p; logic hwv, hw1v, hw_pe, hw1_pe, hw_pk, hw1_pk, hl, hw1_hl; logic [1:0] hw_rem, hw1_rem, hw1_ss;         // *_rem: halfwords left in the window behind the one at hc
  logic [1:0] sll [0:NS-1]; logic [NS-1:0] slhl;                // per slot: the last halfword index (registered from the slot data, stable two clocks after the write), and whether the start halfword is the last one
  always_ff @(posedge clk) for (int k = 0; k < NS; k++) begin sll[k] <= sev[k] ? sei[k] : 2'd3; slhl[k] <= (ssl[k] == (sev[k] ? sei[k] : 2'd3)); end
  (* dont_merge, preserve *) logic [8:0][1:0] rpc;                // copies of rp (each drives about 25 loads)
  wire  ld      = (~dq_v | dq_pop) & hwv & ~rv_k;
  wire  adv_h   = ld & hl;
  (* keep *) wire [3:0] mvw;                                      // hw1 -> hw: one private cone per copy (about 24 loads each)
  assign mvw[0] = hw1v & (~hwv | adv_h) & ~rv_k; assign mvw[1] = hw1v & (~hwv | (dq_pop & hwv & hl) | (~dq_v & hwv & hl)) & ~rv_k;
  assign mvw[2] = hw1v & ~rv_k & (~hwv | adv_h); assign mvw[3] = ~rv_k & hw1v & (~hwv | adv_h);
  wire  mv      = mvw[0];
  (* keep *) wire [3:0] mvh;                                      // hw (64 flops): one private enable cone per 16-bit slice
  assign mvh[0] = hw1v & (~hwv | (dq_pop & hwv & hl) | (~dq_v & hwv & hl)) & ~rv_k; assign mvh[1] = ~rv_k & hw1v & (~hwv | (hl & hwv & (dq_pop | ~dq_v))); assign mvh[2] = hw1v & ~rv_k & (~hwv | (hwv & hl & ~dq_v) | (hwv & hl & dq_pop)); assign mvh[3] = (~hwv | (hl & hwv & dq_pop) | (hl & hwv & ~dq_v)) & hw1v & ~rv_k;
  wire  hload   = vis[rpc[4]] & ~hw1v & ~rv_k;
  assign popw   = hload;
  wire  hld_dat = ~hw1v;                       // the data registers of hw1 load whenever hw1 is empty (no slot-visible term: the value is only used behind hw1v, and the slot data of a visible slot is stable; a redirect clears hw1v, whatever they took)
  always_ff @(posedge clk) begin
    if (rv_k) begin sv <= '0; vis <= '0; wp <= 2'd0; rp <= 2'd0; for (int k = 0; k < 9; k++) rpc[k] <= 2'd0; hwv <= 1'b0; hw1v <= 1'b0; hc <= 2'd0; hcm <= 2'd0; hcm2 <= 2'd0; hcm3 <= 2'd0; hcm4 <= 2'd0; hcm5 <= 2'd0; hcm6 <= 2'd0; hcm7 <= 2'd0; hl <= 1'b0; dq_v <= 1'b0; end
    else begin
      if (wr) begin sv[wp] <= 1'b1; wp <= wp + 2'd1; end
      vis <= sv & ~({NS{hload}} & (4'b0001 << rpc[7]));
      if (hload) begin sv[rp] <= 1'b0; rp <= rp + 2'd1; for (int k = 0; k < 9; k++) rpc[k] <= rp + 2'd1; hw1v <= 1'b1; end
      else if (mv) hw1v <= 1'b0;
      if (mv) begin hwv <= 1'b1; hc <= hw1_ss; hcm <= hw1_ss; hcm2 <= hw1_ss; hcm3 <= hw1_ss; hcm4 <= hw1_ss; hcm5 <= hw1_ss; hcm6 <= hw1_ss; hcm7 <= hw1_ss; hl <= hw1_hl; hw_rem <= hw1_rem; end
      else if (adv_h) hwv <= 1'b0;
      else if (ld) begin hc <= hc + 2'd1; hcm <= hcm + 2'd1; hcm2 <= hcm2 + 2'd1; hcm3 <= hcm3 + 2'd1; hcm4 <= hcm4 + 2'd1; hcm5 <= hcm5 + 2'd1; hcm6 <= hcm6 + 2'd1; hcm7 <= hcm7 + 2'd1; hw_rem <= hw_rem - 2'd1; hl <= (hw_rem == 2'd1); end
      if (ld) dq_v <= 1'b1; else if (dq_pop) dq_v <= 1'b0;
    end
    if (hld_dat) begin hw1[31:0] <= sd[rpc[0]][31:0]; hw1[63:32] <= sd[rpc[8]][63:32]; hw1p <= sp[rpc[1]]; hw1_pe <= sev[rpc[2]]; hw1_pk <= sek[rpc[2]]; hw1_rem <= sll[rpc[3]] - ssl[rpc[3]]; hw1_ss <= ssl[rpc[5]]; hw1_hl <= slhl[rpc[6]]; end
    for (int q = 0; q < 4; q++) if (mvh[q]) hw[16*q +: 16] <= hw1[16*q +: 16]; if (mvw[2]) hwp <= hw1p; if (mvw[3]) begin hw_pe <= hw1_pe; hw_pk <= hw1_pk; end
    if (~dq_v | dq_pop) begin dq_ir <= hw[16*hcm +: 16]; dq_irf <= hw[16*hcm2 +: 16]; dq_ir1 <= hw[16*hcm3 +: 16]; dq_ir2 <= hw[16*hcm4 +: 16]; dq_ir3 <= hw[16*hcm5 +: 16]; dq_irg <= hw[16*hcm6 +: 16]; dq_irh <= hw[16*hcm7 +: 16]; dq_pc <= {hwp, hc, 1'b0}; dq_pt <= hw_pe & hl; dq_pk <= hw_pk & hl; end      // (loaded whenever the register is free or taken: it only counts when dq_v says so)
  end
  // ---- credits: free slots not committed to a window in flight (4 - slots in use - windows in flight); a credit comes back one clock after the slot is freed
  // cr_t: thermometer code of the credits (cr_t[0] = at least 1 = cr_nz, [1] >= 2, [2] >= 3): no adder in the loop adv -> credits -> adv
  logic popw_q; logic [2:0] cr_t;
  wire up = popw_q & ~adv, dn = adv & ~popw_q;
  // after a refill the credits are 3 - slots in use (the refetched window uses one): [0] (>= 1) = in use <= 2, [1] (>= 2) = in use <= 1, [2] (>= 3) = none in use
  always_ff @(posedge clk) begin
    popw_q <= popw & ~rv_k;
    if (rstv[0] | rv_c) cr_t <= 3'b111;                                                      // (the redirect's own window uses one)
    else if (ref_x) cr_t <= {~(|sv), ~ge2, ~ge3};
    else if (up) cr_t <= {cr_t[1:0], 1'b1};
    else if (dn) cr_t <= {1'b0, cr_t[2:1]};
  end
  assign run_nx = rstv[1] | ref_x | (run_q & ~miss3);
  assign inc_nx = ~(rv_c | ref_x | (adv & w3)) & ~rstv[1];
  assign cr0_nx = (rstv[1] | rv_c) ? 1'b1 : ref_x ? ~ge3 : up ? 1'b1 : dn ? cr_t[1] : cr_t[0];
  assign cr_nz = cr_t[0];
  // ---- return address stack (8 entries, speculative: pushed / popped when the fetch cuts a window at a hit of the branch target buffer) and the queue of predicted indirect targets (in program order, popped by the core)
  logic kq_ind, kq_ret, kq_call;                     // the kind of the hit that is cut now (kill_q is set): registered with it
  always_ff @(posedge clk) begin kq_ind <= sd_ki & ~rstv[1]; kq_ret <= sd_kr & ~rstv[1]; kq_call <= sd_kc & ~rstv[2]; end
  logic [30:0] rnext; always_ff @(posedge clk) rnext <= {pc2, bte2} + 31'd1;          // the return address of a call hit (the slot + 2, a halfword address)
  (* ramstyle = "MLAB, no_rw_check" *) logic [30:0] ras [0:7];
  logic [2:0] rsp, rsp2;
  wire r_push = kq_call, r_pop = kq_ret;      // (kq_* are the registered kind of the hit that sets kill_q: they imply it; a redirect in the same clock only pollutes the stack)
  always_ff @(posedge clk) begin
    if (r_push) ras[rsp] <= rnext;
    if (r_push) begin rsp <= rsp + 3'd1; rsp2 <= rsp2 + 3'd1; rtop <= rnext; end
    else if (r_pop) begin rsp <= rsp - 3'd1; rsp2 <= rsp2 - 3'd1; rtop <= ras[rsp2]; end
  end
  (* ramstyle = "MLAB, no_rw_check" *) logic [30:0] ptq [0:7];
  logic [2:0] wpt, rpt;
  wire q_push = kq_ind;
  always_ff @(posedge clk) begin
    if (q_push) ptq[wpt] <= mtg;
    if (rv_k) begin wpt <= 3'd0; rpt <= 3'd0; end       // (rv_k includes the reset)
    else begin if (q_push) wpt <= wpt + 3'd1; if (ptq_pop) rpt <= rpt + 3'd1; end
  end
  assign ptq_hd = ptq[rpt];
`ifdef BU2_EVT
  always @(posedge clk) if (kill_q) $display("KILLQ %0d ind=%b ret=%b call=%b mtg=%h rtop=%h rnext=%h wpt=%0d rpt=%0d", cyi, kq_ind, kq_ret, kq_call, {mtg,1'b0}, {rtop,1'b0}, {rnext,1'b0}, wpt, rpt);
`endif
  // ---- the window address of the miss / of the soft refetch: its own block with registered state flags (st_run_q / st_chk_q mirror the state register)
  logic st_run_q, st_chk_q;
  always_ff @(posedge clk) begin
    st_run_q <= rstv[2] | (st == S_REF) | ((st == S_RUN) & ~miss3);
    st_chk_q <= ~rstv[2] & (((st == S_FILL) & rd_valid & rd_last) | ((st == S_CHK) & rv_c));
    if (st_run_q) begin
      if (kill_q) begin maddr <= mtg[30:2]; mss <= mtg[1:0]; end                       // (the target of the branch target buffer, one clock behind the hit: the entry of that window, registered)
      else if (~(sw | soft_q)) begin maddr <= pc2; mss <= ss2; end                       // (loaded every clock: the value of the clock of the miss stays when the state leaves S_RUN)
    end else if (st_chk_q & ~rv_c & rpend) begin maddr <= raddr; mss <= rss; end
  end
  // ---- miss / fill FSM
  logic [1:0] beat;
  assign rd_req  = (st == S_REQ);
  assign rd_addr = {maddr[25:2], 5'd0};
  wire [ISETB-1:0] mix = maddr[ISETB+1:2];
  assign wd_v = (st == S_FILL) & rd_valid;
  assign wd_a = {mix, beat};
  assign wd_d = rd_data;
  always_ff @(posedge clk) begin wdq_v <= wd_v & ~rstv[2]; wdq_a <= wd_a; wdq_d <= rd_data; end        // (the beat is written one clock later, together with the tag: the bus data goes to registers first)
  // the sweep after an epoch flip: invalid tags are written at every index (a fill's tag write has priority; a sweep write that meets a fill write at the same clock cannot happen: the sweep waits for S_FILL to end)
  logic ep_f, sw_act, nf_q; logic [ISETB-1:0] sw_a; wire sw_en = sw_act & nf_q;
  always_ff @(posedge clk) begin
    nf_q <= (st != S_FILL) & ~rstv[2];
    if (st == S_RUN) ep_f <= ep_i;                                                      // (the epoch of a line fill is the one of the clock the fill started)
    if (rstv[3]) begin sw_act <= 1'b0; sw_a <= '0; end
    else if (ic_flip) begin sw_act <= 1'b1; sw_a <= '0; end
    else if (sw_en) begin sw_a <= sw_a + 1'b1; if (&sw_a) sw_act <= 1'b0; end
  end
  assign isw_busy = sw_act | ic_flip;
  // ---- store snoop (docs/soc-cpu200.md 4.1): a line filled by the run-ahead of the fetch (the fall-through of a loop, before the branch target buffer knows the loop) holds the RAM as it was; the code that is
  //      stored there later (a boot ROM copying itself to RAM, a loader) is never fetched from the RAM then. The SH-4 fetches no line that far ahead of the pc, so software does not invalidate. Every write that leaves
  //      the wrapper reads the tag copy `tq2` (address = registers of the wrapper, 2 clocks), compares (3 clocks after the write), and a hit writes an invalid tag (a pending register, the tag write port when free).
  //      A fill in flight (or whose tag lands in the next clocks) for the stored line is made invalid too (`fdirty`, and the pending invalidation behind it).
  logic        inv_v; logic [ISETB-1:0] inv_a; logic fdirty;
  generate if (SNOOP) begin : g_snoop
    logic [TW-1:0] tq2;
    bu2_ram #(.AW(ISETB), .DW(TW), .OREG(1)) u_t2 (.clk, .we(wt_v), .wa(wt_a), .wd(wt_d), .ra(sn_a[ISETB-1:0]), .q(tq2));
    logic        sv1, sv2; logic [ISETB-1:0] si1, si2; logic [TW-3:0] stg1, stg2; logic wtq1, wtq2;
    always_ff @(posedge clk) begin
      sv1 <= sn_v & ~rstv[3]; sv2 <= sv1 & ~rstv[3]; si1 <= sn_a[ISETB-1:0]; si2 <= si1; stg1 <= sn_a[23:ISETB]; stg2 <= stg1;
      wtq1 <= wt_v; wtq2 <= wtq1;
    end
    wire fbusy = (st != S_RUN) | wt_v | wtq1 | wtq2;                                          // a fill is running or its tag is not yet readable
    wire hit_t = sv2 & tq2[TW-2] & (tq2[TW-1] == ep_i) & (tq2[TW-3:0] == stg2);
    logic hfe, hfe2; always_ff @(posedge clk) begin hfe <= (si1 == maddr[ISETB+1:2]); hfe2 <= (stg1 == maddr[25:ISETB+2]); end    // (two registers, one per half of the compare: no AND behind a 24-bit compare)   // (the line of the fill in flight: compared one stage earlier, registered; maddr is stable during a fill)
    wire hit_f = sv2 & fbusy & hfe & hfe2;
    wire inv_go = inv_v & ~(wd_v & rd_last) & ~sw_en;
    assign inv_go_w = inv_go;
    always_ff @(posedge clk) begin
      if (rstv[3]) begin inv_v <= 1'b0; fdirty <= 1'b0; end
      else begin
        if (hit_t | hit_f) begin inv_v <= 1'b1; inv_a <= si2; end else if (inv_go) inv_v <= 1'b0;
        if (st == S_RUN) fdirty <= 1'b0; else if (hit_f) fdirty <= 1'b1;
      end
    end
  end else begin : g_nosnoop
    assign inv_go_w = 1'b0;
    always_comb begin inv_v = 1'b0; inv_a = '0; fdirty = 1'b0; end
  end endgenerate
  // the tag RAM write port in registers next to the RAM (a mux in front of the M10K address pins was the worst path of the fits: kill_q -> maddr -> wt_a): the tag is written one clock behind the last beat
  always_ff @(posedge clk) begin
    wt_v <= ((wd_v & rd_last) | sw_en | inv_go_w) & ~rstv[3];
    wt_a <= inv_go_w ? inv_a : nf_q ? sw_a : mix;
    wt_d <= (inv_go_w | nf_q) ? {TW{1'b0}} : {ep_f, ~fdirty, maddr[25:ISETB+2]};
  end
  always_ff @(posedge clk) begin
    if (rstv[3]) begin st <= S_RUN; run_q <= 1'b1; ref_q <= 1'b0; rpend <= 1'b0; beat <= 2'd0; soft_q <= 1'b0; kill_q <= 1'b0; sw <= 1'b0; refx_q <= 1'b0; end
    else begin
      kill_q <= sd_kq;
      refx_q <= ((st == S_CHK) & ~rv_c) | ((kill_q | sw) & ~(&sv) & ~rv_k);
      soft_q <= (kill_q | sw) & ~(&sv) & ~rv_k;                                           // (launch the target window when the FIFO has a free slot for it: the window itself is counted in sv by now)
      sw <= (kill_q | sw) & (&sv) & ~rv_k;
      if (rv_c && !(run_q | ref_q)) begin raddr <= redir_pc[31:3]; rss <= redir_pc[2:1]; rpend <= 1'b1; end
      case (st)
        S_RUN: begin
          if (miss3) begin st <= S_REQ; run_q <= 1'b0; rpend <= 1'b0; end
        end
        S_REQ: if (rd_ready) begin st <= S_FILL; beat <= 2'd0; end
        S_FILL: if (rd_valid) begin
          beat <= beat + 2'd1;
          if (rd_last) st <= S_CHK;
        end
        S_CHK: if (!rv_c) begin
          rpend <= 1'b0; st <= S_REF; ref_q <= 1'b1;
        end
        S_REF: begin st <= S_RUN; run_q <= 1'b1; ref_q <= 1'b0; end
        default: st <= S_RUN;
      endcase
    end
  end
endmodule
