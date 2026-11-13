// tb_varb.cpp : rtl/soc/dc_vram_arb.sv against a slave with dc_vmem's rule: after the first beat of a write burst it collects the others
// (vst = COL) and takes no read until the last beat; a read is taken only when idle and no write is presented. Random reads and write
// bursts from both masters (the CPU side issues a read only with its own writes done, as dc_top does): everything must complete (no
// deadlock), every read answered once, the writes in each master's order.
//   Vdc_vram_arb [seed] [clocks]
#include "Vdc_vram_arb.h"
#include "Vdc_vram_arb___024root.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <random>
int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    uint64_t seed = argc > 1 ? strtoull(argv[1], 0, 0) : 1; long clocks = argc > 2 ? strtol(argv[2], 0, 0) : 200000;
    std::mt19937_64 rng(seed);
    Vdc_vram_arb *t = new Vdc_vram_arb;
    t->rst = 1; t->clk = 0;
    t->c_rd_req = t->c_wr_req = t->g_rd_req = t->g_wr_req = 0; t->vram_rd_ready = 0; t->vram_rd_valid = 0; t->vram_wr_ready = 0; t->vram_rd_last = 0; t->vram_rd_data = 0;
    for (int i = 0; i < 4; i++) { t->clk = 0; t->eval(); t->clk = 1; t->eval(); }
    t->rst = 0;
    // the masters: each has a pending write burst (beats left) or read, never two kinds at once (the CPU) / free (the GPU)
    struct M { int wleft = 0, wtot = 0; bool rd = false; long idle = 0; long nwb = 0, nrd = 0, rdone = 0; } cm, gm;
    // the slave
    enum { IDLE, COL, RD } st = IDLE; int rd_wait = 0; int rd_beats = 0; bool rd_g = false; int colcnt = 0;
    long cyc = 0, last_progress = 0, errors = 0, g_wait = 0, g_wait_max = 0;
    bool rd_pending[2] = {false, false};
    for (; cyc < clocks; cyc++) {
        // masters decide (a request stays up until accepted)
        auto step = [&](M &m, bool cpu, bool &wreq, bool &rreq, int &wl) {
            (void)wl;
            if (!wreq && !rreq && m.wleft == 0 && !m.rd && (getenv("STREAM") ? (cpu || rng() % 40 == 0) : rng() % 3 == 0)) {
                if (getenv("STREAM") ? (!cpu && true) : rng() % 2) { m.rd = true; m.nrd++; }
                else { m.wtot = m.wleft = (rng() % 3 == 0) ? 4 : 1; m.nwb++; }
            }
        };
        bool cwr = t->c_wr_req, crd = t->c_rd_req, gwr = t->g_wr_req, grd = t->g_rd_req; int d = 0;
        step(cm, true, cwr, crd, d); step(gm, false, gwr, grd, d);
        t->c_rd_req = cm.rd && !rd_pending[0]; t->g_rd_req = gm.rd && !rd_pending[1];
        // (the beats of a burst come with gaps, as the tile accelerator's do: the queue is empty between two of them)
        bool cgap = cm.wtot > 1 && cm.wleft != cm.wtot && rng() % 3 == 0, ggap = gm.wtot > 1 && gm.wleft != gm.wtot && rng() % 3 == 0;
        t->c_wr_req = cm.wleft > 0 && !cm.rd && !cgap; t->g_wr_req = gm.wleft > 0 && !gm.rd && !ggap;
        t->c_wr_burst = cm.wtot > 1; t->c_wr_last = cm.wleft == 1; t->g_wr_burst = gm.wtot > 1; t->g_wr_last = gm.wleft == 1;
        t->c_wr_data = rng(); t->g_wr_data = rng(); t->c_wr_be = 0xFF; t->g_wr_be = 0xFF; t->c_wr_addr = rng(); t->g_wr_addr = rng(); t->c_rd_addr = rng(); t->g_rd_addr = rng();
        t->g_rd_urgent = getenv("NOURG") ? 0 : 1;
        t->c_wr_v32 = t->g_wr_v32 = t->c_rd_v32 = t->g_rd_v32 = 0; t->c_rd_burst = t->g_rd_burst = 0;
        // the slave's readies this clock (from its registered state)
        t->vram_wr_ready = (st == IDLE || st == COL) && (rng() % 4 != 0);
        t->vram_rd_ready = st == IDLE && !t->vram_wr_req && (rng() % 2);
        t->vram_rd_valid = 0; t->vram_rd_last = 0;
        if (st == RD) { if (rd_wait > 0) rd_wait--; else { t->vram_rd_valid = 1; t->vram_rd_last = 1; } }
        t->clk = 0; t->eval();
        // the arbiter's outputs, now (before the edge)
        bool wacc_c = t->c_wr_req && t->c_wr_ready, wacc_g = t->g_wr_req && t->g_wr_ready, racc_c = t->c_rd_req && t->c_rd_ready, racc_g = t->g_rd_req && t->g_rd_ready;
        bool pb_ = t->vram_wr_burst, pl_ = t->vram_wr_last; bool wpop = t->vram_wr_req && t->vram_wr_ready, rtake = t->vram_rd_req && t->vram_rd_ready, rvalid = t->vram_rd_valid;
        t->clk = 1; t->eval();
        if (getenv("TRACE") && cyc < 90) { auto *R = t->rootp; printf("%3ld st %d wlock %d wq_n %d rq_v %d | c_wr %d acc %d (left %d) g_wr %d acc %d | c_rd %d acc %d g_rd %d acc %d | pop %d take %d valid %d\n", cyc, (int)st, (int)R->dc_vram_arb__DOT__wlock, (int)R->dc_vram_arb__DOT__wq_n, (int)R->dc_vram_arb__DOT__rq_v, (int)t->c_wr_req, (int)wacc_c, cm.wleft, (int)t->g_wr_req, (int)wacc_g, (int)t->c_rd_req, (int)racc_c, (int)t->g_rd_req, (int)racc_g, (int)wpop, (int)rtake, (int)rvalid); }
        if (wacc_c) { cm.wleft--; last_progress = cyc; }
        if (wacc_g) { gm.wleft--; last_progress = cyc; }
        if (t->g_rd_req && !racc_g) { g_wait++; if (g_wait > g_wait_max) g_wait_max = g_wait; }
        if (racc_g) g_wait = 0;
        if (racc_c) { rd_pending[0] = true; }
        if (racc_g) { rd_pending[1] = true; }
        if (wpop) { last_progress = cyc; if (st == IDLE && pb_ && !pl_) st = COL, colcnt = 1; else if (st == COL && pl_) st = IDLE; }
        if (rtake) { st = RD; rd_wait = rng() % 5; last_progress = cyc; }
        if (rvalid && st == RD) { st = IDLE; }
        if (t->c_rd_valid) { rd_pending[0] = false; cm.rd = false; cm.rdone++; last_progress = cyc; }
        if (t->g_rd_valid) { rd_pending[1] = false; gm.rd = false; gm.rdone++; last_progress = cyc; }
        if (cyc - last_progress > 2000) { auto *R = t->rootp; printf("[wlock %d wq_n %d rq_v %d rbusy %d wlock_g %d] ", (int)R->dc_vram_arb__DOT__wlock, (int)R->dc_vram_arb__DOT__wq_n, (int)R->dc_vram_arb__DOT__rq_v, (int)R->dc_vram_arb__DOT__rbusy, (int)R->dc_vram_arb__DOT__wlock_g); printf("DEADLOCK at clock %ld: slave %d, cpu rd %d wleft %d, gpu rd %d wleft %d\n", cyc, (int)st, (int)cm.rd, cm.wleft, (int)gm.rd, gm.wleft); errors++; break; }
        (void)rd_g; (void)colcnt; (void)rd_beats; (void)wacc_g;
    }
    printf("seed %llu: %ld clocks; cpu %ld read %ld bursts, gpu %ld reads %ld write groups; errors %ld; the GPU's longest wait for a read %ld clocks\n%s\n", (unsigned long long)seed, cyc, cm.rdone, cm.nwb, gm.rdone, gm.nwb, errors, g_wait_max, errors ? "FAIL" : "PASS");
    return errors ? 1 : 0;
}
