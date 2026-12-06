// tb_loader.cpp : rtl/mem/dc_loader.sv. Bridge writes at 74.25 MHz (random gaps, random addresses in both windows, writes
// to other windows that must be ignored) against a sink at 100 MHz with random ready; the beats it receives, written into
// two arrays by address and byte enables, must equal what a plain array of the bridge's words holds.
#include "Vdc_loader.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <vector>
#include <random>
int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    uint64_t seed = argc > 1 ? strtoull(argv[1], 0, 0) : 1;
    std::mt19937_64 rng(seed);
    auto R = [&](uint32_t n) { return (uint32_t)(rng() % n); };
    Vdc_loader *t = new Vdc_loader;
    std::vector<uint8_t> want_aux(1 << 24, 0), want_main(1 << 24, 0), got_aux(1 << 24, 0), got_main(1 << 24, 0);
    long errors = 0, nw = 0, nb = 0;
    // time in ps: clk 10000, clk_74a 13468
    long t_sys = 0, t_br = 0; bool clk = 0, c74 = 0;
    t->rst = 1; t->bridge_wr = 0; t->ld_ready = 0;
    // a runtime disc patch (dc_discfeed): aux word PW written with PO becomes PN; other values, the main RAM's word, other words stay
    const uint32_t PW = 0x123450, PO = 0xDEADBEEF, PN = 0x0BADF00D; long npt = 0;
    t->pt_on = 1; t->pt_word = PW >> 2; t->pt_old = PO; t->pt_new = PN;
    int pending = 0; uint32_t a = 0, d = 0;
    long total_words = 40000, sent = 0; int hold = 0;
    long end = 0;
    for (long step = 0; step < 4000000 && !(sent >= total_words && t->idle && end++ > 2000); step++) {
        long next_sys = t_sys + 5000, next_br = t_br + 6734;
        bool edge_sys = next_sys <= next_br;
        if (edge_sys) {
            t_sys = next_sys; clk = !clk; t->clk = clk;
            if (clk) {
                if (step > 20) t->rst = 0;
                // sink: sample at the rising edge what was set up before it
                if (t->ld_req && t->ld_ready) {
                    uint32_t ba = (uint32_t)t->ld_addr << 3;
                    auto &m = t->ld_main ? got_main : got_aux;
                    for (int i = 0; i < 8; i++) if ((t->ld_be >> i) & 1) m[ba + i] = (t->ld_data >> (8 * i)) & 0xff;
                    nb++;
                }
            } else t->ld_ready = R(3) != 0;
        } else {
            t_br = next_br; c74 = !c74; t->clk_74a = c74;
            if (c74) {
                // the bridge: a write is a one-cycle (or longer) strobe
                if (hold > 0) { hold--; if (!hold) t->bridge_wr = 0; }
                else if (sent < total_words && !t->rst && R(100) < 40) {
                    bool in_win = R(10) != 0;
                    a = in_win ? ((R(2) << 24) | (R(1 << 22) << 2)) : (R(2) ? ((1 + R(15)) << 28 | R(1 << 20) << 2) : ((1 + R(7)) << 25 | R(1 << 20) << 2));
                    if (in_win && R(4) == 0) a = (a & ~0xFFFu) | (R(1024) << 2);          // a burst of neighbours
                    d = (uint32_t)rng();
                    if (in_win && R(40) == 0) { a = (R(2) << 24) | PW; d = R(2) ? PO : PO ^ (1u << R(32)); }
                    t->bridge_addr = a; t->bridge_wr_data = d; t->bridge_wr = 1; hold = 1 + R(2); sent++;
                    if ((a >> 28) == 0 && ((a >> 25) & 7) == 0) {
                        auto &m = (a >> 24) & 1 ? want_main : want_aux;
                        uint32_t dw = (!((a >> 24) & 1) && (a & 0xFFFFFC) == PW && d == PO) ? PN : d; if (dw != d) npt++;
                        for (int i = 0; i < 4; i++) m[(a & 0xFFFFFF & ~3u) + i] = (dw >> (8 * i)) & 0xff;
                        nw++;
                    }
                }
            }
        }
        t->eval();
    }
    if (want_aux != got_aux) { errors++; printf("aux space differs\n"); }
    if (want_main != got_main) { errors++; printf("main RAM differs\n"); }
    if (!t->idle) { errors++; printf("not idle at the end\n"); }
    printf("seed %llu: %ld words sent, %ld in the window (%ld patched), %ld beats; errors %ld\n%s\n", (unsigned long long)seed, sent, nw, npt, nb, errors, errors ? "FAIL" : "PASS");
    return errors ? 1 : 0;
}
