// tb_top.cpp : rtl/aica/aica_top.sv against the blocks' models put together (the channels', the DSP's and the output
// mixer's), a sound RAM that answers after a random wait, and the sound CPU running sim/aica/top_prog.S.
//   Vaica_top <seed> [samples=250]
// Compared: every sample's two outputs and its sends, the DSP's ring in the sound RAM at the end, every word the main
// CPU reads (sound RAM, registers), what the sound CPU's program leaves in the sound RAM, the number of interrupts it
// counted, and that an access shown to the sound RAM stays as it is until its answer. docs/aica.md 8.4.
#ifdef SDR
// the sound RAM behind the SDRAM controller and a chip model (rtl/mem/dc_sdram.sv, sim/mem/sdram_chip.h)
#include "Vaica_sdr.h"
#include "Vaica_sdr___024root.h"
#include "Vaica_sdr_aica_sdr.h"
#ifdef NOFX
#include "Vaica_sdr_aica_top__F0.h"                // (aica_top with FX = 0 is a parametrised copy)
#define Vaica_sdr_aica_top Vaica_sdr_aica_top__F0
#else
#include "Vaica_sdr_aica_top.h"
#endif
#include "sdram_chip.h"
#define Vaica_top Vaica_sdr
#define Vaica_top_aica_top Vaica_sdr_aica_top
#define RV(x) x
#define ROOT_INST aica_sdr->u_aica
#else
#include "Vaica_top.h"
#include "Vaica_top___024root.h"
#include "Vaica_top_aica_top.h"
#define RV(x) x
#define ROOT_INST aica_top
#endif
#ifdef NOFX
#define DSP_RUN 0                                  // aica_top with FX = 0: no effects DSP, no output mixer for it (docs/audio-cuts.md)
#else
#define DSP_RUN R->RV(g_fx__DOT__u_dsp__DOT__run)
#endif
#include "aica_model.h"
#include "aica_dsp_model.h"
#include "aica_mix_model.h"
#include <cstdio>
#include <cstdlib>

static uint64_t rs = 1;
static uint32_t rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)(rs >> 16); }
static unsigned rn(unsigned n) { return rnd() % n; }

static Vaica_top *top;
static Vaica_top_aica_top *R;
static AicaModel *cm;
static DspModel *dm;
static MixModel *xm;
#ifdef SDR
static SdramChip chip;
static std::vector<uint16_t> shadow;                 // the sound RAM as a plain memory would hold it: a write lands when it is answered
static long chip_err = 0, sdr_lat_sum = 0, sdr_lat_n = 0, sdr_lat_max = 0, sdr_t0 = -1;
struct RamProxy { uint16_t &operator[](size_t i) { return chip.mem[SdramChip::k_snd(i)]; } } ram;   // the sound RAM is the chip's bank 3
#else
static std::vector<uint16_t> ram(1 << 20, 0);       // the sound RAM
#endif
static uint16_t regw[0x1000];                       // the registers as written
static uint8_t  sh[0x10000];                        // what the main CPU wrote from 0x40000
static uint64_t nclk = 0;
static bool     bad = false, live = false, smp_seen = false, smp_prev = false, arm_on = false, s_acked = false, mono = false;
static int      lat = -1, maxlat = 0;
static unsigned p_key = 0, p_wd = 0, run_low = 0;
static long     age = 0, worst_pass = 0, nsamp = 0, ticks_arm = 0, sounding = 0, wet = 0;
static int32_t  bus[16];
static int      sums[16], fx_l = 0, fx_r = 0;
static int16_t  cd_l = 0, cd_r = 0;
static uint32_t s_rd = 0;

static FILE *accl = nullptr;
static void fail(const char *what, long long a = 0, long long b = 0) {
    if (!bad) fprintf(stderr, "DIFFERENCE at clock %llu (sample %ld, %ld clocks in): %s (%llx, expected %llx)\n",
                      (unsigned long long)nclk, nsamp, age, what, a, b);
    bad = true;
}
#define CMP(what, a, b) do { if ((long long)(a) != (long long)(b)) fail(what, (long long)(a), (long long)(b)); } while (0)

// a sample starts: the models' sample, in the order of the machine. The DSP works on the sends of the sample before;
// the output mixer's sums of this sample are what the channels' next sample starts from
static void on_tick() {
    if (nsamp && !smp_seen) fail("the channels were not done at the next sample");
    if (DSP_RUN) fail("the DSP's steps were not over at the next sample");
    if (nsamp) dm->end_sample(bus); else memcpy(dm->mixs, bus, sizeof bus);
    memset(bus, 0, sizeof bus); memset(sums, 0, sizeof sums);
    cm->fx_l = fx_l; cm->fx_r = fx_r; cm->sample();
    for (unsigned n = 0; n < 128; n++) { dm->fetch(n); dm->exec(); }
    dm->ops.clear();
    int32_t l, r; xm->mix(dm->efreg, cd_l, cd_r, mono, l, r); fx_l = l; fx_r = r;
#ifdef NOFX
    fx_l = fx_r = 0; l = r = 0;                    // no effects, no CD in the mix
#endif
    wet += l != 0 || r != 0;
    smp_seen = false; nsamp++; if (arm_on) ticks_arm++;
}
static void on_sample() {
    CMP("left output", (int16_t)top->out_l, cm->out_l); CMP("right output", (int16_t)top->out_r, cm->out_r);
    for (unsigned i = 0; i < 16; i++) CMP("a send's sum", sums[i], cm->mixs[i]);
    sounding += cm->out_l != 0 || cm->out_r != 0;
    if (age > worst_pass) worst_pass = age;
    smp_seen = true;
}

static void clk() {
    // the sound RAM: the answer after a wait, the data with it
#ifdef SDR
    {   // the chip sees the pads as the controller drove them in the last clock
        uint16_t dq = 0;
        chip.step((long)nclk, top->pad_cke, top->pad_ras_n, top->pad_cas_n, top->pad_we_n, top->pad_ba, top->pad_a, top->pad_dqm, top->pad_dq_oe, top->pad_dq_o, dq,
                  [&](const char *e) { if (chip_err++ < 5) fprintf(stderr, "SDRAM chip: %s\n", e); });
        top->pad_dq_i = dq;
    }
    top->eval();
    if (accl && R->ram_ack) fprintf(accl, "%c %05x %04x\n", R->ram_we ? 'W' : 'R', R->ram_addr, R->ram_we ? R->ram_wdata : R->ram_rdata);
    if (R->ram_ack && R->ram_we && !shadow.empty()) {
        uint16_t &w = shadow[R->ram_addr], mk = (R->ram_be & 1 ? 0xff : 0) | (R->ram_be & 2 ? 0xff00 : 0);
        w = (w & ~mk) | (R->ram_wdata & mk);
    }
    if (R->ram_ack && !R->ram_we && !shadow.empty() && R->ram_rdata != shadow[R->ram_addr]) fail("a sound RAM read gave another word than a plain memory's", R->ram_rdata, shadow[R->ram_addr]);
    if (R->ram_ack && !R->ram_we) {                    // a read's word must be the chip's
        sdr_lat_n++;
        if (R->ram_rdata != chip.mem[SdramChip::k_snd(R->ram_addr)]) fail("a sound RAM read gave another word than the chip's", R->ram_rdata, chip.mem[SdramChip::k_snd(R->ram_addr)]);
    }
    if (R->ram_req && sdr_t0 < 0) sdr_t0 = (long)nclk;
    if (R->ram_ack) { long l = (long)nclk - sdr_t0; sdr_lat_sum += l; if (l > sdr_lat_max) sdr_lat_max = l; sdr_t0 = -1; }
#else
    top->ram_ack = 0; top->ram_rdata = (uint16_t)rnd();
    top->eval();
    if (top->ram_req) {
        unsigned key = top->ram_addr | top->ram_we << 20 | top->ram_be << 21;
        if (lat < 0) { lat = getenv("LATFIX") ? atoi(getenv("LATFIX")) : rn(maxlat + 1); /* an experiment: LATDSP / LATCH = other waits for the DSP and for the channels */
            if (getenv("LATDSP") && getenv("LATCH") && !R->c_gnt) lat = atoi(getenv(R->o_dsp ? "LATDSP" : "LATCH"));
            if (getenv("LATMIX")) { int a = atoi(getenv("LATMIX")); lat = a + (rn(2) ? 4 : 0); }          // 6 or 10, say
            if (getenv("LATCPU") && R->c_gnt) lat = atoi(getenv("LATCPU"));
            p_key = key; p_wd = top->ram_wdata; }
        else if (key != p_key || (top->ram_we && top->ram_wdata != p_wd)) fail("an access to the sound RAM changed before its answer", key, p_key);
        if (lat == 0) {
            uint16_t &w = ram[top->ram_addr], mk = (top->ram_be & 1 ? 0xff : 0) | (top->ram_be & 2 ? 0xff00 : 0);
            top->ram_ack = 1; top->ram_rdata = w;
            if (accl) fprintf(accl, "%c %05x %04x\n", top->ram_we ? 'W' : 'R', top->ram_addr, top->ram_we ? top->ram_wdata : w);
            if (top->ram_we) w = (w & ~mk) | (top->ram_wdata & mk);
        }
        lat--;
        top->eval();
    } else if (lat >= 0) fail("an access to the sound RAM was taken back");
#endif
    bool tick = R->RV(u_reg__DOT__tick);
    if (live) {
        if (tick) on_tick();
        if (R->RV(u_chan__DOT__mix_we)) {
            int v = (int)(R->RV(u_chan__DOT__mix_val) << 11) >> 11; unsigned s = R->RV(u_chan__DOT__mix_sel);
            sums[s] += v; DspModel::send(bus, s, v);
        }
        if (top->smp_valid && !smp_prev) on_sample();
    }
    smp_prev = top->smp_valid;
    age = tick ? 0 : age + 1; run_low = DSP_RUN ? 0 : run_low + 1;
    s_acked = top->s_ack; s_rd = top->s_rdata;
    top->clk = 1; top->eval(); top->clk = 0; top->eval(); nclk++;
}
// one clock of reset, in any clock
static void reset() {
    top->rst = 1; clk(); top->rst = 0;
    lat = -1; age = 0; smp_seen = false; run_low = 0; nsamp = 0; fx_l = fx_r = 0;
    memset(bus, 0, sizeof bus); memset(sums, 0, sizeof sums); memset(regw, 0, sizeof regw);
}
// the main CPU's side: sel 0 the registers, 1 the clock, 2 the sound RAM
static uint32_t sbus(bool we, unsigned sel, unsigned a, unsigned be, uint32_t d) {
    top->s_req = 1; top->s_we = we; top->s_sel = sel; top->s_addr = a >> 2; top->s_be = be; top->s_wdata = d;
    unsigned n = 0;
    do { clk(); if (++n > 100000) { fail("no answer to the main CPU"); break; } } while (!s_acked);
    top->s_req = 0; top->s_we = rn(2); top->s_sel = rn(3); top->s_addr = rnd(); top->s_be = rn(16); top->s_wdata = rnd();
    return s_rd;
}
// The models take a register's write between two samples; the machine takes it when it comes. So the writes that the
// models see are made when the sample's work is over: the channels done, the DSP's steps and the output mix ended
#ifdef SDR
static bool window() { return smp_seen && run_low >= 48 && age <= 2150; }     // (an access of the sound CPU's behind the SDRAM takes longer: the write must still land before the next sample)
#else
static bool window() { return smp_seen && run_low >= 48 && age <= 2240; }
#endif
static void cfg(unsigned a, unsigned v, unsigned be = 3) {
    while (!window() && !bad) clk();
    uint16_t mk = (be & 1 ? 0xff : 0) | (be & 2 ? 0xff00 : 0);
    sbus(true, 0, a, be | rn(4) << 2, rnd() << 16 | (v & mk) | (rnd() & ~mk & 0xffff));
    uint16_t &w = regw[a >> 2]; w = (w & ~mk) | (v & mk);
    if (a < 0x2000) {
        unsigned c = a >> 7, r = (a >> 2) & 31;
        if (r < 18) cm->write(c, r, (cm->reg[c][r] & ~mk & (r ? 0xffff : 0x7fff)) | (v & mk));
    } else if (a < 0x2048) xm->write(a, be, v);
    else if (a == 0x2800) { cm->mvol = w & 15; cm->mono = mono = w >> 15; }
    else if (a == 0x2804) { dm->rbl = (w >> 13) & 3; dm->rbp = w & 0x3ff; }
    else if (a >= 0x3000 && a < 0x3c00) dm->write(a, be, v);
}
static unsigned rate() { unsigned k = rn(8); return k == 0 ? 0 : k < 4 ? 20 + rn(12) : rn(32); }
// a channel register's value, biased to what makes sound; the samples are in the upper half of the sound RAM
static unsigned regval(unsigned r) {
    switch (r) {
        case 0: return (rn(2) << 14) | (rn(8) == 0) << 10 | (rn(4) != 0) << 9 | (rn(8) < 3 ? 0 : rn(8) < 4 ? 1 : rn(16) ? 2 : 3) << 7 | (0x10 + rn(14));
        case 1: return rnd() & 0xffff;
        case 2: return rn(4) ? rn(64) : rn(8) ? rn(600) : rnd() & 0xffff;
        case 3: return rn(8) ? 2 + rn(600) : rnd() & 0xffff;
        case 4: return rate() << 11 | rate() << 6 | rn(2) << 5 | (rn(4) ? 24 + rn(8) : rn(32));
        case 5: return rn(2) << 14 | (rn(3) ? 15 : rn(16)) << 10 | rn(32) << 5 | rate();
        case 6: return (rn(4) ? (rn(5) + 14) & 15 : rn(16)) << 11 | rn(2048);
        case 7: return rn(4) == 0 ? rnd() & 0xfc00 : rnd() & 0xffff;
        case 8: return rn(3) ? 0 : rn(256);
        case 9: return (rn(4) ? 12 + rn(4) : rn(16)) << 8 | (rn(3) ? rn(32) : 0) | rn(8) << 5;
        case 10: return (rn(3) ? rn(24) : rn(256)) << 8 | rn(2) << 7 | (rn(8) == 0) << 6 | (rn(2)) << 5 | rn(32);
        case 16: case 17: return rate() << 8 | rate();
        default: return rn(4) ? 0x1000 + rn(0x1000) : rn(0x2000);
    }
}
// sim/aica/top_prog.S
static const uint32_t PROG[] = {
    0xea00000e, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xe3a08502, 0xe3888b0a,
    0xe3a09b01, 0xe58890a4, 0xe3a0a902, 0xe59a9000, 0xe2899001, 0xe58a9000, 0xe25ef004, 0xe3a04502, 0xe3844b0a,
    0xe3a01b01, 0xe58410a4, 0xe584109c, 0xe10f0000, 0xe3c00040, 0xe129f000, 0xe3a00a01, 0xe3a01000, 0xe4801004,
    0xe5401003, 0xe5102004, 0xe5503002, 0xe0822183, 0xe5943008, 0xe0822003, 0xe5d43000, 0xe0822003, 0xe4802004,
    0xe08212e1, 0xe3500b06, 0x1afffff2, 0xe3a01001, 0xe3a00902, 0xe5801004, 0xeafffffe};
static uint32_t ram32(unsigned a) { return ram[a >> 1] | (uint32_t)ram[(a >> 1) + 1] << 16; }

int main(int argc, char **argv) {
    unsigned seed = argc > 1 ? atoi(argv[1]) : 1; long n = argc > 2 ? atol(argv[2]) : 250;
    rs = 0x9e3779b97f4a7c15ull * (seed + 1); for (int i = 0; i < 8; i++) rnd();
    if (getenv("LOGACC")) accl = fopen(getenv("LOGACC"), "w");
    top = new Vaica_top; R = top->rootp->ROOT_INST;
    static const int lats[] = {0, 1, 2, 4};
    maxlat = lats[rn(4)];
    if (getenv("MAXLAT")) maxlat = atoi(getenv("MAXLAT"));          // an experiment: the sound RAM's waits up to this many clocks
    top->clk = 0; top->s_req = 0; top->rtc_set = 0; top->cd_l = top->cd_r = 0;
    reset();
    cm = new AicaModel; dm = new DspModel; xm = new MixModel; cm->mvol = 0;
    live = true;
    // 1. every register that a block keeps in a RAM of its own full of other values (the channels with their key
    //    bit, the effect levels at their highest, DSP steps that write nothing), then a reset in any clock
    for (unsigned c = 0; c < 64; c++) for (unsigned r = 0; r < 18; r++) cfg(c << 7 | r << 2, r ? regval(r) : (regval(0) & 0x7fff) | 0x4000);
    for (unsigned i = 0; i < 18; i++) cfg(0x2000 + 4 * i, 0x0f00 | rn(32));
    for (unsigned i = 0; i < 192; i++) cfg(0x3000 + 4 * i, rnd() & 0xffff);
    static const uint16_t SAFE[] = {0xfeff, 0xffbf, 0xafff, 0xffff};                // no TWT, IWT, MWT or EWT
    for (unsigned i = 0; i < 512; i++) cfg(0x3400 + 4 * i, rnd() & SAFE[i & 3]);
    for (unsigned i = rn(3000); i; i--) clk();
    reset();
    cm = new AicaModel; dm = new DspModel; xm = new MixModel; cm->mvol = 0; mono = false;
    for (unsigned i = 0x80000; i < 0x100000; i++) { ram[i] = rnd(); cm->ram[2 * i] = ram[i]; cm->ram[2 * i + 1] = ram[i] >> 8; }
#ifdef SDR
    shadow.resize(1 << 20); for (unsigned i = 0; i < (1u << 20); i++) shadow[i] = ram[i];
#endif
    top->cd_l = cd_l = rnd(); top->cd_r = cd_r = rnd();
    // 2. the main CPU's interrupt line and the clock
    sbus(true, 0, 0x28bc, 15, 0x7ff); sbus(true, 0, 0x28b4, 15, 0x400);
    do clk(); while (age != 3);
    CMP("the main CPU's line after a sample", top->sh4_irq, 1); CMP("MCIPD", sbus(false, 0, 0x28b8, 15, 0) & 0x400, 0x400);
    sbus(true, 0, 0x28b4, 15, 0); clk(); CMP("the main CPU's line, not enabled", top->sh4_irq, 0);
    top->rtc_set = 1; top->rtc_val = 0x12345678; clk(); top->rtc_set = 0;
    CMP("the clock's high half", sbus(false, 1, 0, 15, 0), 0x1234); CMP("the clock's low half", sbus(false, 1, 4, 15, 0), 0x5678);
    // The channels' LFOs are not reset, and they go on while the registers are being cleared after it (docs/aica.md
    // 8.3): the model takes them from the machine here, once, between two samples
    while (!window() && !bad) clk();
#ifndef NOLFO
    for (unsigned c = 0; c < 64; c++) { unsigned q = R->RV(u_chan__DOT__u_st__DOT__g_blk__BRA__0__KET____DOT__u__DOT__m)[c]; cm->ch[c].lfo_phase = q >> 10 & 0xff; cm->ch[c].lfo_cnt = q & 0x3ff; }
#endif
    // 3. the registers: some channels (never the first and the last), the effect levels (the CD's in the odd seeds),
    //    the ring at 0x80000, a DSP program in steps 4-119 with coefficients for 8-115 and 60 of the 64 addresses
    unsigned nch = 4 + rn(13);
    cfg(0x2800, 0x000f | rn(2) << 15); cfg(0x2804, rn(4) << 13 | 0x100);
    for (unsigned c = 1; c <= nch; c++) for (unsigned r = 0; r < 18; r++) cfg(c << 7 | r << 2, regval(r) & (r ? 0xffff : 0x7fff));
    for (unsigned i = 0; i < (seed & 1 ? 18u : 16u); i++) cfg(0x2000 + 4 * i, (rn(4) ? 8 + rn(8) : rn(16)) << 8 | rn(32));
    for (unsigned i = 8; i < 116; i++) cfg(0x3000 + 4 * i, rnd() & 0xffff);
    for (unsigned i = 0; i < 60; i++) cfg(0x3200 + 4 * i, rnd() & 0xffff);
    for (unsigned i = 16; i < 480; i++) cfg(0x3400 + 4 * i, rnd() & 0xffff);
    cfg(1 << 7, cm->reg[1][0] | 0x8000, 2);
    // the sound CPU's program, and its reset released
    for (unsigned i = 0; i < sizeof PROG / 4; i++) sbus(true, 2, 4 * i, 15, PROG[i]);
    sbus(true, 0, 0x2c00, 15, 0); arm_on = true;
    // 4. the run: the main CPU reads and writes the sound RAM and reads registers at any time, and changes them
    //    between samples
    long first = nsamp, reads = 0;
    while (!bad && (nsamp < first + n || ram32(0x8004) != 1)) {
        if (nsamp > first + n + 600) { fprintf(stderr, "FAIL: the sound CPU's program did not end\n"); bad = true; break; }
        unsigned k = rn(100);
        if (k < 30) for (unsigned i = rn(40); i; i--) clk();
        else if (k < 60) {
            unsigned o = 4 * rn(0x4000), be = rn(4) ? 15 : rn(16); uint32_t d = rnd();
            if (rn(2)) { sbus(true, 2, 0x40000 + o, be, d); for (unsigned b = 0; b < 4; b++) if (be >> b & 1) sh[o + b] = d >> (8 * b); }
            else {
                uint32_t v = sbus(false, 2, 0x40000 + o, be, d); reads++;
                for (unsigned b = 0; b < 4; b++) if (be >> b & 1) CMP("a byte read from the sound RAM", (v >> (8 * b)) & 0xff, sh[o + b]);
            }
        } else if (k < 78) {
            unsigned a = rn(2) ? rn(64) << 7 | rn(18) << 2 : rn(2) ? 0x2000 + 4 * rn(18) : rn(8) ? 0x3000 + 4 * rn(0x300) : 0x2808;
            unsigned e = a == 0x2808 ? 0x0900 : regw[a >> 2] & (a < 0x2000 && (a & 0x7f) == 0 ? 0x7fff : 0xffff);
            unsigned got = sbus(false, 0, a, 3 | rn(4) << 2, 0);
            if (a < 0x2000 && (a & 0x7f) == 0) {        // KYONB reads back as the channel has it: cleared when its voice ended by itself (the model clears it at the start of a sample, the machine
                unsigned c = a >> 7, mb = cm->reg[c][0] & 0x4000;                  // when the channel's turn comes: while the two differ, either is right)
                if (mb != (e & 0x4000)) { if ((got & 0x4000) == 0 || (got & 0x4000) == (e & 0x4000)) got = (got & ~0x4000u) | (e & 0x4000); }
                else e = (e & ~0x4000u) | mb;
            }
            CMP("a register read", got, e); reads++;
        } else if (k < 96) {
            unsigned c = 1 + rn(nch), r = rn(18);
            if (rn(4)) cfg(c << 7 | r << 2, (regval(r) & (r ? 0xffff : 0x7fff)) | (r == 0 && rn(3) == 0 ? 0x8000 : 0), rn(4) ? 3 : 1 + rn(2));
            else cfg(0x2000 + 4 * rn(seed & 1 ? 18 : 16), rn(16) << 8 | rn(32), rn(4) ? 3 : 1 + rn(2));
        } else if (k < 98) {
            while (!window() && !bad) clk();
            top->cd_l = cd_l = rnd(); top->cd_r = cd_r = rnd();
        } else cfg(0x2800, (rn(3) ? 15 : rn(16)) | rn(2) << 15, rn(4) ? 3 : 1 + rn(2));
    }
    // what is left in the sound RAM, once the sample's DSP steps are done: the DSP's ring, the main CPU's part, the
    // sound CPU's
    while (!window() && !bad) clk();
    #ifndef NOFX
    for (unsigned i = 0x40000; i < 0x50000 && !bad; i++) CMP("the DSP's ring", ram[i], dm->ram[i]);
#endif
    for (unsigned o = 0; o < 0x10000 && !bad; o += 2) CMP("the main CPU's part of the sound RAM", ram[(0x40000 + o) >> 1], sh[o] | sh[o + 1] << 8);
    uint32_t r1 = 0;
    for (unsigned a = 0x1000; a < 0x1800 && !bad; a += 8) {
        uint32_t w0 = (r1 & ~0xff00u) | (r1 & 0xff) << 8, r2 = w0 + (((w0 >> 16) & 0xff) << 3) + 0x0900 + 0x10;
        CMP("the sound CPU's first word", ram32(a), w0); CMP("the sound CPU's second word", ram32(a + 4), r2);
        r1 = r2 + (r1 >> 5 | r1 << 27);
    }
    long cnt = ram32(0x8000);
    if (!bad && (cnt > ticks_arm || cnt < ticks_arm - 4)) fail("the interrupts the sound CPU counted", cnt, ticks_arm);
    if (bad) { printf("seed %u: DIFFERENCE\n", seed); return 1; }
    printf("seed %u: equal, %ld samples (%ld with sound, %ld with effects or CD), %u channels, answers within %d clocks, channels done by clock %ld, "
           "%ld reads, %ld interrupts counted of %ld\n", seed, nsamp, sounding, wet, nch, maxlat, worst_pass, reads, cnt, ticks_arm);
    return 0;
}
