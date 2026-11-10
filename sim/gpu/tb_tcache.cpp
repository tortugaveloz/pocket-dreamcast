// tb_tcache.cpp : tsp_tcache against a model written from the definitions (docs/gpu.md 5c): every texel read straight
// from a model of video memory (16-bit texel and its 32-bit pair, palette index byte / nibble -> palette entry, VQ index
// byte -> code-book entry (base + index) in 8-byte units -> the texel's place), then decoded as tb_tex's model does.
// Random textures and quads (neighbouring texels, some pairs of lines in one set, the wrapping quads of a row-major
// texture 1024 wide whose base is not on a line boundary: lines l, l + 64, l + 128, random far addresses), random memory
// latency and ready, palette register reads and writes interleaved.   +seed=N +n=N
#include "Vtsp_tcache.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <deque>
#include <random>
#include <vector>
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }
static uint32_t w16(uint32_t w, int f) {
    auto x5 = [](uint32_t c) { return (c << 3) | (c >> 2); }; auto x6 = [](uint32_t c) { return (c << 2) | (c >> 4); };
    if (f == 0) return ((w >> 15) ? 0xFFu : 0) << 24 | x5((w >> 10) & 31) << 16 | x5((w >> 5) & 31) << 8 | x5(w & 31);
    if (f == 1) return 0xFFu << 24 | x5(w >> 11) << 16 | x6((w >> 5) & 63) << 8 | x5(w & 31);
    return ((w >> 12) * 17) << 24 | (((w >> 8) & 15) * 17) << 16 | (((w >> 4) & 15) * 17) << 8 | (w & 15) * 17;
}
static int cl8(int x) { return x < 0 ? 0 : x > 255 ? 255 : x; }
static uint32_t decode(int fmt, int pf, uint32_t t16, uint32_t p16, int odd, uint32_t pal) {
    if (fmt <= 2) return w16(t16, fmt);
    if (fmt == 3) {
        int y = t16 >> 8, uu = (odd ? p16 : t16) & 0xFF, vv = (odd ? t16 : p16) & 0xFF; uu -= 128; vv -= 128;
        int r = y + ((vv * 359) >> 8), g = y - ((uu * 88 + vv * 183) >> 8), b = y + ((uu * 454) >> 8);
        return 0xFF000000u | cl8(r) << 16 | cl8(g) << 8 | cl8(b);
    }
    if (fmt >= 5) return pf == 3 ? pal : w16(pal & 0xFFFF, pf);
    return 0xFFFFFFFFu;
}
struct Q { uint32_t a[4]; int nib[4], sub[4], fmt, vq, palsel; uint32_t cbase, id; int none = 0; };

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = 1, n = 20000;
    for (int i = 1; i < argc; i++) { sscanf(argv[i], "+seed=%d", &seed); sscanf(argv[i], "+n=%d", &n); }
    std::mt19937_64 rng(seed);
    auto I = [&](int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); };
    const uint32_t MEM = 8u << 20;
    std::vector<uint8_t> mem(MEM);
    for (auto &b : mem) b = (uint8_t)rng();
    std::vector<uint32_t> pal(1024);
    for (auto &p : pal) p = (uint32_t)rng();
    int pf = I(0, 3);
    Vtsp_tcache *m = new Vtsp_tcache;
    auto tick = [&]() { m->clk = 0; m->eval(); main_time++; m->clk = 1; m->eval(); main_time++; };
    m->rst = 1; m->inval = 0; m->in_valid = 0; m->pal_we = 0; m->pal_re = 0; m->vm_ready = 0; m->vm_valid = 0; m->pal_fmt = pf;
    tick(); tick(); m->rst = 0;
    for (int i = 0; i < 1024; i++) { m->pal_we = 1; m->pal_a = i; m->pal_wd = pal[i]; tick(); }
    m->pal_we = 0;
    // textures
    struct T { uint32_t base, size, row; int fmt, vq; uint32_t cbase; int palsel; };
    std::vector<T> tex;
    for (int i = 0; i < 12; i++) {
        T t; t.size = 512u << I(0, 7); t.base = (uint32_t)I(0, (MEM - t.size - 4096) / 8) * 8; t.row = 16u << I(0, 7);
        t.fmt = I(0, 6); t.vq = t.fmt <= 4 && I(0, 2) == 0; t.cbase = (uint32_t)I(0, (MEM - 4096) / 8); t.palsel = I(0, 63);
        if (i < 4) { t.fmt = i == 0 ? I(0, 3) : i == 1 ? 5 : i == 2 ? 6 : 3; t.vq = i == 0; }   // VQ, 4 bpp, 8 bpp, YUV always
        tex.push_back(t);
    }
    std::vector<Q> qs;
    for (int i = 0; i < n; i++) {
        Q q; const T &t = tex[I(0, (int)tex.size() - 1)]; q.fmt = t.fmt; q.vq = t.vq; q.cbase = t.cbase; q.palsel = t.palsel; q.id = i;
        int mode = I(0, 19);
        static uint32_t span = 0, sa = 0; static int st = 0;
        if (span == 0 || I(0, 7) == 0) { span = I(1, 64); sa = (uint32_t)I(0, t.size - 1); st = I(0, 1) ? 2 : (int)t.row; }
        span--; sa = (sa + st) % t.size;
        uint32_t a0 = t.base + (I(0, 3) ? sa : (uint32_t)I(0, t.size - 1));
        if (mode == 0) a0 = (uint32_t)I(0, MEM - 1);                                         // anywhere
        int mul = I(1, 3);
        // the quad at the last column of a row-major 16-bit texture 1024 wide (rows of 2048 bytes), wrapping in u and
        // one time in four in v too (16 rows), its base 8, 16 or 24 bytes into a line
        bool wrapq = mode == 2 && q.fmt <= 4 && !q.vq;
        uint32_t wb = (uint32_t)I(0, (MEM - 65536) / 32) * 32 + 8 * I(1, 3); int wv = I(0, 14), wvw = I(0, 3) == 0;
        for (int k = 0; k < 4; k++) {
            uint32_t a;
            if (wrapq) a = wb + 2048u * (wvw ? ((k >> 1) ? 0 : 15) : wv + (k >> 1)) + ((k & 1) ? 0 : 2046);
            else if (mode == 1) a = a0 + (k >> 1) * 2048u * mul + (k & 1) * 2;            // two lines of one set (at most two)
            else a = a0 + (k & 1) * (q.fmt <= 4 && !q.vq ? 2 : 1) + (k >> 1) * t.row;     // a quad of a row-major texture
            a &= MEM - 1;
            if (q.fmt <= 4 && !q.vq) a &= ~1u;
            q.a[k] = a; q.nib[k] = I(0, 1); q.sub[k] = 0;
        }
        q.none = I(0, 15) == 0;
        if (q.vq) { int s0 = I(0, 3); for (int k = 0; k < 4; k++) q.sub[k] = s0 ^ ((k & 1) << 1) ^ (k >> 1); }
        qs.push_back(q);
        if (I(0, 9) == 0) { Q r = qs[I(0, (int)qs.size() - 1)]; r.id = ++i; if (i < n) qs.push_back(r); }   // repeats
    }
    n = (int)qs.size();
    // second half: the first half again (warm cache, throughput)
    auto expect = [&](const Q &q, int k) {
        uint32_t a = q.a[k];
        if (q.vq) {
            uint32_t e = (q.cbase + mem[a]) & 0xFFFFF;
            uint32_t t = mem[e * 8 + 2 * q.sub[k]] | mem[e * 8 + 2 * q.sub[k] + 1] << 8;
            return decode(q.fmt, pf, t, t, 0, 0);
        }
        if (q.fmt == 5) { int b = mem[a]; return decode(5, pf, 0, 0, 0, pal[q.palsel * 16 + (q.nib[k] ? b >> 4 : b & 15)]); }
        if (q.fmt == 6) return decode(6, pf, 0, 0, 0, pal[(q.palsel >> 4) * 256 + mem[a]]);
        uint32_t w = a & ~3u, pr = mem[w] | mem[w + 1] << 8 | mem[w + 2] << 16 | (uint32_t)mem[w + 3] << 24;
        int odd = (a >> 1) & 1;
        return decode(q.fmt, pf, odd ? pr >> 16 : pr & 0xFFFF, odd ? pr & 0xFFFF : pr >> 16, odd, 0);
    };
    // memory model: one request at a time
    struct R { uint32_t addr; int beats, wait, sent; bool on; } rq{0, 0, 0, 0, false};
    auto mem_in = [&]() {
        m->vm_ready = I(0, 1); m->vm_valid = 0; m->vm_last = 0;
        if (rq.on && rq.wait == 0 && I(0, 3)) {
            m->vm_valid = 1; uint64_t d = 0; uint32_t ba = rq.addr * 8 + rq.sent * 8;
            for (int b = 0; b < 8; b++) d |= (uint64_t)mem[(ba + b) & (MEM - 1)] << (8 * b);
            m->vm_data = d; m->vm_last = rq.sent == rq.beats - 1;
        }
    };
    long reqs = 0, errs = 0;
    auto mem_req = [&]() {
        if (!rq.on && m->vm_req && m->vm_ready) {
            rq.on = true; rq.addr = m->vm_addr; rq.beats = m->vm_burst ? 4 : 1; rq.wait = I(3, 20); rq.sent = 0; reqs++;
            if (m->vm_burst && (rq.addr & 3)) { printf("misaligned burst %05x\n", rq.addr); errs++; }
        }
    };
    auto mem_step = [&](bool beat) {
        if (beat) { rq.sent++; if (rq.sent == rq.beats) rq.on = false; }
        else if (rq.on && rq.wait > 0) rq.wait--;
    };
    size_t qi = 0, got = 0; long cyc = 0, outc = 0, first_out = -1; int pal_chk = -1; uint32_t pal_exp = 0;
    double hot_rate = 0; long hot_start = -1, hot_out = 0, warm_miss = 0;
    double rate = 1.0;
    while (got < (size_t)n && cyc < 400L * n + 100000) {
        if (I(0, 999) == 0) rate = I(0, 3) ? 1.0 : 0.3;
        // inputs
        bool push = m->in_ready && qi < (size_t)n && std::uniform_real_distribution<double>(0, 1)(rng) < rate;
        m->in_valid = push;
        if (push) {
            const Q &q = qs[qi];
            for (int k = 0; k < 4; k++) { m->in_addr[k] = q.a[k]; m->in_nib[k] = q.nib[k]; m->in_sub[k] = q.sub[k]; }
            m->in_fmt = q.fmt; m->in_vq = q.vq; m->in_cbase = q.cbase; m->in_palsel = q.palsel; m->in_pay = q.id; m->in_none = q.none;
        }
        // palette register port: reads checked, writes of the same value
        m->pal_we = 0; m->pal_re = 0;
        if (I(0, 30) == 0) { int a = I(0, 1023); if (I(0, 1)) { m->pal_re = 1; m->pal_a = a; } else { m->pal_we = 1; m->pal_a = a; m->pal_wd = pal[a]; } }
        mem_in();
        m->eval();
        mem_req();
        bool beat = m->vm_valid;
        // outputs (before the clock: registered outputs of the previous edge)
        if (pal_chk >= 0) { if (m->pal_q != pal_exp) { if (errs < 8) printf("palette read %d: %08x expected %08x\n", pal_chk, m->pal_q, pal_exp); errs++; } pal_chk = -1; }
        if (m->out_valid) {
            const Q &q = qs[got];
            if ((uint32_t)m->out_pay != q.id) { if (errs < 8) printf("quad %zu: payload %u expected %u\n", got, (uint32_t)m->out_pay, q.id); errs++; }
            for (int k = 0; k < 4 && !q.none; k++) {
                uint32_t e = expect(q, k);
                if (m->out_argb[k] != e) {
                    if (errs < 8) printf("quad %zu texel %d (fmt %d vq %d addr %06x): %08x expected %08x\n", got, k, q.fmt, q.vq, q.a[k], m->out_argb[k], e);
                    errs++;
                }
            }
            got++; outc++; if (first_out < 0) first_out = cyc;
        }
        if (m->pal_re) { pal_chk = m->pal_a; pal_exp = pal[m->pal_a]; }
        tick(); cyc++;
        if (push) qi++;
        mem_step(beat);
    }
    // throughput with a warm cache: the last 64 quads again, back to back
    {
        std::vector<Q> hot;                     // 64 quads within 0.5 KB of two textures (VQ and another): they all fit
        for (int i = 0; i < 64; i++) {
            const T &t = tex[i % 2]; Q q; q.fmt = t.fmt; q.vq = t.vq; q.cbase = t.cbase; q.palsel = t.palsel;
            uint32_t a0 = t.base + (uint32_t)I(0, 255) * 2;
            for (int k = 0; k < 4; k++) { q.a[k] = (a0 + (k & 1) * 2 + (k >> 1) * 32) & (MEM - 1); q.nib[k] = k & 1; q.sub[k] = q.vq ? k ^ 1 : 0; }
            hot.push_back(q);
        }
        for (int r = 0; r < 8; r++) for (auto q : hot) { q.id = (uint32_t)qs.size(); qs.push_back(q); }
        long c0 = cyc, c64 = 0; size_t want = qs.size();
        while (got < want && cyc - c0 < 100000) {
            bool push = m->in_ready && qi < want; m->in_valid = push;
            if (push) { const Q &q = qs[qi]; for (int k = 0; k < 4; k++) { m->in_addr[k] = q.a[k]; m->in_nib[k] = q.nib[k]; m->in_sub[k] = q.sub[k]; }
                        m->in_fmt = q.fmt; m->in_vq = q.vq; m->in_cbase = q.cbase; m->in_palsel = q.palsel; m->in_pay = q.id; m->in_none = 0; }
            m->pal_we = 0; m->pal_re = 0; mem_in(); m->eval(); mem_req(); bool beat = m->vm_valid;
            if (m->vm_req) warm_miss++;
            if (m->out_valid) { const Q &q = qs[got]; for (int k = 0; k < 4; k++) if (m->out_argb[k] != expect(q, k)) errs++; got++; hot_out++; if (hot_out == 64) c64 = cyc; }
            tick(); cyc++; if (push) qi++; mem_step(beat);
        }
        hot_start = cyc - c0; hot_rate = 448.0 / (cyc - c64);
    }
    printf("tsp_tcache seed %d: %d quads, %ld cycles (%.2f quads/clk cold), %ld line/entry reads; warm: %ld quads in %ld cycles (%ld miss cycles; after the first round %.2f quads/clk): %s (%ld errors)\n",
           seed, n, cyc - hot_start, (double)n / (cyc - hot_start), reqs, hot_out, hot_start, warm_miss, hot_rate, errs || got != qs.size() ? "FAIL" : "PASS", errs);
    delete m;
    return errs || got != qs.size() ? 1 : 0;
}
