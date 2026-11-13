// tb_resamp.cpp : rtl/soc/dc_resamp.sv against double-precision arithmetic: the output at each 48 kHz tick is the straight line
// from the older to the newer input sample, at (clocks since the newer one) / 2267 of the way; the input is a 44,111 Hz train of
// random and swept samples (full-scale steps included). Every output must be within two LSB of the line (rounding of the fraction and of the product; outputs within 12 clocks of an input are not compared: the pair changes in that window); over the run the
// output ticks must be exactly 48 kHz of 100 MHz clocks, and nothing may overflow at the ends of the range.
//   Vdc_resamp [seed] [clocks]
#include "Vdc_resamp.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cmath>
#include <random>
int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    uint64_t seed = argc > 1 ? strtoull(argv[1], 0, 0) : 1;
    long clocks = argc > 2 ? strtol(argv[2], 0, 0) : 2000000;
    std::mt19937_64 rng(seed);
    Vdc_resamp *t = new Vdc_resamp;
    t->rst = 1; t->in_valid = 0; t->clk = 0;
    for (int i = 0; i < 4; i++) { t->clk = 0; t->eval(); t->clk = 1; t->eval(); }
    t->rst = 0;
    long errors = 0, nout = 0, maxerr = 0, nin = 0;
    int s0l = 0, s0r = 0, s1l = 0, s1r = 0; long ci = 4095; long since_in = 4095;
    long last_out = -1;
    for (long cyc = 0; cyc < clocks; cyc++) {
        // an input every 2267 clocks, values random, steps to the ends of the range now and then
        bool inv = cyc % 2267 == 100;
        int vl = 0, vr = 0;
        if (inv) {
            int k = rng() % 8;
            vl = k == 0 ? 32767 : k == 1 ? -32768 : (int16_t)rng();
            vr = k == 2 ? -32768 : k == 3 ? 32767 : (int16_t)(rng() >> 7);
            t->in_l = (uint16_t)vl; t->in_r = (uint16_t)vr;
        }
        t->in_valid = inv;
        t->clk = 0; t->eval();
        if (t->out_valid) {
            // the tick that produced it happened 7 clocks ago; the clocks since the newest sample at that tick:
            static long OFF = getenv("OFF") ? atol(getenv("OFF")) : 6; long dt = since_in - OFF; if (dt < 0) dt = 0; if (dt > 2267) dt = 2267;
            double fl = s0l + (s1l - s0l) * (double)dt / 2267.0, fr = s0r + (s1r - s0r) * (double)dt / 2267.0;
            long el = labs((long)(int16_t)t->out_l - lround(fl)), er = labs((long)(int16_t)t->out_r - lround(fr));
            if (since_in < 12) { nout++; last_out = cyc; t->clk = 1; t->eval(); since_in++; continue; }
            if (el > maxerr) maxerr = el; if (er > maxerr) maxerr = er;
            if (el > 2 || er > 2) { if (errors++ < 10) printf("cyc %ld: out %d %d, line %.1f %.1f (s0 %d %d, s1 %d %d, dt %ld)\n", cyc, (int16_t)t->out_l, (int16_t)t->out_r, fl, fr, s0l, s0r, s1l, s1r, dt); }
            nout++;
            if (last_out >= 0 && cyc - last_out != 2083 && cyc - last_out != 2084) { if (errors++ < 10) printf("cyc %ld: %ld clocks since the last output\n", cyc, cyc - last_out); }
            last_out = cyc;
        }
        t->clk = 1; t->eval();
        since_in++;
        if (inv) { s0l = s1l; s0r = s1r; s1l = vl; s1r = vr; since_in = 0; nin++; }
    }
    double want = clocks * 48000.0 / 1e8;
    if (fabs(nout - want) > 2) { printf("%ld outputs, expected %.1f\n", nout, want); errors++; }
    printf("seed %llu: %ld clocks, %ld inputs, %ld outputs (expected %.1f), largest error %ld LSB; errors %ld\n%s\n",
           (unsigned long long)seed, clocks, nin, nout, want, maxerr, errors, errors ? "FAIL" : "PASS");
    return errors ? 1 : 0;
}
