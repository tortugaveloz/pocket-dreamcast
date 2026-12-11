// tb_padshare.cpp : dc_padshare with two unrelated clocks (clk74 = 13.468 ns, clk = 10 ns, the phase drifting), random controllers: each controller's words change at random times (clk74 edges)
// and the crossing is attacked: every clock a random set of the bus's bits is caught one clock late (PADSHARE_SKEW) while the bus changes.
// Checks, per controller and every clk edge: (1) the word in the register is the word of one of the values that controller's inputs had during the last LAT ns (no word mixed between
// ports, none torn between two values of one port); (2) when the inputs have been still for LAT ns the register is the word of the current inputs. Prints the longest latency seen
// (a change of the inputs -> the register has it, for changes that stayed 2 us).  Build: make -C sim/pad padshare PORTS=4 FIRST=1 TRIG_BIN=0
#include "Vpadshare_top.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <deque>
#include <set>
#include <vector>
#ifndef PORTS
#define PORTS 4
#endif
#ifndef FIRST
#define FIRST 1
#endif
static uint64_t lcg = 12345;
static uint32_t rnd() { lcg = lcg * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(lcg >> 33); }
struct Hist { uint64_t t; uint64_t w; int c; };      // from time t on the controller's reference word was w (conn c)
int main() {
    Vpadshare_top *m = new Vpadshare_top;
    const uint64_t LAT = 3000000;                     // ps: the longest a change may take to arrive (rotation 0.86 us + crossing)
    uint64_t T = 0, next74 = 0, next100 = 3000, per74 = 13468, per100 = 10000;
    std::deque<Hist> h[4];
    uint64_t last_change[4] = {0, 0, 0, 0}, pend_t[4] = {0, 0, 0, 0}; bool pend[4] = {0, 0, 0, 0};
    uint64_t maxlat = 0; long bad = 0, cmp = 0, lastfail = 0;
    uint64_t next_in[4]; for (int g = 0; g < 4; g++) next_in[g] = 100000 + rnd() % 3000000;
    m->stk = 1; m->dpd = 1; m->clk74 = 0; m->clk = 0; m->eval();
    const uint64_t END = 3000ull * 1000 * 1000;           // 3 ms of simulated time
    uint64_t t_set = 0, late_prev = 0;
    auto inputs = [&]() {                                   // the controllers' registers change after a clk74 edge
        for (int g = 0; g < 4; g++) if (T >= next_in[g]) {
            uint32_t key = rnd() ^ (rnd() << 16), joy = rnd() ^ (rnd() << 16);
            int typ = rnd() % 5; key = (key & 0x0FFFFFFFu) | ((uint32_t)typ << 28);
            int r = rnd() % 8; if (r == 0) joy = 0; else if (r == 1) joy = 0xFFFFFFFFu;
            else if (r < 4) { for (int b = 0; b < 4; b++) if (rnd() & 1) joy = (joy & ~(0xFFu << (8 * b))) | ((uint32_t)(120 + rnd() % 16) << (8 * b)); }
            m->key[g] = key; m->joy[g] = joy;
            uint32_t tg = rnd() & 0xFFFF; m->trig = (m->trig & ~(0xFFFFull << (16 * g))) | (uint64_t)tg << (16 * g);
            next_in[g] = T + 2100000 + rnd() % 4000000; last_change[g] = T; pend[g] = true; pend_t[g] = T;
        }
        if (T - t_set > 700000000ull && (rnd() % 20000) == 0) { m->stk = rnd() & 3; m->dpd = rnd() & 3; t_set = T; for (int g = 0; g < 4; g++) { last_change[g] = T; pend[g] = true; pend_t[g] = T; } }
    };
    while (T < END) {
        uint64_t te = next74 < next100 ? next74 : next100;
        T = te;
        bool e74 = next74 == te, e100 = next100 == te;
        if (e74) { m->clk74 = 1; next74 += per74; }
        if (e100) {
            m->clk = 1; next100 += per100 + (((T / 1000) % 7) == 0 ? 1 : 0);                // (a phase that drifts)
            // the bits caught one clock late: random, never two clocks in a row (a flip-flop that resolved late, once)
            uint64_t late = ((uint64_t)rnd() << 32 | rnd()); int mode = rnd() % 4;
            if (mode == 0) late = 0; else if (mode == 1) late &= ((uint64_t)rnd() << 32 | rnd());
            late &= ~late_prev; late_prev = late;
            m->late = late;
        }
        m->eval();
        if (e100) {
            for (int g = FIRST; g < PORTS; g++) {
                uint64_t w = ((uint64_t)m->dat[2 * g + 1] << 32) | m->dat[2 * g]; int c = (m->conn >> g) & 1;
                if (T > 2000000) {
                    bool ok = false;                        // (1) a word the controller's inputs gave during the last LAT ps
                    for (size_t i = 0; i < h[g].size(); i++) {
                        uint64_t until = i + 1 < h[g].size() ? h[g][i + 1].t : T;
                        if (until + LAT >= T && h[g][i].w == w && h[g][i].c == c) ok = true;
                    }
                    cmp++;
                    if (!ok && bad++ < 5) printf("MIXED word on controller %d at %llu ps: %016llx conn %d\n", g + 1, (unsigned long long)T, (unsigned long long)w, c);
                    if (T > last_change[g] + LAT && !h[g].empty() && (w != h[g].back().w || c != h[g].back().c) && bad++ < 5)
                        printf("NOT SETTLED controller %d at %llu ps: %016llx vs %016llx\n", g + 1, (unsigned long long)T, (unsigned long long)w, (unsigned long long)h[g].back().w);
                }
                if (pend[g] && !h[g].empty() && w == h[g].back().w && c == h[g].back().c && T > pend_t[g]) {
                    uint64_t lat = T - pend_t[g]; if (lat > maxlat) maxlat = lat; pend[g] = false;     // the register has the word of the last change
                }
            }
        }
        if (e74) m->clk74 = 0;
        if (e100) m->clk = 0;
        m->eval();
        if (e74) { inputs(); m->eval(); }
        for (int g = FIRST; g < PORTS; g++) {                // (the reference words after any change of the inputs)
            uint64_t w = ((uint64_t)m->ref_dat[2 * g + 1] << 32) | m->ref_dat[2 * g]; int c = (m->ref_conn >> g) & 1;
            if (h[g].empty() || h[g].back().w != w || h[g].back().c != c) h[g].push_back({T, w, c});
            while (h[g].size() > 2 && h[g][1].t + LAT * 2 < T) h[g].pop_front();
        }
    }
    printf("%s (%ld comparisons, %ld failures, longest latency %.3f us)\n", bad ? "PADSHARE FAIL" : "PADSHARE PASS", cmp, bad, maxlat / 1e6);
    return bad != 0;
}
