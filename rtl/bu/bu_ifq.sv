// Fetch front end of the bottom-up 200 MHz SH-4 (step 1, with its surroundings): PC / next-PC mux, direct-mapped I-cache (M10K tags + data, 2 clocks),
// a 2-window FIFO with credit flow control (no stall reaches the PC), the halfword register `dq_*` the decoder takes from, and the miss / fill FSM.
//   C0  npc = redirect ? target : refetch ? missed window : go ? pc + 8 : pc          -> pc_q and the RAM address registers
//   C1  RAM array read (address register -> output register of the M10K)
//   C2  tag compare, the window is written into the FIFO slot (data unconditionally, the valid bit by the hit)
//   C3  dq_ir <= halfword select of the head slot
// Not here (added with the core): uncached fetch (P2), ICE, ICI, address errors.
module bu_ifq #(
  parameter int ISETB = 8                       // 2^ISETB lines of 32 bytes
) (
  input  logic        clk,
  input  logic        rst,
  input  logic        redir_v,                  // a registered redirect: everything fetched so far is dropped
  input  logic [31:0] redir_pc,
  output logic        dq_v,
  output logic [15:0] dq_ir,
  output logic [31:0] dq_pc,
  input  logic        dq_pop,                   // the consumer takes dq_* this clock (from a register)
  output logic        rd_req,
  output logic [28:0] rd_addr,
  input  logic        rd_ready,
  input  logic        rd_valid,
  input  logic [63:0] rd_data,
  input  logic        rd_last
);
  localparam int TW = 28 - ISETB - 5 + 2;       // tag bits + valid
  typedef enum logic [2:0] {S_RUN, S_REQ, S_FILL, S_CHK, S_REF} st_t;
  st_t st;
  logic        run_q, ref_q;                    // state flags as registers
  logic        rpend;                           // a redirect arrived while a fill was running: its window is fetched after the fill
  logic [28:0] raddr; logic [1:0] rh;
  // ---- C0
  localparam int LW = ISETB + 2;                // the low part of the window address: the data RAM index, incremented on its own; the high part only changes on a wrap
  logic [28:0] pc_q, npc, maddr;
  logic        cr_nz, hi_ok, adv;
  logic        go;
  assign go  = run_q & cr_nz;
  wire         lo1 = &pc_q[LW-1:0];
  assign adv = go & ~(lo1 & ~hi_ok);            // (a wrap with the high part's +1 not ready yet waits one clock)
  logic [28-LW:0] hi_inc;
  wire  [LW-1:0]  lo_inc = pc_q[LW-1:0] + 1'b1;
  wire  [28:0] inc = {lo1 ? hi_inc : pc_q[28:LW], lo_inc};
  always_comb npc = rst ? 29'h14000000 : redir_v ? redir_pc[31:3] : ref_q ? maddr : adv ? inc : pc_q;
  always_ff @(posedge clk) begin
    if (rst) pc_q <= 29'h14000000; else pc_q <= npc;
    hi_inc <= pc_q[28:LW] + 1'b1;
    hi_ok  <= ~(redir_v | ref_q | (adv & lo1)) & ~rst;
  end
  logic [63:0] dq_data; logic [TW-1:0] tq;
  logic        wd_v, wt_v; logic [ISETB+1:0] wd_a; logic [ISETB-1:0] wt_a; logic [TW-1:0] wt_d; logic [63:0] wd_d;
  bu_ram #(.AW(ISETB+2), .DW(64), .OREG(1)) u_d (.clk, .we(wd_v), .wa(wd_a), .wd(wd_d), .ra(npc[ISETB+1:0]), .q(dq_data));
  bu_ram #(.AW(ISETB),   .DW(TW), .OREG(1)) u_t (.clk, .we(wt_v), .wa(wt_a), .wd(wt_d), .ra(npc[ISETB+1:2]), .q(tq));
  // valid / halfword / first flags with the window address
  logic        fv0, fv1, ffst0, ffst1, mfirst;
  logic [1:0]  fh0, fh1, mh;
  logic [28:0] pc1;
  logic        miss2;
  always_ff @(posedge clk) begin
    if (rst) begin fv0 <= 1'b1; fv1 <= 1'b0; end
    else begin
      fv0 <= (redir_v & (run_q | ref_q)) | ((ref_q | adv) & ~miss2);     // (a redirect during a fill only leaves its target behind: rpend)
      fv1 <= fv0 & ~redir_v & ~miss2;
    end
    fh0 <= rst ? 2'd0 : redir_v ? redir_pc[2:1] : ref_q ? mh : 2'd0;
    ffst0 <= rst | redir_v | (ref_q & mfirst);
    pc1 <= pc_q; fh1 <= fh0; ffst1 <= ffst0;
  end
  // ---- C2: compare, FIFO write
  wire hit = tq[TW-1] & (tq[TW-2:0] == pc1[25:ISETB+2]);
  assign miss2 = fv1 & ~hit & ~redir_v;
  (* ramstyle = "logic" *) logic [63:0] sd [0:1]; (* ramstyle = "logic" *) logic [28:0] sp [0:1]; logic [1:0] sv; logic wp, rp; logic [1:0] h;
  logic        wr, ld, popw;
  assign wr = fv1 & hit & ~redir_v;
  always_ff @(posedge clk) begin
    if (fv1) begin sd[wp] <= dq_data; sp[wp] <= pc1; end
  end
  // ---- C3: halfword register
  wire hv = sv[rp];
  assign ld   = (~dq_v | dq_pop) & hv & ~redir_v;
  assign popw = ld & (h == 2'd3);
  wire [63:0] hd = sd[rp];
  always_ff @(posedge clk) begin
    if (rst | redir_v) begin sv <= 2'b00; wp <= 1'b0; rp <= 1'b0; h <= 2'd0; dq_v <= 1'b0; end
    else begin
      if (wr) begin
        sv[wp] <= 1'b1; wp <= ~wp;
        if (ffst1) begin rp <= wp; h <= fh1; end
      end
      if (ld) begin
        h <= h + 2'd1;
        if (h == 2'd3) begin sv[rp] <= 1'b0; rp <= ~rp; end
      end
      if (ld) dq_v <= 1'b1; else if (dq_pop) dq_v <= 1'b0;
    end
    if (ld) begin dq_ir <= hd[16*h +: 16]; dq_pc <= {sp[rp], h, 1'b0}; end
  end
  // ---- credits: windows that may still be fetched = 2 - (slots in use + windows in flight)
  logic [1:0] cr;
  wire  [1:0] n_slots = {1'b0, sv[0]} + {1'b0, sv[1]};
  always_ff @(posedge clk) begin
    if (rst) begin cr <= 2'd1; cr_nz <= 1'b1; end
    else if (redir_v) begin cr <= 2'd1; cr_nz <= 1'b1; end                                 // (the redirect's own window uses one)
    else if (ref_q) begin cr <= 2'd1 - n_slots + {1'b0, popw}; cr_nz <= ((2'd1 - n_slots + {1'b0, popw}) != 2'd0); end
    else begin
      cr    <= cr - {1'b0, adv} + {1'b0, popw};
      cr_nz <= ((cr - {1'b0, adv} + {1'b0, popw}) != 2'd0);
    end
  end
  // ---- miss / fill FSM
  logic [1:0] beat;
  assign rd_req  = (st == S_REQ);
  assign rd_addr = {maddr[25:2], 5'd0};
  wire [ISETB-1:0] mix = maddr[ISETB+1:2];
  assign wd_v = (st == S_FILL) & rd_valid;
  assign wd_a = {mix, beat};
  assign wd_d = rd_data;
  assign wt_v = wd_v & rd_last;
  assign wt_a = mix;
  assign wt_d = {1'b1, maddr[25:ISETB+2]};
  always_ff @(posedge clk) begin
    if (rst) begin st <= S_RUN; run_q <= 1'b1; ref_q <= 1'b0; rpend <= 1'b0; beat <= 2'd0; end
    else begin
      if (redir_v && !(run_q | ref_q)) begin raddr <= redir_pc[31:3]; rh <= redir_pc[2:1]; rpend <= 1'b1; end
      case (st)
        S_RUN: if (miss2) begin st <= S_REQ; run_q <= 1'b0; maddr <= pc1; mh <= fh1; mfirst <= ffst1; rpend <= 1'b0; end
        S_REQ: if (rd_ready) begin st <= S_FILL; beat <= 2'd0; end
        S_FILL: if (rd_valid) begin
          beat <= beat + 2'd1;
          if (rd_last) st <= S_CHK;
        end
        S_CHK: if (!redir_v) begin
          if (rpend) begin maddr <= raddr; mh <= rh; mfirst <= 1'b1; end
          rpend <= 1'b0; st <= S_REF; ref_q <= 1'b1;
        end
        S_REF: begin st <= S_RUN; run_q <= 1'b1; ref_q <= 1'b0; end
        default: st <= S_RUN;
      endcase
    end
  end
endmodule
