// tb_dsp.cpp : rtl/aica/aica_dsp.sv against sim/aica/aica_dsp_model.h.
//   Vaica_dsp <seed> [samples=2000]   random programs, sends, memory and bus writes; every step's registers, every
//                                     memory operation and every sample's memories must equal the model's
//   Vaica_dsp directed                a program with the expected values written by hand from the notes
#include "Vaica_dsp.h"
#include "Vaica_dsp___024root.h"
#include "aica_dsp_model.h"
#include <cstdio>
#include <cstdlib>

static uint64_t rs = 1;
static uint32_t rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)(rs >> 16); }
static unsigned rn(unsigned n) { return rnd() % n; }

static Vaica_dsp *top;
static Vaica_dsp___024root *R;
static DspModel m;
static std::vector<uint16_t> ram(1 << 20, 0);
static uint64_t nclk = 0, nops = 0, nsamp = 0;
static bool bad = false, passes = false;
static int32_t bus[16];
static int lat = -1, maxlat = 2;
static size_t opi = 0;
static unsigned efa_prev = 0, idle = 0;
static bool spurious = false;

static void fail(const char *what, long long a = 0, long long b = 0) {
    if (!bad) fprintf(stderr, "DIFFERENCE at clock %llu (sample %llu, step %u phase %u): %s (%llx, model %llx)\n",
                      (unsigned long long)nclk, (unsigned long long)nsamp, R->aica_dsp__DOT__step, R->aica_dsp__DOT__ph, what, a, b);
    bad = true;
}
#define CMP(what, a, b) do { if ((long long)(a) != (long long)(b)) fail(what, (long long)(a), (long long)(b)); } while (0)

// one clock. The inputs (tick, bus write, send) are set by the caller
static void cyc() {
    top->mem_ack = 0; top->mem_rdata = (uint16_t)rnd();
    top->ef_addr = nclk & 15;
    top->eval();
    bool run = top->run, prog = run && R->aica_dsp__DOT__step < 128;
    if (prog && R->aica_dsp__DOT__ph == 0) m.fetch(R->aica_dsp__DOT__step);
    if (prog && R->aica_dsp__DOT__ph == 1) m.exec();
    if (idle >= 2) CMP("effect output port", top->ef_data, (uint16_t)m.efreg[efa_prev]);
    if (top->rst) ;                                               // nothing is asked or answered in reset
    else if (top->mem_req) {
        if (lat < 0) lat = rn(maxlat + 1);
        if (lat == 0) {
            unsigned a = top->mem_addr;
            top->mem_ack = 1; top->mem_rdata = ram[a];
            if (opi >= m.ops.size()) fail("a memory operation the model does not do");
            else {
                const DspMemOp &o = m.ops[opi++];
                CMP("memory operation's direction", top->mem_we, o.wr);
                CMP("memory operation's address", a, o.addr);
                if (o.wr) { CMP("memory operation's data", top->mem_wdata, o.data); ram[a] = top->mem_wdata; }
            }
            nops++;
        }
        lat--;
    } else if (spurious && rn(16) == 0) top->mem_ack = 1;         // an answer nobody asked for
    top->eval();
    bool fin = R->aica_dsp__DOT__fin;
    bool wr = top->dsp_we; unsigned wa = top->addr << 2, wb = top->be; uint16_t wd = top->wdata;
    efa_prev = top->ef_addr; idle = run ? 0 : idle + 1;
    top->clk = 1; top->eval(); top->clk = 0; top->eval(); nclk++;
    if (wr) m.write(wa, wb, wd);
    if (fin) {
        if (opi + 1 < m.ops.size() || opi > m.ops.size()) fail("a memory operation of the model not done");     // (this step's own may still be on its way)
        CMP("accumulator", R->aica_dsp__DOT__acc, m.acc & 0x3ffffff);
        CMP("Y register", R->aica_dsp__DOT__yreg, (m.yreg >> 4) & 0xfffff);
        CMP("fraction register", R->aica_dsp__DOT__frc, m.frc);
        CMP("address register", R->aica_dsp__DOT__adrs, m.adrs);
        // (the word read by this step may come after its end: it is checked as the word seen, one step on)
        CMP("memory word seen", R->aica_dsp__DOT__mv, m.mv);
        CMP("NOFL history", R->aica_dsp__DOT__nf1 | R->aica_dsp__DOT__nf2 << 1, (int)m.nf1 | (int)m.nf2 << 1);
    }
    if (m.ops.size() > 4096 && opi == m.ops.size()) { m.ops.clear(); opi = 0; }
}

// the sample's clock: the memories of the sample done, the sends summed, then the model's turn
static void tick_clock() {
    top->eval();
    if (top->run) fail("the sample's steps were not over at the next sample");
    unsigned rp = R->aica_dsp__DOT__rp;
    for (int i = 0; i < 128; i++) CMP("work memory", R->aica_dsp__DOT__u_temp__DOT__m[i], m.temp[i] & 0xffffff);
    for (int i = 0; i < 32; i++) CMP("input register", R->aica_dsp__DOT__u_mems__DOT__m[i], m.mems[i] & 0xffffff);
    for (int i = 0; i < 16; i++) CMP("effect output", R->aica_dsp__DOT__u_ef__DOT__m[i], (uint16_t)m.efreg[i]);
    for (int i = 0; i < 16; i++) CMP("sends summed", R->aica_dsp__DOT__u_mix__DOT__m[(rp ^ 1) * 16 + i], bus[i] & 0xfffff);
    for (int i = 0; i < 16; i++) CMP("sends read, cleared", R->aica_dsp__DOT__u_mix__DOT__m[rp * 16 + i], 0);
    if (passes) m.end_sample(bus); else memcpy(m.mixs, bus, sizeof bus);
    CMP("ring count", R->aica_dsp__DOT__mdec, m.mdec);
    memset(bus, 0, sizeof bus);
    passes = true; nsamp++;
    top->tick = 1; cyc(); top->tick = 0;
}

static void bus_write(unsigned a, unsigned be, uint16_t d) {
    top->dsp_we = 1; top->addr = a >> 2; top->be = be; top->wdata = d; cyc(); top->dsp_we = 0;
}
static void reset() {
    top->clk = 0; top->tick = 0; top->dsp_we = 0; top->mix_we = 0; top->rst = 1;
    cyc(); cyc(); top->rst = 0; m.reset();
}

// ---------------------------------------------------------------- random
static int nomem;
static uint64_t rand_ins() {
    uint64_t w = (uint64_t)rnd() << 32 | rnd();
    if ((int)rn(100) < nomem) w &= ~(3ull << 29);
    return w;
}
static void rand_write() {
    unsigned k = rn(100), a;
    if (k < 50) a = 0x3400 + 4 * rn(512);
    else if (k < 70) a = 0x3000 + 4 * rn(128);
    else if (k < 85) a = 0x3200 + 4 * rn(64);
    else a = 0x3000 + 4 * rn(0x1400);                           // anywhere from 0x3000 to 0x7fff
    if (rn(4) == 0) {                                           // at what the step being done is using
        unsigned st = R->aica_dsp__DOT__step & 127, k2 = rn(3);
        a = k2 == 0 ? 0x3400 + 16 * st + 4 * rn(4) : k2 == 1 ? 0x3000 + 4 * st : 0x3200 + 4 * ((R->aica_dsp__DOT__il >> 9) & 63);
        k = k2 == 0 ? 0 : 99;
    }
    top->dsp_we = 1; top->addr = a >> 2; top->be = rn(8) ? 3 : rn(4); top->wdata = (uint16_t)rnd();
    if (k < 50 && (a & 0xc) == 8 && (int)rn(100) < nomem) top->wdata &= ~0x6000;   // the program keeps its share of memory steps
}
static int random_run(unsigned seed, unsigned samples) {
    rs = 0x9e3779b97f4a7c15ull * (seed + 1); for (int i = 0; i < 8; i++) rnd();
    for (auto &w : ram) w = (uint16_t)rnd();
    m.ram = ram;
    static const int lats[] = {0, 1, 4, 11, 15, 22}, nomems[] = {0, 50, 90};
    maxlat = lats[rn(6)]; nomem = nomems[rn(3)]; spurious = true;
    // registers full of anything before the reset
    top->eval();
    R->aica_dsp__DOT__acc = rnd() & 0x3ffffff; R->aica_dsp__DOT__yreg = rnd() & 0xfffff; R->aica_dsp__DOT__frc = rnd() & 0x1fff;
    R->aica_dsp__DOT__adrs = rnd() & 0xfff; R->aica_dsp__DOT__m0 = rnd(); R->aica_dsp__DOT__mv = rnd(); R->aica_dsp__DOT__nf1 = rnd();
    R->aica_dsp__DOT__nf2 = rnd(); R->aica_dsp__DOT__mdec = rnd(); R->aica_dsp__DOT__rp = rnd(); R->aica_dsp__DOT__run = rnd();
    R->aica_dsp__DOT__step = rnd(); R->aica_dsp__DOT__ph = rnd(); R->aica_dsp__DOT__rq_v = rnd();
    reset();
    top->rbl = m.rbl = rn(4); top->rbp = m.rbp = rn(1024);
    for (unsigned i = 0; i < 128; i++) {
        uint64_t w = rand_ins();
        for (unsigned k = 0; k < 4; k++) bus_write(0x3400 + 16 * i + 4 * k, 3, (uint16_t)(w >> (48 - 16 * k)));
        bus_write(0x3000 + 4 * i, 3, (uint16_t)rnd());
        if (i < 64) bus_write(0x3200 + 4 * i, 3, (uint16_t)rnd());
    }
    for (unsigned s = 0; s < samples && !bad; s++) {
        tick_clock();
        unsigned len = 2266 + rn(2), gapmax = 3 + rn(4) * rn(60), mixst = 0, gap = 2 + rn(gapmax);
        uint32_t mask = rn(3) ? 0x1fffff : (1u << rn(22)) - 1;
        for (unsigned c = 0; c < len && !bad; c++) {
            top->dsp_we = 0; top->addr = rnd() & 0x1fff; top->be = rnd() & 3; top->wdata = (uint16_t)rnd();
            if (rn(400) == 0) rand_write();
            if (!top->run && idle >= 2 && rn(2000) == 0) { top->rbl = m.rbl = rn(4); top->rbp = m.rbp = rn(1024); }
            // a send: its bus one clock, the value and the strobe the next
            top->mix_we = 0; top->mix_val = rnd() & 0x1fffff;
            if (mixst == 1) {
                int32_t v = DspModel::sx(rnd() & mask, 21);
                top->mix_we = 1; top->mix_val = v & 0x1fffff; DspModel::send(bus, top->mix_sel, v);
                mixst = 0; gap = 2 + rn(gapmax);
            } else if (c > 1 && c + 4 < len && --gap == 0) { top->mix_sel = rn(16); mixst = 1; }
            else if (mixst == 0 && gap > 1) top->mix_sel = rn(16);
            cyc();
        }
        top->mix_we = 0; top->dsp_we = 0;
    }
    if (bad) { printf("seed %u: DIFFERENCE\n", seed); return 1; }
    printf("seed %u: equal, %llu samples, %llu memory operations, answers within %d clocks\n", seed, (unsigned long long)nsamp,
           (unsigned long long)nops, maxlat);
    return 0;
}

// ---------------------------------------------------------------- directed
struct I {
    unsigned TRA = 0, TWT = 0, TWA = 0, XSEL = 0, YSEL = 1, IRA = 0, IWT = 0, IWA = 0, TABLE = 0, MWT = 0, MRD = 0, EWT = 0, EWA = 0,
             ADRL = 0, FRCL = 0, SHFT = 0, YRL = 0, NEGB = 0, ZERO = 0, BSEL = 0, NOFL = 0, MASA = 0, ADREB = 0, NXADR = 0;
};
static void put(unsigned n, const I &i) {                        // the notes' table of the instruction word
    uint64_t w = (uint64_t)i.TRA << 57 | (uint64_t)i.TWT << 56 | (uint64_t)i.TWA << 49 | (uint64_t)i.XSEL << 47 | (uint64_t)i.YSEL << 45
               | (uint64_t)i.IRA << 39 | (uint64_t)i.IWT << 38 | (uint64_t)i.IWA << 33 | (uint64_t)i.TABLE << 31 | (uint64_t)i.MWT << 30
               | (uint64_t)i.MRD << 29 | (uint64_t)i.EWT << 28 | (uint64_t)i.EWA << 24 | (uint64_t)i.ADRL << 23 | (uint64_t)i.FRCL << 22
               | (uint64_t)i.SHFT << 20 | (uint64_t)i.YRL << 19 | (uint64_t)i.NEGB << 18 | (uint64_t)i.ZERO << 17 | (uint64_t)i.BSEL << 16
               | (uint64_t)i.NOFL << 15 | (uint64_t)i.MASA << 9 | (uint64_t)i.ADREB << 8 | (uint64_t)i.NXADR << 7;
    for (unsigned k = 0; k < 4; k++) bus_write(0x3400 + 16 * n + 4 * k, 3, (uint16_t)(w >> (48 - 16 * k)));
}
static int nfail = 0;
static void expect(const char *what, long long rtl, long long model, long long want) {
    if (rtl != want || model != want) { printf("  FAIL %s: RTL %llx, model %llx, expected %llx\n", what, rtl, model, want); nfail++; }
}
static void sample(unsigned len = 2267) {
    tick_clock();
    for (unsigned c = 0; c < len; c++) cyc();
}
static void send(unsigned sel, int32_t v) {
    top->mix_sel = sel; cyc(); top->mix_we = 1; top->mix_val = v & 0x1fffff; cyc(); top->mix_we = 0;
    DspModel::send(bus, sel, v); cyc();
}
#define MEMS(i) R->aica_dsp__DOT__u_mems__DOT__m[i], m.mems[i] & 0xffffff
#define TEMP(i) R->aica_dsp__DOT__u_temp__DOT__m[i], m.temp[i] & 0xffffff
#define EF(i)   R->aica_dsp__DOT__u_ef__DOT__m[i], (uint16_t)m.efreg[i]
#define RAM(a)  ram[a], m.ram[a]
static int directed() {
    maxlat = 2; spurious = false;
    reset();
    top->rbl = m.rbl = 0; top->rbp = m.rbp = 1;                  // a ring of 8K words at byte 0x800 (word 0x400)
    ram[0x405] = m.ram[0x405] = 0x1234;
    const uint16_t M1 = 0x8000;                                  // the coefficient -4096: times -1 exactly
    bus_write(0x3200, 3, 5); bus_write(0x3204, 3, 9); bus_write(0x3208, 3, 10); bus_write(0x320c, 3, 0x10);
    bus_write(0x3210, 3, 0x20); bus_write(0x3214, 3, 0x21); bus_write(0x3218, 3, 0x22);
    bus_write(0x3000 + 4 * 32, 3, M1); bus_write(0x3000 + 4 * 40, 3, 0x0008); bus_write(0x3000 + 4 * 41, 3, 0x0040);
    bus_write(0x3000 + 4 * 4, 3, M1); bus_write(0x3000 + 4 * 12, 3, M1); bus_write(0x3000 + 4 * 30, 3, M1);
    I i;
    // a word read with NOFL reaches an input register two steps later, not one
    i = I(); i.ZERO = 1; i.NOFL = 1; put(0, i);
    i = I(); i.ZERO = 1; i.MRD = 1; i.TABLE = 1; i.MASA = 0; i.NOFL = 1; put(1, i);
    i = I(); i.ZERO = 1; i.IWT = 1; i.IWA = 9; put(2, i);        // one step later: the word before (0), eight places up
    i = I(); i.ZERO = 1; i.IWT = 1; i.IWA = 3; put(3, i);        // two steps later: 0x1234 eight places up
    i = I(); i.ZERO = 1; i.IRA = 3; i.XSEL = 1; i.IWT = 1; i.IWA = 14; put(4, i);   // acc = -0x123400; three steps later the
                                                                 // same word, as the float it is not (NOFL of step 2)
    i = I(); i.BSEL = 1; i.NEGB = 1; put(5, i);                  // acc = +0x123400 (coefficient 0)
    i = I(); i.BSEL = 1; i.EWT = 1; i.EWA = 2; i.MWT = 1; i.TABLE = 1; i.MASA = 1; i.NOFL = 1; put(6, i);
    i = I(); i.BSEL = 1; i.MWT = 1; i.TABLE = 1; i.MASA = 2; i.TWT = 1; i.TWA = 7; put(7, i);     // as a float; and kept
    i = I(); i.BSEL = 1; put(8, i);
    i = I(); i.BSEL = 1; i.MRD = 1; i.TABLE = 1; i.MASA = 2; put(9, i);                           // the float back
    i = I(); i.BSEL = 1; put(10, i);
    i = I(); i.BSEL = 1; i.IWT = 1; i.IWA = 4; put(11, i);
    i = I(); i.ZERO = 1; i.IRA = 4; i.XSEL = 1; put(12, i);      // acc = -0x123400
    i = I(); i.BSEL = 1; i.EWT = 1; i.EWA = 5; put(13, i);       // the negative value, eight places down
    i = I(); i.BSEL = 1; i.SHFT = 1; i.EWT = 1; i.EWA = 6; put(14, i);                            // and doubled
    // doubling through the work memory until it does not fit: stopped with SHFT 1, cut with SHFT 2
    i = I(); i.TRA = 7; put(15, i);                              // acc = 0x123400
    i = I(); i.BSEL = 1; i.SHFT = 1; i.TWT = 1; i.TWA = 8; put(16, i);
    i = I(); i.TRA = 8; put(17, i);                              // acc = 0x246800
    i = I(); i.BSEL = 1; i.SHFT = 1; i.TWT = 1; i.TWA = 9; put(18, i);
    i = I(); i.TRA = 9; put(19, i);                              // acc = 0x48d000
    i = I(); i.BSEL = 1; i.SHFT = 1; i.EWT = 1; i.EWA = 7; put(20, i);                            // 0x91a000: stopped
    i = I(); i.BSEL = 1; i.SHFT = 2; i.EWT = 1; i.EWA = 8; put(21, i);                            // cut
    i = I(); i.BSEL = 1; i.SHFT = 3; i.EWT = 1; i.EWA = 9; put(22, i);                            // not doubled
    // the ring: a write without TABLE moves one word down each sample
    i = I(); i.BSEL = 1; i.MWT = 1; i.MASA = 3; i.NOFL = 1; put(23, i);
    // a send of the sample before: bus 3, stopped at 20 bits, four places up, times -1
    i = I(); i.ZERO = 1; i.IRA = 0x23; i.XSEL = 1; put(30, i);
    i = I(); i.BSEL = 1; i.EWT = 1; i.EWA = 10; put(31, i);
    // the sends of the sample before stopped at 0x7ffff; and bus 4 at -0x80000
    i = I(); i.ZERO = 1; i.IRA = 0x24; i.XSEL = 1; put(32, i);
    i = I(); i.BSEL = 1; i.EWT = 1; i.EWA = 11; put(33, i);
    // floats of small values: below 0x800 there is no hidden bit (exponent 12), 0 comes back 0
    i = I(); i.ZERO = 1; i.IRA = 3; i.XSEL = 1; put(40, i);                                       // acc = 0x123
    i = I(); i.ZERO = 1; i.IRA = 3; i.XSEL = 1; i.MWT = 1; i.TABLE = 1; i.MASA = 4; put(41, i);   // acc = 0x91a; 0x123 written
    i = I(); i.ZERO = 1; i.MWT = 1; i.TABLE = 1; i.MASA = 5; put(42, i);                          // acc = 0; 0x91a written
    i = I(); i.ZERO = 1; i.MWT = 1; i.TABLE = 1; i.MASA = 6; put(43, i);                          // 0 written
    i = I(); i.ZERO = 1; i.MRD = 1; i.TABLE = 1; i.MASA = 4; put(44, i);
    i = I(); i.ZERO = 1; i.MRD = 1; i.TABLE = 1; i.MASA = 5; put(45, i);
    i = I(); i.ZERO = 1; i.MRD = 1; i.TABLE = 1; i.MASA = 6; i.IWT = 1; i.IWA = 12; put(46, i);
    i = I(); i.ZERO = 1; i.IWT = 1; i.IWA = 13; put(47, i);
    i = I(); i.ZERO = 1; i.IWT = 1; i.IWA = 15; put(48, i);
    // the Y register's two slices, the address register with +1, the fraction register
    i = I(); i.ZERO = 1; i.IRA = 3; i.YRL = 1; put(50, i);                                        // Y register = 0x123400
    i = I(); i.ZERO = 1; i.IRA = 3; i.XSEL = 1; i.YSEL = 2; put(51, i);                           // times 0x246, 12 places down
    i = I(); i.ZERO = 1; i.IRA = 3; i.XSEL = 1; i.YSEL = 3; i.EWT = 1; i.EWA = 12; put(52, i);    // times 0x340
    i = I(); i.BSEL = 1; i.EWT = 1; i.EWA = 13; put(53, i);
    i = I(); i.BSEL = 1; i.ADRL = 1; put(54, i);                                                  // address register = 0x03b
    i = I(); i.BSEL = 1; i.MWT = 1; i.TABLE = 1; i.MASA = 4; i.ADREB = 1; i.NXADR = 1; i.NOFL = 1; put(55, i);
    i = I(); i.BSEL = 1; i.FRCL = 1; put(56, i);                                                  // fraction register = 0x076
    i = I(); i.ZERO = 1; i.IRA = 3; i.XSEL = 1; i.YSEL = 0; put(57, i);
    i = I(); i.BSEL = 1; i.EWT = 1; i.EWA = 14; put(58, i);
    send(3, 0x40000); send(3, 0x30000);
    sample();
    expect("one step after the read: the word before", MEMS(9), 0);
    expect("two steps after the read: the word, eight places up", MEMS(3), 0x123400);
    expect("three steps after, with NOFL off two steps before: the word as a float", MEMS(14), 0x146800);
    expect("effect output: 24 bits to 16", EF(2), 0x1234);
    expect("memory write with NOFL", RAM(0x409), 0x1234);
    expect("memory write as a float (exponent 2, mantissa 0x11a)", RAM(0x40a), 0x111a);
    expect("the float read back", MEMS(4), 0x123400);
    expect("work memory write", TEMP(7), 0x123400);
    expect("work memory write, doubled", TEMP(8), 0x246800);
    expect("negative effect output", EF(5), 0xedcc);
    expect("SHFT 1 doubles", EF(6), 0xdb98);
    expect("SHFT 1 stops at the 24 bits' end", EF(7), 0x7fff);
    expect("SHFT 2 cuts", EF(8), 0x91a0);
    expect("SHFT 3 neither doubles nor stops", EF(9), 0x48d0);
    expect("ring write, first sample (word 0x400 + 0x10)", RAM(0x410), 0x48d0);
    expect("a bus with 0x70000", EF(10), 0x9000);                // -(0x70000 << 4) >> 8
    expect("float of 0x123: exponent 12, no hidden bit", RAM(0x420), 0x6123);
    expect("float of 0x91a: exponent 11, hidden bit", RAM(0x421), 0x591a);
    expect("float of 0", RAM(0x422), 0x6000);
    expect("0x123 back", MEMS(12), 0x123);
    expect("0x91a back", MEMS(13), 0x91a);
    expect("Y register bits 23-11 as the multiplier", EF(12), 0x0296);
    expect("Y register bits 15-4 as the multiplier", EF(13), 0x03b2);
    expect("address register and +1 in a memory address", RAM(0x45c), 0x03b2);
    expect("fraction register as the multiplier", EF(14), 0x0086);
    send(3, 0x40000); send(3, 0x30000); send(3, 0x20000); send(4, -0x80000); send(4, -1);
    ram[0x40f] = m.ram[0x40f] = 0;
    sample();
    expect("0 back as 0", MEMS(15), 0);
    expect("ring write, second sample: one word down", RAM(0x40f), 0x48d0);
    expect("the work memory's ring: this sample's 7 is one place down", TEMP(6), 0x123400);
    expect("and its 8 is where the last one's 7 was", TEMP(7), 0x246800);
    expect("a bus stopped at 0x7ffff", EF(10), 0x8000);          // -(0x7ffff0) = 0x800010 in 24 bits
    expect("a bus stopped at -0x80000", EF(11), 0x7fff);         // -(-0x800000) is 0x800000 in 26 bits: stopped
    if (bad) nfail++;
    if (nfail) { printf("DIRECTED FAIL\n"); return 1; }
    printf("directed pass: %llu clocks, %llu samples, %llu memory operations\n", (unsigned long long)nclk, (unsigned long long)nsamp,
           (unsigned long long)nops);
    return 0;
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    top = new Vaica_dsp; R = top->rootp;
    memset(bus, 0, sizeof bus);
    if (argc > 1 && !strcmp(argv[1], "directed")) return directed();
    return random_run(argc > 1 ? atoi(argv[1]) : 1, argc > 2 ? atoi(argv[2]) : 2000);
}
