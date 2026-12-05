// tb.cpp (sim/g1_eq/run.sh): dc_g1 and the version before its area change on the same random host: ATA packet commands (TEST_UNIT,
// REQ_STAT, REQ_MODE, SET_MODE, REQ_ERROR, GET_TOC, REQ_SES, CD_OPEN, CD_READ by PIO and by DMA, CD_SCD, unknown ones), register noise,
// software resets, every register read in the idle clocks; a backing store answering after random waits, random write-ready, the disc
// service answering after random waits. Every output (but the observation ports) must be the same in every clock.
#include "Veq_top.h"
#include "verilated.h"
#include <cstdio>
#include <cstdint>
#include <random>
static std::mt19937 rng(1);
static Veq_top *m;
static long cyc = 0, bad = 0;
static int rpend = 0; static uint32_t raddr = 0;       // the backing store: one read in flight
static int dpend = 0;                                   // the disc service
static uint8_t dtype = 0x80, ntoc = 2, nsess = 2;
static const int REGS[] = {0x006, 0x020, 0x021, 0x022, 0x023, 0x024, 0x025, 0x026, 0x027, 0x101, 0x102, 0x103, 0x105, 0x106, 0x13B, 0x13D, 0x13E, 0x050, 0x100};
static uint64_t mem(uint32_t a) {                       // a beat of the aux space (a is bits 23:3)
    if (a == 0x0FFE00 + (0x400 >> 3)) return dtype | (ntoc << 8) | (nsess << 16) | (0x55ull << 24);
    uint64_t x = a * 0x9E3779B97F4A7C15ull; x ^= x >> 29; x *= 0xBF58476D1CE4E5B9ull; return x ^ (x >> 32);
}
static void check() {
#define C(f) if (m->a_##f != m->b_##f) { if (bad < 10) printf("%ld: %s differs: %llx %llx\n", cyc, #f, (unsigned long long)m->a_##f, (unsigned long long)m->b_##f); bad++; }
    C(rdata) C(hit) C(icmd) C(idma) C(rreq) C(wreq) C(dreq)
    if (m->a_rreq) { C(raddr) }
    if (m->a_wreq) { C(waddr) C(wdata) }
    if (m->a_dreq) { C(dfad) C(dcnt) }
}
// one clock: the environment's answers, the compare, the edge
static void tick() {
    m->m_rd_ready = rng() % 2; m->m_wr_ready = rng() % 3 != 0;
    m->m_rd_valid = 0;
    if (rpend > 0 && --rpend == 0) { m->m_rd_valid = 1; m->m_rd_data = mem(raddr); }
    m->disc_done = 0;
    if (dpend > 0 && --dpend == 0) m->disc_done = 1;
    if (!m->p_rdone) m->p_raddr = REGS[rng() % (sizeof REGS / sizeof REGS[0])];   // idle clocks: every register's word is compared
    m->clk = 0; m->eval();
    check();
    bool rtake = m->a_rreq && m->m_rd_ready; uint32_t ra = m->a_raddr;
    if (m->a_dreq) dpend = 2 + rng() % 300;
    m->clk = 1; m->eval(); cyc++;
    if (rtake) { rpend = 1 + rng() % 6; raddr = ra; }
    m->p_sel = 0; m->p_we = 0; m->p_rdone = 0;
}
static void idle(int n) { for (int i = 0; i < n; i++) tick(); }
static void wr(int a, uint32_t v, int be = 15) { m->p_sel = 1; m->p_we = 1; m->p_addr = a; m->p_be = be; m->p_wdata = v; tick(); idle(3 + rng() % 3); }
static uint32_t rd(int a) { m->p_raddr = a; m->p_rdone = 1; m->clk = 0; m->eval(); uint32_t v = m->a_rdata; tick(); idle(2 + rng() % 2); return v; }
static int ncmd[256], npio = 0, ndma = 0, ndisc = 0;
int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = argc > 1 ? atoi(argv[1]) : 1, ncmds = argc > 2 ? atoi(argv[2]) : 300;
    rng.seed(seed);
    m = new Veq_top;
    dtype = (uint8_t[]){0x80, 0x20, 0x10}[rng() % 3]; ntoc = 1 + rng() % 2; nsess = 1 + rng() % 2;
    m->rst = 1; idle(4); m->rst = 0; idle(20);
    m->disc_present = 1; idle(40);
    const uint8_t ops[] = {0x00, 0x70, 0x71, 0x11, 0x11, 0x12, 0x13, 0x14, 0x15, 0x20, 0x21, 0x30, 0x30, 0x30, 0x30, 0x40, 0x40, 0x99};
    uint32_t lastfad = 1000;
    for (int k = 0; k < ncmds && bad == 0; k++) {
        // register noise
        for (int j = rng() % 4; j > 0; j--) {
            int a = REGS[rng() % (sizeof REGS / sizeof REGS[0])];
            if (rng() % 2 && a != 0x020 && a != 0x027 && a != 0x006 && a != 0x106) wr(a, rng(), rng() % 4 ? 15 : 1); else rd(a);
        }
        if (rng() % 40 == 0) { wr(0x006, 0x04); idle(5); }                   // software reset
        if (rng() % 30 == 0) { wr(0x021, rng() % 2 ? 3 : rng() & 0xFF); wr(0x027, 0xEF); idle(20); rd(0x027); continue; }
        if (rng() % 50 == 0) { wr(0x027, rng() & 0xFF); idle(20); rd(0x027); continue; }
        uint8_t pk[12] = {0};
        uint8_t op = ops[rng() % sizeof ops]; pk[0] = op;
        bool dma = false;
        switch (op) {
        case 0x11: case 0x12: if (rng() % 2) { pk[2] = 0; pk[4] = 10; } else if (rng() % 2) { pk[2] = 18; pk[4] = 8; } else { pk[2] = rng() % 20; pk[4] = rng() % 12; } break;
        case 0x14: pk[1] = rng() % 3; pk[3] = rng(); pk[4] = rng(); break;
        case 0x15: pk[2] = rng() % 4; break;
        case 0x40: pk[1] = rng() % 3; pk[3] = rng() % 8 ? 0 : 1; pk[4] = rng() % 2 ? (pk[1] ? 14 : 100) : rng() % 120; break;
        case 0x30: {
            pk[1] = (uint8_t[]){0x20, 0x20, 0x10, 0x60, 0x28}[rng() % 5];
            uint32_t fad = rng() % 3 == 0 ? lastfad : rng() % 4 == 0 ? (rng() & 0xFFFFFF) : 150 + rng() % 5000; lastfad = fad + 1;
            pk[2] = fad >> 16; pk[3] = fad >> 8; pk[4] = fad;
            uint32_t n = rng() % 10 == 0 ? 0 : rng() % 8 == 0 ? 60 + rng() % 20 : 1 + rng() % 3;
            pk[9] = n >> 8; pk[10] = n;
            dma = rng() % 2;
            break; }
        default: for (int i = 1; i < 12; i++) if (rng() % 4 == 0) pk[i] = rng();
        }
        ncmd[op]++;
        wr(0x021, dma ? 1 : 0);
        wr(0x027, 0xA0);
        for (int i = 0; i < 6; i++) wr(0x020, pk[2 * i] | (pk[2 * i + 1] << 8));
        uint32_t secs = (pk[9] << 8) | pk[10];
        if (dma && op == 0x30) {
            uint32_t len = rng() % 4 ? secs * (pk[1] & 0x10 ? 2352 : 2048) : (rng() % (secs * 2048 + 64)) & ~31u;
            if (rng() % 8 == 0) len = 0x1F00000 + (rng() & 0xFFFE0);         // long: the transfer ends with the sectors
            wr(0x101, 0x0C000000 | ((rng() & 0x7FFFF) << 5));
            wr(0x102, len); wr(0x103, 1); wr(0x105, 1);
            idle(rng() % 200);
            wr(0x106, 1); ndma++;
        }
        // the protocol: status, the byte count, the words; give up after a while
        for (int t = 0; t < 4000 && bad == 0; t++) {
            uint32_t st = rd(0x027);
            if (st & 0x80) { idle(rng() % 50); if (rng() % 3 == 0) { rd(0x13D); rd(0x13E); } continue; }
            if (st & 0x08) {
                uint32_t ir = rd(0x022), cnt = rd(0x024) | (rd(0x025) << 8);
                int words = cnt / 2; npio++;
                if (rng() % 30 == 0) words = rng() % (words + 1);              // a host that stops early (then a reset or a new command)
                for (int i = 0; i < words; i++) { if (ir & 2) rd(0x020); else wr(0x020, rng() & 0xFFFF); }
                if (words < (int)(cnt / 2)) break;
                continue;
            }
            break;
        }
        ndisc += 0;
    }
    idle(100);
    printf("seed %d: %ld clocks, packets %d CD_READ %d (DMA %d), PIO chunks %d: %s (%ld differences)\n", seed, cyc, ncmds, ncmd[0x30], ndma, npio, bad ? "FAIL" : "PASS", bad);
    return bad ? 1 : 0;
}
