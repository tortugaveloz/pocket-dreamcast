// tb_video: gpu_video (sync generator + frame-buffer read-out) against video_model.h.
// Random register settings and random frame-buffer contents, then the console's modes with a slow memory; every pixel
// enable, pixel, sync, interrupt and the status register are compared on every clock.
//   Vgpu_video [+seed=N] [+n=configs] [+directed=0/1] [+v=1]
#include "Vgpu_video.h"
#include "verilated.h"
#include "video_model.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>

static Vgpu_video *d;
static VideoModel m;
static std::vector<uint8_t> vram(8 << 20);
static std::mt19937 rng;
static unsigned rnd(unsigned n) { return n ? rng() % n : 0; }
static uint64_t clocks = 0, ticks = 0, pics = 0, errors = 0, reqs = 0, busy = 0;
static bool verbose = false;
// memory
static struct { bool on; int lat; uint32_t addr; int beat; int n; } rq;
static uint64_t longs = 0;
static int maxlat = 3, rdy_pct = 75, gap_pct = 10;
static bool chk_uf = true;

static bool expect_uf = false;
static uint64_t de_from = 0;
#include <map>
#include <string>
static std::map<std::string, uint64_t> by_kind;    // (+kinds=1: the errors counted by kind, all configurations run)
static void fail(const char *what, uint64_t got, uint64_t exp) {
    if (expect_uf) return;
    by_kind[what]++;
    if (errors < 20) printf("ERROR clock %llu tick %llu: %s got %llx expected %llx (hc %u vc %u lc %u field %d)\n",
        (unsigned long long)clocks, (unsigned long long)ticks, what, (unsigned long long)got, (unsigned long long)exp,
        m.hc, m.vc, m.lc, m.field);
    errors++;
}
static void step() {
    // memory inputs of this clock
    d->vm_ready = (int)rnd(100) < rdy_pct;
    d->vm_valid = 0; d->vm_last = 0;
    if (rq.on) {
        busy++;
        if (rq.lat > 0) rq.lat--;
        else if ((int)rnd(100) >= gap_pct) {
            uint32_t a = ((rq.addr + rq.beat) & 0xFFFFF) << 3; uint64_t v; memcpy(&v, &vram[a], 8);
            d->vm_valid = 1; d->vm_data = v; d->vm_last = rq.beat == rq.n - 1; rq.beat++;
        }
    }
    d->eval();
    bool acc = !rq.on && d->vm_req && d->vm_ready;
    if (rq.on && d->vm_req) fail("request during a burst", 1, 0);
    bool done = d->vm_valid && d->vm_last;
    uint32_t addr = d->vm_addr;
    d->clk = 1; d->eval(); d->clk = 0; d->eval();
    if (done) rq.on = false;
    if (acc) {
        rq.on = true; rq.lat = rnd(maxlat + 1); rq.addr = addr; rq.beat = 0; reqs++;
        rq.n = d->vm_long ? 32 : 4;
        if (d->vm_long) { longs++; if (addr & 31) fail("a long request not 256-byte aligned", addr, 0); }
    }
    clocks++;
    if (d->rst) return;
    bool ce = m.ce;
    m.clock();
    if (ce) { m.tick(); ticks++; pics += m.o_pic; }
    if (d->vid_ce != ce) fail("vid_ce", d->vid_ce, ce);
#ifndef DECOUPLED   // (-DDECOUPLED, with -GXSH=3: the status and interrupts follow the lengthened frame of the CPU's generator, the picture and syncs the standard one)
    if (d->irq_vin != (ce && m.o_vin)) fail("irq_vin", d->irq_vin, ce && m.o_vin);
    if (d->irq_vout != (ce && m.o_vout)) fail("irq_vout", d->irq_vout, ce && m.o_vout);
    if (d->irq_hbl != (ce && m.o_hbi)) fail("irq_hbl", d->irq_hbl, ce && m.o_hbi);
#endif
    if (ce) {
        if (d->vid_hs != m.o_hs) fail("hs", d->vid_hs, m.o_hs);
        if (d->vid_vs != m.o_vs) fail("vs", d->vid_vs, m.o_vs);
        if (ticks > de_from && d->vid_de != m.o_de) fail("de", d->vid_de, m.o_de);   // (not in the first 700 pixels after a reset: pic_de is not reset, the old window runs out)
        if (d->vid_field != m.o_field) fail("field", d->vid_field, m.o_field);
        if (d->vid_il != m.o_il) fail("il", d->vid_il, m.o_il);
        if (d->vid_rgb != m.o_rgb) fail(m.o_pic ? "rgb (picture)" : "rgb", d->vid_rgb, m.o_rgb);
#ifndef DECOUPLED
        if (d->status != m.o_status) fail("status", d->status, m.o_status);
#endif
    }
    if (chk_uf && d->underflow) { fail("underflow", 1, 0); chk_uf = false; }
}
static void wreg(uint32_t off, uint32_t v) {
    while (!d->vid_ce) step();
    d->reg_we = 1; d->reg_addr = off >> 2; d->reg_wdata = v; m.write(off, v);
    step();
    d->reg_we = 0;
}
static void reset() {
    d->rst = 1; d->reg_we = 0; rq.on = false;
    for (int i = 0; i < 4; i++) step();
    d->rst = 0;
    de_from = ticks + 700;
    bool pol = m.pol; m = VideoModel(); m.pol = pol; m.vram = vram.data(); chk_uf = true;
}
struct Cfg {
    unsigned hcount, vcount, il, vclk, hbs, hbe, vbs, vbe, hsw, vsw, vin, vout, lcv, hmode, hbi;
    unsigned startx, sy1, sy2, xs, ys, mod, depth, ld, concat, pd, fmode, blankv, pol;
    uint32_t sof1, sof2, border;
    unsigned fields;
};
static void run(const Cfg &c) {
    reset();
    wreg(0x0D8, c.vcount << 16 | c.hcount);
    wreg(0x0D0, 0x100 | c.il << 4);
    wreg(0x0D4, c.hbe << 16 | c.hbs);
    wreg(0x0DC, c.vbe << 16 | c.vbs);
    wreg(0x0E0, rnd(1024) << 22 | rnd(1024) << 12 | c.vsw << 8 | c.hsw);
    wreg(0x0CC, c.vout << 16 | c.vin);
    wreg(0x0C8, c.hbi << 16 | c.hmode << 12 | c.lcv);
    wreg(0x040, c.border);
    wreg(0x0E8, c.pd << 8 | c.fmode << 4 | c.blankv << 3 | c.pol);
    wreg(0x0EC, c.startx);
    wreg(0x0F0, c.sy2 << 16 | c.sy1);
    wreg(0x050, c.sof1);
    wreg(0x054, c.sof2);
    wreg(0x05C, c.mod << 20 | c.ys << 10 | c.xs);
    wreg(0x044, c.vclk << 23 | c.concat << 4 | c.depth << 2 | c.ld << 1 | 1);
    uint64_t t0 = ticks, per = (uint64_t)(c.hcount + 1) * (c.vcount + 1) / (c.il ? 2 : 1);
    while (ticks - t0 < per * c.fields + 10) step();
}
static unsigned npix(const Cfg &c) { unsigned w = c.xs + 1; return c.depth < 2 ? 2 * w : c.depth == 2 ? 4 * w / 3 : w; }
static Cfg random_cfg() {
    Cfg c{};
    c.hcount = 30 + rnd(120); c.il = rnd(2); c.vcount = 6 + rnd(40); c.vclk = rnd(2);
    c.hbs = rnd(c.hcount + 1); c.hbe = rnd(c.hcount + 1); c.vbs = rnd(c.vcount + 1); c.vbe = rnd(c.vcount + 1);
    c.hsw = rnd(4) ? rnd(c.hcount / 2) & 0x7F : rnd(128); c.vsw = rnd(16);
    c.vin = rnd(c.vcount + 2); c.vout = rnd(c.vcount + 2); c.lcv = rnd(c.vcount + 2); c.hmode = rnd(4); c.hbi = rnd(c.hcount + 2);
    unsigned nl = (c.vcount + 1) / (c.il ? 2 : 1);
    c.startx = rnd(8) ? rnd(c.hcount * 2 / 3 + 1) : rnd(c.hcount + 3);
    c.sy1 = rnd(10) ? 1 + rnd(nl / 2 + 1) : rnd(nl + 2); c.sy2 = rnd(10) ? 1 + rnd(nl / 2 + 1) : rnd(nl + 2);
    c.depth = rnd(4); c.ld = rnd(4) == 0; c.concat = rnd(8); c.pd = rnd(3) == 0; c.fmode = rnd(3) ? 0 : rnd(5); c.blankv = rnd(12) == 0;
    c.pol = rnd(4); c.border = rnd(1 << 24);
    c.ys = rnd(nl + 4); c.mod = rnd(4) ? 1 + rnd(8) : rnd(1024);
    c.sof1 = rnd(1 << 21) << 2; c.sof2 = rnd(1 << 21) << 2;
    if (rnd(8) == 0) c.sof1 = 0x7FFFF0 - rnd(64) * 4;       // wraps
    maxlat = rnd(3) == 0 ? 0 : rnd(2) ? 3 : 10; rdy_pct = 50 + rnd(51); gap_pct = rnd(3) ? 0 : 20;
    // a width the memory can deliver and a cut line can drop in time
    c.xs = rnd(4) ? rnd(c.hcount / 2 + 4) : rnd(c.hcount * 2);
    double cpt = c.vclk ? 3.7 : 7.4, lc = (c.hcount + 1) * cpt * (c.il ? 0.5 : 1.0);
    for (;;) {
        unsigned w = c.xs + 1, bursts = (w / 2 + 1 + 3) / 4 + 1;
        bool cut = c.startx + npix(c) * (c.pd + 1) > c.hcount + 1;
        bool ok = bursts * (maxlat + 14.0) < 0.6 * lc && (!cut || (2 * w + 40 < c.startx * (c.vclk ? 3u : 7u) && 2 * w + 40 < lc));
        if (ok || c.xs == 0) break;
        c.xs /= 2;
    }
    c.fields = 3 + rnd(3);
    return c;
}
int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    unsigned seed = 1, n = 300; bool directed = true;
    for (int i = 1; i < argc; i++) {
        sscanf(argv[i], "+seed=%u", &seed); sscanf(argv[i], "+n=%u", &n);
        int x; if (sscanf(argv[i], "+directed=%d", &x) == 1) directed = x; if (sscanf(argv[i], "+v=%d", &x) == 1) verbose = x;
    }
    rng.seed(seed);
    for (auto &b : vram) b = rng();
    d = new Vgpu_video;
    m.pol = POLV;
    unsigned ncut = 0, nil = 0;
    bool kinds = false; for (int i = 1; i < argc; i++) { int x; if (sscanf(argv[i], "+kinds=%d", &x) == 1) kinds = x; }
    for (unsigned i = 0; i < n && (errors == 0 || kinds); i++) {
        Cfg c = random_cfg();
        uint64_t p0 = pics;
        run(c);
        ncut += c.startx + npix(c) * (c.pd + 1) > c.hcount + 1; nil += c.il;
        if (verbose) printf("cfg %u: h %u v %u il %u vclk %u startx %u sy %u/%u xs %u ys %u depth %u ld %u pd %u lat %d: %llu picture pixels, errors %llu\n",
            i, c.hcount, c.vcount, c.il, c.vclk, c.startx, c.sy1, c.sy2, c.xs, c.ys, c.depth, c.ld, c.pd, maxlat,
            (unsigned long long)(pics - p0), (unsigned long long)errors);
    }
    printf("random: %u settings (%u interlaced, %u with cut lines), %llu clocks, %llu pixel enables, %llu picture pixels\n",
        n, nil, ncut, (unsigned long long)clocks, (unsigned long long)ticks, (unsigned long long)pics);
    if (directed && errors == 0) {
        // the console's modes (values of KallistiOS's mode table), a memory as slow as tb_gpu's
        maxlat = 20; rdy_pct = 50; gap_pct = 0;
        struct { const char *name; Cfg c; } dm[] = {
            {"VGA 640x480 565",        {857, 524, 0, 1, 0x345, 0x7E, 0x208, 0x28, 0x3F, 3, 0x208, 0x28, 0, 2, 0x345, 172, 40, 40, 319, 479, 1, 1, 0, 0, 0, 0, 0, 0, 0x200000, 0, 0x102030, 2}},
            {"VGA 640x480 0888",       {857, 524, 0, 1, 0x345, 0x7E, 0x208, 0x28, 0x3F, 3, 0x208, 0x28, 0, 2, 0x345, 172, 40, 40, 639, 479, 1, 3, 0, 0, 0, 0, 0, 0, 0x200000, 0, 0x102030, 2}},
            {"VGA 640x480 888",        {857, 524, 0, 1, 0x345, 0x7E, 0x208, 0x28, 0x3F, 3, 0x208, 0x28, 0, 2, 0x345, 172, 40, 40, 479, 479, 1, 2, 0, 0, 0, 0, 0, 0, 0x200004, 0, 0x102030, 2}},
            {"VGA 320x240 1555 x2",    {857, 524, 0, 1, 0x345, 0x7E, 0x208, 0x28, 0x3F, 3, 0x208, 0x28, 0, 2, 0x345, 172, 40, 40, 159, 239, 1, 0, 1, 5, 1, 0, 0, 0, 0x300000, 0, 0x102030, 2}},
            {"NTSC 640x480i 565",      {857, 524, 1, 0, 0x345, 0x7E, 0x102, 0x12, 0x3F, 3, 0x102, 0x12, 100, 0, 0x345, 164, 18, 18, 319, 239, 321, 1, 0, 0, 0, 0, 0, 0, 0x200000, 0x200500, 0x102030, 4}},
            {"NTSC 320x240 565",       {857, 262, 0, 0, 0x345, 0x7E, 0x102, 0x12, 0x3F, 3, 0x102, 0x12, 16, 1, 0x345, 164, 18, 18, 159, 239, 1, 1, 0, 0, 1, 0, 0, 0, 0x200000, 0, 0x102030, 2}},
            {"PAL 640x480i 565",       {863, 624, 1, 0, 0x34B, 0x8D, 0x134, 0x2C, 0x3F, 3, 0x134, 0x2C, 0, 2, 0x34B, 174, 45, 46, 319, 239, 321, 1, 0, 0, 0, 0, 0, 0, 0x200000, 0x200500, 0x102030, 4}},
        };
        for (auto &e : dm) {
            if (errors) break;
            uint64_t p0 = pics, c0 = clocks, r0 = reqs, b0 = busy;
            run(e.c);
            printf("%-22s %llu picture pixels, %llu clocks, %llu bursts, channel busy %.1f %%\n", e.name,
                (unsigned long long)(pics - p0), (unsigned long long)(clocks - c0), (unsigned long long)(reqs - r0),
                100.0 * (busy - b0) / (clocks - c0));
        }
        // a memory too slow for the mode: the underflow flag must come
        if (!errors) {
            maxlat = 200; rdy_pct = 20; gap_pct = 85;                  // (long reads need a memory slower still: a beat every 7 clocks of 8.5 is not too slow)
            Cfg c = dm[1].c; c.fields = 1; expect_uf = true; run(c); expect_uf = false;
            if (!d->underflow) fail("underflow with a slow memory", 0, 1); else printf("slow memory: underflow reported\n");
        }
    }
    if (kinds) for (auto &k : by_kind) printf("kind %-16s %llu\n", k.first.c_str(), (unsigned long long)k.second);
    if (errors) { printf("FAIL: %llu errors\n", (unsigned long long)errors); return 1; }
    printf("PASS\n");
    return 0;
}
