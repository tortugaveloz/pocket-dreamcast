// testbench for the inner product: lines "rm dn x0 x1 x2 x3 y0 y1 y2 y3" -> "res flags"
//   default: sh4_fpu_dot, one vector per cycle
//   -DCHAIN: sh4_fpu_fma in inner-product mode, driven as the FPU controller does (FIPR_SER = 1): step k of sum r
//            at cycle k * D + r, groups of 1 to 4 sums (FIPR: one, FTRV: four rows); rm and dn of each step are its vector's
#include <cstdio>
#include <cstdint>
#include <vector>
#include "VTOP.h"
#include "verilated.h"
// Standalone tests exercise the ordinary FMA schedule.
template <typename DUT>
static auto normal_latency(DUT *m, int) -> decltype(m->in_short, void()) { m->in_short = 0; }
template <typename DUT>
static void normal_latency(DUT *, long) {}

int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  FILE* fi = fopen(argv[1], "r"); FILE* fo = fopen(argv[2], "w");
  struct V { uint32_t rm, dn, x[4], y[4]; }; std::vector<V> v; V t;
  while (fscanf(fi, "%x %x %x %x %x %x %x %x %x %x", &t.rm, &t.dn, &t.x[0], &t.x[1], &t.x[2], &t.x[3], &t.y[0], &t.y[1], &t.y[2], &t.y[3]) == 10) v.push_back(t);
  VTOP* top = new VTOP;
  normal_latency(top, 0);
  size_t sent = 0, got = 0, guard = 0;
  top->rst = 1; top->in_v = 0; for (int i = 0; i < 4; i++) { top->clk = 0; top->eval(); top->clk = 1; top->eval(); } top->rst = 0;
  auto tick = [&]() {
    top->clk = 0; top->eval(); top->clk = 1; top->eval();
    if (top->out_v) { fprintf(fo, "%08x %02x\n", top->out_res, top->out_flags); got++; }
  };
#ifdef CHAIN
  const int D = 4;     // sh4_fpu_fma CHAIN_D
  unsigned seed = 12345;
  while (sent < v.size()) {
    seed = seed * 1103515245u + 12345u;
    size_t n = 1 + ((seed >> 16) & 3); if (n > v.size() - sent) n = v.size() - sent;
    for (int c = 0; c < 3 * D + 4; c++) {
      top->in_v = 0;
      int k = c / D, r = c % D;
      if (k < 4 && r < (int)n) {
        const V& w = v[sent + r];
        top->in_v = 1; top->in_chain = k == 0 ? 1 : (k == 3 ? 3 : 2);
        top->in_rm = w.rm; top->in_dn = w.dn; top->in_op = 0;
        top->in_a = w.x[k]; top->in_b = w.y[k]; top->in_c = 0x12345678;
      }
      tick();
    }
    sent += n;
  }
  top->in_v = 0;
  while (got < v.size() && guard++ < 100) tick();
#else
  while (got < v.size() && guard++ < v.size() + 100) {
    if (sent < v.size()) {
      top->in_v = 1; top->in_rm = v[sent].rm; top->in_dn = v[sent].dn;
      for (int i = 0; i < 4; i++) { top->in_x[i] = v[sent].x[i]; top->in_y[i] = v[sent].y[i]; }
      sent++;
    } else top->in_v = 0;
    tick();
  }
#endif
  fclose(fo); return got == v.size() ? 0 : 1;
}
