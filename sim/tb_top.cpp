// Verilator testbench for sh4_top (core + caches): a flat memory behind the read / write bus, with configurable latency.
//   tb_core <image.bin> [options]
//   +base=<hex>      load address of the image (physical), default 0x00400000
//   +entry=<hex>     address the boot stub jumps to (default base)
//   +dump=<file> +dumpbase=<hex> +dumplen=<hex>   write a memory range at exit
//   +maxcyc=<n>      cycle limit
//   +ilat=<n>        random extra bus read latency 0..n cycles (and gaps between beats)
//   +bgap=<n>        a read beat at most every n clocks (the SDRAM controller: 4)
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
#include "Vsh4_top.h"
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
  uint64_t maxcyc = 2000000; int ilat = 0, dwait = 0, bgap = 1; uint64_t last_beat = 0; bool be = false, verbose = false, cache = false;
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
    else if (a.rfind("+bgap=", 0) == 0) bgap = atoi(a.c_str() + 6);
    else if (a.rfind("+seed=", 0) == 0) lcg_s ^= strtoull(a.c_str() + 6, 0, 10) * 0x9E3779B97F4A7C15ull;
    else if (a.rfind("+irq=", 0) == 0) sscanf(a.c_str() + 5, "%u,%x,%x", &irq_cycle, &irq_lvl, &irq_code);
    else if (a == "+nmi") nmi = true;
    else if (a == "+be") be = true;
    else if (a == "+cache") cache = true;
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
  // boot stub at physical 0 (reset vector A0000000, uncached): optionally enable the caches, then jump to the program
  {
    if (!cache) {
      uint16_t stub[4] = { 0xD001, 0x402B, 0x0009, 0x0009 };   // mov.l @(1,pc),r0 ; jmp @r0 ; nop ; nop ; .long entry
      if (be) for (auto& w : stub) w = (w >> 8) | (w << 8);
      memcpy(&mem[0], stub, 8);
      uint32_t e = entry; memcpy(&mem[8], &e, 4);
      if (be) { uint32_t t = ((e & 0xff) << 24) | ((e & 0xff00) << 8) | ((e >> 8) & 0xff00) | (e >> 24); memcpy(&mem[8], &t, 4); }
    } else {
      uint16_t stub[0x18] = {0};
      stub[0x00] = 0xD107;   // mov.l @(0x20),r1   CCR address
      stub[0x01] = 0xD008;   // mov.l @(0x24),r0   CCR value
      stub[0x02] = 0x2102;   // mov.l r0,@r1
      for (int i = 3; i < 8; i++) stub[i] = 0x0009;
      stub[0x08] = 0xD005;   // mov.l @(0x28),r0   entry
      stub[0x09] = 0x402B;   // jmp @r0
      stub[0x0A] = 0x0009;
      memcpy(&mem[0], stub, sizeof stub);
      uint32_t lit[3] = { 0xFF00001C, 0x00000909, entry };
      memcpy(&mem[0x20], lit, 12);
    }
  }

  Vsh4_top* top = new Vsh4_top;
  uint64_t cyc = 0, retired = 0;
  bool done = false; uint32_t exit_code = 0;
  // read channel model
  struct RdOp { uint64_t due; uint32_t addr; int beats; int sent; };
  std::deque<RdOp> rq;                  // at most one outstanding (the top-level arbiter guarantees it)
  uint64_t nwr = 0, nrd = 0, nburst = 0;

  top->clk = 0; top->rst_n = 0; top->man_rst_n = 1; top->big_endian = be;
  top->rd_ready = 0; top->rd_valid = 0; top->rd_last = 0; top->rd_data = 0; top->wr_ready = 0;
  top->irq_req = 0; top->nmi_req = 0; top->irq_lvl = 0; top->irq_code = 0; top->nmi_bl_en = 0;
  for (int i = 0; i < 4; i++) { top->clk = 0; top->eval(); top->clk = 1; top->eval(); }
  top->rst_n = 1;

  while (!done && cyc < maxcyc) {
    // ---- inputs for this cycle
    top->wr_ready = (dwait && (int)(rnd() % 100) < dwait) ? 0 : 1;
    top->rd_ready = rq.empty() ? 1 : 0;
    bool beat = false;
    if (!rq.empty() && rq.front().due <= cyc) {
      RdOp& r = rq.front();
      if (!(ilat && (rnd() % 4) == 0) && cyc - last_beat >= (uint64_t)bgap) {            // occasional gaps between beats; +bgap=N: a beat at most every N clocks (the SDRAM: 4)
        uint64_t d; memcpy(&d, &mem[r.beats == 4 ? ((r.addr & (MEMSZ - 1) & ~31u) | (((r.addr >> 3) + r.sent) & 3) << 3) : ((r.addr & (MEMSZ - 1)) + 8 * r.sent)], 8);   // (a burst wraps in its line)
        top->rd_valid = 1; top->rd_data = d; top->rd_last = (r.sent == r.beats - 1);
        beat = true; last_beat = cyc;
      }
    }
    if (!beat) { top->rd_valid = 0; top->rd_last = 0; }
    if (irq_cycle && cyc >= irq_cycle) {
      if (nmi) top->nmi_req = 1; else { top->irq_req = 1; top->irq_lvl = irq_lvl; top->irq_code = irq_code; }
    }
    top->clk = 0; top->eval();
    // ---- sample outputs
    if (top->irq_ack || top->irq_ack_nmi) { top->irq_req = 0; top->nmi_req = 0; irq_cycle = 0; }
    if (verbose && top->trc_v) printf("%8llu  %08x\n", (unsigned long long)cyc, top->trc_pc);
    if (verbose && top->trc_v && top->ret_n == 2) printf("%8llu  %08x\n", (unsigned long long)cyc, top->trc_pc + 2u);
    retired += top->ret_n;
    if (beat) { RdOp& r = rq.front(); r.sent++; if (r.sent == r.beats) rq.pop_front(); }
    if (top->rd_req && top->rd_ready) {
      uint32_t a = top->rd_addr;
      int beats = top->rd_burst ? 4 : 1;
      if (verbose) printf("%8llu  RD addr=%08x beats=%d\n", (unsigned long long)cyc, a, beats);
      nrd++; if (beats == 4) nburst++;
      rq.push_back({cyc + 2 + (ilat ? rnd() % (ilat + 1) : 0), a & ~7u, beats, 0});
    }
    if (top->wr_req && top->wr_ready) {
      uint32_t a = top->wr_addr; uint64_t d = top->wr_data; uint32_t bem = top->wr_be;
      if (verbose) printf("%8llu  WR addr=%08x data=%016llx be=%02x%s\n", (unsigned long long)cyc, a, (unsigned long long)d, bem, top->wr_burst ? " burst" : "");
      nwr++;
      if ((a & 0x1FFFFFF8) == 0x1FFF0000 && (bem & 0x0F)) { done = true; exit_code = (uint32_t)d; }
      else for (int i = 0; i < 8; i++) if (bem & (1u << i)) mem[(a & (MEMSZ - 1) & ~7u) + i] = (d >> (8 * i)) & 0xff;
    }
    top->clk = 1; top->eval();
    cyc++;
  }
  printf("cycles=%llu retired=%llu cpi=%.3f misses=%llu done=%d exit=%u\n", (unsigned long long)cyc, (unsigned long long)retired,
         retired ? (double)cyc / retired : 0.0, (unsigned long long)nrd, (int)done, exit_code);
  if (!dumpf.empty()) {
    FILE* o = fopen(dumpf.c_str(), "wb");
    fwrite(&mem[dumpbase & (MEMSZ - 1)], 1, dumplen, o);
    fclose(o);
  }
  top->final(); delete top;
  return done ? 0 : 3;
}
