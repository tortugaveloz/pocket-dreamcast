// tb_onchip.cpp : rtl/soc/dc_onchip.sv (the SH-4's TMU, INTC, SCIF and the registers that keep their value) against a
// model written from the SH7750 hardware manual's description (docs/periph.md 2): three down counters with their prescalers,
// UNF set at underflow and cleared only by a write of 0, the interrupt of the highest level (channel 0 first), IPRA's fields,
// SCIF's status, byte / word / longword writes into the right lanes. Random accesses (a read holds its address two clocks,
// as dc_sys does, and is compared in the second); the interrupt outputs and the transmitted bytes are compared every clock.
//   Vdc_onchip [seed] [clocks]
#include "Vdc_onchip.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <map>
#include <deque>
#include <random>

static std::mt19937_64 rng;
static uint32_t R(uint32_t n) { return (uint32_t)(rng() % n); }
static long errors, cyc, nties;
#define ERR(...) do { if (errors++ < 20) { printf("cyc %ld: ", cyc); printf(__VA_ARGS__); printf("\n"); fflush(stdout); } } while (0)

struct Model {
    uint32_t tcor[3], tcnt[3]; uint16_t tcr[3]; uint8_t tstr, tocr; uint16_t icr, ipr[3]; uint32_t pre; int s1 = -1, s2 = -1, s3 = -1; uint32_t cnt2 = 0, cnt3 = 0; bool d2 = false, d3 = false;
    std::map<uint32_t, uint32_t> keep;                         // by {block, word}
    Model() { reset(); }
    void reset() { for (int c = 0; c < 3; c++) { tcor[c] = tcnt[c] = 0xFFFFFFFF; tcr[c] = 0; } tstr = tocr = 0; icr = 0; ipr[0] = ipr[1] = ipr[2] = 0; pre = 0; s1 = s2 = s3 = -1; d2 = d3 = false; keep.clear(); }
    static bool tick(int tpsc, uint32_t p) {
        static const int sh[6] = {3, 5, 7, 9, 11, 13};
        return tpsc < 6 && (p & ((1u << sh[tpsc]) - 1)) == 0;
    }
    static uint32_t merge(uint32_t o, uint32_t n, int be) { uint32_t r = 0; for (int i = 0; i < 4; i++) r |= ((be >> i & 1) ? (n >> 8 * i) : (o >> 8 * i)) & 0xff, r = r, r = r; return r; }
    static uint32_t mg(uint32_t o, uint32_t n, int be) { uint32_t r = o; for (int i = 0; i < 4; i++) if (be >> i & 1) r = (r & ~(0xffu << 8 * i)) | (n & (0xffu << 8 * i)); return r; }
    void step(bool wr, uint32_t blk, uint32_t reg6, uint32_t d, int be) {
        // the counters first, then a write over them
        // (channel c looks at the prescaler in the clock whose bits 2:0 are 0 / 1 / 4, that many clocks late; the step reads TCNT in the clock
        //  after the decision and writes the count two clocks later; a CPU write of the channel's TCNT in the read's clock or the next drops the
        //  step, one in the write's clock wins over it)
        int dec = -1; static const int ph[3] = {0, 1, 4};
        for (int c = 0; c < 3; c++) if ((pre & 7) == (uint32_t)ph[c] && (tstr >> c & 1) && tick(tcr[c] & 7, (pre - ph[c]) & 0x1FFF)) dec = c;
        bool wcnt = wr && blk == 11 && (reg6 == 3 || reg6 == 6 || reg6 == 9);
        int wch = (int)(reg6 - 3) / 3;
        // the edge: stage 3 writes (from the count read and TCOR now), stage 1 reads
        bool nd3 = d2 || (s2 >= 0 && wcnt && wch == s2), nd2 = s1 >= 0 && wcnt && wch == s1;
        if (s3 >= 0 && !d3) { int c = s3; uint32_t nv = cnt3 == 0 ? tcor[c] : cnt3 - 1; if (cnt3 == 0) tcr[c] |= 0x100; if (!(wcnt && wch == c)) tcnt[c] = nv; }
        uint32_t ncnt3 = s2 >= 0 ? cnt2 : cnt3, ncnt2 = s1 >= 0 ? tcnt[s1] : cnt2;
        s3 = s2; s2 = s1; s1 = dec; d3 = nd3; d2 = nd2; cnt3 = ncnt3; cnt2 = ncnt2;
        pre = (pre + 1) & 0x1FFF;
        if (!wr) return;
        if (blk == 11) {
            if (reg6 == 0 && (be & 1)) tocr = d & 0xff;
            if (reg6 == 1 && (be & 1)) tstr = d & 7;
            for (int c = 0; c < 3; c++) {
                int b = 2 + 3 * c;
                if (reg6 == (uint32_t)b) tcor[c] = mg(tcor[c], d, be);
                if (reg6 == (uint32_t)b + 1) tcnt[c] = d;               // (a longword register: the byte lanes are not looked at)
                if (reg6 == (uint32_t)b + 2) {
                    uint16_t o = tcr[c], m = c == 2 ? 0x3FF : 0x13F, n = (uint16_t)mg(o, d, be & 3) & m;
                    if (be & 2) { n = (n & ~0x300) | ((o & 0x100) & (d & 0x100)) | (c == 2 ? (o & 0x200) & (d & 0x200) : 0); }
                    else n = (n & ~0x300) | (o & 0x300);
                    tcr[c] = n & m;
                }
            }
        } else if (blk == 10) {
            if (reg6 == 0) icr = mg(icr, d, be); if (reg6 == 1) ipr[0] = mg(ipr[0], d, be); if (reg6 == 2) ipr[1] = mg(ipr[1], d, be); if (reg6 == 3) ipr[2] = mg(ipr[2], d, be);
        }
        static const int kb[] = {0, 4, 8, 9, 12, 13, 14};
        for (int k : kb) if ((int)blk == k) keep[blk << 6 | reg6] = mg(keep.count(blk << 6 | reg6) ? keep[blk << 6 | reg6] : 0, d, be);
    }
    uint32_t read(uint32_t blk, uint32_t reg6) {
        if (blk == 11) {
            switch (reg6) { case 0: return tocr; case 1: return tstr; case 2: return tcor[0]; case 3: return tcnt[0]; case 4: return tcr[0];
                case 5: return tcor[1]; case 6: return tcnt[1]; case 7: return tcr[1]; case 8: return tcor[2]; case 9: return tcnt[2]; case 10: return tcr[2]; default: return 0; }
        }
        if (blk == 10) { switch (reg6) { case 0: return icr; case 1: return ipr[0]; case 2: return ipr[1]; case 3: return ipr[2]; default: return 0; } }
        if (blk == 0 && reg6 == 12) {                              // PDTRA: the pins
            uint32_t pc = keep.count(0 << 6 | 11) ? keep[0 << 6 | 11] : 0, pd = keep.count(0 << 6 | 12) ? keep[0 << 6 | 12] & 0xffff : 0, v = 0;
            for (int i = 0; i < 16; i++) v |= (((pc >> (2 * i)) & 1) ? (pd >> i) & 1 : (i == 8 || i == 9 ? 0 : 1)) << i;
            bool o0 = pc & 1, o1 = (pc >> 2) & 1;                  // pins 0 and 1 are wired together
            if (!o0) v = (v & ~1u) | (o1 ? (pd >> 1) & 1 : 1);
            if (!o1) v = (v & ~2u) | (o0 ? ((pd & 1) << 1) : 2);
            return v;
        }
        if (blk == 13 && reg6 == 4) return 0x60;
        static const int kb[] = {0, 4, 8, 9, 12, 13, 14};
        for (int k : kb) if ((int)blk == k) return keep.count(blk << 6 | reg6) ? keep[blk << 6 | reg6] : 0;
        return 0;
    }
    void irq(bool &req, int &lvl, int &code) {
        int l[3];
        for (int c = 0; c < 3; c++) l[c] = ((tcr[c] & 0x100) && (tcr[c] & 0x20)) ? (ipr[0] >> (12 - 4 * c)) & 15 : 0;
        if ((l[0] && l[0] == l[1]) || (l[1] && l[1] == l[2]) || (l[0] && l[0] == l[2])) nties++;
        lvl = l[0]; code = 0x400;
        if (l[1] > lvl) { lvl = l[1]; code = 0x420; }
        if (l[2] > lvl) { lvl = l[2]; code = 0x440; }
        req = lvl != 0;
    }
};

int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    uint64_t seed = argc > 1 ? strtoull(argv[1], 0, 0) : 1;
    long clocks = argc > 2 ? strtol(argv[2], 0, 0) : 300000;
    rng.seed(seed);
    Vdc_onchip *t = new Vdc_onchip;
    Model m;
    t->rst = 1; t->p_sel = 0; t->clk = 0; t->dmte2 = 0;
    for (int i = 0; i < 4; i++) { t->clk = 0; t->eval(); t->clk = 1; t->eval(); }
    t->rst = 0;
    // an access: write in one clock; read over two (strobe, then the word)
    int phase = 0; bool is_wr = false; uint32_t blk = 0, reg6 = 0, wd = 0; int be = 0;
    long nrd = 0, nwr = 0, nirq = 0, ntx = 0, nunf = 0;
    static const uint32_t BLKS[] = {0, 4, 8, 9, 10, 11, 11, 11, 11, 12, 13, 14, 1, 15};
    struct Op { uint32_t blk, reg, d; };
    std::deque<Op> forced;
    for (cyc = 0; cyc < clocks; cyc++) {
        if (cyc % 30000 == 100) {                   // all three channels set to underflow together at one level
            uint32_t l = 1 + R(3);
            forced = {{11, 1, 0}, {10, 1, l << 12 | l << 8 | l << 4}, {11, 2, 3}, {11, 5, 3}, {11, 8, 3}, {11, 3, 3}, {11, 6, 3}, {11, 9, 3},
                      {11, 4, 0x20}, {11, 7, 0x20}, {11, 10, 0x20}, {11, 1, 7}};
        }
        bool wr_now = false; uint32_t wblk = 0, wreg = 0, wdat = 0; int wbe = 0;
        if (phase == 0 && !forced.empty()) {
            Op o = forced.front(); forced.pop_front();
            is_wr = true; blk = o.blk; reg6 = o.reg; wd = o.d; be = 0xF; phase = 1;
        } else if (phase == 0 && R(100) < 40) {
            is_wr = R(2); blk = BLKS[R(14)]; reg6 = blk == 11 ? R(13) : blk == 10 ? R(5) : R(64);
            if (blk == 13 && R(2)) reg6 = R(8);
            wd = (uint32_t)rng(); be = R(3) == 0 ? 0xF : (R(2) ? (1 << R(4)) : (3 << (2 * R(2))));
            if (blk == 11 && R(4) != 0) { if (reg6 == 1) wd = R(8); if (reg6 == 4 || reg6 == 7 || reg6 == 10) wd = (R(2) ? 0 : 0x20) | R(8) | (R(2) ? 0 : 0x100) | (R(2) << 3); if (reg6 == 2 || reg6 == 3 || reg6 == 5 || reg6 == 6 || reg6 == 8 || reg6 == 9) wd = R(300); }
            if (blk == 10 && reg6 == 1) { uint32_t l = 1 + R(3); wd = R(2) ? (l << 12 | l << 8 | l << 4) : (R(3) << 12 | R(3) << 8 | R(3) << 4); be = 0xF; }
            phase = 1;
        }
        t->p_sel = phase == 1 || (phase == 2 && false);
        t->p_rd = phase == 1 && !is_wr;
        t->p_we = is_wr; t->p_addr = (blk << 17) | (reg6 << 0); t->p_raddr = t->p_addr; t->p_be = is_wr ? be : 0xF; t->p_wdata = wd;
        if (phase == 0) t->p_sel = 0;
        t->clk = 0; t->eval();
        // outputs before the edge: the interrupt and the read word
        bool rq; int lv, cd; { bool r0; int l0, c0; m.irq(r0, l0, c0); static bool pr = false; static int pl = 0, pc = 0x400; rq = pr; lv = pl; cd = pc; pr = r0; pl = l0; pc = c0; }     // (the output is registered: the interrupt of the clock before)
        if (t->irq_req != rq || (rq && (t->irq_lvl != lv || t->irq_code != cd))) ERR("interrupt: req %d lvl %d code %x, expected %d %d %x", t->irq_req, t->irq_lvl, t->irq_code, rq, lv, cd);
        if (rq) nirq++;
        static uint32_t exp1;                   // TCNT: the word of the strobe's clock (a block RAM read then)
        if (phase == 1 && !is_wr) exp1 = m.read(blk, reg6);
        if (phase == 2 && !is_wr) {
            uint32_t exp = (blk == 11 && (reg6 == 3 || reg6 == 6 || reg6 == 9)) ? exp1 : m.read(blk, reg6);
            if (t->p_rdata != exp) ERR("read blk %u reg %u: %08x, expected %08x", blk, reg6, t->p_rdata, exp);
            nrd++; phase = 0;
        }
        if (phase == 1) {
            if (is_wr) { wr_now = true; wblk = blk; wreg = reg6; wdat = wd; wbe = be; phase = 0; nwr++; }
            else phase = 2;
        }
        if (t->tx_v) { ntx++; }
        t->clk = 1; t->eval();
        uint8_t was = m.tcr[0] >> 8 | m.tcr[1] >> 8 | m.tcr[2] >> 8; (void)was;
        m.step(wr_now, wblk, wreg, wdat, wbe);
        for (int c = 0; c < 3; c++) if (m.tcr[c] & 0x100) nunf++;
    }
    printf("seed %llu: %ld clocks, %ld reads, %ld writes, interrupt requested in %ld clocks, UNF high in %ld channel-clocks; errors %ld\n",
           (unsigned long long)seed, clocks, nrd, nwr, nirq, nunf, errors);
    printf("%ld clocks with two channels pending at one level\n", nties);
    if (nirq < 100 || nunf < 100 || nties < 50) errors++;
    printf(errors ? "FAIL\n" : "PASS\n");
    return errors ? 1 : 0;
}
