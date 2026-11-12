// aica_dsp_model.h : the AICA's effects DSP, written from Neill Corlett's notes (docs/aica.md 7) as a reference for
// rtl/aica/aica_dsp.sv. One call of fetch() and one of exec() a step, 128 steps a sample, in the notes' order.
// What the notes leave open is decided in docs/aica.md 5.4 and marked "choice" here.
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>

struct DspMemOp { bool wr; uint32_t addr; uint16_t data; };

struct DspModel {
    // written by the CPUs
    uint16_t coef[128], madrs[64], mpro[128][4];
    unsigned rbl = 0, rbp = 0;
    // work memories and registers
    int32_t  temp[128], mems[32], mixs[16];             // mixs: the sends of the sample before, 20 bits
    int16_t  efreg[16];
    int32_t  acc = 0, yreg = 0;                         // 26 and 24 bits, signed
    unsigned frc = 0, adrs = 0, mdec = 0;               // 13, 12 and 16 bits
    uint16_t m0 = 0, mv = 0;                            // the word last read from memory, and the one an IWT sees
    bool     nf1 = false, nf2 = false;                  // NOFL of the step before, and of the one before that
    std::vector<uint16_t> ram;                          // the sound RAM, 2^20 words
    std::vector<DspMemOp> ops;                          // the memory operations done, in order
    // the step being done
    uint64_t ins = 0; int cf = 0;

    DspModel() : ram(1 << 20, 0) {
        memset(coef, 0, sizeof coef); memset(madrs, 0, sizeof madrs); memset(mpro, 0, sizeof mpro);
        memset(temp, 0, sizeof temp); memset(mems, 0, sizeof mems); memset(mixs, 0, sizeof mixs);
        memset(efreg, 0, sizeof efreg);
    }
    void reset() { acc = yreg = 0; frc = adrs = mdec = 0; m0 = mv = 0; nf1 = nf2 = false; }

    static int32_t sx(int64_t v, int bits) { uint64_t m = 1ull << (bits - 1); v &= (m << 1) - 1; return (int32_t)((v ^ m) - m); }
    static int32_t clamp24(int64_t v) { return v > 0x7fffff ? 0x7fffff : v < -0x800000 ? -0x800000 : (int32_t)v; }
    static int32_t clamp20(int64_t v) { return v > 0x7ffff ? 0x7ffff : v < -0x80000 ? -0x80000 : (int32_t)v; }

    // 16-bit float to 24-bit integer. Choice: an exponent of 12 and more has no hidden bit and the scale of 11
    // (the notes' rule would give 0x400 for the float of 0)
    static int32_t from_float(uint16_t f) {
        int s = f >> 15, e = (f >> 11) & 15, m = f & 0x7ff;
        int32_t v = m << 11;
        if (s) v |= 0x800000;
        if (e < 12 ? !s : s) v |= 0x400000;
        return sx(v, 24) >> (e < 12 ? e : 11);
    }
    // 24-bit integer to 16-bit float. Choice: at most 12 places, and the twelfth does not shift (the notes' loop
    // does not end for 0 and -1)
    static uint16_t to_float(int32_t v) {
        int e = 0;
        uint32_t u = v & 0xffffff;
        while (e < 12 && ((u >> 23) & 1) == ((u >> 22) & 1)) { e++; if (e < 12) u = (u << 1) & 0xffffff; }
        return (uint16_t)(((v >> 23) & 1) << 15 | e << 11 | ((u >> 11) & 0x7ff));
    }

    // a write of the register map (0x3000-0x3bff; the rest is not the DSP's or is not built)
    void write(unsigned a, unsigned be, uint16_t d) {
        uint16_t mask = (be & 1 ? 0x00ff : 0) | (be & 2 ? 0xff00 : 0);
        uint16_t *p = nullptr;
        if (a >= 0x3000 && a < 0x3200) p = &coef[(a - 0x3000) >> 2];
        else if (a >= 0x3200 && a < 0x3300) p = &madrs[(a - 0x3200) >> 2];
        else if (a >= 0x3400 && a < 0x3c00) p = &mpro[(a - 0x3400) >> 4][(a >> 2) & 3];
        if (p) *p = (*p & ~mask) | (d & mask);
    }
    // a channel's send: summed into its bus of the sample being made, stopping at the 20 bits' ends (choice)
    static void send(int32_t *bus, unsigned sel, int32_t val21) { bus[sel & 15] = clamp20((int64_t)bus[sel & 15] + val21); }

    void fetch(unsigned n) {
        ins = (uint64_t)mpro[n][0] << 48 | (uint64_t)mpro[n][1] << 32 | (uint64_t)mpro[n][2] << 16 | mpro[n][3];
        cf = sx(coef[n] >> 3, 13);
    }
    unsigned f(int hi, int lo) const { return (unsigned)(ins >> lo) & ((1u << (hi - lo + 1)) - 1); }

    void exec() {
        unsigned TRA = f(63, 57), TWT = f(56, 56), TWA = f(55, 49), XSEL = f(47, 47), YSEL = f(46, 45), IRA = f(44, 39);
        unsigned IWT = f(38, 38), IWA = f(37, 33), TABLE = f(31, 31), MWT = f(30, 30), MRD = f(29, 29), EWT = f(28, 28);
        unsigned EWA = f(27, 24), ADRL = f(23, 23), FRCL = f(22, 22), SHFT = f(21, 20), YRL = f(19, 19), NEGB = f(18, 18);
        unsigned ZERO = f(17, 17), BSEL = f(16, 16), NOFL = f(15, 15), MASA = f(14, 9), ADREB = f(8, 8), NXADR = f(7, 7);
        // input read (the CD's two inputs are not built: they and the undefined ones read 0)
        int32_t inputs = IRA < 0x20 ? mems[IRA] : IRA < 0x30 ? mixs[IRA - 0x20] * 16 : 0;
        // input write: the word of a read two steps ago or earlier, in the form NOFL said two steps ago
        if (IWT) mems[IWA] = nf2 ? sx((int32_t)mv << 8, 24) : from_float(mv);
        mv = m0;
        // B, X, Y
        int32_t t = temp[(TRA + mdec) & 0x7f];
        int32_t b = BSEL ? acc : t;
        if (NEGB) b = sx(-(int64_t)b, 26);
        if (ZERO) b = 0;
        int32_t x = XSEL ? inputs : t;
        int32_t y = YSEL == 0 ? sx(frc, 13) : YSEL == 1 ? cf : YSEL == 2 ? sx(yreg >> 11, 13) : (yreg >> 4) & 0xfff;
        // the accumulator of the step before, shifted
        int32_t sh = SHFT == 0 ? clamp24(acc) : SHFT == 1 ? clamp24((int64_t)acc * 2) : SHFT == 2 ? sx((int64_t)acc * 2, 24)
                                                                                                    : sx(acc, 24);
        int32_t yreg_n = YRL ? inputs : yreg;
        acc = sx((((int64_t)x * y) >> 12) + b, 26);
        if (TWT) temp[(TWA + mdec) & 0x7f] = sh;
        unsigned frc_n = !FRCL ? frc : SHFT == 3 ? sh & 0xfff : (sh >> 11) & 0x1fff;
        // memory. Choice: a step with both MWT and MRD writes only
        if (MRD || MWT) {
            unsigned a = madrs[MASA];
            if (!TABLE) a += mdec;
            if (ADREB) a += adrs;
            if (NXADR) a += 1;
            a &= TABLE ? 0xffff : (0x1fffu << rbl) | 0x1fff;
            uint32_t wa = (a + (rbp << 10)) & 0xfffff;                      // in words: (a << 1) + (RBP << 11) bytes
            if (MWT) {
                uint16_t d = NOFL ? (uint16_t)(sh >> 8) : to_float(sh);
                ram[wa] = d; ops.push_back({true, wa, d});
            } else {
                m0 = ram[wa]; ops.push_back({false, wa, m0});
            }
        }
        if (ADRL) adrs = SHFT == 3 ? (inputs >> 16) & 0xfff : (sh >> 12) & 0xfff;
        if (EWT) efreg[EWA] = (int16_t)(sh >> 8);
        yreg = yreg_n; frc = frc_n;
        nf2 = nf1; nf1 = NOFL;
    }

    // a whole sample: the 128 steps with the sends of the sample before, then the ring moves one place
    void end_sample(const int32_t *next_mixs) { mdec = (mdec - 1) & 0xffff; memcpy(mixs, next_mixs, sizeof mixs); }
};
