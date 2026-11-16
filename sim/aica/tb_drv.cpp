// tb_drv.cpp : rtl/aica/aica_top.sv running a real game's sound driver.
//   Vaica_drv <sound RAM image (2 MiB, as the main CPU sees it)> [clocks=60000000] [watch word addresses...]
// The image is a dump of the sound RAM taken when the game released the sound CPU's reset (the reference emulator, FCRUN). The
// bench releases the reset as the main CPU does (a write of 0 to the register at 0x2C00) and runs; it prints every change of the
// watched words (sound RAM byte addresses, default 0x13a00 0x13a18 0x13a38: the counters and the flag Sonic Adventure's main CPU waits on).
// Not a comparison with a model: it shows what the sound CPU of this RTL does with a real program.
#include "Vaica_top.h"
#include "Vaica_top___024root.h"
#include "Vaica_top_aica_top.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <map>
#include <algorithm>

static Vaica_top *top;
static std::vector<uint16_t> ram(1 << 20, 0);
static uint64_t nclk = 0;
static int lat = -1;
static FILE *pcm = nullptr;
static long nsamp = 0, nsnz = 0; static int maxabs = 0;
struct Wr { long dt; char kind; unsigned off; uint32_t data; std::vector<uint8_t> bytes; };
static std::vector<Wr> replay; static size_t rpos = 0;      // the main CPU's writes to the sound RAM, in samples since the sound CPU's reset was released
static std::map<uint32_t, long> fetches;       // the sound CPU's instruction fetches (word addresses) since the reset's release
static long fiqs = 0; static bool fiq_p = false, track = false;

static void clk() {
    top->clk = 0; top->ram_ack = 0; top->ram_rdata = 0xdead;
    top->eval();
    if (top->ram_req) {
        if (lat < 0) lat = 3;                                  // a plain RAM that answers 3 clocks after the request
        if (lat == 0) {
            uint16_t &w = ram[top->ram_addr];
            uint16_t mk = (top->ram_be & 1 ? 0xff : 0) | (top->ram_be & 2 ? 0xff00 : 0);
            top->ram_ack = 1; top->ram_rdata = w;
            if (top->ram_we) w = (w & ~mk) | (top->ram_wdata & mk);
            lat = -1;
        } else lat--;
    }
    top->eval();
    top->clk = 1; top->eval();
    nclk++;
    nsamp += top->smp_valid;
    if (top->smp_valid) { int l = (int16_t)top->out_l, r = (int16_t)top->out_r; if (pcm) { int16_t lr[2] = { (int16_t)l, (int16_t)r }; fwrite(lr, 2, 2, pcm); } if (l || r) nsnz++; if (abs(l) > maxabs) maxabs = abs(l); if (abs(r) > maxabs) maxabs = abs(r); }
    if (track) {
        auto *r = top->rootp->aica_top;
        if (r->m_req && r->m_fetch) fetches[r->m_addr]++;
        bool fq = r->fiq; if (fq && !fiq_p) fiqs++; fiq_p = fq;
        if (r->m_req && !r->m_fetch && r->m_ack) {
            uint32_t ad = r->m_addr & 0xffffff;
            static int shown = 0;
            if (ad >= 0x802800 && ad < 0x802e00 && shown < 90) {
                printf("clock %9llu ARM %s %06x %s %08x\n", (unsigned long long)nclk, r->m_we ? "W" : "R", ad, r->m_we ? "<-" : "->",
                       r->m_we ? (uint32_t)r->m_wdata : (uint32_t)r->c_rdata);
                shown++;
            }
        }
    }
}

static void main_write(unsigned sel, unsigned byte_addr, uint32_t data, unsigned be);
static void apply_replay() {
    while (rpos < replay.size() && replay[rpos].dt <= nsamp) {
        const Wr &w = replay[rpos++];
        if (w.kind == 'R') { main_write(0, w.off, w.data, 0xf); continue; }      // a register of the AICA (the sound CPU's reset, the interrupts...)
        for (size_t b = 0; b < w.bytes.size(); b++) {
            unsigned o = w.off + (unsigned)b; uint8_t v = w.bytes[b];
            uint16_t &h = ram[o / 2];
            h = (o & 1) ? (h & 0x00ff) | v << 8 : (h & 0xff00) | v;
        }
    }
}

static void main_write(unsigned sel, unsigned byte_addr, uint32_t data, unsigned be) {
    top->s_req = 1; top->s_we = 1; top->s_sel = sel; top->s_addr = byte_addr >> 2; top->s_wdata = data; top->s_be = be;
    for (int i = 0; i < 4000; i++) { clk(); if (top->s_ack) break; }
    top->s_req = 0; clk(); clk();
}

static uint32_t main_read(unsigned sel, unsigned byte_addr, unsigned be) {
    top->s_req = 1; top->s_we = 0; top->s_sel = sel; top->s_addr = byte_addr >> 2; top->s_wdata = 0; top->s_be = be;
    uint32_t v = 0xdeadbeef;
    for (int i = 0; i < 4000; i++) { clk(); if (top->s_ack) { v = top->s_rdata; break; } }
    top->s_req = 0; clk(); clk();
    return v;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage: Vaica_drv <image> [clocks] [byte addresses]\n"); return 2; }
    long total = argc > 2 ? atol(argv[2]) : 60000000;
    std::vector<unsigned> watch;
    for (int i = 3; i < argc; i++) watch.push_back((unsigned)strtoul(argv[i], nullptr, 0));
    if (watch.empty()) watch = {0x13a00, 0x13a18, 0x13a38};
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror(argv[1]); return 2; }
    std::vector<uint8_t> img(2 << 20);
    size_t n = fread(img.data(), 1, img.size(), f); fclose(f);
    for (size_t i = 0; i + 1 < n; i += 2) ram[i / 2] = img[i] | img[i + 1] << 8;
    top = new Vaica_top;
    if (getenv("PCMOUT")) pcm = fopen(getenv("PCMOUT"), "wb");
    top->rst = 1; top->s_req = 0; top->s_we = 0; top->s_sel = 0; top->s_be = 0; top->s_addr = 0; top->s_wdata = 0; top->ram_ack = 0;
    top->cd_l = 0; top->cd_r = 0; top->rtc_set = 0; top->rtc_val = 0;
    for (int i = 0; i < 16; i++) clk();
    top->rst = 0;
    for (int i = 0; i < 40000; i++) clk();                    // the registers' copies are cleared through the bus after the reset
    uint16_t before[8];
    auto peek = [&](unsigned a) -> uint32_t { return ram[a / 2] | (uint32_t)ram[a / 2 + 1] << 16; };
    printf("start: ram[0]=%08x, watched:", peek(0));
    for (unsigned a : watch) printf(" %05x=%08x", a, peek(a));
    printf("\n");
    (void)before;
    printf("RTC reads after reset (main CPU port, select 1): +0 %08x  +4 %08x  +8 %08x\n", main_read(1, 0x710000, 0xf), main_read(1, 0x710004, 0xf), main_read(1, 0x710008, 0xf));
    printf("reg 0x2c00 after reset: %08x (Flycast reads 0 here at boot); 0x2800: %08x\n", main_read(0, 0x2c00, 0xf), main_read(0, 0x2800, 0xf));
    track = true;
    main_write(0, 0x2c00, 0x0000, 3);                          // the sound CPU's reset released
    printf("reset released at clock %llu\n", (unsigned long long)nclk);
    std::vector<uint32_t> last(watch.size());
    for (size_t i = 0; i < watch.size(); i++) last[i] = peek(watch[i]);
    int lines = 0;
    if (getenv("REPLAY")) {
        FILE *rf = fopen(getenv("REPLAY"), "r"); long maxdt = getenv("REPLAY_MAX") ? atol(getenv("REPLAY_MAX")) : (1L << 60);
        static char buf[1 << 20]; long dt; char k; unsigned off;
        while (rf && fgets(buf, sizeof buf, rf)) {
            char hexs[1 << 19]; unsigned long val;
            if (sscanf(buf, "%ld %c %u %s", &dt, &k, &off, hexs) != 4) continue;
            if (dt > maxdt) break;
            Wr w; w.dt = dt; w.kind = k; w.off = off; w.data = 0;
            if (k == 'R') { w.data = (uint32_t)strtoul(hexs, nullptr, 16); }
            else { for (size_t i = 0; hexs[i] && hexs[i + 1]; i += 2) { char t[3] = {hexs[i], hexs[i + 1], 0}; w.bytes.push_back((uint8_t)strtoul(t, nullptr, 16)); } }
            (void)val;
            replay.push_back(std::move(w));
        }
        if (rf) fclose(rf);
        printf("replaying %zu main CPU writes (up to %ld samples)\n", replay.size(), maxdt);
    }
    for (long c = 0; c < total; c++) {
        clk();
        if ((c & 0xff) == 0) apply_replay();
        if ((c & 0x3ff) == 0)
            for (size_t i = 0; i < watch.size(); i++) {
                uint32_t v = peek(watch[i]);
                if (v != last[i]) {
                    if (lines++ < 400000) printf("clock %9llu (sample %6ld): %05x = %08x\n", (unsigned long long)nclk, nsamp, watch[i], v);
                    last[i] = v;
                }
            }
    }
    {
        std::vector<std::pair<long, uint32_t>> v;
        for (auto &kv : fetches) v.push_back({kv.second, kv.first});
        std::sort(v.rbegin(), v.rend());
        printf("fetched addresses (most fetched): ");
        for (size_t i = 0; i < v.size() && i < 14; i++) printf(" %06x x%ld", v[i].second, v[i].first);
        printf("\nFIQ rising edges: %ld\n", fiqs);
    }
    printf("ram: c38=%08x (flags c38 c39 c3a bytes) 13418=%08x 13000=%08x 13004=%08x\n", peek(0xc38), peek(0x13418), peek(0x13000), peek(0x13004));
    printf("RTC at the end (clock %llu): +0 %08x +4 %08x\n", (unsigned long long)nclk, main_read(1, 0x710000, 0xf), main_read(1, 0x710004, 0xf));
    printf("output samples non-zero: %ld of %ld (largest |value| %d)\n", nsnz, nsamp, maxabs);
    if (pcm) fclose(pcm);
    printf("end: clock %llu, samples %ld, watched:", (unsigned long long)nclk, nsamp);
    for (unsigned a : watch) printf(" %05x=%08x", a, peek(a));
    printf("\n");
    return 0;
}
