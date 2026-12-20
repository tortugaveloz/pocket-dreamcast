// tb_tsp.cpp : tsp_shade against a C++ model (the arithmetic of the header of rtl/gpu/tsp_shade.sv).
// lerp8 needs >> to be arithmetic on negative ints (gcc, clang).
//   Vtsp_shade +seed=N +n=N
#include "Vtsp_shade.h"
#include "verilated.h"
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <vector>
#include <deque>
#include <random>
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }

#include "tsp_model.h"

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = 1, n = 20000;
    for (int i = 1; i < argc; i++) { sscanf(argv[i], "+seed=%d", &seed); sscanf(argv[i], "+n=%d", &n); }
    std::mt19937_64 rng(seed);
    auto I = [&](int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); };
    auto R32 = [&]() { return (uint32_t)rng(); };
    Vtsp_shade *m = new Vtsp_shade;
    auto tick = [&]() { m->clk = 0; m->eval(); main_time++; m->clk = 1; m->eval(); main_time++; };
    uint32_t fogc = R32() & 0xFFFFFF, fogcv = R32() & 0xFFFFFF; int aref = I(0, 255);
    int shsc = I(0, 3) ? I(0, 255) : 255, shadf = shsc + (shsc >> 7);     // FPU_SHAD_SCALE's factor: 255 is exactly 1
    m->shad_f = shadf;
    m->fog_col = fogc; m->fog_col_vert = fogcv; m->at_ref = aref; m->rst = 1; m->in_valid = 0; m->wb_valid = 0; tick(); tick(); m->rst = 0;
    std::vector<uint32_t> buf[2] = {std::vector<uint32_t>(1024), std::vector<uint32_t>(1024)};
    // first fill both buffers with opaque writes (one, zero) of known colours, then random pixels
    std::deque<Px> q;
    for (int b = 0; b < 2; b++) for (int p = 0; p < 1024; p++) {
        Px x{}; x.buf = b; x.pix = p; x.base = R32(); x.tex = 0; x.ua = 1; x.sf = 1; x.df = 0; q.push_back(x);
    }
    for (int k = 0; k < n; k++) {
        Px x; x.buf = I(0, 1); x.pix = I(0, 9) < 3 ? I(0, 7) : I(0, 1023);       // many repeats of a few pixels
        for (int j = 0; j < 4; j++) x.t[j] = R32();
        x.fu = I(0, 255); x.fv = I(0, 255); x.base = R32(); x.off = R32(); x.fogf = I(0, 255);
        x.tex = I(0, 4) != 0; x.inst = I(0, 3); x.ita = I(0, 3) == 0; x.ua = I(0, 3) != 0; x.offs = I(0, 1); x.fog = I(0, 2) == 0; x.fogv = I(0, 1);
        x.sf = I(0, 7); x.df = I(0, 7); x.at = I(0, 3) == 0; x.shf = I(0, 2) ? 256 : shadf;
        q.push_back(x);
    }
    // directed: UseAlpha = 0 with a textured modulate polygon keeps the texture's alpha (the font of Power Stone 2's Display Mode
    // Select: transparent white texels around opaque white lettering, source alpha / inverse source alpha over black)
    const uint32_t dir_tex[3] = {0x00FFFFFFu, 0x8CFFFFFFu, 0xFFFFFFFFu};
    for (int k = 0; k < 3; k++) {
        Px z{}; z.buf = 0; z.pix = 1000 + k; z.base = 0xFF000000u; z.tex = 0; z.ua = 1; z.sf = 1; z.df = 0; q.push_back(z);
        Px x{}; x.buf = 0; x.pix = 1000 + k; for (int j = 0; j < 4; j++) x.t[j] = dir_tex[k];
        x.fu = 0; x.fv = 0; x.base = 0xFFFFFFFFu; x.tex = 1; x.inst = 1; x.ita = 0; x.ua = 0; x.sf = 4; x.df = 5; q.push_back(x);
    }
    long cycles = 0; int errors = 0;
    while (!q.empty()) {
        Px &x = q.front();
        bool drive = I(0, 7) != 0;
        m->in_valid = drive; m->in_buf = x.buf; m->in_pix = x.pix; m->in_t00 = x.t[0]; m->in_t10 = x.t[1]; m->in_t01 = x.t[2]; m->in_t11 = x.t[3];
        m->in_fu = x.fu; m->in_fv = x.fv; m->in_base = x.base; m->in_off = x.off; m->in_fogf = x.fogf; m->in_tex = x.tex; m->in_inst = x.inst;
        m->in_ita = x.ita; m->in_ua = x.ua; m->in_offs = x.offs; m->in_fog = x.fog; m->in_fogv = x.fogv; m->in_sf = x.sf; m->in_df = x.df; m->in_at = x.at; m->in_shd = x.shf != 256;
        m->eval();
        bool acc = drive && m->in_ready;
        tick(); cycles++;
        if (acc) {
            bool pass; uint32_t o = shade(x, buf[x.buf][x.pix], fogc, fogcv, aref, pass);
            if (pass) buf[x.buf][x.pix] = o;
            q.pop_front();
        }
    }
    m->in_valid = 0;
    for (int k = 0; k < 20; k++) tick();
    {   // the directed pixels: transparent -> black, opaque -> white, in between -> a grey that follows the texel's alpha
        uint32_t c0 = buf[0][1000] & 0xFFFFFF, c1 = buf[0][1001] & 0xFFFFFF, c2 = buf[0][1002] & 0xFFFFFF;
        bool ok = c0 == 0 && c2 == 0xFFFFFF && c1 != 0 && c1 != 0xFFFFFF && (c1 & 0xFF) == ((c1 >> 8) & 0xFF);
        printf("directed UseAlpha = 0 texels: %06x %06x %06x: %s\n", c0, c1, c2, ok ? "ok" : "WRONG");
        if (!ok) errors++;
    }
    // read both buffers back in every format
    for (int b = 0; b < 2; b++) for (int mode = 0; mode < 7; mode++) {
        int dither = I(0, 1), athr = I(0, 255), kk = I(0, 1);
        std::deque<int> exp;
        for (int p = 0; p < 1024 + 3; p++) {
            m->wb_valid = p < 1024; m->wb_buf = b; m->wb_pix = p & 1023; m->wb_mode = mode; m->wb_dither = dither; m->wb_athr = athr; m->wb_k = kk;
            tick();
            if (m->wo_valid) {
                int pp = m->wo_pix; uint32_t e = pack(buf[b][pp], pp, mode, dither, athr, kk);
                if (m->wo_data != e) { if (errors < 10) printf("buf %d mode %d pixel %d: %08x, expected %08x (colour %08x)\n", b, mode, pp, m->wo_data, e, buf[b][pp]); errors++; }
            }
        }
        m->wb_valid = 0;
    }
    printf("tsp_shade seed %d: %d pixels, %ld cycles: %s (%d errors)\n", seed, n, cycles, errors ? "FAIL" : "PASS", errors);
    delete m;
    return errors ? 1 : 0;
}
