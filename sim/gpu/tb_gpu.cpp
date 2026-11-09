// tb_gpu.cpp : gpu_top end to end. Registers, interim ISP commands through the TA port, the ISP, the TSP front end
// (parameter records and textures read from a model of video memory with random latency), the TSP back end and the
// write-back, against the C++ models (isp_model.h, front_model.h, tsp_model.h). The testbench plays the TA: every
// triangle's ISP command and its TSP record come from the same float triangle (random u, v, colours, TSP and texture
// words).    Vgpu_top +seed=N +tiles=N
#include "Vgpu_top.h"
#include "verilated.h"
#include <cstdio>
#include <deque>
#include <map>
#include <random>
#ifndef LANES
#define LANES 4
#endif
#include "isp_model.h"
#include "tsp_model.h"
#include "front_model.h"
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }

struct Cmd { std::vector<uint64_t> beats; };
static void put(std::vector<uint64_t> &w, int lo, int n, uint64_t v) {
    for (int b = 0; b < n; b++) if ((v >> b) & 1) w[(lo + b) >> 6] |= 1ull << ((lo + b) & 63);
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = 1, ntiles = 12, walker = 0;
    for (int i = 1; i < argc; i++) { sscanf(argv[i], "+seed=%d", &seed); sscanf(argv[i], "+tiles=%d", &ntiles); sscanf(argv[i], "+walker=%d", &walker); }
    // +walker=1: the testbench writes ISP records, object lists and the region array to video memory and starts the
    // render with STARTRENDER (the object-list walker); else it sends interim ISP commands on the TA port
    std::mt19937_64 rng(seed);
    auto U = [&](double a, double b) { return std::uniform_real_distribution<double>(a, b)(rng); };
    auto I = [&](int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); };
    Vgpu_top *m = new Vgpu_top;
    std::vector<uint8_t> vram(8 << 20, 0), expect(8 << 20, 0);
    for (auto &b : vram) b = (uint8_t)rng();
    std::vector<uint32_t> pal(1024);
    for (auto &p : pal) p = (uint32_t)rng();
    int pf = I(0, 3), txstride = I(1, 31);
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
    uint32_t fogc = (uint32_t)rng() & 0xFFFFFF;
    int aref = I(0, 255);
    wreg(0x0B0, fogc); wreg(0x11C, aref); wreg(0x0E4, txstride); wreg(0x108, pf);
    for (int i = 0; i < 1024; i++) wreg(0x1000 + 4 * i, pal[i]);
    auto mkpx = [&](const fm::Out &o, int p) {
        Px x{};
        for (int k = 0; k < 4; k++) x.t[k] = o.t[k];
        x.fu = o.fu; x.fv = o.fv; x.base = o.base; x.off = o.off; x.fogf = o.fogf; x.tex = o.tex; x.inst = o.inst;
        x.ita = o.ita; x.ua = o.ua; x.offs = o.offs; x.fog = o.fog; x.sf = o.sf; x.df = o.df; x.at = 0; x.pix = p;
        return x;
    };
    // the TSP side of a triangle: its record (tag = address / 32), the float triangle it came from
    std::vector<fm::TRec> recs(1 << 15);
    int next_tag = 1, nrec = 0, next_blk = 1;
    auto mkrec = [&](const FTri &f) {
        fm::FVert v[3];
        for (int i = 0; i < 3; i++) {
            v[i].x = f.x[i]; v[i].y = f.y[i]; v[i].w1 = f.z[i]; v[i].u = U(-2, 2); v[i].v = U(-2, 2);
            v[i].base = (uint32_t)rng(); v[i].off = (uint32_t)rng();
        }
        if (I(0, 3) == 0) for (int i = 1; i < 3; i++) { v[i].base = v[0].base; v[i].off = v[0].off; }
        int mipm = I(0, 2) == 0, fmt = I(0, 6), vq = fmt <= 4 && I(0, 3) == 0, usz = I(0, 7), vsz = mipm ? usz : I(0, 7);
        int scan = !vq && fmt <= 4 && I(0, 3) == 0;
        if (scan) mipm = 0;
        uint32_t tsp = ((uint32_t)rng() & ~0x3Fu) | usz << 3 | vsz;
        uint32_t tex = (uint32_t)((0x400000 + 8 * I(0, 0x100000 / 8)) / 8) | (uint32_t)fmt << 27 | (uint32_t)vq << 30 | (uint32_t)mipm << 31;
        if (fmt >= 5) tex |= (uint32_t)I(0, 63) << 21; else tex |= (uint32_t)scan << 26 | (uint32_t)(scan && I(0, 1)) << 25;
        int tag = next_tag; next_tag += 3 + I(0, 2); nrec++;         // a record is 96 bytes: three tags
        if (walker) { tag = next_blk * 4 + 1; next_blk++; }         // a 128-byte block: ISP record, then the TSP record
        fm::ta_tsp(v, tsp, tex, getenv("NOTEX") ? 0 : I(0, 5) != 0, I(0, 1), recs[tag]);
        uint64_t b[12]; fm::pack(recs[tag], b);
        for (int i = 0; i < 12; i++) for (int k = 0; k < 8; k++) vram[tag * 32 + i * 8 + k] = (uint8_t)(b[i] >> (8 * k));
        return (uint32_t)tag;
    };
    std::vector<uint32_t> cbm[2] = {std::vector<uint32_t>(1024, 0), std::vector<uint32_t>(1024, 0)};
    if (rreg(0x060) != sof) { printf("RENDER_ADDR reads %08x\n", rreg(0x060)); errors++; }
    if (rreg(0x1000 + 4 * 7) != pal[7]) { printf("palette entry 7 reads %08x\n", rreg(0x1000 + 4 * 7)); errors++; }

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
    struct TW { int tx, ty; std::vector<uint32_t> o, t; };
    std::vector<TW> tiles_w;
    // ISP record (private, 32 bytes at the block): the interim command's fields from x0 to dzy, compare mode, z-write
    auto isp_rec = [&](const Rec &r) {
        std::vector<uint64_t> w(4, 0);
        for (int i = 0; i < 3; i++) { put(w, 40 * i, 20, r.x[i] & 0xFFFFF); put(w, 40 * i + 20, 20, r.y[i] & 0xFFFFF); }
        put(w, 120, 3, r.bias[0] | r.bias[1] << 1 | r.bias[2] << 2); put(w, 123, 8, r.ze); put(w, 131, 32, r.z0);
        put(w, 163, 34, r.dzx & 0x3FFFFFFFFull); put(w, 197, 34, r.dzy & 0x3FFFFFFFFull); put(w, 231, 3, r.cmp); put(w, 234, 1, r.zwd);
        uint32_t a = (r.tag - 1) / 4 * 128;
        for (int b = 0; b < 32; b++) vram[a + b] = (uint8_t)(w[b / 8] >> (8 * (b % 8)));
    };
    std::vector<std::pair<uint32_t, uint8_t>> fb_bytes;
    struct PI { int tile, pix, tag; uint32_t col; };
    std::map<uint32_t, PI> pinfo;
    for (int t = 0; t < ntiles; t++) {
        int tx = I(0, 19), ty = I(0, 14);
        std::vector<uint32_t> olist, tlist;
        double ox = tx * 32, oy = ty * 32;
        auto rtri = [&](bool trans) {
            FTri f; double sz = std::pow(2.0, U(0, I(0, 9) < 7 ? 5 : 9)), cx = ox + U(-8, 40), cy = oy + U(-8, 40);
            for (int i = 0; i < 3; i++) { f.x[i] = cx + U(-sz, sz); f.y[i] = cy + U(-sz, sz); f.z[i] = std::pow(10.0, U(-3, 0.3)); }
            f.cmp = I(0, 4) ? 6 : I(0, 7); f.zwd = I(0, 7) == 0;
            f.tag = mkrec(f);
            return f;
        };
        mk(0, 0, 0, tx, ty, 0, 0, nullptr);
        std::vector<uint32_t> zb(1024, bgz), tg(1024, 0), zf(1024, 0); std::vector<uint8_t> hit(1024, 0);
        mk(1, 0, 0, tx, ty, 0, 0, nullptr);
        int n = I(0, 30);
        for (int k = 0; k < n; k++) {
            Rec r; if (!ta(rtri(false), r)) continue;
            if (walker) { isp_rec(r); olist.push_back((r.tag - 1) / 4); }
            mk(2, 0, 0, tx, ty, 0, 0, &r);
            raster(r, tx, ty, [&](int p, uint32_t z) { if (zcmp(r.cmp, z, zb[p])) { if (!r.zwd) zb[p] = z; tg[p] = r.tag; zf[p] = z; hit[p] = 1; } });
        }
        std::vector<Rec> trs; int nt = I(0, 12); if (getenv("NOTRANS")) nt = 0;
        for (int k = 0; k < nt; k++) { Rec r; if (ta(rtri(true), r)) { trs.push_back(r); if (walker) { isp_rec(r); tlist.push_back((r.tag - 1) / 4); } } }
        bool last_tile = t == ntiles - 1;
        // colour buffer of the tile: opaque pass
        std::vector<uint32_t> &cb = cbm[t & 1];
        auto tsp_out = [&](int p, uint32_t tag, uint32_t z) {
            return fm::front(recs[tag], tx * 32 + p % 32, ty * 32 + p / 32, z, vram, pal, pf, txstride);
        };
        for (int p = 0; p < 1024; p++) {
            Px x = mkpx(hit[p] ? tsp_out(p, tg[p], zf[p]) : fm::front_bg(bgcol), p); bool pass;
            if (getenv("DBGT") && t == atoi(getenv("DBGT")) && p == atoi(getenv("DBGP")))
                printf("EXP tile %d pix %d tag %d base %08x off %08x tex %d inst %d ita %d ua %d offs %d fog %d sf %d df %d fogf %02x fu %d fv %d t %08x %08x %08x %08x dst %08x\n",
                       t, p, hit[p] ? (int)tg[p] : -1, x.base, x.off, x.tex, x.inst, x.ita, x.ua, x.offs, x.fog, x.sf, x.df, x.fogf, x.fu, x.fv, x.t[0], x.t[1], x.t[2], x.t[3], cb[p]);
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
                    Px x = mkpx(tsp_out(p, (uint32_t)(ck[p] & 0xFFFFFF), (uint32_t)(ck[p] >> 24)), p); bool ps;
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
            for (int b = 0; b < bpp; b++) fb_bytes.push_back({a + b, (uint8_t)((v >> (8 * b)) & 0xFF)});
            pinfo[a] = {t, p, hit[p] ? (int)tg[p] : -1, cb[p]};
        }
        nrender += last_tile;
        if (walker) tiles_w.push_back({tx, ty, olist, tlist});
    }
    if (walker) {
        // object lists at 0x300000 (blocks of eight entries, links, a random start inside the first block), region array
        uint32_t lp = 0x300000, ra = 0x0F0000 + 4 * I(0, 15);
        int type2 = I(0, 1);
        auto w32 = [&](uint32_t a, uint32_t v) { for (int b = 0; b < 4; b++) vram[a + b] = (uint8_t)(v >> (8 * b)); };
        // a list in blocks of 64 bytes: entries from a random word of the block, a link to a new block when the block
        // is full or at random
        auto mklist = [&](const std::vector<uint32_t> &l) {
            if (l.empty()) return 0x80000000u;
            uint32_t start = lp + 4 * I(0, 7), a = start, end = lp + 64; lp += 64;
            for (size_t i = 0; i < l.size(); i++) {
                if (a + 8 > end || I(0, 5) == 0) { uint32_t nb = lp + 4 * I(0, 7); w32(a, 0x80000000u | nb); a = nb; end = lp + 64; lp += 64; }
                w32(a, l[i]); a += 4;
            }
            w32(a, 0xC0000000u);
            return start;
        };
        uint32_t base = ra;
        for (size_t t = 0; t < tiles_w.size(); t++) {
            const TW &w = tiles_w[t];
            w32(ra, (uint32_t)w.ty << 8 | (uint32_t)w.tx << 2 | (t + 1 == tiles_w.size() ? 0x80000000u : 0));
            w32(ra + 4, mklist(w.o)); w32(ra + 8, 0x80000000u); w32(ra + 12, mklist(w.t)); w32(ra + 16, 0x80000000u);
            if (type2) w32(ra + 20, 0x80000000u);
            ra += type2 ? 24 : 20;
        }
        if (getenv("DUMPCMD")) for (auto &c : cmds) {
            std::vector<uint64_t> b = c.beats; b.resize(6, 0);
            auto g = [&](int lo, int n) { uint64_t v = 0; for (int i = 0; i < n; i++) v |= ((b[(lo + i) >> 6] >> ((lo + i) & 63)) & 1ull) << i; return v; };
            int op = (int)g(0, 2);
            printf("CMD op %d tx %d ty %d", op, (int)g(4, 6), (int)g(10, 5));
            if (op == 1) printf(" tr %d fi %d", (int)g(15, 1), (int)g(16, 1));
            if (op == 3) printf(" tl %d fl %d", (int)g(2, 1), (int)g(3, 1));
            if (op == 2) printf(" tag %d x0 %05llx dzy %09llx cmp %d zwd %d", (int)g(279, 24), (unsigned long long)g(48, 20), (unsigned long long)g(245, 34), (int)g(303, 3), (int)g(306, 1));
            printf("\n");
        }
        cmds.clear();
        wreg(0x02C, base); wreg(0x07C, type2 ? 0x0027df77u : 0); wreg(0x014, 0xFFFFFFFFu);
    }
    // run: commands in (with a junk burst on the polygon area now and then), video memory writes taken at random
    expect = vram;                              // records, textures; the frame buffer is written below
    for (int t = 0; t < (int)fb_bytes.size(); t++) expect[fb_bytes[t].first] = fb_bytes[t].second;
    struct RQ { uint32_t addr; int beats, wait, sent; bool on; } rq{0, 0, 0, 0, false};
    long reads = 0;
    long cyc = 0; int beat = 0, irqs = 0, vbl = 0;
    while (cyc < 20000000) {
        bool busy_in = !cmds.empty();
        if (busy_in) {
            Cmd &c = cmds.front();
            m->ta_valid = I(0, 7) != 0; m->ta_area = 3; m->ta_data = c.beats[beat]; m->ta_last = beat == (int)c.beats.size() - 1;
        } else m->ta_valid = 0;
        m->vm_wr_ready = I(0, 3) != 0;
        m->vm_rd_ready = I(0, 1); m->vm_rd_valid = 0; m->vm_rd_last = 0;
        if (rq.on && rq.wait == 0 && I(0, 3)) {
            m->vm_rd_valid = 1; uint64_t d = 0; uint32_t ba = rq.addr * 8 + rq.sent * 8;
            for (int b = 0; b < 8; b++) d |= (uint64_t)vram[(ba + b) & 0x7FFFFF] << (8 * b);
            m->vm_rd_data = d; m->vm_rd_last = rq.sent == rq.beats - 1;
        }
        m->eval();
        if (!rq.on && m->vm_rd_req && m->vm_rd_ready) { rq.on = true; rq.addr = m->vm_rd_addr; rq.beats = m->vm_rd_burst ? 4 : 1; rq.wait = I(0, 3) ? I(3, 20) : I(0, 2); rq.sent = 0; reads++; }
        bool rbeat = m->vm_rd_valid;
        bool tacc = m->ta_valid && m->ta_ready;
        if (m->vm_wr_req && m->vm_wr_ready) {
            uint32_t a = (uint32_t)m->vm_wr_addr << 3;
            for (int b = 0; b < 8; b++) if ((m->vm_wr_be >> b) & 1) vram[a + b] = (m->vm_wr_data >> (8 * b)) & 0xFF;
        }
        tick(); cyc++;
        if (rbeat) { rq.sent++; if (rq.sent == rq.beats) rq.on = false; } else if (rq.on && rq.wait > 0) rq.wait--;
        if (m->irq_render_done) irqs++;
        if (m->irq_vblank_in) vbl++;
        if (tacc) { if (m->ta_last) { cmds.pop_front(); beat = 0; } else beat++; }
        if (cmds.empty() && irqs == nrender) { for (int k = 0; k < 2000; k++) tick(); break; }
    }
    long bad = 0;
    for (size_t a = 0; a < vram.size(); a++) if (vram[a] != expect[a]) {
        if (bad < 8) {
            auto it = pinfo.upper_bound((uint32_t)a); if (it != pinfo.begin()) --it;
            printf("byte %06zx: %02x, expected %02x (tile %d pixel %d opaque tag %d", a, vram[a], expect[a], it->second.tile, it->second.pix, it->second.tag);
            if (it->second.tag >= 0) { const fm::TRec &r = recs[it->second.tag]; printf(" tsp %08x tex %08x texon %d offs %d", r.tsp, r.tex, r.texon, r.offon); }
            printf(")\n");
        }
        bad++;
    }
    if (bad) errors++;
    printf("gpu_top seed %d: mode %d dither %d, %d tiles, %d triangles, %ld cycles, %ld memory reads, %d render-done, %d vblank-in: %s (%ld bytes differ)\n",
           seed, mode, dither, ntiles, nrec, cyc, reads, irqs, vbl, errors ? "FAIL" : "PASS", bad);
    delete m;
    return errors ? 1 : 0;
}
