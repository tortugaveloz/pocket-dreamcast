// tb.cpp (sim/maple_eq/run.sh): both Maple hosts get the same random descriptor lists; their answers (address, data, byte enables, in order) and their interrupts must match
#include "Veq_top.h"
#include "verilated.h"
#include <cstdio>
#include <cstdint>
#include <random>
#include <vector>
#include <tuple>
static std::mt19937 rng(1);
struct Port { std::vector<uint64_t> mem; bool pend = false; uint32_t pa = 0; typedef std::tuple<uint32_t, uint64_t, int> W; std::vector<W> wr; int irq = 0; };
int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    if (argc > 1) rng.seed(atoi(argv[1]));
    Veq_top *m = new Veq_top;
    Port A, B; A.mem.assign(1 << 18, 0); 
    auto tick = [&]() { m->clk = 0; m->eval(); m->clk = 1; m->eval(); };
    m->rst = 1; for (int i = 0; i < 4; i++) tick(); m->rst = 0;
    auto regw = [&](int a, uint32_t v) { m->p_sel = 1; m->p_we = 1; m->p_addr = a; m->p_be = 15; m->p_wdata = v; tick(); m->p_sel = 0; m->p_we = 0; };
    regw(0x05, 1);
    int bad = 0, lists = 0; long nw = 0, ndi = 0;
    for (int it = 0; it < 3000 && !bad; it++) {
        // a descriptor list at 0x1000 (words), results at 0x8000 + 64 words each
        std::fill(A.mem.begin(), A.mem.end(), 0);
        int n = 1 + rng() % 4; uint32_t w = 0x1000 / 4 * 0 + 0x400;    // word index
        uint32_t base = w;
        for (int d = 0; d < n; d++) {
            int port = rng() % 4 == 0 ? rng() % 4 : 0; bool gun = rng() % 16 == 0; int plen = rng() % 3;
            uint32_t cmds[] = {1, 9, 3, 4, 2, 0x20}; uint32_t cmd = cmds[rng() % 6];
            uint32_t w0 = plen | (port << 16) | (gun ? 1u << 9 : 0) | (d == n - 1 ? 1u << 31 : 0);
            uint32_t recv = (0x8000 + d * 0x100) * 4;
            uint32_t hdr = cmd | ((rng() % 8 == 0 ? 0x01 : 0x20) << 8) | (0x00 << 16) | (plen << 24);
            uint32_t par = rng() % 3 ? 0x01000000 : rng();
            auto put = [&](uint32_t wi, uint32_t v) { uint64_t &q = A.mem[wi / 2]; if (wi & 1) q = (q & 0xFFFFFFFFull) | ((uint64_t)v << 32); else q = (q & ~0xFFFFFFFFull) | v; };
            put(w, w0); if (gun) { w += 1; continue; }
            put(w + 1, recv); put(w + 2, hdr); for (int k = 0; k < plen; k++) put(w + 3 + k, k == 0 ? par : rng());
            w += 3 + plen;
        }
        B.mem = A.mem; A.wr.clear(); B.wr.clear(); A.irq = B.irq = 0;
        m->pad_btn = rng(); m->pad_lt = rng(); m->pad_rt = rng(); m->pad_jx = rng(); m->pad_jy = rng(); m->pad_j2x = rng(); m->pad_j2y = rng();
        regw(0x01, base * 4); regw(0x06, 1); lists++;
        for (int c = 0; c < 4000; c++) {
            // memory: a read is taken at once and answered after 1..4 clocks; a write is taken when the random ready is up
            bool ar = rng() % 3 != 0, br = rng() % 3 != 0, aw = rng() % 2, bw = rng() % 2;
            m->a_rd_ready = ar; m->b_rd_ready = br; m->a_wr_ready = aw; m->b_wr_ready = bw;
            m->a_rd_valid = A.pend; m->a_rd_data = A.mem[A.pa]; m->b_rd_valid = B.pend; m->b_rd_data = B.mem[B.pa];
            m->eval();
            bool atake = m->a_rd_req && ar, btake = m->b_rd_req && br;
            uint32_t aa = m->a_rd_addr, ba = m->b_rd_addr;
            if (m->a_wr_req && aw) A.wr.emplace_back(m->a_wr_addr, m->a_wr_data, m->a_wr_be);
            if (m->b_wr_req && bw) B.wr.emplace_back(m->b_wr_addr, m->b_wr_data, m->b_wr_be);
            if (m->a_irq) A.irq++; if (m->b_irq) B.irq++;

            tick();
            if (A.pend) A.pend = false; if (B.pend) B.pend = false;
            if (atake) { A.pend = true; A.pa = aa; } if (btake) { B.pend = true; B.pa = ba; }
            if (A.irq && B.irq) break;
        }
        nw += A.wr.size(); for (auto &x : A.wr) if ((std::get<1>(x) >> 40) == 0x6f7250u) ndi++;          // "Pro" (the licence text, bytes 53..55 of the answer)
        if (getenv("DBGW") && it < 6) { printf("list %d: %zu beats:", it, A.wr.size()); for (auto &x : A.wr) printf(" %llx", (unsigned long long)std::get<1>(x)); printf("\n"); }
        if (A.wr != B.wr || A.irq != 1 || B.irq != 1) {
            printf("list %d differs: %zu / %zu writes, irq %d / %d\n", it, A.wr.size(), B.wr.size(), A.irq, B.irq);
            for (size_t i = 0; i < std::max(A.wr.size(), B.wr.size()); i++) {
                auto pa = i < A.wr.size() ? A.wr[i] : Port::W(0u, 0, 0); auto pb = i < B.wr.size() ? B.wr[i] : Port::W(0u, 0, 0);
                printf("  %06x %016llx %02x | %06x %016llx %02x%s\n", std::get<0>(pa), (unsigned long long)std::get<1>(pa), std::get<2>(pa), std::get<0>(pb), (unsigned long long)std::get<1>(pb), std::get<2>(pb), pa == pb ? "" : "  <--");
            }
            bad = 1;
        }
    }
    printf("%d lists, %ld beats written, %ld device-info answers: %s\n", lists, nw, ndi, bad ? "FAIL" : "PASS");
    return bad;
}
