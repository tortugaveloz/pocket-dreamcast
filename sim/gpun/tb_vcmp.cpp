// tb_vcmp.cpp : lock-step equivalence of the new gpu_video (rtl/gpun) with the v0.2 gpu_video (renamed *_ref): the same registers and the same memory behaviour on both; every output of the two
// (status, request, interrupts, video, underflow) must be equal on every clock. Random settings as sim/gpu/tb_video.cpp (the registers a game writes), register writes in the middle of a run,
// rs_x / rs_y / xs_on changes at field boundaries, memories from fast to too slow (underflow and the concealed lines count: the two must agree there too).
//   Vvcmp_top [+seed=N] [+n=settings] [+v=1] [+slow=1: memories slow enough to underflow often]
#include "Vvcmp_top.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>
static Vvcmp_top *d;
static std::mt19937 rng;
static unsigned rnd(unsigned n) { return n ? rng() % n : 0; }
static uint64_t clocks = 0, errors = 0, ces = 0, pixs = 0, ufs = 0;
static int maxlat = 3, rdy_pct = 75, gap_pct = 10;
static std::vector<uint64_t> vram(1 << 21);
// decisions that both sides must see equally: a hash of the clock and a salt
static uint32_t hsh(uint64_t c, uint32_t salt) { uint64_t x = c * 0x9E3779B97F4A7C15ull + salt * 0xD1B54A32D192ED03ull; x ^= x >> 29; x *= 0xBF58476D1CE4E5B9ull; x ^= x >> 32; return (uint32_t)x; }
struct Mem { bool on = false; int lat = 0; uint32_t addr = 0; int beat = 0, n = 0; };
static Mem mr, mn;
static uint32_t salt0 = 0;
static void memside(Mem &m, bool ref) {
    CData *ready = ref ? &d->r_vm_ready : &d->n_vm_ready, *valid = ref ? &d->r_vm_valid : &d->n_vm_valid, *last = ref ? &d->r_vm_last : &d->n_vm_last;
    QData *data = ref ? &d->r_vm_data : &d->n_vm_data;
    *ready = (int)(hsh(clocks, salt0 + 1) % 100) < rdy_pct; *valid = 0; *last = 0;
    if (m.on) {
        if (m.lat > 0) m.lat--;
        else if ((int)(hsh(clocks, salt0 + 2) % 100) >= gap_pct) { *valid = 1; *data = vram[(m.addr + m.beat) & 0xFFFFF]; *last = m.beat == m.n - 1; m.beat++; }
    }
}
static void memacc(Mem &m, bool ref) {
    bool req = ref ? d->r_vm_req : d->n_vm_req, rdy = ref ? d->r_vm_ready : d->n_vm_ready, vl = ref ? d->r_vm_valid : d->n_vm_valid, la = ref ? d->r_vm_last : d->n_vm_last;
    uint32_t addr = ref ? d->r_vm_addr : d->n_vm_addr; bool lg = ref ? d->r_vm_long : d->n_vm_long;
    bool acc = !m.on && req && rdy; bool done = vl && la;
    if (done) m.on = false;
    if (acc) { m.on = true; m.lat = hsh(clocks, salt0 + 3) % (maxlat + 1); m.addr = addr; m.beat = 0; m.n = lg ? 32 : 4; }
}
#define CHK(f) do { if (d->r_##f != d->n_##f) { if (errors < 20) printf("MISMATCH clock %llu: %s ref %llx new %llx\n", (unsigned long long)clocks, #f, (unsigned long long)d->r_##f, (unsigned long long)d->n_##f); errors++; } } while (0)
static void step() {
    memside(mr, true); memside(mn, false);
    d->eval();
    CHK(status); CHK(vm_req); CHK(vm_urgent); CHK(vm_long); if (d->r_vm_req) CHK(vm_addr); CHK(irq_vin); CHK(irq_vout); CHK(irq_hbl);
    CHK(vid_ce); CHK(vid_hs); CHK(vid_vs); CHK(vid_de); CHK(vid_field); CHK(vid_il); CHK(vid_rgb); CHK(underflow); CHK(uf_pulse);
    ces += d->r_vid_ce; pixs += d->r_vid_ce && d->r_vid_de; ufs += d->r_uf_pulse;
    memacc(mr, true); memacc(mn, false);
    d->clk = 1; d->eval(); d->clk = 0; d->eval();
    clocks++;
}
static void wreg(uint32_t off, uint32_t v) { d->reg_we = 1; d->reg_addr = off >> 2; d->reg_wdata = v; step(); d->reg_we = 0; }
struct Cfg {
    unsigned hcount, vcount, il, vclk, hbs, hbe, vbs, vbe, hsw, vsw, vin, vout, lcv, hmode, hbi, startx, sy1, sy2, xs, ys, mod, depth, ld, concat, pd, fmode, blankv, pol;
    uint32_t sof1, sof2, border; unsigned fields;
};
static void program(const Cfg &c) {
    wreg(0x0D8, c.vcount << 16 | c.hcount); wreg(0x0D0, 0x100 | c.il << 4); wreg(0x0D4, c.hbe << 16 | c.hbs); wreg(0x0DC, c.vbe << 16 | c.vbs);
    wreg(0x0E0, rnd(1024) << 22 | rnd(1024) << 12 | c.vsw << 8 | c.hsw); wreg(0x0CC, c.vout << 16 | c.vin); wreg(0x0C8, c.hbi << 16 | c.hmode << 12 | c.lcv);
    wreg(0x040, c.border); wreg(0x0E8, c.pd << 8 | c.fmode << 4 | c.blankv << 3 | c.pol); wreg(0x0EC, c.startx); wreg(0x0F0, c.sy2 << 16 | c.sy1);
    wreg(0x050, c.sof1); wreg(0x054, c.sof2); wreg(0x05C, c.mod << 20 | c.ys << 10 | c.xs); wreg(0x044, c.vclk << 23 | c.concat << 4 | c.depth << 2 | c.ld << 1 | 1);
}
static void run(const Cfg &c, bool midchange) {
    d->rst = 1; d->reg_we = 0; mr = Mem(); mn = Mem();
    for (int i = 0; i < 4; i++) step();
    d->rst = 0;
    program(c);
    uint64_t per = (uint64_t)(c.hcount + 1) * (c.vcount + 1) * (c.vclk ? 3.7 : 7.4) / (c.il ? 2 : 1), end = clocks + per * c.fields + 200;
    uint64_t nextch = clocks + per / 2;
    while (clocks < end) {
        if (midchange && clocks > nextch) {                  // a game's register writes in the middle of a picture, and the build's per-frame inputs
            nextch = clocks + per / 3 + rnd(per);
            switch (rnd(8)) {
            case 0: wreg(0x050, rnd(1 << 21) << 2); break; case 1: wreg(0x054, rnd(1 << 21) << 2); break;
            case 2: wreg(0x05C, (c.mod << 20) | (rnd(c.ys + 1) << 10) | rnd(c.xs + 1)); break;
            case 3: d->rs_x = rnd(2); d->rs_y = rnd(2); break; case 4: d->xs_on = rnd(2); break;
            case 5: wreg(0x0EC, rnd(c.hcount + 3)); break; case 6: wreg(0x0F0, rnd(3) << 16 | rnd(c.vcount / 2 + 2)); break;
            default: wreg(0x044, c.vclk << 23 | rnd(8) << 4 | rnd(4) << 2 | rnd(2) << 1 | rnd(4) != 0); break;
            }
        }
        step();
    }
}
static Cfg random_cfg(bool slow) {
    Cfg c{};
    c.hcount = 30 + rnd(120); c.il = rnd(2); c.vcount = 6 + rnd(40); c.vclk = rnd(2);
    c.hbs = rnd(c.hcount + 1); c.hbe = rnd(c.hcount + 1); c.vbs = rnd(c.vcount + 1); c.vbe = rnd(c.vcount + 1);
    c.hsw = rnd(4) ? rnd(c.hcount / 2) & 0x7F : rnd(128); c.vsw = rnd(16);
    c.vin = rnd(c.vcount + 2); c.vout = rnd(c.vcount + 2); c.lcv = rnd(c.vcount + 2); c.hmode = rnd(4); c.hbi = rnd(c.hcount + 2);
    unsigned nl = (c.vcount + 1) / (c.il ? 2 : 1);
    c.startx = rnd(8) ? rnd(c.hcount * 2 / 3 + 1) : rnd(c.hcount + 3);
    c.sy1 = rnd(10) ? 1 + rnd(nl / 2 + 1) : rnd(nl + 2); c.sy2 = rnd(10) ? 1 + rnd(nl / 2 + 1) : rnd(nl + 2);
    c.depth = rnd(4); c.ld = rnd(4) == 0; c.concat = rnd(8); c.pd = rnd(3) == 0; c.fmode = rnd(3) ? 0 : rnd(5); c.blankv = rnd(12) == 0;
    c.pol = rnd(4); c.border = rnd(1 << 24); c.ys = rnd(nl + 4); c.mod = rnd(4) ? 1 + rnd(8) : rnd(1024);
    c.sof1 = rnd(1 << 21) << 2; c.sof2 = rnd(1 << 21) << 2; if (rnd(8) == 0) c.sof1 = 0x7FFFF0 - rnd(64) * 4;
    if (slow) { maxlat = 20 + rnd(80); rdy_pct = 20 + rnd(60); gap_pct = rnd(60); }
    else { maxlat = rnd(3) == 0 ? 0 : rnd(2) ? 3 : 10; rdy_pct = 50 + rnd(51); gap_pct = rnd(3) ? 0 : 20; }
    c.xs = rnd(4) ? rnd(c.hcount / 2 + 4) : rnd(c.hcount * 2);
    if (!slow) { double cpt = c.vclk ? 3.7 : 7.4, lc = (c.hcount + 1) * cpt * (c.il ? 0.5 : 1.0);
        for (;;) { unsigned w = c.xs + 1, bursts = (w / 2 + 1 + 3) / 4 + 1; bool ok = bursts * (maxlat + 14.0) < 0.6 * lc; if (ok || c.xs == 0) break; c.xs /= 2; } }
    c.fields = 3 + rnd(3);
    return c;
}
int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    unsigned seed = 1, n = 200; bool slow = false, verbose = false;
    for (int i = 1; i < argc; i++) { int x; sscanf(argv[i], "+seed=%u", &seed); sscanf(argv[i], "+n=%u", &n); if (sscanf(argv[i], "+slow=%d", &x) == 1) slow = x; if (sscanf(argv[i], "+v=%d", &x) == 1) verbose = x; }
    rng.seed(seed); salt0 = seed * 7919;
    for (auto &b : vram) b = ((uint64_t)rng() << 32) | rng();
    d = new Vvcmp_top;
    for (unsigned i = 0; i < n && errors == 0; i++) {
        Cfg c = random_cfg(slow); uint64_t e0 = errors;
        d->rs_x = rnd(4) == 0; d->rs_y = rnd(4) == 0; d->xs_on = rnd(2);
        run(c, rnd(2));
        if (verbose) printf("cfg %u: h %u v %u il %u vclk %u xs %u ys %u depth %u ld %u pd %u lat %d: errors %llu\n", i, c.hcount, c.vcount, c.il, c.vclk, c.xs, c.ys, c.depth, c.ld, c.pd, maxlat, (unsigned long long)(errors - e0));
    }
    printf("%u settings, %llu clocks, %llu pixel enables, %llu data-enable pixels, %llu late-pixel clocks: %s\n", n, (unsigned long long)clocks, (unsigned long long)ces, (unsigned long long)pixs, (unsigned long long)ufs,
        errors ? "FAIL" : "PASS");
    return errors != 0;
}
