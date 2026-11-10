// tb_isp.cpp : isp_tile against a C++ model of the same arithmetic (docs/gpu.md 5).
//   Vtb +seed=N +tiles=N +tris=N +ttris=N +lat=0|1 +mesh
// The model is the specification: integer edge functions, the block-fixed depth plane, the float conversion, the depth
// compare modes, the autosort layer order and the punch-through layers (the TSP's alpha test is played by a hash of
// tag and pixel; the pixels that pass are sent back as cm_valid). The model itself is checked against an ideal computation (an exact
// rational coverage test of a mesh: every pixel exactly once; depth within a bound of the double-precision plane).
#include "Visp_tile.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <vector>
#include <deque>
#include <random>
#include <algorithm>

#ifndef LANES
#define LANES 4
#endif
#ifndef AUTOSORT
#define AUTOSORT 1
#endif

#include "isp_model.h"

static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }

template <std::size_t N> static uint64_t bits(const VlWide<N> &w, int lo, int n) { uint64_t v = 0; for (int b = 0; b < n; b++) v |= (uint64_t)((w[(lo + b) >> 5] >> ((lo + b) & 31)) & 1) << b; return v; }
static uint64_t bits(uint64_t w, int lo, int n) { return (w >> lo) & ((1ull << n) - 1); }

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = 1, ntiles = 40, ntris = 60, nttris = 30, lat = 1, mesh = 0; double fsize = 0; long pairs = 0, frags = 0; int sparse = 0;
    for (int i = 1; i < argc; i++) {
        sscanf(argv[i], "+seed=%d", &seed); sscanf(argv[i], "+tiles=%d", &ntiles); sscanf(argv[i], "+tris=%d", &ntris);
        sscanf(argv[i], "+ttris=%d", &nttris); sscanf(argv[i], "+lat=%d", &lat); sscanf(argv[i], "+size=%lf", &fsize); sscanf(argv[i], "+sparse=%d", &sparse);
        if (!strcmp(argv[i], "+mesh")) mesh = 1;
    }
    std::mt19937_64 rng(seed);
    auto U = [&](double a, double b) { return std::uniform_real_distribution<double>(a, b)(rng); };
    auto I = [&](int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); };

    // ---- model self-checks: a mesh covers every pixel once; depth error against the double-precision plane
    {
        int bad = 0; std::vector<int> cnt(64 * 64, 0);
        // a jittered grid of 8 x 8 cells over 2 x 2 tiles, two triangles a cell
        double gx[9][9], gy[9][9];
        auto cr = [&](int a0, int b0, int a1, int b1, int a2, int b2) {
            return (gx[a1][b1] - gx[a0][b0]) * (gy[a2][b2] - gy[a0][b0]) - (gy[a1][b1] - gy[a0][b0]) * (gx[a2][b2] - gx[a0][b0]); };
        for (bool ok = false; !ok;) {        // jittered, but every cell stays convex (no folded triangle)
            for (int a = 0; a <= 8; a++) for (int b = 0; b <= 8; b++) {
                double jx = (a == 0 || a == 8) ? 0 : U(-3, 3), jy = (b == 0 || b == 8) ? 0 : U(-3, 3);
                gx[a][b] = a * 8 + jx + 0.03125 * I(0, 1); gy[a][b] = b * 8 + jy;
            }
            ok = true;
            for (int a = 0; a < 8; a++) for (int b = 0; b < 8; b++)
                if (cr(a, b, a + 1, b, a + 1, b + 1) <= 0.5 || cr(a, b, a + 1, b + 1, a, b + 1) <= 0.5 ||
                    cr(a + 1, b, a + 1, b + 1, a, b + 1) <= 0.5 || cr(a, b, a + 1, b, a, b + 1) <= 0.5) ok = false;
        }
        std::vector<Rec> rs;
        for (int a = 0; a < 8; a++) for (int b = 0; b < 8; b++) {
            FTri t1{{gx[a][b], gx[a + 1][b], gx[a + 1][b + 1]}, {gy[a][b], gy[a + 1][b], gy[a + 1][b + 1]}, {1, 1, 1}, 1, 7, 0};
            FTri t2{{gx[a][b], gx[a + 1][b + 1], gx[a][b + 1]}, {gy[a][b], gy[a + 1][b + 1], gy[a][b + 1]}, {1, 1, 1}, 2, 7, 0};
            Rec r; if (ta(t1, r)) rs.push_back(r); if (ta(t2, r)) rs.push_back(r);
        }
        for (int ty = 0; ty < 2; ty++) for (int tx = 0; tx < 2; tx++)
            for (auto &r : rs) raster(r, tx, ty, [&](int p, uint32_t) { cnt[(ty * 32 + p / 32) * 64 + tx * 32 + p % 32]++; });
        for (int i = 0; i < 64 * 64; i++) if (cnt[i] != 1) bad++;
        printf("model mesh: %d of 4096 pixels not covered exactly once\n", bad);
        if (bad) return 1;
        // depth: relative error of the stored float against the exact plane through the rounded vertices
        double maxrel = 0; int nclamp = 0, ntri = 0;
        for (int n = 0; n < 2000; n++) {
            FTri t; for (int i = 0; i < 3; i++) { t.x[i] = U(0, 64); t.y[i] = U(0, 64); t.z[i] = std::pow(10.0, U(-3, 0.5)); }
            t.tag = 1; t.cmp = 7; t.zwd = 0;
            Rec r; if (!ta(t, r)) continue;
            ntri++;
            // a slope beyond the record's range (a sliver of an almost edge-on plane): counted, not measured
            if (std::llabs(r.dzx) >= 8589934591LL || std::llabs(r.dzy) >= 8589934591LL) { nclamp++; continue; }
            // the exact plane in 1/w through the record's fixed-point vertices (vertex order of the record)
            double X[3], Y[3], Zv[3];
            for (int i = 0; i < 3; i++) { X[i] = r.x[i] / 16.0; Y[i] = r.y[i] / 16.0; }
            // recover the z of each record vertex (the TA may have swapped 1 and 2)
            for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++)
                if (std::nearbyint(t.x[k] * 16) == r.x[i] && std::nearbyint(t.y[k] * 16) == r.y[i]) Zv[i] = (float)t.z[k];
            double det = (X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0]);
            if (std::fabs(det) < 4) continue;               // slivers: the slope's precision is not the question here
            double zmax = std::max({Zv[0], Zv[1], Zv[2]});
            for (int ty = 0; ty < 2; ty++) for (int tx = 0; tx < 2; tx++)
                raster(r, tx, ty, [&](int p, uint32_t zf) {
                    double px = tx * 32 + p % 32 + 0.5, py = ty * 32 + p / 32 + 0.5;
                    double l1 = ((px - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (py - Y[0])) / det;
                    double l2 = ((X[1] - X[0]) * (py - Y[0]) - (px - X[0]) * (Y[1] - Y[0])) / det;
                    double zi = Zv[0] + l1 * (Zv[1] - Zv[0]) + l2 * (Zv[2] - Zv[0]);
                    float f; memcpy(&f, &zf, 4);
                    maxrel = std::max(maxrel, std::fabs(f - zi) / zmax);
                });
        }
        printf("model depth: largest error %.3g of the triangle's largest 1/w (%d random triangles; %d with a clamped slope not measured)\n", maxrel, ntri, nclamp);
        if (maxrel > 1e-5) return 1;
        if (mesh) return 0;
    }

    // ---- RTL run
    Visp_tile *m = new Visp_tile;
    auto tick = [&]() { m->clk = 0; m->eval(); main_time++; m->clk = 1; m->eval(); main_time++; };
    m->rst = 1; m->in_valid = 0; m->tsp_release = 0; tick(); tick(); m->rst = 0;

    struct Cmd { int op; int tx, ty; uint32_t bgz; int trans, first; Rec r; int pt; };     // op 4: wait for a punch-through pass's answers
    auto apass = [](uint32_t tag, int p) { return (((tag * 2654435761u) ^ ((uint32_t)p * 0x9E3779B1u)) >> 15 & 1) != 0; };
    int nptpass = 0, maxpt = 0; long ncommit = 0;
    std::deque<Cmd> cmds;
    std::deque<PassRes> expect;
    int npass = 0, ntri_total = 0, maxlayers = 0;

    for (int t = 0; t < ntiles; t++) {
        int tx = I(0, 19), ty = I(0, 14);
        float bgf = (float)U(1e-4, 1e-3); uint32_t bgz; memcpy(&bgz, &bgf, 4);
        double ox = tx * 32, oy = ty * 32;
        double flatz[2] = {std::pow(10.0, U(-3, 0.3)), std::pow(10.0, U(-3, 0.3))};
        auto rtri = [&](bool trans) {
            FTri f; double sz = fsize > 0 ? fsize : std::pow(2.0, U(0, I(0, 9) < 7 ? 5 : 10));
            double cx = ox + U(-8, 40), cy = oy + U(-8, 40);
            for (int i = 0; i < 3; i++) { f.x[i] = cx + U(-sz, sz); f.y[i] = cy + U(-sz, sz); f.z[i] = std::pow(10.0, U(-3, 0.3)); }
            if (I(0, 3) == 0) f.z[1] = f.z[2] = f.z[0];
            if (I(0, 3) == 0) f.z[0] = f.z[1] = f.z[2] = flatz[I(0, 1)];     // coplanar with others: equal depths
            f.tag = (uint32_t)I(0, 0xFFFFFF); f.cmp = trans ? (I(0, 4) ? 6 : I(0, 7)) : (I(0, 3) ? 6 : I(0, 7)); f.zwd = I(0, 7) == 0;
            return f;
        };
        cmds.push_back({0, tx, ty, bgz, 0, 0, {}});
        // opaque pass
        std::vector<uint32_t> zb(1024, bgz), tg(1024, 0), zf(1024, 0); std::vector<uint8_t> hit(1024, 0);
        cmds.push_back({1, 0, 0, 0, 0, 0, {}});
        int n = I(0, ntris);
        bool skip = sparse && t % sparse != 0;     // +sparse=N: only every N-th tile has triangles (stale buffer entries)
        for (int k = 0; k < n; k++) {
            Rec r; if (!ta(rtri(false), r)) continue;
            if (skip) continue;
            if (getenv("ONLY") && (t != atoi(getenv("ONLYTILE")) || k < atoi(getenv("ONLY")) || k > atoi(getenv("ONLYTO"))) ) continue;
            cmds.push_back({2, 0, 0, 0, 0, 0, r}); ntri_total++;
            if (getenv("DBGTAG") && r.tag == strtoul(getenv("DBGTAG"), 0, 16)) { TSet q = tsetup(r, tx, ty); printf("dbgtag: pass %d tri %d empty %d box %d-%d %d-%d\n", npass, k, q.empty, q.seg0, q.seg1, q.by0, q.by1); }
            if (!tsetup(r, tx, ty).empty) pairs++;
            raster(r, tx, ty, [&](int p, uint32_t z) { frags++;
                if (getenv("DBGPIX") && p == atoi(getenv("DBGPIX")) && npass == atoi(getenv("DBGPASS")))
                    printf("dbg: tri %d tag %06x cmp %d zwd %d z %08x zb %08x -> %d\n", k, r.tag, r.cmp, r.zwd, z, zb[p], zcmp(r.cmp, z, zb[p]));
                if (zcmp(r.cmp, z, zb[p])) { if (!r.zwd) zb[p] = z; tg[p] = r.tag; zf[p] = z; hit[p] = 1; } });
        }
        cmds.push_back({3, 0, 0, 0, 0, 0, {}});
        expect.push_back({false, false, tg, hit, zf}); npass++;
        if (!AUTOSORT) continue;
        // punch-through passes: the nearest layer first; a pixel whose alpha test passes takes the layer's depth and
        // leaves the later passes; another pass while a pixel failed and a layer is left
        std::vector<Rec> pts; int np = I(0, 2) ? I(0, nttris) : 0; if (skip || getenv("NOPT")) np = 0;
        for (int k = 0; k < np; k++) { Rec r; if (ta(rtri(true), r)) { r.tag = ((uint32_t)k * 7919u + 3) & 0xFFFFFF; pts.push_back(r); } }
        if (!pts.empty()) {
            std::vector<uint8_t> pv(1024, 0); std::vector<uint64_t> pk(1024, 0);
            for (int pass = 0;; pass++) {
                std::vector<uint8_t> cv(1024, 0); std::vector<uint64_t> ck(1024, 0); bool more = false, fail = false;
                cmds.push_back({1, 0, 0, 0, 0, pass == 0, {}, 1});
                for (auto &r : pts) {
                    cmds.push_back({2, 0, 0, 0, 0, 0, r}); ntri_total++;
                    if (!tsetup(r, tx, ty).empty) pairs++;
                    raster(r, tx, ty, [&](int p, uint32_t z) { frags++;
                        uint64_t key = ((uint64_t)z << 24) | r.tag;
                        bool dok = zcmp(r.cmp, z, zb[p]);
                        bool ltp = pass == 0 || (pv[p] && key < pk[p]);
                        bool bet = !cv[p] || key > ck[p];
                        if (dok && ltp) { if (!bet || cv[p]) more = true; if (bet) { cv[p] = 1; ck[p] = key; } }
                    });
                }
                cmds.push_back({3, 0, 0, 0, 0, 0, {}});
                cmds.push_back({4, 0, 0, 0, 0, 0, {}});
                std::vector<uint32_t> t2(1024), z2(1024); for (int p = 0; p < 1024; p++) { t2[p] = (uint32_t)(ck[p] & 0xFFFFFF); z2[p] = (uint32_t)(ck[p] >> 24); }
                PassRes e{false, more, t2, cv, z2}; e.pt = true;
                expect.push_back(e); npass++; nptpass++;
                for (int p = 0; p < 1024; p++) if (cv[p]) {
                    if (apass(t2[p], p)) { zb[p] = z2[p]; cv[p] = 0; ncommit++; } else fail = true;
                }
                pv = cv; pk = ck;
                maxpt = std::max(maxpt, pass + 1);
                if (!(more && fail)) break;
            }
        }
        // translucent passes
        std::vector<Rec> trs; int nt = I(0, nttris); if (skip) nt = 0;
        for (int k = 0; k < nt; k++) { Rec r; if (ta(rtri(true), r)) { r.tag = (uint32_t)k * 7919u & 0xFFFFFF; trs.push_back(r); } }
        if (trs.empty()) continue;
        std::vector<uint8_t> pv(1024, 0); std::vector<uint64_t> pk(1024, 0);
        for (int pass = 0;; pass++) {
            std::vector<uint8_t> cv(1024, 0); std::vector<uint64_t> ck(1024, 0); bool more = false;
            cmds.push_back({1, 0, 0, 0, 1, pass == 0, {}});
            for (auto &r : trs) {
                cmds.push_back({2, 0, 0, 0, 0, 0, r}); ntri_total++;
                if (!tsetup(r, tx, ty).empty) pairs++;
                raster(r, tx, ty, [&](int p, uint32_t z) { frags++;
                    uint64_t key = ((uint64_t)z << 24) | r.tag;
                    bool dok = zcmp(r.cmp, z, zb[p]);
                    bool gtp = pass == 0 || (pv[p] && key > pk[p]);
                    bool bet = !cv[p] || key < ck[p];
                    if (dok && gtp) { if (!bet || cv[p]) more = true; if (bet) { cv[p] = 1; ck[p] = key; } }
                });
            }
            cmds.push_back({3, 0, 0, 0, 0, 0, {}});
            std::vector<uint32_t> t2(1024), z2(1024); for (int p = 0; p < 1024; p++) { t2[p] = (uint32_t)(ck[p] & 0xFFFFFF); z2[p] = (uint32_t)(ck[p] >> 24); }
            expect.push_back({true, more, t2, cv, z2}); npass++;
            pv = cv; pk = ck;
            maxlayers = std::max(maxlayers, pass + 1);
            if (!more) break;
        }
    }

    // ---- drive: commands in, the TSP's reads out (in parallel with the next pass)
    struct Rd { int set; int addr; int pass; };
    std::deque<int> done_sets; std::deque<PassRes> done_exp;
    int cur_set = -1, cur_addr = 0, errors = 0, checked = 0, hold = 0; std::deque<std::pair<int,int>> rdq;   // (address, age)
    PassRes cur;
    std::deque<int> cmq;                        // punch-through pixels that passed the alpha test, on their way back
    int pt_read = 0, pt_waited = 0;             // punch-through passes read by the TSP; the waits (op 4) that are over
    long cycles = 0, busy_cycles = 0;
    m->cm_valid = 0;
    while ((!cmds.empty() || !done_sets.empty() || cur_set >= 0 || !rdq.empty() || !cmq.empty() || !m->idle) && cycles < 50000000) {
        // inputs for this cycle
        if (!cmds.empty() && cmds.front().op == 4) {
            m->in_valid = 0;
            if (pt_read > pt_waited && cmq.empty() && !m->cm_valid) { pt_waited++; cmds.pop_front(); }
        } else if (!cmds.empty() && (!lat || I(0, 7))) {
            Cmd &c = cmds.front();
            m->in_valid = 1; m->in_op = c.op; m->in_tx = c.tx; m->in_ty = c.ty; m->in_bgz = c.bgz & 0x7FFFFFFF;
            m->in_trans = c.trans; m->in_pt = c.pt; m->in_first = c.first;
            m->in_x0 = c.r.x[0] & 0xFFFFF; m->in_y0 = c.r.y[0] & 0xFFFFF; m->in_x1 = c.r.x[1] & 0xFFFFF;
            m->in_y1 = c.r.y[1] & 0xFFFFF; m->in_x2 = c.r.x[2] & 0xFFFFF; m->in_y2 = c.r.y[2] & 0xFFFFF;
            m->in_bias = c.r.bias[0] | c.r.bias[1] << 1 | c.r.bias[2] << 2; m->in_ze = c.r.ze; m->in_z0 = c.r.z0;
            m->in_dzx = c.r.dzx & 0x3FFFFFFFFull; m->in_dzy = c.r.dzy & 0x3FFFFFFFFull; m->in_tag = c.r.tag; m->in_cmp = c.r.cmp; m->in_zwd = c.r.zwd;
        } else m->in_valid = 0;
        // the alpha test's answers: a pixel a cycle at most
        m->cm_valid = 0;
        if (!cmq.empty() && (!lat || I(0, 3))) { m->cm_valid = 1; m->cm_pix = cmq.front(); cmq.pop_front(); }
        // TSP: read one address a cycle of the pass it holds
        m->tsp_release = 0;
        if (cur_set < 0 && !done_sets.empty()) {
            if (hold == 0) hold = lat ? I(1, 400) : 1;
            if (--hold == 0) { cur_set = done_sets.front(); done_sets.pop_front(); cur = done_exp.front(); done_exp.pop_front(); cur_addr = 0; }
        }
        bool issue = cur_set >= 0 && cur_addr < D;
        m->tsp_set = cur_set < 0 ? 0 : cur_set; m->tsp_addr = cur_addr;
        bool in_acc = m->in_valid && m->in_ready;
        m->eval();
        in_acc = m->in_valid && m->in_ready;
        // compare the data of the read issued two cycles ago
        if (!rdq.empty() && rdq.front().second == 2) {
            int a = rdq.front().first, y = a / (32 / L), sg = a % (32 / L);
            for (int i = 0; i < L; i++) {
                int p = y * 32 + sg * L + i;
                uint64_t tg = bits(m->tsp_tag, i * 24, 24); int h = (int)bits((uint64_t)m->tsp_hit, i, 1);
                uint64_t zz = bits(m->tsp_z, i * 31, 31);
                if (h != cur.hit[p] || (h && (tg != cur.tag[p] || zz != cur.z[p]))) {
                    if (errors < 10) printf("pass %d pixel %d: hit %d tag %06llx, expected hit %d tag %06x\n", checked, p, h, (unsigned long long)tg, cur.hit[p], cur.tag[p]);
                    errors++;
                }
                if (cur.pt && cur.hit[p] && apass(cur.tag[p], p)) cmq.push_back(p);
            }
            rdq.pop_front();
            if (a == D - 1) { m->tsp_release = 1; m->tsp_release_set = cur_set; cur_set = -1; checked++; pt_read += cur.pt; }
        }
        if (issue) { rdq.push_back({cur_addr, 0}); cur_addr++; }
        m->eval();
        bool was_busy = !m->idle;
        tick(); cycles++; if (was_busy) busy_cycles++;
        for (auto &q : rdq) q.second++;
        if (in_acc) cmds.pop_front();
        if (m->done_valid) {
            PassRes e = expect.front(); expect.pop_front();
            if (m->done_trans != e.trans || m->done_pt != e.pt || m->done_more != e.more) {
                printf("pass end: trans %d pt %d more %d, expected trans %d pt %d more %d\n", m->done_trans, m->done_pt, m->done_more, e.trans, e.pt, e.more); errors++;
            }
            done_sets.push_back(m->done_set); done_exp.push_back(e);
        }
    }
    printf("L=%d AUTOSORT=%d seed %d: %d tiles, %d passes (%d checked), %d triangles sent, up to %d layers, %ld cycles (%ld busy): %s (%d errors)\n",
           L, AUTOSORT, seed, ntiles, npass, checked, ntri_total, maxlayers, cycles, busy_cycles, errors ? "FAIL" : "PASS", errors);
    printf("  %d punch-through passes (up to %d a tile), %ld pixels passed the alpha test\n", nptpass, maxpt, ncommit);
    printf("  %ld triangle-tile pairs, %ld covered pixels: %.2f busy cycles a pair, %.2f pixels a pair\n", pairs, frags,
           (double)busy_cycles / std::max(1L, pairs), (double)frags / std::max(1L, pairs));
    delete m;
    return errors ? 1 : 0;
}
