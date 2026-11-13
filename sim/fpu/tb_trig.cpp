// tb_trig.cpp : FSCA's sequencer (rtl/sh4_fpu_trig.sv with the FMA unit and the tables) for all 65536 angles against (1) a C model of the same
// six fused multiply-adds (fmaf), bit for bit, and (2) sin and cos of the angle: the error stays within 1.5 x 2^-24.
#include "VTOP.h"
#include "verilated.h"
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cmath>
static float neg_half(float x) { return x == 0 ? 0.0f : -x / 2; }
int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    VTOP *t = new VTOP;
    const double K = 2 * M_PI / 65536;
    static float sa[256], ca[256], sa6[256], nca6[256], hh[64];
    for (int i = 0; i < 256; i++) { sa[i] = (float)sin(i * 64 * K); ca[i] = (float)cos(i * 64 * K); sa6[i] = (float)(sin(i * 64 * K) / 6); nca6[i] = (float)(-cos(i * 64 * K) / 6); }
    for (int j = 0; j < 64; j++) hh[j] = (float)(j * K);
    t->rst = 1; t->start = 0; t->clk = 0;
    for (int i = 0; i < 4; i++) { t->clk = 0; t->eval(); t->clk = 1; t->eval(); }
    t->rst = 0;
    long errors = 0, maxlat = 0; double maxerr = 0;
    int step = argc > 1 ? atoi(argv[1]) : 1;
    for (int ang = 0; ang < 65536; ang += step) {
        t->angle = ang; t->start = 1;
        long lat = 0;
        t->clk = 0; t->eval(); t->clk = 1; t->eval(); t->start = 0;
        while (!t->done && lat < 200) { t->clk = 0; t->eval(); t->clk = 1; t->eval(); lat++; }
        if (lat >= 200) { printf("angle %d: no answer\n", ang); errors++; break; }
        if (lat > maxlat) maxlat = lat;
        // the model
        int q = ang >> 14, r = ang & 0x3FFF, i = r >> 6; float h = hh[r & 63];
        float u = fmaf(h, nca6[i], neg_half(sa[i])), u2 = fmaf(h, sa6[i], neg_half(ca[i]));
        float v = fmaf(h, u, ca[i]), v2 = fmaf(h, u2, -sa[i]);
        float S = fmaf(h, v, sa[i]), C = fmaf(h, v2, ca[i]);
        float ws = q == 0 ? S : q == 1 ? C : q == 2 ? -S : -C, wc = q == 0 ? C : q == 1 ? -S : q == 2 ? -C : S;
        uint32_t gs = t->o_sin, gc = t->o_cos, es, ec; memcpy(&es, &ws, 4); memcpy(&ec, &wc, 4);
        if (gs != es || gc != ec) { if (errors++ < 8) printf("angle %d: sin %08x cos %08x, model %08x %08x\n", ang, gs, gc, es, ec); }
        float fs, fc; memcpy(&fs, &gs, 4); memcpy(&fc, &gc, 4);
        double tt = 2 * M_PI * ang / 65536, e = fmax(fabs(fs - sin(tt)), fabs(fc - cos(tt)));
        if (e > maxerr) maxerr = e;
        if (e > 1.5 * pow(2, -24)) { if (errors++ < 8) printf("angle %d: error %.3g\n", ang, e); }
        if (ang % 16384 == 0) { double es2 = ang == 0 ? 0 : ang == 16384 ? 1 : ang == 32768 ? 0 : -1, ec2 = ang == 0 ? 1 : ang == 16384 ? 0 : ang == 32768 ? -1 : 0; if (fs != es2 || fc != ec2) { errors++; printf("angle %d is not exact: %g %g\n", ang, fs, fc); } }
    }
    printf("largest error %.3g (%.2f x 2^-24), latency up to %ld clocks, %ld errors\n%s\n", maxerr, maxerr * pow(2, 24), maxlat, errors, errors ? "FAIL" : "PASS");
    return errors ? 1 : 0;
}
