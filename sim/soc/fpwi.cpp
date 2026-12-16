// DPI functions of the what-if FPU (rtl/sh4_fpu_wi.sv, docs/fps15.md): the results of the FP operations computed with the host's float arithmetic.
// Not bit-exact with the RTL's units (flags are ignored, FIPR / FTRV use double sums); only for timing what-ifs where the control flow must stay the same.
#include <cstdint>
#include <cstring>
#include <cmath>
#include <cfenv>

static inline float u2f(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static inline uint32_t f2u(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static inline float inz(uint32_t u) {            // DN = 1: a denormal reads as zero
    if ((u & 0x7f800000u) == 0) return u2f(u & 0x80000000u);
    return u2f(u);
}
static inline uint32_t outz(float f) {
    uint32_t u = f2u(f);
    if (std::isnan(f)) return 0x7fbfffffu;
    if ((u & 0x7f800000u) == 0) return u & 0x80000000u;      // below 2^-126: flushed
    return u;
}
static inline void rmode(uint32_t rm) { fesetround(rm ? FE_TOWARDZERO : FE_TONEAREST); }
static uint32_t ftrc(float x) {
    if (std::isnan(x)) return 0x80000000u;
    if (x >= 2147483648.0f) return 0x7fffffffu;
    if (x <= -2147483648.0f) return 0x80000000u;
    return (uint32_t)(int32_t)x;
}

extern "C" {
// op: sh4_pkg F_* code. a = FRn, b = FRm, c = FR0 (FMAC) ; FLOAT: a = FPUL ; FTRC: b = FRm ; SQRT / SRRA: a = FRn
uint32_t wi_f(uint32_t op, uint32_t a, uint32_t b, uint32_t c, uint32_t rm) {
    rmode(rm);
    volatile float r = 0;
    switch (op) {
    case 1: r = inz(a) + inz(b); break;
    case 2: r = inz(a) - inz(b); break;
    case 3: r = inz(a) * inz(b); break;
    case 4: r = inz(a) / inz(b); break;
    case 9: r = sqrtf(inz(a)); break;
    case 10: r = fmaf(inz(c), inz(b), inz(a)); break;           // FMAC: FRn = FR0 * FRm + FRn: a = FRn, b = FRm, c = FR0
    case 26: r = 1.0f / sqrtf(inz(a)); break;
    case 7: r = (float)(int32_t)a; break;
    case 8: return ftrc(u2f(b));
    default: break;
    }
    uint32_t o = outz(r);
    fesetround(FE_TONEAREST);
    return o;
}
// FIPR (one product sum) / one row of FTRV: sum a[i] * b[i]
uint32_t wi_dot(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t b0, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t rm) {
    rmode(rm);
    double s = (double)inz(a0) * inz(b0) + (double)inz(a1) * inz(b1) + (double)inz(a2) * inz(b2) + (double)inz(a3) * inz(b3);
    volatile float r = (float)s;
    uint32_t o = outz(r);
    fesetround(FE_TONEAREST);
    return o;
}
// FSCA: angle in 1/65536 turns; sel 0 sin, 1 cos
uint32_t wi_sca(uint32_t ang, uint32_t sel) {
    double x = (double)(ang & 0xffff) * 2.0 * M_PI / 65536.0;
    return outz((float)(sel ? cos(x) : sin(x)));
}
static float d2s(uint64_t d, uint32_t rm) { double x; memcpy(&x, &d, 8); rmode(rm); volatile float f = (float)x; return f; }
static uint64_t s2d(float f) { double x = f; uint64_t d; memcpy(&d, &x, 8); return d; }
// PR = 1 arithmetic: the operands converted to single, the single result widened (docs/fpu.md)
uint64_t wi_dop(uint32_t op, uint64_t a, uint64_t b, uint32_t rm) {
    float fa = d2s(a, rm), fb = d2s(b, rm);
    uint32_t r = wi_f(op, f2u(fa), f2u(fb), 0, rm);
    if (op == 7) return s2d(u2f(r));
    return s2d(u2f(r));
}
uint32_t wi_dtrc(uint64_t b, uint32_t rm) { return wi_f(8, 0, f2u(d2s(b, rm)), 0, rm); }
uint64_t wi_dfloat(uint32_t fpul, uint32_t rm) { return s2d(u2f(wi_f(7, fpul, 0, 0, rm))); }
uint32_t wi_cnvds(uint64_t b, uint32_t rm) { return outz(d2s(b, rm)); }
uint64_t wi_cnvsd(uint32_t a) { return s2d(inz(a)); }
// FCMP on doubles: exact 64-bit comparison; gt = 1: a > b, 0: a == b
uint32_t wi_dcmp(uint32_t gt, uint64_t a, uint64_t b) {
    double x, y; memcpy(&x, &a, 8); memcpy(&y, &b, 8);
    return gt ? (x > y) : (x == y);
}
uint32_t wi_cmp(uint32_t gt, uint32_t a, uint32_t b) {
    float x = u2f(a), y = u2f(b);                 // (FCMP reads denormals by value)
    return gt ? (x > y) : (x == y);
}
}
