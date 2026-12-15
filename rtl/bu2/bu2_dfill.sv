// Data cache line fill of the incremental 200 MHz SH-4 (write-through, no write allocate: only loads fill): on a miss (`miss_q`: a register, the load that missed is replayed by the core) the
// line is read from the bus (8 words in order) into a line buffer (one enable per word, a one-hot ring selects the word), and written into the arrays through a register
// (`wd_q`) in the clocks the store port is free; the tag is invalidated before the first word is written and set valid after the last one, unless a store hit the line meanwhile
// (then the line stays invalid and the next access fills it again). The state is one-hot (one register per state: no decode in front of the enables).
module bu2_dfill (
  input  logic        clk, rst,
  input  logic        miss_q, miss_inv, miss_uc, input logic [31:0] miss_addr,   // miss_inv: not a line fill, only the invalidation of the tag of the index (OCBI / OCBP); 
         // a load missed (registers: its address; only the line matters)
  input  logic        st_v, input logic [31:0] st_addr,           // the stores that go to memory (dirty check)
  input  logic        wb_empty,                                   // the write buffer is empty (a line is read only after the stores in front of it have been written)
  input  logic        store_busy_nx,                              // the array write port will be used by a store of the core in the next clock (a register: any store in M4)
  output logic        dd_req, dd_single, uc_done, tok_clr, output logic [11:0] uc_i, output logic [31:0] dd_addr, input logic dd_ready, dd_valid, input logic [31:0] dd_data, input logic dd_last,
  output logic        f_dwe, output logic [3:0] f_dwe_c, output logic [11:0] f_dwa, output logic [31:0] f_dwd,
  output logic        f_twe, output logic [8:0] f_twa, output logic [16:0] f_twd,
  input  logic        ep_in,                                      // the epoch of the data cache (latched when a request is accepted: a line fill that started before a flip gets the old epoch)
  input  logic        ext_v, ext_all, input logic [8:0] ext_idx, output logic ext_ack,   // an invalidate request from outside (address array store, CCR.OCI, oc_inv): one index or all 512 lines, held until ext_ack
  output logic        busy,
  // hit under fill / hold (docs/soc-cpu200.md 12): the words of a cached line fill go into the array as they arrive; a load whose word is in the array hits before the tag is valid
  output logic        fl_act, output logic [23:0] fl_line, output logic [3:0] fl_nv,   // a cached fill is running and no store has touched its line; its line address {tag, index}; the number of words in the array (3 clocks late: readable by a load in M2)
  input  logic        fl_dirty,                                   // a store to a word of the line under fill that the fill has not written yet (seen in the data cache's M2): the tag must not become valid
  input  logic        fl_ast,                                     // a store through the uncached alias to the line under fill: the write buffer holds until the line has been read
  output logic        wr_hold,
  output logic        fl_bsy,                                     // a cached line fill is running
  output logic        h_acc, output logic [2:0] h_kw, output logic [3:0] h_sent          // a cached fill was accepted (pulse); the word of the load that missed; the number of words handed to the array write register
);
  localparam int I = 0, Q = 1, F = 2, V = 3, V2 = 4, W = 5, S1 = 6, S2 = 7, T = 8, W1 = 9, W2 = 10, W3 = 11, W4 = 12, W5 = 13, SW = 14;
  logic [14:0] s;                                                  // one-hot state: idle, request, fill, invalidate (2), write words, set (2), tag, watch (5)
  logic [2:0] wp, rp; logic [8:0] lidx; logic [14:0] ltag; logic [3:0] sent; logic dirty;
  logic cf_r, av_nz, ep_ok; logic [3:0] av, nwr, nv1, nv2, rcv;                 // cf_r: a cached line fill; av: words received and not yet handed to the write register
  logic [31:0] wd_q; logic [11:0] wa_q; logic wv_q;
  logic st_eq_hi, st_eq_lo, st_v1, st_hit_line;                    // the dirty compare in two registered steps
  assign busy = ~s[I]; always_ff @(posedge clk) fl_bsy <= cf_r & ~s[I];      // (a register: one clock late is harmless, a store of that moment is behind the miss that started the fill and is refetched)
  logic ahold; always_ff @(posedge clk) ahold <= (ahold | fl_ast) & (s[F] | s[Q]) & ~rst; assign wr_hold = ahold;
  wire ext_acc = s[I] & ext_v & ~miss_q; assign ext_ack = ext_acc;
  wire cf_acc = s[I] & miss_q & ~miss_inv & ~miss_uc;                   // a cached line fill is accepted: the old tag is invalidated first (V, V2), then the request goes out
  wire uc_acc = s[I] & miss_q & ~miss_inv & miss_uc;      // an uncached read is accepted: the front end holds the replayed load until the token is up (an FPU window read: the replay found no token and took another 24 clocks)
  assign h_acc = cf_acc | uc_acc;   assign h_kw = miss_addr[4:2]; assign h_sent = ucc[3] ? {s[W1] | s[W2] | s[W3] | s[W4] | s[W5], 3'b000} : rcv; assign fl_line = {ltag, lidx}; assign fl_nv = nv2; logic sw_last; always_ff @(posedge clk) sw_last <= s[SW] & (lidx == 9'd510) & ~rst;      // (the last index of the sweep, a register: true in the clock lidx is 511)
  (* dont_merge, preserve *) logic [3:0] ucc;                  // copies of uc_r (one per user: the state logic, the write enable, the tag data, the hold output)
  logic inv_r, uc_r, ep_r; logic [2:0] uw; logic [2:0] ltop; wire ocb_acc = s[I] & miss_q & miss_inv;
  // uncached load (P2 / P4): ONE word is read from the bus (dd_single, the address keeps bits 31:29 and the word) into the line buffer position of its word, all eight words are written into the array at the
  // index of the load (the others are junk: the tag stays invalid), and the token (uc_done) is raised in the watch state W1, when a load that reads the array sees the new content; the load replays and passes.
  assign dd_single = uc_r; assign uc_i = {lidx, uw}; assign uc_done = s[W1] & ucc[0]; assign tok_clr = s[I] & (miss_q | ext_v);
  assign dd_req = s[Q] & wb_empty;
  assign dd_addr = {uc_r ? ltop : 3'b000, ltag, lidx, uc_r ? uw : 3'd0, 2'b00};
  logic fwq; (* dont_merge, preserve *) logic [3:0] fwc; assign f_dwe = fwq; assign f_dwe_c = fwc;                                   // (a register: the clock in which a word is written into the array; fan-out of the write multiplexers of the four lanes)
  assign f_dwa = wa_q; assign f_dwd = wd_q;
  wire  watch = s[W1] | s[W2] | s[W3] | s[W4] | s[W5];
  assign f_twe = s[V] | s[SW] | s[T] | (watch & st_hit_line);              // (watch: a store whose tag read came before the tag was set valid and that reached the write path after the dirty check: the line is invalidated again)
  assign f_twa = lidx;
  assign f_twd = (s[T] | (s[V] & ucc[1])) ? {ep_r, ~dirty & ~ucc[1] & ~fl_dirty & ~st_hit_line, ltag} : 17'd0;      // (an uncached read: the tag {invalid, tag} of its index, written at V: the token's hit compare wants the tag bits; T is skipped)
  wire  accept = ~wv_q | f_dwe;                                    // the write register is free (or is written now)
  wire  wgo = accept & ~sent[3] & (ucc[2] | av_nz);                  // a word is handed to the write register (a cached fill: when one has arrived)
  // the bus data in two registered steps (the enables of the line buffer words come from registers)
  logic dv_q, dl_q; logic [31:0] dr_q, dr2; logic fv2, fl2;
  always_ff @(posedge clk) begin dv_q <= dd_valid; dl_q <= dd_last; dr_q <= dd_data; fv2 <= dv_q & s[F]; fl2 <= dv_q & dl_q & s[F]; dr2 <= dr_q; end
  // the line buffer: eight words, an MLAB (two 16-bit slices; 256 flops and an 8:1 multiplexer before): written at wp when fv2, read asynchronously at rp
  logic [31:0] rd;
  bu2_mlab8 #(.W(16)) lw_lo (.clk, .we(fv2), .wa(wp), .wd(dr2[15:0]), .ra(rp), .rd(rd[15:0]));
  bu2_mlab8 #(.W(16)) lw_hi (.clk, .we(fv2), .wa(wp), .wd(dr2[31:16]), .ra(rp), .rd(rd[31:16]));
  always_ff @(posedge clk) begin st_eq_hi <= (st_addr[28:14] == ltag); st_eq_lo <= (st_addr[13:5] == lidx); st_v1 <= st_v; end
  always_ff @(posedge clk) st_hit_line <= fl_dirty;
  wire wv_d = s[W] ? (wgo ? 1'b1 : (f_dwe ? 1'b0 : wv_q)) : wv_q;               // (the next value of wv_q)
  (* keep *) wire [4:0] fw_d;                                      // one private cone per copy of the fill write enable
  genvar kq; generate for (kq = 0; kq < 5; kq++) begin : g_fwd
    assign fw_d[kq] = (s[W] ? (wgo ? 1'b1 : (f_dwe ? 1'b0 : wv_q)) : wv_q) & ~store_busy_nx;
  end endgenerate
  wire go_req = s[Q] & dd_ready & wb_empty, wr_done = s[W] & sent[3] & accept;
  wire [3:0] av_n = av + {3'b0, fv2} - {3'b0, s[W] & wgo};
  // control: only the state, the write valid and the dirty flag are reset; the data path registers (index, tag, word selects, counters, write register) are not
  always_ff @(posedge clk) begin
    if (rst) begin s <= 15'd1; wv_q <= 1'b0; dirty <= 1'b0; fwq <= 1'b0; fwc <= 4'b0; end
    else begin
      if (~s[I] && st_hit_line) dirty <= 1'b1;
      if (s[I]) dirty <= 1'b0;
      s[I]  <= (s[I] & ~miss_q & ~ext_v) | (s[V2] & inv_r) | (s[SW] & sw_last) | (s[W1] & st_hit_line) | (s[W2] & st_hit_line) | (s[W3] & st_hit_line) | (s[W4] & st_hit_line) | s[W5];
      s[Q]  <= (s[I] & miss_q & ~miss_inv) | (s[Q] & ~(dd_ready & wb_empty));       // (a cached fill: the old tag is invalidated (V, V2) while the request is on its way; the first word arrives many clocks later)
      s[F]  <= go_req | (s[F] & ~fl2);
      s[V]  <= uc_acc | ocb_acc | (ext_acc & ~ext_all) | cf_acc;               // (an uncached read invalidates the tag of its index at once, beside the request, like a cached fill)
      s[SW] <= (ext_acc & ext_all) | (s[SW] & ~sw_last);
      s[V2] <= s[V];                                               // (a store that read the old tag may still write the array two clocks later: the first fill word waits for it)
      s[W]  <= (s[V2] & ~inv_r & ~cf_r & ~ucc[0]) | (s[F] & fl2 & ucc[0]) | (go_req & cf_r) | (s[W] & ~(sent[3] & accept));
      s[S1] <= wr_done & ~ucc[0];
      s[S2] <= s[S1];                                              // (one clock for the dirty compare of a store of the last moment)
      s[T]  <= s[S2];
      s[W1] <= s[T] | (wr_done & ucc[0]);                              // (an uncached read writes ONE word into the array (its own): no tag compare, no tag write: the token comes 10 clocks sooner)
      s[W2] <= s[W1] & ~st_hit_line; s[W3] <= s[W2] & ~st_hit_line; s[W4] <= s[W3] & ~st_hit_line; s[W5] <= s[W4] & ~st_hit_line;
      if (s[W]) begin
        if (f_dwe) wv_q <= 1'b0;
        if (wgo) wv_q <= 1'b1;
      end
      fwq <= fw_d[4]; fwc <= fw_d[3:0];
    end
  end
  // the request registers follow the miss registers in every idle clock (the clock in which the request is accepted is the last one: no enable from the miss: the loads of this block must not
  // wait for the decision of the load that missed), the counters are cleared in idle; in the other states they count
  always_ff @(posedge clk) begin
    if (s[I]) begin
      ep_r <= ep_in;
      inv_r <= miss_inv; uc_r <= miss_uc; ucc <= {4{miss_uc}}; uw <= miss_addr[4:2]; ltop <= miss_addr[31:29]; lidx <= miss_addr[13:5]; ltag <= miss_addr[28:14]; wp <= miss_uc ? miss_addr[4:2] : 3'd0;
      rp <= miss_uc ? miss_addr[4:2] : 3'd0; sent <= miss_uc ? 4'd7 : 4'd0; rcv <= 4'd0; av <= 4'd0; av_nz <= 1'b0; nwr <= 4'd0; nv1 <= 4'd0; nv2 <= 4'd0; cf_r <= ~miss_inv & ~miss_uc;
      if (ext_acc) begin inv_r <= 1'b1; uc_r <= 1'b0; ucc <= 4'b0; lidx <= ext_all ? 9'd0 : ext_idx; cf_r <= 1'b0; end
    end else begin
      if (s[SW]) lidx <= lidx + 9'd1;
      if (fv2) begin wp <= wp + 3'd1; rcv <= rcv + 4'd1; end
      if (s[W] && wgo) begin rp <= rp + 3'd1; sent <= sent + 4'd1; end
      av <= av_n; av_nz <= (av_n != 4'd0);
      if (fwq & s[W]) nwr <= nwr + 4'd1;
      nv1 <= nwr; nv2 <= nv1;
    end
    if (s[W] && wgo) begin wd_q <= rd; wa_q <= {lidx, ucc[1] ? uw : sent[2:0]}; end
    ep_ok <= (ep_in == ep_r);
    fl_act <= cf_r & ~s[I] & ~dirty & ~st_hit_line & ep_ok;
  end
`ifdef BU2_TOPDBG
  integer cyc = 0; always @(posedge clk) begin cyc <= cyc + 1; if (f_twe) $display("TAGW %0d idx %0d d %04x s=%b", cyc, f_twa, f_twd, s); end
`endif
endmodule
