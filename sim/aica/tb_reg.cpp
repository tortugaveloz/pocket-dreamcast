// tb_reg.cpp : rtl/aica/aica_reg.sv against aica_reg_model.h.
//   Vaica_reg <seed> [clocks]   random reads and writes from the bus, random monitor values: every read's word, the
//                               moment of its answer, the write strobes, the lines and the engine's controls in every
//                               clock, and the two clocks (2.8224 MHz, 44.1 kHz) against their definitions
//   Vaica_reg directed          a fixed sequence with the expected values written by hand (no model)
#include "Vaica_reg.h"
#include "Vaica_reg___024root.h"
#include "verilated.h"
#include "aica_reg_model.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>

static Vaica_reg *top;
static uint64_t rs = 1;
static unsigned rnd(unsigned n) { rs = rs * 6364136223846793005ull + 1442695040888963407ull; return (rs >> 33) % n; }
static long nclk = 0, ncyc = 0, ntick = 0, errors = 0;
static bool cycp = false;
static void fail(const char *what, long a = 0, long b = 0) {
    if (errors++ < 10) printf("DIFFERENCE at clock %ld: %s (%lx, expected %lx)\n", nclk, what, a, b);
}
// one clock; the inputs are set. The two clocks are checked here against their definitions.
static void low() { top->clk = 0; top->eval(); }
static void edge() {
    if (top->tick) { ntick++; if (!cycp || ncyc % 64) fail("a sample's clock not at a 64th CPU clock", ncyc); }
    cycp = top->cyc;
    if (top->cyc) ncyc++;
    nclk++;
    long d = ncyc * 15625 - nclk * 441;
    if (d > 15625 + 441 || d < -15625 - 441) fail("the CPU's clock is not 441/15625 of the clock", ncyc, nclk);
    // KYONB as the channel engine would give it (aica_ram #(1): a read a clock later, the old bit at the address being written): the bit as written
    static bool kbm[64], kbq;
    top->kb_q = kbq; kbq = kbm[top->kb_ch];
    if (top->ch_we && (top->addr & 31) == 0 && (top->be & 2)) kbm[(top->addr >> 5) & 63] = top->wdata >> 14 & 1;
    top->clk = 1; top->eval();
}
static void reset() {
    top->rst = 1; top->req = 0; top->rtc_set = 0;
    for (int i = 0; i < 4; i++) { low(); top->clk = 1; top->eval(); }
    top->rst = 0; nclk = ncyc = ntick = 0; cycp = false;
}

// the registers before a reset: anything, or the values that show most (a timer about to ask at the slowest rate,
// every interrupt asked for and enabled at the highest level, a second about to pass, the clock open)
static void dirty(bool worst) {
    auto *r = top->rootp;
    auto g = [&](unsigned n) { return worst ? n - 1 : rnd(n); };
    r->aica_reg__DOT__mvol = g(16); r->aica_reg__DOT__mono = g(2); r->aica_reg__DOT__mon_ch = g(64);
    r->aica_reg__DOT__rbl = g(4); r->aica_reg__DOT__rbp = g(1024);
    for (int i = 0; i < 3; i++) {
        r->aica_reg__DOT__tcnt[i] = worst || rnd(2) ? 0xff : rnd(256); r->aica_reg__DOT__tctl[i] = g(8); r->aica_reg__DOT__lv[i] = g(8);
    }
    r->aica_reg__DOT__pre = g(128); r->aica_reg__DOT__scipd = g(32); r->aica_reg__DOT__scieb = g(32);
    r->aica_reg__DOT__mcipd = g(32); r->aica_reg__DOT__mcieb = g(32); r->aica_reg__DOT__afsel = g(2);
    r->aica_reg__DOT__rdiv = 44099 - (worst ? 0 : rnd(8000)); r->aica_reg__DOT__ren = 1;
}

// ---------------------------------------------------------------------------------------------- directed
static int seen_ch, seen_fx, seen_dsp, seen_clr;
static void clk1() { low(); seen_ch += top->ch_we; seen_fx += top->fx_we; seen_dsp += top->dsp_we; seen_clr += top->mon_clr; edge(); }
static unsigned bus(bool we, bool rtc, unsigned a, unsigned d, unsigned be = 3) {
    top->req = 1; top->we = we; top->rtc = rtc; top->addr = a >> 2; top->wdata = d; top->be = be;
    int n = 0;
    do { clk1(); low(); if (++n > 5000) { fail("no answer"); break; } } while (!top->ack);
    unsigned v = top->rdata;
    top->req = 0; clk1();
    return v;
}
static void wr(unsigned a, unsigned d, unsigned be = 3) { bus(true, false, a, d, be); }
static unsigned rd(unsigned a) { return bus(false, false, a, 0); }
static void ticks(long n) { long t = ntick + n; while (ntick < t) clk1(); clk1(); }
#define EXPECT(what, v, e) do { long v_ = (v), e_ = (e); if (v_ != e_) fail(what, v_, e_); } while (0)
static void directed() {
    low(); dirty(true);
    reset();
    EXPECT("the CPU's reset after reset", top->arm_rst, 1);
    low(); EXPECT("volume after reset", top->mvol, 0); EXPECT("mono after reset", top->mono, 0);
    EXPECT("the ring after reset", top->rbl << 10 | top->rbp, 0); EXPECT("the monitored channel after reset", top->mon_ch, 0);
    EXPECT("the lines after reset", top->fiq << 1 | top->sh4_irq, 0);
    // a request made while the RAM is being cleared waits for the end of it, and is not lost
    wr(0x2040, 0x0a15); EXPECT("the first write waited for the clear", nclk >= 4096, 1);
    EXPECT("and was kept", rd(0x2040), 0x0a15);
    EXPECT("0x2c00 after reset", rd(0x2c00), 1);
    wr(0x2c00, 0); EXPECT("the CPU's reset released", top->arm_rst, 0);
    EXPECT("the version", rd(0x2800), 0x0010);
    wr(0x2800, 0x800f); EXPECT("0x2800 reads the version alone", rd(0x2800), 0x0010); EXPECT("volume", top->mvol, 15); EXPECT("mono", top->mono, 1);
    wr(0x2800, 0x0005, 1); EXPECT("volume, low byte alone", top->mvol, 5); EXPECT("mono kept", top->mono, 1);
    wr(0x2804, 0xd6a5); EXPECT("the ring's size", top->rbl, 2); EXPECT("the ring's place", top->rbp, 0x2a5); EXPECT("0x2804 reads as written", rd(0x2804), 0xd6a5);
    wr(0x2804, 0x293c, 1); EXPECT("the place's low byte alone", top->rbp, 0x23c); EXPECT("the size kept", top->rbl, 2);
    wr(0x2804, 0x293c, 2); EXPECT("the high byte", top->rbp, 0x13c); EXPECT("the size written", top->rbl, 1);
    EXPECT("MIDI status", rd(0x2808), 0x0900);
    // what reset leaves in the timers and the levels: no timer has asked, each counts every sample, level 0
    EXPECT("no timer asked for after reset", rd(0x28a0) & 0x1c0, 0);
    wr(0x289c, 0x0080); wr(0x2894, 0x00fe, 1);                   // timer B's count alone
    ticks(1); EXPECT("timer B after reset, a sample early", top->fiq, 0);
    ticks(1); EXPECT("timer B after reset counts every sample", top->fiq, 1);
    EXPECT("its level after reset", rd(0x2d00), 0);
    wr(0x289c, 0); wr(0x28a4, 0x7ff);
    // timer A: two samples from 0xfe, level 5 (bit 6 of SCILV0 and SCILV2)
    wr(0x28a8, 0x40); wr(0x28ac, 0x00); wr(0x28b0, 0x40); wr(0x289c, 0x0040); wr(0x28a4, 0x7ff);
    wr(0x2890, 0x00fe);
    ticks(1); EXPECT("timer A a sample early", top->fiq, 0);
    ticks(1); EXPECT("timer A", top->fiq, 1);
    EXPECT("timer A asked for", rd(0x28a0) & 0x40, 0x40);
    EXPECT("its level", rd(0x2d00), 5);
    wr(0x28a4, 0x40); EXPECT("timer A cleared", top->fiq, 0); EXPECT("no level", rd(0x2d00), 0);
    ticks(3); EXPECT("timer A goes on from 0", rd(0x28a0) & 0x40, 0);
    // timer B every fourth sample: from 0xff it asks at the next sample whose number is a multiple of 4
    wr(0x28a4, 0x7ff); wr(0x2894, 0x02ff);
    { long left = (4 - ntick % 4) % 4;                           // samples before that one
      if (left) { ticks(left); EXPECT("timer B before its sample", rd(0x28a0) & 0x80, 0); }
      ticks(1); EXPECT("timer B", rd(0x28a0) & 0x80, 0x80); }
    // two sources with levels 3 (bit 5) and 6 (bit 7, timer B): the higher is read
    wr(0x28a8, 0x20); wr(0x28ac, 0xa0); wr(0x28b0, 0x80); wr(0x289c, 0x00a0); wr(0x28a0, 0x20);
    EXPECT("the higher level", rd(0x2d00), 6);
    wr(0x28a4, 0x80); EXPECT("the level left", rd(0x2d00), 3);
    wr(0x28a0, 0x00); EXPECT("a 0 to SCIPD clears nothing", rd(0x28a0) & 0x20, 0x20);
    wr(0x28a4, 0x20); EXPECT("the line low", top->fiq, 0);
    // the main CPU's side: the sample's interrupt
    wr(0x28bc, 0x7ff); wr(0x28b4, 0x400); EXPECT("the main CPU's line low", top->sh4_irq, 0);
    ticks(1); EXPECT("the main CPU's line", top->sh4_irq, 1); EXPECT("MCIPD", rd(0x28b8), 0x400);
    EXPECT("the sound CPU's line is its own", top->fiq, 0);
    // a channel's register, the strobes
    seen_ch = seen_fx = seen_dsp = 0;
    wr(0x0180, 0xc123); EXPECT("a channel's write", seen_ch, 1); EXPECT("KYONEX reads 0", rd(0x0180), 0x4123);
    wr(0x01c8, 0x1111); EXPECT("no register 18", seen_ch, 1); wr(0x01c4, 0x2222); EXPECT("register 17", seen_ch, 2);
    wr(0x2044, 0x0f1f); EXPECT("an effect level's write", seen_fx, 1); EXPECT("read back", rd(0x2044), 0x0f1f);
    wr(0x3000, 0x1ff8); wr(0x4000, 1); EXPECT("the DSP's writes", seen_dsp, 2); EXPECT("a coefficient", rd(0x3000), 0x1ff8);
    EXPECT("nothing else", seen_ch * 100 + seen_fx, 201);
    // the monitor
    wr(0x280c, 0x0500); EXPECT("the monitored channel", top->mon_ch, 5);
    top->mon_lp = 1; top->mon_sgc = 2; top->mon_eg = 0x155; top->mon_fs = 1; top->mon_feg = 0x1abc; top->mon_ca = 0xbeef;
    seen_clr = 0;
    EXPECT("the amplitude envelope", rd(0x2810), 0x8000 | 2 << 13 | 0x155); EXPECT("the loop flag cleared once", seen_clr, 1);
    top->mon_eg = 0x3bf; EXPECT("the last level read as it is", rd(0x2810), 0x8000 | 2 << 13 | 0x3bf);
    top->mon_eg = 0x3c0; EXPECT("quieter than that", rd(0x2810), 0x8000 | 2 << 13 | 0x1fff);
    top->mon_eg = 0x2ff; EXPECT("not quieter than that", rd(0x2810), 0x8000 | 2 << 13 | 0x2ff); seen_clr = 1;
    EXPECT("the position", rd(0x2814), 0xbeef);
    wr(0x280c, 0x4500); EXPECT("the filter envelope", rd(0x2810), 0x8000 | 1 << 13 | 0x1abc);
    wr(0x2810, 0); EXPECT("a write clears nothing", seen_clr, 2);
    // the real-time clock: after a reset it reads a date the BIOS accepts (2001-01-01 = 0x5fee6600 seconds since 1950; a second or two may have passed)
    EXPECT("clock after reset, high", bus(false, true, 0, 0), 0x5fee);
    top->rtc_set = 1; top->rtc_val = 0x12345678; clk1(); top->rtc_set = 0;
    EXPECT("clock, high", bus(false, true, 0, 0), 0x1234); EXPECT("clock, low", bus(false, true, 4, 0), 0x5678);
    bus(true, true, 4, 0x1111); EXPECT("no write without the enable", bus(false, true, 4, 0), 0x5678);
    bus(true, true, 8, 1); bus(true, true, 4, 0xfffe); bus(true, true, 0, 0x0001);
    bus(true, true, 4, 0x2222); EXPECT("the high half ends the enable", bus(false, true, 4, 0), 0xfffe);
    EXPECT("high as written", bus(false, true, 0, 0), 0x0001);
    { long t0 = ntick; long s = ntick % 44100;                   // samples already into the second (counted from reset)
      ticks(44100 - s - 1); EXPECT("a sample before the second", bus(false, true, 4, 0), 0xfffe);
      ticks(1); EXPECT("the second", bus(false, true, 4, 0), 0xffff);
      ticks(44100); EXPECT("the carry, low", bus(false, true, 4, 0), 0x0000); EXPECT("the carry, high", bus(false, true, 0, 0), 0x0002);
      (void)t0; }
    printf("%s: %ld clocks, %ld samples, %.1f Hz\n", errors ? "DIRECTED FAIL" : "directed pass", nclk, ntick, ntick * 1e8 / nclk);
}

// ---------------------------------------------------------------------------------------------- random
static const unsigned COMMON[] = {0x2800, 0x2804, 0x2808, 0x280c, 0x2810, 0x2814, 0x2880, 0x2884, 0x2888, 0x288c, 0x2890, 0x2894,
    0x2898, 0x289c, 0x28a0, 0x28a4, 0x28a8, 0x28ac, 0x28b0, 0x28b4, 0x28b8, 0x28bc, 0x2c00, 0x2d00, 0x2d04};
static const unsigned INTS[] = {0x289c, 0x28a0, 0x28a4, 0x28b4, 0x28b8, 0x28bc, 0x2d00, 0x2d00, 0x28a8, 0x28ac, 0x28b0};
int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    top = new Vaica_reg;
    if (argc > 1 && !strcmp(argv[1], "directed")) { directed(); return errors != 0; }
    unsigned seed = argc > 1 ? atoi(argv[1]) : 1;
    long n = argc > 2 ? atol(argv[2]) : 20000000;
    rs = seed * 0x9e3779b97f4a7c15ull + 1;
    RegModel m; m.reset();
    // whatever a reset in the middle of the work finds in the RAM and on the bus
    low();
    for (int i = 0; i < 4096; i++) top->rootp->aica_reg__DOT__u_ram__DOT__m[i] = rnd(65536);
    top->wdata = rnd(65536); top->addr = rnd(8192); top->be = 3; top->we = 1;
    dirty(false);
    reset();
    top->rtc_set = 1; top->rtc_val = m.seconds = rnd(65536) << 16 | rnd(65536); low(); edge(); top->rtc_set = 0;
    for (int i = 0; i < 4100; i++) { low(); m.clock(top->tick, false, false, 0, 0, 0); edge(); }   // the RAM is being cleared
    int stage = -1, gap = 1;                                    // -1: no request
    bool aim = false;                                           // the next request waits for a sample's clock
    bool we = false, rtc = false; unsigned a = 0, be = 3, d = 0, want = 0;
    long ops = 0, reads = 0;
    RegMon mon = {};
    for (long k = 0; k < n; k++) {
        if (stage < 0 && --gap <= 0 && (!aim || top->tick)) {    // a new request
            unsigned r = aim ? (rnd(2) ? 50 : 30) : rnd(100);    // in a sample's clock: a timer or the interrupts
            rtc = false;
            if (r < 25) a = COMMON[rnd(sizeof COMMON / 4)];
            else if (r < 45) a = INTS[rnd(sizeof INTS / 4)];
            else if (r < 55) a = 0x2890 + 4 * rnd(3);
            else if (r < 72) a = (rnd(4) * 21 % 64) << 7 | rnd(rnd(3) ? 19 : 32) << 2;
            else if (r < 78) a = 0x2000 + 4 * (rnd(4) ? rnd(20) : rnd(512));
            else if (r < 86) a = rnd(2) ? 0x3000 + 4 * rnd(8) : 0x3000 + 4 * rnd(0x1400);
            else if (r < 92) a = 0x2800 + 4 * rnd(0x200);
            else { a = 4 * rnd(4); rtc = true; }
            we = a == 0x2810 || a == 0x2814 || a == 0x2d00 ? rnd(8) == 0 : rnd(5) < (aim ? 4 : 3);
            be = rnd(8) < 5 ? 3 : rnd(40) == 0 ? 0 : 1 + rnd(2);
            d = rnd(65536);
            if (a >= 0x2890 && a <= 0x2898 && !rtc) { d = (rnd(3) ? rnd(3) : rnd(8)) << 8 | (rnd(4) ? 0xf8 + rnd(8) : rnd(256));
                                                         if (rnd(2)) be = 1 + rnd(2); }    // a timer's count or its rate alone
            if (a == 0x28a4 || a == 0x28bc) d = rnd(3) ? 1 << rnd(11) : rnd(2048);
            if (a == 0x2c00 && rnd(2)) d &= 1;
            if (rtc && a == 8) d = rnd(4) != 0;
            top->req = 1; top->we = we; top->rtc = rtc; top->addr = a >> 2; top->be = be; top->wdata = d;
            stage = 0; ops++;
        }
        if (rnd(64) == 0) {
            mon.lp = rnd(2); mon.sgc = rnd(4); mon.eg = rnd(3) ? rnd(1024) : 0x3b8 + rnd(16); mon.fs = rnd(4); mon.feg = rnd(8192); mon.ca = rnd(65536);
            top->mon_lp = mon.lp; top->mon_sgc = mon.sgc; top->mon_eg = mon.eg; top->mon_fs = mon.fs; top->mon_feg = mon.feg; top->mon_ca = mon.ca;
        }
        low();
        bool acc = stage == 0, wrn = acc && we && !rtc;
        if (top->ch_we != (wrn && a < 0x2000 && (a >> 2 & 31) < 18)) fail("the channels' write strobe", top->ch_we);
        if (top->fx_we != (wrn && a >= 0x2000 && a < 0x2080)) fail("the effect levels' write strobe", top->fx_we);
        if (top->dsp_we != (wrn && a >= 0x3000)) fail("the DSP's write strobe", top->dsp_we);
        if (top->mon_clr != (stage == 1 && !we && !rtc && a == 0x2810)) fail("the loop flag's clear", top->mon_clr);
        if (stage == 1) want = m.read(rtc, a, mon);              // the state the first clock left
        m.clock(top->tick, acc && we, rtc, a, be, d);
        edge();
        if (top->ack != (stage == 1)) fail("the moment of the answer", top->ack, stage == 1);
        if (stage == 1 && !we) { reads++; if (top->rdata != want) fail("a read", (long)top->rdata << 16 | a, (long)want << 16 | a); }
        if (top->fiq != m.fiq()) fail("the sound CPU's line", top->fiq, m.fiq());
        if (top->sh4_irq != m.irq()) fail("the main CPU's line", top->sh4_irq, m.irq());
        if (top->arm_rst != m.armrst) fail("the sound CPU's reset", top->arm_rst, m.armrst);
        if (top->mvol != m.mvol() || top->mono != m.mono() || top->mon_ch != m.mslc()) fail("the engine's controls", top->mvol, m.mvol());
        if (top->rbl != m.rbl() || top->rbp != m.rbp()) fail("the DSP's ring", top->rbl << 12 | top->rbp, m.rbl() << 12 | m.rbp());
        if (stage == 2) { stage = -1; top->req = 0; gap = rnd(4) ? 1 + rnd(40) : 1 + rnd(3000); aim = rnd(4) == 0; }
        else if (stage >= 0) stage++;
        if (errors > 10) break;
    }
    if (ntick * 64 > ncyc || ntick * 64 + 64 < ncyc) fail("the samples are not every 64th CPU clock", ntick, ncyc / 64);
    printf("seed %u: %s, %ld clocks, %ld requests (%ld reads), %ld samples\n", seed, errors ? "DIFFERENCE" : "equal", nclk, ops, reads, ntick);
    return errors != 0;
}
