// FPUSHARE = FPUSHARE_FLOAT + FPUSHARE_FTRC (docs/fpushare.md); FPUSHARE_FTRC implies FPUSHARE_FLOAT
`ifdef FPUSHARE
 `ifndef FPUSHARE_FLOAT
  `define FPUSHARE_FLOAT
 `endif
 `ifndef FPUSHARE_FTRC
  `define FPUSHARE_FTRC
 `endif
`endif
`ifdef FPUSHARE_FTRC
 `ifndef FPUSHARE_FLOAT
  `define FPUSHARE_FLOAT
 `endif
`endif
// SH-4 integer core + FPU control, single issue, built for 100 MHz on a Cyclone V -C8.
//
//   F    fetch queue of 64-bit windows (registered request, in-order responses)
//   DEC  one halfword out of the queue, full decode, bank-resolved register numbers, exception flags -> issue buffer (2 entries)
//   ISS  hazard check from registered state, register read with write-back bypass, forwarding selects (registered)
//   EX   operand forwarding by registered selects, ALU / compare / address generation / branch resolution
//   MEM  data access, commit point, exceptions
//   WB   register-file write
//
// Everything that decides something late is registered before it acts: branch redirects (taken one cycle later),
// forwarding selects, cache-miss replays (the pipeline is flushed and the instruction re-executed instead of being
// frozen), so that no signal fans out from a late input to the whole core.  See docs/cpu.md.
module sh4_core
  import sh4_pkg::*;
#(
  parameter bit BP  = 1'b1,         // static prediction (BRA/BSR, backward BT/BF) at issue
  parameter bit FPU = 1'b1,         // 0: no FPU (all FPU instructions are illegal): for the area breakdown
  parameter bit FIPR_SER = 1'b0,    // 1: FIPR / FTRV run serially on the FMA unit (no dot-product unit)
  parameter bit BE = 1'b0,          // 1: big-endian mode built (selected by the big_endian pin); 0: little endian only
  parameter int HXL = 10,           // if_hx: the fetch address's bits HXL+4..HXL XOR bits HXL+9..HXL+5 (the hashed I-cache index's top five bits)
  parameter bit BTBE = 1'b0,        // BTB (docs/fps15.md): a branch target buffer in the fetch unit (taken PC-relative branches cost no fetch bubble)
  parameter int BTB_IB = 7,         // ... 2^BTB_IB entries, indexed by the 64-bit window's address
  parameter int TGW = 3             // width of the fetch tag (3: {0, offset}; BTBE: {hit, branch position, delay slot, offset})
) (
  input  logic        clk,
  input  logic        rst_n,
  input  logic        man_rst_n,
  input  logic        big_endian,

  // instruction port
  output logic        if_req,
`ifdef SH4_PIPE
  output logic        if_redirect,
`endif
  output logic [31:0] if_addr,
  output logic [4:0]  if_hx,                 // hx(if_addr), from each candidate before the select (sh4_icache IHASH: not behind the address select)
  output logic [TGW-1:0] if_tag,
  input  logic        if_ready,
  input  logic        if_rvalid,
`ifdef SH4_PIPE
  input  logic [15:0] if_half0, if_half1,
  input  logic        if_second,
`endif
  input  logic [63:0] if_rdata,
  input  logic [TGW-1:0] if_rtag,
  input  logic        btb_inv,                 // the instruction cache is invalidated: the branch target buffer is too

  // data port: request in EX (virtual address), data and miss flag in MEM
  output logic        dr_req,         // any load / store / maintenance access in EX (the cache reads its tags now)
  output logic        dr_st,          // ... and it is not a load
  output logic [31:0] dr_addr,
  output logic [1:0]  dr_size,
  output logic        dr_regpg,       // dr_addr[31:8] == FF0000 (the on-chip register page), formed without the full carry chain
  output logic        dr_mv,          // a genuine load is in MEM (not flushed, no exception): the cache may act on a miss
  output logic        dr_done,        // ... and it completes this cycle
  output logic        dr_xflush,      // an exception or interrupt is being taken
  input  logic [31:0] dr_data,
  input  logic        dr_miss,        // the load in MEM did not hit: it is replayed
  input  logic        replay_hold,    // the cache is still filling: delay the re-fetch of a replayed load
  // data write / maintenance, presented in MEM
  output logic        dw_req,
  output logic [31:0] dw_addr,
  output logic [31:0] dw_data,
  output logic [3:0]  dw_be,
  output logic [2:0]  dw_op,          // 0 store, 1 OCBI, 2 PREF
  input  logic        dw_full,        // store path almost full: stores and maintenance wait at issue
  input  logic        dw_sqbusy,      // a store-queue burst is pending or running: a PREF to a store queue, or a store into the
  input  logic        dw_sqsel,       //   queue being sent (dw_sqsel), that reaches MEM now is replayed (it passed issue earlier)
  // on-chip register / array window owned by the cache and store-queue blocks
  output logic        creg_we,
  output logic        creg_re,
  output logic [31:0] creg_addr,
  output logic [31:0] creg_wdata,
  input  logic [31:0] creg_rdata,

  // interrupts
  input  logic        irq_req,
  input  logic [3:0]  irq_lvl,
  input  logic [11:0] irq_code,
  input  logic        nmi_req,
  input  logic        nmi_bl_en,
  output logic        irq_ack,
  output logic        irq_ack_nmi,
  output logic        sleeping,

  // observation
  output logic [1:0]  ret_n,
  output logic [31:0] dbg_pc,
  output logic        trc_v,
  output logic [31:0] trc_pc,
  output logic [35:0] dbg_st              // observation: the FPU's state and what the issue stage waits for
);
`ifdef SH4_PIPE
`ifndef FPUSHARE
  initial $error("SH4_PIPE requires FPUSHARE");
`endif
`ifndef FPUOV
  initial $error("SH4_PIPE requires FPUOV");
`endif
`ifndef PREF
  initial $error("SH4_PIPE requires PREF");
`endif
`ifndef DIV4
  initial $error("SH4_PIPE requires DIV4");
`endif
`ifndef SH4_COMPACT
`ifndef D64K
  initial $error("SH4_PIPE requires D64K");
`endif
`else
`ifdef D64K
  initial $error("SH4_COMPACT excludes D64K");
`endif
`endif
`ifndef IC_EF
  initial $error("SH4_PIPE requires IC_EF");
`endif
`ifndef FSCHG_SPEC
  initial $error("SH4_PIPE requires FSCHG_SPEC");
`endif
`ifndef FDIV_ND
  initial $error("SH4_PIPE requires FDIV_ND");
`endif
`ifndef DC_CONF
  initial $error("SH4_PIPE requires DC_CONF");
`endif
`ifndef FPC_SEL
  initial $error("SH4_PIPE requires FPC_SEL");
`endif
`ifndef FPU_HZQ
  initial $error("SH4_PIPE requires FPU_HZQ");
`endif
`ifndef DQ_PRE
  initial $error("SH4_PIPE requires DQ_PRE");
`endif
`ifndef IC_ACLS
  initial $error("SH4_PIPE requires IC_ACLS");
`endif
`ifndef FPU_FWD_MLAB
  initial $error("SH4_PIPE requires FPU_FWD_MLAB");
`endif
`ifndef FPST_E
  initial $error("SH4_PIPE requires FPST_E");
`endif
`ifndef SH4_EARLY
  initial $error("SH4_PIPE requires SH4_EARLY");
`endif
`ifndef SH4_COMPACT
`ifdef BTB
`ifndef DIV8
  initial $error("SH4_PIPE with BTB requires DIV8");
`endif
`else
`ifdef DIV8
  initial $error("SH4_PIPE with DIV8 requires BTB");
`endif
`ifndef SH4_PAIR
  initial $error("SH4_PIPE without BTB requires SH4_PAIR");
`endif
`endif
`else
`ifdef BTB
  initial $error("SH4_COMPACT excludes BTB");
`endif
`ifdef DIV8
  initial $error("SH4_COMPACT excludes DIV8");
`endif
`ifndef SH4_PAIR
  initial $error("SH4_COMPACT requires SH4_PAIR");
`endif
`endif
`endif
`ifdef SH4_COMPACT
`ifndef SH4_PIPE
  initial $error("SH4_COMPACT requires SH4_PIPE");
`endif
`endif
`ifdef SH4_PAIR
`ifndef SH4_PIPE
  initial $error("SH4_PAIR requires SH4_PIPE");
`endif
`endif
  // =====================================================================================
  //  helpers
  // =====================================================================================
  function automatic logic [4:0] phys(input logic [5:0] r, input logic bank);
    logic b;
    b = r[5] ? ~bank : bank;
    if (r[4])      phys = 5'd24 + {4'd0, r[0]};
    else if (r[3]) phys = 5'd16 + {2'd0, r[2:0]};
    else           phys = {1'b0, b, r[2:0]};
  endfunction
  function automatic logic [15:0] bswap16(input logic [15:0] x); bswap16 = {x[7:0], x[15:8]}; endfunction
  function automatic logic [31:0] bswap32(input logic [31:0] x); bswap32 = {x[7:0], x[15:8], x[23:16], x[31:24]}; endfunction
  function automatic logic [11:0] cr_wmask(input uop_t u);
    logic [11:0] mk;
    mk = 12'd0;
    if (u.crw) mk = mk | (12'd1 << u.cr);
    if (u.wpr) mk = mk | (12'd1 << CR_PR);
    if (u.br && u.bk == B_RTE) mk = mk | (12'd1 << CR_SR);
    if (u.clrs | u.sets) mk = mk | (12'd1 << CR_SR);
`ifdef SH4_PIPE
    // FSCHG_SPEC predicts SZ for FMOV decode. STS and STS.L read the
    // committed FPSCR at issue, before a preceding FSCHG in E/M toggles SZ.
    if (u.fp && u.fop == F_SCHG) mk = mk | (12'd1 << CR_FPSCR);
`endif
`ifdef FPU_FWD_MLAB
`ifdef SH4_PIPE
    // A compare has no FPR destination to hold an STS or STS.L of FPSCR.
    if (u.fp && (u.fop == F_CMPEQ || u.fop == F_CMPGT))
`else
    // STS / STS.L sample FPSCR at issue. A compare has no pending
    // FPR write to hold off the read of Cause. Speculative SZ also
    // lets FSCHG overlap the read before the committed SZ changes.
    if (u.fp && (u.fop == F_CMPEQ || u.fop == F_CMPGT || u.fop == F_SCHG))
`endif
      mk = mk | (12'd1 << CR_FPSCR);
`endif
    cr_wmask = mk;
  endfunction
  function automatic logic srw_of(input uop_t u);
`ifdef FSCHG_SPEC
    // FSCHG_SPEC: FSCHG is not a writer the decode waits for: the decode toggles its own copy of SZ (fp_sz_d) as it goes (docs/fps15.md)
    srw_of = (u.crw && u.cr == CR_SR) | u.clrs | u.sets | (u.br && u.bk == B_RTE) | u.sleep
           | (u.crw && u.cr == CR_FPSCR) | (u.fp && (u.fop == F_RCHG));
`else
    srw_of = (u.crw && u.cr == CR_SR) | u.clrs | u.sets | (u.br && u.bk == B_RTE) | u.sleep
           | (u.crw && u.cr == CR_FPSCR) | (u.fp && (u.fop == F_RCHG || u.fop == F_SCHG));
`endif
  endfunction
  function automatic logic [2:0] mk_frf(input uop_t uu, input logic pr);
    logic dbl;
    dbl = pr && (uu.fop == F_ADD || uu.fop == F_SUB || uu.fop == F_MUL || uu.fop == F_DIV || uu.fop == F_SQRT ||
                 uu.fop == F_CMPEQ || uu.fop == F_CMPGT || uu.fop == F_FTRC || uu.fop == F_CNVDS);
    mk_frf = {uu.fop == F_IPR || uu.fop == F_TRV, dbl, uu.fop == F_ST};
  endfunction
  function automatic logic is_memop(input uop_t u);
    is_memop = u.is_ld | u.is_st | (u.mop != MO_NONE);
  endfunction
  function automatic logic touches_t(input uop_t u);
    touches_t = u.rd_t | u.wr_t | u.wr_mq | (u.crr && u.cr == CR_SR) | (u.crw && u.cr == CR_SR);
  endfunction

  // =====================================================================================
  //  architectural state
  // =====================================================================================
  logic        be_m;                // big-endian mode active
  assign be_m = BE & big_endian;
  logic        rst_any;
  assign rst_any = ~rst_n | ~man_rst_n;
  logic        sr_md, sr_rb, sr_bl, sr_fd, sr_m, sr_q, sr_s, sr_t;
  logic [3:0]  sr_imask;
  logic [31:0] gbr, vbr, spc, sgr, dbr, pr_r;
  logic [11:0] ssr_r;                  // SSR: only the bits SR defines {MD RB BL FD M Q IMASK S T} are kept (the others read 0, as SR's do)
  logic [31:0] ssr;
  assign ssr = {1'b0, ssr_r[11:9], 12'd0, ssr_r[8], 5'd0, ssr_r[7:6], ssr_r[5:2], 2'd0, ssr_r[1:0]};
  logic [31:0] reg_tea;
  logic [7:0]  reg_tra;                // TRA[9:2]
  logic [11:0] reg_expevt, reg_intevt; // EXPEVT / INTEVT [11:0]
  logic        bk;
  assign bk = sr_md & sr_rb;
  logic [31:0] mach, macl;
  logic [31:0] sr_val;
  assign sr_val = {1'b0, sr_md, sr_rb, sr_bl, 12'd0, sr_fd, 5'd0, sr_m, sr_q, sr_imask, 2'd0, sr_s, sr_t};

  // pipeline registers
  ibe_t  ib0;                             // issue register (one decoded micro-op)
  (* preserve *) ebun_t e;
  mbun_t m;
  port_t m_p0, m_p1, w_p0, w_p1;
  logic  e_kill;                          // the bundle in EX was issued behind a mispredicted non-delayed branch

  // fetch queue
`ifdef FQ16
  localparam int FQ = 16;                 // halfword entries (four 64-bit windows; fps100 experiment)
`else
  localparam int FQ = 8;                  // halfword entries (two 64-bit windows)
`endif
  localparam int QB = $clog2(FQ);
  logic [28:0] fa;
  logic [1:0]  f_off;
  logic        f_halt, pz_pend;
  logic [2:0]  f_infl, f_stale, f_infl_n;
  logic [15:0] q_h  [FQ];
  logic        q_pz [FQ];
  logic        q_bf [FQ], q_jp [FQ];      // BTB: the halfword is a branch that the fetch followed to its target; the last halfword before the fetch's jump
`ifdef SH4_PIPE
  logic        ld_jp;
`endif
  logic        dq_bf, dq_bs, q_bs [FQ];                     // ... the halfword in DQ is such a branch (it needs no prediction of DEC's)
  logic [64-BTB_IB:0] bt_rq;
  logic        bt_stab, bt_we, bt_swp, bt_push, bt_pop, bt_use, bt_ent_hit;
  logic [BTB_IB-1:0] bt_wa_m, bt_sw;  logic [64-BTB_IB:0] bt_wd_m;
  logic        bt_wi, bt_wn;  logic [BTB_IB-1:0] bt_wa;  logic [64-BTB_IB:0] bt_wd;
  logic [31:0] bt_t0, bt_t1;  logic [1:0] bt_n;  logic bt_wp, bt_rp;
  wire  [31:0] bt_head = bt_rp ? bt_t1 : bt_t0;
  logic        bt_sp_v;  logic [31:1] bt_sp_t;       // a delayed branch in the last halfword of a window was followed: its slot is the next window's first halfword, then the target
  logic        bt_p3, bt_hop;                      // the request follows an entry whose delayed branch is in the window's last halfword; the request hops to the target
  logic [QB-1:0] qh, qt;
  logic [QB:0]   qc;
  logic [31:0] fpc;                       // address of the queue's head entry
  // output register of the queue: the instruction being decoded
  logic        dq_v, dq_pz;  logic [15:0] dq_ir;  logic [31:0] dq_pc;
  logic        dec_ds;                    // the next decoded instruction is a delay slot
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  // The fetch queue can supply an adjacent instruction along with the
  // normal head. Never consume a second instruction from a fresh bus beat.
  wire wide_pop;
  logic dq_pair, ib_pair;
  logic [15:0] dq_second, ib_second;
  wire pair_wait;
`else
  wire wide_pop = 1'b0;
  wire pair_wait = 1'b0;
`endif
`endif
  logic        dqds;                      // = dq_v & dec_ds, a register of its own (stall / d_go / boundary / kd start from it: one LUT less in the issue cone)

  // exception sequencing
  logic        x_start, x_fire, x_busy;
  logic [31:0] x_tgt;
  logic [1:0]  x_cnt;
  logic        sleep_q;
  logic        pipe_empty;

  // redirect requests, registered
  logic        rr_e_v, rr_i_v, rp_v, rp_wait, miss;
  logic        rr_keep;                       // the redirecting branch (rr_e_v: EX's, else rr_i_v: the issue's) has a delay slot: it is kept; a register of its own, from the same terms as rr_e_v / rr_i_v
  // static prediction in DEC (BRA / BSR, BT / BF backward): the redirect acts in the next cycle, once the delay slot is in DQ
  logic        rr_d_v, rr_d_dly, d_go, fe_dg, ib_flush, dq_keep;
  // ... and earlier still for a backward BT / BF without delay slot: predicted from the raw halfword as it is loaded into DQ
  // (a few gates and an adder), acting in the next cycle while the branch is in DQ (it stays; the fall-through is dropped)
  logic        rr_q_v, pq, fe_qg, dq_qp;  logic [31:0] rr_q_tgt;  logic [15:0] ld_ir;  logic ld_pz, ld_ds;
  // BHT: the forward BT / BF (not BT/S, BF/S: a delay slot replayed from its branch broke a random program) are predicted from a table of 64 two-bit counters (PC bits 6:1), set by the
  // branches' outcomes in EX; a backward one stays predicted taken. (Street Fighter III's integer code: forward conditional branches taken most of the
  // time cost an EX redirect each: 9 % of its cycles in the replay.) An instruction predicted in DQ keeps its prediction in DEC (dq_qp), so that EX
  // checks the prediction the fetch followed.
  logic        bht_q, bht_d;
  // a halfword that comes into DQ behind a branch that DEC predicts now or whose DEC prediction waits is on the wrong path: not predicted in DQ
  // (the DQ prediction acts before DEC's: a younger branch's would win; with the BHT a forward BT / BF right after a BT / BF from a response)
  logic        dq_after_dp;
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  // A double pop preserves the low halfword bit and always carries.
  // The single-pop path toggles it and carries when it was set.
  wire [31:2] fpc_inc = fpc[31:2] + 30'd1;
  wire [31:0] fpc_step = {(fpc[1] || wide_pop) ? fpc_inc : fpc[31:2],
                          fpc[1] ^ !wide_pop, fpc[0]};
  wire [QB-1:1] qh_inc = qh[QB-1:1] + (QB-1)'(1);
  wire [QB-1:0] qh_step = {(qh[0] || wide_pop) ? qh_inc : qh[QB-1:1],
                            qh[0] ^ !wide_pop};
`else
  wire [31:0] fpc_step = wide_pop ? fpc + 32'd4 : fpc + 32'd2;
`endif
  // Two synchronous read addresses. The instruction in DQ was fetched at
  // the last fpc. A consumed head can also jump to the queued target.
  // The late load decision selects registered outputs, never RAM addresses.
  localparam int BHT_W = 12;
  function automatic logic [BHT_W-1:0] bht_index(input logic [2*BHT_W-1:0] word);
    return word[BHT_W-1:0] ^ word[2*BHT_W-1:BHT_W];
  endfunction
  function automatic logic [1:0] bht_update(input logic [1:0] prior, input logic taken);
    return taken ? ((&prior) ? prior : prior + 2'd1) :
                   ((|prior) ? prior - 2'd1 : prior);
  endfunction
  // A BTB-tagged window jumps directly to bt_head. Use the same
  // address for the look-ahead history read, including write forwarding.
  wire [BHT_W-1:0] bht_rb = bht_index(fpc[2*BHT_W:1]);
  logic [BHT_W-1:0] bht_wa;
  logic bht_wv, bht_advance, bht_forward_a, bht_forward_b;
  logic [1:0] bht_wd, bht_previous, bht_ra_q, bht_rb_q;
  logic [1:0] bht_hold, bht_ib, bht_ex;
`ifdef SH4_PAIR
  // Compute both fall-through indices and all three bypass tests before
  // the queue finishes checking the second instruction. The late issue
  // width only selects an address and a one-bit collision result.
  wire [2*BHT_W-1:0] bht_pc1 = {fpc[1] ? fpc_inc[2*BHT_W:2] : fpc[2*BHT_W:2], ~fpc[1]};
  wire [2*BHT_W-1:0] bht_pc2 = {fpc_inc[2*BHT_W:2], fpc[1]};
  wire [BHT_W-1:0] bht_one = bht_index(bht_pc1);
  wire [BHT_W-1:0] bht_two = bht_index(bht_pc2);
  wire [BHT_W-1:0] bht_target = bht_index(bt_head[2*BHT_W:1]);
  (* keep *) wire bht_hit_one = bht_wv && (bht_wa == bht_one);
  (* keep *) wire bht_hit_two = bht_wv && (bht_wa == bht_two);
  (* keep *) wire bht_hit_target = bht_wv && (bht_wa == bht_target);
  wire [BHT_W-1:0] bht_ra = (BTBE && ld_jp) ? bht_target : (wide_pop ? bht_two : bht_one);
  wire bht_collision = (BTBE && ld_jp) ? bht_hit_target : (wide_pop ? bht_hit_two : bht_hit_one);
`else
  wire [BHT_W-1:0] bht_ra = (BTBE && ld_jp) ? bht_index(bt_head[2*BHT_W:1])
                                             : (wide_pop ? bht_index(fpc[2*BHT_W:1] + 2'd2) : bht_index(fpc[2*BHT_W:1] + 1'b1));
  wire bht_collision = bht_wv && (bht_wa == bht_ra);
`endif
  // On an address collision a separate register supplies the new value.
  // Neither mixed-port read-during-write result is consumed.
  (* ramstyle = "M10K, no_rw_check" *) logic [1:0] bht_a [1<<BHT_W];
  (* ramstyle = "M10K, no_rw_check" *) logic [1:0] bht_b [1<<BHT_W];
  initial for (int i=0; i<(1<<BHT_W); i++) begin
    bht_a[i] = '0;
    bht_b[i] = '0;
  end
  wire [1:0] bht_now = bht_forward_b ? bht_previous : bht_rb_q;
  wire [1:0] bht_next = bht_forward_a ? bht_previous : bht_ra_q;
  wire [1:0] bht_dec = bht_advance ? bht_now : bht_hold;
  assign bht_q = bht_advance ? bht_next[1] : bht_now[1];
  assign bht_d = dq_qp | bht_dec[1];
`else
  // (one bit an entry, the last outcome, in two MLAB copies read without a clock (DQ's and DEC's reads): no counters to read back, no reset;
  // the 2-bit form's 64 x 2 registers and two 64-to-1 selections were about 220 LUTs)
  (* ramstyle = "MLAB, no_rw_check" *) logic bht_a [64];
  (* ramstyle = "MLAB, no_rw_check" *) logic bht_b [64];
  assign bht_q = bht_a[fpc[6:1]];
  assign bht_d = dq_qp | bht_b[dq_pc[6:1]];
`ifndef SYNTHESIS
  initial for (int i = 0; i < 64; i++) begin bht_a[i] = 1'b0; bht_b[i] = 1'b0; end
`endif
`endif
  logic [31:0] rr_e_tgt, rr_id_tgt, rp_pc, rp_ipc;    // rr_id_tgt: target of the DEC redirect
  logic [2:0]  rp_step;  logic rp_arm;

  // FPU interface
  logic        fpu_busy, fpu_tpend, fpu_ser, fp_ser_act, fp_sz, fpu_hz, fpu_pser;  logic [3:0] fpu_dbg_hz;
  logic        fp_sz_d, sz_ok;                   // the FPSCR.SZ the decode uses (a copy that an FSCHG toggles as it is decoded) and whether it can be trusted
  logic [31:0] fpul_o, fpscr_o;

  // =====================================================================================
  //  DEC: queue head -> decoded issue-buffer entry
  // =====================================================================================
  logic [15:0] d_ir;   logic d_pz;  logic [31:0] d_pc;
  assign d_ir = dq_ir;  assign d_pz = dq_pz;  assign d_pc = dq_pc;
  uop_t dp, dsu;  logic dsl;
  // a replayed instruction resumes at the micro-op that missed (its earlier micro-ops committed): otherwise two loads of one
  // instruction that map to the same cache line would evict each other for ever
  // A multi-micro-op instruction stays in the DQ register while its micro-ops are decoded one per cycle (dstep counts them).
  logic        dq_res; logic [2:0] dstep;
  logic [2:0]  dec_step;  assign dec_step = dstep;
  logic [31:0] d_rel;
  sh4_decode dec (.ir(d_ir), .pc(d_pc), .big_endian(be_m), .up(dp), .seq_step(dec_step), .us(dsu), .seq_last(dsl), .rel(d_rel));

  // multi-micro-op instruction?  (written flat from the opcode: it selects between the two decodes below, late in DEC)
  function automatic logic seq_of(input logic [15:0] x, input logic sz);
    case (x[15:12])
      4'h0:    seq_of = (x[3:0] == 4'hF);                                                  // MAC.L
      4'h4:    seq_of = (x[3:0] == 4'h2) | (x[3:0] == 4'h3) | (x[3:0] == 4'h6) | (x[3:0] == 4'h7) |  // STS.L STC.L LDS.L LDC.L
                        (x[3:0] == 4'hB && x[7:4] == 4'h1) | (x[3:0] == 4'hC) | (x[3:0] == 4'hD) | (x[3:0] == 4'hF);  // TAS SHAD SHLD MAC.W
      4'hC:    seq_of = (x[11:10] == 2'b11);                                               // TST.B AND.B XOR.B OR.B @(R0,GBR)
      4'hF:    seq_of = sz & (x[3:0] >= 4'h6) & (x[3:0] <= 4'hC);                          // FMOV with SZ = 1
      default: seq_of = 1'b0;
    endcase
  endfunction
  logic        d_seq, d_last;
`ifdef DQ_PRE
  logic        dq_sqa, dq_sqb; logic [2:0] dq_lidx;       // DQ_PRE: the sequence decode of DQ's opcode, formed when it is loaded (FPC_SEL's data registers): d_last is no longer three levels from dq_ir
  assign d_seq  = dq_sqa | (dq_sqb & fp_sz_d);
`else
  assign d_seq  = seq_of(d_ir, fp_sz_d);
`endif
  // index of the last micro-op of a sequence, flat from the opcode (for an illegal opcode the value does not matter: it faults)
  function automatic logic [2:0] seq_lastidx(input logic [15:0] x);
    case (x[15:12])
      4'h0:    seq_lastidx = 3'd4;                                                            // MAC.L
      4'h4:    seq_lastidx = (x[3:0] == 4'hF) ? 3'd4 : (x[3:0] == 4'hB) ? 3'd3 : 3'd1;       // MAC.W, TAS.B, the rest
      4'hC:    seq_lastidx = (x[9:8] == 2'b00) ? 3'd1 : 3'd2;                                 // TST.B / AND.B XOR.B OR.B
`ifdef SH4_PIPE
      default: seq_lastidx = (x[3:0] == 4'h6 || x[3:0] == 4'h7) ? 3'd2 : 3'd1;   // FMOV, SZ = 1
`else
      default: seq_lastidx = (x[3:0] == 4'h6 || x[3:0] == 4'h7 || x[3:0] == 4'h9) ? 3'd2 : 3'd1;   // FMOV, SZ = 1
`endif
    endcase
  endfunction
`ifdef DQ_PRE
  assign d_last = ~d_seq | (dstep == dq_lidx);
`else
  assign d_last = ~d_seq | (dstep == seq_lastidx(d_ir));   // the micro-op decoded now is the instruction's last
`endif
  // the fields derived from a micro-op are formed for the plain decode and the sequence step in parallel, selected last
  function automatic ibe_t mk_ent(input uop_t uu, input logic bank, input logic pr);
    ibe_t r;
    r = '0;
    r.frf = mk_frf(uu, pr);
    r.crm = cr_rmask(uu);
    r.srw = srw_of(uu);
    r.h_tt   = touches_t(uu);
    r.h_shd  = uu.is_alu & (uu.aop == A_SHAD || uu.aop == A_SHLD);
    r.h_srr  = uu.crr & (uu.cr == CR_SR);
    r.h_maca = uu.mac_rd & (uu.mulk == MU_NONE || uu.mulk == MU_CLR);
    r.h_macb = uu.mac_rd | (uu.mulk != MU_NONE);
    r.h_mf   = uu.mulk != MU_NONE || (uu.fp && !uu.fpl && !uu.fps && !uu.crr && !uu.crw);   // irreversible starts (FP loads / stores / FPUL transfers are plain memory / control-register micro-ops)
    r.fc     = fp_class(uu);
    {r.f_rn, r.f_rm, r.f_r0, r.f_wn, r.f_ru, r.f_wu, r.f_ws, r.f_mac} = fp_flags(uu);
    r.fsw    = uu.fp & (uu.fop == F_SCHG);
`ifdef SH4_PIPE
    r.f_ov   = uu.fp & (uu.fop == F_LD || uu.fop == F_LDI0 || uu.fop == F_LDI1
                         || uu.fop == F_SCHG
                         );
`else
    r.f_ov   = uu.fp & (uu.fop == F_LD || uu.fop == F_LDI0 || uu.fop == F_LDI1);
`endif
    r.f_vx   = {uu.fp & (uu.fop == F_TRV), uu.fp & (uu.fop == F_IPR || uu.fop == F_TRV)};
    r.h_stm  = uu.is_st | (uu.mop != MO_NONE);
    r.u = uu;
    // (@Rm+: the decoder sets ALU ADD with the size as immediate: the pointer update; the address adder computes the address)
    r.pa = phys(uu.ra, bank); r.pb = phys(uu.rb, bank); r.pr = phys(6'd0, bank);
    r.pw0 = phys(uu.wd0, bank); r.pw1 = phys(uu.wd1, bank);
    r.agb = (uu.am == AM_GBRD || uu.am == AM_GBR0) ? 2'd1 : (uu.am == AM_ABS) ? 2'd2 : 2'd0;
    case (uu.am)
      AM_R0, AM_GBR0:                   r.agi = 3'd2;
      AM_DISP, AM_GBRD, AM_ABS:         r.agi = 3'd1;
      AM_PRE:                           r.agi = 3'd3;
      default:                          r.agi = 3'd0;
    endcase
    mk_ent = r;
  endfunction
  ibe_t        d_ent, d_entp, d_ents;
`ifdef SH4_PIPE
  // The scoreboard needs the register-use bits before it needs the
  // decoded operation. Bypass the full sequence and FP class decoders.
  // Steps that only form an address or finish a postincrement touch no FPR.
  wire hz_fp_group = d_ir[15:12] == 4'hF;
  wire hz_idx_addr = d_seq && d_ir[3:1] == 3'b011 && dec_step == 0;
  wire hz_post_inc = 1'b0;
  wire hz_arith = (d_ir[3:0] <= 4'h5) || d_ir[3:0] == 4'hE;
  wire hz_neg_abs_sqrt = (d_ir[3:0] == 4'hD) &&
                         (d_ir[7:4] == 4 || d_ir[7:4] == 5 || d_ir[7:4] == 6);
  wire hz_rn = hz_fp_group && (hz_arith || hz_neg_abs_sqrt);
  wire hz_rm = hz_fp_group && !hz_idx_addr && (hz_arith ||
              d_ir[3:0] == 4'h7 || d_ir[3:0] == 4'hA || d_ir[3:0] == 4'hB ||
              d_ir[3:0] == 4'hC || (d_ir[3:0] == 4'hD && d_ir[7:6] == 0 && d_ir[4]));
  wire hz_r0 = hz_fp_group && d_ir[3:0] == 4'hE;
  wire hz_wn = hz_fp_group && !hz_idx_addr && !hz_post_inc &&
              (d_ir[3:2] == 0 || d_ir[3:0] == 4'hE || hz_neg_abs_sqrt ||
               d_ir[3:0] == 4'h6 || d_ir[3:1] == 3'b100 || d_ir[3:0] == 4'hC ||
               (d_ir[3:0] == 4'hD && (d_ir[7:4] == 0 || d_ir[7:4] == 2 || d_ir[7:5] == 3'b100)));
`endif
  assign d_entp = mk_ent(dp,  bk, fpscr_o[19]);
  assign d_ents = mk_ent(dsu, bk, fpscr_o[19]);
`ifdef SH4_PIPE
  // A return can use the existing delayed redirect if PR has already
  // committed. Keep issue-time resolution for any intervening PR writer,
  // including the second micro-op of LDS.L, or a replayed branch.
  wire d_is_rts = d_ir == 16'h000b;
  wire pr_inflight = (ib0.v && (ib0.u.wpr || (ib0.u.crw && ib0.u.cr == CR_PR))) ||
                     (e.v && e.cwm[CR_PR]) ||
                     (m.v && (m.wpr || (m.cw && m.cr == CR_PR)));
  wire d_return = BP && d_is_rts && !pr_inflight && !rp_arm && !dec_ds && !d_pz;
  wire [31:0] d_redirect = d_is_rts ? pr_r : d_rel;
  wire pr_at_dec = ib0.pred && ib0.u.bk == B_RTS;
`endif
  always_comb begin
    d_ent = d_seq ? d_ents : d_entp;
`ifdef SH4_PIPE
    {d_ent.f_rn, d_ent.f_rm, d_ent.f_r0, d_ent.f_wn} = {hz_rn, hz_rm, hz_r0, hz_wn};
`endif
    d_ent.srw = d_ent.srw & ~dp.br;                       // (the delay slot of RTE must still be decoded)
    d_ent.v = 1'b1; d_ent.pc = d_pc; d_ent.ir = d_ir; d_ent.pz = d_pz; d_ent.ds = dec_ds;
    d_ent.ill = dp.ill | (dec_ds & dp.noslot) | (~FPU & dp.fpu); d_ent.priv = dp.priv; d_ent.fpud = dp.fpu;
    // static prediction: BRA / BSR, and BT / BF with a negative displacement beyond -2 (target below the branch)
`ifdef SH4_PIPE
    // A missed operand in a slot re-fetches the branch with rp_arm set.
    // Keep the existing static delayed prediction during this recovery.
    d_ent.pred = BP & dp.br & (dp.bk == B_BRA || dp.bk == B_BSR || ((dp.bk == B_BT || dp.bk == B_BF) && ((d_ir[7] && !(&d_ir[6:1])) || (bht_d && (!dp.dly || !rp_arm)))));
`else
    d_ent.pred = BP & dp.br & (dp.bk == B_BRA || dp.bk == B_BSR || ((dp.bk == B_BT || dp.bk == B_BF) && ((d_ir[7] && !(&d_ir[6:1])) || (bht_d && !dp.dly))));
`endif
    d_ent.bs   = BTBE & dq_bs;
    d_ent.bf   = BTBE & dq_bf;                              // the fetch followed this branch to its target (BTB): predicted taken, and nothing to redirect
`ifdef SH4_PIPE
    if (d_return || (BTBE & dq_bf)) d_ent.pred = 1'b1;
`else
    if (BTBE & dq_bf) d_ent.pred = 1'b1;
`endif
    d_ent.sq = d_seq; d_ent.sqstep = dec_step; d_ent.sqlast = d_last;
    d_ent.crm = crm_of(d_ir, dstep);           // flat from the opcode (= cr_rmask of the micro-op)
    d_ent.h_shd = (d_ir[15:12] == 4'h4) && (d_ir[3:1] == 3'b110) && (dstep != '0);   // SHAD / SHLD, flat from the opcode (= the micro-op's test, which is the second micro-op's only: the first is A_SHPRE): one level, not the decoder's output
    // read addresses straight from the opcode (sh4_pkg::ra_of / rb_of; equal to the decoder's where the operand is used)
    d_ent.pa = phys(ra_of(d_ir, dstep, fp_sz_d), bk); d_ent.pb = phys(rb_of(d_ir, dstep, fp_sz_d), bk);
    d_ent.pw0 = phys(wd0_of(d_ir, dstep, fp_sz_d), bk);     // the same for write port 0's destination (where wr0 is set)
`ifdef SH4_PIPE
`ifdef SH4_PAIR
    // A paired head leaves the dedicated R0 read for the tail.
    // The second operand can share it, including LVT, WB and replay.
    if (dq_pair) begin
      d_ent.pr = phys({2'b0, dq_second[15:12] == 4'h6 ? dq_second[7:4] : dq_second[11:8]}, bk);
      d_ent.pw0 = phys({2'b0, dq_second[11:8]}, bk);
      // rb_of already points at R0 for FMOV. Its ordinary load-use
      // and GPR forwarding paths are independent of the tail operand.
      if (d_ir[15:12] == 4'hF && d_ir[3:1] == 3'b011) begin
        d_ent.u.use_r0 = 1'b0;
        d_ent.u.use_b = 1'b1;
        d_ent.u.rb = 6'd0;
        d_ent.agi = 3'd4;
      end
    end
`endif
`endif
  end
`ifdef VERILATOR
`ifdef SH4_PIPE
  wire [9:0] check_fr = fp_flags(d_ent.u);
  always_ff @(posedge clk) if (!rst_any && dq_v && check_fr[9:6] !== {hz_rn,hz_rm,hz_r0,hz_wn})
    $error("sh4: scoreboard flags disagree for %h step %d",d_ir,dec_step);
`endif
  always_ff @(posedge clk) if (dq_v && !dp.ill && d_ent.h_shd != (d_seq ? d_ents.h_shd : d_entp.h_shd)) $error("h_shd disagrees with the decoder: %h", d_ir);
  always_ff @(posedge clk) if (dq_v && d_seq != (dp.seq | (dp.fmov2 & fp_sz_d))) $error("seq_of disagrees with the decoder: %h", d_ir);
  always_ff @(posedge clk) if (dq_v && d_seq && !dp.ill && d_last != dsl) $error("seq_lastidx disagrees with the decoder: %h %d", d_ir, dstep);
`endif

  // the decode of the instruction after an SR / FPSCR writer must wait for the writer to commit (bank, privilege, SZ ...)
  uop_t e_u; assign e_u = e.u;
  logic srw_pend, srw_e, srw_m;
  assign srw_e = e.v & e.ef[0];
  assign srw_m = m.v & m.srw;
`ifdef SH4_PIPE
  wire ib_take;
`ifdef SH4_PAIR
  logic pair_e, pair_m;
  logic [4:0] pair_win;
  logic [31:0] pair_base;
  logic [7:0] pair_imm;
  wire pair_launch;
  wire [4:0] pair_dst;
  // Independently reconstruct the forwarded operand for the check in EX.
  // The normal port-zero adder produces the architectural result.
  logic [1:0] pair_sel;
  wire [31:0] pair_value = pair_sel == 2'd1 ? m_p0.data :
                           pair_sel == 2'd2 ? w_p0.data :
                           pair_sel == 2'd3 ? w_p1.data : pair_base;
  wire [31:0] pair_result = pair_value + {{24{pair_imm[7]}}, pair_imm};
`endif
`endif
  logic ib0_srw;
  assign ib0_srw = ib0.v & ib0.srw;
  assign srw_pend = ib0_srw | srw_e | srw_m;

  // =====================================================================================
  //  ISS
  // =====================================================================================
  uop_t u;  assign u = ib0.u;
  logic ib0_ex;  logic [11:0] ib0_ecode;
  assign ib0_ex    = ib0.pz | ib0.ill | (ib0.priv & ~sr_md) | (ib0.fpud & sr_fd);
  assign ib0_ecode = ib0.pz ? EX_ADERR_R : (ib0.ill | (ib0.priv & ~sr_md)) ? (ib0.ds ? EX_SLOTILL : EX_ILLEGAL) : (ib0.ds ? EX_SLOTFPU : EX_FPUDIS);
  logic [11:0] cr_w_e, cr_w_m, cr_r_u;
  logic        rte_in_flight, mulk_in_e, e_ld, e_fplong, m_fplong, e_fcmp, e_fp;
`ifdef FPU_FWD_MLAB
  logic e_sq_op_q, m_pref_q;
`endif
  assign cr_r_u = ib0.crm;
`ifdef SH4_PIPE
  // Only FLOAT and FSTS read FPUL in E. Their register value is
  // already current after a writer in M. STS and the memory forms
  // still observe the original issue-stage interlock.
  function automatic logic [11:0] mem_cr_reads(input ibe_t r);
    logic [11:0] mk;
    mk = r.crm;
    if (r.f_wn && r.f_ru) mk[CR_FPUL] = 1'b0;
    mem_cr_reads = mk;
  endfunction
`endif
  always_comb begin
    cr_w_e = e.v ? e.cwm : 12'd0;
    cr_w_m = m.v ? m.cwm : 12'd0;
    rte_in_flight = (e.v & e.ef[1]) | (m.v & m.rte);
    mulk_in_e = e.v & e.ef[2];
    e_ld = e.v & e.ef[3];
    e_fplong = e.v & e.ef[5];
    e_fp = e.v & e.ef[6];
    e_fcmp = e.v & e.ef[7];
    m_fplong = m.v & m.fpl;
  end
  logic mul_busy;
  logic ex_w0;  assign ex_w0 = e.v & e.u.wr0 & ~e.exc;
  logic hz_ld, hz_cr, hz_mac, hz_fp, hz_misc, blk, need_ds, stall, iss;
  logic e_ldw;  logic [4:0] e_ldi;
  logic hz_ld_q, hz_cr_q;
`ifdef SH4_PIPE
  // A pipelined single FCMP writes T in M. A following BT or BF
  // reads it at the same time in EX. Leave the SR, delay slots,
  // serial comparisons and the FPU's own pending flag alone.
  wire cmp_branch = e_fcmp && e.u.fp && e.fcl == 2'd2 && !e_kill && !e.exc &&
                    u.br && !u.dly && (u.bk == B_BT || u.bk == B_BF);
  logic cmp_use, cmp_t;
`endif
  logic shd_a_q, shd_b_q;               // SHAD / SHLD's shift-amount hazard: the compares of its register against MEM's load port / EX's write port, made a clock ahead
  assign e_ldw = e.v & e.ef[4];
  assign e_ldi = e.pw1;
  always_comb begin
    hz_ld  = hz_ld_q;                    // (a register: the compare of the issue register's sources with EX's load destination, made a clock ahead)
    hz_cr  = hz_cr_q;                    // (a register: the same AND-OR, made a clock ahead below)
    hz_mac = (ib0.h_maca & (mul_busy | mulk_in_e))
           | (ib0.h_macb & (cr_w_e[CR_MACH] | cr_w_e[CR_MACL] | cr_w_m[CR_MACH] | cr_w_m[CR_MACL]));
    hz_fp  = fpu_hz | (u.fp & u.fe & fpu_ser & ~pipe_empty)
`ifdef SH4_PIPE
           | (ib0.h_tt & (fpu_tpend | (e_fcmp & ~cmp_branch)));
`else
           | (ib0.h_tt & (fpu_tpend | e_fcmp));
`endif
    // irreversible starts (multiplier, FPU) and stores/maintenance when the store path is full
`ifdef FPU_FWD_MLAB
    // A store or PREF in E can replay when a queue is draining, or
    // when a PREF in M starts the burst now. An irreversible younger
    // operation would execute before replay reaches E and then twice.
    hz_misc = (ib0.h_mf & (e_ld | (e.v & e_sq_op_q & (dw_sqbusy | m_pref_q)))) | (ib0.h_stm & dw_full)
`else
    hz_misc = (ib0.h_mf & e_ld) | (ib0.h_stm & dw_full)
`endif
            // STC SR reads T / M / Q at issue: a writer of them in EX or MEM is waited for
            | (ib0.h_srr & ((e.v & (e.u.wr_t | e.u.wr_mq)) | (m.v & (m.t_we | m.mq_we))))
            // the shift amount of SHAD / SHLD is read at issue: a load in MEM (or a producer in EX, which the sequence excludes) waits
            | (ib0.h_shd & ((m_p1.en & shd_a_q) | shd_b_q));
  end
  assign need_ds = u.br & u.dly & ~ib0_ex;
  logic rr_any;  assign rr_any = rr_e_v | rr_i_v | rp_v;
  logic irq_hold;
  assign blk = srw_e | srw_m | (ib0.ds & rte_in_flight);
`ifdef SH4_PIPE
  assign stall = blk | (~ib0_ex & (hz_ld | hz_cr | hz_mac | hz_fp | hz_misc | pair_wait)) | (need_ds & ~dqds);
`else
  assign stall = blk | (~ib0_ex & (hz_ld | hz_cr | hz_mac | hz_fp | hz_misc)) | (need_ds & ~dqds);
`endif
  // after a redirect request only the pending delay slot may still issue
  // (an issue in the cycle an exception starts is harmless: EX is cleared and ib0 is discarded when the exception fires)
  // (iss_b: the issue condition without its late terms - the stall and the interrupt's hold, each three LUT levels from registers; the terms that
  //  follow iss - dec_take, dq_load - are formed apart from the registered part and the late ones (the redirect, the hold, the stall) come last)
  logic iss_b;
  assign iss_b = ib0.v & ~x_busy & ~sleep_q & ~fp_ser_act & ~(rr_any & ~(ib0.ds & rr_keep & ~rp_v)) & ~rp_wait;
  assign iss = iss_b & ~irq_hold & ~stall;
  logic pop;  assign pop = iss;
  logic [4:0] dbg_ifop;  assign dbg_ifop = ib0.u.fop;
  logic dbg_ib0_v;  assign dbg_ib0_v = ib0.v;   // (observation: the simulation's issue-slot accounting)

  // ---- register file read (bypass from the write-back stage), forwarding selects (registered)
  logic [14:0]  rd_idx;  logic [95:0] rd_q;
  logic [31:0]  bva, bvb, bvr;
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  // MOV #imm,Rn, ADD #imm,Rn, and MOV Rm,Rn use a single independent
  // read port. The other three ports keep serving the oldest instruction.
  wire [15:0] pair_ir = ib_second;
  wire pair_movi = pair_ir[15:12] == 4'hE;
  wire pair_addi = pair_ir[15:12] == 4'h7;
  wire pair_movr = pair_ir[15:12] == 4'h6 && pair_ir[3:0] == 4'h3;
  wire [4:0] pair_src = phys({2'b0, pair_movr ? pair_ir[7:4] : pair_ir[11:8]}, bk);
  assign pair_dst = phys({2'b0, pair_ir[11:8]}, bk);
  wire [31:0] pair_byp;
`endif
`endif
  assign rd_idx = {ib0.pr, ib0.pb, ib0.pa};     // (during an exception the R0 port reads R15 for SGR: see x_start)
  // The R0 port's index does not depend on the instruction (R0 of the bank at decode; R15 while an exception starts), so its
  // write-back bypass compares and its live-value select are prepared a clock earlier, for both cases of the issue register
  // (loaded at the last edge: R0 of the bank then; held: its own index), and the late 'loaded' flag picks one.  The value is
  // not used in the clock after x_start (the index has just been forced to R15; SGR is taken one clock later, at x_fire).
  logic [31:0] lvt_nx;
  logic        r_ld, r_h0l, r_h1l, r_lsl, r_h0h, r_h1h, r_lsh, r_h0, r_h1;
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  wire [4:0] r0_dec = d_ent.pr;
`else
  wire  [4:0]  r0_dec = {1'b0, bk, 3'b000};          // = phys(0, bk), what DEC loads into ib0.pr
`endif
`else
  wire  [4:0]  r0_dec = {1'b0, bk, 3'b000};          // = phys(0, bk), what DEC loads into ib0.pr
`endif
  always_ff @(posedge clk) begin
`ifdef SH4_PIPE
    r_ld  <= ib_take;
`else
    r_ld  <= dec_take;
`endif
    r_h0l <= (m_p0.idx == r0_dec); r_h1l <= (m_p1.idx == r0_dec); r_lsl <= lvt_nx[r0_dec];
    r_h0h <= (m_p0.idx == ib0.pr); r_h1h <= (m_p1.idx == ib0.pr); r_lsh <= lvt_nx[ib0.pr];
  end
  assign r_h0 = r_ld ? r_h0l : r_h0h;
  assign r_h1 = r_ld ? r_h1l : r_h1h;
  sh4_regfile #(.NR(3)) rf (.clk(clk), .rd_idx(rd_idx), .rd_data(rd_q), .ls_ext(3'b100), .ls({r_ld ? r_lsl : r_lsh, 2'b00}), .lvt_nx(lvt_nx),
    .we0(w_p0.en), .wi0(w_p0.idx), .wd0(w_p0.data), .we1(w_p1.en), .wi1(w_p1.idx), .wd1(w_p1.data));
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  assign pair_byp = bvr;
`endif
`endif
  sh4_byp byp_a (.idx(ib0.pa), .rfv(rd_q[31:0]),   .s0(w_p0), .s1(w_p1), .q(bva));
  sh4_byp byp_b (.idx(ib0.pb), .rfv(rd_q[63:32]),  .s0(w_p0), .s1(w_p1), .q(bvb));
  assign bvr = (w_p1.en & r_h1) ? w_p1.data : (w_p0.en & r_h0) ? w_p0.data : rd_q[95:64];
`ifdef VERILATOR
  // reference: the register file as a plain array, read with the write-back bypass
  logic [31:0] rf_ref [32];
  function automatic logic [31:0] rf_rd(input logic [4:0] i);
    rf_rd = (w_p1.en && w_p1.idx == i) ? w_p1.data : (w_p0.en && w_p0.idx == i) ? w_p0.data : rf_ref[i];
  endfunction
  always_ff @(posedge clk) begin
    if (w_p0.en) rf_ref[w_p0.idx] <= w_p0.data;
    if (w_p1.en) rf_ref[w_p1.idx] <= w_p1.data;
    if (!rst_any && x_cnt != 2'd2 && bvr != rf_rd(ib0.pr)) $error("R0 port: prepared selects disagree: %h %h", bvr, rf_rd(ib0.pr));
    if (!rst_any && (bva != rf_rd(ib0.pa) || bvb != rf_rd(ib0.pb))) $error("register read disagrees with the reference");
  end
`endif

  function automatic logic [1:0] fsel(input logic [4:0] idx, input logic ex_w0, input logic [4:0] ex_i0,
                                      input port_t mp0, input port_t mp1);
    // producer in EX (result will be in M port 0), producer in MEM (result will be in W port 0/1)
    logic s_m0, s_w1, s_w0;
    s_m0 = ex_w0 && (ex_i0 == idx);
    s_w1 = mp1.en && (mp1.idx == idx);
    s_w0 = mp0.en && (mp0.idx == idx);
    fsel = s_m0 ? 2'd1 : s_w1 ? 2'd3 : s_w0 ? 2'd2 : 2'd0;
  endfunction
  // control-register read at issue (STC / STS): the writers have committed (hz_cr, hz_mac, hz_fp; T / M / Q: hz_misc)
  logic [31:0] cr_iss;
  always_comb begin
    case (u.cr)
      CR_SR:   cr_iss = sr_val;
      CR_GBR:  cr_iss = gbr;      CR_VBR:  cr_iss = vbr;     CR_SSR:  cr_iss = ssr;   CR_SPC: cr_iss = spc;
      CR_SGR:  cr_iss = sgr;      CR_DBR:  cr_iss = dbr;     CR_MACH: cr_iss = mach;  CR_MACL: cr_iss = macl;
      CR_PR:   cr_iss = pr_r;     CR_FPUL: cr_iss = fpul_o;  CR_FPSCR:cr_iss = fpscr_o;
      default: cr_iss = 32'd0;
    endcase
  end
  ebun_t e_n;
  // register-indirect targets known at issue: RTS (PR is current: the control-register hazard holds it until writers commit),
  // JMP / JSR when the register needs no forwarding; they redirect from here like the statically predicted branches
  logic jp_iss;
  always_comb begin
    e_n = '0;
    e_n.v = iss;
`ifdef SH4_PIPE
    e_n.u = u; e_n.pc = ib0.pc; e_n.isds = ib0.ds; e_n.last = ib0.sqlast; e_n.exc = ib0_ex; e_n.ecode = ecode_c(ib0_ecode);
`else
    e_n.u = u; e_n.pc = ib0.pc; e_n.isds = ib0.ds; e_n.last = ib0.sqlast; e_n.exc = ib0_ex; e_n.ecode = ecode_c(ib0_ecode); e_n.pred = ib0.pred | jp_iss;
`endif
    e_n.pw0 = ib0.pw0; e_n.pw1 = ib0.pw1; e_n.cwm = cr_wmask(u); e_n.adc = adder_ctl(u.aop); e_n.bf = ib0.bf; e_n.bs = ib0.bs;
    e_n.ef = {u.fop == F_CMPEQ || u.fop == F_CMPGT, u.fp, u.fe | u.fpl, u.wr1, u.is_ld, u.mulk != MU_NONE, u.br && u.bk == B_RTE, srw_of(u)};
`ifdef SH4_PIPE
`ifdef SH4_PAIR
    // Older instruction owns MEM and has no port-0 result. Its ordinary
    // kill, exception and replay logic now covers the second result too.
    // Both addresses are known in decode, independent of launch timing.
    if (ib_pair) e_n.u.wr0 = 1'b1;
`endif
`endif
    e_n.ef[7:4] = e_n.ef[7:4] & {4{~ib0_ex}};
    e_n.fcl = (ib0.fc == 3'd2) ? (fpu_pser ? 2'd0 : 2'd2) : (ib0.fc == 3'd1) ? 2'd1 : 2'd0;
`ifdef FPUSHARE_FLOAT
    // (FPUSHARE: fkd = {FTRC, FLOAT} of a pipelined op: they run on the FMA unit, docs/fpushare.md)
`ifdef FPUSHARE_FTRC
    e_n.fkd = {u.fop == F_FTRC, u.fop == F_FLOAT};
    e_n.fmo = (u.fop == F_ADD || u.fop == F_FTRC) ? 2'd0 : (u.fop == F_SUB) ? 2'd1 : (u.fop == F_MUL) ? 2'd2 : 2'd3;
`else
    e_n.fkd = {1'b0, u.fop == F_FLOAT};
    e_n.fmo = (u.fop == F_ADD) ? 2'd0 : (u.fop == F_SUB) ? 2'd1 : (u.fop == F_MUL) ? 2'd2 : 2'd3;
`endif
`else
    e_n.fkd = (u.fop == F_ADD || u.fop == F_SUB || u.fop == F_MUL || u.fop == F_MAC) ? 2'd1 : (u.fop == F_FLOAT || u.fop == F_FTRC) ? 2'd2 : 2'd0;
    e_n.fmo = (u.fop == F_ADD) ? 2'd0 : (u.fop == F_SUB) ? 2'd1 : (u.fop == F_MUL) ? 2'd2 : 2'd3;
`endif
    e_n.ftr = (u.fop == F_FTRC);
    e_n.fxq = iss & u.fp & ~((ib0.fc == 3'd1) | ((ib0.fc == 3'd2) & ~fpu_pser));
    e_n.fov = ib0.f_ov;
    e_n.fsw = ib0.fsw;
`ifdef FPUSHARE_FTRC
    e_n.fsf = iss & (ib0.fc == 3'd2) & ~fpu_pser & (u.fop == F_ADD || u.fop == F_SUB || u.fop == F_MUL || u.fop == F_MAC || u.fop == F_FLOAT || u.fop == F_FTRC);
    e_n.fsm = 1'b0;
`elsif FPUSHARE_FLOAT
    e_n.fsf = iss & (ib0.fc == 3'd2) & ~fpu_pser & (u.fop == F_ADD || u.fop == F_SUB || u.fop == F_MUL || u.fop == F_MAC || u.fop == F_FLOAT);
    e_n.fsm = iss & (ib0.fc == 3'd2) & ~fpu_pser & (u.fop == F_FTRC);
`else
    e_n.fsf = iss & (ib0.fc == 3'd2) & ~fpu_pser & (u.fop == F_ADD || u.fop == F_SUB || u.fop == F_MUL || u.fop == F_MAC);
    e_n.fsm = iss & (ib0.fc == 3'd2) & ~fpu_pser & (u.fop == F_FLOAT || u.fop == F_FTRC);
`endif
    // address generation operands are arranged here so that the load / store unit adds two registered-select values:
    // base = register / GBR / zero, index = R0 / displacement / minus size / zero, store data from R0 when asked
    e_n.va = (ib0.agb == 2'd1) ? gbr : (ib0.agb == 2'd2) ? 32'd0 : bva;
    e_n.sa = (ib0.agb != 2'd0) ? 2'b00 : fsel(ib0.pa, ex_w0, e.pw0, m_p0, m_p1);
    e_n.vb = u.b_imm ? u.imm : u.sd_r0 ? bvr : bvb;
    e_n.sb = u.b_imm ? 2'b00 : u.sd_r0 ? fsel(ib0.pr, ex_w0, e.pw0, m_p0, m_p1) : fsel(ib0.pb, ex_w0, e.pw0, m_p0, m_p1);
    case (ib0.agi)
`ifdef SH4_PIPE
      3'd4: begin e_n.vr = bvb; e_n.sr = fsel(ib0.pb, ex_w0, e.pw0, m_p0, m_p1); end
`endif
      3'd2:    begin e_n.vr = bvr;                              e_n.sr = fsel(ib0.pr, ex_w0, e.pw0, m_p0, m_p1); end
`ifdef SH4_PIPE
      3'd1: begin
        e_n.vr = u.imm;
        // Paired postincrement, second beat. The address unit reads Rm+4
        // while the otherwise idle integer adder writes Rm+8.
        if (u.fpl && u.wr0) e_n.vr[3:2] = 2'b01;
        e_n.sr = 2'b00;
      end
`else
      3'd1:    begin e_n.vr = u.imm;                            e_n.sr = 2'b00; end
`endif
      3'd3:    begin e_n.vr = (u.sz == 2'd0) ? 32'hFFFFFFFF : (u.sz == 2'd1) ? 32'hFFFFFFFE : 32'hFFFFFFFC; e_n.sr = 2'b00; end
      default: begin e_n.vr = 32'd0;                            e_n.sr = 2'b00; end
    endcase
    if (u.br) begin     // branch target = va + vr (the address adder), arranged here
      e_n.vr = (u.bk == B_BRAF || u.bk == B_BSRF) ? ib0.pc + 32'd4 : 32'd0; e_n.sr = 2'b00;
      case (u.bk)
        B_JMP, B_JSR, B_BRAF, B_BSRF, B_TRAPA: ;
        B_RTS:          begin e_n.va = pr_r; e_n.sa = 2'b00; end
        B_RTE:          begin e_n.va = spc;  e_n.sa = 2'b00; end
        default:        begin e_n.va = u.imm; e_n.sa = 2'b00; end
      endcase
    end
    e_n.sa2 = e_n.sa; e_n.sb2 = e_n.sb; e_n.sqs = ib0.sqstep; e_n.sal = {4{e_n.sa}}; e_n.sbl = {4{e_n.sb}};
    // the ALU's second operand: a control register read now (STC / STS: the ALU moves it), minus the size for @-Rn (the ALU
    // forms the new pointer), otherwise vb.  The result select then has three inputs (adder, shifter, other ALU ops).
    e_n.vba = e_n.vb;
    if (u.crr) begin e_n.vba = cr_iss; e_n.sbl = 8'd0; e_n.u.aop = A_MOV; end
    if (is_memop(u) && u.am == AM_PRE) begin e_n.vba = e_n.vr; e_n.sbl = 8'd0; e_n.u.aop = A_ADD; end
    begin
      logic [31:0] shb;                          // Rm with the MEM-stage result bypassed (only bits 31 and 4:0 are used)
      shb = (m_p0.en && m_p0.idx == ib0.pb) ? m_p0.data : bvb;
      e_n.shn = shb[31]; e_n.sha = shb[31] ? ~shb[4:0] : shb[4:0]; e_n.shf = shb[31] & (e_n.u.aop == A_SHAD);
    end
`ifdef SH4_PIPE
    jp_iss = u.br & (((u.bk == B_RTS) && !pr_at_dec) | ((u.bk == B_JMP || u.bk == B_JSR) && fsel(ib0.pa, ex_w0, e.pw0, m_p0, m_p1) == 2'b00));
`else
    jp_iss = u.br & ((u.bk == B_RTS) | ((u.bk == B_JMP || u.bk == B_JSR) && fsel(ib0.pa, ex_w0, e.pw0, m_p0, m_p1) == 2'b00));
`endif
    e_n.pred = ib0.pred | jp_iss;
    begin
      logic s_sum, s_shd;
      s_sum = (u.aop == A_ADD) | (u.aop == A_ADDC) | (u.aop == A_ADDV) | (u.aop == A_SUB) | (u.aop == A_SUBC) | (u.aop == A_SUBV) |
              (u.aop == A_NEG) | (u.aop == A_NEGC) | (u.aop == A_DT) | (u.aop == A_DIV1);
      s_shd = (u.aop == A_SHAD) | (u.aop == A_SHLD);
      e_n.ts = 16'd0;
      if (u.is_alu) case (u.aop)
        A_ADDC:          e_n.ts[0] = 1'b1;
        A_SUBC, A_NEGC:  e_n.ts[1] = 1'b1;
        A_ADDV, A_SUBV:  e_n.ts[2] = 1'b1;
        A_DT:            e_n.ts[3] = 1'b1;
        A_DIV1:          e_n.ts[4] = 1'b1;
        default:         e_n.ts[5] = 1'b1;
      endcase
      else case (u.aop)
        M_EQ:  e_n.ts[6] = 1'b1;   M_HS:  e_n.ts[7] = 1'b1;   M_GE:  e_n.ts[8] = 1'b1;   M_HI:  e_n.ts[9] = 1'b1;
        M_GT:  e_n.ts[10] = 1'b1;  M_PZ:  e_n.ts[11] = 1'b1;  M_PL:  e_n.ts[12] = 1'b1;  M_STR: e_n.ts[13] = 1'b1;
        M_TST: e_n.ts[14] = 1'b1;  M_SETT: e_n.ts[15] = 1'b1; default: ;
      endcase
      if (is_memop(u))   e_n.rs = 6'b000001;                     // @Rm+ / @-Rn: the pointer from the adder
      else if (u.is_alu) e_n.rs = s_sum ? 6'b000001 : s_shd ? 6'b000010 : 6'b000100;
      else if (u.crr)    e_n.rs = 6'b000100;                     // the control register, moved by the ALU
      else               e_n.rs = 6'b000000;
`ifdef SH4_PIPE
`ifdef SH4_PAIR
      // No eligible head writes a pointer. Comparisons still use ts.
      if (ib_pair) e_n.rs = 6'b001000;
      if (ib_pair) begin
        // A memory op uses the address adder and the store operand.
        // MT compares those same operands. Neither needs the ALU adder.
        e_n.rs[0] = 1'b1;
        e_n.adc = adder_ctl(A_ADD);
        e_n.sal = 8'd0;
        e_n.vba = pair_movi ? 32'd0 : pair_byp;
        e_n.sbl = pair_movi ? 8'd0 : {4{fsel(ib0.pr, ex_w0, e.pw0, m_p0, m_p1)}};
      end
`endif
`endif
    end
  end

  // ISS-stage branch events
  logic br_iss;  logic [31:0] ri_tgt;
  assign br_iss = iss & u.br & ~ib0_ex & jp_iss;              // (the static predictions redirect from DEC)
  // The target of such a branch is not kept in a register of its own: in the clock its redirect acts the branch is in EX and
  // its target is e.va (PR, or the register read at issue, which needed no forwarding).
  assign ri_tgt = (u.bk == B_RTS) ? pr_r : bva;               // (for the check below)
`ifdef VERILATOR
  logic [31:0] ri_chk;
`ifdef SH4_PIPE
  logic [31:0] saved_pr;
  always_ff @(posedge clk) begin
    if (dec_take && d_return) saved_pr <= pr_r;
    if (!rst_any && iss && u.br && !ib0_ex && pr_at_dec) begin
      if (jp_iss || saved_pr !== pr_r) $error("early RTS did not use committed PR");
      if (!ib0.u.dly || ib0.ir != 16'h000b) $error("early RTS decode");
    end
    if (!rst_any && dec_take && d_return && !(dp.br && dp.bk == B_RTS && dp.dly))
      $error("bad RTS classification");
  end
`endif
  always_ff @(posedge clk) begin
    ri_chk <= ri_tgt;
    if (!rst_any && rr_i_v && (e.va != ri_chk || e.sa2 != 2'b00)) $error("ISS redirect: e.va is not the target: %h %h", e.va, ri_chk);
  end
`endif

  // =====================================================================================
  //  EX
  // =====================================================================================
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  logic [31:0] alu_va;
  always_ff @(posedge clk)
    alu_va <= ib_pair ? (pair_movr ? 32'd0 : {{24{pair_ir[7]}}, pair_ir[7:0]}) : e_n.va;
`else
  wire [31:0] alu_va = e.va;
`endif
`endif
  logic [31:0] opa, opb, opr, opa2, opb2;     // opa / opb: ALU and compare; opa2 / opb2: address, branch, multiplier, store data
  always_comb begin
    for (int k = 0; k < 4; k++) begin          // one select copy per byte lane
`ifdef SH4_PIPE
      case (e.sal[2*k +: 2]) 2'd0: opa[8*k +: 8] = alu_va[8*k +: 8]; 2'd1: opa[8*k +: 8] = m_p0.data[8*k +: 8];
`else
      case (e.sal[2*k +: 2]) 2'd0: opa[8*k +: 8] = e.va[8*k +: 8]; 2'd1: opa[8*k +: 8] = m_p0.data[8*k +: 8];
`endif
                             2'd2: opa[8*k +: 8] = w_p0.data[8*k +: 8]; default: opa[8*k +: 8] = w_p1.data[8*k +: 8]; endcase
      case (e.sbl[2*k +: 2]) 2'd0: opb[8*k +: 8] = e.vba[8*k +: 8]; 2'd1: opb[8*k +: 8] = m_p0.data[8*k +: 8];
                             2'd2: opb[8*k +: 8] = w_p0.data[8*k +: 8]; default: opb[8*k +: 8] = w_p1.data[8*k +: 8]; endcase
    end
    case (e.sa2) 2'd0: opa2 = e.va; 2'd1: opa2 = m_p0.data; 2'd2: opa2 = w_p0.data; default: opa2 = w_p1.data; endcase
    case (e.sb2) 2'd0: opb2 = e.vb; 2'd1: opb2 = m_p0.data; 2'd2: opb2 = w_p0.data; default: opb2 = w_p1.data; endcase
    case (e.sr) 2'd0: opr = e.vr; 2'd1: opr = m_p0.data; 2'd2: opr = w_p0.data; default: opr = w_p1.data; endcase
  end
  wire ev = e.v & ~e_kill & ~e.exc;

  // T / M / Q as seen by EX (the instruction in MEM may change them)
  logic t_f, m_f, q_f;
  always_comb begin
    t_f = sr_t; m_f = sr_m; q_f = sr_q;
    if (m.v && m.t_we)  t_f = m.t_val;
    if (m.v && m.mq_we) begin m_f = m.m_val; q_f = m.q_val; end
  end

  logic [31:0] alu_b, alu_res, alu_sum, alu_shd, alu_oth;  logic alu_tsum, alu_toth, a_tc, a_tv, a_tdt, a_td1;
  logic c_eq, c_ge, c_pz, c_pl, c_str, c_tst;  logic alu_t, alu_m, alu_q;
  assign alu_b = opb;                       // immediates are put in the operand at issue
  sh4_alu alu (.op(e.u.aop), .a(opa), .b(alu_b), .c_inv(e.adc[5]), .c_zero(e.adc[4]), .c_ones(e.adc[3]), .c_div(e.adc[2]), .sh_neg(e.shn), .sh_sgn(e.shf), .sh_amt(e.sha), .c_cin(e.adc[1:0]), .rs_shd(e.rs[1]), .rs_oth(e.rs[2]), .t_in(t_f), .m_in(m_f), .q_in(q_f), .res(alu_res), .res_sum(alu_sum), .res_shd(alu_shd), .res_oth(alu_oth), .t_out(alu_t), .t_sum(alu_tsum), .t_oth(alu_toth), .t_c(a_tc), .t_v(a_tv), .t_dt(a_tdt), .t_d1(a_td1), .m_out(alu_m), .q_out(alu_q));
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  sh4_mt  mt  (.a(opa2), .b(opb2), .sgn(e.ts[8] | e.ts[10]), .strict(e.ts[9] | e.ts[10]), .c_eq, .c_ge, .c_pz, .c_pl, .c_str, .c_tst);
`else
  sh4_mt  mt  (.a(opa), .b(alu_b), .sgn(e.ts[8] | e.ts[10]), .strict(e.ts[9] | e.ts[10]), .c_eq, .c_ge, .c_pz, .c_pl, .c_str, .c_tst);
`endif
`else
  sh4_mt  mt  (.a(opa), .b(alu_b), .sgn(e.ts[8] | e.ts[10]), .strict(e.ts[9] | e.ts[10]), .c_eq, .c_ge, .c_pz, .c_pl, .c_str, .c_tst);
`endif

  // address generation: one adder, registered operand selects (the arrangement is made at issue)
  logic [31:0] ls_ea, ls_sd;
  logic        ls_aerr, ls_user_viol;
  logic [31:0] fpu_st_data;
  assign ls_ea   = opa2 + opr;
  assign ls_sd   = e.u.fps ? fpu_st_data : opb2;
  // region of the address: "slice of a + b == K" without waiting for the carry chain.  With d = x ^ y ^ K, the sum of the slice
  // (carry in c) equals K exactly when d[0] == c and d[i+1] == majority(x[i], y[i], d[i]) = (x & y | (x ^ y) & ~K)[i].
  function automatic logic sum_eq24(input logic [23:0] x, input logic [23:0] y, input logic c, input logic [23:0] k);
    logic [23:0] d, g;
    d = x ^ y ^ k; g = (x & y) | ((x ^ y) & ~k);
    sum_eq24 = (d == {g[22:0], c});
  endfunction
  // (16-bit slice: the carry out of the slice is dropped, as in the adder: x + y + c = K mod 2^16, for a negative index such as the @-Rn pre-decrement)
  function automatic logic sum_eq16(input logic [15:0] x, input logic [15:0] y, input logic c, input logic [15:0] k);
    logic [15:0] d, g;
    d = x ^ y ^ k; g = (x & y) | ((x ^ y) & ~k);
    sum_eq16 = (d == {g[14:0], c});
  endfunction
  logic ls_core_sel, ls_creg_sel, ls_pg24, ls_pg16;  logic [8:0] ls_lo8;  logic [16:0] ls_lo16;
  assign ls_lo8  = {1'b0, opa2[7:0]} + {1'b0, opr[7:0]};
  assign ls_lo16 = {1'b0, opa2[15:0]} + {1'b0, opr[15:0]};
  assign ls_pg24 = sum_eq24(opa2[31:8], opr[31:8], ls_lo8[8], 24'hFF0000);               // ls_ea[31:8]  == FF0000
  assign ls_pg16 = sum_eq16(opa2[31:16], opr[31:16], ls_lo16[16], 16'hFF00);  // ls_ea[31:16] == FF00
  assign ls_core_sel = ls_pg24 && (ls_ea[7:2] == 6'h03 || ls_ea[7:2] == 6'h08 || ls_ea[7:2] == 6'h09 || ls_ea[7:2] == 6'h0A);
  // (the cache-array window F0000000-F7FFFFFF is not built: its loads read 0 and its stores are dropped, like the rest of P4)
  assign ls_creg_sel = ls_pg16 && !ls_core_sel;
  assign dr_regpg = ls_pg24;
`ifdef VERILATOR
  always_ff @(posedge clk) if (dr_req && (ls_pg24 != (ls_ea[31:8] == 24'hFF0000) || ls_pg16 != (ls_ea[31:16] == 16'hFF00)))
    $error("region compare: %h", ls_ea);
`endif
  assign ls_user_viol = ~sr_md & ls_ea[31] & (ls_ea[31:26] != 6'b111000);
  assign ls_aerr = ev & is_memop(e.u) & (((e.u.is_ld | e.u.is_st) & ((e.u.sz == 2'd1 && ls_ea[0]) || (e.u.sz == 2'd2 && ls_ea[1:0] != 2'b00)))
                      | ((e.u.is_ld | e.u.is_st | e.u.mop == MO_OCBI | e.u.mop == MO_OCBP | e.u.mop == MO_PREF) & ls_user_viol));
  logic [31:0] st_data_l;  logic [3:0] st_be_l;
  always_comb begin
    case (e.u.sz)
      2'd0: begin st_data_l = {4{ls_sd[7:0]}}; st_be_l = 4'b0001 << ls_ea[1:0]; end
      2'd1: begin st_data_l = be_m ? {2{bswap16(ls_sd[15:0])}} : {2{ls_sd[15:0]}}; st_be_l = ls_ea[1] ? 4'b1100 : 4'b0011; end
      default: begin st_data_l = be_m ? bswap32(ls_sd) : ls_sd; st_be_l = 4'b1111; end
    endcase
  end
  assign dr_req  = ev & is_memop(e.u);       // speculative: faults and on-chip registers are sorted out in MEM
  assign dr_st   = ~e.u.is_ld;
  assign dr_addr = ls_ea;
  assign dr_size = e.u.sz;

  // control-register read

  // branch resolution (EX); the redirect itself is registered
  logic        br_v, br_jump, br_cond, br_taken, br_redir;
  logic [31:0] br_tgt_act, br_fall, re_tgt;
  // EX's one PC adder: the fall-through of a branch (pc + 4 with a delay slot, else pc + 2) and, for an FP instruction in a delay slot, the branch's
  // address (pc - 2: what SPC takes when the FPU raises an exception for it)
  logic [31:0] e_pcd;
  always_comb e_pcd = e.pc + (e.u.dly ? 32'd4 : e.u.fp ? 32'hFFFF_FFFE : 32'd2);
  assign br_v    = ev & e.u.br & (e.u.bk != B_TRAPA);
  assign br_jump = (e.u.bk == B_JMP) | (e.u.bk == B_JSR) | (e.u.bk == B_RTS) | (e.u.bk == B_BRAF) | (e.u.bk == B_BSRF) | (e.u.bk == B_RTE);
  assign br_cond = (e.u.bk == B_BT) | (e.u.bk == B_BF);
  always_comb begin
    case (e.u.bk)
`ifdef SH4_PIPE
      B_BT:    br_taken =  (cmp_use ? cmp_t : t_f);
      B_BF:    br_taken = ~(cmp_use ? cmp_t : t_f);
`else
      B_BT:    br_taken = t_f;
      B_BF:    br_taken = ~t_f;
`endif
      default: br_taken = 1'b1;
    endcase
    br_tgt_act = ls_ea;                        // the operands were arranged at issue
    br_fall = e_pcd;
  end
  assign br_redir = br_v & ((br_jump & ~e.pred) | (br_cond & (br_taken != e.pred)));
  // (observation, simulation statistics: the branch in EX and what the front end predicted)
  logic [11:0] dbg_br;
  assign dbg_br = {br_v & (e.u.bk == B_RTS), br_v & (e.u.bk == B_JMP || e.u.bk == B_JSR), br_v & (e.u.bk == B_BRAF || e.u.bk == B_BSRF || e.u.bk == B_BSR || e.u.bk == B_BRA), br_v & br_cond, e.u.dly, br_taken,
                   e.pred, e.va < e.pc, br_redir, 3'd0};
`ifndef SH4_PIPE
  logic       bht_wv, bht_wt;  logic [5:0] bht_wa;
  always_ff @(posedge clk) begin
    bht_wv <= br_v & br_cond & ~rst_any; bht_wt <= br_taken; bht_wa <= e.pc[6:1];
    if (bht_wv) begin bht_a[bht_wa] <= bht_wt; bht_b[bht_wa] <= bht_wt; end
  end
`endif
  assign re_tgt   = br_taken ? br_tgt_act : br_fall;

  // multiplier
  logic        mul_start, mul_wr_h, mul_wr_l;
  logic [31:0] mul_wd;
  // (no load can be in MEM behind a multiply or FP operation in EX: they do not issue while a load is in EX, hz_misc; so a miss
  // never cancels them, only an exception or a replay flush)
  assign mul_start = ev & (e.u.mulk != MU_NONE) & ~x_start & ~rp_v;
  sh4_mul mulu (.clk(clk), .rst(rst_any), .start(mul_start), .kind(e.u.mulk), .a(opa2), .b(opb2), .sbit(sr_s),
                .wr_h(mul_wr_h), .wr_l(mul_wr_l), .wdata(mul_wd), .mach(mach), .macl(macl), .busy(mul_busy));

  // FPU
  logic        fp_go, fpu_ld_v, fpul_wr, fpscr_wr, fpu_t_we, fpu_t_val, fpu_exc_v, fpu_exc_ack;
  logic [4:0]  fpu_ld_fn;
`ifdef SH4_PIPE
  always_ff @(posedge clk)
    cmp_use <= !rst_any && iss && !x_start && !rp_v && !ib0_ex && cmp_branch;
  assign cmp_t = fpu_t_val;
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst_any && cmp_use && br_v &&
      (!fpu_t_we || !br_cond || e.u.dly || (m.v && m.t_we)))
    $error("FCMP branch forwarded without a unique T write");
`endif
`endif
  logic [31:0] fpu_exc_pc, fpu_cw_data;
  logic [31:0] ld_val;
  assign fp_go = ev & e.u.fp;                 // acted on one cycle later, unless flushed meanwhile (kill)
  logic [87:0] fpu_xf;
  logic        fpu_t_we_f, fpu_t_val_f;
`ifdef WI_FPUFAST
  logic        fpu_qsc;
`endif
`ifdef WI_FPUFAST
  // FCMP's T write is a one-tick pulse of the fast clock: held until the core's next edge
  logic tw_s, tv_s;
  always_ff @(posedge fclk) if (ft0) tw_s <= 1'b0; else if (fpu_t_we_f) begin tw_s <= 1'b1; tv_s <= fpu_t_val_f; end
  assign fpu_t_we  = fpu_t_we_f | tw_s;
  assign fpu_t_val = fpu_t_we_f ? fpu_t_val_f : tv_s;
`else
  assign fpu_t_we = fpu_t_we_f; assign fpu_t_val = fpu_t_val_f;
`endif
`ifdef WI_FPUFAST
  // what-if (docs/fps15.md): the FPU runs on a clock the testbench ticks N times per core clock (the first tick together with the core's edge): every latency inside the FPU
  // is below one core clock; the one-shot inputs reach it in the first tick only. Simulation only.
  logic fclk, ft0, ftl, ftg;                // ftg: the tick of the one-shot 'go' (the first tick, or the first of the low phase)                    // ft0: the first tick (the core's edge); ftl: the tick before the last (the MEM stage's loads / FPUL / FPSCR writes land when every operation of the clock is done)
  `define FPU_CLK fclk
  `define FPG(x) ((x) & ft0)
  `define FPL(x) ((x) & ftl)
  `define FPGO(x) ((x) & ftg)
`else
  `define FPU_CLK clk
  `define FPG(x) (x)
  `define FPL(x) (x)
  `define FPGO(x) (x)
`endif
  generate if (FPU) begin : g_fpu
`ifdef SH4_PIPE
`ifdef FPU_HZQ
    // The half of a paired FMOV follows the transfer order. Indexed
    // accesses have an address step first. Pre-decrement stores start
    // with the high address. Register moves always start on the even FR.
    wire hz_half = (d_ir[3:0] == 4'hC) ? dec_step[0] :
                   (be_m ^ ((d_ir[3:1] == 3'b011) ? (dec_step != 3'd1) :
                            ((dec_step != 3'd0) ^ (d_ir[3:0] == 4'hB))));
    wire hz_unary = (d_ir[3:0] == 4'hD) &&
                    (d_ir[7:4] == 4'h1 || d_ir[7:4] == 4'h3 || d_ir[7:4] == 4'hB);
    wire [4:0] hz_fn = d_seq ? {d_ir[8], d_ir[11:9], hz_half} : {1'b0, d_ir[11:8]};
    wire [4:0] hz_fm = d_seq ? {d_ir[4], d_ir[7:5], hz_half} : {1'b0, hz_unary ? d_ir[11:8] : d_ir[7:4]};
`ifdef VERILATOR
    always_ff @(posedge clk) if (!rst_any && dq_v) begin
      if ((d_ent.f_rn || d_ent.f_wn) && hz_fn !== d_ent.u.fn) $error("sh4: scoreboard FRn decode");
      if (d_ent.f_rm && hz_fm !== d_ent.u.fm) $error("sh4: scoreboard FRm decode");
    end
`endif
`endif
`endif
`ifdef WI_FPU
    sh4_fpu_wi #(.FIPR_SER(FIPR_SER)) fpu (.i_fop(ib0.u.fop), .i_v(ib0.v & ~blk & ~rp_wait & ~x_busy), .clk(clk), .rst(rst_any), .flush(x_start | rp_v),
`else
    sh4_fpu #(.FIPR_SER(FIPR_SER)) fpu (.clk(`FPU_CLK), .rst(rst_any), .flush(x_start | rp_v),
`ifdef WI_FPUFAST
               .ftick0(ft0), .go_lv(fp_go),
`endif
`endif
               .go(`FPGO(fp_go)), .g_fop(e.u.fop), .g_fn(e.u.fn), .g_fm(e.u.fm), .g_fvn(e.u.fvn), .g_fvm(e.u.fvm), .g_pc(e.isds ? e_pcd : e.pc), .kill(x_start | rp_v), .kill_rp(rp_v), .g_cls(e.fcl), .g_kind(e.fkd), .g_fmaop(e.fmo), .g_ftrc(e.ftr), .g_x(e.fxq), .g_sf(e.fsf), .g_sm(e.fsm), .g_ov(e.fov), .pser_o(fpu_pser),
               .i_cls(ib0.fc), .i_rn(ib0.f_rn), .i_rm(ib0.f_rm), .i_r0(ib0.f_r0), .i_wn(ib0.f_wn), .i_ru(ib0.f_ru), .i_wu(ib0.f_wu), .i_ws(ib0.f_ws), .i_ov(ib0.f_ov), .i_vx(ib0.f_vx), .i_fvn(ib0.u.fvn), .i_fvm(ib0.u.fvm),
`ifdef FPST_E
               .i_st(ib0.frf[0]),
`endif
`ifdef FPU_HZQ
`ifdef SH4_PIPE
               .n_take(dec_take_nx),
               .i_v(ib0.v), .n_rn(d_ent.f_rn), .n_rm(d_ent.f_rm), .n_r0(d_ent.f_r0), .n_wn(d_ent.f_wn),
               .n_fn(hz_fn), .n_fm(hz_fm),
`else
               .n_take(dec_take_nx), .i_v(ib0.v), .n_rn(d_ent.f_rn), .n_rm(d_ent.f_rm), .n_r0(d_ent.f_r0), .n_wn(d_ent.f_wn),
               // the register numbers of the entry from the opcode's bits (bits 4:1 and the bank bit of a sequence's DRn / XDn), only bit 0 (the step's half) from the decode: it is the last select of the lookup
               .n_fn({d_seq & d_ir[8], d_ir[11:9], d_ent.u.fn[0]}),
               .n_fm({d_seq & d_ir[4], (~d_seq & (d_ir[3:0] == 4'hD) && (d_ir[7:4] == 4'h1 || d_ir[7:4] == 4'h3 || d_ir[7:4] == 4'hB)) ? d_ir[11:9] : d_ir[7:5], d_ent.u.fm[0]}),
`endif
`endif
               .i_fn(ib0.u.fn), .i_fm(ib0.u.fm), .i_iss(`FPG(iss & ~ib0_ex)), .hz(fpu_hz), .dbg_hz(fpu_dbg_hz), .i_ri(sh4_fp_pkg::fp_ri(ib0.frf[0], ib0.frf[1], ib0.frf[2], ib0.f_mac, ib0.u.fn, ib0.u.fm, ib0.u.fvn)),
               .st_data(fpu_st_data), .ld_v(`FPL(fpu_ld_v)), .ld_fn(fpu_ld_fn), .ld_data(ld_w),
               .fpul_wr(`FPL(fpul_wr)), .fpscr_wr(`FPL(fpscr_wr)), .cw_data(fpu_cw_data), .fpul_o(fpul_o), .fpscr_o(fpscr_o),
               .busy(fpu_busy),
`ifdef WI_FPUFAST
               .qsc(fpu_qsc),
`endif
               .tpend(fpu_tpend), .t_we(fpu_t_we_f), .t_val(fpu_t_val_f), .ser_needed(fpu_ser),
               .exc_v(fpu_exc_v), .exc_pc(fpu_exc_pc), .exc_ack(`FPG(fpu_exc_ack)), .dbg_f(fpu_dbg), .dbg_xf(fpu_xf));
`ifdef FPU_HZQ
`ifdef VERILATOR
    // the register hazard formed a clock ahead never misses what the lookup of this clock finds
    always_ff @(posedge clk) if (!rst_any && ib0.v && fpu.hz_r_old && !fpu.hz_r) $error("sh4_fpu: FPU_HZQ missed a register hazard (fn %0d fm %0d)", ib0.u.fn, ib0.u.fm);
`endif
`endif
`ifdef WI_SHADOW
    // the what-if FPU as a checker: it sees the issue stream of the real FPU (its own hazard output is ignored) and computes every result at once;
    // every write of the real FPU into an FPR / FPUL is compared with it (docs/fps15.md)
    logic wis_hz; logic [3:0] wis_dbg; logic [31:0] wis_st, wis_fpul, wis_fpscr; logic wis_busy, wis_tpend, wis_twe, wis_tval, wis_ser, wis_exc, wis_pser; logic [31:0] wis_excpc; logic [10:0] wis_dbgf; logic [87:0] wis_xf;
    sh4_fpu_wi #(.FIPR_SER(FIPR_SER)) wis (.i_fop(ib0.u.fop), .i_v(1'b0), .clk(clk), .rst(rst_any), .flush(x_start | rp_v),
               .go(fp_go), .g_fop(e.u.fop), .g_fn(e.u.fn), .g_fm(e.u.fm), .g_fvn(e.u.fvn), .g_fvm(e.u.fvm), .g_pc(e.isds ? e_pcd : e.pc), .kill(x_start | rp_v), .kill_rp(rp_v), .g_cls(e.fcl), .g_kind(e.fkd), .g_fmaop(e.fmo), .g_ftrc(e.ftr), .g_x(e.fxq), .g_sf(e.fsf), .g_sm(e.fsm), .g_ov(e.fov), .pser_o(wis_pser),
               .i_cls(ib0.fc), .i_rn(ib0.f_rn), .i_rm(ib0.f_rm), .i_r0(ib0.f_r0), .i_wn(ib0.f_wn), .i_ru(ib0.f_ru), .i_wu(ib0.f_wu), .i_ws(ib0.f_ws), .i_ov(ib0.f_ov), .i_vx(ib0.f_vx), .i_fvn(ib0.u.fvn), .i_fvm(ib0.u.fvm),
               .i_fn(ib0.u.fn), .i_fm(ib0.u.fm), .i_iss(iss & ~ib0_ex), .hz(wis_hz), .dbg_hz(wis_dbg), .i_ri(sh4_fp_pkg::fp_ri(ib0.frf[0], ib0.frf[1], ib0.frf[2], ib0.f_mac, ib0.u.fn, ib0.u.fm, ib0.u.fvn)),
               .st_data(wis_st), .ld_v(fpu_ld_v), .ld_fn(fpu_ld_fn), .ld_data(ld_w),
               .fpul_wr(fpul_wr), .fpscr_wr(fpscr_wr), .cw_data(fpu_cw_data), .fpul_o(wis_fpul), .fpscr_o(wis_fpscr),
               .busy(wis_busy), .tpend(wis_tpend), .t_we(wis_twe), .t_val(wis_tval), .ser_needed(wis_ser),
               .exc_v(wis_exc), .exc_pc(wis_excpc), .exc_ack(1'b0), .dbg_f(wis_dbgf), .dbg_xf(wis_xf));
    logic [31:0] fpul_prev; logic [63:0] shn;
    always @(posedge clk) if (!rst_any) begin
      shn <= shn + 1;
      if (fpu.we && !fpu.ldw_v) begin
        if (fpu.wd !== wis.fpr[fpu.wi] && !(fpu.wd[30:0] == 31'h7fbfffff && wis.fpr[fpu.wi][30:0] == 31'h7fbfffff))
          $display("SHADOW MISMATCH t=%0t r%0d real=%h wi=%h last op %0d q0=%h q1=%h q2=%h q3=%h", $time, fpu.wi, fpu.wd, wis.fpr[fpu.wi], wis.sh_fop[fpu.wi], wis.sh_q0[fpu.wi], wis.sh_q1[fpu.wi], wis.sh_q2[fpu.wi], wis.sh_q3[fpu.wi]);
      end
      if (fpu_t_we !== wis_twe || (fpu_t_we && fpu_t_val !== wis_tval)) $display("SHADOW T MISMATCH t=%0t real we=%b val=%b wi we=%b val=%b", $time, fpu_t_we, fpu_t_val, wis_twe, wis_tval);
      if ((fpscr_o[21:18] !== wis_fpscr[21:18]) || (fpscr_o[1:0] !== wis_fpscr[1:0])) $display("SHADOW FPSCR MISMATCH t=%0t real=%h wi=%h", $time, fpscr_o, wis_fpscr);
      if (ev && e.u.fps && wis_st !== fpu_st_data) $display("SHADOW STORE DATA MISMATCH t=%0t real=%h wi=%h fm=%0d", $time, fpu_st_data, wis_st, e.u.fm);
`ifdef WI_HZCMP
      if (ib0.v && !blk && !x_busy && (fpu_hz !== wis_hz)) $display("HZCMP t=%0t real=%b wi=%b fop=%0d cls=%0d fn=%0d fm=%0d rn=%b rm=%b r0=%b wn=%b dbg_real=%b dbg_wi=%b pend=%h pm=%h pu=%b/%b fwd_oh=%h st=%0d bg=%b hold=%b bgwi=%0d cal=%h ftv=%b", $time, fpu_hz, wis_hz, ib0.u.fop, ib0.fc, ib0.u.fn, ib0.u.fm, ib0.f_rn, ib0.f_rm, ib0.f_r0, ib0.f_wn, fpu_dbg_hz, wis_dbg, fpu.pend, wis.pm, fpu.pend_u, wis.pu, fpu.fwd_oh, fpu.st, fpu.bg_v, fpu.ds_hold, fpu.bg_wi, fpu.cal, fpu.ft_v);
`endif
      fpul_prev <= fpul_o;
      if (fpul_o !== fpul_prev && fpul_o !== wis_fpul) $display("SHADOW FPUL MISMATCH t=%0t real=%h wi=%h", $time, fpul_o, wis_fpul);
    end
`endif
`ifdef WI_CHECK2
    // WI_FPU + WI_CHECK2: a second, ideal instance (every latency 2) sees the same issue stream; every landing of the table-driven FPU is compared with it
    // (a hazard the model misses shows as a stale read: the ideal instance has the newest value)
    logic wib_hz; logic [3:0] wib_dbg; logic [31:0] wib_st, wib_fpul, wib_fpscr; logic wib_busy, wib_tpend, wib_twe, wib_tval, wib_ser, wib_exc, wib_pser; logic [31:0] wib_excpc; logic [10:0] wib_dbgf; logic [87:0] wib_xf;
    sh4_fpu_wi #(.FIPR_SER(FIPR_SER), .IDEAL(1'b1)) wib (.i_fop(ib0.u.fop), .i_v(1'b0), .clk(clk), .rst(rst_any), .flush(x_start | rp_v),
               .go(fp_go), .g_fop(e.u.fop), .g_fn(e.u.fn), .g_fm(e.u.fm), .g_fvn(e.u.fvn), .g_fvm(e.u.fvm), .g_pc(e.isds ? e_pcd : e.pc), .kill(x_start | rp_v), .kill_rp(rp_v), .g_cls(e.fcl), .g_kind(e.fkd), .g_fmaop(e.fmo), .g_ftrc(e.ftr), .g_x(e.fxq), .g_sf(e.fsf), .g_sm(e.fsm), .g_ov(e.fov), .pser_o(wib_pser),
               .i_cls(ib0.fc), .i_rn(ib0.f_rn), .i_rm(ib0.f_rm), .i_r0(ib0.f_r0), .i_wn(ib0.f_wn), .i_ru(ib0.f_ru), .i_wu(ib0.f_wu), .i_ws(ib0.f_ws), .i_ov(ib0.f_ov), .i_vx(ib0.f_vx), .i_fvn(ib0.u.fvn), .i_fvm(ib0.u.fvm),
               .i_fn(ib0.u.fn), .i_fm(ib0.u.fm), .i_iss(iss & ~ib0_ex & ~fpu_hz), .hz(wib_hz), .dbg_hz(wib_dbg), .i_ri(sh4_fp_pkg::fp_ri(ib0.frf[0], ib0.frf[1], ib0.frf[2], ib0.f_mac, ib0.u.fn, ib0.u.fm, ib0.u.fvn)),
               .st_data(wib_st), .ld_v(fpu_ld_v), .ld_fn(fpu_ld_fn), .ld_data(ld_w),
               .fpul_wr(fpul_wr), .fpscr_wr(fpscr_wr), .cw_data(fpu_cw_data), .fpul_o(wib_fpul), .fpscr_o(wib_fpscr),
               .busy(wib_busy), .tpend(wib_tpend), .t_we(wib_twe), .t_val(wib_tval), .ser_needed(wib_ser),
               .exc_v(wib_exc), .exc_pc(wib_excpc), .exc_ack(1'b0), .dbg_f(wib_dbgf), .dbg_xf(wib_xf));
    logic [31:0] fpul_prev2;
    always @(posedge clk) if (!rst_any) begin
      if (ev && e.u.fps && wib_st !== fpu_st_data) $display("CHECK2 STORE DATA MISMATCH t=%0t table=%h ideal=%h fm=%0d", $time, fpu_st_data, wib_st, e.u.fm);
      if (fpu_t_we !== wib_twe || (fpu_t_we && fpu_t_val !== wib_tval)) $display("CHECK2 T MISMATCH t=%0t table we=%b val=%b ideal we=%b val=%b", $time, fpu_t_we, fpu_t_val, wib_twe, wib_tval);
      fpul_prev2 <= fpul_o;
      if (fpul_o !== fpul_prev2 && fpul_o !== wib_fpul) $display("CHECK2 FPUL MISMATCH t=%0t table=%h ideal=%h", $time, fpul_o, wib_fpul);
      for (int r = 0; r < 32; r++) if (fpu.lw_v[r] && !fpu.ldw_v && fpu.lw_d[r] !== wib.fpr[r] && !(fpu.lw_d[r][30:0] == 31'h7fbfffff && wib.fpr[r][30:0] == 31'h7fbfffff))
        $display("CHECK2 MISMATCH t=%0t r%0d table=%h ideal=%h last op %0d table q0=%h q1=%h q2=%h q3=%h ideal q0=%h q1=%h q2=%h q3=%h fn=%0d fm=%0d", $time, r, fpu.lw_d[r], wib.fpr[r], fpu.sh_fop[r], fpu.sh_q0[r], fpu.sh_q1[r], fpu.sh_q2[r], fpu.sh_q3[r], wib.sh_q0[r], wib.sh_q1[r], wib.sh_q2[r], wib.sh_q3[r], ib0.u.fn, ib0.u.fm);
    end
`endif
  end else begin : g_nofpu
    assign fpu_dbg = 11'd0; assign fpu_xf = 88'd0; assign fpu_st_data = 32'd0; assign fpul_o = 32'd0; assign fpscr_o = 32'd0; assign fpu_busy = 1'b0; assign fpu_tpend = 1'b0; assign fpu_hz = 1'b0; assign fpu_pser = 1'b0; assign fpu_dbg_hz = 4'd0;
    assign fpu_t_we_f = 1'b0; assign fpu_t_val_f = 1'b0; assign fpu_ser = 1'b0; assign fpu_exc_v = 1'b0; assign fpu_exc_pc = 32'd0;
  end endgenerate
  assign fp_sz = fpscr_o[20];

  // result ports and M bundle
  port_t mp0_n, mp1_n;
  always_comb begin
    logic [31:0] w0d;
    // one-hot select decided at issue (e.rs): @-Rn writes the address, @Rm+ the ALU's base + size
    w0d = ({32{e.rs[0]}} & alu_sum) | alu_shd | alu_oth |
          32'd0;                                                     // (MT ops write only T; MOV Rm,Rn is an ALU move)
    mp0_n = '{en: ev & e.u.wr0, ld: 1'b0, idx: e.pw0, data: w0d};
    mp1_n = '{en: ev & e.u.wr1, ld: 1'b1, idx: e.pw1, data: 32'd0};
  end
  mbun_t m_n;
  logic  aerr_k;
  always_comb begin
    aerr_k = ls_aerr;
    m_n = '0;
    m_n.v = e.v & ~e_kill & ~x_start;
    m_n.pc = e.pc; m_n.isds = e.isds; m_n.last = e.last;
    m_n.exc = e.exc | aerr_k;
    m_n.exany = e.exc | aerr_k | e.u.trapa;
    m_n.ecode = e.exc ? e.ecode : ecode_c(e.u.is_st ? EX_ADERR_W : EX_ADERR_R);
    m_n.ea = e.exc ? e.pc : ls_ea;
    m_n.trapa = e.u.trapa;
    m_n.wdat = e.u.crw ? opa2 : st_data_l;
    m_n.st = is_memop(e.u) & (e.u.is_st | e.u.mop == MO_OCBI | e.u.mop == MO_OCBP | e.u.mop == MO_PREF);   // (OCBP purges: under write-through that is the invalidation of OCBI)
    m_n.st_be = st_be_l;
    m_n.st_op = e.u.is_st ? 3'd0 : ((e.u.mop == MO_OCBI || e.u.mop == MO_OCBP) ? 3'd1 : 3'd2);
    m_n.cwm = e.cwm; m_n.sqs = e.sqs;
    m_n.memop = is_memop(e.u);
    m_n.mem_int = is_memop(e.u) & ls_core_sel;
    m_n.creg    = is_memop(e.u) & ls_creg_sel;
    m_n.ld = is_memop(e.u) & e.u.is_ld;
    m_n.ld_sz = e.u.sz; m_n.ld_sx = e.u.sx;
    case (e.u.sz)
      2'd0:    begin m_n.lb0 = 4'b0001 << ls_ea[1:0]; m_n.lb1 = 2'b00; m_n.lhi = 1'b0; m_n.lsb = e.u.sx ? (4'b0001 << ls_ea[1:0]) : 4'b0000; end
      2'd1:    begin m_n.lb0 = ls_ea[1] ? 4'b0100 : 4'b0001; m_n.lb1 = ls_ea[1] ? 2'b10 : 2'b01; m_n.lhi = 1'b0;
                     m_n.lsb = e.u.sx ? (ls_ea[1] ? 4'b1000 : 4'b0010) : 4'b0000; end
      default: begin m_n.lb0 = 4'b0001; m_n.lb1 = 2'b01; m_n.lhi = 1'b1; m_n.lsb = 4'b0000; end
    endcase
    m_n.fpl = is_memop(e.u) & e.u.fpl; m_n.fn5 = e.u.fn;
    m_n.t_we = e.u.wr_t;
    // (two groups, ORed last: the ALU's flags, and the comparisons, which come from the forwarded operands through the compare unit)
    m_n.t_val = ((e.ts[0] & a_tc) | (e.ts[1] & ~a_tc) | (e.ts[2] & a_tv) | (e.ts[3] & a_tdt) | (e.ts[4] & a_td1) | (e.ts[5] & alu_toth) | e.ts[15]) |
                ((e.ts[6] & c_eq) | ((e.ts[7] | e.ts[8] | e.ts[9] | e.ts[10]) & c_ge) |
                 (e.ts[11] & c_pz) | (e.ts[12] & c_pl) | (e.ts[13] & c_str) | (e.ts[14] & c_tst));
    m_n.mq_we = e.u.wr_mq; m_n.m_val = alu_m; m_n.q_val = alu_q;
    m_n.cw = e.u.crw; m_n.cr = e.u.cr;
    m_n.wpr = e.u.wpr;
    m_n.rte = e.u.br & (e.u.bk == B_RTE); m_n.sets = e.u.sets; m_n.clrs = e.u.clrs; m_n.sleep = e.u.sleep; m_n.ldtlb = e.u.ldtlb;
    m_n.srw = srw_of(e.u);
    m_n.fsw = e.fsw;
  end

  // =====================================================================================
  //  MEM
  // =====================================================================================
  logic ex_any, ok, take;
  // The M stage's one PC adder: pc + 4 (the link register of BSR / BSRF / JSR), pc + 2 (the trap's return address) or pc - 2 (the branch of a delay slot,
  // for SPC and for the re-fetch of a replayed slot). An exception takes the trap's or the slot's choice whatever else the instruction is
  // (a BSR in a delay slot is a slot-illegal exception), a replay is a load or store: no link.
  logic [31:0] m_pcd;
  always_comb m_pcd = m.pc + (m.exany ? (m.trapa ? 32'd2 : 32'hFFFF_FFFE) : m.wpr ? 32'd4 : 32'hFFFF_FFFE);
  assign ex_any = m.exany;
`ifdef SH4_PIPE
  // A younger trap or address error can reach M just as an older miss
  // redirects fetch. Let the older instruction replay before taking it.
  assign take   = m.v & ex_any & ~rp_v;
`else
  assign take   = m.v & ex_any;
`endif
  assign ok     = m.v & ~ex_any & ~rp_v;

  // on-chip registers owned by the core (TEA TRA EXPEVT INTEVT); the rest goes to the cache / store-queue block
  logic m_mem_int, m_creg;
  assign m_mem_int = m.mem_int;
  assign m_creg    = m.creg;
  logic [31:0] int_rdata, raw_ld, int_w;
  always_comb begin
    case (m.ea[7:2])
      6'h03:   int_rdata = reg_tea;
      6'h08:   int_rdata = {22'd0, reg_tra, 2'b00};
      6'h09:   int_rdata = {20'd0, reg_expevt};
      6'h0A:   int_rdata = {20'd0, reg_intevt};
      default: int_rdata = 32'd0;
    endcase
    // dr_data is zero for the core's own registers and carries the cache-block registers (sh4_dcache); OR the core's in
    // the core register being read: decided here from the registered address (it was a register of its own, set from the sum of the operands: SR.RB ->
    // the bank mux -> the adder -> the compare was a path of the execute stage); m.mem_int already holds the page's compare
    int_w  = ({32{m.mem_int & ~m.exc & (m.ea[7:2] == 6'h03)}} & reg_tea) | ({32{m.mem_int & ~m.exc & (m.ea[7:2] == 6'h08)}} & {22'd0, reg_tra, 2'b00}) |
             ({32{m.mem_int & ~m.exc & (m.ea[7:2] == 6'h09)}} & {20'd0, reg_expevt}) | ({32{m.mem_int & ~m.exc & (m.ea[7:2] == 6'h0A)}} & {20'd0, reg_intevt});
    raw_ld = int_w | dr_data;
    if (!BE) begin                       // little endian: AND-OR with the selects decided in EX
      // (the byte lanes of the cache's word only; TEA, TRA, EXPEVT and INTEVT are longword registers (SH7750 manual 5.2, 4.2): their word
      //  is ORed in after the lanes, so that the decode of the address is not in front of the lanes and the sign: m.ea -> w_p1.data was a
      //  worst path, -0.37 ns, seed 62)
      logic sgn;
      sgn = |(m.lsb & {dr_data[31], dr_data[23], dr_data[15], dr_data[7]});
      ld_val[7:0]   = ({8{m.lb0[0]}} & dr_data[7:0]) | ({8{m.lb0[1]}} & dr_data[15:8]) | ({8{m.lb0[2]}} & dr_data[23:16]) | ({8{m.lb0[3]}} & dr_data[31:24]);
      ld_val[15:8]  = m.lb1[0] ? dr_data[15:8] : m.lb1[1] ? dr_data[31:24] : {8{sgn}};
      ld_val[31:16] = m.lhi ? dr_data[31:16] : {16{sgn}};
      ld_val = ld_val | int_w;
    end else
    case (m.ld_sz)
      2'd0: begin
        logic [7:0] b;
        b = raw_ld >> {m.ea[1:0], 3'b000};
        ld_val = m.ld_sx ? {{24{b[7]}}, b} : {24'd0, b};
      end
      2'd1: begin
        logic [15:0] h;
        h = m.ea[1] ? raw_ld[31:16] : raw_ld[15:0];
        if (be_m) h = bswap16(h);
        ld_val = m.ld_sx ? {{16{h[15]}}, h} : {16'd0, h};
      end
      default: ld_val = be_m ? bswap32(raw_ld) : raw_ld;
    endcase
  end
  logic [31:0] ld_w;  assign ld_w = be_m ? bswap32(raw_ld) : raw_ld;      // FP loads are always words
  assign dr_xflush = x_start;
  assign dr_mv   = m.v & m.ld & ~ex_any & ~rp_v;
  // store-queue conflict: such an access already passed issue when the burst started (dw_full is checked at issue only)
`ifdef SH4_PIPE
  // Decide which stores need to wait in parallel with exception and
  // replay cancellation. Both outputs still require a live store.
  (* keep *) wire sq_block = (m.ea[31:26] == 6'b111000) & dw_sqbusy &
                             ((m.st_op == 3'd2) | ((m.st_op == 3'd0) & (m.ea[5] == dw_sqsel)));
  (* keep *) wire external_store = m.st & ~m_mem_int & ~m_creg & ~sq_block;
  wire sq_conf = ok & m.st & sq_block;
`else
  logic sq_conf;
  assign sq_conf = m.v & m.st & ~ex_any & ~rp_v & (m.ea[31:26] == 6'b111000) & dw_sqbusy &
                   ((m.st_op == 3'd2) | ((m.st_op == 3'd0) & (m.ea[5] == dw_sqsel)));
`endif
  assign miss    = (dr_mv & dr_miss) | sq_conf;
  // the redirect registers' terms other than the miss, apart (keep): the load's miss (the D-cache's tags -> hit -> miss) comes in their last level
  // only (the tags -> miss -> e_kill -> rr_keep / rr_e_v was the worst path of the area-technique seed 91)
  (* keep *) logic br_a, br_ik;
  assign br_a  = br_redir & ~x_start & ~rp_v;
  assign br_ik = br_iss & ~x_start & u.dly;
  assign dr_done = dr_mv & ~dr_miss;       // dr_miss must be 0 for the on-chip register space
`ifdef SH4_PIPE
  assign dw_req  = ok & external_store;
`else
  assign dw_req  = ok & m.st & ~m_mem_int & ~m_creg & ~sq_conf;
`endif
  assign dw_addr = m.ea; assign dw_data = m.wdat; assign dw_be = m.st_be; assign dw_op = m.st_op;
  assign creg_we    = ok & m.st & m_creg & (m.st_op == 3'd0);
  assign creg_re    = ok & m.ld & m_creg;
  assign creg_addr  = m.ea;
  assign creg_wdata = m.wdat;

  port_t wn0, wn1;
  always_comb begin
    wn0 = m_p0; wn0.en = m_p0.en & ok & ~miss;
    wn1 = m_p1; wn1.en = m_p1.en & ok & ~miss; wn1.ld = 1'b0; wn1.data = ld_val;
  end
  always_comb begin
    fpu_ld_v = ok & ~miss & m.fpl; fpu_ld_fn = m.fn5;
    fpul_wr = ok & m.cw & (m.cr == CR_FPUL); fpscr_wr = ok & m.cw & (m.cr == CR_FPSCR); fpu_cw_data = m.wdat;
    mul_wr_h = ok & m.cw & (m.cr == CR_MACH); mul_wr_l = ok & m.cw & (m.cr == CR_MACL); mul_wd = m.wdat;
  end
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  assign ret_n = (ok & ~miss & m.last) ? (pair_m ? 2'd2 : 2'd1) : 2'd0;
`else
  assign ret_n  = (ok & ~miss & m.last) ? 2'd1 : 2'd0;
`endif
`else
  assign ret_n  = (ok & ~miss & m.last) ? 2'd1 : 2'd0;
`endif
  assign trc_v  = ok & ~miss;
  assign trc_pc = m.pc;
  assign dbg_pc = ib0.v ? ib0.pc : dq_v ? dq_pc : fpc;
  logic [10:0] fpu_dbg;
  assign dbg_st = {fpu_dbg, fpu_busy, hz_fp, ib0.v, dq_v, e_fp, m_fplong, pipe_empty, hz_ld, hz_cr, hz_mac, hz_misc, blk, sleeping, 8'd0};

  // =====================================================================================
  //  exceptions, interrupts, reset sequence
  // =====================================================================================
  logic [1:0]  x_kind;  logic [11:0] x_code;  logic [31:0] x_spcv, x_offv;
  logic        x_is_nmi;
  logic        lvl_ok, irq_ok, irq_go, fpx_go;
  logic        boundary;
  // (x_busy / x_fire: registers of their own - the decodes of x_cnt, with fan-out 20 - 60 in the issue and fetch cones, were a LUT level and a long hop in front of them)
  logic x_busy_q, x_fire_q;
  assign x_busy = x_busy_q;
  // 'the pipeline is empty', conservatively and registered: true one cycle after it was empty and nothing was issued
  logic pe_r;
  always_ff @(posedge clk) pe_r <= ~rst_any & ~e.v & ~m.v & ~w_p0.en & ~w_p1.en & ~m_p0.en & ~m_p1.en & ~iss;
  assign pipe_empty = pe_r;
  // the interrupt inputs are registered (one cycle of latency) and masked for two cycles after an acknowledge
  logic irq_req_r, nmi_req_r, nmi_bl_en_r, ack_d1, ack_d2; logic [3:0] irq_lvl_r; logic [11:0] irq_code_r;
  always_ff @(posedge clk) begin
    irq_req_r <= irq_req; nmi_req_r <= nmi_req; nmi_bl_en_r <= nmi_bl_en; irq_lvl_r <= irq_lvl; irq_code_r <= irq_code;
    ack_d1 <= irq_ack; ack_d2 <= ack_d1;
  end
  logic irq_in, nmi_in;
  assign irq_in = irq_req_r & ~irq_ack & ~ack_d1 & ~ack_d2;
  assign nmi_in = nmi_req_r & ~irq_ack & ~ack_d1 & ~ack_d2;
  assign lvl_ok = irq_in & (irq_lvl_r > sr_imask);
  assign irq_ok = sleep_q ? (nmi_in | lvl_ok) : ((nmi_in & (~sr_bl | nmi_bl_en_r)) | (lvl_ok & ~sr_bl));
  assign boundary = ~(ib0.v & ib0.ds) & ~(~ib0.v & dqds) & ~(ib0.v ? (ib0.sq & (ib0.sqstep != 3'd0)) : (dq_v & (dstep != 3'd0))) & ~rr_any & ~rp_wait;
  logic irq_ok_r;                                           // the acceptance condition one cycle old (the pipe is drained before it is acted on)
  always_ff @(posedge clk) irq_ok_r <= irq_ok & ~rst_any;
`ifdef SH4_PIPE
  // A missed load can already have triggered a device read. Taking an IRQ
  // in the gap before its retry would discard the reply and read it again.
  // Release at issue so a stream of loads cannot starve a pending interrupt.
  logic retry_load;
  always_ff @(posedge clk) begin
    if (rst_any || x_start) retry_load <= 1'b0;
    else if (dr_mv && dr_miss) retry_load <= 1'b1;
    else if (iss && u.is_ld) retry_load <= 1'b0;
  end
  assign irq_hold = irq_ok_r & boundary & ~x_busy & ~retry_load;
`else
  assign irq_hold = irq_ok_r & boundary & ~x_busy;
`endif
  assign irq_go   = irq_hold & pipe_empty;
  assign fpx_go   = fpu_exc_v & ~x_busy & pipe_empty & ~take;
  assign fpu_exc_ack = x_start & fpx_go;
  assign x_start  = ~x_busy & (take | fpx_go | irq_go);
  assign x_fire   = x_fire_q;
  assign sleeping = sleep_q;
  logic [31:0] x_vec;
  assign x_vec = (x_kind == 2'd2) ? 32'hA000_0000 : (vbr + x_offv);
  assign x_tgt = x_vec;
  assign irq_ack     = x_fire & (x_kind == 2'd1);
  assign irq_ack_nmi = x_fire & (x_kind == 2'd1) & x_is_nmi;
  logic [31:0] spc_next;  assign spc_next = ib0.v ? ib0.pc : dq_v ? dq_pc : fpc;

  // =====================================================================================
  //  fetch queue control
  // =====================================================================================
`ifdef SH4_PIPE
  // rp_wait is itself registered. Never feed this combinationally to issue.
  wire         rh_r = replay_hold;
`else
  logic        rh_r;                      // replay_hold, registered
  always_ff @(posedge clk) rh_r <= replay_hold;
`endif
  // The replayed instruction is fetched and decoded again at once (the redirect of rp_v) and waits in the issue register until the memory side
  // lets go (rp_wait holds only the issue): Chaos 0 snapshots -1 % of the CPU's clocks.
  localparam bit RPE = 1'b1;
  wire         rp_fe = rp_wait & ~RPE;    // the front end waits for the replay
  logic        fe_redir, tgt_fault, credit, iaerr_seq, pz_seq, resp_ok, pzw, dec_take;
  logic [31:0] tgt_f;
  logic [2:0]  off_r, enq_n;
  logic [15:0] hw [4];
`ifdef SH4_PIPE
  // Select the target and the I-cache index in pairs. The three pair
  // enables are mutually exclusive, including on a replay of a branch.
`else
  always_comb begin
    // priority: exception > replay > EX redirect > ISS redirect
    fe_redir = 1'b1;
    if (x_fire)                      tgt_f = x_tgt;
    else if (rp_v)                   tgt_f = rp_pc;                    // (the real re-fetch waits for rp_wait to clear below)
    else if (rr_e_v)                 tgt_f = rr_e_tgt;
    else if (rr_i_v)                 tgt_f = e.va;
    else if (rp_fe & ~rh_r)   tgt_f = rp_pc;
    else if (rr_q_v)                 tgt_f = rr_q_tgt;
    else if (d_go)                   tgt_f = rr_id_tgt;
    else begin                       tgt_f = 32'd0; fe_redir = 1'b0; end
  end
`endif
  function automatic logic [4:0] hx(input logic [31:0] a); return a[HXL+4 -: 5] ^ a[HXL+9 -: 5]; endfunction
  logic [4:0] tgt_hx;
`ifdef SH4_PIPE
  wire pick_x = x_fire | rp_v | (~rr_e_v & ~rr_i_v & rp_fe & ~rh_r);
  wire pick_e = ~(x_fire | rp_v) & (rr_e_v | rr_i_v);
  wire pick_q = ~(x_fire | rp_v | rr_e_v | rr_i_v | (rp_fe & ~rh_r)) & (rr_q_v | d_go);
  wire [36:0] red_x = x_fire ? {hx(x_tgt), x_tgt} : {hx(rp_pc), rp_pc};
  wire [36:0] red_e = rr_e_v ? {hx(rr_e_tgt), rr_e_tgt} : {hx(e.va), e.va};
  wire [36:0] red_q = rr_q_v ? {hx(rr_q_tgt), rr_q_tgt} : {hx(rr_id_tgt), rr_id_tgt};
  // Only the execute/issue or queue/decode pair can issue a fetch
  // during a redirect. The exception and replay PC never use the
  // incremented address. Start the increment before d_go is known.
  wire [28:0] fast_base = (rr_e_v | rr_i_v) ? red_e[31:3] : red_q[31:3];
  // A redirect flushes the queue regardless of which source wins.
  // Keep the target priority encoder out of the flush condition.
  assign fe_redir = x_fire | rp_v | rr_e_v | rr_i_v | (rp_fe & ~rh_r) | rr_q_v | d_go;
  assign {tgt_hx, tgt_f} = ({37{pick_x}} & red_x) |
                            ({37{pick_e}} & red_e) |
                            ({37{pick_q}} & red_q);
`else
  always_comb begin                     // (tgt_f's priority, on each candidate's hx)
    if (x_fire)                      tgt_hx = hx(x_tgt);
    else if (rp_v)                   tgt_hx = hx(rp_pc);
    else if (rr_e_v)                 tgt_hx = hx(rr_e_tgt);
    else if (rr_i_v)                 tgt_hx = hx(e.va);
    else if (rp_fe & ~rh_r)          tgt_hx = hx(rp_pc);
    else if (rr_q_v)                 tgt_hx = hx(rr_q_tgt);
    else if (d_go)                   tgt_hx = hx(rr_id_tgt);
    else                             tgt_hx = 5'd0;
  end
`endif
  assign d_go     = rr_d_v & (~rr_d_dly | dqds);
`ifdef SH4_EARLY
`ifdef VERILATOR
  logic [31:0] rr_ref;
  always_ff @(posedge clk) begin
`ifdef SH4_PIPE
    if (dec_take && d_ent.pred && !dec_ds) rr_ref <= d_redirect;
`else
    if (dec_take && d_ent.pred && !dec_ds) rr_ref <= d_rel;
`endif
    if (!rst_any && rr_d_v && (rr_ref !== rr_id_tgt || (rr_d_dly && !dec_ds)))
      $error("sh4: early DEC target changed while valid");
  end
`endif
`endif
  assign fe_qg    = rr_q_v & ~x_fire & ~rp_v & ~rr_e_v & ~rr_i_v & ~(rp_fe & ~rh_r);  // the DQ prediction acts now
  assign fe_dg    = d_go & ~x_fire & ~rp_v & ~rr_e_v & ~rr_i_v & ~(rp_fe & ~rh_r) & ~rr_q_v;   // the DEC prediction acts now
  assign ib_flush = fe_redir & ~fe_dg & ~fe_qg;                                       // (they keep the issue register)
  assign dq_keep  = kd | (fe_dg & rr_d_dly) | fe_qg;                                  // the delay slot / the branch in DQ stays
  assign tgt_fault = ~x_fire & (tgt_f[0] | (~sr_md & tgt_f[31]));
  assign credit    = (6'(qc) + {1'b0, f_infl, 2'b00} + 6'd4) <= 6'(FQ);
  assign iaerr_seq = ~sr_md & fa[28];
  assign pz_seq    = ~f_halt & credit & iaerr_seq & (f_infl == 3'd0);
  // a branch redirect issues the fetch of its target in the same cycle (the fetch queue has just been flushed)
  logic fe_fast, fe_fast_a;
  // fe_fast_a: fe_fast but for the exception's start (x_start: late, from MEM): the address and tag the fetch port shows are chosen without it
  // (m.v -> take -> x_start -> fe_fast -> the I-cache's index was a worst path of the area-technique fits); in the clock x_start is high no
  // request goes out (one would be stale anyway: the flush starts), so a fetch never carries an address its request did not choose
  assign fe_fast_a = (rr_e_v | rr_i_v | fe_dg | fe_qg) & ~x_fire & ~rp_v & ~x_busy & ~tgt_fault;
  assign fe_fast   = fe_fast_a & ~x_start;
`ifdef SH4_PIPE
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst_any && fe_fast && fast_base != tgt_f[31:3])
    $error("fast redirect base differs from selected target");
`endif
`endif
  assign if_req    = fe_fast | (~f_halt & credit & ~iaerr_seq & ~rp_fe & ~x_start);
`ifdef SH4_PIPE
  // Candidate from the registered redirects. If x_start cancels it,
  // if_req is low, so the cache cannot accept a replacement.
  assign if_redirect = fe_fast_a;
`endif
  assign if_addr   = fe_fast_a ? {tgt_f[31:3], 3'b000} : {fa, 3'b000};
  assign if_hx     = fe_fast_a ? tgt_hx : hx({fa, 3'b000});
`ifdef VERILATOR
  always_ff @(posedge clk) if (rst_n && if_hx != hx(if_addr)) $error("sh4_core: if_hx disagrees with if_addr");
`endif
  // ---------------------------------------------------------------- branch target buffer (BTBE, docs/fps15.md)
  // An entry per 64-bit window (the index: the window's address bits): the taken PC-relative branch last seen in it (BRA BSR BT BF, BT/S BF/S; a branch with a delay slot
  // only when the slot is in the same window), its position, its target. A fetch request for a window with an entry whose branch lies at or after the request's offset
  // follows it: the response keeps the halfwords up to the branch (and its slot), the next request is the target's window, and DEC does not redirect (the branch
  // arrives flagged). The lookup is made in the clock after a request is taken (the cache takes one request in two clocks) from the registered fa, and is valid while fa
  // has not changed. EX writes the entry (a clock late) when a PC-relative branch is taken, and clears it when a flagged conditional branch is not taken. Entries
  // are not looked at against the code (the instruction cache's coherence applies: they go with an instruction cache invalidation).
  generate if (BTBE) begin : g_btb
    sh4_sdp #(.AW(BTB_IB), .DW(65 - BTB_IB)) bt_ram (.clk, .ra(fa[BTB_IB-1:0]), .rq(bt_rq), .we(bt_we), .be(8'hFF), .wa(bt_wa_m), .wd(bt_wd_m));
  end else begin : g_nobtb
    assign bt_rq = '0;
  end endgenerate
  assign bt_we   = BTBE & (bt_swp | bt_wi | bt_wn);
  assign bt_wa_m = bt_swp ? bt_sw : bt_wa;
  assign bt_wd_m = (bt_swp | bt_wn) ? '0 : bt_wd;
  // entry = {tag (fa[28:BTB_IB]), target[31:1], delay slot, position, valid}
  // entry = {tag, target[31:1], delay slot, position, strong, valid}
  wire [28-BTB_IB:0] bt_tag  = bt_rq[64-BTB_IB:36];
  wire [31:1]        bt_tgt  = bt_rq[35:5];
  wire               bt_dly  = bt_rq[4];
  wire [1:0]         bt_pos  = bt_rq[3:2];
  wire               bt_str  = bt_rq[1];
  assign bt_ent_hit = bt_rq[0] & (bt_tag == fa[28:BTB_IB]) & (bt_pos >= f_off);
`ifdef SH4_PIPE
  // During a slot replay keep delayed prediction in decode. A fetch
  // redirect here also tags the branch as taken, bypassing rp_arm in DQ.
  wire bt_replay = rp_arm & bt_dly;
`ifdef BTB
`define SH4_PIPE_BTB
  // A flagged branch suppresses decode's redirect. P2 and P4 can
  // change without an I-cache invalidation, so use the fetched opcode
  // for those regions. Block new predictions on the sweep trigger too.
  wire bt_uncached = fa[28] & fa[26];  // if_addr[31:29] is 101 or 111
  assign bt_use = BTBE & bt_stab & bt_ent_hit & sr_md & ~bt_swp & (bt_n != 2'd2) & ~bt_sp_v &
                  ~bt_replay & ~bt_uncached & ~btb_inv;
`else
  assign bt_use = BTBE & bt_stab & bt_ent_hit & sr_md & ~bt_swp & (bt_n != 2'd2) & ~bt_sp_v & ~bt_replay;
`endif
`else
  assign bt_use = BTBE & bt_stab & bt_ent_hit & sr_md & ~bt_swp & (bt_n != 2'd2) & ~bt_sp_v;
`endif
  wire [31:1] bt_hp_t = bt_sp_v ? bt_sp_t : bt_tgt;
  assign bt_p3  = bt_use & bt_dly & (&bt_pos);
  assign bt_hop = bt_sp_v | (bt_use & ~bt_p3);
  // the tag: {slot window, hit, branch position, delay slot, offset}; the slot window keeps only its first halfword and hops
  wire [7:0] if_tag6 = BTBE ? (bt_sp_v ? {1'b0, 1'b1, 1'b1, 2'b00, 1'b0, 2'b00} : {bt_str, 1'b0, bt_use, bt_pos, bt_dly, f_off}) : {6'b000000, f_off};
  wire [TGW-1:0] if_tag_s = if_tag6[TGW-1:0];
  assign if_tag    = fe_fast_a ? {{(TGW-2){1'b0}}, tgt_f[2:1]} : if_tag_s;
  assign resp_ok   = if_rvalid & (f_stale == 3'd0) & ~x_start;
  assign off_r     = {1'b0, if_rtag[1:0]};
  wire [7:0]  rt6    = 8'(if_rtag);
  wire        r_str  = BTBE & rt6[7];
  wire        r_hit  = BTBE & rt6[5];
  wire        r_slw  = BTBE & rt6[6];                                  // the slot window of a delayed branch in the previous window's last halfword
  wire [1:0]  r_bpos = rt6[4:3];
  wire        r_dly  = BTBE & rt6[2];
  wire        r_p3   = r_hit & r_dly & (&r_bpos);                      // ... that branch's own window: it keeps everything, no hop
  wire [1:0]  r_last = r_slw ? 2'd0 : r_p3 ? 2'd3 : r_hit ? (r_bpos + {1'b0, r_dly}) : 2'd3;       // the last halfword the response keeps
  wire        r_jp   = r_hit & ~r_p3;                                  // the last halfword is the one before the fetch's jump
  wire        r_bfl  = r_hit & ~r_slw;                                 // the branch at r_bpos is flagged
  wire [2:0]  enq_c  = {1'b0, r_last} - off_r + 3'd1;
  assign enq_n     = resp_ok ? enq_c : 3'd0;
  // the fetch queue's tail after a response: the candidates from registers, the late signals (the response's offset and valid) only choose
  wire [QB-1:0] qt_pz = qt + QB'(pzw);
  logic [QB-1:0] qt_enq;
  always_comb begin
    if (BTBE) qt_enq = qt_pz + QB'(enq_c);                    // (the response keeps the halfwords up to the BTB's branch: the tag's fields come from the cache's register)
    else case (off_r[1:0])
      2'd0: qt_enq = qt_pz + QB'(3'd4);
      2'd1: qt_enq = qt_pz + QB'(3'd3);
      2'd2: qt_enq = qt_pz + QB'(3'd2);
      default: qt_enq = qt_pz + QB'(3'd1);
    endcase
  end
`ifdef SH4_PIPE
  // The cache has one lookup slot. Accepting a redirect replaces that slot
  // even when the discarded lookup missed and produced no response.
  // IC_STREAM can also return a beat and accept its successor together.
  assign f_infl_n  = (if_req & if_ready) ? 3'd1 : if_rvalid ? 3'd0 : f_infl;
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst_any) begin
    if (f_infl > 3'd1 || f_stale > f_infl) $error("invalid I-cache credits");
    if (if_rvalid && f_infl != 3'd1) $error("unexpected I-cache response");
    if (if_req && if_ready && f_infl != 3'd0 && !if_rvalid && !fe_fast) $error("invalid I-cache replacement");
  end
`endif
`else
  assign f_infl_n  = f_infl + {2'b00, (if_req & if_ready)} - {2'b00, if_rvalid};
`endif
  assign pzw       = pz_pend | pz_seq;
  // dec_take = dq_v & (~ib0.v | iss) & ~srw_pend & sz_ok & ~(fe_redir & ~dq_keep) & ~x_busy & ~x_start & ~rp_fe & ~rp_v, as two terms apart (dtn0: the
  // issue register is empty; dtn1: it issues unless held or stalled) and the late terms (the redirect, the hold, the stall) at the end: one LUT behind them
  wire dtb  = dq_v & ~srw_pend & sz_ok & ~x_busy & ~rp_fe & ~rp_v;
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  // Only an independent MOV or ADD may share issue with the head.
  // The packet advances in order and both instructions retire together.
  // A stall holds the packet. An exception or replay cancels both writes.
  // If an EX load can block the current IB packet, the previous
  // cycle must have transferred that packet from DQ at issue.
  logic pair_ld_hit;
  // Use the valid load result after decode exception masking, just like e_ldw.
  always_ff @(posedge clk) pair_ld_hit <= e_n.ef[4] && ib0.pw1 == d_ent.pr;
  // Decode source use while accepting the packet. Keep this bit
  // with the younger instruction across stalls, redirects and retries.
  (* preserve *) logic pair_needs_reg;
  always_ff @(posedge clk) if (ib_take) pair_needs_reg <= dq_second[15:12] != 4'hE;
  wire pair_raw = pair_needs_reg && e.v && r_ld && pair_ld_hit;
  assign pair_wait = ib_pair && ib0.v && pair_raw;
  wire pair_head = !ib0.ds && !ib0.sq && !ib0_ex && !u.wr0 && !u.br &&
      !u.crw && !u.sleep && !u.ldtlb && !u.trapa && !ib0.srw &&
      (u.fp ? (!fpu_pser && (ib0.fc == 3'd1 || ib0.fc == 3'd2 || u.fpl || u.fps)) :
              (u.is_ld || u.is_st || u.is_alu || u.is_mt)) &&
      !(u.wr1 && ib0.pw1 == pair_dst);
`endif
  assign ib_take = dec_take;
`endif
  wire dtn0 = dtb & ~ib0.v;
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  wire pair_try = ib_pair && !ib0_ex && !rp_v && !x_start;
  assign pair_launch = pair_try && iss;
  // In-order pairs always launch with their head. Validity and
  // exceptions travel on the same pipe as the ordinary port-zero result.
  logic pair_m_tag;
  assign pair_e = e.v && !e.exc && e.rs[3];
  assign pair_m = m.v && pair_m_tag;
  always_ff @(posedge clk) begin
    pair_m_tag <= e.rs[3] && !e.exc;
    pair_win <= ib0.pw0;
    pair_base <= pair_movi ? 32'd0 : pair_byp;
    pair_sel <= pair_movi ? 2'd0 : fsel(ib0.pr, ex_w0, e.pw0, m_p0, m_p1);
    pair_imm <= pair_movr ? 8'd0 : pair_ir[7:0];
  end
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst_any) begin
    if (pair_e && (mp0_n.data !== pair_result || e.rs[2:1] != 2'd0))
      $error("paired adder mismatch pc=%x",e.pc);
    if (e.v && !e.rs[3] && e.va !== alu_va) $error("ordinary ALU operand");
    if (e.v && e.u.is_mt && !e.rs[3] && (opa !== opa2 || opb !== opb2))
      $error("comparison operands changed at %x", e.pc);
  end
`endif
`ifdef VERILATOR
  logic [15:0] pair_check_ir, pair_check_ir_m;
  logic [4:0] pair_check_src, pair_check_src_m;
  wire [31:0] pair_check_imm = {{24{pair_check_ir_m[7]}},pair_check_ir_m[7:0]};
  wire [31:0] pair_expected = pair_check_ir_m[15:12] == 4'hE ? pair_check_imm :
                              pair_check_ir_m[15:12] == 4'h7 ? rf_rd(pair_check_src_m) + pair_check_imm :
                              rf_rd(pair_check_src_m);
  logic [31:0] pair_pc;
  logic [4:0] pair_dst_m;
  longint unsigned p_dual, p_ret, p_replay, p_add, p_mov, p_imm;
  always_ff @(posedge clk) if (!rst_any) begin
    if (pair_launch) begin
      if (!ib_pair || !pair_head || !ib0.sqlast || !(pair_addi || pair_movi || pair_movr) ||
          (u.wr1 && !pair_movi && ib0.pw1 == pair_src) || pair_raw)
        $error("wide issue eligibility pc=%h first=%h second=%h",ib0.pc,ib0.ir,pair_ir);
      if (u.use_r0 || u.sd_r0 || pair_src != ib0.pr || ib0.pw0 != pair_dst)
        $error("wide third port conflict %x + %x", ib0.ir, pair_ir);
      if (!pair_movi && pair_byp !== rf_rd(pair_src)) $error("wide RF bypass");
      pair_pc <= ib0.pc;
      pair_check_ir <= pair_ir;
      pair_check_src <= pair_src;
      p_dual <= p_dual + 1;
      if (pair_addi) p_add <= p_add + 1;
      if (pair_movr) p_mov <= p_mov + 1;
      if (pair_movi) p_imm <= p_imm + 1;
    end
    if (ib0.v && ib_pair && (pair_raw !== (!pair_movi && e_ldw && e.pw1 == pair_src)))
      $error("wide registered load comparison");
    if (ib0.v && ib_pair && !ib0_ex && !rp_v && !x_start && ib_take && dq_pc != ib0.pc+4)
      $error("wide next pc %x expected %x",dq_pc,ib0.pc+4);
    if (pair_e) begin
      if (!e.v || e.pc != pair_pc || e.pw0 != pair_win || !e.u.wr0 ||
          mp0_n.idx != pair_win) $error("wide EX");
      pair_check_ir_m <= pair_check_ir;
      pair_check_src_m <= pair_check_src;
      pair_dst_m <= pair_win;
    end
    if (pair_m) begin
      if (!m.v || !m.last || m.isds || (wn0.en != (ok && !miss)) ||
          (wn0.en && (wn0.idx != pair_dst_m || wn0.data !== pair_expected || ret_n != 2)))
        $error("pair MEM");
      if (miss) p_replay <= p_replay + 1;
      if (ret_n == 2) p_ret <= p_ret + 1;
    end
  end
  final if ($test$plusargs("pair_stats"))
    $display("PAIR dual=%0d retired=%0d replay=%0d add=%0d mov=%0d imm=%0d",
             p_dual,p_ret,p_replay,p_add,p_mov,p_imm);
`endif
`endif
  // Prepare the next decode in parallel with redirect arbitration. A
  // replay blocks dtb. An EX/ISS redirect kills decode unless kd
  // retains the slot, in which case a valid IB0 must itself be the
  // kept delay slot (k0). Actual execution still uses the full iss_b.
  wire dq_ready = ib0.v & ~x_busy & ~sleep_q & ~fp_ser_act & ~rp_wait;
  wire dtn1 = dtb & dq_ready;
`else
  wire dtn1 = dtb & iss_b;
`endif
  wire dt_r = fe_redir & ~dq_keep;
  assign dec_take  = ~dt_r & ~x_start & (dtn0 | (dtn1 & ~irq_hold & ~stall));
  logic dq_load;
  logic byp;
  // (the first halfword of a response goes straight to the output register. Without x_start (late: the exception's start): every use is where x_start has
  //  been dealt with - dq_load has it as its own term, dq_load_nx / ld_ir / ld_pz are used in the branches after it - so the start no longer reaches the
  //  DQ registers' enables through byp: x_cnt -> dr_xflush -> byp -> dq_load_nx -> fpc was a worst path)
  assign byp       = if_rvalid & (f_stale == 3'd0) & (qc == '0) & ~pzw;
  wire  dq_pb = ((qc != '0) | byp);
`ifdef SH4_PIPE
  // If DQ accepts a word when the queue is empty, it must come from
  // this clock's response. Drive the data muxes from the count. Keep
  // response validity, replay and reset on the original enables.
  wire pick_response = (qc == '0);
`endif
  wire dql0 = dq_pb & (~dq_v | (dtn0 & d_last));         // (dq_load without the late terms: nothing leaves DQ unless the issue register is empty)
  wire dql1 = dq_pb & dtn1 & d_last;                     // (... and what the issue adds when neither the hold nor the stall is there)
  assign dq_load   = ~fe_redir & ~x_start & (dql0 | (dql1 & ~irq_hold & ~stall));
  // dec_take / dq_load without the exception's start, for the DEC and fetch registers whose x_start branch comes first (x_start is late: from
  // MEM; dstep -> irq_hold -> x_start -> dec_take -> dq_load -> fpc was a worst path of the area-technique fits): equal where they are used
  logic dec_take_nx, dq_load_nx;
  assign dec_take_nx = ~dt_r & (dtn0 | (dtn1 & ~irq_hold & ~stall));
  assign dq_load_nx  = ~fe_redir & (dql0 | (dql1 & ~irq_hold & ~stall));
`ifdef SH4_PIPE
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst_any && dq_load_nx && (byp !== pick_response))
    $error("sh4_core: invalid fetch source on queue advance");
`endif
`endif
  // the queue count: the four candidates from registers (the response's offset, pzw), the late terms (the response flag, iss, the decode's last step) only choose.
  // qk_*: stays (+ the response's halfwords, + pzw); qd_*: one leaves. Written as lookups on qc, pzw and the offset (no "- 1" of an expression: the mapper
  // turned "late ? x - 1 : x" into a chain of four LUTs behind d_last)
`ifdef FSCHG_SPEC
  // SZ as the decode must see it: the FPU's, toggled by every FSCHG ahead of the instruction being decoded that the FPU has not executed yet (the issue register's, EX's, MEM's:
  // the FPU toggles SZ at the end of the clock the FSCHG is in MEM, a clock after its E)
  assign fp_sz_d = fp_sz ^ (ib0.v & ib0.fsw) ^ (e.v & e.fsw) ^ (m.v & m.fsw); assign sz_ok = 1'b1;
`else
  assign fp_sz_d = fp_sz; assign sz_ok = 1'b1;
`endif
  logic dt_base;
  assign dt_base = dq_v & ~srw_pend & sz_ok & ~x_busy & ~rp_fe & ~rp_v;
  logic [QB:0] qk_n, qd_n, qk_r, qd_r;          // no response: stays / one leaves; a response: stays / one leaves
  always_comb begin
    qk_n = pzw ? (qc + (QB+1)'(1)) : qc;
    qd_n = pzw ? qc : (qc - (QB+1)'(1));
    if (BTBE) begin
      qk_r = qc + (QB+1)'(enq_c) + (QB+1)'(pzw);               // qc + kept + pzw
      qd_r = qc + (QB+1)'(enq_c) + (QB+1)'(pzw) - (QB+1)'(1);
    end else begin
    case ({pzw, off_r[1:0]})                    // qc + (4 - off) + pzw
      3'd0: qk_r = qc + (QB+1)'(4);  3'd1: qk_r = qc + (QB+1)'(3);  3'd2: qk_r = qc + (QB+1)'(2);  3'd3: qk_r = qc + (QB+1)'(1);
      3'd4: qk_r = qc + (QB+1)'(5);  3'd5: qk_r = qc + (QB+1)'(4);  3'd6: qk_r = qc + (QB+1)'(3);  default: qk_r = qc + (QB+1)'(2);
    endcase
    case ({pzw, off_r[1:0]})                    // qc + (4 - off) + pzw - 1
      3'd0: qd_r = qc + (QB+1)'(3);  3'd1: qd_r = qc + (QB+1)'(2);  3'd2: qd_r = qc + (QB+1)'(1);  3'd3: qd_r = qc;
      3'd4: qd_r = qc + (QB+1)'(4);  3'd5: qd_r = qc + (QB+1)'(3);  3'd6: qd_r = qc + (QB+1)'(2);  default: qd_r = qc + (QB+1)'(1);
    endcase
    end
  end
  // one leaves (the queue's head moves on) when the issue / DEC takes the last micro-op of DQ's instruction and the queue has a halfword for it (qc != 0, or the
  // response's first one: not with a pzw ahead of it). d_last (the decode of DQ's opcode and step: three LUT levels from dq_ir / dstep) is the latest term:
  // the next count is formed for both of its values, d_last chooses
  wire qc_nz   = (qc != '0);
  wire qc_resp = if_rvalid & (f_stale == 3'd0);
  wire [QB:0] qc_nx_k = qc_resp ? qk_r : qk_n;     // (nothing leaves)
  wire [QB:0] qc_nx_d = qc_resp ? qd_r : qd_n;     // (one leaves)
  wire qc_ok   = qc_resp ? (qc_nz | ~pzw) : qc_nz;
  wire dc_q0 = ~dq_v;                              // (dc_i0 / dc_i1 for d_last = 0 ...)
  wire dc_q1 = ~dq_v | dt_base;
`ifdef SH4_PIPE
  wire dc_q2 = ~dq_v | dtn0;         // (... dc_i0 for d_last = 1; dc_i1 for d_last = 1 is dc_q1)
`else
  wire dc_q2 = ~dq_v | (dt_base & ~ib0.v);         // (... dc_i0 for d_last = 1; dc_i1 for d_last = 1 is dc_q1)
`endif
  wire lv_l0 = qc_ok & dc_q0;                      // d_last = 0: dc_i0 = dc_i1 = ~dq_v
`ifdef SH4_PIPE
  // Redirects clear qc before this candidate can be consumed.
  wire dq_advance = dq_ready & ~irq_hold & ~stall;
  wire lv_l1 = qc_ok & (dq_advance ? dc_q1 : dc_q2); // d_last = 1
`ifdef SH4_PAIR
  // Resolve the two-word candidate before the late load and last
  // decisions. qd_r and qd_n include response truncation and poison.
  wire [QB:0] qc_nx_d2 = qc_nx_d - (QB+1)'(1);
  wire [QB:0] qc_pop = wide_pop ? qc_nx_d2 : qc_nx_d;
  (* keep *) wire [QB:0] qc_nx_l0 = lv_l0 ? qc_pop : qc_nx_k;
  (* keep *) wire [QB:0] qc_nx_l1 = lv_l1 ? qc_pop : qc_nx_k;
  wire [QB:0] qc_nx = d_last ? qc_nx_l1 : qc_nx_l0;
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst_any && dq_load_nx) begin
    if (fpc_step != fpc + (wide_pop ? 32'd4 : 32'd2)) $error("PC step");
    if (qh_step != qh + (wide_pop ? QB'(2) : QB'(1))) $error("queue step");
  end
`endif
`else
  (* keep *) wire [QB:0] qc_nx_l0 = lv_l0 ? qc_nx_d : qc_nx_k;
  (* keep *) wire [QB:0] qc_nx_l1 = lv_l1 ? qc_nx_d : qc_nx_k;
  wire [QB:0] qc_nx_base = d_last ? qc_nx_l1 : qc_nx_l0;
  wire [QB:0] qc_nx = qc_nx_base - (QB+1)'(wide_pop && dq_load_nx);
`endif
`else
  wire lv_l1 = qc_ok & (iss ? dc_q1 : dc_q2);      // d_last = 1
  (* keep *) wire [QB:0] qc_nx_l0 = lv_l0 ? qc_nx_d : qc_nx_k;
  (* keep *) wire [QB:0] qc_nx_l1 = lv_l1 ? qc_nx_d : qc_nx_k;
  wire [QB:0] qc_nx = d_last ? qc_nx_l1 : qc_nx_l0;
`endif
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst_any && (x_busy_q != (x_cnt != 2'd0) || x_fire_q != (x_cnt == 2'd1))) $error("x_busy / x_fire registers disagree with x_cnt");
`ifdef SH4_PIPE
  always_ff @(posedge clk) if (!rst_any) begin
    if (hz_cr_q != (|(cr_r_u & cr_w_e) | |(mem_cr_reads(ib0) & cr_w_m)))
      $error("control-register hazard register disagrees");
    if (ib0.v && ib0.f_wn && ib0.f_ru && !(u.fp && (u.fop == F_FLOAT || u.fop == F_STS)))
      $error("unexpected late FPUL consumer");
  end
`else
  always_ff @(posedge clk) if (!rst_any && hz_cr_q != |(cr_r_u & (cr_w_e | cr_w_m))) $error("control-register hazard register disagrees");
`endif
  logic x_start_q; always_ff @(posedge clk) x_start_q <= x_start | rp_v;
  always_ff @(posedge clk) if (!rst_any && !x_start_q && ib0.v && ib0.h_shd && (((m_p1.en & (m_p1.idx == ib0.pb)) | (ex_w0 & (e.pw0 == ib0.pb))) != ((m_p1.en & shd_a_q) | shd_b_q))) $error("shift-amount hazard registers disagree");
  always_ff @(posedge clk) if (!rst_any && !x_start_q && ib0.v && (e_ldw & ((u.use_a && ib0.pa == e_ldi) | (u.use_b && ib0.pb == e_ldi) | (u.use_r0 && ib0.pr == e_ldi))) != hz_ld_q) $error("load-use hazard register disagrees");
  always_ff @(posedge clk) if (!rst_any && !x_start && !fe_redir &&
`ifdef SH4_PIPE
      (qc_nx != qc - (QB+1)'(dq_load) - (QB+1)'(wide_pop && dq_load) + (QB+1)'(enq_n) + (QB+1)'(pzw)))
`else
      (qc_nx != qc - (QB+1)'(dq_load) + (QB+1)'(enq_n) + (QB+1)'(pzw)))
`endif
    $error("queue count candidates disagree");
`endif
  function automatic logic dly_of(input logic [15:0] x);      // delayed branch (flat from the opcode)
    dly_of = (x[15:12] == 4'hA) | (x[15:12] == 4'hB) | (x[15:8] == 8'h8D) | (x[15:8] == 8'h8F) |
             (x[15:12] == 4'h0 && x[7:0] == 8'h23) | (x[15:12] == 4'h0 && x[7:0] == 8'h03) |                // BRAF BSRF
             (x[15:12] == 4'h4 && (x[7:0] == 8'h2B || x[7:0] == 8'h0B)) | (x == 16'h000B) | (x == 16'h002B);  // JMP JSR RTS RTE
  endfunction
`ifdef SH4_PIPE
  wire [15:0] half0 = be_m ? bswap16(if_half0) : if_half0;
  wire [15:0] half1 = be_m ? bswap16(if_half1) : if_half1;
  wire [15:0] first_hw = if_second ? half1 : half0;
  assign ld_ir = pick_response ? first_hw : q_h[qh];
`ifdef DQ_PRE
  function automatic logic [4:0] predecode(input logic [15:0] x);
    return {seq_of(x, 1'b0), (x[15:12] == 4'hF && x[3:0] >= 4'h6 && x[3:0] <= 4'hC), seq_lastidx(x)};
  endfunction
  // Keep the way select after the two decoders. The tag comparisons can
  // finish while the data RAMs supply both possible instructions.
  (* keep *) wire [4:0] pre0 = predecode(half0);
  (* keep *) wire [4:0] pre1 = predecode(half1);
`endif
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst_any && if_rvalid && first_hw != hw[off_r[1:0]])
    $error("I-cache first halfword disagrees with response");
`endif
  assign ld_pz = pick_response ? 1'b0 : q_pz[qh];
  logic ld_bf, ld_bs;                                         // BTB flags of the halfword loaded now
  assign ld_bf = BTBE & (pick_response ? (r_bfl & (off_r[1:0] == r_bpos)) : q_bf[qh]);
  assign ld_bs = BTBE & (pick_response ? r_str : q_bs[qh]);
  assign ld_jp = BTBE & (pick_response ? (r_jp & (off_r[1:0] == r_last)) : q_jp[qh]);
`else
  assign ld_ir = byp ? hw[off_r[1:0]] : q_h[qh];
  assign ld_pz = byp ? 1'b0 : q_pz[qh];
  logic ld_bf, ld_jp, ld_bs;                                         // BTB flags of the halfword loaded now
  assign ld_bf = BTBE & (byp ? (r_bfl & (off_r[1:0] == r_bpos)) : q_bf[qh]);
  assign ld_bs = BTBE & (byp ? r_str : q_bs[qh]);
  assign ld_jp = BTBE & (byp ? (r_jp & (off_r[1:0] == r_last)) : q_jp[qh]);
`endif
  assign ld_ds = dq_v ? dly_of(dq_ir) : dec_ds;               // the halfword loaded now is a delay slot
  // (from the queue only: a halfword that comes straight from a response is predicted in DEC)
`ifdef SH4_PIPE
`ifdef SH4_PAIR
  // The second opcode is from the next queue entry. Decode only pairs
  // that cannot redirect, change modes or need a second memory operation.
  // Read both halves of the pair at the same queue index. Rotate
  // the inputs of the second selector by one, including the flags.
  wire [15:0] neighbor_hw [FQ];
  wire [FQ-1:0] neighbor_pz, neighbor_bf, neighbor_jp;
  genvar gn;
  generate for (gn = 0; gn < FQ; gn = gn+1) begin : g_neighbor
    localparam int N = (gn + 1) % FQ;
    assign neighbor_hw[gn] = q_h[N];
    assign neighbor_pz[gn] = q_pz[N];
    assign neighbor_bf[gn] = q_bf[N];
    assign neighbor_jp[gn] = q_jp[N];
  end endgenerate
  wire [15:0] qa = q_h[qh], qb = neighbor_hw[qh];
  wire qa_cmp = (qa[15:12] == 4'h2 && qa[3:0] == 4'h8) ||
                (qa[15:12] == 4'h3 && (qa[3:0] == 0 || qa[3:0] == 2 ||
                 qa[3:0] == 3 || qa[3:0] == 6 || qa[3:0] == 7));
  wire qa_ld = (qa[15:12] == 4'h6 && qa[3:0] <= 2) ||
               qa[15:12] == 4'h5 || qa[15:12] == 4'hD || qa[15:12] == 4'h9;
  wire qa_st = (qa[15:12] == 4'h2 && qa[3:0] <= 2) || qa[15:12] == 4'h1;
  // FPUL transfers and conversions, FNEG/FABS and FLDI0/1 have
  // no GPR destination or R0 input. They use one decode step in
  // both move sizes. Keep FPSCR serialization and FD exclusions.
  wire qa_scalar = qa[3:0] == 4'hD &&
                   (qa[7:4] <= 5 || qa[7:5] == 3'b100);
  // Single-word FMOV without pointer updates. The address of
  // an indexed FMOV uses the free B port for R0. The decoded move
  // size includes older toggles, except one still in DQ itself.
  wire qa_move = !fp_sz_d && !(dq_v && dq_ir == 16'hF3FD) &&
                 (qa[3:1] == 3'b011 || qa[3:0] == 8 || qa[3:0] == 10 || qa[3:0] == 12);
  wire qa_fp = FPU && qa[15:12] == 4'hF &&
               (qa_scalar || qa_move || qa[3:0] <= 2 || qa[3:0] == 4 || qa[3:0] == 5 || qa[3:0] == 14) &&
               !fpu_pser && !sr_fd && !srw_pend && !(dq_v && d_ent.srw);
  wire qb_mov = qb[15:12] == 4'h6 && qb[3:0] == 4'h3;
  wire qb_legal = qb_mov || qb[15:12] == 4'h7 || qb[15:12] == 4'hE;
  wire qa_conflict = qa_ld && ((qa[11:8] == qb[11:8]) || (qb_mov && qa[11:8] == qb[7:4]));
  assign wide_pop = qc >= 2 && !ld_ds && !rp_arm && !q_pz[qh] && !neighbor_pz[qh] &&
                    !(BTBE && (q_bf[qh] || q_jp[qh] || neighbor_bf[qh] || neighbor_jp[qh])) &&
                    (qa_cmp || qa_ld || qa_st || qa_fp) && qb_legal && !qa_conflict;
  always_ff @(posedge clk) begin
    if (dq_load_nx) begin dq_pair <= wide_pop; dq_second <= qb; end
    if (ib_take) begin ib_pair <= dq_pair; ib_second <= dq_second; end
  end
`ifdef VERILATOR
  always_ff @(posedge clk) if (!rst_any) begin
    if (qc >= 2 && {qb, neighbor_pz[qh], neighbor_bf[qh], neighbor_jp[qh]} !=
        {q_h[qh + QB'(1)], q_pz[qh + QB'(1)], q_bf[qh + QB'(1)], q_jp[qh + QB'(1)]})
      $error("second queue entry disagrees with wrapped index");
    if (dq_load && wide_pop && (ld_ir != qa || byp || ld_pz || ld_bf || ld_jp || ld_ds || qc < 2))
      $error("wide consumed invalid queue entry");
    if (dq_v && dq_pair && (dqds || dq_pz || dq_bf || d_seq || !d_last || d_ent.u.br ||
        d_ent.u.wr0 || d_ent.u.use_r0 || d_ent.u.sd_r0 || d_ent.ill || d_ent.srw || dq_res))
      $error("wide decode pc=%h first=%h second=%h",dq_pc,d_ir,dq_second);
    if (dq_v && dq_pair && d_ent.u.am == AM_R0 &&
        (!(d_ent.u.fpl || d_ent.u.fps) || !dp.use_r0 || dp.use_b || d_ent.agi != 3'd4 ||
         !d_ent.u.use_b || d_ent.pb != phys(6'd0,bk) || fp_sz_d))
      $error("invalid indexed pair decode");
    if (ib0.v && ib_pair && u.am == AM_R0 && !ib0_ex && !x_start && !rp_v && iss &&
        (ib0.agi != 3'd4 || ib0.pb != phys(6'd0,bk) || e_n.vr !== rf_rd(phys(6'd0,bk)) ||
         e_n.sr !== fsel(phys(6'd0,bk), ex_w0, e.pw0, m_p0, m_p1)))
      $error("invalid indexed pair issue");
    if (qc > FQ) $error("wide count");
  end
`endif
`endif
`endif
  assign dq_after_dp = (dec_take & d_ent.pred & ~dec_ds & ~dq_qp & ~dq_bf) | rr_d_v;
  assign pq = BP & (qc != '0) & (~dq_v | (dec_take & d_last)) & ~fe_redir & ~x_start & ~q_pz[qh] & ~ld_ds &
              ((q_h[qh][15:8] == 8'h89) | (q_h[qh][15:8] == 8'h8B)) & ((q_h[qh][7] & ~(&q_h[qh][6:1])) | bht_q) & ~dq_after_dp & ~(BTBE & q_bf[qh]);
  always_comb begin
    for (int j = 0; j < 4; j++) hw[j] = be_m ? bswap16(if_rdata[16*j +: 16]) : if_rdata[16*j +: 16];
  end

`ifdef SH4_PIPE

  // One update per conditional branch. Transport the observed counter
  // with the instruction, avoiding a third read for the saturating update.
  always_ff @(posedge clk) begin
    if (bht_wv) begin bht_a[bht_wa] <= bht_wd; bht_b[bht_wa] <= bht_wd; end
    bht_ra_q <= bht_a[bht_ra];
    bht_rb_q <= bht_b[bht_rb];
    bht_previous <= bht_wd;
    bht_forward_a <= bht_collision;
    bht_forward_b <= bht_wv && (bht_wa == bht_rb);
    bht_wv <= br_v & br_cond & ~rst_any;
    bht_wa <= bht_index(e.pc[2*BHT_W:1]);
    bht_wd <= bht_update(bht_ex, br_taken);
    bht_advance <= dq_load_nx;
    if (bht_advance) bht_hold <= bht_now;
    if (dec_take_nx) bht_ib <= bht_dec;
    bht_ex <= bht_ib;
  end
`endif

  // BTB: the entry's write (a clock after the branch is in EX), the target FIFO, the sweep, the lookup's validity
  generate if (BTBE) begin : g_btbc
    wire bt_kind = (e.u.bk == B_BRA) | (e.u.bk == B_BSR) | (e.u.bk == B_BT) | (e.u.bk == B_BF);
    assign bt_push = if_req & if_ready & bt_hop & ~fe_redir & ~x_start;
    assign bt_pop  = dq_load_nx & ld_jp;
    always_ff @(posedge clk) begin
      bt_wn <= br_v & br_cond & ~br_taken & e.bf & ~e.bs & ~x_start & ~rp_v & ~rst_any;                    // a conditional branch the BTB took (a weak entry) and that did not: forget it
      bt_wa <= e.pc[BTB_IB+2:3];
      // (a strong entry that was wrong becomes weak: rewritten as the taken case's data with the strength cleared)
      bt_wd <= {e.pc[31:BTB_IB+3], br_tgt_act[31:1], e.u.dly, e.pc[2:1], br_taken, 1'b1};
      bt_wi <= br_v & bt_kind & (br_taken | (br_cond & e.bf & e.bs)) & ~x_start & ~rp_v & ~rst_any;
`ifdef SH4_PIPE_BTB
      // The M10K has no read-during-write guarantee. Discard a lookup
      // that collides with training or the final invalidation write.
      bt_stab <= ~(if_req & if_ready) & ~fe_redir & ~x_start & ~rst_any &
                 ~(bt_we & (fa[BTB_IB-1:0] == bt_wa_m));
`else
      bt_stab <= ~(if_req & if_ready) & ~fe_redir & ~x_start & ~rst_any;
`endif
      if (rst_any | x_start | fe_redir) bt_sp_v <= 1'b0;
      else if (if_req & if_ready) begin
        bt_sp_v <= bt_use & bt_p3 & ~bt_sp_v;                                   // (a delayed branch in a window's last halfword: its slot window is the next request)
        bt_sp_t <= bt_tgt;
      end
      if (rst_any) begin bt_swp <= 1'b1; bt_sw <= '0; end                          // (the sweep after a reset clears the RAM)
      else if (btb_inv) begin bt_swp <= 1'b1; bt_sw <= '0; end
`ifdef SH4_PIPE_BTB
      // A fetched branch can wait for its delay slot throughout an
      // I-cache sweep. Count final micro-ops so that all pre-invalidate
      // instructions drain before training resumes, even under stalls.
      else if (bt_swp && e.v && e.last) begin bt_sw <= bt_sw + 1'b1; if (&bt_sw) bt_swp <= 1'b0; end
`else
      else if (bt_swp) begin bt_sw <= bt_sw + 1'b1; if (&bt_sw) bt_swp <= 1'b0; end
`endif
`ifdef SH4_PIPE_BTB
`undef SH4_PIPE_BTB
`endif
      // (a two-entry ring: a push writes the entry the write pointer names, a pop only moves the read pointer: the late pop (the decode's last step) reaches three flip-flops)
      if (rst_any | x_start | fe_redir) begin bt_n <= 2'd0; bt_wp <= 1'b0; bt_rp <= 1'b0; end
      else begin
        if (bt_push) begin if (bt_wp) bt_t1 <= {bt_hp_t, 1'b0}; else bt_t0 <= {bt_hp_t, 1'b0}; bt_wp <= ~bt_wp; end
        if (bt_pop) bt_rp <= ~bt_rp;
        bt_n <= bt_n + {1'b0, bt_push} - {1'b0, bt_pop};
      end
    end
  end else begin : g_nobtbc
    assign bt_push = 1'b0; assign bt_pop = 1'b0;
    always_comb begin bt_wi = 1'b0; bt_wn = 1'b0; bt_wa = '0; bt_wd = '0; bt_stab = 1'b0; bt_swp = 1'b0; bt_sw = '0; bt_n = 2'd0; bt_t0 = '0; bt_t1 = '0; bt_wp = 1'b0; bt_rp = 1'b0; end
  end endgenerate
`ifdef VERILATOR
  longint n_bt_push = 0, n_bt_wi = 0, n_bt_wn = 0, n_bt_flag = 0, n_bt_miss = 0, n_bt_sp = 0;
  always_ff @(posedge clk) begin
    if (bt_push) n_bt_push <= n_bt_push + 1;
    if (bt_push & bt_sp_v) n_bt_sp <= n_bt_sp + 1;
    if (bt_wi) n_bt_wi <= n_bt_wi + 1;
    if (bt_wn) n_bt_wn <= n_bt_wn + 1;
    if (dec_take & dq_bf) n_bt_flag <= n_bt_flag + 1;
    if (br_redir & e.bf) n_bt_miss <= n_bt_miss + 1;
  end
  longint n_rdk [16], n_okk [16]; initial for (int i = 0; i < 16; i++) begin n_rdk[i] = 0; n_okk[i] = 0; end
  longint n_rd_cond = 0, n_rd_jmp = 0, n_rd_ri = 0, n_rd_cond_bf = 0, n_br_cond = 0, n_br_taken = 0, n_rd_bra = 0, n_d_go = 0, n_q_go = 0;
  always_ff @(posedge clk) begin
    if (br_redir & ~x_start & ~rp_v) begin if (br_cond) begin n_rd_cond <= n_rd_cond + 1; if (e.bf) n_rd_cond_bf <= n_rd_cond_bf + 1; end else n_rd_jmp <= n_rd_jmp + 1; end
    if (br_iss & ~x_start) n_rd_ri <= n_rd_ri + 1;
    if (br_redir & br_cond & ~x_start & ~rp_v) n_rdk[{e.u.dly, (e.va < e.pc), br_taken, e.bf}] <= n_rdk[{e.u.dly, (e.va < e.pc), br_taken, e.bf}] + 1;
    if (br_v & br_cond & ~x_start & ~rp_v & ~br_redir) n_okk[{e.u.dly, (e.va < e.pc), br_taken, e.bf}] <= n_okk[{e.u.dly, (e.va < e.pc), br_taken, e.bf}] + 1;
    if (br_v & br_cond) begin n_br_cond <= n_br_cond + 1; if (br_taken) n_br_taken <= n_br_taken + 1; end
    if (fe_dg) n_d_go <= n_d_go + 1;
    if (fe_qg) n_q_go <= n_q_go + 1;
  end
`ifdef BR_STATS
  final $display("BRANCHES: cond %0d (taken %0d), EX redirects: cond %0d (of them BTB-flagged %0d) other %0d, ISS redirects %0d, DEC-predicted redirects %0d, DQ-predicted %0d", n_br_cond, n_br_taken, n_rd_cond, n_rd_cond_bf, n_rd_jmp, n_rd_ri, n_d_go, n_q_go);
  final begin $write("COND mispredict / correct by {dly,backward,taken,flagged}:"); for (int i = 0; i < 16; i++) $write(" %b:%0d/%0d", i[3:0], n_rdk[i], n_okk[i]); $write("\n"); end
`endif
  final if (BTBE && $test$plusargs("btbstats")) $display("BTB: %0d requests followed (%0d of them slot windows), %0d entries written, %0d forgotten, %0d flagged branches decoded, %0d flagged branches mispredicted", n_bt_push, n_bt_sp, n_bt_wi, n_bt_wn, n_bt_flag, n_bt_miss);
  always_ff @(posedge clk) if (BTBE && !rst_any && dq_v && dq_bf && !(dp.br && (dp.bk == B_BRA || dp.bk == B_BSR || dp.bk == B_BT || dp.bk == B_BF))) $error("BTB: a flagged halfword is not a PC-relative branch: %h", d_ir);
`endif

  // =====================================================================================
  //  sequential logic
  // =====================================================================================
  // issue-buffer update.  Everything is decided from registered state except 'iss' (the last select): the candidates for the
  // "issued" and "not issued" cases are formed first.
  // the delay slot of a redirecting delayed branch is kept, all of its micro-ops: the one in ib0 and the rest still in DQ
  logic k0, kd;
  assign k0 = ib0.v & ib0.ds & rr_keep & ~x_fire & ~rp_v;
  assign kd = dqds & rr_keep & ~x_fire & ~rp_v & (~ib0.v | k0);
  // the data is loaded (clock enable dec_take) or held; an entry that leaves without a successor keeps its data, invalid
  logic ib0_vn;
  wire ev_nx = iss & ~x_start & ~rp_v;                 // EX / MEM hold a valid bundle in the next clock
  wire mv_nx = e.v & ~e_kill & ~x_start & ~rp_v;
`ifdef SH4_PIPE
  assign ib0_vn = ib_take ? 1'b1 : ib_flush ? (k0 & ~iss & ib0.v) : (ib0.v & ~iss);
`else
  assign ib0_vn = dec_take ? 1'b1 : ib_flush ? (k0 & ~iss & ib0.v) : (ib0.v & ~iss);
`endif

`ifdef SH4_EARLY
  // Compare both candidates before the late issue decision. r_ld is the
`ifdef SH4_PIPE
  // registered ib_take, and e.v already includes the exception and replay flushes.
`else
  // registered dec_take, and e.v already includes the exception and replay flushes.
`endif
  logic shd_a_ld, shd_a_hold, shd_b_ld;
  assign shd_a_q = r_ld ? shd_a_ld : shd_a_hold;
  assign shd_b_q = r_ld & e.v & shd_b_ld;
`endif

  always_ff @(posedge clk) begin
    if (rst_any) begin
      hz_ld_q <= 1'b0; hz_cr_q <= 1'b0;
`ifdef SH4_EARLY
      shd_a_ld <= 1'b0; shd_a_hold <= 1'b0; shd_b_ld <= 1'b0;
`else
      shd_a_q <= 1'b0; shd_b_q <= 1'b0;
`endif
      e.v <= 1'b0; m.v <= 1'b0; m_p0.en <= 1'b0; m_p1.en <= 1'b0; w_p0.en <= 1'b0; w_p1.en <= 1'b0; ib0.v <= 1'b0; e_kill <= 1'b0;   // (valid bits only)
      sr_md <= 1'b1; sr_rb <= 1'b1; sr_bl <= 1'b1; sr_fd <= 1'b0; sr_imask <= 4'hF;
      sr_m <= 1'b0; sr_q <= 1'b0; sr_s <= 1'b0; sr_t <= 1'b0;
      vbr <= 32'd0; reg_expevt <= rst_n ? 12'h20 : 12'h0;
      fa <= 29'(32'hA000_0000 >> 3); f_off <= 2'd0; f_halt <= 1'b0; f_infl <= 3'd0; f_stale <= 3'd0; pz_pend <= 1'b0;
      qh <= '0; qt <= '0; qc <= '0; fpc <= 32'hA000_0000; dec_ds <= 1'b0; dqds <= 1'b0; dq_v <= 1'b0; dq_bf <= 1'b0;
      sleep_q <= 1'b0; x_cnt <= 2'd0; x_busy_q <= 1'b0; x_fire_q <= 1'b0; fp_ser_act <= 1'b0;
      rr_e_v <= 1'b0; rr_i_v <= 1'b0; rr_keep <= 1'b0; rp_v <= 1'b0; rp_wait <= 1'b0; rp_arm <= 1'b0; dq_res <= 1'b0; dstep <= 3'd0; rr_d_v <= 1'b0; rr_q_v <= 1'b0;
    end else begin
      // ---------------------------------------------------------------- pipeline registers
`ifdef SH4_PIPE
      if (ib_take) ib0 <= d_ent;
`else
      if (dec_take) ib0 <= d_ent;
`endif
      // the load-use hazard of the next clock: EX holds this clock's issue (its destination, ib0.pw1, if it is a load) and ib0 the
`ifdef SH4_PIPE
      // instruction DEC hands over now; both are known here, the late `iss` and `ib_take` only choose
      hz_ld_q <= iss & ~x_start & ~rp_v & u.wr1 & ~ib0_ex & ib_take &
`else
      // instruction DEC hands over now; both are known here, the late `iss` and `dec_take` only choose
      hz_ld_q <= iss & ~x_start & ~rp_v & u.wr1 & ~ib0_ex & dec_take &
`endif
                 ((d_ent.u.use_a && d_ent.pa == ib0.pw1) | (d_ent.u.use_b && d_ent.pb == ib0.pw1) | (d_ent.u.use_r0 && d_ent.pr == ib0.pw1));
      // the shift-amount hazard of the next clock: the register ib0 will hold (the one DEC hands over, or the one it holds), against the
      // port MEM will have (EX's now: mp1_n.idx) and against EX's next write (this clock's issue)
      // the control-register hazard of the next clock: the register ib0 will hold (DEC's or its own) reads, against what EX will hold (this clock's issue)
`ifdef SH4_PIPE
      // and what MEM will hold (EX's now); the late `iss` and `ib_take` only choose
      hz_cr_q <= (ib_take ? (|(d_ent.crm & cr_wmask(u)) & ev_nx) | (|(mem_cr_reads(d_ent) & e.cwm) & mv_nx)
                           : (|(ib0.crm & cr_wmask(u)) & ev_nx) | (|(mem_cr_reads(ib0) & e.cwm) & mv_nx));
`else
      // and what MEM will hold (EX's now); the late `iss` and `dec_take` only choose
      hz_cr_q <= (dec_take ? (|(d_ent.crm & cr_wmask(u)) & ev_nx) | (|(d_ent.crm & e.cwm) & mv_nx)
                           : (|(ib0.crm & cr_wmask(u)) & ev_nx) | (|(ib0.crm & e.cwm) & mv_nx));
`endif
`ifdef SH4_EARLY
      shd_a_ld <= (mp1_n.idx == d_ent.pb);
      shd_a_hold <= (mp1_n.idx == ib0.pb);
`ifdef SH4_PIPE
      shd_b_ld <= e_n.u.wr0 & ~ib0_ex & (d_ent.pb == e_n.pw0);
`else
      shd_b_ld <= u.wr0 & ~ib0_ex & (d_ent.pb == ib0.pw0);
`endif
`else
`ifdef SH4_PIPE
      shd_a_q <= (mp1_n.idx == (ib_take ? d_ent.pb : ib0.pb));
      shd_b_q <= iss & ~x_start & ~rp_v & e_n.u.wr0 & ~ib0_ex & ib_take & (d_ent.pb == e_n.pw0);
`else
      shd_a_q <= (mp1_n.idx == (dec_take ? d_ent.pb : ib0.pb));
      shd_b_q <= iss & ~x_start & ~rp_v & u.wr0 & ~ib0_ex & dec_take & (d_ent.pb == ib0.pw0);
`endif
`endif
      ib0.v <= ib0_vn;
      if (x_start) ib0.pr <= 5'd23;             // R15 is read through the R0 port for SGR (ib0 is discarded at x_fire)
`ifdef FPU_FWD_MLAB
      e_sq_op_q <= u.is_st | (u.mop == MO_PREF);
      m_pref_q <= e.v & (e.u.mop == MO_PREF);
`endif
      e <= e_n; if (x_start | rp_v) e.v <= 1'b0;          // (every use of a bundle's fields is qualified by its valid bit)
      e_kill <= br_a & ~e.u.dly & ~miss;
      m <= m_n;
      m_p0 <= mp0_n; m_p1 <= mp1_n;
      if (x_start | rp_v) begin m_p0.en <= 1'b0; m_p1.en <= 1'b0; end
      w_p0 <= wn0; w_p1 <= wn1;
      if (x_start | rp_v) m.v <= 1'b0;
      // the bundle that was in MEM when a replay flush starts is dropped (ok = 0 through rp_v); EX is cleared above

      // ---------------------------------------------------------------- redirect requests (registered)
      rr_e_v <= br_a & ~miss;
      rr_e_tgt <= re_tgt;
      rr_keep <= (br_a & ~miss) ? e.u.dly : br_ik;   // (rr_e_v ? EX's slot flag : rr_i_v & the issue's)
      rr_i_v <= br_iss & ~x_start;
      // (while a DEC prediction waits for its slot, its branch is in ib0: no register-indirect branch is there)
`ifdef SH4_EARLY
      // Capture the PC-relative target while DQ is valid. The request
      // still requires dec_take. Only a branch waiting for its delay slot
      // needs to hold the previous value, and dec_ds is set throughout.
      if (dq_v && d_ent.pred && !dec_ds)
`else
      if (dec_take & d_ent.pred & ~dec_ds)
`endif
`ifdef SH4_PIPE
        rr_id_tgt <= d_redirect;
`else
        rr_id_tgt <= d_rel;                      // (the decoder's PC-relative address: pc + 4 + the displacement)
`endif
      // (a BT / BF without slot is predicted from DQ unless it came straight from a response: then here)
      if (dec_take & d_ent.pred & ~dec_ds & (dp.dly | ~dq_qp) & ~(BTBE & dq_bf)) begin rr_d_v <= 1'b1; rr_d_dly <= dp.dly; end
      else if (fe_redir | x_start) rr_d_v <= 1'b0;         // acted on, or the branch was flushed by an older redirect
      rr_q_v <= pq;
      // (two adders: the queue head and the bypassed response, the late response flag selects last)
      rr_q_tgt <= fpc + 32'd4 + {{23{q_h[qh][7]}}, q_h[qh][7:0], 1'b0};
      // marks the instruction in DQ as predicted here (cleared when it leaves DQ)
      dq_qp <= pq | (dq_qp & ~(dec_take & d_last) & ~(fe_redir & ~dq_keep) & ~x_start);
      rp_v <= miss;
      if (dec_take && dq_res) rp_arm <= 1'b0;                    // the resumed micro-op has been decoded
      if (x_start) rp_arm <= 1'b0;
      if (dr_mv | (m.v & m.st & ~ex_any & ~rp_v)) begin rp_pc <= m.isds ? m_pcd : m.pc; rp_ipc <= m.pc; rp_step <= m.sqs; end   // (the miss flag is late)
      if (miss) rp_arm <= 1'b1;
      if (rp_v) rp_wait <= 1'b1;
      if (rp_wait & ~rh_r & ~rp_v) rp_wait <= 1'b0;
      if (x_start) begin rr_e_v <= 1'b0; rr_i_v <= 1'b0; rp_v <= 1'b0; rp_wait <= 1'b0; end

      // ---------------------------------------------------------------- commit (MEM)
      if (ok) begin                                // (a load that misses commits nothing else: only its register writes are gated by 'miss')
        if (m.t_we) sr_t <= m.t_val;
        if (m.mq_we) begin sr_m <= m.m_val; sr_q <= m.q_val; end
        if (m.clrs) sr_s <= 1'b0;
        if (m.sets) sr_s <= 1'b1;
        if (m.wpr)  pr_r <= m_pcd;
        if (m.rte) begin
          sr_md <= ssr[30]; sr_rb <= ssr[29]; sr_bl <= ssr[28]; sr_fd <= ssr[15];
          sr_m <= ssr[9]; sr_q <= ssr[8]; sr_imask <= ssr[7:4]; sr_s <= ssr[1]; sr_t <= ssr[0];
        end
        if (m.cw) begin
          case (m.cr)
            CR_SR: begin
              sr_md <= m.wdat[30]; sr_rb <= m.wdat[29]; sr_bl <= m.wdat[28]; sr_fd <= m.wdat[15]; sr_m <= m.wdat[9]; sr_q <= m.wdat[8];
              sr_imask <= m.wdat[7:4]; sr_s <= m.wdat[1]; sr_t <= m.wdat[0];
            end
            CR_GBR: gbr <= m.wdat;   CR_VBR: vbr <= m.wdat;   CR_SSR: ssr_r <= {m.wdat[30:28], m.wdat[15], m.wdat[9:8], m.wdat[7:4], m.wdat[1:0]};
            CR_SPC: spc <= m.wdat;   CR_DBR: dbr <= m.wdat;   CR_PR:  pr_r <= m.wdat;
            default: ;
          endcase
        end
        if (m.sleep) sleep_q <= 1'b1;
        if (m.st && m_mem_int) begin
          case (m.ea[7:2])
            6'h03: reg_tea    <= m.wdat;
            6'h08: reg_tra    <= m.wdat[9:2];
            6'h09: reg_expevt <= m.wdat[11:0];
            6'h0A: reg_intevt <= m.wdat[11:0];
            default: ;
          endcase
        end
      end
      if (fpu_t_we) sr_t <= fpu_t_val;

      // ---------------------------------------------------------------- exception sequence
      if (x_start) begin x_cnt <= 2'd2; sleep_q <= 1'b0; end
      else if (x_busy) x_cnt <= x_cnt - 2'd1;
      x_busy_q <= x_start | (x_cnt == 2'd2);          // (x_cnt: 0 idle, 2 the start's clock after, 1 = x_fire)
      x_fire_q <= (x_cnt == 2'd2);
      // (the sequence's registers load in every clock the sequence is idle, not only in the one that starts it: nothing reads them before
      //  x_fire, and the clock enable is then one term, not take / fpx_go / irq_go behind it)
      if (!x_busy) begin
        if (take) begin
          x_kind <= sr_bl ? 2'd2 : 2'd0;
          x_code <= m.trapa ? EX_TRAPA : ecode_x(m.ecode);
          x_spcv <= (m.trapa | m.isds) ? m_pcd : m.pc;
          x_offv <= 32'h100; x_is_nmi <= 1'b0;
          // TEA of an address error: written as the exception starts (nothing reads it before x_fire; no exception handler runs before)
          if (~sr_bl & ~m.trapa & (m.ecode == ecode_c(EX_ADERR_R) || m.ecode == ecode_c(EX_ADERR_W))) reg_tea <= m.ea;
          if (~sr_bl & m.trapa) reg_tra <= m.wdat[7:0];             // (the trap number came down the store-data path as the immediate)
        end else if (fpx_go) begin
          x_kind <= sr_bl ? 2'd2 : 2'd0;
          x_code <= EX_FPU; x_offv <= 32'h100; x_is_nmi <= 1'b0;
          x_spcv <= fpu_exc_pc;                    // (the FPU holds the branch's address when the instruction was in a delay slot)
        end else begin
          x_kind <= 2'd1; x_is_nmi <= nmi_in & (~sr_bl | nmi_bl_en_r | sleep_q);
          x_code <= (nmi_in & (~sr_bl | nmi_bl_en_r | sleep_q)) ? EX_NMI : irq_code_r;
          x_spcv <= spc_next; x_offv <= 32'h600;
        end
      end
      if (x_fire) begin
        case (x_kind)
          2'd0, 2'd1: begin
            spc <= x_spcv; ssr_r <= {sr_md, sr_rb, sr_bl, sr_fd, sr_m, sr_q, sr_imask, sr_s, sr_t}; sgr <= bvr;
            if (x_kind == 2'd0) reg_expevt <= x_code; else reg_intevt <= x_code;
            sr_md <= 1'b1; sr_rb <= 1'b1; sr_bl <= 1'b1;
          end
          default: begin
            reg_expevt <= 12'h20; sr_md <= 1'b1; sr_rb <= 1'b1; sr_bl <= 1'b1; sr_fd <= 1'b0; sr_imask <= 4'hF; vbr <= 32'd0;
          end
        endcase
      end

      // FP serialisation
      if (iss && u.fe && fpu_ser && !ib0_ex) fp_ser_act <= 1'b1;
      else if (!fpu_busy && !e_fplong && !m_fplong) fp_ser_act <= 1'b0;

      // ---------------------------------------------------------------- fetch unit
      f_infl <= f_infl_n;
      if (x_start || (fe_redir && !x_fire)) f_stale <= f_infl_n - {2'b00, (fe_fast & if_ready)};
      else if (if_rvalid && f_stale != 3'd0) f_stale <= f_stale - 3'd1;
      // DEC state
      if (x_start || (fe_redir && !dq_keep)) dec_ds <= 1'b0;
      else if (dec_take_nx && d_last) dec_ds <= dp.dly;
      // dqds = dq_v & dec_ds, formed from the same terms: cleared; a load (a new instruction in DQ) takes the delay-slot flag as the leaving one leaves it;
      // the last micro-op leaving empties DQ
      if (x_start || (fe_redir && !dq_keep)) dqds <= 1'b0;
      else if (dq_load_nx) dqds <= (dec_take_nx && d_last) ? dp.dly : dec_ds;
      else if (dec_take_nx && d_last) dqds <= 1'b0;
`ifdef VERILATOR
      if (!rst_any && dqds != (dq_v & dec_ds)) $error("dqds disagrees with dq_v & dec_ds");
`endif
      if (x_start || (fe_redir && !dq_keep)) dq_bf <= 1'b0;
      else if (dq_load_nx) begin dq_bf <= ld_bf; dq_bs <= ld_bs; end
      else if (dec_take_nx && d_last) dq_bf <= 1'b0;
`ifdef FPC_SEL
`ifdef DQ_PRE
`ifdef SH4_PIPE
      if (dq_load_nx) begin       // (both sources of ld_ir, selected by queue occupancy)
        {dq_sqa,dq_sqb,dq_lidx} <= pick_response ? (if_second ? pre1 : pre0) : predecode(q_h[qh]);
`else
      if (dq_load_nx) begin       // (each decoded on both sources of ld_ir, the late select (byp) last)
        dq_sqa  <= byp ? seq_of(hw[off_r[1:0]], 1'b0) : seq_of(q_h[qh], 1'b0);
        dq_sqb  <= byp ? ((hw[off_r[1:0]][15:12] == 4'hF) && (hw[off_r[1:0]][3:0] >= 4'h6) && (hw[off_r[1:0]][3:0] <= 4'hC)) : ((q_h[qh][15:12] == 4'hF) && (q_h[qh][3:0] >= 4'h6) && (q_h[qh][3:0] <= 4'hC));
        dq_lidx <= byp ? seq_lastidx(hw[off_r[1:0]]) : seq_lastidx(q_h[qh]);
`endif
      end
`endif
      if (dq_load_nx) begin dq_ir <= ld_ir; dq_pz <= ld_pz; dq_pc <= fpc; end     // (the data registers: the late select only; they mean nothing while dq_v is 0)
`endif
      if (x_start || (fe_redir && !dq_keep)) dq_v <= 1'b0;
      else if (dq_load_nx) begin
        dq_res <= rp_arm & (fpc == rp_ipc); dstep <= (rp_arm & (fpc == rp_ipc)) ? rp_step : 3'd0;
        dq_v <= 1'b1;
`ifndef FPC_SEL
        dq_ir <= ld_ir; dq_pz <= ld_pz; dq_pc <= fpc;
`endif
      end else if (dec_take_nx) begin
        if (d_last) dq_v <= 1'b0; else dstep <= dstep + 3'd1;
        dq_res <= 1'b0;
      end
`ifdef FPC_SEL
      // FPC_SEL (docs/fps15.md): the fetch pc as one last-level select: the late dq_load_nx (behind the FPU's hazard and the stall) picks between the next-line / BTB value and the held / redirect one (formed apart)
`ifdef SH4_PIPE
      fpc <= (dq_load_nx & ~x_start) ? ((BTBE & ld_jp) ? bt_head : fpc_step) : ((fe_redir & ~x_start) ? tgt_f : fpc);
`else
      fpc <= (dq_load_nx & ~x_start) ? ((BTBE & ld_jp) ? bt_head : fpc + 32'd2) : ((fe_redir & ~x_start) ? tgt_f : fpc);
`endif
`endif
      if (x_start) begin
        f_halt <= 1'b1; pz_pend <= 1'b0; qc <= '0; qt <= qh;
      end else begin
        if (fe_redir) begin
          f_halt <= tgt_fault; pz_pend <= tgt_fault;
`ifdef SH4_PIPE
          if (fe_fast & if_ready) begin fa <= fast_base + 29'd1; f_off <= 2'd0; end
`else
          if (fe_fast & if_ready) begin fa <= tgt_f[31:3] + 29'd1; f_off <= 2'd0; end
`endif
          else begin fa <= tgt_f[31:3]; f_off <= tgt_f[2:1]; end
`ifndef FPC_SEL
          fpc <= tgt_f;
`endif
          qh <= qh; qc <= '0; qt <= qh;
        end else begin
          if (if_req && if_ready) begin
            if (BTBE & bt_sp_v) begin fa <= bt_sp_t[31:3]; f_off <= bt_sp_t[2:1]; end      // (the slot window: next the target's)
            else if (BTBE & bt_use & ~bt_p3) begin fa <= bt_tgt[31:3]; f_off <= bt_tgt[2:1]; end        // (the BTB: the next request is the target's window)
            else begin fa <= fa + 29'd1; f_off <= 2'd0; end
          end
`ifdef SH4_PIPE
`ifdef SH4_PAIR
          if (dq_load_nx) qh <= qh_step;
`ifndef FPC_SEL
          if (dq_load_nx) fpc <= (BTBE & ld_jp) ? bt_head : fpc_step;
`endif
`else
`ifdef FPC_SEL
          qh <= qh + (dq_load_nx ? (wide_pop ? QB'(2) : QB'(1)) : QB'(0));
`else
          qh <= qh + (dq_load_nx ? (wide_pop ? QB'(2) : QB'(1)) : QB'(0)); if (dq_load_nx) fpc <= (BTBE & ld_jp) ? bt_head : fpc_step;
`endif
`endif
`else
`ifdef FPC_SEL
          qh <= qh + QB'(dq_load_nx);
`else
          qh <= qh + QB'(dq_load_nx); if (dq_load_nx) fpc <= (BTBE & ld_jp) ? bt_head : fpc + 32'd2;
`endif
`endif
          // (= qc - dq_load + enq_n + pzw; x_start and the redirects are handled above)
          qc <= qc_nx;

          qt <= (if_rvalid & (f_stale == 3'd0)) ? qt_enq : qt_pz;
          if (pz_pend) pz_pend <= 1'b0;
          if (pz_seq) f_halt <= 1'b1;
        end
        if (resp_ok) begin
          for (int j = 0; j < 4; j++)
            if (j >= off_r && j <= r_last) begin
              q_h[qt + QB'(j) - QB'(off_r)]  <= hw[j];
              q_pz[qt + QB'(j) - QB'(off_r)] <= 1'b0;
              q_bf[qt + QB'(j) - QB'(off_r)] <= r_bfl & (2'(j) == r_bpos);
              q_bs[qt + QB'(j) - QB'(off_r)] <= r_str;
              q_jp[qt + QB'(j) - QB'(off_r)] <= r_jp & (2'(j) == r_last);
            end
        end
        if (pzw) begin q_h[qt] <= 16'd0; q_pz[qt] <= 1'b1; q_bf[qt] <= 1'b0; q_jp[qt] <= 1'b0; end
      end
    end
  end
endmodule
