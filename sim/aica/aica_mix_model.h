// aica_mix_model.h : the AICA's output mixer for the effect outputs and the CD, written from Neill Corlett's notes
// (docs/aica.md 7) as a reference for rtl/aica/aica_mix.sv: one call a term and side, with shifts where the RTL
// multiplies. The level and the pan work as a channel's direct ones (sim/aica/aica_model.h).
#pragma once
#include <cstdint>
#include <cstring>

struct MixModel {
    uint16_t lv[18];                                    // 0x2000-0x2044 as written

    MixModel() { memset(lv, 0, sizeof lv); }

    void write(unsigned a, unsigned be, uint16_t d) {
        if (a < 0x2000 || a >= 0x2048) return;
        uint16_t mask = (be & 1 ? 0x00ff : 0) | (be & 2 ? 0xff00 : 0);
        uint16_t &r = lv[(a - 0x2000) >> 2];
        r = (r & ~mask) | (d & mask);
    }

    // what a value adds to a side (0 left, 1 right) with a level and pan word. A level under 15 halves it once a
    // step and 0 gives nothing; a pan of 0x00-0x0f takes from the left and 0x10-0x1f from the right, once a step,
    // and 15 steps give nothing (choice, as the channels); in mono the pan does nothing
    static int32_t term(uint16_t w, unsigned side, bool mono, int16_t v) {
        unsigned sdl = (w >> 8) & 15, pan = w & 31;
        unsigned away = mono || ((pan >> 4) != side) ? 0 : pan & 15;
        if (sdl == 0 || away == 15) return 0;
        unsigned n = 15 - sdl + away;
        return n > 15 ? (v < 0 ? -1 : 0) : (int32_t)v >> n;
    }

    // a whole mix with nothing changing on the way
    void mix(const int16_t *ef, int16_t cd_l, int16_t cd_r, bool mono, int32_t &l, int32_t &r) const {
        l = r = 0;
        for (unsigned i = 0; i < 18; i++) {
            int16_t v = i < 16 ? ef[i] : i == 16 ? cd_l : cd_r;
            l += term(lv[i], 0, mono, v);
            r += term(lv[i], 1, mono, v);
        }
    }
};
