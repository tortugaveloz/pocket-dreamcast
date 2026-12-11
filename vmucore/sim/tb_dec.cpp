// the decoder against the reference model's tables, all 256 opcodes
#include "Vvmu_dec.h"
#include "verilated.h"
#include "../sim/lc86_iss.h"
#include <cstdio>
int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  Vvmu_dec* d = new Vvmu_dec; int bad = 0;
  for (int op = 0; op < 256; op++) {
    d->op = op; d->eval();
    int len = d->len + 1, cyc = d->cyc;
    if (len != Lc86::length_of(op) || cyc != Lc86::cycles_of(op)) { printf("op %02x: rtl len %d cyc %d, model len %d cyc %d\n", op, len, cyc, Lc86::length_of(op), Lc86::cycles_of(op)); bad++; }
  }
  printf(bad ? "tb_dec FAILED (%d)\n" : "tb_dec PASS: 256 opcodes\n", bad);
  return bad != 0;
}
