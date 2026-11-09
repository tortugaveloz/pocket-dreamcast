// Verilator testbench for sh4_core: flat memory model with configurable wait states.
//   tb_core <image.bin> [options]
//   +base=<hex>      load address of the image (physical), default 0x00400000
//   +entry=<hex>     address the boot stub jumps to (default base)
//   +dump=<file> +dumpbase=<hex> +dumplen=<hex>   write a memory range at exit
//   +maxcyc=<n>      cycle limit
//   +ilat=<n>        random extra instruction latency 0..n
//   +dwait=<pct>     percent of cycles with d_wait asserted
//   +be              big-endian
//   +trace           print retired-instruction trace summary every 1000 cycles
// The program ends with a store to physical 0x1FFF0000 (data = exit code).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <deque>
#include <string>
#include <vector>
#include "Vsh4_core.h"
#include "verilated.h"

static const uint32_t MEMSZ = 64u << 20;
static std::vector<uint8_t> mem(MEMSZ, 0);

static uint32_t rd32(uint32_t a) { a &= (MEMSZ - 1); uint32_t v; memcpy(&v, &mem[a & ~3u], 4); return v; }
static void wr_be(uint32_t a, uint32_t d, uint32_t be) {
  a &= (MEMSZ - 1) & ~3u;
  for (int i = 0; i < 4; i++) if (be & (1u << i)) mem[a + i] = (d >> (8 * i)) & 0xff;
}

struct Resp { uint64_t due; uint64_t data; uint8_t tag; };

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
  uint64_t ipairs = 0;

  top->clk = 0; top->rst_n = 0; top->man_rst_n = 1; top->big_endian = be;
  top->if_ready = 1; top->if_rvalid = 0; top->d_wait = 0; top->irq_req = 0; top->nmi_req = 0; top->irq_lvl = 0; top->irq_code = 0;
  top->nmi_bl_en = 0;
  for (int i = 0; i < 4; i++) { top->clk = 0; top->eval(); top->clk = 1; top->eval(); }
  top->rst_n = 1;

  while (!done && cyc < maxcyc) {
    // ---- inputs for this cycle
    top->d_wait = (dwait && (int)(rnd() % 100) < dwait) ? 1 : 0;
    bool resp = !iq.empty() && iq.front().due <= cyc;
    top->if_rvalid = resp;
    if (resp) { top->if_rdata = iq.front().data; top->if_rtag = iq.front().tag; }
    top->if_ready = 1;
    top->dr_data = rd_reg;
    if (irq_cycle && cyc >= irq_cycle) {
      if (nmi) top->nmi_req = 1; else { top->irq_req = 1; top->irq_lvl = irq_lvl; top->irq_code = irq_code; }
    }
    top->clk = 0; top->eval();
    // ---- sample outputs (combinational from state + inputs)
    bool if_req = top->if_req, dr_req = top->dr_req, dw_req = top->dw_req;
    uint32_t if_addr = top->if_addr, dr_addr = top->dr_addr, dw_addr = top->dw_addr, dw_data = top->dw_data;
    uint32_t dw_be = top->dw_be, dw_op = top->dw_op; uint8_t if_tag = top->if_tag;
    bool dwait_now = top->d_wait;
    if (top->irq_ack || top->irq_ack_nmi) { top->irq_req = 0; top->nmi_req = 0; irq_cycle = 0; }
    if (verbose) { for (int k = 0; k < 2; k++) if ((top->trc_v >> k) & 1) printf("%8llu  %08x\n", (unsigned long long)cyc, k ? top->trc_pc1 : top->trc_pc0); }
    retired += top->ret_n;
    if (top->ret_n == 2) ipairs++;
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
    if (dr_req && !dwait_now) rd_reg = rd32(dr_addr);
    top->clk = 1; top->eval();
    cyc++;
  }
  printf("cycles=%llu retired=%llu cpi=%.3f pairs=%llu done=%d exit=%u\n", (unsigned long long)cyc, (unsigned long long)retired,
         retired ? (double)cyc / retired : 0.0, (unsigned long long)ipairs, (int)done, exit_code);
  if (!dumpf.empty()) {
    FILE* o = fopen(dumpf.c_str(), "wb");
    fwrite(&mem[dumpbase & (MEMSZ - 1)], 1, dumplen, o);
    fclose(o);
  }
  delete top;
  return done ? 0 : 3;
}
