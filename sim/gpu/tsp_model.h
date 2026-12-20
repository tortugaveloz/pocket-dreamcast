// tsp_model.h : the TSP back end's arithmetic (rtl/gpu/tsp_shade.sv's header), the write-back packing.
#pragma once
#include <cstdint>
static int lerp8(int a, int b, int f) { return (a + (((b - a) * f + 128) >> 8)) & 0xFF; }
static int mul8(int x, int y) { return (x * (y + (y >> 7))) >> 8; }
static int blend8(int a, int b, int f) { return (a + (((b - a) * (f + (f >> 7)) + 128) >> 8)) & 0xFF; }
static int C(uint32_t c, int i) { return (c >> (i * 8)) & 0xFF; }
struct Px { int buf, pix; uint32_t t[4]; int fu, fv; uint32_t base, off; int fogf, tex, inst, ita, ua, offs, fog, sf, df, at, fogv = 0;
            int shf = 256; };               // a modifier volume's shadow: the factor on the base and offset colours (256: none)

// fogc: FOG_COL_RAM (table fog); fogcv: FOG_COL_VERT (vertex fog, p.fogv)
static uint32_t shade(const Px &p, uint32_t dst, uint32_t fogc, uint32_t fogcv, int aref, bool &pass) {
    uint32_t t[4]; for (int k = 0; k < 4; k++) t[k] = p.ita ? (p.t[k] | 0xFF000000u) : p.t[k];
    uint32_t tex = 0;
    for (int i = 0; i < 4; i++) {
        int top = lerp8(C(t[0], i), C(t[1], i), p.fu), bot = lerp8(C(t[2], i), C(t[3], i), p.fu);
        tex |= (uint32_t)lerp8(top, bot, p.fv) << (i * 8);
    }
    int ta = C(tex, 3), col[4];
    for (int i = 0; i < 3; i++) {
        int tt = C(tex, i), bs = (C(p.base, i) * p.shf) >> 8;
        col[i] = !p.tex ? bs : p.inst == 0 ? tt : p.inst == 2 ? blend8(bs, tt, ta) : mul8(tt, bs);
    }
    int ba = p.ua ? C(p.base, 3) : 255;     // UseAlpha = 0: the vertex alpha is 255; the texture's alpha is kept
    col[3] = !p.tex ? ba : (p.inst <= 1) ? ta : p.inst == 2 ? ba : mul8(ta, ba);
    for (int i = 0; i < 3; i++) { int sum = col[i] + (p.offs ? (C(p.off, i) * p.shf) >> 8 : 0); col[i] = sum > 255 ? 255 : sum; }
    if (p.fog) for (int i = 0; i < 3; i++) col[i] = blend8(col[i], C(p.fogv ? fogcv : fogc, i), p.fogf);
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

