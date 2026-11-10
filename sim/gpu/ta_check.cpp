// ta_check.cpp : the TA's integer specification (ta_model.h) against ideal arithmetic (doubles; isp_model.h's ta() and
// front_model.h's ta_tsp()). No RTL. Usage: ta_check [n] [seed]
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <random>
#define LANES 4
#include "isp_model.h"
#include "front_model.h"
#include "ta_model.h"

static uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float bitsf(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static long fails = 0;
static void chk(bool ok, const char *what, long i, double got, double want, double tol) {
    if (ok) return;
    if (fails++ < 20) printf("FAIL %s (triangle %ld): got %.1f, ideal %.1f, tolerance %.1f\n", what, i, got, want, tol);
}
static void near(const char *what, long i, double got, double want, double mag) {
    double tol = 2 + std::fabs(mag) * std::ldexp(1.0, -22);
    chk(std::fabs(got - want) <= tol, what, i, got, want, tol);
}

int main(int argc, char **argv) {
    long n = argc > 1 ? atol(argv[1]) : 200000; unsigned seed = argc > 2 ? atoi(argv[2]) : 1;
    std::mt19937 rng(seed);
    auto uni = [&](double a, double b) { return std::uniform_real_distribution<double>(a, b)(rng); };
    long kept = 0, kmax = 0, kn = 0; double ksum = 0;
    for (long i = 0; i < n; i++) {
        int kind = rng() % 8;                   // 0: tiny, 1: huge / off screen, 2: equal depths, else ordinary
        float fx[3], fy[3], fz[3], fu[3], fv[3];
        double cx = uni(-50, 700), cy = uni(-50, 530), ext = kind == 0 ? uni(0.2, 4) : kind == 1 ? uni(500, 20000) : uni(4, 400);
        double zc = std::ldexp(uni(1, 2), (int)(rng() % 24) - 16), zr = kind == 2 ? 0 : uni(0, 0.9);
        for (int k = 0; k < 3; k++) {
            fx[k] = (float)(cx + uni(-ext, ext)); fy[k] = (float)(cy + uni(-ext, ext));
            fz[k] = (float)(zc * (1 + uni(-zr, zr))); fu[k] = (float)uni(-3, 3); fv[k] = (float)uni(-3, 3);
        }
        if (rng() % 16 == 0) fz[rng() % 3] = rng() % 2 ? 0.f : -1.f;
        uint32_t tsp = (rng() & 0x0001803F), tex = rng() % 4 == 0 ? 0x80000000u : 0;
        tam::TA t; t.tsp = tsp; t.tex = tex;
        tam::Vtx v[3];
        for (int k = 0; k < 3; k++) {
            v[k].x = (int32_t)tam::f2i_sat(fbits(fx[k]), 4, 20); v[k].y = (int32_t)tam::f2i_sat(fbits(fy[k]), 4, 20);
            v[k].zf = fbits(fz[k]); v[k].u = t.uvfix(fbits(fu[k]), false); v[k].v = t.uvfix(fbits(fv[k]), true);
            v[k].base = rng(); v[k].off = rng();
            double wx = std::floor((double)fx[k] * 16 + 0.5); wx = std::max(-524288.0, std::min(524287.0, wx));
            chk(v[k].x == wx, "x", i, v[k].x, wx, 0);
        }
        tam::Setup s; tam::setup(v, 0, 0, 0, -1, -1, t.uvmask(false), t.uvmask(true), s);
        // ---- the ISP record against isp_model's ta()
        FTri ft; Rec ir;
        for (int k = 0; k < 3; k++) { ft.x[k] = v[k].x / 16.0; ft.y[k] = v[k].y / 16.0; ft.z[k] = fz[k]; }
        ft.tag = 0; ft.cmp = 0; ft.zwd = 0;
        bool ok = ta(ft, ir);
        int64_t d0 = (int64_t)(v[1].x - v[0].x) * (v[2].y - v[0].y) - (int64_t)(v[1].y - v[0].y) * (v[2].x - v[0].x);
        chk(ok == (d0 != 0), "degenerate", i, ok, d0 != 0, 0);
        if (!ok) { chk(!s.keep, "kept a degenerate", i, 1, 0, 0); continue; }
        if (!s.keep) continue;                  // covers no pixel centre
        kept++;
        const Rec &r = s.isp;
        for (int k = 0; k < 3; k++) {
            chk(r.x[k] == ir.x[k] && r.y[k] == ir.y[k], "vertex order", i, r.x[k], ir.x[k], 0);
            chk(r.bias[k] == ir.bias[k], "bias", i, r.bias[k], ir.bias[k], 0);
        }
        chk(r.ze == ir.ze, "ze", i, r.ze, ir.ze, 0);
        chk(std::fabs((double)r.z0 - (double)ir.z0) <= 64, "z0", i, r.z0, ir.z0, 64);
        // gradients: ideal from the model's own block-fixed depths
        tam::Vtx w[3] = {v[0], v[1], v[2]}; if (s.sw) std::swap(w[1], w[2]);
        double Z[3];
        for (int k = 0; k < 3; k++) {
            int e = (w[k].zf >> 31) ? 0 : (w[k].zf >> 23) & 0xFF;
            Z[k] = e ? (double)tam::fixsat((int64_t)((w[k].zf & 0x7FFFFF) | 0x800000) << 2, r.ze - e, 28) : 0;
        }
        double dx1 = w[1].x - w[0].x, dy1 = w[1].y - w[0].y, dx2 = w[2].x - w[0].x, dy2 = w[2].y - w[0].y, d = dx1 * dy2 - dy1 * dx2;
        auto c34 = [](double x) { return std::max(-8589934592.0, std::min(8589934591.0, x)); };
        double gx = c34(((Z[1] - Z[0]) * dy2 - (Z[2] - Z[0]) * dy1) / d * 1024), gy = c34(((Z[2] - Z[0]) * dx1 - (Z[1] - Z[0]) * dx2) / d * 1024);
        near("dzx", i, (double)r.dzx, gx, gx); near("dzy", i, (double)r.dzy, gy, gy);
        // ---- the TSP record
        const fm::TRec &q = s.tsp;
        double c27 = 67108863.0;
        auto c = [&](double x) { return std::max(-c27 - 1, std::min(c27, x)); };
        double A1 = c(8 * dy2 * Z[1] / d), B1 = c(-8 * dx2 * Z[1] / d), A2 = c(-8 * dy1 * Z[2] / d), B2 = c(8 * dx1 * Z[2] / d);
        near("A1", i, (double)q.A[0], A1, A1); near("B1", i, (double)q.B[0], B1, B1);
        near("A2", i, (double)q.A[1], A2, A2); near("B2", i, (double)q.B[1], B2, B2);
        double ccx = 16 * q.xr + 8 - w[0].x, ccy = 16 * q.yr + 8 - w[0].y;
        double C1 = (ccx * dy2 - ccy * dx2) * Z[1] / d / 2, C2 = (ccy * dx1 - ccx * dy1) * Z[2] / d / 2;
        auto wrapd = [](double got, double want) { double m = std::fmod(got - want, 134217728.0); if (m < -67108864.0) m += 134217728.0; if (m > 67108864.0) m -= 134217728.0; return m; };
        chk(std::fabs(wrapd((double)q.C[0], C1)) <= 2 + std::fabs(C1) * std::ldexp(1.0, -22), "C1", i, (double)q.C[0], C1, 0);
        chk(std::fabs(wrapd((double)q.C[1], C2)) <= 2 + std::fabs(C2) * std::ldexp(1.0, -22), "C2", i, (double)q.C[1], C2, 0);
        chk(q.xr == std::max(0, std::min(2047, w[0].x >> 4)), "xr", i, q.xr, 0, 0);
        // against front_model's ta_tsp (the ideal the TSP tests used): exponent, texture coordinates, colours, LOD
        fm::FVert fvv[3]; fm::TRec id;
        for (int k = 0; k < 3; k++) {
            int j = s.sw ? (k == 0 ? 0 : 3 - k) : k;
            fvv[k] = {v[j].x / 16.0, v[j].y / 16.0, (double)(fz[j] > 0 ? fz[j] : 0), fu[j], fv[j], v[j].base, v[j].off};
        }
        bool zpos = fz[0] > 0 && fz[1] > 0 && fz[2] > 0;
        fm::ta_tsp(fvv, tsp, tex, 1, 1, id);
        if (fz[0] > 0 || fz[1] > 0 || fz[2] > 0) chk(q.sp == id.sp, "sp", i, q.sp, id.sp, 0);
        auto per = [](int64_t a, int64_t b, int32_t m) { int64_t dd = std::llabs(a - b); return dd <= 1 || (m >= 0 && std::llabs(dd - (m + 1)) <= 1); };   // a tie at the period's end
        chk(per(q.U0, id.U0, t.uvmask(false)), "U0", i, (double)q.U0, (double)id.U0, 1);
        chk(per(q.V0, id.V0, t.uvmask(true)), "V0", i, (double)q.V0, (double)id.V0, 1);
        chk(std::llabs(q.dU1 - id.dU1) <= 2 && std::llabs(q.dU2 - id.dU2) <= 2, "dU", i, (double)q.dU1, (double)id.dU1, 2);
        chk(std::llabs(q.dV1 - id.dV1) <= 2 && std::llabs(q.dV2 - id.dV2) <= 2, "dV", i, (double)q.dV1, (double)id.dV1, 2);
        chk(q.c0 == id.c0 && q.o0 == id.o0, "c0", i, q.c0, id.c0, 0);
        for (int j = 0; j < 4; j++) chk(q.bd1[j] == id.bd1[j] && q.bd2[j] == id.bd2[j] && q.od1[j] == id.od1[j] && q.od2[j] == id.od2[j], "colour deltas", i, 0, 0, 0);
        bool satd = false;
        for (double x : {A1, B1, A2, B2}) satd |= std::fabs(x) >= c27;
        for (int64_t x : {id.dU1, id.dU2, id.dV1, id.dV2}) satd |= std::llabs(x) >= 16777215;
        if (zpos && kind == 2 && !satd && id.k > -2000 && id.k < 2000) {     // equal depths: the LOD constant is the same at any point
            long dk = std::labs((long)q.k - id.k); kmax = std::max(kmax, dk); ksum += dk; kn++;
            chk(dk <= 4, "K", i, q.k, id.k, 4);
        }
    }
    printf("ta_check: %ld triangles, %ld kept, LOD constant |error| max %ld mean %.2f (1/16 level, %ld equal-depth triangles): %s\n",
           n, kept, kmax, kn ? ksum / kn : 0.0, kn, fails ? "FAIL" : "PASS");
    return fails ? 1 : 0;
}
