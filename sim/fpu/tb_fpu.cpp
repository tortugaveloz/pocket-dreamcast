// Vector-driven testbench for the FPU arithmetic units.
//   tb_fpu <unit> <vectors.txt> <results.txt>
// vectors: one per line, hex fields   op rm dn a b c      (fma: op 0 add 1 sub 2 mul 3 mac)
// results: res flags   (hex), one per vector, in order
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <string>
#include <vector>
#include <deque>
#include "VTOP.h"
#include "verilated.h"
struct Vec { uint32_t op, rm, dn, a, b, c; };
// Standalone tests exercise the ordinary FMA schedule.
template <typename DUT>
static auto normal_latency(DUT *m, int) -> decltype(m->in_short, void()) { m->in_short = 0; }
template <typename DUT>
static void normal_latency(DUT *, long) {}

int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  FILE* fi = fopen(argv[1], "r"); FILE* fo = fopen(argv[2], "w");
  std::vector<Vec> v; Vec t;
  while (fscanf(fi, "%x %x %x %x %x %x", &t.op, &t.rm, &t.dn, &t.a, &t.b, &t.c) == 6) v.push_back(t);
  VTOP* top = new VTOP;
  normal_latency(top, 0);
  size_t sent = 0, got = 0; uint64_t guard = 0;
  top->rst = 1; top->in_v = 0;
  for (int i = 0; i < 4; i++) { top->clk = 0; top->eval(); top->clk = 1; top->eval(); }
  top->rst = 0;
  while (got < v.size() && guard++ < v.size() * 100 + 1000) {
#ifdef SERIAL
    // one operation at a time: wait for the previous result before starting the next
    bool can = (sent == got) && !top->busy;
    if (sent < v.size() && can) {
      top->in_v = 1; top->in_sqrt = v[sent].op; top->in_rm = v[sent].rm; top->in_dn = v[sent].dn;
      top->in_a = v[sent].a; top->in_b = v[sent].b; sent++;
    } else top->in_v = 0;
#elif defined(MISC)
    if (sent < v.size()) {
      top->in_v = 1; top->in_op = v[sent].op & 1; top->in_rm = v[sent].rm; top->in_a = v[sent].a; sent++;
    } else top->in_v = 0;
#elif defined(FTRCFMA)
    if (sent < v.size()) {            // FTRC on the FMA unit (FPUSHARE_FTRC): b = the float (FRm), in_op = 0
      top->in_v = 1; top->in_op = 0; top->in_chain = 0; top->in_rm = v[sent].rm; top->in_dn = v[sent].dn;
      top->in_a = v[sent].b; top->in_b = v[sent].a; top->in_c = v[sent].c;
      top->in_fl = 0; top->in_i = v[sent].b; top->in_ft = 1; sent++;
    } else top->in_v = 0;
#elif defined(FLOATFMA)
    if (sent < v.size()) {            // FLOAT on the FMA unit (FPUSHARE): a = the integer; the FMA's own operands are garbage and ignored
      top->in_v = 1; top->in_op = 3; top->in_chain = 0; top->in_rm = v[sent].rm; top->in_dn = v[sent].dn;
      top->in_a = v[sent].b; top->in_b = v[sent].c; top->in_c = v[sent].b;
      top->in_fl = 1; top->in_i = v[sent].a;
#ifdef FPUSHARE_FTRC
      top->in_ft = 0;
#endif
      sent++;
    } else top->in_v = 0;
#else
    if (sent < v.size()) {
      top->in_v = 1; top->in_op = v[sent].op; top->in_rm = v[sent].rm; top->in_dn = v[sent].dn;
      top->in_a = v[sent].a; top->in_b = v[sent].b; top->in_c = v[sent].c; top->in_chain = 0;
      sent++;
    } else top->in_v = 0;
#endif
    top->clk = 0; top->eval(); top->clk = 1; top->eval();
    if (top->out_v) { 
      fprintf(fo, "%08x %02x\n", top->out_res, top->out_flags);
      got++; }
  }
  fclose(fo);
  if (got != v.size()) { fprintf(stderr, "only %zu of %zu results\n", got, v.size()); return 1; }
  return 0;
}
