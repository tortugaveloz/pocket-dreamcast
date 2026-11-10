// tb_armdec: the class arm7_dec gives to each instruction word of stdin (hex, one a line) -> stdout
#include "Varm7_dec.h"
#include "verilated.h"
#include <cstdio>
int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    Varm7_dec *top = new Varm7_dec;
    unsigned w;
    while (scanf("%x", &w) == 1) {
        top->ir = w;
        top->eval();
        const char *c = top->d_mul ? "MUL" : top->d_swp ? "SWP" : top->d_mrs ? "MRS" : top->d_msr ? "MSR" : top->d_dp ? "DP" :
                        top->d_ls ? "LS" : top->d_lm ? "LM" : top->d_b ? "B" : top->d_swi ? "SWI" : "UND";
        int n = top->d_mul + top->d_swp + top->d_mrs + top->d_msr + top->d_dp + top->d_ls + top->d_lm + top->d_b + top->d_swi + top->d_und;
        printf("%08x %s%s\n", w, c, n == 1 ? "" : " (more than one class)");
    }
    return 0;
}
