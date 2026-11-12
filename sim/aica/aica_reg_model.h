// aica_reg_model.h : what the AICA's registers, timers, interrupts and real-time clock do, written from the notes
// (docs/aica.md sections 4 and 5), for the comparison with rtl/aica/aica_reg.sv (tb_reg.cpp). The registers are
// kept as the eleven-bit and sixteen-bit words of the notes; nothing here knows how the RTL packs them.
#pragma once
#include <cstdint>
#include <cstring>

struct RegMon { bool lp; unsigned sgc, eg, fs, feg, ca; };

struct RegModel {
    uint16_t w[0x4000 / 4];                     // 0x0000-0x3fff as written
    unsigned tim[3], samples;
    unsigned scipd, mcipd;                      // eleven bits each
    uint32_t seconds;
    unsigned sub;                               // samples into the second
    bool     rtc_en, armrst;

    void reset() {
        memset(w, 0, sizeof w);
        tim[0] = tim[1] = tim[2] = 0; samples = 0; scipd = mcipd = 0; sub = 0; rtc_en = false; armrst = true;
    }
    uint16_t at(unsigned a) const { return w[a / 4]; }
    // which of the eleven sources exist in this build
    static constexpr unsigned SRC = 1 << 5 | 1 << 6 | 1 << 7 | 1 << 8 | 1 << 10;

    void write(bool rtc, unsigned a, unsigned be, uint16_t d) {
        uint16_t mask = (be & 1 ? 0x00ff : 0) | (be & 2 ? 0xff00 : 0);
        if (rtc) {
            switch (a & 0xc) {
                case 0: if (rtc_en) seconds = (seconds & 0xffff) | (uint32_t)d << 16; rtc_en = false; break;
                case 4: if (rtc_en) seconds = (seconds & 0xffff0000) | d; break;
                case 8: rtc_en = d & 1; break;
            }
            return;
        }
        if (a >= 0x4000) return;
        w[a / 4] = (w[a / 4] & ~mask) | (d & mask);
        d &= mask;
        switch (a) {
            case 0x2890: case 0x2894: case 0x2898:
                if (be & 1) tim[(a - 0x2890) / 4] = d & 0xff;
                break;
            case 0x28a0: scipd |= d & 1 << 5; break;
            case 0x28a4: scipd &= ~d; break;
            case 0x28b8: mcipd |= d & 1 << 5; break;
            case 0x28bc: mcipd &= ~d; break;
            case 0x2c00: if (be & 1) armrst = d & 1; break;
        }
    }
    // one clock: a sample may go by in it (tick) and a write may be taken in it. The sample's count comes first, with
    // the timers as they were (a timer written in that clock has counted, and asked if it was at 0xff, before it
    // takes the value); what the sample asks for comes after the write (a source asked for in the clock of its clear
    // stays asked for).
    void clock(bool tick, bool wr, bool rtc, unsigned a, unsigned be, uint16_t d) {
        unsigned ev = 0;
        if (tick) {
            if (++sub == 44100) { sub = 0; seconds++; }
            ev = 1 << 10;
            for (int i = 0; i < 3; i++) {
                unsigned ctl = at(0x2890 + 4 * i) >> 8 & 7;
                if (samples % (1u << ctl) == 0 && ++tim[i] == 256) { tim[i] = 0; ev |= 1 << (6 + i); }
            }
            samples++;
        }
        if (wr) write(rtc, a, be, d);
        scipd |= ev; mcipd |= ev;
    }

    bool fiq() const { return scipd & at(0x289c) & SRC; }
    bool irq() const { return mcipd & at(0x28b4) & SRC; }
    unsigned level() const {
        unsigned best = 0, act = scipd & at(0x289c) & SRC;
        for (int b = 0; b <= 10; b++) if (act >> b & 1) {
            int k = b < 7 ? b : 7;
            unsigned l = (at(0x28a8) >> k & 1) | (at(0x28ac) >> k & 1) << 1 | (at(0x28b0) >> k & 1) << 2;
            if (l > best) best = l;
        }
        return best;
    }
    unsigned mvol() const { return at(0x2800) & 15; }
    bool mono() const { return at(0x2800) >> 15; }
    unsigned rbl() const { return (at(0x2804) >> 13) & 3; }
    unsigned rbp() const { return at(0x2804) & 0x3ff; }      // 12 bits of 2 KiB: 10 reach the 2 MiB
    unsigned mslc() const { return at(0x280c) >> 8 & 63; }

    uint16_t read(bool rtc, unsigned a, const RegMon &m) const {
        if (rtc) return (a & 0xc) == 0 ? seconds >> 16 : (a & 0xc) == 4 ? seconds & 0xffff : 0;
        if (a >= 0x4000) return 0;
        uint16_t v = w[a / 4];
        if (a < 0x2000 && (a & 0x7f) == 0) return v & 0x7fff;
        switch (a) {
            case 0x2800: return 0x0010;
            case 0x2808: return 0x0900;
            case 0x2810: return at(0x280c) >> 14 & 1 ? m.lp << 15 | m.fs << 13 | m.feg : m.lp << 15 | m.sgc << 13 | (m.eg >= 0x3c0 ? 0x1fff : m.eg);
            case 0x2814: return m.ca;
            case 0x288c: return v & ~1;
            case 0x28a0: return scipd & SRC;
            case 0x28b8: return mcipd & SRC;
            case 0x2c00: return armrst;
            case 0x2d00: return level();
        }
        return v;
    }
};
