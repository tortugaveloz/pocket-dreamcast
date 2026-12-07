// tb_padmap.cpp : rtl/soc/dc_padmap.sv against a model of the rules in its header (random keys, stick bytes, pad types and settings).
#include "Vdc_padmap.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
static int dz(int v) { return v > 116 && v < 140; }
int main() {
    Vdc_padmap* m = new Vdc_padmap;
    srand(1);
    long bad = 0, n = 0;
    for (long it = 0; it < 4000000; it++) {
        uint32_t key = (uint32_t)rand() ^ ((uint32_t)rand() << 16), joy = (uint32_t)rand() ^ ((uint32_t)rand() << 16);
        int typ = rand() % 5; key = (key & 0x0FFFFFFFu) | ((uint32_t)typ << 28);
        int r = rand() % 8;
        if (r == 0) joy = 0; else if (r == 1) joy = 0xFFFFFFFFu;
        else if (r < 5) { for (int b = 0; b < 4; b++) if (rand() & 1) joy = (joy & ~(0xFFu << (8 * b))) | ((uint32_t)(120 + rand() % 16) << (8 * b)); }
        int stk = rand() & 3, dpd = rand() & 3;
        m->key = key; m->joy = joy; m->stk = stk; m->dpd = dpd;
        m->clk = 0; m->eval(); m->clk = 1; m->eval(); m->clk = 0; m->eval();
        int analog = typ == 3 || (typ == 2 && joy != 0 && joy != 0xFFFFFFFFu);
        int k_u = key & 1, k_d = (key >> 1) & 1, k_l = (key >> 2) & 1, k_r = (key >> 3) & 1;
        int jx = 0x80, jy = 0x80;
        auto fromPad = [&]() { jx = k_l == k_r ? 0x80 : k_l ? 0 : 0xFF; jy = k_u == k_d ? 0x80 : k_u ? 0 : 0xFF; };
        if (stk == 0) fromPad();
        else if (stk == 1 || stk == 2) {
            int sh = stk == 2 ? 16 : 0, x = (joy >> sh) & 0xFF, y = (joy >> (sh + 8)) & 0xFF;
            int use = analog && !(dz(x) && dz(y));
            if (use) { jx = dz(x) ? 0x80 : x; jy = dz(y) ? 0x80 : y; }
            else if (typ != 3) fromPad();
        }
        int up = 0, dn = 0, lf = 0, rt = 0;
        if (dpd == 1) { up = k_u; dn = k_d; lf = k_l; rt = k_r; }
        else if (dpd >= 2 && analog) {
            int sh = dpd == 3 ? 16 : 0, x = (joy >> sh) & 0xFF, y = (joy >> (sh + 8)) & 0xFF;
            lf = x < 64; rt = x > 192; up = y < 64; dn = y > 192;
        }
        int exp_d = up << 3 | dn << 2 | lf << 1 | rt;
        n++;
        if (m->jx != jx || m->jy != jy || m->dpad != exp_d) {
            if (bad++ < 5) printf("MISMATCH key %08x joy %08x stk %d dpd %d: got jx %02x jy %02x dpad %x, want %02x %02x %x\n", key, joy, stk, dpd, m->jx, m->jy, m->dpad, jx, jy, exp_d);
        }
    }
    printf("%s: %ld cases, %ld mismatches\n", bad ? "FAIL" : "PASS", n, bad);
    return bad != 0;
}
