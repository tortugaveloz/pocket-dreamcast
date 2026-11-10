// testbench for sh4_fpu_cmp (combinational): lines "gt dbl ahi alo bhi blo" -> "t v"
#include <cstdio>
#include <cstdint>
#include "VTOP.h"
#include "verilated.h"
int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  FILE* fi = fopen(argv[1], "r"); FILE* fo = fopen(argv[2], "w");
  VTOP* top = new VTOP; unsigned gt, dbl, ah, al, bh, bl;
  while (fscanf(fi, "%x %x %x %x %x %x", &gt, &dbl, &ah, &al, &bh, &bl) == 6) {
    top->gt = gt; top->dbl = dbl; top->a = ((uint64_t)ah << 32) | al; top->b = ((uint64_t)bh << 32) | bl; top->eval();
    fprintf(fo, "%x %x\n", top->t, top->v);
  }
  fclose(fo); return 0;
}
