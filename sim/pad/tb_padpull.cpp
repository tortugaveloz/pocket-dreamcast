// tb_padpull.cpp : dc_padpull with two unrelated clocks (clk74 = 13.468 ns, clk = 10 ns, the phase drifting), random controllers whose inputs change at random times, and requests
// (start, port) at random times, from back to back to far apart; the handshake is attacked: every clock a random set of the request / acknowledge toggles and of the returned word's bits
// is caught one clock late (PADPULL_SKEW; never twice running). Checks, every clk edge: (1) valid is low in the clock after a start; (2) when valid is high the word is the word of the controller of the
// LAST request's port, as that controller's inputs gave it at some time from that request until now (never another port's, never a word of an earlier request, never torn);
// (3) a request that is not followed by another gets its valid within LAT ns. Prints the longest request -> valid time.   Build: tools/padshare_check.sh
#include "Vpadpull_top.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <deque>
static uint64_t lcg = 777;
static uint32_t rnd() { lcg = lcg * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(lcg >> 33); }
struct Hist { uint64_t t; uint64_t w; int c; };
int main() {
    Vpadpull_top *m = new Vpadpull_top;
    const uint64_t LAT = 400000;                      // ps: a request must be answered within 400 ns
    uint64_t T = 0, next74 = 0, next100 = 3000, per74 = 13468, per100 = 10000;
    std::deque<Hist> h[4];
    uint64_t next_in[4]; for (int g = 0; g < 4; g++) next_in[g] = 50000 + rnd() % 300000;
    uint64_t next_req = 20000, t_req = 0, maxlat = 0, late_prev = 0, t_set = 0;
    int req_port = -1; bool answered = true; bool started_last = false;
    long bad = 0, cmp = 0, nreq = 0;
    m->stk = 1; m->dpd = 1; m->clk74 = 0; m->clk = 0; m->start = 0; m->port = 0; m->eval();
    const uint64_t END = 4000ull * 1000 * 1000;
    auto inputs = [&]() {
        for (int g = 0; g < 4; g++) if (T >= next_in[g]) {
            uint32_t key = rnd() ^ (rnd() << 16), joy = rnd() ^ (rnd() << 16);
            int typ = rnd() % 5; key = (key & 0x0FFFFFFFu) | ((uint32_t)typ << 28);
            int r = rnd() % 8; if (r == 0) joy = 0; else if (r == 1) joy = 0xFFFFFFFFu;
            else if (r < 4) { for (int b = 0; b < 4; b++) if (rnd() & 1) joy = (joy & ~(0xFFu << (8 * b))) | ((uint32_t)(120 + rnd() % 16) << (8 * b)); }
            m->key[g] = key; m->joy[g] = joy;
            m->trig = (m->trig & ~(0xFFFFull << (16 * g))) | (uint64_t)(rnd() & 0xFFFF) << (16 * g);
            next_in[g] = T + 20000 + rnd() % 400000;       // (every 20-420 ns: the inputs change under the requests)
        }
        if (T - t_set > 500000000ull && (rnd() % 20000) == 0) { m->stk = rnd() & 3; m->dpd = rnd() & 3; t_set = T; }
    };
    while (T < END) {
        uint64_t te = next74 < next100 ? next74 : next100; T = te;
        bool e74 = next74 == te, e100 = next100 == te;
        if (e74) { m->clk74 = 1; next74 += per74; }
        if (e100) {
            m->clk = 1; next100 += per100 + (((T / 1000) % 7) == 0 ? 1 : 0);
            // a request, from time to time (at this clk edge: a one-clock pulse)
            m->start = 0;
            if (T >= next_req) { m->start = 1; m->port = rnd() & 3; req_port = m->port; t_req = T; answered = false; nreq++;
                int mode = rnd() % 4; next_req = T + (mode == 0 ? 10000 + rnd() % 30000 : mode == 1 ? 50000 + rnd() % 200000 : 500000 + rnd() % 300000); }
            uint64_t late = ((uint64_t)rnd() << 32 | rnd()); int mode = rnd() % 4;
            if (mode == 0) late = 0; else if (mode == 1) late &= ((uint64_t)rnd() << 32 | rnd());
            late &= ~late_prev; late_prev = late; m->late = late;
        }
        m->eval();
        if (e100) {
            bool started = m->start;
            if (started_last && m->valid) { if (bad++ < 5) printf("VALID the clock after a start at %llu\n", (unsigned long long)T); }
            started_last = started;
            if (m->valid && req_port >= 0 && !started) {
                uint64_t w = m->dat; int c = m->conn; bool ok = false; int g = req_port;
                for (size_t i = 0; i < h[g].size(); i++) {
                    uint64_t until = i + 1 < h[g].size() ? h[g][i + 1].t : T + 1;
                    if ((int64_t)until > (int64_t)t_req && h[g][i].w == w && h[g][i].c == c) ok = true;     //
                }
                cmp++;
                if (!ok && bad++ < 5) printf("WRONG word for port %d (request at %llu) seen at %llu: %016llx conn %d\n", g, (unsigned long long)t_req, (unsigned long long)T, (unsigned long long)w, c);
                if (!answered) { uint64_t lat = T - t_req; if (lat > maxlat) maxlat = lat; answered = true; }
            }
            if (!answered && T > t_req + LAT && bad++ < 5) printf("NO ANSWER to the request at %llu\n", (unsigned long long)t_req);
        }
        if (e74) m->clk74 = 0;
        if (e100) m->clk = 0;
        m->eval();
        if (e74) { inputs(); m->eval(); }
        for (int g = 0; g < 4; g++) {
            uint64_t w = ((uint64_t)m->ref_dat[2 * g + 1] << 32) | m->ref_dat[2 * g]; int c = (m->ref_conn >> g) & 1;
            if (h[g].empty() || h[g].back().w != w || h[g].back().c != c) h[g].push_back({T, w, c});
            while (h[g].size() > 2 && h[g][1].t + 2000000 < T) h[g].pop_front();
        }
    }
    printf("%s (%ld requests, %ld words checked, %ld failures, longest request -> valid %.0f ns)\n", bad ? "PADPULL FAIL" : "PADPULL PASS", nreq, cmp, bad, maxlat / 1e3);
    return bad != 0;
}
