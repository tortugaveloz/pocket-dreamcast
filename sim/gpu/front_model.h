// front_model.h : the TSP front end's specification (rtl/gpu/tsp_front.sv's header, docs/gpu.md 5d): the triangle's
// parameter record (and a TA-side builder from a float triangle), and per pixel the values tsp_shade receives.
// Texel addressing and decoding from the definitions (docs/gpu.md 5c), independently of the RTL's structure.
#pragma once
#include <cstdint>
#include <cmath>
#include <vector>
#include <algorithm>

namespace fm {
static int fold(int c, int s, int cl, int fl) {
    if (cl) return c < 0 ? 0 : c >= s ? s - 1 : c;
    int m = ((c % (2 * s)) + 2 * s) % (2 * s);
    if (fl) return m >= s ? 2 * s - 1 - m : m;
    return m % s;
}
static uint32_t twid(int u, int v, int w, int h) {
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

// ---- the record
struct TRec {
    uint32_t tsp, tex;
    int xr, yr, sp, k, texon, offon;
    int shd = 0;                                // the polygon takes the modifier volumes' shadow
    int64_t C[2], A[2], B[2];                   // 27-bit signed
    int64_t U0, dU1, dU2, V0, dV1, dV2;         // 25-bit signed
    uint32_t c0, o0;                            // ARGB8888
    int bd1[4], bd2[4], od1[4], od2[4];         // 9-bit signed, B G R A
};
static uint64_t fld(int64_t v, int bits) { return (uint64_t)v & ((1ull << bits) - 1); }
static void pack(const TRec &r, uint64_t b[12]) {
    for (int i = 0; i < 12; i++) b[i] = 0;
    b[0] = r.tsp | (uint64_t)r.tex << 32;
    b[1] = fld(r.C[0], 27) | fld(r.A[0], 27) << 27 | fld(r.xr, 10) << 54;
    b[2] = fld(r.B[0], 27) | fld(r.C[1], 27) << 27 | fld(r.yr, 10) << 54;
    b[3] = fld(r.A[1], 27) | fld(r.B[1], 27) << 27 | fld(r.sp, 8) << 54 | (uint64_t)((r.xr >> 10) & 1) << 62 | (uint64_t)((r.yr >> 10) & 1) << 63;
    b[4] = fld(r.U0, 25) | fld(r.dU1, 25) << 25 | fld(r.k, 12) << 50 | (uint64_t)r.texon << 62 | (uint64_t)r.offon << 63;
    b[5] = fld(r.dU2, 25) | fld(r.V0, 25) << 25;
    b[6] = fld(r.dV1, 25) | fld(r.dV2, 25) << 25;
    b[7] = r.c0 | (uint64_t)r.o0 << 32;
    for (int j = 0; j < 4; j++) {
        b[8] |= fld(r.bd1[j], 9) << (9 * j); b[9] |= fld(r.bd2[j], 9) << (9 * j);
        b[10] |= fld(r.od1[j], 9) << (9 * j); b[11] |= fld(r.od2[j], 9) << (9 * j);
    }
    uint32_t t = r.tsp;
    b[8] |= (uint64_t)((t >> 6) & 3) << 36 | (uint64_t)((t >> 19) & 1) << 38 | (uint64_t)((t >> 20) & 1) << 39 |
            (uint64_t)((t >> 22) & 3) << 40 | (uint64_t)((t >> 26) & 7) << 42 | (uint64_t)((t >> 29) & 7) << 45 |
            (uint64_t)r.texon << 48 | (uint64_t)r.offon << 49 | (uint64_t)r.shd << 50;
}

// ---- a float triangle -> the record (the TA's job)
struct FVert { double x, y, w1; double u, v; uint32_t base, off; };   // w1 = 1/w; u, v normalised (1.0 = the texture)
static int64_t sat(double v, int bits) {
    double lim = std::ldexp(1.0, bits - 1);
    v = std::nearbyint(v); return (int64_t)std::max(-lim, std::min(lim - 1, v));
}
static void ta_tsp(const FVert vt[3], uint32_t tsp, uint32_t tex, int texon, int offon, TRec &r) {
    r.tsp = tsp; r.tex = tex; r.texon = texon; r.offon = offon;
    r.xr = std::max(0, std::min(2047, (int)std::floor(vt[0].x))); r.yr = std::max(0, std::min(2047, (int)std::floor(vt[0].y)));
    double x0 = vt[0].x, y0 = vt[0].y, x1 = vt[1].x, y1 = vt[1].y, x2 = vt[2].x, y2 = vt[2].y;
    double D = (x1 - x0) * (y2 - y0) - (y1 - y0) * (x2 - x0);
    double wmax = std::max({vt[0].w1, vt[1].w1, vt[2].w1});
    int ex; std::frexp(wmax, &ex);              // wmax < 2^ex
    r.sp = ex - 25;                             // S < 2^25 inside the triangle
    double sc = std::ldexp(1.0, -r.sp);
    for (int k = 0; k < 2; k++) {
        // lambda_k at a pixel's centre (X + 0.5, Y + 0.5), times W_k
        double ax, ay, a0;
        if (k == 0) { ax = (y2 - y0) / D; ay = -(x2 - x0) / D; a0 = (-(x0) * (y2 - y0) + (y0) * (x2 - x0)) / D; }
        else        { ax = -(y1 - y0) / D; ay = (x1 - x0) / D; a0 = ((x0) * (y1 - y0) - (y0) * (x1 - x0)) / D; }
        double W = vt[k + 1].w1;
        double cx = r.xr + 0.5, cy = r.yr + 0.5;
        r.A[k] = sat(ax * W * sc, 27); r.B[k] = sat(ay * W * sc, 27);
        int64_t c = (int64_t)std::nearbyint((a0 + ax * cx + ay * cy) * W * sc);
        r.C[k] = ((c % (1ll << 27)) + (1ll << 27)) % (1ll << 27);
        if (r.C[k] >= (1ll << 26)) r.C[k] -= (1ll << 27);
    }
    int usz = ((tsp >> 3) & 7) + 3, vsz = (tex >> 31) ? usz : (tsp & 7) + 3;
    double tw = (double)(1 << usz) * 256, th = (double)(1 << vsz) * 256;
    double U[3], V[3];
    for (int i = 0; i < 3; i++) { U[i] = vt[i].u * tw; V[i] = vt[i].v * th; }
    // wrap / flip: move U0 into [0, 2 size) (the period of both)
    if (!((tsp >> 16) & 1)) { double sh = std::floor(U[0] / (2 * tw)) * 2 * tw; for (auto &x : U) x -= sh; }
    if (!((tsp >> 15) & 1)) { double sh = std::floor(V[0] / (2 * th)) * 2 * th; for (auto &x : V) x -= sh; }
    r.U0 = sat(U[0], 25); r.dU1 = sat(U[1] - U[0], 25); r.dU2 = sat(U[2] - U[0], 25);
    r.V0 = sat(V[0], 25); r.dV1 = sat(V[1] - V[0], 25); r.dV2 = sat(V[2] - V[0], 25);
    // LOD constant: log2 of the texel step at the centroid minus 2 log2 w there, in 1/16
    {
        double cx = (x0 + x1 + x2) / 3, cy = (y0 + y1 + y2) / 3;
        double l1 = ((cx - x0) * (y2 - y0) - (cy - y0) * (x2 - x0)) / D, l2 = ((x1 - x0) * (cy - y0) - (y1 - y0) * (cx - x0)) / D;
        double l0 = 1 - l1 - l2, Wc = l0 * vt[0].w1 + l1 * vt[1].w1 + l2 * vt[2].w1;
        auto at = [&](double x, double y, int c) {
            double m1 = ((x - x0) * (y2 - y0) - (y - y0) * (x2 - x0)) / D, m2 = ((x1 - x0) * (y - y0) - (y1 - y0) * (x - x0)) / D, m0 = 1 - m1 - m2;
            double w = m0 * vt[0].w1 + m1 * vt[1].w1 + m2 * vt[2].w1;
            double a = c ? (m0 * vt[0].w1 * V[0] + m1 * vt[1].w1 * V[1] + m2 * vt[2].w1 * V[2]) : (m0 * vt[0].w1 * U[0] + m1 * vt[1].w1 * U[1] + m2 * vt[2].w1 * U[2]);
            return a / w / 256;
        };
        double rho = 1e-9;
        for (int c = 0; c < 2; c++) {
            rho = std::max(rho, std::fabs(at(cx + 1, cy, c) - at(cx, cy, c)));
            rho = std::max(rho, std::fabs(at(cx, cy + 1, c) - at(cx, cy, c)));
        }
        r.k = (int)std::max(-2048.0, std::min(2047.0, std::nearbyint(16 * (std::log2(rho) + 2 * std::log2(Wc)))));
    }
    r.c0 = vt[0].base; r.o0 = vt[0].off;
    for (int j = 0; j < 4; j++) {
        auto ch = [&](uint32_t c) { return (int)((c >> (8 * j)) & 0xFF); };
        r.bd1[j] = ch(vt[1].base) - ch(vt[0].base); r.bd2[j] = ch(vt[2].base) - ch(vt[0].base);
        r.od1[j] = ch(vt[1].off) - ch(vt[0].off);   r.od2[j] = ch(vt[2].off) - ch(vt[0].off);
    }
}

// ---- per pixel
struct Out { uint32_t t[4]; int fu, fv; uint32_t base, off; int fogf, tex, inst, ita, ua, offs, fog, fogv, sf, df, shd; };
// table fog: FOG_DENSITY and FOG_TABLE as the registers hold them (the testbench sets them)
struct FogCfg { uint32_t den = 0; uint16_t tab[128] = {}; };
static FogCfg fogcfg;
static long fogstat[3];                         // table fog pixels: below the table, in it, above it
// the table's factor for a pixel's 1/w (the ISP's float): s = 1/w * density clamped to [1, 256), the entry by
// {log2 s, 4 bits}, 8 more bits between the entry's two bytes
static int fog_table(uint32_t z) {
    int m = (fogcfg.den >> 8) & 0xFF, E = (int8_t)(fogcfg.den & 0xFF), lz = 0, idx, fr;
    if (m) while (!(m & 0x80)) { m <<= 1; lz++; }
    int e = z >> 23; uint32_t f = z & 0x7FFFFF;
    int64_t P = (int64_t)(0x1000 | (f >> 11)) * m;              // Q2.19
    int X = e - 127 + E - lz, mant;
    if (P >> 20) { X++; mant = (int)(P >> 8) & 0xFFF; } else mant = (int)(P >> 7) & 0xFFF;
    if (!m || X < 0) { idx = 0; fr = 0; fogstat[0]++; } else if (X > 7) { idx = 127; fr = 255; fogstat[2]++; }
    else { idx = X << 4 | mant >> 8; fr = mant & 0xFF; fogstat[1]++; }
    int hi = fogcfg.tab[idx] >> 8, lo = fogcfg.tab[idx] & 0xFF, d = (lo - hi) * fr;
    return hi + (d >= 0 ? d >> 8 : -((-d + 255) >> 8));         // floor
}
static int64_t sx(int64_t v, int bits) { return (v << (64 - bits)) >> (64 - bits); }
static int recip(uint32_t f) {
    auto T0 = [](int i) { return (int64_t)((((1ll << 28) / (512 + i)) + 1) >> 1); };
    int i = f >> 14, d = f & 0x3FFF;
    return (int)(T0(i) - (((T0(i) - T0(i + 1)) * d) >> 14));
}
static int bsh(int64_t q, int s) {
    if (q <= 0) return 0;
    if (s < 0) return 1 << 20;
    if (s > 46) return 0;
    int64_t t = q >> s;
    return t > (1 << 20) ? 1 << 20 : (int)t;
}
static uint32_t tri4(int k) { return (uint32_t)(((1ull << (2 * k)) - 1) / 3); }
// mem: video memory in the 64-bit view (bytes; anything with [] and size()); pal: palette entries; pf: PAL_RAM_CTRL;
// stride: TEXT_CONTROL
template <class Mem>
static Out front(const TRec &r, int X, int Y, uint32_t z, const Mem &mem, const std::vector<uint32_t> &pal,
                 int pf, int stride) {
    Out o{};
    int e = z >> 23; uint32_t f = z & 0x7FFFFF;
    int64_t dx = X - r.xr, dy = Y - r.yr;
    int rr = recip(f), b[2];
    for (int k = 0; k < 2; k++) {
        int64_t S = sx(r.C[k] + r.A[k] * dx + r.B[k] * dy, 27);
        b[k] = bsh(S * rr, e - r.sp - 129);
    }
    auto fdiv = [](int64_t a, int sh) { return a >> sh; };      // arithmetic: floor
    int64_t U = r.U0 + fdiv((int64_t)b[0] * r.dU1 + (int64_t)b[1] * r.dU2, 20);
    int64_t V = r.V0 + fdiv((int64_t)b[0] * r.dV1 + (int64_t)b[1] * r.dV2, 20);
    int c1 = b[0] >> 12, c2 = std::min(b[1] >> 12, 256 - c1);
    for (int j = 0; j < 4; j++) {
        int cb = (int)((r.c0 >> (8 * j)) & 0xFF) + (int)fdiv(r.bd1[j] * c1 + r.bd2[j] * c2 + 128, 8);
        int co = (int)((r.o0 >> (8 * j)) & 0xFF) + (int)fdiv(r.od1[j] * c1 + r.od2[j] * c2 + 128, 8);
        o.base |= (uint32_t)cl8(cb) << (8 * j); o.off |= (uint32_t)cl8(co) << (8 * j);
    }
    uint32_t tsp = r.tsp, tex = r.tex;
    o.fogv = ((tsp >> 22) & 3) == 1; o.fogf = o.fogv ? o.off >> 24 : fog_table(z); o.tex = r.texon; o.offs = r.offon; o.shd = r.shd; o.inst = (tsp >> 6) & 3; o.ita = (tsp >> 19) & 1; o.ua = (tsp >> 20) & 1;
    o.fog = ((tsp >> 22) & 2) == 0; o.sf = tsp >> 29; o.df = (tsp >> 26) & 7;
    // level
    static const int DADJ[16] = {0, -32, -16, -7, 0, 5, 9, 13, 16, 19, 21, 23, 25, 27, 29, 31};
    int usz = ((tsp >> 3) & 7) + 3, vsz = (tsp & 7) + 3, mip = tex >> 31, lvl = 0;
    if (mip) vsz = usz;
    int l2w = 16 * (127 - e) - (int)(f >> 19), lod = r.k + 2 * l2w + DADJ[(tsp >> 8) & 15] + 8;
    if (mip && lod >= 0) lvl = std::min(lod >> 4, usz);
    // texel coordinates
    int bil = ((tsp >> 13) & 3) != 0;
    int64_t ul = sx(U, 26) >> lvl, vl = sx(V, 26) >> lvl;
    if (bil) { ul -= 128; vl -= 128; }
    auto s16 = [](int64_t x) { return (int)std::max<int64_t>(-32768, std::min<int64_t>(32767, x)); };
    int ui = s16(ul >> 8), vi = s16(vl >> 8);
    o.fu = bil ? (int)(ul & 255) : 0; o.fv = bil ? (int)(vl & 255) : 0;
    int lu = usz - lvl, lv = vsz - lvl, W = 1 << lu, H = 1 << lv;
    int fmt = (tex >> 27) & 7, vq = (tex >> 30) & 1, twd = vq || fmt >= 5 || !((tex >> 26) & 1), strd = !twd && ((tex >> 25) & 1);
    uint32_t moff = 0;
    if (mip) {
        int k = lu;
        if (vq) moff = k == 0 ? 0 : 1 + tri4(k - 1);
        else if (fmt == 5) moff = 3 + (tri4(k) + 1) / 2;
        else if (fmt == 6) moff = 3 + tri4(k);
        else moff = 6 + 2 * tri4(k);
    }
    uint32_t b8 = (tex & 0x1FFFFF) * 8 + moff, MEM = (uint32_t)mem.size();
    int palsel = (tex >> 21) & 63;
    for (int k = 0; k < 4; k++) {
        int uu = fold(ui + (k & 1), W, (tsp >> 16) & 1, (tsp >> 18) & 1), vv = fold(vi + (k >> 1), H, (tsp >> 15) & 1, (tsp >> 17) & 1);
        if (!r.texon) { o.t[k] = 0; continue; }
        if (vq) {
            uint32_t a = (b8 + 2048 + twid(uu / 2, vv / 2, W > 1 ? W / 2 : 1, H > 1 ? H / 2 : 1)) & (MEM - 1);
            uint32_t ent = ((tex & 0xFFFFF) + mem[a]) & 0xFFFFF, sub = (uu & 1) << 1 | (vv & 1);
            uint32_t t = mem[(ent * 8 + 2 * sub) & (MEM - 1)] | mem[(ent * 8 + 2 * sub + 1) & (MEM - 1)] << 8;
            o.t[k] = decode(fmt >= 5 ? 0 : fmt, pf, t, t, 0, 0);
            continue;
        }
        uint32_t idx = twd ? twid(uu, vv, W, H) : (uint32_t)vv * (strd ? stride * 32 : W) + uu;
        if (fmt == 5) { int by = mem[(b8 + idx / 2) & (MEM - 1)]; o.t[k] = decode(5, pf, 0, 0, 0, pal[palsel * 16 + ((idx & 1) ? by >> 4 : by & 15)]); }
        else if (fmt == 6) o.t[k] = decode(6, pf, 0, 0, 0, pal[(palsel >> 4) * 256 + mem[(b8 + idx) & (MEM - 1)]]);
        else {
            uint32_t a = (b8 + 2 * idx) & (MEM - 1), w = a & ~3u;
            uint32_t pr = mem[w] | mem[w + 1] << 8 | mem[w + 2] << 16 | (uint32_t)mem[w + 3] << 24;
            int odd = (a >> 1) & 1;
            o.t[k] = decode(fmt, pf, odd ? pr >> 16 : pr & 0xFFFF, odd ? pr & 0xFFFF : pr >> 16, odd, 0);
        }
    }
    return o;
}
// the background plane (flat, untextured): its base colour and its TSP instruction word's alpha and blend fields
static Out front_bg(uint32_t col, uint32_t tsp) {
    Out o{}; o.base = col; o.ua = (tsp >> 20) & 1; o.sf = tsp >> 29; o.df = (tsp >> 26) & 7; return o;
}
// the plane as software writes it at word address w of mem (32-bit view), ISP_BACKGND_T = bgt: the colour's word
template <class Mem>
static uint32_t bg_word(const Mem &mem, uint32_t w, int i) {
    uint32_t a = ((w + i) * 4) & 0x7FFFFF;
    return mem[a] | mem[a + 1] << 8 | mem[a + 2] << 16 | (uint32_t)mem[a + 3] << 24;
}
template <class Mem>
static Out front_bg_plane(const Mem &mem, uint32_t param_base, uint32_t bgt) {
    uint32_t w = ((param_base & 0x700000) >> 2) + ((bgt >> 3) & 0x1FFFFF);
    uint32_t i0 = bg_word(mem, w, 0), i1 = bg_word(mem, w, 1);
    int vs = 3 + ((bgt >> 24) & 7), last = (bgt & 7) + 2, tex = (i0 >> 25) & 1, uv16 = (i0 >> 22) & 1;
    return front_bg(bg_word(mem, w, 3 + vs * last + 3 + (tex ? (uv16 ? 1 : 2) : 0)), i1);
}
}  // namespace fm
