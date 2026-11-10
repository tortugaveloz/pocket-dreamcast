#include "aica_model.h"
#include <cmath>
#include <cstdio>
int main() {
    {   // 1: PCM16 sine, base pitch, fastest attack, no filter
        AicaModel m; const unsigned SA = 0x1000, N = 441;
        for (unsigned i = 0; i < N + 2; i++) { int v = (int)lrint(20000 * sin(2 * M_PI * i * 10 / N)); m.ram[SA + 2*i] = v; m.ram[SA + 2*i + 1] = v >> 8; }
        m.write(0, 1, SA); m.write(0, 2, 0); m.write(0, 3, N); m.write(0, 4, 0x001f); m.write(0, 5, 0x3c00 | 0x1f);
        m.write(0, 6, 0); m.write(0, 9, 0x0f00); m.write(0, 10, 0x0020); m.write(0, 0, 0xc200);
        int peak = 0, at = -1; double err = 0;
        for (unsigned t = 0; t < 4000; t++) { m.sample(); if (abs(m.out_l) > peak) peak = abs(m.out_l);
            if (at < 0 && m.ch[0].eg == 0) at = t;
            if (t >= 3000) { double e = m.out_l - 20000.0 * 127 / 128 * sin(2 * M_PI * ((t - 1) % N) * 10 / N); if (fabs(e) > err) err = fabs(e); } }
        printf("pcm: peak %d (expect ~19843), attack done at sample %d, worst error after 3000 vs sine delayed 1: %.1f, L==R %d, pos %u\n", peak, at, err, m.out_l == m.out_r, m.ch[0].pos);
        m.write(0, 0, 0x8200); unsigned t = 0; while (m.ch[0].active && t < 100000) { m.sample(); t++; }
        printf("pcm: release with RR=0x1f ends after %u samples\n", t);
    }
    {   // 2: ADPCM round trip with an encoder that uses the model's own decoder step
        AicaModel m; const unsigned SA = 0x2000, N = 4410; int cur = 0; unsigned step = 127; std::vector<int> ref(N);
        for (unsigned i = 0; i < N; i++) { int v = (int)lrint(12000 * sin(2 * M_PI * i * 20 / N));
            unsigned best = 0; int be = 1 << 30; for (unsigned n = 0; n < 16; n++) { int c = cur; unsigned s = step; AicaModel::adpcm(c, s, n); if (abs(c - v) < be) { be = abs(c - v); best = n; } }
            AicaModel::adpcm(cur, step, best); ref[i] = cur; m.ram[SA + i/2] |= best << (i & 1 ? 4 : 0); }
        m.write(0, 1, SA); m.write(0, 2, 0); m.write(0, 3, N); m.write(0, 4, 0x001f); m.write(0, 5, 0x3c00 | 0x1f);
        m.write(0, 6, 0); m.write(0, 9, 0x0f00); m.write(0, 10, 0x0060); m.write(0, 0, 0xc300);   // voff: no envelope in the level
        int bad = 0; double err = 0;
        for (unsigned t = 0; t < 3 * N; t++) { m.sample(); if (t >= 1) { int want = ref[(t - 1) % N] * 127 >> 7; if (m.out_l != want) bad++; }
            double e = m.out_l - 12000.0 * sin(2 * M_PI * ((t + N - 1) % N) * 20 / N); if (t > 200 && fabs(e) > err) err = fabs(e); }
        printf("adpcm: %d samples differ from the decoded stream delayed 1 (three loops), worst error vs the sine %.0f\n", bad, err);
    }
    {   // 4: the filter: a step input, cut-off low and high, Q = 4 (0 dB) and 0x1f
        for (unsigned flv : {0x1fffu, 0x1800u, 0x1400u}) for (unsigned q : {4u, 0x1fu}) {
            AicaModel m; const unsigned SA = 0x1000;
            for (unsigned i = 0; i < 4000; i++) { int v = 10000; m.ram[SA + 2*i] = v; m.ram[SA + 2*i + 1] = v >> 8; }
            m.write(0, 1, SA); m.write(0, 3, 3000); m.write(0, 4, 0x001f); m.write(0, 5, 0x3c00); m.write(0, 9, 0x0f00);
            m.write(0, 10, 0x0040 | q); for (unsigned r = 11; r < 16; r++) m.write(0, r, flv); m.write(0, 0, 0xc000);
            int peak = 0, at90 = -1, last = 0;
            for (unsigned t = 0; t < 2000; t++) { m.sample(); if (m.out_l > peak) peak = m.out_l; if (at90 < 0 && m.out_l > 8900) at90 = t; last = m.out_l; }
            printf("filter flv=%04x q=%02x: reaches 90%% at sample %d, peak %d, settles at %d (input 10000*127/128 = 9921)\n", flv, q, at90, peak, last);
        }
    }
    {   // 3: envelope step timing
        for (unsigned r : {2u, 3u, 4u, 5u, 6u, 7u, 8u, 0x2fu, 0x30u, 0x31u, 0x3cu}) { unsigned n = 0, sum = 0; for (unsigned c = 0; c < 32768; c++) { unsigned s = AicaModel::eg_step(r, c); n += s != 0; sum += s; }
            printf("r=%02x: %u steps, sum %u in 32768 samples\n", r, n, sum); }
    }
}
