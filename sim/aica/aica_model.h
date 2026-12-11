// aica_model.h : the reference for the AICA's 64 channels (rtl/aica/aica_chan.sv), written from Neill Corlett's notes
//   (docs/aica.md sections 3 and 5). One call of sample() is one 44.1 kHz sample. Where the notes leave a choice the
//   choice is marked "choice" here and listed in docs/aica.md 3.3; the RTL must give the same numbers bit for bit.
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>

struct AicaModel {
    struct Chan {
        bool     active = false, lp = false;
        unsigned eg_state = 3, eg = 0x3ff;              // 0 attack, 1 decay, 2 sustain, 3 release; 10-bit attenuation
        unsigned feg_state = 3, feg = 0;                // the filter's envelope, 13 bits
        unsigned pos = 0, frac = 0;                     // sample position, 18 fraction bits
        unsigned lfo_phase = 0, lfo_cnt = 0;
        int      prev = 0, cur = 0;                     // the samples at pos - 1 and pos
        unsigned adstep = 127;
        int      lcur = 0; unsigned lstep = 127;        // the ADPCM decoder at the loop start
        int      y1 = 0, y2 = 0;                        // the filter's last two outputs
    };
    Chan     ch[64];
    uint16_t reg[64][18];                               // the channel registers as written (16 bits each)
    std::vector<uint8_t> ram;                           // 2 MiB of sound memory
    unsigned cnt = 0;                                   // samples, 15 bits: the envelopes' step timing
    unsigned lfsr = 1;                                  // 17 bits, one step a channel
    bool     kyonex = false;                            // a write of KYONEX waits for the next sample
    unsigned mvol = 0xf; bool mono = false;
    int      out_l = 0, out_r = 0;                      // the sample's output, 16 bits
    int      fx_l = 0, fx_r = 0;                        // the output mixer's sums, which the sample's own start from
    bool     trace = false;                             // print each active channel's numbers
    int      mixs[16];                                  // the sample's sends to the effects' inputs

    AicaModel() : ram(1 << 21, 0) { memset(reg, 0, sizeof reg); memset(mixs, 0, sizeof mixs); }

    static int clamp16(int v) { return v > 32767 ? 32767 : v < -32768 ? -32768 : v; }
    static int asr(int64_t v, unsigned n) { return (int)(n > 40 ? (v < 0 ? -1 : 0) : v >> n); }

    void write(unsigned c, unsigned r, uint16_t v) {    // r = register number 0-17
        if (r == 0 && (v & 0x8000)) kyonex = true;
        reg[c][r] = v;
    }

    unsigned mem16(unsigned a) const { a &= 0x1ffffe; return ram[a] | ram[a + 1] << 8; }

    // LFO period / 256, by LFOF. The notes' rows 0x09 and 0x0A are in the other order; taken as decreasing (choice).
    static unsigned lfo_div(unsigned f) {
        static const unsigned t[32] = {1020, 892, 764, 636, 508, 444, 380, 316, 252, 220, 188, 156, 124, 108, 92, 76,
                                       60, 52, 44, 36, 28, 24, 20, 16, 12, 10, 8, 6, 4, 3, 2, 1};
        return t[f];
    }

    // the effective rate of a 5-bit rate field; 0 = never steps
    static unsigned eff_rate(unsigned rate, unsigned krs, unsigned oct, unsigned fns9) {
        if (rate == 0) return 0;                        // choice: a rate of 0 never steps, whatever the scaling
        int r = krs == 0xf ? (int)rate * 2 : ((int)krs + (int)((oct ^ 8) - 8) + (int)rate) * 2 + (int)fns9;
        return r < 0 ? 0 : r > 0x3c ? 0x3c : r;
    }
    // does a rate step at this sample, and with what size (0: no step; else the decay's addend 1-16, attack N = 5 - log2)
    static unsigned eg_step(unsigned r, unsigned cnt) {
        if (r < 2) return 0;
        if (r < 0x30) {
            unsigned k = r >> 2, m = r & 3, sh = 12 - k, s = (cnt >> sh) & 7;
            if (cnt & ((1u << sh) - 1)) return 0;
            bool on = !(s & 1) || (s == 7 && m >= 1) || (s == 3 && m >= 2) || (s == 5 && m == 3);
            return on ? 1 : 0;
        }
        if (cnt & 1) return 0;
        unsigned j = (r - 0x30) >> 2, i = r & 3, s = (cnt >> 1) & 3;
        bool fast = (i == 1 && s == 0) || (i == 2 && !(s & 1)) || (i == 3 && s != 3);
        return 1u << (j + fast);
    }

    static void adpcm(int &cur, unsigned &step, unsigned n) {
        static const unsigned t[8] = {230, 230, 230, 230, 307, 409, 512, 614};
        int diff = (int)(((2 * (n & 7) + 1) * step) >> 3);
        cur = clamp16(n & 8 ? cur - diff : cur + diff);
        step = (step * t[n & 7]) >> 8;
        if (step < 127) step = 127;
        if (step > 24576) step = 24576;
    }

    // the sample at position p of channel c (PCM; to_prev: the one before it, into prev), or one ADPCM step with the nibble at p
    void fetch(unsigned c, Chan &s, unsigned p, bool to_prev) {
        const uint16_t *R = reg[c];
        unsigned fmt = (R[0] >> 7) & 3, sa = (R[0] & 0x7f) << 16 | R[1];
#ifdef NONOISE
        bool noise = false;                             // no noise voices (docs/audio-cuts.md)
#else
        bool noise = R[0] & 0x400;
#endif
        int v = 0;
        if (fmt == 0) v = (int16_t)(noise ? lfsr & 0xffff : mem16(sa + 2 * p - (to_prev ? 2 : 0)));
        else if (fmt == 1) {
            unsigned a = sa + p - (to_prev ? 1 : 0), w = mem16(a);
            v = (int16_t)((noise ? lfsr & 0xff : (a & 1 ? w >> 8 : w & 0xff)) << 8);
        } else if (fmt == 2) {
            unsigned a = sa + (p >> 1), w = mem16(a), b = a & 1 ? w >> 8 : w & 0xff;
            unsigned n = noise ? lfsr & 0xf : (p & 1 ? b >> 4 : b & 0xf);        // the low nibble first
            adpcm(s.cur, s.adstep, n);
            return;
        }
        (to_prev ? s.prev : s.cur) = v;
    }

    void key_on(unsigned c, Chan &s) {
        s.active = true; s.eg_state = 0; s.eg = 0x280;
#ifdef NOFILT
        s.feg_state = 0; s.feg = 0;                      // no filter envelope (docs/audio-cuts.md)
#else
        s.feg_state = 0; s.feg = reg[c][11] & 0x1fff;
#endif
        s.pos = 0; s.frac = 0; s.prev = s.cur = 0; s.adstep = 127; s.y1 = s.y2 = 0;      // the loop's saved decoder state stays
    }

    void channel(unsigned c, bool kx, int64_t &al, int64_t &ar) {
        Chan &s = ch[c];
        const uint16_t *R = reg[c];
        lfsr = (lfsr >> 1 | ((lfsr ^ lfsr >> 3) & 1) << 16) & 0x1ffff;
        bool kon = false;
        if (kx) {
            bool kb = R[0] & 0x4000;
            if (kb && (!s.active || s.eg_state == 3)) { key_on(c, s); kon = true; }
#ifdef NOFILT
            else if (!kb && s.active) s.eg_state = 3;
#else
            else if (!kb && s.active) s.eg_state = s.feg_state = 3;
#endif
        }
        // the LFO runs always
        unsigned lfo = s.lfo_phase;                     // the sample uses the phase before its step
        if (++s.lfo_cnt >= lfo_div((R[7] >> 10) & 31)) { s.lfo_cnt = 0; s.lfo_phase = (s.lfo_phase + 1) & 0xff; }
        if (!s.active) return;

        unsigned fmt = (R[0] >> 7) & 3, lsa = R[2], lea = R[3];
        unsigned oct = (R[6] >> 11) & 15, fns = R[6] & 0x7ff;
        bool loop = R[0] & 0x200, wrapped = false;
        if (kon) {                                      // the sample of the key on: load position 0
            fetch(c, s, 0, false);
            if (fmt == 2 && lsa == 0) { s.lcur = s.cur; s.lstep = s.adstep; }
        } else {
            unsigned inc = (fns ^ 0x400) << (oct ^ 8);
            unsigned pws = (R[7] >> 8) & 3, pd = (R[7] >> 5) & 7;
#ifdef NOLFO
            pd = 0;                                     // no pitch LFO (docs/audio-cuts.md)
#endif
            if (pd) {
                unsigned x = (lfo + 64) & 0xff;
                int pw = pws == 0 ? (int8_t)lfo : pws == 1 ? (lfo < 128 ? 127 : -128)
                       : pws == 2 ? (int)(x < 128 ? 2 * x : 511 - 2 * x) - 128 : (int8_t)(lfsr & 0xff);
                inc = (unsigned)((int)inc + asr((int64_t)inc * pw, 17 - pd)) & 0x7ffffff;
            }
            if (fmt == 2 && inc > 0xfffff) inc = 0xfffff;       // choice: ADPCM advances four samples a sample at most
            unsigned sum = s.frac + inc, adv = sum >> 18;
            s.frac = sum & 0x3ffff;
            if (fmt == 2) {
                for (unsigned i = 0; i < adv && s.active; i++) {
                    s.prev = s.cur;
                    if (s.pos + 1 >= lea) {
                        s.lp = true; wrapped = true;
                        if (loop) { s.pos = lsa; s.cur = s.lcur; s.adstep = s.lstep; }
                        else { s.active = false; reg[c][0] &= ~0x4000; }     // KYONB is cleared when the voice ends by itself
                    } else {
                        s.pos++;
                        fetch(c, s, s.pos, false);
                        if (s.pos == lsa) { s.lcur = s.cur; s.lstep = s.adstep; }
                    }
                }
            } else if (adv) {
                unsigned p = s.pos + adv;
                if (p >= lea) {
                    s.lp = true; wrapped = true;
                    if (loop) { p = p - lea + lsa; if (p >= lea) p = lsa; }      // choice: one wrap, then the loop start
                    else { s.active = false; reg[c][0] &= ~0x4000; }
                }
                if (s.active) {
                    s.pos = p & 0xffff;
                    if (adv == 1) s.prev = s.cur; else fetch(c, s, s.pos, true);
                    fetch(c, s, s.pos, false);
                }
            }
            if (!s.active) { s.eg = 0x3ff; return; }    // choice: a sample without loop ends the channel
            if (wrapped && (R[7] & 0x8000)) { s.lfo_phase = 0; s.lfo_cnt = 0; }
        }
        if ((R[5] & 0x4000) && s.eg_state == 0 && s.pos >= lsa) s.eg_state = 1;   // LPSLNK

        int smp = s.prev + asr((int64_t)(s.cur - s.prev) * (int)s.frac, 18);
        if (trace) fprintf(stderr, "  model ch %u: pos %x frac %x prev %d cur %d smp %d eg %x feg %x lfo %u\n", c, s.pos, s.frac, s.prev, s.cur, smp, s.eg, s.feg, lfo);

        // the envelopes: the sample uses the levels before their step
        unsigned eg = s.eg, feg = s.feg;
        unsigned krs = (R[5] >> 10) & 15, f9 = (fns >> 9) & 1;
        static const unsigned ash[4] = {0, 6, 11, 0};
        unsigned rate = s.eg_state == 3 ? R[5] & 31 : (R[4] >> ash[s.eg_state]) & 31;
        unsigned st = eg_step(eff_rate(rate, krs, oct, f9), cnt);
        if (st) {
            if (s.eg_state == 0) {
                unsigned n = st == 1 ? 4 : st == 2 ? 3 : st == 4 ? 2 : st == 8 ? 1 : 0;
                int v = (int)s.eg - (int)((s.eg >> n) + 1);
                if (v <= 0) { v = 0; s.eg_state = 1; }
                s.eg = v;
            } else s.eg += st;
        }
        if (s.eg_state == 1 && s.eg >= ((R[5] >> 5) & 31) << 5) s.eg_state = 2;
        if (s.eg > 0x3bf) { s.eg = 0x3ff; s.active = false; reg[c][0] &= ~0x4000; }
#ifndef NOFILT
        {
            unsigned frate = s.feg_state == 0 ? (R[16] >> 8) & 31 : s.feg_state == 1 ? R[16] & 31
                           : s.feg_state == 2 ? (R[17] >> 8) & 31 : R[17] & 31;
            unsigned fst = eg_step(eff_rate(frate, krs, oct, f9), cnt);
            unsigned tgt = reg[c][12 + s.feg_state] & 0x1fff;
            if (fst) {
                if (s.feg < tgt) { s.feg += fst; if (s.feg > tgt) s.feg = tgt; }
                else if (s.feg > tgt) { s.feg = s.feg - tgt < fst ? tgt : s.feg - fst; }
            }
            if (s.feg == tgt && s.feg_state < 2) s.feg_state++;
        }

        if (!(R[10] & 0x20)) {                          // the low-pass filter
            // out = f*in + (1 - f + q)*y1 - q*y2 = y1 + f*(in - y1) + q*(y1 - y2), with the notes' f =
            // (((flv & 0xff) | 0x100) << 4) >> ((flv >> 8) ^ 0x1f) of 0x2000 and q = Q of 0x20; each product is
            // floored by itself and f's own shift is done on the product (choice)
            int m9 = (int)((feg & 0xff) | 0x100);
            unsigned sh = 9 + ((feg >> 8) ^ 0x1f);
            smp = clamp16(s.y1 + asr((int64_t)m9 * (smp - s.y1), sh) + asr((int64_t)(R[10] & 31) * (s.y1 - s.y2), 5));
            s.y2 = s.y1; s.y1 = smp;
        }
#endif

        unsigned as = (R[7] >> 3) & 3, ad = R[7] & 7, att = 0;
#ifdef NOLFO
        ad = 0;                                         // no amplitude LFO (docs/audio-cuts.md)
#endif
        if (!(R[10] & 0x40)) {
            unsigned aw = as == 0 ? lfo : as == 1 ? (lfo < 128 ? 0 : 255) : as == 2 ? (lfo < 128 ? 2 * lfo : 511 - 2 * lfo)
                        : lfsr & 0xff;
            att = eg + (R[10] >> 8) * 4 + (ad ? (aw << 1) >> (7 - ad) : 0);
            if (att > 0x3ff) att = 0x3ff;
        }
        int64_t p = (int64_t)smp * (int)(0x7f - (att & 0x3f));
        if (trace) fprintf(stderr, "  model ch %u: filtered %d att %x p %lld\n", c, smp, att, (long long)p);
        unsigned base = 7 + (att >> 6);
        unsigned dl = (R[9] >> 8) & 15, pan = R[9] & 31, il = (R[8] >> 4) & 15;
        if (dl) {
            unsigned pl = mono || (pan & 16) ? 0 : pan & 15, pr = mono || !(pan & 16) ? 0 : pan & 15;
            if (pl != 15) al += asr(p, base + 15 - dl + pl);    // a pan of 15 mutes its side (choice)
            if (pr != 15) ar += asr(p, base + 15 - dl + pr);
        }
        if (il) mixs[R[8] & 15] += asr(p * 16, base + 15 - il);
    }

    void sample() {
        bool kx = kyonex; kyonex = false;
        int64_t al = fx_l, ar = fx_r;
        memset(mixs, 0, sizeof mixs);
        for (unsigned c = 0; c < 64; c++) channel(c, kx, al, ar);
        out_l = mvol ? clamp16(asr(al, 15 - mvol)) : 0;
        out_r = mvol ? clamp16(asr(ar, 15 - mvol)) : 0;
        cnt = (cnt + 1) & 0x7fff;
    }
};
