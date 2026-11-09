// tb_tsp.cpp : tsp_shade against a C++ model (the arithmetic of the header of rtl/gpu/tsp_shade.sv).
// lerp8 needs >> to be arithmetic on negative ints (gcc, clang).
//   Vtsp_shade +seed=N +n=N
#include "Vtsp_shade.h"
#include "verilated.h"
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <vector>
#include <deque>
#include <random>
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }

static int lerp8(int a, int b, int f) { return (a + (((b - a) * f + 128) >> 8)) & 0xFF; }
static int mul8(int x, int y) { return (x * (y + (y >> 7))) >> 8; }
static int blend8(int a, int b, int f) { return (a + (((b - a) * (f + (f >> 7)) + 128) >> 8)) & 0xFF; }
static int C(uint32_t c, int i) { return (c >> (i * 8)) & 0xFF; }
struct Px { int buf, pix; uint32_t t[4]; int fu, fv; uint32_t base, off; int fogf, tex, inst, ita, ua, offs, fog, sf, df, at; };

static uint32_t shade(const Px &p, uint32_t dst, uint32_t fogc, int aref, bool &pass) {
    uint32_t t[4]; for (int k = 0; k < 4; k++) t[k] = p.ita ? (p.t[k] | 0xFF000000u) : p.t[k];
    uint32_t tex = 0;
    for (int i = 0; i < 4; i++) {
        int top = lerp8(C(t[0], i), C(t[1], i), p.fu), bot = lerp8(C(t[2], i), C(t[3], i), p.fu);
        tex |= (uint32_t)lerp8(top, bot, p.fv) << (i * 8);
    }
    int ta = C(tex, 3), col[4];
    for (int i = 0; i < 3; i++) {
        int tt = C(tex, i), bs = C(p.base, i);
        col[i] = !p.tex ? bs : p.inst == 0 ? tt : p.inst == 2 ? blend8(bs, tt, ta) : mul8(tt, bs);
    }
    col[3] = !p.tex ? C(p.base, 3) : (p.inst <= 1) ? ta : p.inst == 2 ? C(p.base, 3) : mul8(ta, C(p.base, 3));
    for (int i = 0; i < 3; i++) { int sum = col[i] + (p.offs ? C(p.off, i) : 0); col[i] = sum > 255 ? 255 : sum; }
    if (!p.ua) col[3] = 255;
    if (p.fog) for (int i = 0; i < 3; i++) col[i] = blend8(col[i], C(fogc, i), p.fogf);
    int sa = col[3], da = C(dst, 3); uint32_t out = 0;
    for (int i = 0; i < 4; i++) {
        int s = col[i], d = C(dst, i), fs, fd;
        switch (p.sf) { case 0: fs = 0; break; case 1: fs = 255; break; case 2: fs = d; break; case 3: fs = 255 - d; break;
                        case 4: fs = sa; break; case 5: fs = 255 - sa; break; case 6: fs = da; break; default: fs = 255 - da; }
        switch (p.df) { case 0: fd = 0; break; case 1: fd = 255; break; case 2: fd = s; break; case 3: fd = 255 - s; break;
                        case 4: fd = sa; break; case 5: fd = 255 - sa; break; case 6: fd = da; break; default: fd = 255 - da; }
        int sum = mul8(s, fs) + mul8(d, fd); out |= (uint32_t)(sum > 255 ? 255 : sum) << (i * 8);
    }
    pass = !p.at || sa >= aref;
    return out;
}
static int bayer(int x, int y) { static const int m[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5}; return m[y * 4 + x]; }
static uint32_t pack(uint32_t c, int pix, int mode, int dither, int athr, int k) {
    int a = C(c, 3), r = C(c, 2), g = C(c, 1), b = C(c, 0), d = dither ? bayer(pix & 3, (pix >> 5) & 3) : 0;
    auto dt = [&](int v, int bits) { int t = v + (d >> (bits - 4)); return t > 255 ? 255 : t; };
    switch (mode) {
        case 0: return k << 15 | (dt(r, 5) >> 3) << 10 | (dt(g, 5) >> 3) << 5 | dt(b, 5) >> 3;
        case 1: return (dt(r, 5) >> 3) << 11 | (dt(g, 6) >> 2) << 5 | dt(b, 5) >> 3;
        case 2: return (dt(a, 4) >> 4) << 12 | (dt(r, 4) >> 4) << 8 | (dt(g, 4) >> 4) << 4 | dt(b, 4) >> 4;
        case 3: return (a >= athr) << 15 | (dt(r, 5) >> 3) << 10 | (dt(g, 5) >> 3) << 5 | dt(b, 5) >> 3;
        case 4: return c & 0xFFFFFF;
        case 5: return (k ? 0xFF000000u : 0) | (c & 0xFFFFFF);
        default: return c;
    }
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = 1, n = 20000;
    for (int i = 1; i < argc; i++) { sscanf(argv[i], "+seed=%d", &seed); sscanf(argv[i], "+n=%d", &n); }
    std::mt19937_64 rng(seed);
    auto I = [&](int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); };
    auto R32 = [&]() { return (uint32_t)rng(); };
    Vtsp_shade *m = new Vtsp_shade;
    auto tick = [&]() { m->clk = 0; m->eval(); main_time++; m->clk = 1; m->eval(); main_time++; };
    uint32_t fogc = R32() & 0xFFFFFF; int aref = I(0, 255);
    m->fog_col = fogc; m->at_ref = aref; m->rst = 1; m->in_valid = 0; m->wb_valid = 0; tick(); tick(); m->rst = 0;
    std::vector<uint32_t> buf[2] = {std::vector<uint32_t>(1024), std::vector<uint32_t>(1024)};
    // first fill both buffers with opaque writes (one, zero) of known colours, then random pixels
    std::deque<Px> q;
    for (int b = 0; b < 2; b++) for (int p = 0; p < 1024; p++) {
        Px x{}; x.buf = b; x.pix = p; x.base = R32(); x.tex = 0; x.ua = 1; x.sf = 1; x.df = 0; q.push_back(x);
    }
    for (int k = 0; k < n; k++) {
        Px x; x.buf = I(0, 1); x.pix = I(0, 9) < 3 ? I(0, 7) : I(0, 1023);       // many repeats of a few pixels
        for (int j = 0; j < 4; j++) x.t[j] = R32();
        x.fu = I(0, 255); x.fv = I(0, 255); x.base = R32(); x.off = R32(); x.fogf = I(0, 255);
        x.tex = I(0, 4) != 0; x.inst = I(0, 3); x.ita = I(0, 3) == 0; x.ua = I(0, 3) != 0; x.offs = I(0, 1); x.fog = I(0, 2) == 0;
        x.sf = I(0, 7); x.df = I(0, 7); x.at = I(0, 3) == 0;
        q.push_back(x);
    }
    long cycles = 0; int errors = 0;
    while (!q.empty()) {
        Px &x = q.front();
        bool drive = I(0, 7) != 0;
        m->in_valid = drive; m->in_buf = x.buf; m->in_pix = x.pix; m->in_t00 = x.t[0]; m->in_t10 = x.t[1]; m->in_t01 = x.t[2]; m->in_t11 = x.t[3];
        m->in_fu = x.fu; m->in_fv = x.fv; m->in_base = x.base; m->in_off = x.off; m->in_fogf = x.fogf; m->in_tex = x.tex; m->in_inst = x.inst;
        m->in_ita = x.ita; m->in_ua = x.ua; m->in_offs = x.offs; m->in_fog = x.fog; m->in_sf = x.sf; m->in_df = x.df; m->in_at = x.at;
        m->eval();
        bool acc = drive && m->in_ready;
        tick(); cycles++;
        if (acc) {
            bool pass; uint32_t o = shade(x, buf[x.buf][x.pix], fogc, aref, pass);
            if (pass) buf[x.buf][x.pix] = o;
            q.pop_front();
        }
    }
    m->in_valid = 0;
    for (int k = 0; k < 20; k++) tick();
    // read both buffers back in every format
    for (int b = 0; b < 2; b++) for (int mode = 0; mode < 7; mode++) {
        int dither = I(0, 1), athr = I(0, 255), kk = I(0, 1);
        std::deque<int> exp;
        for (int p = 0; p < 1024 + 3; p++) {
            m->wb_valid = p < 1024; m->wb_buf = b; m->wb_pix = p & 1023; m->wb_mode = mode; m->wb_dither = dither; m->wb_athr = athr; m->wb_k = kk;
            tick();
            if (m->wo_valid) {
                int pp = m->wo_pix; uint32_t e = pack(buf[b][pp], pp, mode, dither, athr, kk);
                if (m->wo_data != e) { if (errors < 10) printf("buf %d mode %d pixel %d: %08x, expected %08x (colour %08x)\n", b, mode, pp, m->wo_data, e, buf[b][pp]); errors++; }
            }
        }
        m->wb_valid = 0;
    }
    printf("tsp_shade seed %d: %d pixels, %ld cycles: %s (%d errors)\n", seed, n, cycles, errors ? "FAIL" : "PASS", errors);
    delete m;
    return errors ? 1 : 0;
}
