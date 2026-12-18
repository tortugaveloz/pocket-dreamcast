// tb_ta.cpp : gpu_ta against its specification (ta_model.h). Random parameter streams; every byte of video memory, the
// two pointers and the end-of-list interrupts must match. Usage: Vgpu_ta [frames] [seed] [ready%] [valid%] [-v]
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>
#define LANES 4
#include "isp_model.h"
#include "front_model.h"
#include "ta_model.h"
#include "Vgpu_ta.h"
#include "verilated.h"

static std::mt19937 rng;
static double uni(double a, double b) { return std::uniform_real_distribution<double>(a, b)(rng); }
static uint32_t fb(double d) { float f = (float)d; uint32_t u; memcpy(&u, &f, 4); return u; }
static std::vector<uint32_t> strm;              // the stream, 8 words a parameter half
static void put(const uint32_t *w, int n) { for (int i = 0; i < n; i++) strm.push_back(w[i]); }
static uint32_t anyf() {                        // a float as software might send it, or sometimes any bits
    int k = rng() % 16;
    if (k == 0) return rng();
    if (k == 1) return fb(uni(-4, 4));
    if (k == 2) return 0;
    return fb(uni(0, 1.1));
}
static double cx, cy, ext, zc, zr;
static void place() {
    int kind = rng() % 8;
    cx = uni(-40, 680); cy = uni(-40, 520); ext = kind == 0 ? uni(0.2, 4) : kind == 1 ? (rng() % 4 == 0 ? uni(20000, 80000) : uni(300, 5000)) : uni(4, 150);
    zc = std::ldexp(uni(1, 2), (int)(rng() % 20) - 14); zr = rng() % 4 == 0 ? 0 : uni(0, 0.9);
}
static void xyz(uint32_t *w) {
    w[0] = fb(cx + uni(-ext, ext)); w[1] = fb(cy + uni(-ext, ext)); w[2] = fb(zc * (1 + uni(-zr, zr)));
    if (rng() % 64 == 0) w[2] = rng() % 2 ? 0 : fb(-1.0);
    if (rng() % 256 == 0) w[rng() % 3] = rng();
    // a coordinate that is not a number or huge (gpu_ta vbad): infinities, NaNs, 1e26 and up; z at 2^125 and up
    if (rng() % 48 == 0) {
        int k = rng() % 3; uint32_t sg = (rng() % 2) << 31;
        switch (rng() % 4) {
            case 0: w[k] = sg | 0x7F800000u; break;
            case 1: w[k] = sg | 0x7FC00000u | (rng() & 0x7FFFFF); break;
            case 2: w[k] = fb(sg ? -1e26 : 1e26); break;
            default: w[k] = sg | (211u + rng() % 45) << 23 | (rng() & 0x7FFFFF); break;
        }
    }
}
static double uvr() { return uni(-3, 3) * (rng() % 12 == 0 ? std::ldexp(1.0, rng() % 20) : 1.0); }   // sometimes past the clamp's range
static uint32_t uvh() { return rng() % 6 == 0 ? 0u : fb(uni(-3, 3)) >> 16; }                      // an exact zero now and then
static uint32_t uv16() { uint32_t u = uvh(); return u << 16 | uvh(); }

// one list: global parameters and their vertices, then the end of the list
static void gen_list(int l, int nprim) {
    bool mvl = l == 1 || l == 3;
    for (int p = 0; p < nprim; p++) {
        uint32_t g[16];
        for (auto &x : g) x = anyf();
        int r = rng() % 16;
        if (r == 0) { g[0] = 1u << 29; g[4] = rng() % 40; g[5] = rng() % 15; g[6] = g[4] + rng() % 12; g[7] = g[5] + rng() % 6; put(g, 8); continue; }
        if (r == 1) { g[0] = (rng() % 2 ? 2u : rng() % 2 ? 3u : 6u) << 29 | (rng() & 0x1FFFFFFF); put(g, 8); continue; }
        bool spr = !mvl && rng() % 5 == 0;
        int ct = rng() % 4, tex = rng() % 2, off = rng() % 2, gour = rng() % 2, u16 = rng() % 2, vol = rng() % 8 == 0, uc = rng() % 4 == 0 ? 2 + rng() % 2 : rng() % 2;
        uint32_t pcw = (spr ? 5u : 4u) << 29 | (uint32_t)(rng() % 8 == 0 ? rng() % 8 : l) << 24 | uc << 16 | (rng() % 2) << 7 | vol << 6 | ct << 4 | tex << 3 | off << 2 | gour << 1 | u16;
        if (mvl) pcw = 4u << 29 | (uint32_t)l << 24 | uc << 16 | (rng() & 0xFF);
        g[0] = pcw; g[1] = rng() & ~(rng() % 2 ? 0x18000000u : 0u);
        // a volume's instruction: mostly 0 (its triangles), then 1 or 2 (its last); any value now and then
        if (mvl) g[1] = (g[1] & 0x1FFFFFFFu) | (uint32_t)(rng() % 3 == 0 ? 1 + rng() % 2 : rng() % 8 == 0 ? rng() % 8 : 0) << 29;
        g[2] = rng(); g[3] = rng();
        if (rng() % 4) g[2] = (g[2] & ~0x3Fu) | (rng() % 6 + 1) << 3 | (rng() % 6 + 1);
        bool big = !mvl && !spr && ct == 2 && ((tex && off) || vol);
        put(g, big ? 16 : 8);
        int nstrip = 1 + rng() % 3;
        for (int s = 0; s < nstrip; s++) {
            place();
            if (mvl || spr) {
                int n = 1 + rng() % 3;
                for (int i = 0; i < n; i++) {
                    uint32_t v[16];
                    for (auto &x : v) x = anyf();
                    v[0] = 7u << 29 | (rng() % 2) << 28;
                    for (int k = 0; k < 4; k++) xyz(v + 1 + 3 * k);
                    if (spr && rng() % 2) {     // a rectangle
                        double w = uni(1, 80), h = uni(1, 80);
                        v[1] = fb(cx); v[2] = fb(cy); v[4] = fb(cx + w); v[5] = fb(cy); v[7] = fb(cx + w); v[8] = fb(cy + h); v[10] = fb(cx); v[11] = fb(cy + h);
                        v[6] = v[9] = v[3];
                    }
                    for (int k = 13; k < 16; k++) v[k] = uv16();
                    put(v, 16);
                }
                continue;
            }
            int n = 1 + rng() % 9;
            bool v64 = tex && (ct == 1 || vol);
            for (int i = 0; i < n; i++) {
                uint32_t v[16];
                for (auto &x : v) x = anyf();
                v[0] = 7u << 29 | (uint32_t)(i == n - 1 && rng() % 8) << 28;
                xyz(v + 1);
                if (tex) { if (u16) v[4] = uv16(); else { v[4] = fb(uvr()); v[5] = fb(uvr()); } }
                if (ct == 0) { v[4] = tex ? v[4] : rng(); v[6] = rng(); v[7] = rng(); }
                put(v, v64 ? 16 : 8);
            }
        }
    }
    uint32_t e[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    put(e, 8);
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int frames = argc > 1 ? atoi(argv[1]) : 20; unsigned seed = argc > 2 ? atoi(argv[2]) : 1;
    int rdy = argc > 3 ? atoi(argv[3]) : 70, val = argc > 4 ? atoi(argv[4]) : 80;
    int perf = argc > 5 ? atoi(argv[5]) : 0;
    rng.seed(seed);
#ifdef TA_SPILL
    const uint32_t MEMSZ = 16u << 20;           // the spill pool is video memory addresses 0x800000 and up (docs/ta-spill.md)
#else
    const uint32_t MEMSZ = 8u << 20;
#endif
    std::vector<uint8_t> mm(MEMSZ), mr(MEMSZ);
    tam::TA m; m.mem = &mm;
#ifdef NOMODVOL
    m.nomv = true;                              // (gpu_ta built with MODVOL = 0)
#endif
    Vgpu_ta *d = new Vgpu_ta;
    long clk = 0, fails = 0, tris = 0, busy_clk = 0;
    int irq[5] = {0, 0, 0, 0, 0};
    auto tick = [&]() {
        d->vm_ready = (int)(rng() % 100) < rdy;
        d->eval();
        if (d->vm_req && d->vm_ready) {
            uint32_t a = (uint32_t)d->vm_addr << 3;
            for (int b = 0; b < 8; b++) if ((d->vm_be >> b) & 1) mr[(a + b) & TA_MEM_MASK] = (uint8_t)(d->vm_data >> (8 * b));
        }
        for (int l = 0; l < 5; l++) if ((d->irq_list_end >> l) & 1) irq[l]++;
        if (d->busy) busy_clk++;
        d->clk = 1; d->eval(); d->clk = 0; d->eval(); clk++;
    };
    d->rst = 1; d->ta_valid = 0; d->list_init = 0; d->list_cont = 0;
    for (int i = 0; i < 4; i++) tick();
    d->rst = 0;
    for (int f = 0; f < frames && !fails; f++) {
        // registers
        int tw = rng() % 4 ? 20 : 1 + rng() % 40, th = rng() % 4 ? 15 : 1 + rng() % 15;
        bool cont = f > 0 && rng() % 6 == 0;
        if (!cont) {
            m.glob_clip = (tw - 1) | (th - 1) << 16;
            m.alloc = 0; int words = 0;
            for (int l = 0; l < 5; l++) { int c = rng() % 8 == 0 ? 0 : 1 + rng() % 3; m.alloc |= c << (4 * l); words += c ? (4 << c) * tw * th : 0; }
            bool down = rng() % 6 == 0;
            m.alloc |= (uint32_t)down << 20;
            m.ol_base = 0x100000 + (rng() % 64) * 4;
            uint32_t end = m.ol_base + words * 4, room = rng() % 3 == 0 ? (rng() % 2000) * 4 : 0x40000;
            if (down) { m.ol_limit = end; m.next_opb_init = end + room; }
            else { m.next_opb_init = end; m.ol_limit = end + room; }
            m.isp_base = 0x200000 + (rng() % 4 ? 0 : rng() % 512);
            m.isp_limit = m.isp_base + (rng() % 4 == 0 ? (rng() % 300) * 128 + rng() % 128 : 0x300000);
            if (down && rng() % 3 != 0) {              // the layout of the Katana library: the records' area, 256 bytes, the grown blocks (down), the lists' first blocks
                m.isp_base = 0x200000 + (rng() % 4 ? 0 : rng() % 512);
                m.isp_limit = m.isp_base + (rng() % 2 ? (rng() % 300) * 128 : 0x20000 + (rng() % 600) * 128);
                m.ol_limit = m.isp_limit + 0x100;
                int pr = rng() % 4; uint32_t pool_room = pr == 0 ? (rng() % 4000) * 4 : pr == 1 ? (rng() % 600) * 4 : 0x20000 + (rng() % 3000) * 4;
                m.next_opb_init = m.ol_limit + pool_room; m.ol_base = m.next_opb_init;
            }
            if (perf) { m.glob_clip = 19 | 14 << 16; m.alloc = 0x11111; m.ol_base = 0x100000; m.next_opb_init = 0x108000; m.ol_limit = 0x180000; m.isp_base = 0x200000; m.isp_limit = 0x7FFF80; }
            m.list_init();
        } else m.list_cont();
        d->r_ol_base = m.ol_base >> 2; d->r_ol_limit = m.ol_limit >> 2; d->r_isp_base = m.isp_base; d->r_isp_limit = m.isp_limit >> 7;
        d->r_next_opb_init = m.next_opb_init >> 2; d->r_clip_x = m.glob_clip & 63; d->r_clip_y = (m.glob_clip >> 16) & 15;
        int al = 0; for (int l = 0; l < 5; l++) al |= ((m.alloc >> (4 * l)) & 3) << (2 * l);
        d->r_alloc = al; d->r_alloc_down = (m.alloc >> 20) & 1;
        m.frame = f;
        m.dbg = getenv("TA_DBGF") && atoi(getenv("TA_DBGF")) == f;
        d->list_init = !cont; d->list_cont = cont; tick(); d->list_init = 0; d->list_cont = 0; tick();
        // the stream
        strm.clear();
        int order[5] = {0, 1, 2, 3, 4};
        for (int i = 4; i > 0; i--) std::swap(order[i], order[rng() % (i + 1)]);
        int nl = 1 + rng() % 5;
        if (perf) {                             // throughput: long strips of small triangles, one list
            uint32_t g[8] = {4u << 29 | (perf > 1 ? 0xAu : 0x2u), 0, 0x2D, 0, 0, 0, 0, 0};
            put(g, 8);
            for (int s = 0; s < 40; s++) {
                double x = uni(20, 500), y = uni(20, 400), z = uni(0.01, 1);
                for (int i = 0; i < 102; i++) {
                    uint32_t v[8] = {7u << 29 | (uint32_t)(i == 101) << 28, fb(x + 8 * (i / 2) * 0.1 + uni(0, 6)), fb(y + (i & 1) * 12 + uni(0, 3)), fb(z * uni(0.9, 1.1)), fb(uni(0, 1)), fb(uni(0, 1)), rng(), rng()};
                    put(v, 8);
                }
            }
            uint32_t e[8] = {0, 0, 0, 0, 0, 0, 0, 0}; put(e, 8);
        } else
        for (int i = 0; i < nl; i++) gen_list(order[i], 1 + rng() % 12);
        if (!perf && rng() % 4 == 0 && strm.size() > 64) strm.resize(strm.size() - 8 * (1 + rng() % 6));     // a frame cut short (then TA_LIST_INIT)
        for (size_t i = 0; i + 8 <= strm.size(); i += 8) m.feed(&strm[i]);
        size_t pos = 0; long t0 = clk, guard = 0;
        while ((pos < strm.size() || d->busy) && guard < 50000000) {
            d->ta_valid = pos < strm.size() && (int)(rng() % 100) < val;
            d->ta_data = d->ta_valid ? ((uint64_t)strm[pos + 1] << 32 | strm[pos]) : 0;
            d->eval();
            bool take = d->ta_valid && d->ta_ready;
            tick();
            if (take) pos += 2;
            guard++;
        }
        d->ta_valid = 0;
        for (int i = 0; i < 20; i++) tick();
        if (guard >= 50000000) { printf("FAIL frame %d: the TA did not finish (dbg %02x, pos %zu of %zu)\n", f, (unsigned)d->dbg, pos, strm.size()); fails++; }
        if (mm != mr) {
            fails++;
            for (uint32_t a = 0; a < MEMSZ; a++) if (mm[a] != mr[a]) {
                uint32_t w = a & ~7u; uint64_t x = 0, y = 0;
                for (int b = 7; b >= 0; b--) { x = x << 8 | mm[w + b]; y = y << 8 | mr[w + b]; }
                printf("FAIL frame %d: memory at %06x: model %016llx, RTL %016llx", f, w, (unsigned long long)x, (unsigned long long)y);
                if (a >= m.isp_base && a < m.isp_base + 0x300000) printf(" (record %u beat %u)", w >> 7, (w >> 3) & 15);
                printf("\n");
                for (auto &t : m.tris) if ((uint32_t)t.blk == (w >> 7)) {
                    printf("  list %d sw %d cmp %d; model / RTL beats:\n", t.list, t.s.sw, t.cmp);
                    for (int i = 0; i < 16; i++) { uint64_t x = 0, y = 0; for (int b = 7; b >= 0; b--) { x = x << 8 | mm[t.blk * 128 + i * 8 + b]; y = y << 8 | mr[t.blk * 128 + i * 8 + b]; }
                        printf("  %2d %016llx %016llx%s\n", i, (unsigned long long)x, (unsigned long long)y, x == y ? "" : " <<"); }
                }
                break;
            }
        }
        if (d->next_opb != m.next_opb || d->itp != m.itp) { printf("FAIL frame %d: next_opb %x (model %x), itp %x (model %x)\n", f, d->next_opb, m.next_opb, d->itp, m.itp); fails++; }
        for (int l = 0; l < 5; l++) if (irq[l] != m.irq[l]) { printf("FAIL frame %d: list %d interrupts %d (model %d)\n", f, l, irq[l], m.irq[l]); fails++; }
        if (fails && getenv("TA_DUMP")) for (auto &t : m.tris) if (t.frame == f) printf("M %d list %d sw %d box %d..%d %d..%d x %d %d %d y %d %d %d\n", t.blk, t.list, t.s.sw, t.s.tx0, t.s.tx1, t.s.ty0, t.s.ty1,
            t.s.isp.x[0], t.s.isp.x[1], t.s.isp.x[2], t.s.isp.y[0], t.s.isp.y[1], t.s.isp.y[2]);
        (void)t0;
    }
    tris = (long)m.tris.size();
#ifdef TA_SPILL
    printf("tb_ta: %ld records went to the spill pool\n", m.spilled);
#endif
    printf("tb_ta: %d frames, %ld triangles written, %ld dropped at a limit, %ld void entries (%ld of a triangle not kept), %ld clocks busy (%.1f a triangle): %s\n",
           frames, tris, m.dropped, m.voids, m.voids_nk, busy_clk, tris ? (double)busy_clk / tris : 0.0, fails ? "FAIL" : "PASS");
    delete d;
    return fails ? 1 : 0;
}
