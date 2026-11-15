// isp_model.h : the ISP's arithmetic as the RTL does it (the specification; docs/gpu.md 5). Needs LANES.
#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
static const int L = LANES, LG = (L == 1 ? 0 : L == 2 ? 1 : L == 4 ? 2 : 3), D = 1024 / L;
// mv: a modifier volume's triangle (cmp is then the volume instruction: 1 / 2 = last of an inclusion / exclusion volume);
// mv = 2: no triangle, the volume's end alone
struct Rec { int32_t x[3], y[3]; int bias[3]; int ze; uint32_t z0; int64_t dzx, dzy; uint32_t tag; int cmp, zwd; int mv = 0; };
struct FTri { double x[3], y[3], z[3]; uint32_t tag; int cmp, zwd; };

static int64_t sext(int64_t v, int b) { return (v << (64 - b)) >> (64 - b); }

// ---- TA model: float triangle -> record (false: degenerate)
static bool ta(const FTri &t, Rec &r) {
    int32_t x[3], y[3]; double z[3];
    for (int i = 0; i < 3; i++) {
        double fx = std::nearbyint(t.x[i] * 16), fy = std::nearbyint(t.y[i] * 16);
        x[i] = (int32_t)std::max(-524288.0, std::min(524287.0, fx));
        y[i] = (int32_t)std::max(-524288.0, std::min(524287.0, fy));
        z[i] = t.z[i];
    }
    int64_t d = (int64_t)(x[1] - x[0]) * (y[2] - y[0]) - (int64_t)(y[1] - y[0]) * (x[2] - x[0]);
    if (d == 0) return false;
    if (d < 0) { std::swap(x[1], x[2]); std::swap(y[1], y[2]); std::swap(z[1], z[2]); d = -d; }
    for (int e = 0; e < 3; e++) {
        r.x[e] = x[e]; r.y[e] = y[e];
        int64_t a = y[e] - y[(e + 1) % 3], b = x[(e + 1) % 3] - x[e];
        bool incl = (a > 0) || (a == 0 && b > 0);
        r.bias[e] = incl ? 0 : 1;
    }
    // block-fixed depth
    uint32_t zb[3]; int ze = 0;
    for (int i = 0; i < 3; i++) { float f = (float)z[i]; memcpy(&zb[i], &f, 4); if (zb[i] >> 31) zb[i] = 0; ze = std::max(ze, (int)((zb[i] >> 23) & 0xFF)); }
    int64_t Z[3];
    for (int i = 0; i < 3; i++) {
        int e = (zb[i] >> 23) & 0xFF;
        uint64_t m = e ? ((zb[i] & 0x7FFFFF) | 0x800000) : 0;
        int sh = ze - e;
        Z[i] = sh >= 32 ? 0 : (int64_t)((m << 8) >> sh);
    }
    double dx1 = x[1] - x[0], dy1 = y[1] - y[0], dx2 = x[2] - x[0], dy2 = y[2] - y[0];
    double dZ1 = (double)(Z[1] - Z[0]), dZ2 = (double)(Z[2] - Z[0]);
    double gx = (dZ1 * dy2 - dZ2 * dy1) / (double)d * 16.0, gy = (dZ2 * dx1 - dZ1 * dx2) / (double)d * 16.0;
    auto c34 = [](double v) { v = std::nearbyint(v); return (int64_t)std::max(-8589934592.0, std::min(8589934591.0, v)); };
    r.ze = ze; r.z0 = (uint32_t)Z[0]; r.dzx = c34(gx); r.dzy = c34(gy);
    r.tag = t.tag; r.cmp = t.cmp; r.zwd = t.zwd;
    return true;
}

// ---- per-tile setup and pixel values (as the RTL)
struct TSet { bool empty; int seg0, seg1, by0, by1; int64_t E[3], A16[3], B16[3], Z; };
static int64_t sat(int64_t v, int64_t hi, int64_t lo) { return v > hi ? hi : v < lo ? lo : v; }
static TSet tsetup(const Rec &r, int tx, int ty) {
    TSet s{};
    int32_t mnx = std::min({r.x[0], r.x[1], r.x[2]}), mxx = std::max({r.x[0], r.x[1], r.x[2]});
    int32_t mny = std::min({r.y[0], r.y[1], r.y[2]}), mxy = std::max({r.y[0], r.y[1], r.y[2]});
    int ix0 = (mnx + 7) >> 4, ix1 = (mxx - 8) >> 4, iy0 = (mny + 7) >> 4, iy1 = (mxy - 8) >> 4;
    int lx = std::max(ix0, tx * 32), hx = std::min(ix1, tx * 32 + 31), ly = std::max(iy0, ty * 32), hy = std::min(iy1, ty * 32 + 31);
    s.empty = lx > hx || ly > hy;
    if (s.empty) return s;
    s.seg0 = (lx & 31) >> LG; s.seg1 = (hx & 31) >> LG; s.by0 = ly & 31; s.by1 = hy & 31;
    int64_t sx = ((int64_t)(lx & ~(L - 1)) << 4) + 8, sy = ((int64_t)ly << 4) + 8;
    for (int e = 0; e < 3; e++) {
        int64_t a = r.y[e] - r.y[(e + 1) % 3], b = r.x[(e + 1) % 3] - r.x[e];
        s.E[e] = sat(a * (sx - r.x[e]) + b * (sy - r.y[e]) - r.bias[e], 0x1FFFFFFFFLL, -0x200000000LL);
        s.A16[e] = a * 16; s.B16[e] = b * 16;
    }
    int64_t zs = (int64_t)r.dzx * (sx - r.x[0]) + (int64_t)r.dzy * (sy - r.y[0]) + ((int64_t)r.z0 << 4);
    s.Z = zs >> 4;                 // the RTL keeps it modulo 2^35 (exact for covered pixels)
    return s;
}
static uint32_t to_float(uint64_t z, int ze) {
    if (z == 0) return 0;
    int lz = 0; while (!((z << lz) & 0x80000000u)) lz++;
    uint32_t n = (uint32_t)(z << lz);
    int e = ze - lz;
    if (e <= 0) return 0;
    return ((uint32_t)e << 23) | ((n >> 8) & 0x7FFFFF);
}
static bool zcmp(int m, uint32_t a, uint32_t b) {
    switch (m) { case 0: return false; case 1: return a < b; case 2: return a == b; case 3: return a <= b;
                 case 4: return a > b; case 5: return a != b; case 6: return a >= b; default: return true; }
}
// visit the covered pixels of a record in a tile: f(pixel index, float depth)
template <class F> static void raster(const Rec &r, int tx, int ty, F f) {
    TSet s = tsetup(r, tx, ty);
    if (s.empty) return;
    for (int j = s.by0; j <= s.by1; j++)
        for (int i = s.seg0 * L; i < (s.seg1 + 1) * L; i++) {
            int64_t ci = i - s.seg0 * L, cj = j - s.by0;
            bool in = true;
            for (int e = 0; e < 3; e++) if (s.E[e] + ci * s.A16[e] + cj * s.B16[e] < 0) in = false;
            if (!in) continue;
            int64_t z = sext(s.Z + ci * r.dzx + cj * r.dzy, 35);
            uint64_t zc = z < 0 ? 0 : z > 0xFFFFFFFFLL ? 0xFFFFFFFFull : (uint64_t)z;
            f(j * 32 + i, to_float(zc, r.ze));
        }
}

// ---- the expected result of a pass
struct PassRes { bool trans, more; std::vector<uint32_t> tag; std::vector<uint8_t> hit; std::vector<uint32_t> z; bool pt = false;
                 std::vector<uint8_t> shd; };      // shd: the pixel is inside the pass's modifier volumes (empty: none)

