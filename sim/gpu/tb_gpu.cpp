// tb_gpu.cpp : gpu_top end to end. Registers, interim ISP commands through the TA port, the ISP, the flat shading of
// the tile sequencer, the TSP back end and the write-back into a model of video memory, against the C++ models
// (isp_model.h, tsp_model.h).    Vgpu_top +seed=N +tiles=N
#include "Vgpu_top.h"
#include "verilated.h"
#include <cstdio>
#include <deque>
#include <random>
#ifndef LANES
#define LANES 4
#endif
#include "isp_model.h"
#include "tsp_model.h"
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }

struct Cmd { std::vector<uint64_t> beats; };
static void put(std::vector<uint64_t> &w, int lo, int n, uint64_t v) {
    for (int b = 0; b < n; b++) if ((v >> b) & 1) w[(lo + b) >> 6] |= 1ull << ((lo + b) & 63);
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = 1, ntiles = 12;
    for (int i = 1; i < argc; i++) { sscanf(argv[i], "+seed=%d", &seed); sscanf(argv[i], "+tiles=%d", &ntiles); }
    std::mt19937_64 rng(seed);
    auto U = [&](double a, double b) { return std::uniform_real_distribution<double>(a, b)(rng); };
    auto I = [&](int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); };
    Vgpu_top *m = new Vgpu_top;
    std::vector<uint8_t> vram(8 << 20, 0), expect(8 << 20, 0);
    auto tick = [&]() { m->clk = 0; m->eval(); main_time++; m->clk = 1; m->eval(); main_time++; };
    m->rst = 1; m->ta_valid = 0; m->reg_we = 0; m->reg_re = 0; m->vm_wr_ready = 0; tick(); tick(); m->rst = 0;
    for (int k = 0; k < 300; k++) tick();       // the ISP's sweep after reset
    auto wreg = [&](int off, uint32_t v) { m->reg_we = 1; m->reg_addr = off >> 2; m->reg_wdata = v; tick(); m->reg_we = 0; };
    auto rreg = [&](int off) { m->reg_re = 1; m->reg_addr = off >> 2; tick(); m->reg_re = 0; m->eval(); return (uint32_t)m->reg_rdata; };
    int errors = 0;
    if (rreg(0) != 0x17FD11DB) { printf("ID register %08x\n", rreg(0)); errors++; }
    int modes[] = {0, 1, 2, 3, 5, 6};
    int mode = modes[I(0, 5)], dither = I(0, 1), kbit = I(0, 1), athr = I(0, 255);
    int bpp = mode >= 4 ? 4 : 2;
    uint32_t stride8 = 640 * bpp / 8 + I(0, 4), sof = 0x100000 + 8 * I(0, 1000);
    uint32_t bgcol = (uint32_t)rng() & 0xFFFFFF;
    float bgf = (float)U(1e-4, 1e-3); uint32_t bgz; memcpy(&bgz, &bgf, 4);
    wreg(0x048, mode | dither << 3 | kbit << 15 | athr << 16);
    wreg(0x04C, stride8); wreg(0x060, sof); wreg(0x088, bgz); wreg(0x08C, bgcol);
    // interim shading registers: half of the seeds flat (zero), the others random
    uint32_t tctl = I(0, 1) ? 0 : ((uint32_t)rng() & 0x7FFFF), toff = (uint32_t)rng(), fogc = (uint32_t)rng() & 0xFFFFFF;
    int aref = I(0, 255);
    wreg(0x7F8, tctl); wreg(0x7FC, toff); wreg(0x0B0, fogc); wreg(0x11C, aref);
    auto mkpx = [&](uint32_t col, int p, bool trans) {
        Px x{}; uint32_t c = col & 0xFFFFFF;
        x.t[0] = 0xFF000000u | c; x.t[1] = 0xC0000000u | (c & 0xFFFF) << 8 | c >> 16; x.t[2] = 0x40000000u | (~c & 0xFFFFFF);
        x.t[3] = (c >> 16) << 24 | (c & 0xFF) << 16 | ((c >> 8) & 0xFF) << 8 | (c >> 16);
        x.fu = (p % 32) << 3; x.fv = (p / 32) << 3; x.base = col; x.off = toff; x.fogf = ((c >> 16) ^ c) & 0xFF;
        x.tex = (tctl >> 2) & 1; x.inst = tctl & 3; x.ita = (tctl >> 3) & 1; x.ua = 1; x.offs = (tctl >> 4) & 1; x.fog = (tctl >> 5) & 1;
        x.sf = trans ? ((tctl >> 12) & 7) ^ 4 : ((tctl >> 6) & 7) ^ 1; x.df = trans ? ((tctl >> 15) & 7) ^ 5 : (tctl >> 9) & 7;
        x.at = (tctl >> 18) & 1;
        return x;
    };
    std::vector<uint32_t> cbm[2] = {std::vector<uint32_t>(1024, 0), std::vector<uint32_t>(1024, 0)};
    if (rreg(0x060) != sof) { printf("RENDER_ADDR reads %08x\n", rreg(0x060)); errors++; }
    wreg(0x1000 + 4 * 7, 0x12345678);
    if (rreg(0x1000 + 4 * 7) != 0x12345678) { printf("palette entry 7 wrong\n"); errors++; }

    std::deque<Cmd> cmds;
    auto mk = [&](int op, int tl, int fl, int tx, int ty, int trans, int first, const Rec *r) {
        Cmd c; c.beats.assign(6, 0);
        put(c.beats, 0, 2, op); put(c.beats, 2, 1, tl); put(c.beats, 3, 1, fl); put(c.beats, 4, 6, tx); put(c.beats, 10, 5, ty);
        put(c.beats, 15, 1, trans); put(c.beats, 16, 1, first); put(c.beats, 17, 31, bgz & 0x7FFFFFFF);
        if (r) {
            for (int i = 0; i < 3; i++) { put(c.beats, 48 + 40 * i, 20, r->x[i] & 0xFFFFF); put(c.beats, 68 + 40 * i, 20, r->y[i] & 0xFFFFF); }
            put(c.beats, 168, 3, r->bias[0] | r->bias[1] << 1 | r->bias[2] << 2); put(c.beats, 171, 8, r->ze); put(c.beats, 179, 32, r->z0);
            put(c.beats, 211, 34, r->dzx & 0x3FFFFFFFFull); put(c.beats, 245, 34, r->dzy & 0x3FFFFFFFFull);
            put(c.beats, 279, 24, r->tag); put(c.beats, 303, 3, r->cmp); put(c.beats, 306, 1, r->zwd);
        }
        if (op != 2) c.beats.resize(1 + I(0, 1));          // short bursts for the small commands
        cmds.push_back(c);
    };
    int nrender = 0;
    for (int t = 0; t < ntiles; t++) {
        int tx = I(0, 19), ty = I(0, 14);
        double ox = tx * 32, oy = ty * 32;
        auto rtri = [&](bool trans) {
            FTri f; double sz = std::pow(2.0, U(0, I(0, 9) < 7 ? 5 : 9)), cx = ox + U(-8, 40), cy = oy + U(-8, 40);
            for (int i = 0; i < 3; i++) { f.x[i] = cx + U(-sz, sz); f.y[i] = cy + U(-sz, sz); f.z[i] = std::pow(10.0, U(-3, 0.3)); }
            f.tag = (uint32_t)I(0, 0xFFFFFF); f.cmp = I(0, 4) ? 6 : I(0, 7); f.zwd = I(0, 7) == 0;
            return f;
        };
        mk(0, 0, 0, tx, ty, 0, 0, nullptr);
        std::vector<uint32_t> zb(1024, bgz), tg(1024, 0); std::vector<uint8_t> hit(1024, 0);
        mk(1, 0, 0, tx, ty, 0, 0, nullptr);
        int n = I(0, 30);
        for (int k = 0; k < n; k++) {
            Rec r; if (!ta(rtri(false), r)) continue;
            mk(2, 0, 0, tx, ty, 0, 0, &r);
            raster(r, tx, ty, [&](int p, uint32_t z) { if (zcmp(r.cmp, z, zb[p])) { if (!r.zwd) zb[p] = z; tg[p] = r.tag; hit[p] = 1; } });
        }
        std::vector<Rec> trs; int nt = I(0, 12);
        for (int k = 0; k < nt; k++) { Rec r; if (ta(rtri(true), r)) { r.tag = ((uint32_t)k * 7919u + 13) & 0xFFFFFF; trs.push_back(r); } }
        bool last_tile = t == ntiles - 1;
        // colour buffer of the tile: opaque pass
        std::vector<uint32_t> &cb = cbm[t & 1];
        for (int p = 0; p < 1024; p++) {
            Px x = mkpx(0xFF000000u | (hit[p] ? tg[p] : bgcol), p, false); bool pass;
            uint32_t o = shade(x, cb[p], fogc, aref, pass); if (pass) cb[p] = o;
        }
        mk(3, trs.empty(), trs.empty() && last_tile, tx, ty, 0, 0, nullptr);
        if (!trs.empty()) {
            std::vector<uint8_t> pv(1024, 0); std::vector<uint64_t> pk(1024, 0);
            for (int pass = 0;; pass++) {
                std::vector<uint8_t> cv(1024, 0); std::vector<uint64_t> ck(1024, 0); bool more = false;
                mk(1, 0, 0, tx, ty, 1, pass == 0, nullptr);
                for (auto &r : trs) {
                    mk(2, 0, 0, tx, ty, 0, 0, &r);
                    raster(r, tx, ty, [&](int p, uint32_t z) {
                        uint64_t key = ((uint64_t)z << 24) | r.tag;
                        bool gtp = pass == 0 || (pv[p] && key > pk[p]), bet = !cv[p] || key < ck[p];
                        if (zcmp(r.cmp, z, zb[p]) && gtp) { if (!bet || cv[p]) more = true; if (bet) { cv[p] = 1; ck[p] = key; } }
                    });
                }
                for (int p = 0; p < 1024; p++) if (cv[p]) {
                    Px x = mkpx(0x80000000u | (uint32_t)(ck[p] & 0xFFFFFF), p, true); bool ps;
                    uint32_t o = shade(x, cb[p], fogc, aref, ps); if (ps) cb[p] = o;
                }
                mk(3, !more, !more && last_tile, tx, ty, 0, 0, nullptr);
                pv = cv; pk = ck;
                if (!more) break;
            }
        }
        // the tile in the frame buffer
        for (int p = 0; p < 1024; p++) {
            uint32_t v = pack(cb[p], p, mode, dither, athr, kbit);
            uint32_t a = sof + ((ty * 32 + p / 32) * stride8 * 8) + (tx * 32 + p % 32) * bpp;
            for (int b = 0; b < bpp; b++) expect[a + b] = (v >> (8 * b)) & 0xFF;
        }
        nrender += last_tile;
    }
    // run: commands in (with a junk burst on the polygon area now and then), video memory writes taken at random
    long cyc = 0; int beat = 0, irqs = 0, vbl = 0;
    while (cyc < 20000000) {
        bool busy_in = !cmds.empty();
        if (busy_in) {
            Cmd &c = cmds.front();
            m->ta_valid = I(0, 7) != 0; m->ta_area = 3; m->ta_data = c.beats[beat]; m->ta_last = beat == (int)c.beats.size() - 1;
        } else m->ta_valid = 0;
        m->vm_wr_ready = I(0, 3) != 0;
        m->eval();
        bool tacc = m->ta_valid && m->ta_ready;
        if (m->vm_wr_req && m->vm_wr_ready) {
            uint32_t a = (uint32_t)m->vm_wr_addr << 3;
            for (int b = 0; b < 8; b++) if ((m->vm_wr_be >> b) & 1) vram[a + b] = (m->vm_wr_data >> (8 * b)) & 0xFF;
        }
        tick(); cyc++;
        if (m->irq_render_done) irqs++;
        if (m->irq_vblank_in) vbl++;
        if (tacc) { if (m->ta_last) { cmds.pop_front(); beat = 0; } else beat++; }
        if (cmds.empty() && irqs == nrender) { for (int k = 0; k < 2000; k++) tick(); break; }
    }
    long bad = 0;
    for (size_t a = 0; a < vram.size(); a++) if (vram[a] != expect[a]) {
        if (bad < 8) printf("byte %06zx: %02x, expected %02x\n", a, vram[a], expect[a]);
        bad++;
    }
    if (bad) errors++;
    printf("gpu_top seed %d: shading %05x, mode %d dither %d, %d tiles, %ld cycles, %d render-done, %d vblank-in: %s (%ld bytes differ)\n",
           seed, tctl, mode, dither, ntiles, cyc, irqs, vbl, errors ? "FAIL" : "PASS", bad);
    delete m;
    return errors ? 1 : 0;
}
