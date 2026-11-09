// testbench for sh4_fpu_dot: lines "rm dn x0 x1 x2 x3 y0 y1 y2 y3" -> "res flags"
#include <cstdio>
#include <cstdint>
#include <vector>
#include "VTOP.h"
#include "verilated.h"
int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  FILE* fi = fopen(argv[1], "r"); FILE* fo = fopen(argv[2], "w");
  struct V { uint32_t rm, dn, x[4], y[4]; }; std::vector<V> v; V t;
  while (fscanf(fi, "%x %x %x %x %x %x %x %x %x %x", &t.rm, &t.dn, &t.x[0], &t.x[1], &t.x[2], &t.x[3], &t.y[0], &t.y[1], &t.y[2], &t.y[3]) == 10) v.push_back(t);
  VTOP* top = new VTOP; size_t sent = 0, got = 0, guard = 0;
  top->rst = 1; top->in_v = 0; for (int i = 0; i < 4; i++) { top->clk = 0; top->eval(); top->clk = 1; top->eval(); } top->rst = 0;
  while (got < v.size() && guard++ < v.size() + 100) {
    if (sent < v.size()) {
      top->in_v = 1; top->in_rm = v[sent].rm; top->in_dn = v[sent].dn;
      for (int i = 0; i < 4; i++) { top->in_x[i] = v[sent].x[i]; top->in_y[i] = v[sent].y[i]; }
      sent++;
    } else top->in_v = 0;
    top->clk = 0; top->eval(); top->clk = 1; top->eval();
    if (top->out_v) { fprintf(fo, "%08x %02x\n", top->out_res, top->out_flags); got++; }
  }
  fclose(fo); return got == v.size() ? 0 : 1;
}
