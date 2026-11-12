// tb_mix.cpp : rtl/aica/aica_mix.sv against sim/aica/aica_mix_model.h.
//   Vaica_mix <seed> [mixes=5000]   random levels, pans, effect outputs, CD samples and bus writes at any clock; both
//                                   sums must equal the model's from 40 clocks after a mix starts until the next
//   Vaica_mix directed              sums with the expected values written by hand from the notes
// The model gives what a term adds to a side; the bench gives it what the mixer is said to see (docs/aica.md 6.3):
// the term's level and effect output as they are in the clock of its address, the CD's sample and MONO a clock later.
#include "Vaica_mix.h"
#include "Vaica_mix___024root.h"
#include "aica_mix_model.h"
#include <cstdio>
#include <cstdlib>

static uint64_t rs = 1;
static uint32_t rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)(rs >> 16); }
static unsigned rn(unsigned n) { return rnd() % n; }

static Vaica_mix *top;
static Vaica_mix___024root *R;
static MixModel m;
static int16_t ef[16];                              // the DSP's effect outputs, kept here
static uint64_t nclk = 0, nmix = 0, nwr = 0, ncmp = 0;
static bool bad = false;
static long since = -1;                             // clocks since the DSP's run fell (that clock is 0)
static bool prev_run = false;
static int32_t done_l = 0, done_r = 0;              // the last whole mix
static int32_t cur_l = 0, cur_r = 0;                // the one being made
static struct { bool v; unsigned i, side; uint16_t w; int16_t val; } cap;

static void fail(const char *what, long long a = 0, long long b = 0) {
    if (!bad) fprintf(stderr, "DIFFERENCE at clock %llu (mix %llu, its clock %ld): %s (%llx, model %llx)\n",
                      (unsigned long long)nclk, (unsigned long long)nmix, since, what, a, b);
    bad = true;
}
static int32_t sx21(uint32_t v) { return (int32_t)(v << 11) >> 11; }

// one clock; the inputs are set before the call. An effect output may change at the clock's edge
static void clk1(int ef_i = -1, int16_t ef_v = 0) {
    top->clk = 0; top->eval();
    if (since == 40) { done_l = cur_l; done_r = cur_r; }
    if (since < 0 || since >= 40) {
        if (sx21(top->fx_l) != done_l) fail("the left sum", sx21(top->fx_l), done_l);
        if (sx21(top->fx_r) != done_r) fail("the right sum", sx21(top->fx_r), done_r);
        ncmp++;
    }
    if (prev_run && !top->run) { since = 0; cur_l = cur_r = 0; nmix++; }
    if (cap.v) {                                    // the term addressed the clock before
        int16_t v = cap.i < 16 ? cap.val : cap.i == 16 ? (int16_t)top->cd_l : (int16_t)top->cd_r;
        (cap.side ? cur_r : cur_l) += MixModel::term(cap.w, cap.side, top->mono, v);
        cap.v = false;
    }
    if (since >= 1 && since <= 36) {
        unsigned c = since - 1;
        cap.v = true; cap.i = c >> 1; cap.side = c & 1; cap.w = m.lv[c >> 1]; cap.val = ef[(c >> 1) & 15];
    }
    unsigned ea = top->ef_addr;
    if (ea > 15) fail("the effect outputs' address", ea);
    top->clk = 1; top->eval();
    top->ef_data = (uint16_t)ef[ea & 15];
    if (ef_i >= 0) ef[ef_i] = ef_v;
    if (top->fx_we) { m.write(0x2000 + 4 * top->addr, top->be, top->wdata); nwr++; }
    if (since >= 0) since++;
    prev_run = top->run; nclk++;
}
// one clock of reset is enough, whatever the DSP's run is in it
static void reset(bool run = false) {
    top->rst = 1; top->run = run; top->fx_we = 0;
    top->clk = 0; top->eval(); top->clk = 1; top->eval();
    top->rst = 0; top->run = 0; since = -1; prev_run = false; done_l = done_r = cur_l = cur_r = 0; cap.v = false;
}

// ---------------------------------------------------------------------------------------------- directed
static int checks = 0;
static void wr(unsigned i, unsigned d, unsigned be = 3) {
    top->fx_we = 1; top->addr = i; top->wdata = d; top->be = be; clk1(); top->fx_we = 0;
}
// a whole mix; the sums are looked at in the 40th clock after its start and stay
static void mix(const char *what, long l, long r) {
    top->run = 1; clk1(); clk1(); top->run = 0;
    for (int i = 0; i < 40; i++) clk1();
    top->clk = 0; top->eval();
    for (int k = 0; k < 2; k++) {
        if (sx21(top->fx_l) != l || sx21(top->fx_r) != r) {
            fprintf(stderr, "FAIL %s: left %d right %d, expected %ld %ld\n", what, sx21(top->fx_l), sx21(top->fx_r), l, r);
            bad = true;
        }
        for (int i = 0; i < 7; i++) clk1();
        top->clk = 0; top->eval();
    }
    checks++;
}
static void directed() {
    for (int i = 0; i < 32; i++) { R->aica_mix__DOT__u_lv__DOT__m[i] = 0; R->aica_mix__DOT__u_pn__DOT__m[i] = 0; }
    R->aica_mix__DOT__fx_l = 0x12345; R->aica_mix__DOT__fx_r = 0x54321; R->aica_mix__DOT__act = 1; R->aica_mix__DOT__j = 7;
    R->aica_mix__DOT__run_d = 1; R->aica_mix__DOT__b_v = 1; R->aica_mix__DOT__c_v = 1; R->aica_mix__DOT__d_v = 1;
    top->mono = 0; top->cd_l = 0; top->cd_r = 0;
    reset();
    for (int i = 0; i < 50; i++) clk1();
    top->clk = 0; top->eval();
    if (top->fx_l || top->fx_r) { fprintf(stderr, "FAIL sums after reset\n"); bad = true; }
    for (int i = 0; i < 16; i++) ef[i] = 0;
    mix("nothing", 0, 0);
    // one effect output, whole on both sides
    ef[3] = 0x4000; wr(3, 0x0f00); mix("level 15, pan 0", 0x4000, 0x4000);
    wr(3, 0x0f10); mix("pan 0x10 is the centre too", 0x4000, 0x4000);
    wr(3, 0x0f05); mix("pan 5 takes five halvings from the left", 0x200, 0x4000);
    wr(3, 0x0f15); mix("pan 0x15 from the right", 0x4000, 0x200);
    wr(3, 0x0f0e); mix("pan 14", 1, 0x4000);
    wr(3, 0x0f0f); mix("pan 15: nothing on the left", 0, 0x4000);
    wr(3, 0x0f1f); mix("pan 0x1f: nothing on the right", 0x4000, 0);
    top->mono = 1; mix("mono: the pan does nothing", 0x4000, 0x4000); top->mono = 0;
    wr(3, 0x0e00); mix("level 14", 0x2000, 0x2000);
    wr(3, 0x0100); mix("level 1", 1, 1);
    wr(3, 0x0000); mix("level 0: nothing", 0, 0);
    wr(3, 0xf0e0); mix("the bits that are not level or pan", 0, 0);
    wr(3, 0x0903); mix("level 9, pan 3", 0x4000 >> 9, 0x4000 >> 6);
    // negative values round down, also when nothing is left of them
    ef[3] = (int16_t)0x8000; wr(3, 0x0f00); mix("the lowest value whole", -32768, -32768);
    wr(3, 0x0102); mix("the lowest value, 16 and 14 places down", -1, -2);
    ef[3] = -1; wr(3, 0x010e); mix("-1, 28 and 14 places down", -1, -1);
    wr(3, 0x000e); mix("-1 at level 0", 0, 0);
    wr(3, 0x010f); mix("-1 with pan 15", 0, -1);
    ef[3] = 0x7fff; wr(3, 0x0102); mix("the highest value, 16 and 14 places down", 0, 1);
    // byte enables, and the words that are not levels
    wr(3, 0x0000); wr(3, 0x0f1f, 1); mix("the pan's byte alone: the level stays 0", 0, 0);
    wr(3, 0x0f00, 2); mix("the level's byte alone: the pan stays", 0x7fff, 0);
    wr(3, 0x0000, 0); mix("no byte: nothing changes", 0x7fff, 0);
    wr(3, 0);
    // every output on its own word
    for (int i = 0; i < 16; i++) { ef[i] = 1 << i; }
    for (int i = 0; i < 16; i++) {
        wr(i, i & 1 ? 0x0f0f : 0x0f1f);
        mix("an output alone, on one side", i & 1 ? 0 : (int16_t)(1 << i), i & 1 ? (int16_t)(1 << i) : 0);
        wr(i, 0);
    }
    // the CD: left is word 16, right is word 17, each with its own level and pan
    top->cd_l = 0x1000; top->cd_r = 0x0300;
    mix("the CD at level 0", 0, 0);
    wr(16, 0x0f1f); mix("the CD's left, on the left", 0x1000, 0);
    wr(16, 0x0f0f); mix("the CD's left, on the right", 0, 0x1000);
    wr(16, 0); wr(17, 0x0f0f); mix("the CD's right, on the right", 0, 0x0300);
    wr(17, 0x0e00); mix("the CD's right at level 14, both sides", 0x180, 0x180);
    wr(16, 0x0f1f); wr(17, 0x0f0f); mix("the CD in stereo", 0x1000, 0x0300);
    wr(16, 0); wr(17, 0); wr(18, 0x0f00); wr(19, 0x0f00); wr(31, 0x0f00); mix("words 18 and up are not levels", 0, 0);
    // all 18 whole: the sums' width
    for (int i = 0; i < 18; i++) wr(i, 0x0f00);
    for (int i = 0; i < 16; i++) ef[i] = 0x7fff;
    top->cd_l = 0x7fff; top->cd_r = 0x7fff; mix("18 times the highest value", 18 * 32767, 18 * 32767);
    for (int i = 0; i < 16; i++) ef[i] = (int16_t)0x8000;
    top->cd_l = 0x8000; top->cd_r = 0x8000; mix("18 times the lowest value", -18 * 32768, -18 * 32768);
    // a reset in the middle
    top->run = 1; clk1(); top->run = 0; for (int i = 0; i < 20; i++) clk1();
    reset(true); for (int i = 0; i < 60; i++) clk1();
    top->clk = 0; top->eval();
    if (top->fx_l || top->fx_r) { fprintf(stderr, "FAIL sums after a reset in a mix\n"); bad = true; }
    printf("%s: %d mixes\n", bad ? "DIRECTED FAIL" : "directed pass", checks);
}

int main(int argc, char **argv) {
    top = new Vaica_mix; R = top->rootp;
    top->clk = 0; top->eval();                      // the RAMs' initial blocks run here, before anything is put in them
    if (argc > 1 && !strcmp(argv[1], "directed")) { directed(); return bad; }
    unsigned seed = argc > 1 ? atoi(argv[1]) : 1;
    long n = argc > 2 ? atol(argv[2]) : 5000;
    rs = seed * 0x9e3779b97f4a7c15ull + 1;
    for (int i = 0; i < 20; i++) rnd();
    // the levels are not cleared by reset: whatever was there, in both; and anything in the registers
    for (int i = 0; i < 32; i++) {
        unsigned w = rnd() & 0xffff;
        R->aica_mix__DOT__u_lv__DOT__m[i] = (w >> 8) & 15; R->aica_mix__DOT__u_pn__DOT__m[i] = w & 31;
        if (i < 18) m.lv[i] = w;
    }
    R->aica_mix__DOT__fx_l = rnd() & 0x1fffff; R->aica_mix__DOT__fx_r = rnd() & 0x1fffff; R->aica_mix__DOT__act = rn(2);
    R->aica_mix__DOT__j = rn(64); R->aica_mix__DOT__run_d = rn(2);
    R->aica_mix__DOT__b_v = rn(2); R->aica_mix__DOT__c_v = rn(2); R->aica_mix__DOT__d_v = rn(2);
    for (int i = 0; i < 16; i++) ef[i] = rnd();
    top->mono = rn(2); top->cd_l = rnd() & 0xffff; top->cd_r = rnd() & 0xffff;
    reset(rn(2));
    static const int16_t EDGE[] = {0x7fff, (int16_t)0x8000, -1, 0, 1, 0x4000, (int16_t)0xc000};
    auto value = [&]() -> int16_t { return rn(3) ? (int16_t)rnd() : EDGE[rn(7)]; };
    bool run = false;
    long hi = 0, lo = 5 + rn(50), high_for = 0;     // run: clocks left high, clocks left low, clocks it has been high
    while ((long)nmix < n && !bad) {
        // the DSP's run: high for 1 to 75 clocks, low for 1 to 300, and no fall before the 40th clock after the last
        if (run) {
            if (hi > 0) hi--;
            if (hi == 0 && (since < 0 || since >= 40)) { run = false; lo = 1 + rn(rn(4) ? 30 : 300); }
            else high_for++;
        } else {
            if (lo > 0) lo--;
            if (lo == 0) { run = true; hi = rn(4) ? 16 + rn(60) : 1 + rn(15); high_for = 0; }
        }
        top->run = run;
        // the bus
        top->fx_we = rn(5) == 0;
        top->addr = rn(8) ? rn(18) : rn(32);
        top->be = rn(8) < 5 ? 3 : rn(4);
        top->wdata = (rnd() & 0xe0e0) | (rn(2) ? 15 : rn(16)) << 8 | (rn(2) ? (rn(2) ? 0 : 16) : rn(32));
        if (rn(100) == 0) top->mono = !top->mono;
        if (rn(20) == 0) { top->cd_l = (uint16_t)value(); top->cd_r = (uint16_t)value(); }
        // the DSP writes its outputs while it runs, from its 16th clock
        if (run && high_for >= 15 && rn(3) == 0) clk1(rn(16), value());
        else clk1();
    }
    for (int i = 0; i < 60 && !bad; i++) { top->run = 0; top->fx_we = 0; clk1(); }
    printf("seed %u: %s, %llu clocks, %llu mixes, %llu writes, %llu clocks compared\n", seed, bad ? "DIFFERENCE" : "equal",
           (unsigned long long)nclk, (unsigned long long)nmix, (unsigned long long)nwr, (unsigned long long)ncmp);
    return bad;
}
