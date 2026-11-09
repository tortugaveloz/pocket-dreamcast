// SH-4 MMU: 64-entry unified TLB (fully associative), 4-entry instruction TLB with hardware refill from the UTLB,
// 1K/4K/64K/1M pages, ASID / single-virtual mode, protection, dirty-bit exception, MMUCR (AT SV TI SQMD URB URC LRUI),
// PTEH PTEL PTEA TTB, LDTLB, and the memory-mapped TLB arrays (P4 0xF2.. / 0xF3.. ITLB, 0xF6.. / 0xF7.. UTLB).
//
// Translation is combinational on the data port (the M stage looks up with the registered effective address) and
// on the instruction port (the fetch address register). The UTLB's match logic is shared between the data port and
// the hardware ITLB refill (the refill waits for a cycle in which the data port is idle).
module sh4_mmu (
  input  logic        clk,
  input  logic        rst,
  // control-register / array access (from the core's on-chip register path)
  input  logic        reg_we,
  input  logic [31:0] reg_addr,
  input  logic [31:0] reg_wdata,
  output logic [31:0] reg_rdata,
  output logic        reg_hit,
  input  logic        ldtlb,
  input  logic        x_vpn_we,         // an MMU exception was taken: PTEH.VPN <- the faulting page
  input  logic [31:10] x_vpn,
  // configuration seen by the rest of the CPU
  output logic        at_o,
  output logic        sqmd_o,
  output logic [7:0]  asid_o,
  // data port
  input  logic        d_v,              // a translation is wanted this cycle
  input  logic        d_wr,             // write access (store, OCBI, MOVCA.L)
  input  logic        d_pref,           // PREF: faults are ignored
  input  logic        d_user,           // SR.MD = 0
  input  logic [31:0] d_va,
  output logic [28:0] d_pa,
  output logic        d_c,              // cacheable page (before CCR)
  output logic        d_wt,             // write-through page
  output logic        d_exc,            // exception (d_ecode)
  output logic [11:0] d_ecode,
  output logic        d_multi,          // multiple hit: reset-type exception 0x140
  output logic        d_tlb,            // the access went through the TLB (not P1/P2/AT=0)
  // instruction port
  input  logic        i_user,
  input  logic [31:0] i_va,
  output logic [28:0] i_pa,
  output logic        i_c,
  output logic        i_exc,
  output logic [11:0] i_ecode,
  output logic        i_multi,
  output logic        i_busy            // ITLB refill in progress: the fetch must wait
);
  // ------------------------------------------------------------ registers
  logic [21:0] pteh_vpn; logic [7:0] pteh_asid;
  logic        ptel_v; logic [1:0] ptel_sz; logic [1:0] ptel_pr; logic ptel_c, ptel_d, ptel_sh, ptel_wt; logic [18:0] ptel_ppn;
  logic [2:0]  ptea_sa; logic ptea_tc;
  logic [31:0] ttb;
  logic [5:0]  lruiq; logic [5:0] urb, urc; logic sqmd, sv, at;
  assign at_o = at; assign sqmd_o = sqmd; assign asid_o = pteh_asid;

  // ------------------------------------------------------------ UTLB storage
  logic [21:0] u_vpn  [64];
  logic [7:0]  u_asid [64];
  logic [63:0] u_v;
  logic [1:0]  u_sz   [64];
  logic [63:0] u_sh;
  (* ramstyle = "MLAB, no_rw_check" *) logic [27:0] u_dat [0:63];   // ppn[18:0] pr[1:0] c d wt sa[2:0] tc
  logic [27:0] u_wdat; logic u_we; logic [5:0] u_widx;
  logic [27:0] u_dat_rd_d, u_dat_rd_r, u_dat_rd_a;
  logic [5:0]  hit_idx_d;

  // shared lookup: the data port, or the refill's address when the data port is idle
  logic        rf_use;                            // the lookup serves the ITLB refill
  logic [31:0] l_va; logic l_user;
  assign l_va = rf_use ? rf_va : d_va;
  assign l_user = rf_use ? i_user_q : d_user;
  logic [31:0] rf_va; logic i_user_q;

  function automatic logic [21:0] szmask(input logic [1:0] sz);
    case (sz)
      2'd0: szmask = 22'h3FFFFF;
      2'd1: szmask = 22'h3FFFFC;
      2'd2: szmask = 22'h3FFFC0;
      default: szmask = 22'h3FFC00;
    endcase
  endfunction

  logic [63:0] um;                                // match vector
  always_comb begin
    for (int i = 0; i < 64; i++) begin
      um[i] = u_v[i] && (((l_va[31:10] ^ u_vpn[i]) & szmask(u_sz[i])) == 22'd0)
              && (u_sh[i] || (sv && !l_user) ? 1'b1 : (u_asid[i] == pteh_asid));
    end
  end
  // note: ASID is ignored when SH = 1, or in single-virtual mode in privileged mode (manual 3.4.3 / figure 3.10)
  logic [63:0] pre;                               // prefix OR: some lower entry matches
  logic        u_hit, u_multi;
  logic [5:0]  u_idx;
  always_comb begin
    pre[0] = 1'b0;
    for (int i = 1; i < 64; i++) pre[i] = pre[i-1] | um[i-1];
    u_hit = |um;
    u_multi = |(um & pre);
    u_idx = 6'd0;
    for (int i = 63; i >= 0; i--) if (um[i]) u_idx = 6'(i);
  end
  logic [27:0] hd;                                // data of the matching entry
  assign hd = u_dat[u_idx];
  logic [1:0]  h_sz; logic h_sh;
  assign h_sz = u_sz[u_idx];

  function automatic logic [28:0] mkpa(input logic [18:0] ppn, input logic [1:0] sz, input logic [31:0] va);
    case (sz)
      2'd0: mkpa = {ppn, va[9:0]};
      2'd1: mkpa = {ppn[18:2], va[11:0]};
      2'd2: mkpa = {ppn[18:6], va[15:0]};
      default: mkpa = {ppn[18:10], va[19:0]};
    endcase
  endfunction

  // ---- data port result
  logic [2:0] area; assign area = d_va[31:29];
  logic       d_tlbacc;
  assign d_tlbacc = at && (d_va[31] == 1'b0 || area == 3'b110);      // U0, P0, P3
  logic       pr1, pr0, prot_v, ipw;
  always_comb begin
    pr1 = hd[26]; pr0 = hd[25];
    // protection: PR 00 priv R, 01 priv RW, 10 R both, 11 RW both
    if (d_user) prot_v = (pr1 == 1'b0) || (d_wr && pr0 == 1'b0);
    else        prot_v = d_wr && (pr0 == 1'b0);
    ipw = d_wr && !hd[23];                                              // D bit
    d_tlb = d_tlbacc;
    d_pa  = d_va[28:0]; d_c = (area != 3'b101); d_wt = 1'b0;
    d_exc = 1'b0; d_ecode = 12'd0; d_multi = 1'b0;
    if (d_tlbacc && d_v && !rf_use) begin
      d_pa = mkpa(hd[27:9], h_sz, d_va); d_c = hd[24]; d_wt = hd[22];
      if (u_multi) begin d_multi = 1'b1; d_exc = 1'b1; d_ecode = 12'h140; end
      else if (!u_hit) begin d_exc = ~d_pref; d_ecode = d_wr ? 12'h060 : 12'h040; end
      else if (prot_v) begin d_exc = ~d_pref; d_ecode = d_wr ? 12'h0C0 : 12'h0A0; end
      else if (ipw)    begin d_exc = ~d_pref; d_ecode = 12'h080; end
    end
  end

  // ------------------------------------------------------------ ITLB
  logic [21:0] it_vpn [4]; logic [7:0] it_asid [4]; logic [3:0] it_v; logic [1:0] it_sz [4]; logic [3:0] it_sh;
  logic [18:0] it_ppn [4]; logic [3:0] it_pr; logic [3:0] it_c;
  logic [3:0]  im; logic i_hit, i_mh; logic [1:0] i_idx;
  logic [2:0]  iarea; assign iarea = i_va[31:29];
  logic        i_tlbacc; assign i_tlbacc = at && (i_va[31] == 1'b0 || iarea == 3'b110);
  always_comb begin
    for (int i = 0; i < 4; i++)
      im[i] = it_v[i] && (((i_va[31:10] ^ it_vpn[i]) & szmask(it_sz[i])) == 22'd0)
              && (it_sh[i] || (sv && !i_user) ? 1'b1 : (it_asid[i] == pteh_asid));
    i_hit = |im;
    i_mh  = (im[0] + im[1] + im[2] + im[3]) > 3'd1;
    i_idx = im[0] ? 2'd0 : im[1] ? 2'd1 : im[2] ? 2'd2 : 2'd3;
  end
  logic        rf_fill_exc; logic [11:0] rf_ecode; logic rf_multi;
  always_comb begin
    i_pa = i_va[28:0]; i_c = (iarea != 3'b101); i_exc = 1'b0; i_ecode = 12'd0; i_multi = 1'b0; i_busy = 1'b0;
    if (i_tlbacc) begin
      i_pa = mkpa(it_ppn[i_idx], it_sz[i_idx], i_va); i_c = it_c[i_idx];
      if (i_mh) begin i_multi = 1'b1; i_exc = 1'b1; i_ecode = 12'h140; end
      else if (i_hit) begin
        if (i_user && !it_pr[i_idx]) begin i_exc = 1'b1; i_ecode = 12'h0A0; end
      end else if (rf_state == RF_FAULT && rf_va == i_va) begin i_exc = 1'b1; i_ecode = rf_ecode; i_multi = rf_multi; end
      else i_busy = 1'b1;
    end
  end

  typedef enum logic [1:0] {RF_IDLE, RF_LOOK, RF_FAULT} rf_t;
  rf_t rf_state;
  logic i_miss;
  assign i_miss = i_tlbacc && !i_hit && !i_mh && !(rf_state == RF_FAULT && rf_va == i_va);
  assign rf_use = (rf_state == RF_LOOK);
  // LRUI: victim and update
  logic [1:0] victim;
  always_comb begin
    victim = 2'd0;
    if (lruiq[5:3] == 3'b111)                              victim = 2'd0;
    else if (lruiq[5] == 1'b0 && lruiq[2:1] == 2'b11)      victim = 2'd1;
    else if (lruiq[4] == 1'b0 && lruiq[2] == 1'b0 && lruiq[0] == 1'b1) victim = 2'd2;
    else                                                   victim = 2'd3;
  end
  function automatic logic [5:0] lru_upd(input logic [5:0] l, input logic [1:0] used);
    lru_upd = l;
    case (used)
      2'd0: begin lru_upd[5] = 1'b0; lru_upd[4] = 1'b0; lru_upd[3] = 1'b0; end
      2'd1: begin lru_upd[5] = 1'b1; lru_upd[2] = 1'b0; lru_upd[1] = 1'b0; end
      2'd2: begin lru_upd[4] = 1'b1; lru_upd[2] = 1'b1; lru_upd[0] = 1'b0; end
      default: begin lru_upd[3] = 1'b1; lru_upd[1] = 1'b1; lru_upd[0] = 1'b1; end
    endcase
  endfunction

  // ------------------------------------------------------------ register / array access decode
  logic [7:0] ra; assign ra = reg_addr[31:24];
  logic       is_mmu_reg, is_ia, is_id, is_ua, is_ud;
  assign is_mmu_reg = (reg_addr[31:8] == 24'hFF0000) &&
                      (reg_addr[7:2] == 6'h00 || reg_addr[7:2] == 6'h01 || reg_addr[7:2] == 6'h02 || reg_addr[7:2] == 6'h04 || reg_addr[7:2] == 6'h0D);
  assign is_ia = (ra == 8'hF2); assign is_id = (ra == 8'hF3); assign is_ua = (ra == 8'hF6); assign is_ud = (ra == 8'hF7);
  assign reg_hit = is_mmu_reg | is_ia | is_id | is_ua | is_ud;
  logic [5:0] ae;  assign ae = reg_addr[13:8];     // UTLB entry
  logic [1:0] ie;  assign ie = reg_addr[9:8];      // ITLB entry
  logic [27:0] u_dat_ra;
  assign u_dat_ra = u_dat[ae];
  always_comb begin
    reg_rdata = 32'd0;
    if (is_mmu_reg) case (reg_addr[7:2])
      6'h00: reg_rdata = {pteh_vpn, 2'b00, pteh_asid};
      6'h01: reg_rdata = {3'b000, ptel_ppn, 1'b0, ptel_v, ptel_sz[1], ptel_pr, ptel_sz[0], ptel_c, ptel_d, ptel_sh, ptel_wt};
      6'h02: reg_rdata = ttb;
      6'h04: reg_rdata = {lruiq, 2'b00, urb, 2'b00, urc, sqmd, sv, 5'b00000, 1'b0, 1'b0, at}; // TI reads 0
      6'h0D: reg_rdata = {28'd0, ptea_tc, ptea_sa};
      default: ;
    endcase
    if (is_ua) reg_rdata = {u_vpn[ae], u_dat_ra[23], u_v[ae], u_asid[ae]};            // VPN D V ASID
    if (is_ud) reg_rdata = {3'b000, u_dat_ra[27:9], 1'b0, u_v[ae], u_sz[ae][1], u_dat_ra[26:25], u_sz[ae][0], u_dat_ra[24], u_dat_ra[23], u_sh[ae], u_dat_ra[22]};
    if (is_ia) reg_rdata = {it_vpn[ie], 1'b0, it_v[ie], it_asid[ie]};
    if (is_id) reg_rdata = {3'b000, it_ppn[ie], 1'b0, it_v[ie], it_sz[ie][1], 1'b0, it_pr[ie], it_sz[ie][0], it_c[ie], 1'b0, it_sh[ie], 1'b0};
  end

  // ------------------------------------------------------------ sequential
  logic [5:0] urc_n;
  always_comb begin
    urc_n = urc + 6'd1;
    if (urb != 6'd0 && urc == urb) urc_n = 6'd0;
  end
  logic [63:0] ua_assoc;                         // associative write to the UTLB address array
  always_comb begin
    for (int i = 0; i < 64; i++)
      ua_assoc[i] = u_v[i] && (((reg_wdata[31:10] ^ u_vpn[i]) & szmask(u_sz[i])) == 22'd0) && (u_sh[i] || u_asid[i] == reg_wdata[7:0]);
  end

  always_ff @(posedge clk) begin
    u_we <= 1'b0;
    if (u_we) u_dat[u_widx] <= u_wdat;
    if (rst) begin
      u_v <= 64'd0; it_v <= 4'd0; at <= 1'b0; sv <= 1'b0; sqmd <= 1'b0; urb <= 6'd0; urc <= 6'd0; lruiq <= 6'd0;
      rf_state <= RF_IDLE; i_user_q <= 1'b0; rf_va <= 32'd0;
    end else begin
      // ---- exception: remember the faulting page
      if (x_vpn_we) pteh_vpn <= x_vpn;
      // ---- UTLB access counter
      if (at && d_v && d_tlbacc && !rf_use) urc <= urc_n;
      // ---- ITLB LRU on a hit
      if (i_tlbacc && i_hit && !i_mh) lruiq <= lru_upd(lruiq, i_idx);
      // ---- hardware ITLB refill
      case (rf_state)
        RF_IDLE: if (i_miss) begin rf_state <= RF_LOOK; rf_va <= i_va; i_user_q <= i_user; end
        RF_LOOK: begin
          // (the lookup logic serves rf_va this cycle)
          if (u_multi) begin rf_state <= RF_FAULT; rf_ecode <= 12'h140; rf_multi <= 1'b1; end
          else if (!u_hit) begin rf_state <= RF_FAULT; rf_ecode <= 12'h040; rf_multi <= 1'b0; end
          else begin
            it_vpn[victim] <= u_vpn[u_idx]; it_asid[victim] <= u_asid[u_idx]; it_v[victim] <= 1'b1; it_sz[victim] <= u_sz[u_idx];
            it_sh[victim] <= u_sh[u_idx]; it_ppn[victim] <= hd[27:9]; it_pr[victim] <= hd[26]; it_c[victim] <= hd[24];
            lruiq <= lru_upd(lruiq, victim);
            rf_state <= RF_IDLE;
          end
        end
        RF_FAULT: if (i_va != rf_va || !i_tlbacc) rf_state <= RF_IDLE;
        default: rf_state <= RF_IDLE;
      endcase
      // the refill must not run in a cycle where the data port wants the CAM: it simply is not started then
      if (rf_state == RF_IDLE && i_miss && d_v && d_tlbacc) rf_state <= RF_IDLE;

      // ---- LDTLB: PTEH/PTEL/PTEA into UTLB[URC]
      if (ldtlb) begin
        u_vpn[urc] <= pteh_vpn; u_asid[urc] <= pteh_asid; u_v[urc] <= ptel_v; u_sz[urc] <= ptel_sz; u_sh[urc] <= ptel_sh;
        u_we <= 1'b1; u_widx <= urc;
        u_wdat <= {ptel_ppn, ptel_pr, ptel_c, ptel_d, ptel_wt, ptea_sa, ptea_tc};
      end
      // ---- register / array writes
      if (reg_we) begin
        if (is_mmu_reg) case (reg_addr[7:2])
          6'h00: begin pteh_vpn <= reg_wdata[31:10]; pteh_asid <= reg_wdata[7:0]; end
          6'h01: begin ptel_ppn <= reg_wdata[28:10]; ptel_v <= reg_wdata[8]; ptel_sz <= {reg_wdata[7], reg_wdata[4]}; ptel_pr <= reg_wdata[6:5];
                       ptel_c <= reg_wdata[3]; ptel_d <= reg_wdata[2]; ptel_sh <= reg_wdata[1]; ptel_wt <= reg_wdata[0]; end
          6'h02: ttb <= reg_wdata;
          6'h04: begin lruiq <= reg_wdata[31:26]; urb <= reg_wdata[23:18]; urc <= reg_wdata[15:10]; sqmd <= reg_wdata[9]; sv <= reg_wdata[8]; at <= reg_wdata[0];
                       if (reg_wdata[2]) begin u_v <= 64'd0; it_v <= 4'd0; end end
          6'h0D: begin ptea_sa <= reg_wdata[2:0]; ptea_tc <= reg_wdata[3]; end
          default: ;
        endcase
        if (is_ua) begin
          if (reg_addr[7]) begin     // associative: update V and D of the matching entries
            for (int i = 0; i < 64; i++) if (ua_assoc[i]) begin
              u_v[i] <= reg_wdata[8];
              u_dat[i] <= {u_dat[i][27:24], reg_wdata[9], u_dat[i][22:0]};
            end
          end else begin
            u_vpn[ae] <= reg_wdata[31:10]; u_asid[ae] <= reg_wdata[7:0]; u_v[ae] <= reg_wdata[8];
            u_dat[ae] <= {u_dat_ra[27:24], reg_wdata[9], u_dat_ra[22:0]};
          end
        end
        if (is_ud) begin
          u_dat[ae] <= {reg_wdata[28:10], reg_wdata[6:5], reg_wdata[3], reg_wdata[2], reg_wdata[0], u_dat_ra[3:0]};
          u_sz[ae] <= {reg_wdata[7], reg_wdata[4]}; u_sh[ae] <= reg_wdata[1]; u_v[ae] <= reg_wdata[8];
        end
        if (is_ia) begin it_vpn[ie] <= reg_wdata[31:10]; it_asid[ie] <= reg_wdata[7:0]; it_v[ie] <= reg_wdata[8]; end
        if (is_id) begin it_ppn[ie] <= reg_wdata[28:10]; it_sz[ie] <= {reg_wdata[7], reg_wdata[4]}; it_pr[ie] <= reg_wdata[5]; it_c[ie] <= reg_wdata[3]; it_sh[ie] <= reg_wdata[1]; it_v[ie] <= reg_wdata[8]; end
      end
    end
  end
endmodule
