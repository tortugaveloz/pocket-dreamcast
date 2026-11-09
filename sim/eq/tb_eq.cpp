// Random lockstep stimulus for eq_top (working-tree caches / multiplier against reference copies).
//   Veq_top <cycles> <seed>      exit 0 when no qualified output differed
#include "Veq_top.h"
#include "verilated.h"
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <random>

static std::mt19937_64 rng;
static uint64_t r64() { return rng(); }
static uint32_t r32() { return (uint32_t)rng(); }
static bool p(double x) { return std::uniform_real_distribution<double>(0, 1)(rng) < x; }
static int ri(int n) { return (int)(rng() % (uint64_t)n); }

// operand-cache address: a few lines and tags per region so that hits, misses, evictions and conflicts happen
static uint32_t daddr() {
  uint32_t off = (uint32_t)ri(3) * 0x4000 + (uint32_t)(p(0.8) ? ri(6) : ri(512)) * 0x20 + (uint32_t)ri(8) * 4 + (uint32_t)ri(4);
  switch (ri(20)) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: return 0x8C000000u + off;
    case 8: case 9: case 10: return 0x0C000000u + off;
    case 11: case 12: case 13: return 0xAC000000u + off;
    case 14: case 15: case 16: return 0xE0000000u + (uint32_t)(p(0.8) ? ri(4) : ri(1 << 21)) * 0x20 + (uint32_t)ri(8) * 4;
    case 17: { static const uint32_t r[] = {0xFF00001C, 0xFF000038, 0xFF00003C, 0xFF000020, 0xF4000000}; return r[ri(5)]; }
    default: return r32();
  }
}
static uint32_t iaddr() {
  uint32_t off = (uint32_t)ri(3) * 0x2000 + (uint32_t)(p(0.8) ? ri(6) : ri(256)) * 0x20 + (uint32_t)ri(4) * 8;
  switch (ri(10)) {
    case 0: case 1: case 2: case 3: case 4: case 5: return 0x8C000000u + off;
    case 6: case 7: return 0xAC000000u + off;
    case 8: return 0x0C000000u + off;
    default: return r32() & ~7u;
  }
}
static uint32_t mval() {
  static const uint32_t c[] = {0, 1, 0xFFFFFFFF, 0x80000000, 0x7FFFFFFF, 0x8000, 0x7FFF, 0xFFFF8000, 0x00007FFF, 0xFFFF};
  return p(0.3) ? c[ri(10)] : r32();
}

int main(int argc, char **argv) {
  long n = argc > 1 ? atol(argv[1]) : 1000000;
  rng.seed(argc > 2 ? atol(argv[2]) : 1);
  Verilated::commandArgs(argc, argv);
  Veq_top *t = new Veq_top;
  long cnt[16] = {0}; long first[16]; for (int i = 0; i < 16; i++) first[i] = -1;
  int oce_bias = 0;
  for (long c = 0; c < n; c++) {
    t->clk = 0;
    t->rst = c < 4 || p(0.0002);
    if (c % 20000 == 0) oce_bias = ri(4);               // phases: caches mostly on / mostly off
    // operand cache
    t->e_req = p(0.5); t->e_st = p(0.3); t->e_addr = daddr();
    t->m_mv = p(0.4); t->m_done = p(0.5); t->m_last = p(0.3); t->x_flush = p(0.01);
    t->w_req = p(0.3); t->w_addr = p(0.5) ? t->e_addr : daddr(); t->w_data = r32(); t->w_be = ri(16);
    t->w_op = p(0.75) ? 0 : p(0.4) ? 1 : p(0.8) ? 2 : ri(8);
    t->creg_we = p(0.02); t->creg_re = p(0.1);
    { static const uint32_t r[] = {0xFF00001C, 0xFF000038, 0xFF00003C, 0xFF000020, 0xFE00001C, 0xF400001C};
      t->creg_addr = p(0.9) ? r[ri(6)] : r32(); }
    {
      uint32_t w = r32();
      if (t->creg_addr == 0xFF00001C) {
        w = (w & ~0x909u) | (oce_bias ? 1u : 0u) | (p(0.9) ? 0x100u : 0u);
        if (p(0.05)) w |= 8; if (p(0.05)) w |= 0x800;
      }
      t->creg_wdata = w;
    }
    t->d_rd_ready = p(0.5); t->d_rd_valid = p(0.5); t->d_rd_last = p(0.25);
    t->rd_data = r64(); t->wr_ready = p(0.6);
    // instruction cache
    t->ice = p(0.97); t->ici = p(0.002); t->if_req = p(0.6); t->if_addr = iaddr(); t->if_tag = ri(8);
    t->i_rd_ready = p(0.5); t->i_rd_valid = p(0.5); t->i_rd_last = p(0.25);
    // multiplier
    t->mu_start = p(0.4); t->mu_kind = ri(9); t->mu_a = mval(); t->mu_b = mval(); t->mu_sbit = p(0.5);
    t->mu_wr_h = p(0.05); t->mu_wr_l = p(0.05); t->mu_wdata = mval();
    t->eval();
    for (int i = 0; i < 16; i++) if (t->bad >> i & 1) { if (first[i] < 0) first[i] = c; cnt[i]++; }
    t->clk = 1; t->eval();
  }
  static const char *nm[16] = {"dc ctrl", "dc m_rdata", "dc creg_rdata", "dc rd addr", "dc wr beat", "ic ctrl", "ic rdata",
                               "ic rd addr", "mul mach/macl/busy", "", "", "", "(info) dc m_rdata unqualified",
                               "(info) dc wr unqualified", "(info) dc rd unqualified", "(info) ic data unqualified"};
  int rc = 0;
  for (int i = 0; i < 16; i++) if (cnt[i]) {
    printf("%-34s %8ld mismatching cycles, first at %ld\n", nm[i], cnt[i], first[i]);
    if (i < 12) rc = 1;
  }
  printf("%ld cycles: %s\n", n, rc ? "MISMATCH" : "equivalent");
  delete t;
  return rc;
}
