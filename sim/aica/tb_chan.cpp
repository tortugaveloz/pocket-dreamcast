// tb_chan.cpp : aica_chan against the model (aica_model.h), sample by sample.
//   Vaica_chan <seed> [samples=3000] [channels=64] [sample to trace]
//   Random channel registers, sound memory and key events, written between samples; the memory answers after 0-3 clocks.
//   Compared each sample: both outputs, the 16 sends to the effects, the monitored channel's state. Exit 1 on a difference.
#include "Vaica_chan.h"
#include "Vaica_chan___024root.h"
#include "aica_model.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>

static Vaica_chan *d;
static AicaModel   m;
static std::mt19937 rng;
static unsigned rnd(unsigned n) { return rng() % n; }
static long long clocks = 0;
static int memwait = -1;
static int mix[16];
static bool tracing = false;

static void clk() {
    // the memory: ack after a random wait, data with the ack
    d->mem_ack = 0;
    if (d->mem_req) {
        if (memwait < 0) memwait = rnd(4);
        if (memwait == 0) { d->mem_ack = 1; d->mem_data = m.mem16(d->mem_addr << 1); memwait = -1; } else memwait--;
    }
    d->eval();
    if (d->mix_we) mix[d->mix_sel] += (int)(d->mix_val << 11) >> 11;
    if (tracing && d->rootp->aica_chan__DOT__st > 1) fprintf(stderr, "  rtl ch %u st %u t %d mp %lld res %d\n", d->rootp->aica_chan__DOT__ch, d->rootp->aica_chan__DOT__st,
        (int)(d->rootp->aica_chan__DOT__t << 5) >> 5, (long long)(d->rootp->aica_chan__DOT__mp << 28) >> 28, (int)(d->rootp->aica_chan__DOT__res << 5) >> 5);
    d->clk = 1; d->eval(); d->clk = 0; d->eval();
    clocks++;
}
// a register write, of both bytes or of one (the other byte's data lines then carry anything)
static void wr(unsigned c, unsigned r, unsigned v, unsigned be = 3) {
    unsigned mask = (be & 1 ? 0xff : 0) | (be & 2 ? 0xff00 : 0);
    m.write(c, r, (m.reg[c][r] & ~mask & (r ? 0xffff : 0x7fff)) | (v & mask));
    d->rw_we = 1; d->rw_ch = c; d->rw_reg = r; d->rw_be = be; d->rw_data = be == 3 ? v : (v & mask) | (rnd(65536) & ~mask); clk(); d->rw_we = 0;
}
static unsigned rate() { unsigned k = rnd(8); return k == 0 ? 0 : k < 4 ? 20 + rnd(12) : rnd(32); }
// a random register value, biased to what makes sound and exercises the paths
static unsigned regval(unsigned r) {
    switch (r) {
        case 0: return (rnd(2) << 14) | (rnd(8) == 0) << 10 | (rnd(4) != 0) << 9 | (rnd(8) < 3 ? 0 : rnd(8) < 4 ? 1 : rnd(16) ? 2 : 3) << 7 | rnd(32);
        case 1: return rnd(65536);
        case 2: return rnd(4) ? rnd(64) : rnd(8) ? rnd(600) : rnd(65536);
        case 3: return rnd(8) ? 2 + rnd(600) : rnd(65536);
        case 4: return rate() << 11 | rate() << 6 | rnd(2) << 5 | (rnd(4) ? 24 + rnd(8) : rnd(32));
        case 5: return rnd(2) << 14 | (rnd(3) ? 15 : rnd(16)) << 10 | rnd(32) << 5 | rate();
        case 6: return (rnd(4) ? (rnd(5) + 14) & 15 : rnd(16)) << 11 | rnd(2048);
        case 7: return rnd(4) == 0 ? rnd(65536) & 0xfc00 : rnd(65536);
        case 8: return rnd(3) ? 0 : rnd(256);
        case 9: return (rnd(4) ? 12 + rnd(4) : rnd(16)) << 8 | (rnd(3) ? rnd(32) : 0) | rnd(8) << 5;
        case 10: return (rnd(3) ? rnd(24) : rnd(256)) << 8 | rnd(2) << 7 | (rnd(8) == 0) << 6 | (rnd(2)) << 5 | rnd(32);
        case 16: case 17: return rate() << 8 | rate();
        default: return rnd(4) ? 0x1000 + rnd(0x1000) : rnd(0x2000);
    }
}
int main(int argc, char **argv) {
    unsigned seed = argc > 1 ? atoi(argv[1]) : 1, n = argc > 2 ? atoi(argv[2]) : 3000, nch = argc > 3 ? atoi(argv[3]) : 64;
    int trace_at = argc > 4 ? atoi(argv[4]) : -1;          // print both sides' numbers for this sample
    rng.seed(seed);
    d = new Vaica_chan;
    for (auto &b : m.ram) b = rng();
    for (unsigned i = 0; i < m.ram.size(); i += 4096)          // some smooth stretches too
        if (rnd(2)) for (unsigned j = 0; j < 4096; j += 2) { int v = (int)(12000 * sin((i + j) * 0.01)); m.ram[i + j] = v; m.ram[i + j + 1] = v >> 8; }
    d->rst = 1; d->mvol = 15; d->mono = 0; for (int i = 0; i < 4; i++) clk(); d->rst = 0; for (int i = 0; i < 80; i++) clk();
    for (unsigned c = 0; c < nch; c++) for (unsigned r = 0; r < 18; r++) wr(c, r, regval(r) & (r ? 0xffff : 0x7fff));
    long long worst = 0, total = 0; unsigned active = 0, nonzero = 0;
    unsigned burst = 0;
    for (unsigned t = 0; t < n; t++) {
        // register writes and key events between samples
        if (burst == 0 && rnd(40) == 0) burst = 1 + rnd(30);
        unsigned k = burst ? (burst--, 1 + rnd(6)) : rnd(4) == 0 ? rnd(3) : 0;
        for (unsigned i = 0; i < k; i++) {
            unsigned c = rnd(nch), r = rnd(18);
            unsigned v = r >= 11 && r <= 15 && rnd(4) == 0 ? m.reg[c][11 + rnd(5)] : regval(r);   // two filter levels the same
            wr(c, r, v & (r ? 0xffff : 0x7fff) | (r == 0 && rnd(3) == 0 ? 0x8000 : 0), rnd(4) ? 3 : 1 + rnd(2));
        }
        if (rnd(200) == 0) { m.mvol = rnd(16); d->mvol = m.mvol; }
        if (rnd(300) == 0) { m.mono = rnd(2); d->mono = m.mono; }
        if (rnd(20) == 0) d->mon_ch = rnd(nch);
        unsigned mc = d->mon_ch; AicaModel::Chan before = m.ch[mc];
        bool clr = rnd(10) == 0;
        if (clr) { d->mon_clr = 1; clk(); d->mon_clr = 0; m.ch[mc].lp = false; }
        for (auto &x : mix) x = 0;
        long long c0 = clocks;
        tracing = m.trace = (int)t == trace_at;
        // the output mixer's sums: taken in the clock after the tick, anything after it
        static const int FXE[] = {0, 0, 18 * 32767, -18 * 32768, 1, -1};
        m.fx_l = rnd(3) ? (int)rnd(1179631) - 589824 : FXE[rnd(6)]; m.fx_r = rnd(3) ? (int)rnd(1179631) - 589824 : FXE[rnd(6)];
        d->fx_l = m.fx_l & 0x1fffff; d->fx_r = m.fx_r & 0x1fffff;
        d->tick = 1; clk(); d->tick = 0;
        // a KYONEX written while the channels are being stepped (its other bits as they were) is for the next sample
        int kx_at = rnd(6) ? -1 : rnd(3) ? 0 : (int)rnd(300);
        bool kx_late = false;
        unsigned late_c = 0, late_pre = 0;
        while (!d->smp_valid) {
            if (clocks - c0 == 2) { d->fx_l = rng() & 0x1fffff; d->fx_r = rng() & 0x1fffff; }
            if (clocks - c0 - 1 == kx_at) {
                unsigned c = rnd(nch);
                d->rw_we = 1; d->rw_ch = c; d->rw_reg = 0; d->rw_be = 2; d->rw_data = m.reg[c][0] | 0x8000 | rnd(256); clk(); d->rw_we = 0;
                kx_late = true; late_c = c; late_pre = m.reg[c][0];
                continue;
            }
            clk(); if (clocks - c0 > 200000) { printf("seed %u: no sample after 200000 clocks at sample %u\n", seed, t); return 1; }
        }
        long long took = clocks - c0; if (took > worst) worst = took; total += took;
        m.sample();
        if (kx_late) {
            m.kyonex = true;
            // the late write brought the high byte as the model had it before the sample (KYONB included); a voice that ended in this sample cleared
            // KYONB before or after that write, as the late write came: the bit is taken from the machine in that one case
            if (m.reg[late_c][0] != late_pre) m.reg[late_c][0] = (late_pre & ~0x4000) | (d->rootp->aica_chan__DOT__u_kb__DOT__m[late_c] & 1) << 14;
        }
        for (unsigned c = 0; c < 64; c++) active += m.ch[c].active;
        nonzero += m.out_l != 0 || m.out_r != 0;
        bool bad = (int16_t)d->out_l != m.out_l || (int16_t)d->out_r != m.out_r;
        for (unsigned i = 0; i < 16; i++) bad |= mix[i] != m.mixs[i];
        bool mbad = d->mon_act != before.active || d->mon_lp != before.lp || d->mon_sgc != before.eg_state || d->mon_eg != before.eg ||
                    
#ifndef NOFILT
                    d->mon_fs != before.feg_state || d->mon_feg != before.feg ||
#endif
                    (before.active && d->mon_ca != before.pos);
        if (bad || mbad) {
            printf("seed %u: DIFFERENCE at sample %u: out %d %d, model %d %d%s\n", seed, t, (int16_t)d->out_l, (int16_t)d->out_r, m.out_l, m.out_r, mbad ? " (monitor)" : "");
            for (unsigned i = 0; i < 16; i++) if (mix[i] != m.mixs[i]) printf("  send %u: %d, model %d\n", i, mix[i], m.mixs[i]);
            if (mbad) printf("  monitor ch %u: act %d lp %d sgc %d eg %x fs %d feg %x ca %x, model %d %d %d %x %d %x %x\n", mc, d->mon_act, d->mon_lp, d->mon_sgc, d->mon_eg,
                             d->mon_fs, d->mon_feg, d->mon_ca, before.active, before.lp, before.eg_state, before.eg, before.feg_state, before.feg, before.pos);
            return 1;
        }
    }
    {   // The driver's pattern in Sonic Adventure (docs/aica.md, KYONB): a voice keyed on without a loop ends by itself; the hardware clears its KYONB, so that
        // a KYONEX written for another channel does not key it on again, and the driver's read-modify-write of the register (key off: read, set KYONEX, write
        // back) reads KYONB as 0 and does not key it on again either.
        clk();                                         // (the last sample's smp_valid is over)
        auto act = [&](unsigned ch) { return (d->rootp->aica_chan__DOT__u_st__DOT__g_blk__BRA__3__KET____DOT__u__DOT__m[ch] >> 37) & 1; };
        unsigned c = 0, o = 0;                         // two channels that the random part left idle
        for (unsigned ch = 0; ch < 64; ch++) if (!act(ch)) { if (!c) c = ch; else if (!o) o = ch; }
        if (!c || !o) { printf("directed: no idle channels\n"); return 1; }
        auto kb = [&](unsigned ch) { d->kb_ch = ch; clk(); clk(); return (unsigned)d->kb_q; };
        auto sample = [&]() { d->tick = 1; clk(); d->tick = 0; long long c0 = clocks; while (!d->smp_valid) { clk(); if (clocks - c0 > 200000) { printf("directed: no sample\n"); exit(1); } } m.sample(); };
        for (unsigned ch : {c, o}) {
            for (unsigned r = 0; r < 18; r++) wr(ch, r, 0);
            wr(ch, 3, 20); wr(ch, 4, 31); wr(ch, 9, 0x0f00); wr(ch, 1, 0x1000 * ch);
        }
        wr(c, 0, 0x4000 | 0x8000);                     // KYONB, KYONEX: a 16-bit PCM sample of 20 samples, no loop
        sample();
        bool bad = false;
        if (!act(c) || !kb(c)) { printf("directed: channel %u not keyed on (act %u kyonb %u)\n", c, act(c), kb(c)); bad = true; }
        for (int i = 0; i < 40; i++) sample();
        if (act(c)) { printf("directed: the sample did not end\n"); bad = true; }
        if (kb(c)) { printf("directed: KYONB still set after the voice ended\n"); bad = true; }
        wr(o, 0, 0x4000 | 0x8000);                     // another channel keyed on: KYONEX for all
        for (int i = 0; i < 4; i++) sample();
        if (!act(o)) { printf("directed: the other channel is not playing\n"); bad = true; }
        if (act(c)) { printf("directed: the ended voice was keyed on again by another channel's KYONEX\n"); bad = true; }
        d->kb_ch = c; clk(); clk();                      // the driver's read-modify-write: the value read back has KYONB as the engine gives it
        wr(c, 0, ((m.reg[c][0] & ~0x4000) | (d->kb_q << 14)) | 0x8000, 2);
        for (int i = 0; i < 4; i++) sample();
        if (act(c)) { printf("directed: the driver's write-back with KYONEX keyed the ended voice on again\n"); bad = true; }
        if (bad) return 1;
        printf("directed: an ended voice is not keyed on again\n");
    }
    printf("seed %u: %u samples equal; clocks a sample: worst %lld, mean %lld (2267 available); active channels a sample %.1f; %u samples not zero\n",
           seed, n, worst, total / n, (double)active / n, nonzero);
    return 0;
}
