// Verilator testbench for sh4_top (core + caches) that replays a snapshot of a real program (a Flycast snapshot of Sonic Adventure,
// tools/replay.md) and accounts every clock to a cause: the RTL is the truth, the accounting reads the issue stage's own signals
// (the REPLAY_OBS block of sh4_core.sv).
//   tb_replay <w000.snap> <stub.bin> [options]
//   +trc=<file>     Flycast instruction trace of the same window (12-byte records): the retired PCs are compared with it
//   +bios=<file>    boot ROM image, loaded at physical 0 (the reset vector is patched to jump to the stub)
//   +maxcyc=<n>     clock limit             +maxret=<n>  stop after n retired instructions
//   +rlat=<n>       clocks from a bus read request to its first beat (default 20: SDRAM-like); beats follow one per clock
//   +skip=<n>       statistics start after n retired instructions (the caches are warm by then)
//   +pcs=<file>     write the per-PC table (retired count, cycles by cause) to the file
// Physical map: 0 - 1FFFFF boot ROM, 200000 stub, 0C000000 - 0FFFFFFF the 16 MB RAM (mirrored); everything else reads 0, writes are dropped.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <deque>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include <array>
#include "Vsh4_top.h"
#include "Vsh4_top___024root.h"
#include "verilated.h"

static std::vector<uint8_t> ram(16u << 20, 0), rom(2u << 20, 0), stubm(64u << 10, 0);
static uint8_t* ptr(uint32_t a, bool wr = false) {
  a &= 0x1FFFFFFF;
  if (a >= 0x0C000000 && a < 0x10000000) return &ram[a & 0xFFFFFF];
  if (a >= 0x200000 && a < 0x210000) return &stubm[a - 0x200000];
  if (a < 0x200000 && !wr) return &rom[a];
  return nullptr;
}
static uint64_t rd64(uint32_t a) { uint64_t v = 0; uint8_t* p = ptr(a & ~7u); if (p) memcpy(&v, p, 8); return v; }
static void wr_be(uint32_t a, uint64_t d, uint32_t be) {
  a &= ~7u;
  for (int i = 0; i < 8; i++) if (be & (1u << i)) { uint32_t q = (a + i) & 0x1FFFFFFF; if (q >= 0x0C000000 && q < 0x10000000) ram[q & 0xFFFFFF] = (d >> (8 * i)) & 0xff; }
}

// ---- instruction classes (from the opcode)
enum { K_LD, K_ST, K_MOV, K_ALU, K_CMP, K_SHIFT, K_BRA, K_BCOND, K_JMP, K_RET, K_MUL, K_MAC, K_SYS, K_FLD, K_FST, K_FMOV, K_FARITH, K_FMAC, K_FDOT, K_FDIV, K_FCONV, K_FCTL, K_OTHER, K_N };
static const char* KN[K_N] = { "load", "store", "mov-reg/imm", "alu", "cmp/test", "shift", "bra/bsr", "bt/bf", "jmp/jsr", "rts/rte", "mul/div", "mac", "ldc/stc/lds/sts",
  "fp-load", "fp-store", "fmov-reg", "fp add/sub/mul", "fmac", "fipr/ftrv", "fdiv/fsqrt", "float/ftrc/fcnv", "fp-ctl", "other" };
static int iclass(uint16_t x) {
  int n = x >> 12, lo = x & 15;
  switch (n) {
    case 0: if (lo == 0xC || lo == 0xD || lo == 0xE) return K_LD; if (lo == 4 || lo == 5 || lo == 6) return K_ST; if (lo == 7) return K_MUL; if (lo == 0xF) return K_MAC;
            if (x == 0x000B || x == 0x002B) return K_RET; if (lo == 3) return K_JMP; if (lo == 2 || lo == 0xA) return K_SYS; if (lo == 9 || lo == 8) return K_OTHER; if (lo == 0xB) return K_OTHER; return K_SYS;
    case 1: return K_ST;
    case 2: if (lo <= 2) return K_ST; if (lo == 7 || lo == 8 || lo == 9 || lo == 0xA || lo == 0xB || lo == 0xC || lo == 0xD || lo == 0xE || lo == 0xF) return K_ALU; if (lo == 3 || lo == 4 || lo == 5 || lo == 6) return K_ALU; return K_ALU;
    case 3: if (lo == 4 || lo == 5 || lo == 6 || lo == 7 || lo == 0xB || lo == 0xE || lo == 0xF) return K_MUL; if (lo == 0xC || lo == 0xD || lo == 0xA) return K_ALU; return K_CMP;
    case 4: if (lo == 0xB && (x & 0xFF) == 0x2B) return K_JMP; if (lo == 0xB && (x & 0xFF) == 0x0B) return K_JMP; if (lo == 0xB) return K_OTHER;
            if (lo == 0xC || lo == 0xD) return K_SHIFT; if (lo == 0 || lo == 1 || lo == 4 || lo == 5 || lo == 8 || lo == 9) return (lo == 1 || lo == 0) && (x & 0xF0) != 0x00 ? K_CMP : K_SHIFT;
            if (lo == 0xF) return K_MAC; if (lo == 2 || lo == 3 || lo == 6 || lo == 7 || lo == 0xA || lo == 0xE) return K_SYS; return K_ALU;
    case 5: return K_LD;
    case 6: if (lo <= 2 || lo == 4 || lo == 5 || lo == 6) return K_LD; if (lo == 3) return K_MOV; return K_ALU;
    case 7: return K_ALU;
    case 8: if ((x >> 8) == 0x84 || (x >> 8) == 0x85) return K_LD; if ((x >> 8) == 0x80 || (x >> 8) == 0x81) return K_ST; if ((x >> 8) == 0x88) return K_CMP;
            return (x >> 8) == 0x89 || (x >> 8) == 0x8B || (x >> 8) == 0x8D || (x >> 8) == 0x8F ? K_BCOND : K_OTHER;
    case 9: return K_LD;
    case 0xA: case 0xB: return K_BRA;
    case 0xC: { int s = (x >> 8) & 0xF; if (s <= 2) return K_ST; if (s >= 4 && s <= 6) return K_LD; if (s == 3) return K_SYS; if (s == 7) return K_LD; if (s == 8) return K_CMP; if (s >= 9 && s <= 0xB) return K_ALU; if (s >= 0xC) return K_ALU; return K_ALU; }
    case 0xD: return K_LD;
    case 0xE: return K_MOV;
    case 0xF:
      if (lo == 8 || lo == 6 || lo == 0xA - 0xA + 8) { if (lo == 8 || lo == 6) return K_FLD; }
      if (lo == 9) return K_FLD; if (lo == 0xA || lo == 7) return K_FST; if (lo == 0xB) return K_FST; if (lo == 0xC) return K_FMOV;
      if (lo <= 3 || lo == 4 || lo == 5) return K_FARITH; if (lo == 0xE) return K_FMAC; if (lo == 8) return K_FLD;
      if (lo == 0xD) { int m = (x >> 4) & 15; if (m == 0xE || m == 0xF) return K_OTHER; if (m == 2 || m == 6 || m == 0xA || m == 0xB) return K_FCONV; if (m == 3 && !(x & 0x100)) return K_FCTL; if ((x & 0xFF) == 0x1D) return K_FCTL; if (m == 4 || m == 5 || m == 7 || m == 8 || m == 9 || m == 0xC || m == 0xD) return K_FARITH; return K_FCTL; }
      return K_OTHER;
  }
  return K_OTHER;
}
static bool is_fip(uint16_t x) { return (x >> 12) == 0xF && (x & 15) == 0xE && (x & 0xF) == 0xE; }

enum { C_ISSUE, C_EXTRA, C_LDUSE, C_HZ_CR, C_HZ_MAC, C_HZ_FP, C_HZ_MF, C_HZ_STM, C_HZ_SRR, C_HZ_SHD, C_BLK, C_NEEDDS, C_FPSER, C_REDIR_E, C_REDIR_I, C_REDIR_D, C_REDIR_Q, C_DMISS, C_IMISS, C_DEC_SRW, C_FETCH, C_XCPT, C_OTHER, C_FP_X, C_FP_DRAIN, C_FP_RAW, C_FP_CAL, C_N };
static const char* CN[C_N] = { "issue (first uop)", "issue (extra uop of a sequence)", "stall: load-use", "stall: control-register hazard (STC/STS after writer)", "stall: MAC/multiplier busy",
  "stall: FPU busy / FP result wait", "stall: mul/FP start behind a load", "stall: store path full", "stall: STC SR after T/M/Q writer", "stall: SHAD/SHLD amount hazard",
  "stall: SR/FPSCR writer or RTE in flight", "stall: delayed branch waits for its slot", "stall: FP serialisation (FIPR/FTRV)",
  "bubble: redirect from EX (mispredict / BRAF / ...)", "bubble: redirect from ISS (RTS, JMP/JSR)", "bubble: DEC static prediction (BRA/BSR/BT/S..)", "bubble: DQ prediction (BT/BF backward)",
  "d-cache miss (replay, wait, refill)", "i-cache miss (fetch from bus)", "front end: decode held (SR writer pending / sequence)", "front end: fetch queue empty (no redirect, no miss)",
  "exception / interrupt / sleep", "other", "FP stall: an exclusive FP operation is in flight", "FP stall: exclusive / drain operation waits for older FP operations", "FP stall: register or FPUL still being written (RAW / WAW)", "FP stall: FPR write slot taken" };

struct Resp { uint64_t due; uint32_t addr; int beats, sent; bool isi; };

int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  std::string snap, stubf, trcf, biosf, pcsf; uint64_t maxcyc = 20000000, maxret = ~0ull, skip = 0; int rlat = 20; bool verbose = false, stopdiv = false; std::vector<std::pair<uint32_t, uint32_t>> idle;
  auto is_idle = [&](uint32_t pc) { for (auto& r : idle) if (pc >= r.first && pc <= r.second) return true; return false; }; uint64_t showret = 0;
  for (int i = 1; i < argc; i++) {
    std::string a = argv[i];
    if (a.rfind("+trc=", 0) == 0) trcf = a.substr(5);
    else if (a.rfind("+bios=", 0) == 0) biosf = a.substr(6);
    else if (a.rfind("+maxcyc=", 0) == 0) maxcyc = strtoull(a.c_str() + 8, 0, 10);
    else if (a.rfind("+maxret=", 0) == 0) maxret = strtoull(a.c_str() + 8, 0, 10);
    else if (a.rfind("+rlat=", 0) == 0) rlat = atoi(a.c_str() + 6);
    else if (a.rfind("+skip=", 0) == 0) skip = strtoull(a.c_str() + 6, 0, 10);
    else if (a.rfind("+pcs=", 0) == 0) pcsf = a.substr(5);
    else if (a == "+v") verbose = true;
    else if (a == "+stopdiv") stopdiv = true;
    else if (a.rfind("+idle=", 0) == 0) { unsigned lo, hi; if (sscanf(a.c_str() + 6, "%x:%x", &lo, &hi) == 2) idle.push_back({lo, hi}); }
    else if (a.rfind("+showret=", 0) == 0) showret = strtoull(a.c_str() + 9, 0, 10);
    else if (a[0] != '+') { if (snap.empty()) snap = a; else stubf = a; }
  }
  if (snap.empty() || stubf.empty()) { fprintf(stderr, "usage: tb_replay <snap> <stub.bin> [+trc= +bios= ...]\n"); return 2; }
  { FILE* f = fopen(snap.c_str(), "rb"); if (!f) { perror(snap.c_str()); return 2; } fseek(f, 1024, SEEK_SET); if (fread(ram.data(), 1, ram.size(), f) != ram.size()) { perror("ram"); return 2; } fclose(f); }
  { FILE* f = fopen(stubf.c_str(), "rb"); if (!f) { perror(stubf.c_str()); return 2; } size_t n = fread(stubm.data(), 1, stubm.size(), f); (void)n; fclose(f); }
  if (!biosf.empty()) { FILE* f = fopen(biosf.c_str(), "rb"); if (f) { size_t n = fread(rom.data(), 1, rom.size(), f); (void)n; fclose(f); } }
  { uint16_t st[4] = { 0xD001, 0x402B, 0x0009, 0x0009 }; memcpy(&rom[0], st, 8); uint32_t e = 0xA0200000; memcpy(&rom[8], &e, 4); }   // mov.l @(1,pc),r0; jmp @r0; nop; nop; .long stub
  struct Tr { uint32_t pc, ea; uint16_t op, nea; };
  std::vector<Tr> trc;
  if (!trcf.empty()) { FILE* f = fopen(trcf.c_str(), "rb"); if (f) { fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET); trc.resize(n / 12); if (fread(trc.data(), 12, trc.size(), f) != trc.size()) {} fclose(f); } }

  Vsh4_top* top = new Vsh4_top;
  auto& R = *top->rootp;
#define C(n) (R.sh4_top__DOT__core__DOT__##n)
  top->clk = 0; top->rst_n = 0; top->man_rst_n = 1; top->big_endian = 0; top->oc_inv = 0;
  top->rd_ready = 0; top->rd_valid = 0; top->rd_last = 0; top->rd_data = 0; top->wr_ready = 1;
  top->irq_req = 0; top->nmi_req = 0; top->irq_lvl = 0; top->irq_code = 0; top->nmi_bl_en = 0;
  for (int i = 0; i < 4; i++) { top->clk = 0; top->eval(); top->clk = 1; top->eval(); }
  top->rst_n = 1;

  std::deque<Resp> rq;
  uint64_t cyc = 0, retired = 0, nrd_d = 0, nrd_i = 0, nwr = 0, cstart = 0, rstart = 0; bool stats_on = false;
  uint64_t cause[C_N] = {0};
  uint64_t cls_ret[K_N] = {0}, cls_cyc[K_N][C_N]; memset(cls_cyc, 0, sizeof cls_cyc);
  struct PcS { uint64_t ret = 0, cy[C_N] = {0}; uint16_t ir = 0; };
  std::map<uint32_t, PcS> pcs;
  uint64_t xfop[32] = {0}, rawfop[32] = {0};
  std::map<uint32_t, std::array<uint64_t, 3>> brev;     // EX redirects by branch pc: events, taken, predicted taken
  uint64_t brkind[16][2] = {{0}};
  int redir = -1; /* the open redirect cause: C_REDIR_*, C_DMISS, or -1 */
  int div_at = -1; size_t ti = 0; bool matching = !trc.empty();
  uint64_t dup = 0;
  bool started = false; uint64_t gret = 0; uint32_t entry_pc = 0; { uint32_t h[3]; FILE* f = fopen(snap.c_str(), "rb"); if (fread(h, 4, 2, f) == 2) entry_pc = h[1]; fclose(f); }
  while (cyc < maxcyc && gret < maxret && !(stopdiv && div_at >= 0)) {
    // ---- inputs
    bool beat = false;
    top->rd_ready = rq.empty() ? 1 : 0;
    if (!rq.empty() && rq.front().due <= cyc) {
      Resp& r = rq.front();
      top->rd_valid = 1; top->rd_data = rd64(r.beats == 4 ? ((r.addr & ~31u) | (((r.addr >> 3) + r.sent) & 3) << 3) : (r.addr + 8 * r.sent)); top->rd_last = (r.sent == r.beats - 1); beat = true;
    }
    if (!beat) { top->rd_valid = 0; top->rd_last = 0; }
    top->clk = 0; top->eval();
    // ---- classification of this clock (state before the edge, after the combinational evaluation)
    bool iss = C(o_iss), ibv = C(o_ibv);
    uint16_t ir = C(o_ibir); uint32_t ipc = C(o_ibpc);
    if (stats_on && !is_idle(ipc)) {
      int c = C_OTHER;
      bool ic_out = !rq.empty() && rq.front().isi;
      if (C(o_rpv) || C(o_rpwait)) redir = C_DMISS;
      else if (C(o_rre)) redir = C_REDIR_E; else if (C(o_rri)) redir = C_REDIR_I; else if (C(o_rrd)) redir = C_REDIR_D; else if (C(o_rrq)) redir = C_REDIR_Q;
      if (iss) {
        c = (C(o_ibsq) && C(o_sqstep) != 0) ? C_EXTRA : C_ISSUE;
        if (!C(o_ibds)) redir = -1;
      } else if (C(o_xbusy) || C(o_slp) || C(o_irqh)) c = C_XCPT;
      else if (ibv) {
        if (C(o_rpwait) || C(o_rpv)) c = C_DMISS;
        else if (C(o_blk)) c = C_BLK;
        else if (C(o_hzld)) c = C_LDUSE;
        else if (C(o_hzcr)) c = C_HZ_CR;
        else if (C(o_hzmac)) c = C_HZ_MAC;
#ifndef OLDRTL
        else if (C(o_hzfp)) c = (C(o_fhz) & 1) ? C_FP_X : (C(o_fhz) & 2) ? C_FP_DRAIN : (C(o_fhz) & 4) ? C_FP_RAW : (C(o_fhz) & 8) ? C_FP_CAL : C_HZ_FP;
#else
        else if (C(o_hzfp)) c = C_HZ_FP;
#endif
        else if (C(o_hzmf)) c = C_HZ_MF;
        else if (C(o_hzstm)) c = C_HZ_STM;
        else if (C(o_hzsrr)) c = C_HZ_SRR;
        else if (C(o_hzshd)) c = C_HZ_SHD;
        else if (C(o_fpser)) c = C_FPSER;
        else if (C(o_needds)) c = (redir >= 0 ? redir : C_NEEDDS);
        else if (C(o_rrany)) c = (redir >= 0 ? redir : C_OTHER);
        else c = C_OTHER;
      } else {
        if (redir >= 0) c = redir;
        else if (ic_out) c = C_IMISS;
        else if (C(o_dqv)) c = C_DEC_SRW;
        else c = C_FETCH;
        if (redir >= 0 && ic_out && redir != C_DMISS) c = C_IMISS;      // a fetch miss behind a redirect is the i-cache's
      }
      cause[c]++;
#ifndef OLDRTL
      if (c == C_FP_X) xfop[R.sh4_top__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop & 31]++;
#endif
      if (c == C_FP_RAW || c == C_FP_DRAIN) rawfop[(ir & 0xF000) == 0xF000 ? ((ir & 15) == 0xD ? 16 + ((ir >> 4) & 15) : (ir & 15)) : 31]++;
      if (ibv || iss) { int k = iclass(ir); cls_cyc[k][c]++; auto& p = pcs[ipc]; p.cy[c]++; p.ir = ir; }
    }
#ifndef OLDRTL
    if (stats_on && !is_idle(ipc) && C(o_brr)) { auto& b = brev[C(o_brpc)]; b[0]++; b[1] += C(o_brtk); b[2] += C(o_brpred); brkind[C(o_brbk) & 15][C(o_brtk) ? 1 : 0]++; }
#endif
    // ---- sample outputs
    if (top->ret_n) {
      retired++;
      uint32_t pc = top->trc_pc;
      if (!started && pc == entry_pc) { started = true; gret = 0; }
      if (started) gret++;
      if (started && gret >= showret && gret < showret + 40 && showret) printf("ret %llu pc=%08x\n", (unsigned long long)gret, pc);
      if (matching && started) {
        if (ti < trc.size() && trc[ti].pc == pc) ti++;
        else if (ti > 0 && trc[ti - 1].pc == pc) dup++;       // a replayed delayed branch (its slot missed): retires twice
        else { matching = false; div_at = (int)ti; if (verbose) printf("DIVERGE at retired %llu: rtl pc=%08x trace pc=%08x\n", (unsigned long long)retired, pc, ti < trc.size() ? trc[ti].pc : 0); }
      }
      if (stats_on && started && !is_idle(pc)) { uint16_t o = 0; uint64_t w = rd64(pc & ~7u); o = (w >> (8 * (pc & 6))) & 0xFFFF; pcs[pc].ret++; cls_ret[iclass(o)]++; pcs[pc].ir = o; }
      if (!stats_on && started && gret >= skip) { stats_on = true; cstart = cyc; rstart = retired; }
    }
    if (beat) { Resp& r = rq.front(); r.sent++; if (r.sent == r.beats) rq.pop_front(); }
    if (top->rd_req && top->rd_ready) {
      uint32_t a = top->rd_addr; int beats = top->rd_burst ? 4 : 1; bool isi = !top->rd_pick_d;
      if (isi) nrd_i++; else nrd_d++;
      rq.push_back({cyc + (uint64_t)rlat, a & ~7u, beats, 0, isi});
    }
    if (top->wr_req && top->wr_ready) { nwr++; wr_be(top->wr_addr, top->wr_data, top->wr_be); }
    top->clk = 1; top->eval();
    cyc++;
  }
  uint64_t cs = 0; for (int c = 0; c < C_N; c++) cs += cause[c]; uint64_t rs = 0; for (int k = 0; k < K_N; k++) rs += cls_ret[k];
  printf("replay: cycles=%llu retired=%llu cpi=%.3f (statistics from retired %llu: cycles=%llu retired=%llu cpi=%.3f) trace-match=%zu/%zu dup=%llu%s bus reads d=%llu i=%llu writes=%llu\n",
         (unsigned long long)cyc, (unsigned long long)retired, retired ? (double)cyc / retired : 0.0, (unsigned long long)rstart, (unsigned long long)cs, (unsigned long long)rs, rs ? (double)cs / rs : 0.0,
         ti, trc.size(), (unsigned long long)dup, (div_at >= 0 ? " (diverged)" : ""), (unsigned long long)nrd_d, (unsigned long long)nrd_i, (unsigned long long)nwr);
  for (int c = 0; c < C_N; c++) printf("CAUSE %-3d %10llu %6.2f%%  %s\n", c, (unsigned long long)cause[c], cs ? 100.0 * cause[c] / cs : 0.0, CN[c]);
  for (int k = 0; k < K_N; k++) {
    uint64_t t = 0; for (int c = 0; c < C_N; c++) t += cls_cyc[k][c];
    printf("CLASS %-18s ret=%9llu cyc=%10llu cyc/ret=%5.2f  |", KN[k], (unsigned long long)cls_ret[k], (unsigned long long)t, cls_ret[k] ? (double)t / cls_ret[k] : 0.0);
    for (int c = 0; c < C_N; c++) if (cls_cyc[k][c] && c != C_ISSUE) printf(" %d:%llu", c, (unsigned long long)cls_cyc[k][c]);
    printf("\n");
  }
  printf("BRKIND"); for (int k = 0; k < 16; k++) if (brkind[k][0] + brkind[k][1]) printf(" bk%d:nt%llu/t%llu", k, (unsigned long long)brkind[k][0], (unsigned long long)brkind[k][1]); printf("\n");
  if (!pcsf.empty()) { std::string bf = pcsf + ".br"; FILE* o = fopen(bf.c_str(), "w"); for (auto& kv : brev) fprintf(o, "%08x %llu %llu %llu\n", kv.first, (unsigned long long)kv.second[0], (unsigned long long)kv.second[1], (unsigned long long)kv.second[2]); fclose(o); }
  printf("XFOP"); for (int k = 0; k < 32; k++) if (xfop[k]) printf(" %d:%llu", k, (unsigned long long)xfop[k]); printf("\n");
  printf("RAWOP"); for (int k = 0; k < 32; k++) if (rawfop[k]) printf(" %d:%llu", k, (unsigned long long)rawfop[k]); printf("\n");
  if (!pcsf.empty()) {
    FILE* o = fopen(pcsf.c_str(), "w");
    for (auto& kv : pcs) { fprintf(o, "%08x %04x %llu", kv.first, kv.second.ir, (unsigned long long)kv.second.ret); for (int c = 0; c < C_N; c++) fprintf(o, " %llu", (unsigned long long)kv.second.cy[c]); fprintf(o, "\n"); }
    fclose(o);
  }
  delete top;
  return 0;
}
