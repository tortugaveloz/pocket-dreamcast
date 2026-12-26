// SH-4 result words, exception flags and the cycle of completion.
// Use integer residuals for rounding, including square roots near a boundary.
#include "Vsh4_fpu_divsqrt.h"
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <verilated.h>
using U = uint32_t;
using L = uint64_t;
struct In {
    U a, b;
    bool sq, rm, dn;
};
struct Result {
    U value, flags;
    bool shortop;
};
int kind(U a, bool dn) {
    const unsigned exp = (a >> 23) & 255, f = a & 0x7fffff;
    if (exp == 255)
        return f ? (f & 0x400000 ? 4 : 3) : 2;
    if (!exp)
        return !dn && f ? 5 : 0;
    return 1;
}
Result reference(In v) {
    const U S = 0x80000000, N = 0x7fbfffff, I = 0x7f800000;
    U sign = (v.sq ? v.a : (v.a ^ v.b)) & S;
    int a = kind(v.a, v.dn), b = v.sq ? 1 : kind(v.b, v.dn);
    if (a == 4 || b == 4)
        return {N, 16, true};
    if (a == 3 || b == 3)
        return {N, 0, true};
    if (a == 5 || b == 5)
        return {sign, 32, true};
    if (v.sq) {
        if (!a)
            return {sign, 0, true};
        if (sign)
            return {N, 16, true};
        if (a == 2)
            return {I, 0, true};
    } else {
        if ((!a && !b) || (a == 2 && b == 2))
            return {N, 16, true};
        if (a == 2)
            return {sign | I, 0, true};
        if (b == 2)
            return {sign, 0, true};
        if (!b)
            return {sign | I, 8, true};
        if (!a)
            return {sign, 0, true};
    }
    int e = int(v.a >> 23 & 255) - 127;
    L A = (v.a & 0x7fffff) | 0x800000, B = (v.b & 0x7fffff) | 0x800000, M;
    bool plus, inexact;
    if (v.sq) {
        unsigned odd = (e + 128) & 1;
        e = (e - int(odd)) / 2;
        L x = A << (23 + odd);
        M = L(std::sqrt(double(x)));
        while (M * M > x)
            --M;
        while ((M + 1) * (M + 1) <= x)
            ++M;
        L residual = x - M * M;
        plus = residual > M;
        inexact = residual != 0;
    } else {
        e -= int(v.b >> 23 & 255) - 127 + (A < B);
        L x = A << (23 + (A < B));
        M = x / B;
        L residual = x - B * M;
        plus = 2 * residual > B || (2 * residual == B && (M & 1));
        inexact = residual != 0;
    }
    if (M < 0x800000 || M >= 0x1000000)
        std::abort();
    if (!v.rm && plus && ++M == 0x1000000) {
        M = 0x800000;
        ++e;
    }
    if (e < -126)
        return {sign, 3, false};
    if (e > 127)
        return {sign | (v.rm ? 0x7f7fffff : I), 5, false};
    return {sign | (U(e + 127) << 23) | (U(M) & 0x7fffff), U(inexact), false};
}
static U seed = 0xf77a290b;
U rnd() {
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}
static L tick = 0, refcheck = 0, completed = 0, canceled = 0, accepted = 0, blocked = 0, due = 0;
static In request;
static Result expected;
static Vsh4_fpu_divsqrt *dut;
[[noreturn]] void fail(const char *why) {
    fprintf(stderr,
            "%s at %llu due %llu sqrt=%d a=%08x b=%08x rm=%d dn=%d expected %08x/%02x got %08x/%02x "
            "busy=%d valid=%d\n",
            why, (unsigned long long)tick, (unsigned long long)due, request.sq, request.a, request.b,
            request.rm, request.dn, expected.value, expected.flags, dut->out_res, dut->out_flags,
            dut->busy, dut->out_v);
    std::exit(1);
}
static void step(In v = {}, bool fire = false, bool rst = false) {
    ++tick;
    auto &t = *dut;
    t.in_v = fire;
    t.rst = rst;
    t.in_sqrt = v.sq;
    t.in_a = v.a;
    t.in_b = v.b;
    t.in_dn = v.dn;
    t.in_rm = v.rm;
    t.clk = 0;
    t.eval();
    t.clk = 1;
    t.eval();
    bool valid = false;
    if (rst) {
        canceled += due != 0;
        due = 0;
    } else if (due) {
        blocked += fire;
        if (tick == due) {
            if (t.out_res != expected.value || t.out_flags != expected.flags)
                fail("result");
            valid = true;
            due = 0;
            ++completed;
        }
    } else if (fire) {
        ++accepted;
        request = v;
        expected = reference(v);
        due = tick + (expected.shortop ? 2 : (v.sq ? 15 : 11));
    }
    if (valid != bool(t.out_v))
        fail("valid");
    if (bool(due) != bool(t.busy))
        fail("busy");
}
static void sync_case(In v) {
    if (dut->busy)
        fail("unexpected busy");
    step(v, true);
    while (dut->busy)
        step();
    ++refcheck;
}
int main(int argc, char **argv) {
    if (argc > 2 || (argc == 2 && std::strcmp(argv[1], "all-roots")))
        return 2;
    Verilated::commandArgs(argc, argv);
    Vsh4_fpu_divsqrt model;
    dut = &model;
    step({}, true, true);
    const U special[] = {0,          1,          0x003fffff, 0x007fffff, 0x00800000, 0x00800001,
                         0x0fffffff, 0x3effffff, 0x3f000000, 0x3f7fffff, 0x3f800000, 0x3f800001,
                         0x3fbfffff, 0x3fffffff, 0x40000000, 0x40000001, 0x407fffff, 0x5fffffff,
                         0x7effffff, 0x7f000000, 0x7f7ffffe, 0x7f7fffff, 0x7f800000, 0x7f800001,
                         0x7fbfffff, 0x7fc00000, 0x7fffffff};
    if (argc == 2 && !std::strcmp(argv[1], "all-roots")) {
        // Every normalized significand for both exponent parities, round to nearest.
        for (U x = 0x3f800000; x < 0x40800000; ++x)
            sync_case({x, 0, true, false, true});
    } else {
        for (U a : special)
            for (U b : special)
                for (U k = 0; k < 32; ++k)
                    sync_case({a | ((k & 1) << 31), b | ((k & 2) << 30), bool(k & 4), bool(k & 8),
                               bool(k & 16)});
        for (U op = 0; op < 2; ++op)
            for (int i = 0; i <= 30; ++i) {
                step({0x40203045, 0x40f0a193, bool(op), false, false}, true);
                for (int j = 0; j < i; ++j)
                    step();
                step({}, true, true);
                step();
            }
        // Present requests even while busy. Reset can cancel any step.
        for (U i = 0; i < 200000; ++i) {
            U m = rnd();
            step({rnd(), rnd(), bool(m & 1), bool(m & 2), bool(m & 4)}, (m & 24) != 0,
                 (m & 0x1f80) == 0);
        }
        while (dut->busy)
            step();
        for (U i = 0; i < 1500000; ++i) {
            U a = rnd(), b = rnd(), m = rnd();
            if ((i & 7) == 0) {
                a = (a & 0x7fffff) | 0x3f800000;
                b = a + ((m >> 4) & 511) - 255;
            }
            if ((i & 7) == 1)
                b = 0x3f800000;
            if ((i & 7) == 2)
                a = 0x3f800000;
            sync_case({a, b, (i & 7) > 4, bool(m & 2), bool(m & 4)});
        }
    }
    step();
    if (completed + canceled != accepted)
        fail("transaction count");
    if (argc == 1 && !(canceled && blocked))
        fail("missing coverage");
    printf("PASS %llu synchronous, %llu canceled, %llu ignored while busy\n",
           (unsigned long long)refcheck, (unsigned long long)canceled, (unsigned long long)blocked);
    model.final();
}
