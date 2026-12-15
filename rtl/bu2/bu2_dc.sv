// Data cache of the incremental 200 MHz SH-4, slice D1: 16 KiB direct mapped (512 lines of 32 bytes), M10K data (4 byte lanes of 4096 x 8) and tags (512 x 16),
// write-through, no write allocate (loads allocate on a miss: the fill port; a store only updates a line it hits; every store also goes to the write path of the core).
//   RR  : the 14-bit index sum is formed behind the register file read and registered (5 copies: one per byte lane and one for the tags, each next to the RAM blocks it drives)
//   X   : the index registers drive the RAM address pins (the M10K address registers capture them at the end of X)
//   M1  : array read inside the M10K (address register -> output register); the byte / half select of the load and the store byte enables are registered at its end
//   M2  : tag compare (2 LUT levels) -> hit_q; the aligned load word (2 levels from the RAM output registers with one-hot selects) merges with the ALU result `m2_r`
//         into `m3_nx`, the value of the register in front of the register file write (M3); a store hit writes the array at the end of M3
module bu2_dcbyte (                   // 4096 x 8, one byte lane of the data array (the array at module scope)
  input  logic        clk,
  input  logic        we, input logic [11:0] wa, input logic [7:0] wd,
  input  logic [11:0] ra,
  output logic [7:0]  q
);
  (* ramstyle = "M10K, no_rw_check" *) logic [7:0] m [0:4095];
  logic [7:0] q0;
  always_ff @(posedge clk) begin
    if (we) m[wa] <= wd;
    q0 <= m[ra];
    q  <= q0;
  end
endmodule

module bu2_dctag (                    // 512 x 17: {epoch, valid, tag[14:0]}
  input  logic        clk,
  input  logic        we, input logic [8:0] wa, input logic [16:0] wd,
  input  logic [8:0]  ra,
  output logic [16:0] q
);
  (* ramstyle = "M10K, no_rw_check" *) logic [16:0] m [0:511];
  logic [16:0] q0;
  always_ff @(posedge clk) begin
    if (we) m[wa] <= wd;
    q0 <= m[ra];
    q  <= q0;
  end
endmodule

module bu2_dc (
  input  logic        clk, rst,
  input  logic        md,                        // SR.MD (user mode accesses to P1-P4 are address errors)
  output logic        ae_r, ae_w,                // the load / store in M1 has an address error (misaligned, or a user mode access above 0x7FFFFFFF outside the store queues)
  input  logic        fv4,                       // a faulting micro-op is in M4: its store does not write the array
  input  logic        wb_full,                   // the store of M4 cannot be accepted (write buffer full, or the coprocessor's command FIFO is not ready for a command): it is replayed (no array write)
  input  logic        sq,                        // squash: the micro-ops behind a load that missed are cancelled
  input  logic        ep_d,                      // the current epoch of the data cache (a line whose epoch differs is invalid: CCR.OCI flips it)
  input  logic        sw_busy,                   // a sweep of the stale lines is pending or running (a second flip waits)
  output logic        m2_ccrx, m3_oci, m4_oci,   // the store in M2 writes CCR with OCI / ICI (serializes); the micro-op in M3 / M4 flips the data cache epoch
  output logic        m3_ici, m4_ici,
  input  logic        uc_done, tok_clr, input logic [11:0] uc_i,   // uncached loads: the fill FSM has read the word and written it into the array at {index, word} = uc_i (token set); any request it accepts clears the token
  input  logic        x_fpk, x_fpl,              // the micro-op in X is an FP command store (FOP, LDS ...,FPUL / FPSCR: leaves through the command port, not the write buffer) / an FMOV load (LDFP: the loaded word goes to the coprocessor)
  input  logic        x_fps, input logic [7:0] m3_t8,   // x_fps: the micro-op in X is an FP store (STFP: size 3 + cop: the write buffer entry carries {1, m3_t8}, the wrapper replaces it by the register's value; a valid line of its index is invalidated)
  input  logic        x_ld, x_st, x_cop,         // the micro-op in X; x_cop: a cache maintenance micro-op (OCBI / OCBP: a store that writes nothing, it invalidates the line of its address)
  input  logic [4:0][13:0] x_ia, x_ib,           // copies of the low 14 bits of its operands (address = a + b), one pair per RAM lane / tags
  input  logic [31:0] x_wdata,                   // the store data
  input  logic [1:0]  x_size,
  input  logic [31:0] m1_addr_in,                // the full address (the adder's result register of M1, from the caller)
  input  logic [31:0] mul_lo, mul_hi, input logic [1:0] mul_sl, mul_sh,   // the multiplier (valid in M3 of the micro-ops that take them)
  input  logic [31:0] m3_r,                      // the result register of M3 (everything that is not a load)
  output logic [31:0] m4_nx, input logic [13:0] m3_ri, input logic [31:0] m3_rB, output logic [31:0] m4_nxB, output logic [13:0] m4_nxi, output logic fill8_r, fill16_r,   // sign fill of the load in M4: bit 31:8 (byte) / 31:16 (half) = sx_sgn when set                     // the value for the register in front of the register file write (M4): the aligned load word when M3 holds a load, else m3_r
  // line fill (from the bus side, ideal here): data words, then the tag with the valid bit
  input  logic        f_dwe, input logic [3:0] f_dwe_c, input logic [11:0] f_dwa, input logic [31:0] f_dwd,
  input  logic        f_twe, input logic [8:0] f_twa, input logic [16:0] f_twd,
  output logic        m3_miss, output logic [2:0] m3_missc,   // (copies for the squash registers, the register file write gating and the fill FSM)
                   // the load in M4 missed (two registers)
  output logic        hit_o, output logic [1:0] ldc_o,      // the tag compare result (M4) and the load flags (two copies): the caller forms the miss / the register file write cancel with its own terms
  output logic        m4_hw,                     // the load in M4 is a halfword
  output logic        m4_ldmiss,                 // = m3_miss (for the register file write gating)
  output logic        m4_st_busy, m4_st_o, output logic [31:0] m4_wd_o,                // a store hit writes the array this clock (the fill waits)
  output logic [31:0] m4_addr_o,                 // the address of the access that was in M3
  input  logic        irq_ok,                    // an interrupt can be taken (SLEEP passes)
  output logic        st_v, st_cop, oc_ev, ev2, slp, m4_sl, m4_uc, output logic m1_st_o,
  output logic [31:0] st_addr, st_data, output logic [1:0] st_size,      // the store for the write path (write buffer): always, hit or not
  output logic        st_cmd, st_nowb, st_ldf, output logic [15:0] st_ir,   // the command port: the micro-op of M4 is a command (FOP / LDFP / STFP's command), without a write buffer entry (st_nowb), an LDFP (its data is the loaded word: valid when it hit); st_ir: the opcode of the command
  output logic        m3_cmdonly, m3_cmd,        // the micro-op of M3 will leave through the command port only / also through it
  input  logic        fl_act, fl_busy, input logic [23:0] fl_line, input logic [3:0] fl_nv,   // fl_busy: a cached line fill is running   // hit under fill: a cached line fill is running (its line address {tag, index}), fl_nv words of it are in the array
  output logic        fh_o, fl_dirty, fl_ast                       // the load in M4 hit a word of the line under fill (it is not a miss)
);
  // ---- X: the RAM index (bits 13:2) from small adders next to the RAM blocks they drive (4 lanes + tags), registered at the end of X
  (* dont_merge, preserve *) logic [4:0][13:0] ix;
  (* keep *) wire [4:0][13:0] ix_d;       // one adder per copy (an adder shared by two copies would leave one register on the slow asdata input)
  assign ix_d[0] = x_ia[0] + x_ib[0]; assign ix_d[1] = x_ib[1] + x_ia[1]; assign ix_d[2] = x_ia[2] + x_ib[2]; assign ix_d[3] = x_ib[3] + x_ia[3]; assign ix_d[4] = x_ia[4] + x_ib[4];
  always_ff @(posedge clk) for (int k = 0; k < 5; k++) ix[k] <= ix_d[k];
  logic m1_cop, m2_cop, m3_cop, m1_fps, m2_fps, m3_fps, m1_fpk, m2_fpk, m3_fpk, m1_fpl, m2_fpl, m3_fpl; logic m1_ld, m1_st, m2_ld, m2_st, m3_ld, m3_st, m4_ld, m4_st, m4_hit; logic [31:0] m2_addr, m3_addr, m4_addr, m1_wd, m2_wd, m3_wd, m4_wd; logic [1:0] m1_sz, m2_sz, m3_sz, m4_sz;
  // select flags of the load, registered at the end of M2 (computed from the address bits and the size)
  logic [31:0] dq; logic [16:0] tq;
  // the tag compare in two registered steps: M3: six partial equalities (each 6 LUT inputs: valid + 2 / 3 / 3 / 3 / 3 / 1 bit pairs) -> hp (registers), M4: hit = AND of the six (one LUT)
  wire [14:0] ta = m3_addr[28:14];
  (* dont_merge, preserve *) logic [1:0][5:0] hp;
  (* keep *) wire [1:0][5:0] hp_d;
  // an uncached load (P2 / P4) hits only with the token (the word was read from the bus and written into the array at its index and word); its tag entry is {invalid, tag}: the valid bit is replaced by the token
  wire oc_d = ((m3_cop & (m3_sz == 2'd0)) | m3_aa | m3_fps) & v_t & ~sq;         // OCBI / OCBP: the line of the index is valid: invalidate it (event + request to the fill FSM)
  wire sl_d = m3_cop & (m3_sz == 2'd1) & ~irq_ok & ~sq;        // SLEEP: replays itself until an interrupt can be taken
  wire rf_d = (m3_oci | m3_ici) & sw_busy & ~sq;                // a second epoch flip before the sweep of the first is done: the CCR store replays
  logic a2_hi, a2_lo, a2_f4; logic m3_aa; assign m2_ccrx = m3_oci | m3_ici;
  logic m2_uc, m3_uc, m3_tm, m4_uc_q, m4_ucp, tok, m2_us, m3_us; logic [11:0] tk_i;
  wire v_t = tq[15] & (tq[16] == ep_d);
  wire v_ld = m3_uc ? m3_tm : v_t;
  assign hp_d[0] = {(tq[14] == ta[14]) & (tq[1:0] == ta[1:0]), (tq[13:11] == ta[13:11]), (tq[10:8] == ta[10:8]), (tq[7:5] == ta[7:5]), (tq[4:2] == ta[4:2]), v_t & ~m3_us};
  assign hp_d[1] = {(ta[14] == tq[14]) & (ta[1:0] == tq[1:0]), (ta[13:11] == tq[13:11]), (ta[10:8] == tq[10:8]), (ta[7:5] == tq[7:5]), (ta[4:2] == tq[4:2]), v_ld & ~fm_q};
  always_ff @(posedge clk) for (int k = 0; k < 2; k++) hp[k] <= hp_d[k];
  wire hit_l = &hp[1], hit_s = &hp[0];
  // ---- hit under fill: the load whose line is being filled and whose word is already in the array hits before the tag is valid. The line compare is made in M1 / M2 from the address register
  //      (two registered halves), the word compare with the count of words in the array (3 clocks late: the array was written before the load read it); a store to the line (seen in M2: sl_q, the one
  //      ahead of the load; fkill: the ones before) kills it for the rest of the fill (the data read from memory may be older than the store)
  //      A store to the line under fill: when its word is already in the array (the fill does not write it again) the store updates the array itself (fu: the array write of a store hit, whatever the tag says), the data
  //      read from memory cannot be older than the store for that word; for a word still to come the fill may overwrite the store's value with an older memory word: the line stays invalid (fl_dirty to the fill FSM)
  //      and the hit under fill is off (fkill).  Loads of the line within four clocks of any store to it miss (fm_q: the store's array write is not yet visible to them).
  logic eqh, eql, fh_q, fh2, sl_q, fkill, fm_q, fu_q, fu2; logic [3:0] slw;
  wire  wlt = ({1'b0, m2_addr[4:2]} < fl_nv);
  wire  wlf = wlt & ~m2_fps;                                    // (an FP store's data comes from the coprocessor: it cannot update the array: the line stays invalid)
  wire  s_ln = m2_st & (~m2_cop | m2_fps) & ~m2_us & eqh & eql & fl_busy;                  // a store (through the cache) to the line under fill
  wire  s_la = m2_st & (~m2_cop | m2_fps) & m2_us & eqh & eql & fl_busy;                   // a store through the uncached alias: the cache does not take it, memory does: it must not reach memory before the line has been read (fl_ast holds the write buffer)
  always_ff @(posedge clk) begin
    eqh <= (m1_addr_in[28:17] == fl_line[23:12]); eql <= (m1_addr_in[16:5] == fl_line[11:0]);
    fu_q <= s_ln & wlf & ~sq; fl_ast <= s_la & ~sq;
    fu2  <= fu_q;
    sl_q <= s_ln & ~wlf & ~sq;
    fkill <= (fkill | sl_q) & fl_act;
    slw <= {slw[2:0], s_ln};
    fm_q <= (s_ln | (|slw)) & m2_ld & eqh & eql;
    fh_q <= fl_act & m2_ld & ~m2_uc & eqh & eql & wlt & ~sl_q & ~fkill;
    fh2 <= fh_q;
  end  assign fh_o = fh2; assign fl_dirty = sl_q;
  logic [1:0] sa_q; logic se8_q, se24_q, sew_q, sed_q, sesg_q, spass_q; logic [3:0] sg_q, sg8_q, sg16_q;
  logic [3:0] wbe_q, wbe4, stw_q, stp_q, stp3_q; logic stb_q;
  always_ff @(posedge clk) begin
    if (rst) begin m4_ld <= 1'b0; m1_ld <= 1'b0; m1_st <= 1'b0; m2_ld <= 1'b0; m2_st <= 1'b0; m3_ld <= 1'b0; m3_st <= 1'b0; m4_st <= 1'b0; end
    else begin m1_ld <= x_ld; m1_st <= x_st; m2_ld <= m1_ld; m2_st <= m1_st; m3_ld <= m2_ld; m4_ld <= m3_ld; m3_st <= m2_st; m4_st <= m3_st; end       // (a squashed micro-op flows on: it is dropped at the commit gates by `sq`, the kill window)
    m1_cop <= x_cop & x_st; m2_cop <= m1_cop; m1_fps <= x_fps & x_st; m2_fps <= m1_fps; m3_fps <= m2_fps;
    m1_fpk <= x_fpk & x_st; m2_fpk <= m1_fpk; m3_fpk <= m2_fpk; m1_fpl <= x_fpl & x_ld; m2_fpl <= m1_fpl; m3_fpl <= m2_fpl;
     m3_cop <= m2_cop;
    m2_addr <= m1_addr_in; m3_addr <= m2_addr; m4_addr <= m3_addr; m1_wd <= x_wdata; m2_wd <= m1_wd; m3_wd <= m2_wd; m4_wd <= m3_wd;
    m1_sz <= x_size; m2_sz <= m1_sz; m3_sz <= m2_sz; m4_sz <= m3_sz;
    sa_q <= (m2_sz == 2'd0) ? m2_addr[1:0] : (m2_sz == 2'd1) ? {m2_addr[1], 1'b0} : 2'd0;
    se8_q  <= m2_ld & ((m2_sz == 2'd2) | ((m2_sz == 2'd1) & ~m2_addr[1]));
    se24_q <= m2_ld & (m2_sz == 2'd1) & m2_addr[1];
    sesg_q <= m2_ld & (m2_sz == 2'd0);
    sew_q  <= m2_ld & (m2_sz == 2'd2);
    sed_q  <= m2_ld & (m2_sz != 2'd2);
    spass_q <= ~m2_ld;
    sg8_q <= (m2_ld & (m2_sz == 2'd0)) ? (4'b0001 << m2_addr[1:0]) : 4'b0000; sg16_q <= (m2_ld & (m2_sz != 2'd2)) ? ((m2_sz == 2'd0) ? (4'b0001 << m2_addr[1:0]) : (m2_addr[1] ? 4'b1000 : 4'b0010)) : 4'b0000;
    sg_q <= (m2_sz == 2'd0) ? (4'b0001 << m2_addr[1:0]) : (m2_sz == 2'd1) ? (m2_addr[1] ? 4'b1000 : 4'b0010) : 4'b0000;     // the lane whose bit 7 is the sign
    case (m3_sz)                                                                  // byte enables of the store in M3, registered for M4
      2'd0:    wbe4 <= 4'b0001 << m3_addr[1:0];
      2'd1:    wbe4 <= m3_addr[1] ? 4'b1100 : 4'b0011;
      default: wbe4 <= 4'b1111;
    endcase
    for (int j = 0; j < 4; j++) stp_q[j] <= m2_st & ~m2_cop & (m2_sz == 2'd2 ? 1'b1 : (m2_sz == 2'd1 ? (m2_addr[1] ? (j >= 2) : (j < 2)) : (m2_addr[1:0] == j[1:0])));      // lanes the store of M2 writes (registered for M3)
    stp3_q <= stp_q & {4{~sq & ~m3_aa}};
    for (int j = 0; j < 4; j++) stw_q[j] <= stp3_q[j] & (hit_s | fu2) & ~sq & ~wb_full & ~fv4;       // the store (in M4: committed) hits: it writes lane j in M5 (a register); the tag compare is in two registered steps
    // cache maintenance (OCBI / OCBP): when the line of the index is valid (tq[15], in M3) the micro-op raises an event in M4 (replay of itself, like a store that finds the write buffer full) and asks the
    // fill FSM to invalidate the tag of its index (no compare: a write-through cache holds no dirty data, dropping another line is harmless). The replay finds the entry invalid and passes. When the FSM is busy
    // the request is not accepted and the micro-op replays again, like a load that misses.
    oc_ev <= oc_d; ev2 <= oc_d | sl_d | rf_d; slp <= sl_d; m4_sl <= m3_cop & (m3_sz == 2'd1);      // (size 0 = OCBI / OCBP, 1 = SLEEP, 3 = PREF)
    m2_uc <= m1_ld & ((m1_addr_in[31:29] == 3'b101) | (m1_addr_in[31:29] == 3'b111) | (m1_addr_in[31:26] == 6'b011111));          // (M2: the load is uncached)
    m2_us <= m1_st & ((m1_addr_in[31:29] == 3'b101) | (m1_addr_in[31:29] == 3'b111) | (m1_addr_in[31:26] == 6'b011111)); m3_us <= m2_us;       // (a store to P2 / P4 does not update a cached line)
    // stores found by their address in M2 (from the registers of M2, not from the adder's result register): the address array of the operand cache (0xF4000000 + 32 * entry: invalidates the line of its index, the same micro-op as OCBI),
    // CCR (0xFF00001C) with OCI / ICI (serializes, flips the epoch of the cache at M4)
    a2_hi <= (m1_addr_in[31:16] == 16'hFF00); a2_lo <= (m1_addr_in[15:0] == 16'h001C); a2_f4 <= (m1_addr_in[31:24] == 8'hF4);       // (the address compares in two steps: M1 -> M2 partial flags, M2 -> M3 the flag with the store and the data bit)
    m3_aa <= m2_st & ~m2_cop & a2_f4; m3_oci <= m2_st & ~m2_cop & a2_hi & a2_lo & m2_wd[3]; m3_ici <= m2_st & ~m2_cop & a2_hi & a2_lo & m2_wd[11]; m4_oci <= m3_oci; m4_ici <= m3_ici;
    m3_uc <= m2_uc; m4_uc_q <= m3_uc & ~sq;
    m3_tm <= tok & ~(m3_uc & m3_tm) & ~m4_ucp & (m2_addr[13:2] == tk_i);      // (the loads behind a passing load do not see the token: it is consumed by the passing one)
    m4_ucp <= m3_uc & m3_tm & ~sq;                                               // a load of the token passes (M4)
    tok <= uc_done | (tok & ~tok_clr & ~(m4_ucp & ~sq));                        // consumed at M4 only when the passing load is not squashed by an older event (a squashed one replays and finds the token again)
    if (uc_done) tk_i <= uc_i;
    stb_q <= m4_st;                                                           // the array write port may be used by a store in M5 (conservative: any store of M4)
  end
  wire a31 = m1_addr_in[31]; wire sqa = (m1_addr_in[31:26] == 6'b111000);
  logic m1_a2, m1_a1, m1_af, m1_au;                                  // (the kind of check, registered with the micro-op: only the address bits are left for M1)
  always_ff @(posedge clk) begin
    m1_a2 <= (x_ld | x_st) & ~(x_cop & x_st) & (x_size == 2'd2); m1_a1 <= (x_ld | x_st) & ~(x_cop & x_st) & (x_size == 2'd1);
    m1_af <= (x_ld | x_st) & x_fps & x_st; m1_au <= (x_ld | x_st);
  end
  wire ae = (m1_a2 & (m1_addr_in[1:0] != 2'd0)) | (m1_a1 & m1_addr_in[0]) | (m1_af & (m1_addr_in[1:0] != 2'd0)) | (m1_au & ~md & a31 & ~sqa);
  assign ae_r = ae & m1_ld; assign ae_w = ae & m1_st;
  // ---- M1: array read (address registers fed by ix), M2: the M10K output registers hold the word and the tag during M3
  (* dont_merge, preserve *) logic [1:0] ldc; always_ff @(posedge clk) ldc <= {2{m3_ld & ~sq & ~fh_q}};
  assign m3_missc = {ldc[1] & ~hit_l & ~sq, ldc[1] & ~hit_l & ~sq, ldc[0] & ~hit_l & ~sq};        // (~sq: the load of M3 in the clock of the event was registered into ldc before the window was known)       // (M4) the load in M4 missed: [0] the squash registers [3:0] and the debug trace, [1] the rest
  assign m3_miss = m3_missc[0];                              // the load in M4 missed (two registers)
  assign m4_hw = (m4_sz == 2'd1); assign m4_ldmiss = m3_miss; assign hit_o = hit_l; assign ldc_o = ldc;
  assign m4_uc = m4_uc_q; assign m4_wd_o = m4_wd; assign m4_st_busy = stb_q; assign m4_st_o = m4_st; assign m4_addr_o = m4_addr; assign m1_st_o = m1_st;
  logic [31:0] swd, swd5;                                       // the store data replicated over the lanes (registers, valid in M4 / M5)
  always_ff @(posedge clk) swd5 <= swd;
  always_ff @(posedge clk) begin
    case (m3_sz)
      2'd0:    swd <= {4{m3_wd[7:0]}};
      2'd1:    swd <= {2{m3_wd[15:0]}};
      default: swd <= m3_wd;
    endcase
  end
  logic [11:0] wa4; (* dont_merge, preserve *) logic [3:0][11:0] wa5; always_ff @(posedge clk) begin wa4 <= m3_addr[13:2]; for (int j = 0; j < 4; j++) wa5[j] <= wa4; end       // the store address of M5, one copy per lane (RAM write address)
  assign m3_cmdonly = m3_fpk | m3_fpl; assign m3_cmd = m3_fpk | m3_fpl | m3_fps;
  genvar k;
  generate for (k = 0; k < 4; k++) begin : g_l
    wire we_k = f_dwe_c[k] | stw_q[k];
    bu2_dcbyte lane (.clk, .we(we_k), .wa(f_dwe_c[k] ? f_dwa : wa5[k]), .wd(f_dwe_c[k] ? f_dwd[8*k +: 8] : swd5[8*k +: 8]), .ra(ix[k][13:2]), .q(dq[8*k +: 8]));
  end endgenerate
  bu2_dctag tgs (.clk, .we(f_twe), .wa(f_twa), .wd(f_twd), .ra(ix[4][13:5]), .q(tq));
  // ---- M3: the aligned (zero-extended) load word, two LUT levels at most from the RAM output registers and the registered selects, merged with the ALU result; the sign
  //      fill is applied behind the register (m4_r | sign) so that the sign bit of the word has a register of its own
  always_comb begin
    m4_nx[7:0]   = ({8{spass_q}} & m3_r[7:0]) | ({8{~spass_q}} & dq[8*sa_q +: 8]); 
    m4_nx[15:8]  = ({8{spass_q}} & m3_r[15:8]) | ({8{se8_q}} & dq[15:8]) | ({8{se24_q}} & dq[31:24]);
    m4_nx[31:16] = ({16{spass_q}} & m3_r[31:16]) | ({16{sew_q}} & dq[31:16]);
    m4_nxB[7:0]   = ({8{spass_q}} & m3_rB[7:0]) | ({8{~spass_q}} & dq[8*sa_q +: 8]);          // (the second copy for the bypass sources of opb / opc)
    m4_nxB[15:8]  = ({8{spass_q}} & m3_rB[15:8]) | ({8{se8_q}} & dq[15:8]) | ({8{se24_q}} & dq[31:24]);
    m4_nxB[31:16] = ({16{spass_q}} & m3_rB[31:16]) | ({16{sew_q}} & dq[31:16]);
    m4_nxi[7:0]  = ({8{spass_q}} & m3_ri[7:0]) | ({8{~spass_q}} & dq[8*sa_q +: 8]);          // (the copy for the cache index island: its own LUTs, fed by the island's m3_ri)
    m4_nxi[13:8] = ({6{spass_q}} & m3_ri[13:8]) | ({6{se8_q}} & dq[13:8]) | ({6{se24_q}} & dq[29:24]);
  end
  always_ff @(posedge clk) begin   // the sign fill of a byte / half load (the sign bit of the loaded lane, qualified by the size): registers, valid in M4
    fill8_r  <= (sg8_q[0] & dq[7])  | (sg8_q[1] & dq[15])  | (sg8_q[2] & dq[23])  | (sg8_q[3] & dq[31]);
    fill16_r <= (sg16_q[0] & dq[7]) | (sg16_q[1] & dq[15]) | (sg16_q[2] & dq[23]) | (sg16_q[3] & dq[31]);
  end
  always_ff @(posedge clk) begin
    st_v <= (m3_st | m3_fpl) & ~sq; st_cop <= (m3_cop & ~(m3_sz[1] & m3_sz[0])) | m3_aa; st_addr <= m3_addr; st_data <= m3_fpl ? dq : m3_fps ? {1'b1, 23'd0, m3_t8} : m3_wd; st_size <= m3_sz;
    st_cmd <= m3_fpk | m3_fpl | m3_fps; st_nowb <= m3_fpk | m3_fpl; st_ldf <= m3_fpl;
    st_ir <= m3_fpl ? {~m3_t8[4], 3'b111, m3_t8[3:0], 8'h08} : m3_fps ? {~m3_t8[4], 3'b111, 4'h0, m3_t8[3:0], 4'hA} : m3_addr[17:2];       // (FMOV @Rm,FRn / FMOV FRm,@Rn with the register field, the high word of an SZ = 1 pair has bit 15 clear)           // (st_cop: OCBI / OCBP write nothing to the bus; PREF (size 3) goes to the write buffer: the burst request of the store queues)
  end
`ifdef BU2_TOPDBG
  integer cyc3 = 0; always @(posedge clk) begin cyc3 <= cyc3 + 1; if (m3_uc | uc_done | tok_clr & tok) $display("UC %0d m3uc=%b tm=%b tok=%b done=%b clr=%b tk_i=%h m2a=%h hp=%b tq=%05x ta=%h sq=%b", cyc3, m3_uc, m3_tm, tok, uc_done, tok_clr, tk_i, m2_addr[13:2], hp_d[1], tq, m3_addr[28:14], sq); end
`endif
endmodule
