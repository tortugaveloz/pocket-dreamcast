// tb_padport.cpp : dc_padport (the controllers of ports B-D) against port A's chain as core_top.sv has it (padport_top.sv), random inputs: the word is the
// same {btn, lt, rt, jx, jy, 0x80, 0x80} every clock once the inputs are held, and conn follows the type (key 31:28 != 0).
#include "Vpadport_top.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
int main() {
    Vpadport_top *m = new Vpadport_top; srand(7);
    long bad = 0, n = 0;
    for (long it = 0; it < 300000; it++) {
        uint32_t key = (uint32_t)rand() ^ ((uint32_t)rand() << 16), joy = (uint32_t)rand() ^ ((uint32_t)rand() << 16);
        int r = rand() % 8; key = (key & 0x0FFFFFFFu) | ((uint32_t)(rand() % 5) << 28);
        if (r == 0) joy = 0; else if (r == 1) joy = 0xFFFFFFFFu;
        m->key = key; m->joy = joy; m->trig = rand() & 0xFFFF; m->stk = rand() & 3; m->dpd = rand() & 3;
        for (int c = 0; c < 6; c++) { m->clk = 0; m->eval(); m->clk = 1; m->eval(); }
        n++;
        uint64_t a = m->dat, b = m->ref_dat;
        if (a != b || (m->conn != 0) != ((key >> 28) != 0)) { if (bad++ < 5) printf("MISMATCH %016llx vs %016llx (key %08x)\n", (unsigned long long)a, (unsigned long long)b, key); }
    }
    printf("%s (%ld cases, %ld mismatches)\n", bad ? "PADPORT FAIL" : "PADPORT PASS", n, bad);
    return bad != 0;
}
