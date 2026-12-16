// ck2.h: the testbench's clock edges.  Without CPU200BU one clock; with it clk2 (the CPU's clock, 150 - 167 MHz, docs/soc200.md section 10) runs beside clk (100 MHz): the two are
// independent clocks of one PLL (dc_cpu2x is an asynchronous crossing), their rising edges coincide whenever the ratio says so.  clk2's period in ps is CK2_PN / CK2_PD:
//    150 MHz  20000 / 3  (default)      166.67 MHz  6000 / 1      200 MHz  5000 / 1          (-DCK2_PN=6000L -DCK2_PD=1L)
// Boundaries (half periods) are numbered from 0 (the rising edge at time 0 of both clocks): clk's boundary i is at i * 5000 ps, clk2's j at j * PN / (2 PD); even boundaries rise.
// CLK_FALL(m) / CLK_RISE(m) run the model to the next falling / rising edge of clk, with every clk2 edge on the way (one eval per time with an edge).
#pragma once
#ifdef CPU200BU
#ifndef CK2_PN
#define CK2_PN 20000L
#define CK2_PD 3L
#endif
struct Ck2 {
    long i1 = 1, j2 = 1;                                             // the next boundaries (boundary 0 is the start: both clocks high)
    long t1() const { return i1 * 5000L; }
    long t2() const { return j2 * CK2_PN / (2 * CK2_PD); }
    template <class M> void to(M *m, long target) {                  // all boundaries up to and including `target` (ps)
        for (;;) {
            long a = t1(), b = t2(), tn = a < b ? a : b;
            if (tn > target) break;
            if (a == tn) { m->clk = (i1 & 1) ? 0 : 1; i1++; }
            if (b == tn) { m->clk2 = (j2 & 1) ? 0 : 1; j2++; }
            m->eval();
        }
    }
};
static Ck2 ck2;
#define CLK_FALL(m) ck2.to((m), ck2.t1())
#define CLK_RISE(m) ck2.to((m), ck2.t1())
#else
#define CLK_FALL(m) do { (m)->clk = 0; (m)->eval(); } while (0)
#define CLK_RISE(m) do { (m)->clk = 1; (m)->eval(); } while (0)
#endif
