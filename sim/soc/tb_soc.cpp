// tb_soc.cpp : dc_top end to end (tests/soc/smoke.S). Models behind the external ports: main RAM (16 MiB), video memory
// (8 MiB, 64-bit view) and the external channel (a boot ROM stub at 0 that turns the caches on and jumps to 0x8C010000;
// the exit register at 0x1FFF0000), each with random latency and random ready. Before reset the testbench builds a
// frame of random tiles (opaque and translucent triangles) with the GPU's models (sim/gpu/isp_model.h, tsp_model.h),
// writes the interim command packets and the parameters into main RAM, and computes the expected frame buffer. After
// the program exits: the exit code, the frame buffer in video memory, and the words the program read back.
//   Vdc_top <smoke.bin> [+seed=N] [+tiles=N] [+maxcyc=N] [+lat=N] [+v]
#include "Vdc_top.h"
#include "verilated.h"
#ifdef TBDBG
#include "Vdc_top___024root.h"
#endif
#include <cstdio>
#include <cstring>
#include <deque>
#include <random>
#include <string>
#include <vector>
#define LANES 4
#include "isp_model.h"
#include "tsp_model.h"
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }
static void put(std::vector<uint64_t> &w, int lo, int n, uint64_t v) {
    for (int b = 0; b < n; b++) if ((v >> b) & 1) w[(lo + b) >> 6] |= 1ull << ((lo + b) & 63);
}

// a read channel with one request outstanding (as sh4_top's protocol): beats after a random latency, random gaps
struct RdChan {
    bool busy = false; uint64_t due = 0; uint32_t addr = 0; int beats = 0, sent = 0;
};

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    std::string img; int seed = 1, ntiles = 6, lat = 6; uint64_t maxcyc = 3000000; bool verbose = false;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a.rfind("+seed=", 0) == 0) seed = atoi(a.c_str() + 6);
        else if (a.rfind("+tiles=", 0) == 0) ntiles = atoi(a.c_str() + 7);
        else if (a.rfind("+maxcyc=", 0) == 0) maxcyc = strtoull(a.c_str() + 8, 0, 10);
        else if (a.rfind("+lat=", 0) == 0) lat = atoi(a.c_str() + 5);
        else if (a == "+v") verbose = true;
        else if (a[0] != '+') img = a;
    }
    std::mt19937_64 rng(seed);
    auto U = [&](double a, double b) { return std::uniform_real_distribution<double>(a, b)(rng); };
    auto I = [&](int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); };
    std::vector<uint8_t> ram(16 << 20, 0), vram(8 << 20, 0), expect(8 << 20, 0), rom(2 << 20, 0);
    auto w32 = [&](std::vector<uint8_t> &m, uint32_t a, uint32_t v) { memcpy(&m[a], &v, 4); };
    auto r32 = [&](std::vector<uint8_t> &m, uint32_t a) { uint32_t v; memcpy(&v, &m[a], 4); return v; };
    // program at 0x0C010000
    FILE *f = fopen(img.c_str(), "rb");
    if (!f) { perror(img.c_str()); return 2; }
    size_t n = fread(&ram[0x10000], 1, 0x100000, f); fclose(f);
    if (!n) { fprintf(stderr, "empty image\n"); return 2; }
    // boot ROM stub (tb_top's, +cache): CCR = 0x909 (OCE, OCI, ICE, ICI), jump to 0x8C010000
    {
        uint16_t stub[0x18] = {0};
        stub[0] = 0xD107; stub[1] = 0xD008; stub[2] = 0x2102;
        for (int i = 3; i < 8; i++) stub[i] = 0x0009;
        stub[8] = 0xD005; stub[9] = 0x402B; stub[10] = 0x0009;
        memcpy(&rom[0], stub, sizeof stub);
        uint32_t lit[3] = {0xFF00001C, 0x00000909, 0x8C010000};
        memcpy(&rom[0x20], lit, 12);
    }

    // ---- the frame (as sim/gpu/tb_gpu.cpp builds it)
    int modes[] = {0, 1, 2, 3, 5, 6};
    int mode = modes[I(0, 5)], dither = I(0, 1), kbit = I(0, 1), athr = I(0, 255);
    int bpp = mode >= 4 ? 4 : 2;
    uint32_t stride8 = 640 * bpp / 8 + I(0, 4), sof = 0x100000 + 8 * I(0, 1000);
    uint32_t bgcol = (uint32_t)rng() & 0xFFFFFF;
    float bgf = (float)U(1e-4, 1e-3); uint32_t bgz; memcpy(&bgz, &bgf, 4);
    uint32_t tctl = I(0, 1) ? 0 : ((uint32_t)rng() & 0x7FFFF), toff = (uint32_t)rng(), fogc = (uint32_t)rng() & 0xFFFFFF;
    int aref = I(0, 255);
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
    std::vector<std::vector<uint64_t>> cmds;
    auto mk = [&](int op, int tl, int fl, int tx, int ty, int trans, int first, const Rec *r) {
        std::vector<uint64_t> c(8, 0);
        put(c, 0, 2, op); put(c, 2, 1, tl); put(c, 3, 1, fl); put(c, 4, 6, tx); put(c, 10, 5, ty);
        put(c, 15, 1, trans); put(c, 16, 1, first); put(c, 17, 31, bgz & 0x7FFFFFFF);
        if (r) {
            for (int i = 0; i < 3; i++) { put(c, 48 + 40 * i, 20, r->x[i] & 0xFFFFF); put(c, 68 + 40 * i, 20, r->y[i] & 0xFFFFF); }
            put(c, 168, 3, r->bias[0] | r->bias[1] << 1 | r->bias[2] << 2); put(c, 171, 8, r->ze); put(c, 179, 32, r->z0);
            put(c, 211, 34, r->dzx & 0x3FFFFFFFFull); put(c, 245, 34, r->dzy & 0x3FFFFFFFFull);
            put(c, 279, 24, r->tag); put(c, 303, 3, r->cmp); put(c, 306, 1, r->zwd);
        }
        cmds.push_back(c);
    };
    int tx0 = 0, ty0 = 0;
    std::vector<int> used(20 * 15, 0);
    for (int t = 0; t < ntiles; t++) {
        int tx, ty;
        do { tx = I(0, 19); ty = I(0, 14); } while (used[ty * 20 + tx]);
        used[ty * 20 + tx] = 1;
        if (t == 0) { tx0 = tx; ty0 = ty; }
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
        int nt = I(0, 20);
        for (int k = 0; k < nt; k++) {
            Rec r; if (!ta(rtri(false), r)) continue;
            mk(2, 0, 0, tx, ty, 0, 0, &r);
            raster(r, tx, ty, [&](int p, uint32_t z) { if (zcmp(r.cmp, z, zb[p])) { if (!r.zwd) zb[p] = z; tg[p] = r.tag; hit[p] = 1; } });
        }
        std::vector<Rec> trs; int ntr = I(0, 6);
        for (int k = 0; k < ntr; k++) { Rec r; if (ta(rtri(true), r)) { r.tag = ((uint32_t)k * 7919u + 13) & 0xFFFFFF; trs.push_back(r); } }
        bool last_tile = t == ntiles - 1;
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
        for (int p = 0; p < 1024; p++) {
            uint32_t v = pack(cb[p], p, mode, dither, athr, kbit);
            uint32_t a = sof + ((ty * 32 + p / 32) * stride8 * 8) + (tx * 32 + p % 32) * bpp;
            for (int b = 0; b < bpp; b++) expect[a + b] = (v >> (8 * b)) & 0xFF;
        }
    }
    // parameters and packets in main RAM
    uint32_t fb0 = sof + ty0 * 32 * stride8 * 8 + tx0 * 32 * bpp;      // the first tile's first pixel, 64-bit view
    uint32_t fb0_32 = ((fb0 & 4) << 20) | ((fb0 >> 1) & 0x3FFFFC);       // the same byte's word in the 32-bit view
    uint32_t par[12] = {(uint32_t)(mode | dither << 3 | kbit << 15 | athr << 16), stride8, sof, bgz, bgcol, tctl, toff, fogc,
                        (uint32_t)aref, 0xA4000000u + fb0, (uint32_t)cmds.size(), 0xA5000000u + fb0_32};
    for (int i = 0; i < 12; i++) w32(ram, 0x1F0000 + 4 * i, par[i]);
    for (size_t k = 0; k < cmds.size(); k++) memcpy(&ram[0x200000 + 64 * k], cmds[k].data(), 64);

    // ---- run
    Vdc_top *m = new Vdc_top;
    auto tick = [&]() { m->clk = 0; m->eval(); main_time++; m->clk = 1; m->eval(); main_time++; };
    m->rst_n = 0; m->man_rst_n = 1; m->sb_nrm_in = 0; m->sb_ext_in = 0; m->sb_err_in = 0; m->nmi_in = 0;
    m->ram_rd_ready = 0; m->ram_rd_valid = 0; m->ram_wr_ready = 0; m->vram_rd_ready = 0; m->vram_rd_valid = 0;
    m->vram_wr_ready = 0; m->ext_rd_ready = 0; m->ext_rd_valid = 0; m->ext_wr_ready = 0;
    for (int i = 0; i < 8; i++) tick();
    m->rst_n = 1;
    RdChan cr, cv, ce;
    uint64_t cyc = 0; bool done = false; uint32_t exit_code = 0;
    long nrd[3] = {0, 0, 0}, nwr[3] = {0, 0, 0};
    auto chan = [&](RdChan &c, bool req, uint32_t addr, bool burst, std::vector<uint8_t> *mem, uint32_t mask,
                    bool &ready, bool &valid, uint64_t &data, bool &last, long &cnt) {
        // inputs for this clock
        ready = !c.busy && I(0, 3) != 0;
        valid = false; last = false; data = 0;
        if (c.busy && c.due <= cyc && I(0, 3) != 0) {
            uint32_t a = (c.addr + 8 * c.sent) & mask;
            if (mem) memcpy(&data, &(*mem)[a], 8);
            valid = true; last = c.sent == c.beats - 1;
        }
        (void)req; (void)addr; (void)burst; (void)cnt;
    };
    while (!done && cyc < maxcyc) {
        bool rr, rv, rl, vr, vv, vl, er, ev, el; uint64_t rd, vd, ed;
        chan(cr, 0, 0, 0, &ram, (16 << 20) - 1, rr, rv, rd, rl, nrd[0]);
        chan(cv, 0, 0, 0, &vram, (8 << 20) - 1, vr, vv, vd, vl, nrd[1]);
        chan(ce, 0, 0, 0, &rom, (2 << 20) - 1, er, ev, ed, el, nrd[2]);
        if (ce.busy && ce.addr >= (2u << 20)) ed = 0;
        m->ram_rd_ready = rr; m->ram_rd_valid = rv; m->ram_rd_data = rd; m->ram_rd_last = rl;
        m->vram_rd_ready = vr; m->vram_rd_valid = vv; m->vram_rd_data = vd; m->vram_rd_last = vl;
        m->ext_rd_ready = er; m->ext_rd_valid = ev; m->ext_rd_data = ed; m->ext_rd_last = el;
        m->ram_wr_ready = I(0, 3) != 0; m->vram_wr_ready = I(0, 3) != 0; m->ext_wr_ready = I(0, 3) != 0;
        m->clk = 0; m->eval();
#ifdef TBDBG
        { auto *r = m->rootp; static long nb = 0, np = 0, nw = 0;
          if (r->dc_top__DOT__wr_req && r->dc_top__DOT__wr_ready && (r->dc_top__DOT__wr_addr >> 26) == 4 && nw++ < 40)
            printf("%8llu cpu wr %08x burst %d last %d\n", (unsigned long long)cyc, r->dc_top__DOT__wr_addr, r->dc_top__DOT__wr_burst, r->dc_top__DOT__wr_last);
          if (r->dc_top__DOT__ta_valid && r->dc_top__DOT__ta_ready) { nb++; if (r->dc_top__DOT__ta_last) np++;
            if (nb < 40) printf("%8llu ta beat area %d last %d data %016llx\n", (unsigned long long)cyc, r->dc_top__DOT__ta_area, r->dc_top__DOT__ta_last, (unsigned long long)r->dc_top__DOT__ta_data); }
          if (cyc % 200000 == 0) printf("%8llu ta beats %ld packets %ld cmd_v %d endq_w %d\n", (unsigned long long)cyc, nb, np, r->dc_top__DOT__u_gpu__DOT__cmd_v, r->dc_top__DOT__u_gpu__DOT__endq_w); }
#endif
        // sample the handshakes
        auto rdacc = [&](RdChan &c, bool beat, bool req, bool ready, uint32_t addr, bool burst, long &cnt) {
            if (beat) { c.sent++; if (c.sent == c.beats) c.busy = false; }
            if (req && ready) { c.busy = true; c.addr = addr & ~7u; c.beats = burst ? 4 : 1; c.sent = 0; c.due = cyc + 1 + I(0, lat); cnt++; }
        };
        rdacc(cr, rv, m->ram_rd_req, rr, (uint32_t)m->ram_rd_addr << 3, m->ram_rd_burst, nrd[0]);
        rdacc(cv, vv, m->vram_rd_req, vr, (uint32_t)m->vram_rd_addr << 3, m->vram_rd_burst, nrd[1]);
        rdacc(ce, ev, m->ext_rd_req, er, (uint32_t)m->ext_rd_addr << 3, m->ext_rd_burst, nrd[2]);
        auto wrb = [&](std::vector<uint8_t> &mem, uint32_t a, uint64_t d, uint32_t be) {
            for (int b = 0; b < 8; b++) if ((be >> b) & 1) mem[a + b] = (d >> (8 * b)) & 0xFF;
        };
        if (m->ram_wr_req && m->ram_wr_ready) { wrb(ram, ((uint32_t)m->ram_wr_addr << 3) & 0xFFFFFF, m->ram_wr_data, m->ram_wr_be); nwr[0]++; }
        if (m->vram_wr_req && m->vram_wr_ready) { wrb(vram, ((uint32_t)m->vram_wr_addr << 3) & 0x7FFFFF, m->vram_wr_data, m->vram_wr_be); nwr[1]++; }
        if (m->ext_wr_req && m->ext_wr_ready) {
            uint32_t a = (uint32_t)m->ext_wr_addr << 3; nwr[2]++;
            if (verbose) printf("%8llu ext write %08x %016llx %02x\n", (unsigned long long)cyc, a, (unsigned long long)m->ext_wr_data, m->ext_wr_be);
            if (a == 0x1FFF0000) { done = true; exit_code = (m->ext_wr_be & 0x0F) ? (uint32_t)m->ext_wr_data : (uint32_t)(m->ext_wr_data >> 32); }
        }
        m->clk = 1; m->eval(); main_time += 2; cyc++;
    }
    for (int k = 0; k < 100; k++) tick();
    int errors = 0;
    if (!done) { printf("timeout\n"); errors++; }
    else if (exit_code) { printf("program failed check %u\n", exit_code); errors++; }
    long bad = 0;
    for (uint32_t a = 0x100000; a < (8u << 20); a++) if (vram[a] != expect[a]) {
        if (bad < 8) printf("vram %06x: %02x, expected %02x\n", a, vram[a], expect[a]);
        bad++;
    }
    if (bad) errors++;
    // words the program read back (64-bit view at fb0, 32-bit view at fb0's word)
    int rbad = 0;
    for (int i = 0; i < 16; i++) if (r32(ram, 0x1E0020 + 4 * i) != r32(expect, fb0 + 4 * i)) rbad++;
    for (int i = 0; i < 8; i++) {
        uint32_t a32 = fb0_32 + 4 * i, a64 = ((a32 & 0x3FFFFC) << 1) | ((a32 >> 20) & 4);
        if (r32(ram, 0x1E0060 + 4 * i) != r32(expect, a64)) rbad++;
    }
    if (rbad) { printf("%d words read back by the program differ\n", rbad); errors++; }
    uint32_t rcount = r32(ram, 0x1E0000), vcount = r32(ram, 0x1E0004);
    printf("dc_top seed %d: mode %d, shading %05x, %d tiles, %zu packets, %llu cycles, render-done irq %u, vblank irq %u, "
           "reads ram/vram/ext %ld/%ld/%ld, writes %ld/%ld/%ld, exit %u: %s (%ld bytes differ)\n",
           seed, mode, tctl, ntiles, cmds.size(), (unsigned long long)cyc, rcount, vcount, nrd[0], nrd[1], nrd[2],
           nwr[0], nwr[1], nwr[2], exit_code, errors ? "FAIL" : "PASS", bad);
    delete m;
    return errors ? 1 : 0;
}
