// Verilator testbench for sh4_core: flat memory model with configurable wait states.
//   tb_core <image.bin> [options]
//   +base=<hex>      load address of the image (physical), default 0x00400000
//   +entry=<hex>     address the boot stub jumps to (default base)
//   +dump=<file> +dumpbase=<hex> +dumplen=<hex>   write a memory range at exit
//   +maxcyc=<n>      cycle limit
//   +ilat=<n>        random extra instruction latency 0..n
//   +dwait=<pct>     loads miss in a toy 8-line cache (replayed after a few cycles of fill), lines are invalidated at dwait/4 percent per cycle, and (half of dwait) of cycles with the store path full
//   +be              big-endian
//   +trace           print retired-instruction trace summary every 1000 cycles
// The program ends with a store to physical 0x1FFF0000 (data = exit code).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <deque>
#include <map>
#include <string>
#include <vector>
#include "Vsh4_core.h"
#ifdef WI_FPUFAST
#include "Vsh4_core___024root.h"
#endif
#include "verilated.h"

static const uint32_t MEMSZ = 64u << 20;
static std::vector<uint8_t> mem(MEMSZ, 0);

static uint32_t rd32(uint32_t a) { a &= (MEMSZ - 1); uint32_t v; memcpy(&v, &mem[a & ~3u], 4); return v; }
static void wr_be(uint32_t a, uint32_t d, uint32_t be) {
  a &= (MEMSZ - 1) & ~3u;
  for (int i = 0; i < 4; i++) if (be & (1u << i)) mem[a + i] = (d >> (8 * i)) & 0xff;
}

struct Resp { uint64_t due; uint64_t data; uint8_t tag; };

// The mock has a single instruction way. Use the returning tag even if
// a redirect has issued a new request. The core handles byte order.
template <typename DUT>
static auto fetch_half(DUT *m, uint64_t data, unsigned tag, int)
    -> decltype(m->if_second, void()) {
  uint16_t half = uint16_t(data >> (16 * (tag & 3)));
  m->if_half0 = m->if_half1 = half;
  m->if_second = 0;
}
template <typename DUT>
static void fetch_half(DUT *, uint64_t, unsigned, long) {}

// The pipeline's I-cache accepts at most one unresolved lookup. This
// memory model supplies no redirect cancellation, so let a stale lookup
// return before accepting its replacement. Back-to-back responses are OK.
template <typename DUT>
static auto fetch_ready(DUT *m, bool free, int) -> decltype(m->if_second, bool()) {
  return free;
}
template <typename DUT>
static bool fetch_ready(DUT *, bool, long) { return true; }

static uint64_t lcg_s = 0x12345678ABCDEFull;
static uint32_t rnd() { lcg_s = lcg_s * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(lcg_s >> 33); }

int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  std::string img; uint32_t base = 0x00400000, entry = 0; bool have_entry = false;
  std::string dumpf; uint32_t dumpbase = 0, dumplen = 0;
  uint64_t maxcyc = 2000000; int ilat = 0, dwait = 0; bool be = false, verbose = false;
  uint32_t irq_cycle = 0, irq_lvl = 0, irq_code = 0; bool nmi = false;
  for (int i = 1; i < argc; i++) {
    std::string a = argv[i];
    if (a.rfind("+base=", 0) == 0) base = strtoul(a.c_str() + 6, 0, 16);
    else if (a.rfind("+entry=", 0) == 0) { entry = strtoul(a.c_str() + 7, 0, 16); have_entry = true; }
    else if (a.rfind("+dump=", 0) == 0) dumpf = a.substr(6);
    else if (a.rfind("+dumpbase=", 0) == 0) dumpbase = strtoul(a.c_str() + 10, 0, 16);
    else if (a.rfind("+dumplen=", 0) == 0) dumplen = strtoul(a.c_str() + 9, 0, 16);
    else if (a.rfind("+maxcyc=", 0) == 0) maxcyc = strtoull(a.c_str() + 8, 0, 10);
    else if (a.rfind("+ilat=", 0) == 0) ilat = atoi(a.c_str() + 6);
    else if (a.rfind("+dwait=", 0) == 0) dwait = atoi(a.c_str() + 7);
    else if (a.rfind("+seed=", 0) == 0) lcg_s ^= strtoull(a.c_str() + 6, 0, 10) * 0x9E3779B97F4A7C15ull;
    else if (a.rfind("+irq=", 0) == 0) sscanf(a.c_str() + 5, "%u,%x,%x", &irq_cycle, &irq_lvl, &irq_code);
    else if (a == "+nmi") nmi = true;
    else if (a == "+be") be = true;
    else if (a == "+v") verbose = true;
    else if (a[0] != '+') img = a;
  }
  if (!have_entry) entry = base;
  if (img.empty()) { fprintf(stderr, "no image\n"); return 2; }
  FILE* f = fopen(img.c_str(), "rb");
  if (!f) { perror(img.c_str()); return 2; }
  fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
  if ((uint64_t)base + n > MEMSZ) { fprintf(stderr, "image too large\n"); return 2; }
  if (fread(&mem[base], 1, n, f) != (size_t)n) { perror("read"); return 2; }
  fclose(f);
  // boot stub at physical 0: mov.l @(1,pc),r0 ; jmp @r0 ; nop ; nop ; .long entry
  {
    uint16_t stub[4] = { 0xD001, 0x402B, 0x0009, 0x0009 };
    if (be) for (auto& w : stub) w = (w >> 8) | (w << 8);
    memcpy(&mem[0], stub, 8);
    uint32_t e = entry; memcpy(&mem[8], &e, 4);
    if (be) { uint32_t t = ((e & 0xff) << 24) | ((e & 0xff00) << 8) | ((e >> 8) & 0xff00) | (e >> 24); memcpy(&mem[8], &t, 4); }
  }

  Vsh4_core* top = new Vsh4_core;
  std::deque<Resp> iq;
  uint64_t cyc = 0, retired = 0;
  uint32_t rd_reg = 0;
  bool done = false; uint32_t exit_code = 0;
  uint64_t ipairs = 0, nmiss = 0;
  bool pend_miss = false; int hold = 0; uint32_t cline[8]; for (auto& c : cline) c = 0xFFFFFFFF;
  std::map<uint32_t,uint32_t> creg;

  top->clk = 0; top->rst_n = 0; top->man_rst_n = 1; top->big_endian = be;
  top->if_ready = 1; top->if_rvalid = 0; top->dr_miss = 0; top->replay_hold = 0; top->dw_full = 0; top->dw_sqbusy = 0; top->dw_sqsel = 0; top->creg_rdata = 0; top->irq_req = 0; top->nmi_req = 0; top->irq_lvl = 0; top->irq_code = 0;
  top->nmi_bl_en = 0;
#ifdef WI_FPUFAST
  // what-if WI_FPUFAST: the FPU's clock fclk ticks fticks times per core clock: fticks - 1 ticks in the low phase (the inputs of the cycle applied) and the last
  // together with the core's rising edge (sh4_core fclk / ft0 / ftl)
  uint64_t dbgc = 0; for (int i = 1; i < argc; i++) if (!strncmp(argv[i], "+dbgc=", 6)) dbgc = strtoull(argv[i] + 6, 0, 10);
  int fticks = 48; for (int i = 1; i < argc; i++) if (!strncmp(argv[i], "+fticks=", 8)) fticks = atoi(argv[i] + 8);
  int gotick = 0; for (int i = 1; i < argc; i++) if (!strncmp(argv[i], "+gotick=", 8)) gotick = atoi(argv[i] + 8);   // 0: the one-shot go at the core's edge (an FP op's results land in the clock after E), 1: in the first fast tick of E's own clock (results land before the end of E)
  auto *RT = top->rootp;
  auto ticks = [&]() {
    auto tick = [&](bool g, bool l) { RT->sh4_core__DOT__fclk = 0; top->eval(); RT->sh4_core__DOT__ftg = g; RT->sh4_core__DOT__ftl = l; RT->sh4_core__DOT__fclk = 1; top->eval(); RT->sh4_core__DOT__ftg = 0; RT->sh4_core__DOT__ftl = 0; };
    auto settle = [&](int mx) { for (int k = 0; k < mx && !RT->sh4_core__DOT__fpu_qsc; k++) tick(false, false); };
    RT->sh4_core__DOT__ft0 = 0;
    bool lpend = RT->sh4_core__DOT__fpu_ld_v || RT->sh4_core__DOT__fpul_wr || RT->sh4_core__DOT__fpscr_wr;
    if (RT->sh4_core__DOT__fpu_busy || lpend) { if (gotick == 1) tick(true, false); settle(fticks); if (lpend) { tick(false, true); settle(fticks); } }
    RT->sh4_core__DOT__fclk = 0; top->eval(); };
  auto rise = [&]() { RT->sh4_core__DOT__ft0 = 1; RT->sh4_core__DOT__ftg = (gotick == 0); RT->sh4_core__DOT__fclk = 1; top->clk = 1; top->eval(); RT->sh4_core__DOT__fclk = 0; RT->sh4_core__DOT__ft0 = 0; RT->sh4_core__DOT__ftg = 0; };
#else
  auto rise = [&]() { top->clk = 1; top->eval(); };
  auto ticks = [&]() {};
#endif
  for (int i = 0; i < 4; i++) { top->clk = 0; top->eval(); ticks(); rise(); }
  fetch_half(top, 0, 0, 0);
  top->rst_n = 1;

  while (!done && cyc < maxcyc) {
    // ---- inputs for this cycle
    top->dw_full = (dwait && (int)(rnd() % 100) < dwait / 2) ? 1 : 0;
    top->dr_miss = pend_miss; pend_miss = false;
    top->replay_hold = hold > 0; if (hold > 0) hold--;
    bool resp = !iq.empty() && iq.front().due <= cyc;
    top->if_rvalid = resp;
    if (resp) {
      top->if_rdata = iq.front().data;
      top->if_rtag = iq.front().tag;
      fetch_half(top, iq.front().data, iq.front().tag, 0);
    }
    top->if_ready = fetch_ready(top, iq.empty() || resp, 0);
    top->dr_data = rd_reg;
    if (irq_cycle && cyc >= irq_cycle) {
      if (nmi) top->nmi_req = 1; else { top->irq_req = 1; top->irq_lvl = irq_lvl; top->irq_code = irq_code; }
    }
    top->clk = 0; top->eval(); ticks();
    // ---- sample outputs (combinational from state + inputs)
    bool if_req = top->if_req, dr_req = top->dr_req, dw_req = top->dw_req;
    uint32_t if_addr = top->if_addr, dr_addr = top->dr_addr, dw_addr = top->dw_addr, dw_data = top->dw_data;
    uint32_t dw_be = top->dw_be, dw_op = top->dw_op; uint8_t if_tag = top->if_tag;
    bool dwait_now = false;
    bool creg_we = top->creg_we, creg_re = top->creg_re; uint32_t creg_a = top->creg_addr, creg_wd = top->creg_wdata;
    top->creg_rdata = creg.count(creg_a) ? creg[creg_a] : 0; top->eval();
    if (top->dr_miss) nmiss++;
    if (top->irq_ack || top->irq_ack_nmi) { top->irq_req = 0; top->nmi_req = 0; irq_cycle = 0; }
#ifdef WI_FPUFAST
    if (dbgc && cyc >= dbgc && cyc < dbgc + 40) { auto *Rr = top->rootp; printf("c%llu iss %d ib0v %d pc %08x dq_v %d qc %d fe_redir %d rr_d_v %d rr_q_v %d d_go %d rr_e_v %d rr_i_v %d if_req %d rvalid %d\n", (unsigned long long)cyc, (int)Rr->sh4_core__DOT__iss, (int)Rr->sh4_core__DOT__dbg_ib0_v, (unsigned)Rr->sh4_core__DOT__dbg_pc, (int)Rr->sh4_core__DOT__dq_v, (int)Rr->sh4_core__DOT__qc, (int)Rr->sh4_core__DOT__fe_redir, (int)Rr->sh4_core__DOT__rr_d_v, (int)Rr->sh4_core__DOT__rr_q_v, (int)Rr->sh4_core__DOT__d_go, (int)Rr->sh4_core__DOT__rr_e_v, (int)Rr->sh4_core__DOT__rr_i_v, (int)top->if_req, (int)top->if_rvalid); }
#endif
    if (verbose && top->trc_v) printf("%8llu  %08x\n", (unsigned long long)cyc, top->trc_pc);
    if (verbose && top->trc_v && top->ret_n == 2) printf("%8llu  %08x\n", (unsigned long long)cyc, top->trc_pc + 2u);
    if (creg_we) creg[creg_a] = creg_wd;
    (void)creg_re;
    retired += top->ret_n;
    // ---- memory effects
    if (resp) iq.pop_front();
    if (if_req && top->if_ready) {
      uint32_t a = if_addr & (MEMSZ - 1) & ~7u;
      uint64_t d; memcpy(&d, &mem[a], 8);
      Resp r{cyc + 1 + (ilat ? rnd() % (ilat + 1) : 0), d, if_tag};
      if (!iq.empty() && r.due < iq.back().due) r.due = iq.back().due;   // keep order
      iq.push_back(r);
    }
    if (verbose && dw_req) printf("%8llu  ST addr=%08x data=%08x be=%x op=%u wait=%d\n", (unsigned long long)cyc, dw_addr, dw_data, dw_be, dw_op, (int)dwait_now);
    if (verbose && dr_req) printf("%8llu  LD addr=%08x\n", (unsigned long long)cyc, dr_addr);
    if (dw_req && !dwait_now) {
      if (dw_op == 0) {
        if ((dw_addr & 0x1FFFFFFF) == 0x1FFF0000) { done = true; exit_code = dw_data; }
        else wr_be(dw_addr, dw_data, dw_be);
      }
    }
    if (dr_req) {
      rd_reg = rd32(dr_addr);
      // P4: the cache block's registers come with the data (as sh4_dcache does), anything else of P4 reads 0
      if ((dr_addr >> 29) == 7) rd_reg = creg.count(dr_addr) ? creg[dr_addr] : 0;
      // a small direct-mapped cache of 8 lines of 32 bytes: a miss fills the line; random invalidations (dwait%) keep it busy
      uint32_t ln = dr_addr >> 5, ix = ln & 7;
      // one fill at a time: a request that misses while a fill is running is rejected without evicting anything
      // (never for the on-chip register space)
      if (dwait && (dr_addr >> 29) != 7 && cline[ix] != ln) { pend_miss = true; if (hold == 0) { cline[ix] = ln; hold = 1 + rnd() % 4; } }
    }
    if (dwait && (int)(rnd() % 100) < dwait / 4) cline[rnd() & 7] = 0xFFFFFFFF;
    rise();
    cyc++;
  }
  printf("cycles=%llu retired=%llu cpi=%.3f misses=%llu done=%d exit=%u\n", (unsigned long long)cyc, (unsigned long long)retired,
         retired ? (double)cyc / retired : 0.0, (unsigned long long)nmiss, (int)done, exit_code);
  if (!dumpf.empty()) {
    FILE* o = fopen(dumpf.c_str(), "wb");
    fwrite(&mem[dumpbase & (MEMSZ - 1)], 1, dumplen, o);
    fclose(o);
  }
  top->final(); delete top;
  return done ? 0 : 3;
}
