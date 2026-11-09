// tb_tex.cpp : tsp_texel (-DTEXEL) and tsp_texdec (-DTEXDEC) against models written from the definitions in the RTL's
// header (folding by mathematical modulo, Morton order bit by bit, colour formulas).   +seed=N +n=N
#include "verilated.h"
#include <cstdio>
#include <cstdint>
#include <random>
#ifdef TEXEL
#include "Vtsp_texel.h"
#else
#include "Vtsp_texdec.h"
#endif
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }
static int fold(int c, int s, int cl, int fl) {
    if (cl) return c < 0 ? 0 : c >= s ? s - 1 : c;
    int m = ((c % (2 * s)) + 2 * s) % (2 * s);
    if (fl) return m >= s ? 2 * s - 1 - m : m;
    return m % s;
}
static uint32_t twid(int u, int v, int w, int h) {     // Morton with v in the even bits; square blocks of the smaller side
    int s = w < h ? w : h; uint32_t in = 0;
    for (int b = 0; (1 << b) < s; b++) { in |= ((v >> b) & 1u) << (2 * b); in |= ((u >> b) & 1u) << (2 * b + 1); }
    int blk = w > h ? u / s : v / s;
    return in + (uint32_t)blk * s * s;
}
static uint32_t w16(uint32_t w, int f) {
    auto x5 = [](uint32_t c) { return (c << 3) | (c >> 2); }; auto x6 = [](uint32_t c) { return (c << 2) | (c >> 4); };
    if (f == 0) return ((w >> 15) ? 0xFFu : 0) << 24 | x5((w >> 10) & 31) << 16 | x5((w >> 5) & 31) << 8 | x5(w & 31);
    if (f == 1) return 0xFFu << 24 | x5(w >> 11) << 16 | x6((w >> 5) & 63) << 8 | x5(w & 31);
    return ((w >> 12) * 17) << 24 | (((w >> 8) & 15) * 17) << 16 | (((w >> 4) & 15) * 17) << 8 | (w & 15) * 17;
}
static int cl8(int x) { return x < 0 ? 0 : x > 255 ? 255 : x; }
int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = 1, n = 100000, err = 0;
    for (int i = 1; i < argc; i++) { sscanf(argv[i], "+seed=%d", &seed); sscanf(argv[i], "+n=%d", &n); }
    std::mt19937_64 rng(seed);
    auto I = [&](int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); };
#ifdef TEXEL
    Vtsp_texel *m = new Vtsp_texel;
    struct E { uint32_t a[4]; int nib[4], sub[4]; };
    std::vector<E> q;
    for (int t = 0; t < n + 6; t++) {
        bool drive = t < n;
        int usz = I(0, 10), vsz = I(0, 10), fmt = I(0, 6), twd = I(0, 1), strd = I(0, 1), stride = I(1, 31), vq = I(0, 3) == 0;
        int ucl = I(0, 1), vcl = I(0, 1), ufl = I(0, 1), vfl = I(0, 1), base = I(0, (1 << 20) - 1), mip = I(0, 1) ? I(0, 1 << 20) : 0;
        int W = 1 << usz, H = 1 << vsz, u = I(-2 * W - 3, 2 * W + 3), v = I(-2 * H - 3, 2 * H + 3);
        if (vq) twd = 1;
        if (fmt >= 5) twd = 1;
        m->in_valid = drive; m->in_u = u & 0xFFFF; m->in_v = v & 0xFFFF; m->in_usz = usz; m->in_vsz = vsz;
        m->in_uclamp = ucl; m->in_vclamp = vcl; m->in_uflip = ufl; m->in_vflip = vfl; m->in_fmt = fmt; m->in_twid = twd;
        m->in_strd = strd; m->in_stride = stride; m->in_vq = vq; m->in_base = base; m->in_mip = mip;
        if (drive) {
            E e;
            for (int k = 0; k < 4; k++) {
                int uu = fold(u + (k & 1), W, ucl, ufl), vv = fold(v + (k >> 1), H, vcl, vfl);
                uint32_t b8 = (uint32_t)base * 8 + mip, idx, a;
                e.sub[k] = 0; e.nib[k] = 0;
                if (vq) { idx = twid(uu / 2, vv / 2, W > 1 ? W / 2 : 1, H > 1 ? H / 2 : 1); a = b8 + 2048 + idx; e.sub[k] = (uu & 1) << 1 | (vv & 1); }
                else {
                    idx = twd ? twid(uu, vv, W, H) : (uint32_t)vv * (strd ? stride * 32 : W) + uu;
                    a = fmt == 6 ? b8 + idx : fmt == 5 ? b8 + idx / 2 : b8 + 2 * idx;
                    e.nib[k] = fmt == 5 && (idx & 1);
                }
                e.a[k] = a & 0x7FFFFF;
            }
            q.push_back(e);
        }
        m->clk = 0; m->eval(); m->clk = 1; m->eval(); main_time += 2;
        static size_t got = 0;
        if (m->out_valid) {
            E &e = q[got++];
            for (int k = 0; k < 4; k++)
                if (m->out_addr[k] != e.a[k] || m->out_nib[k] != e.nib[k] || m->out_sub[k] != e.sub[k]) {
                    if (err < 8) printf("case %zu texel %d: addr %06x nib %d sub %d, expected %06x %d %d\n", got - 1, k, m->out_addr[k], m->out_nib[k], m->out_sub[k], e.a[k], e.nib[k], e.sub[k]);
                    err++;
                }
        }
    }
    printf("tsp_texel seed %d: %d quads: %s (%d errors)\n", seed, n, err ? "FAIL" : "PASS", err);
#else
    Vtsp_texdec *m = new Vtsp_texdec;
    for (int t = 0; t < n; t++) {
        int fmt = I(0, 6), pf = I(0, 3), odd = I(0, 1); uint32_t t16 = rng() & 0xFFFF, p16 = rng() & 0xFFFF, pal = (uint32_t)rng();
        m->fmt = fmt; m->pal_fmt = pf; m->t16 = t16; m->p16 = p16; m->odd = odd; m->pal = pal;
        for (int c = 0; c < 3; c++) { m->clk = 0; m->eval(); m->clk = 1; m->eval(); }   // three clocks
        uint32_t e;
        if (fmt <= 2) e = w16(t16, fmt);
        else if (fmt == 3) {
            int y = t16 >> 8, uu = (odd ? p16 : t16) & 0xFF, vv = (odd ? t16 : p16) & 0xFF; uu -= 128; vv -= 128;
            int r = y + ((vv * 359) >> 8), g = y - ((uu * 88 + vv * 183) >> 8), b = y + ((uu * 454) >> 8);
            e = 0xFF000000u | cl8(r) << 16 | cl8(g) << 8 | cl8(b);
        } else if (fmt >= 5) e = pf == 3 ? pal : w16(pal & 0xFFFF, pf);
        else e = 0xFFFFFFFFu;
        if (m->argb != e) { if (err < 8) printf("fmt %d pal %d t16 %04x p16 %04x odd %d: %08x, expected %08x\n", fmt, pf, t16, p16, odd, m->argb, e); err++; }
    }
    printf("tsp_texdec seed %d: %d texels: %s (%d errors)\n", seed, n, err ? "FAIL" : "PASS", err);
#endif
    delete m;
    return err ? 1 : 0;
}
