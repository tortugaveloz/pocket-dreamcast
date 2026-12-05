// tb.cpp (sim/spg_eq/run.sh): the old pair of generators and the new one on the same register writes and xs_on; every output compared on every clock
#include "Veq_top.h"
#include "verilated.h"
#include <cstdio>
#include <random>
int main(int argc, char **argv) {
    std::mt19937 rng(argc > 1 ? atoi(argv[1]) : 1);
    Veq_top *m = new Veq_top; long bad = 0, n = 0, irqs = 0;
    auto tick = [&]() { m->clk = 0; m->eval(); m->clk = 1; m->eval(); };
    m->rst = 1; for (int i = 0; i < 3; i++) tick(); m->rst = 0;
    for (long c = 0; c < 20000000 && bad < 5; c++) {
        m->reg_we = 0;
        if (rng() % 200000 == 0) {            // a new mode now and then: small frames so that many go by
            int hc = 40 + rng() % 200, vc = 20 + rng() % 300;
            uint32_t regs[][2] = {{0x036, (uint32_t)(hc | vc << 16)}, {0x035, (uint32_t)((rng() % hc) | (rng() % hc) << 16)}, {0x037, (uint32_t)((rng() % vc) | (rng() % vc) << 16)},
                                  {0x033, (uint32_t)((rng() % vc) | (rng() % vc) << 16)}, {0x032, (uint32_t)((rng() % vc) | (rng() % 3) << 12 | (rng() % hc) << 16)},
                                  {0x034, (uint32_t)(rng() % 2) << 4}, {0x038, (uint32_t)((rng() % 40) | (rng() % 8) << 8)}, {0x011, (uint32_t)(rng() % 2) << 23}};
            for (auto &r : regs) { m->reg_we = 1; m->reg_addr = r[0]; m->reg_wdata = r[1]; tick(); }
            m->reg_we = 0;
        }
        if (rng() % 50000 == 0) m->xs_on = !m->xs_on;
        m->eval();
        if (m->a != m->b) { if (bad < 5) printf("clock %ld: %016llx / %016llx\n", c, (unsigned long long)m->a, (unsigned long long)m->b); bad++; }
        if (m->a & (7ull << 37)) irqs++;
        n++; tick();
    }
    printf("%ld clocks, %ld interrupt clocks, %ld differences: %s\n", n, irqs, bad, bad ? "FAIL" : "PASS");
    return bad != 0;
}
