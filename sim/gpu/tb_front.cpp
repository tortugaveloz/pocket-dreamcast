// tb_front.cpp : tsp_front against front_model.h. Random triangles (float vertices, 1/w, u v, colours; random TSP and
// texture words: every format, VQ, palettes, mipmaps, stride, clamp/flip, point/bilinear) turned into parameter records in
// video memory by the model's TA; pixels inside them (runs, so that parameters and texels are reused) with the exact 1/w
// as the ISP would give it, and background pixels; random memory latency.    +seed=N +n=N +edge=N (one triangle in N at the
// ends of U, V; 8)
#include "Vtsp_front.h"
#include "verilated.h"
#include <cstdio>
#include <cstring>
#include <deque>
#include <random>
#include "front_model.h"
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = 1, n = 20000, edge = 8;
    for (int i = 1; i < argc; i++) { sscanf(argv[i], "+seed=%d", &seed); sscanf(argv[i], "+n=%d", &n); sscanf(argv[i], "+edge=%d", &edge); }
    std::mt19937_64 rng(seed);
    auto I = [&](int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); };
    auto U = [&](double a, double b) { return std::uniform_real_distribution<double>(a, b)(rng); };
    const uint32_t MEM = 8u << 20;
    std::vector<uint8_t> mem(MEM);
    for (auto &b : mem) b = (uint8_t)rng();
    std::vector<uint32_t> pal(1024);
    for (auto &p : pal) p = (uint32_t)rng();
    int pf = I(0, 3), stride = I(1, 31); uint32_t bg = (uint32_t)rng(), bgtsp = (uint32_t)rng();
    // fog: any mantissa (now and then zero), exponents that put 1/w * density below, in and above the table
    fm::fogcfg.den = (I(0, 15) ? I(1, 255) : 0) << 8 | (I(-6, 18) & 0xFF);
    for (auto &e : fm::fogcfg.tab) e = (uint16_t)rng();
    // triangles and their records
    struct Tri { fm::FVert v[3]; fm::TRec r; uint32_t tag; };
    std::vector<Tri> tris;
    int ntri = I(10, 40);
    for (int t = 0; t < ntri; t++) {
        Tri T;
        double cx = U(0, 1250), cy = U(0, 1000), sz = std::pow(2.0, U(1, 8));
        double wb = std::pow(10.0, U(-3, 0.5));
        for (int i = 0; i < 3; i++) {
            T.v[i].x = std::max(0.0, std::min(1279.0, cx + U(-sz, sz))); T.v[i].y = std::max(0.0, std::min(1023.0, cy + U(-sz, sz)));
            T.v[i].w1 = wb * std::pow(2.0, U(-3, 3));
            T.v[i].u = U(-3, 3); T.v[i].v = U(-3, 3);
            T.v[i].base = (uint32_t)rng(); T.v[i].off = (uint32_t)rng();
        }
        if (I(0, 3) == 0) for (int i = 1; i < 3; i++) { T.v[i].base = T.v[0].base; T.v[i].off = T.v[0].off; }   // flat
        int mipm = I(0, 2) == 0, fmt = I(0, 6), vq = fmt <= 4 && I(0, 3) == 0, usz = I(0, 7), vsz = mipm ? usz : I(0, 7);
        int scan = !vq && fmt <= 4 && I(0, 3) == 0;
        if (scan) mipm = 0;
        uint32_t tsp = (uint32_t)rng() & ~0x3Fu;
        tsp |= usz << 3 | vsz;
        uint32_t tex = (uint32_t)I(0, (MEM - 0x80000) / 8) | (uint32_t)fmt << 27 | (uint32_t)vq << 30 | (uint32_t)mipm << 31;
        if (fmt >= 5) tex |= (uint32_t)I(0, 63) << 21;
        else tex |= (uint32_t)scan << 26 | (uint32_t)(scan && I(0, 1)) << 25;
        fm::ta_tsp(T.v, tsp, tex, I(0, 5) != 0, I(0, 1), T.r);
        T.r.shd = I(0, 1);
        if (I(1, edge) == 1) {
            // U, V at the ends of their 26 bits, mostly the negative one (the first weight saturated, the second zero): the
            // filter's half texel takes them below it
            T.r.C[0] = (1 << 26) - 1; T.r.A[0] = T.r.B[0] = 0; T.r.C[1] = T.r.A[1] = T.r.B[1] = 0; T.r.sp = 255;
            auto d = [&]() { int k = 1 << I(0, 17); return I(0, 3) ? I(0, 2 * k) : (1 << 17) + I(-k, k); };
            if (I(0, 3)) { T.r.U0 = -(1 << 24); T.r.dU1 = -(1 << 24) + d(); } else { T.r.U0 = (1 << 24) - 1; T.r.dU1 = (1 << 24) - 1 - d(); }
            if (I(0, 3)) { T.r.V0 = -(1 << 24); T.r.dV1 = -(1 << 24) + d(); } else { T.r.V0 = (1 << 24) - 1; T.r.dV1 = (1 << 24) - 1 - d(); }
        }
        T.tag = (uint32_t)I(0, (MEM / 32) - 4);
        uint64_t b[12]; fm::pack(T.r, b);
        for (int i = 0; i < 12; i++) for (int k = 0; k < 8; k++) mem[T.tag * 32 + i * 8 + k] = (uint8_t)(b[i] >> (8 * k));
        tris.push_back(T);
    }
    // records may overlap each other or textures: the last write wins; re-read every record from memory for the model
    for (auto &T : tris) {
        uint64_t b[12]; fm::pack(T.r, b);
        bool same = true;
        for (int i = 0; i < 12; i++) for (int k = 0; k < 8; k++) if (mem[T.tag * 32 + i * 8 + k] != (uint8_t)(b[i] >> (8 * k))) same = false;
        if (!same) { T.tag = 0xFFFFFFFF; }
    }
    tris.erase(std::remove_if(tris.begin(), tris.end(), [](const Tri &t) { return t.tag == 0xFFFFFFFF; }), tris.end());
    // pixels
    struct Px { int X, Y, bg, buf, shd; uint32_t z, tag; int tri; };
    std::vector<Px> px;
    while ((int)px.size() < n) {
        int t = I(0, (int)tris.size() - 1), run = I(1, 40); const Tri &T = tris[t];
        double a = U(0, 1), bb = U(0, 1); if (a + bb > 1) { a = 1 - a; bb = 1 - bb; }
        double x = T.v[0].x + a * (T.v[1].x - T.v[0].x) + bb * (T.v[2].x - T.v[0].x);
        double y = T.v[0].y + a * (T.v[1].y - T.v[0].y) + bb * (T.v[2].y - T.v[0].y);
        for (int k = 0; k < run && (int)px.size() < n; k++) {
            Px p; p.X = std::max(0, std::min(1279, (int)x + k)); p.Y = std::max(0, std::min(1023, (int)y));
            p.bg = I(0, 15) == 0; p.buf = I(0, 1); p.shd = I(0, 1); p.tri = t; p.tag = T.tag;
            // 1/w at the pixel's centre (the plane through the three vertices' 1/w)
            double x0 = T.v[0].x, y0 = T.v[0].y, x1 = T.v[1].x, y1 = T.v[1].y, x2 = T.v[2].x, y2 = T.v[2].y, cx = p.X + 0.5, cy = p.Y + 0.5;
            double D = (x1 - x0) * (y2 - y0) - (y1 - y0) * (x2 - x0);
            double l1 = ((cx - x0) * (y2 - y0) - (cy - y0) * (x2 - x0)) / D, l2 = ((x1 - x0) * (cy - y0) - (y1 - y0) * (cx - x0)) / D;
            double W = (1 - l1 - l2) * T.v[0].w1 + l1 * T.v[1].w1 + l2 * T.v[2].w1;
            if (!(W >= 1e-6)) W = 1e-6;         // also a triangle of no area (D = 0): the ISP never sends a NaN
            float wf = (float)W; uint32_t zb; memcpy(&zb, &wf, 4); p.z = zb & 0x7FFFFFFF;
            px.push_back(p);
        }
    }
    Vtsp_front *m = new Vtsp_front;
    auto tick = [&]() { m->clk = 0; m->eval(); main_time++; m->clk = 1; m->eval(); main_time++; };
    m->rst = 1; m->in_valid = 0; m->pal_we = 0; m->pal_re = 0; m->vm_ready = 0; m->vm_valid = 0; m->inval = 0;
    m->pal_fmt = pf; m->stride = stride; m->bg_col = bg; m->fog_we = 0;
    {   // FOG_DENSITY as gpu_top hands it over: the mantissa's leading one at bit 7
        int fm_ = (fm::fogcfg.den >> 8) & 0xFF, fe_ = (int8_t)(fm::fogcfg.den & 0xFF);
        if (fm_) while (!(fm_ & 0x80)) { fm_ <<= 1; fe_--; }
        m->fog_m = fm_; m->fog_e = fe_ & 0x1FF;
    }
    m->bg_bl = (bgtsp >> 20 & 1) << 6 | bgtsp >> 26;
    tick(); tick(); m->rst = 0;
    for (int i = 0; i < 1024; i++) { m->pal_we = 1; m->pal_a = i; m->pal_wd = pal[i]; tick(); }
    m->pal_we = 0;
    for (int i = 0; i < 128; i++) { m->fog_we = 1; m->fog_wa = i; m->fog_wd = fm::fogcfg.tab[i]; tick(); }
    m->fog_we = 0; m->inval = 1; tick(); m->inval = 0;
    struct R { uint32_t addr; int beats, wait, sent; bool on; } rq{0, 0, 0, 0, false};
    long reqs = 0, errs = 0, cyc = 0, outn = 0, fields = 0;
    size_t pi = 0, got = 0;
    while (got < px.size() && cyc < 2000L * n + 100000) {
        bool push = pi < px.size() && I(0, 9) != 0;
        m->in_valid = push;
        if (push) {
            const Px &p = px[pi];
            m->in_tag = p.tag; m->in_z = p.z; m->in_pix = (p.Y & 31) << 5 | (p.X & 31); m->in_tx = p.X >> 5; m->in_ty = p.Y >> 5;
            m->in_buf = p.buf; m->in_bg = p.bg; m->in_shd = p.shd;
        }
        m->vm_ready = I(0, 1); m->vm_valid = 0; m->vm_last = 0;
        if (rq.on && rq.wait == 0 && I(0, 3)) {
            m->vm_valid = 1; uint64_t d = 0; uint32_t ba = rq.addr * 8 + rq.sent * 8;
            for (int b = 0; b < 8; b++) d |= (uint64_t)mem[(ba + b) & (MEM - 1)] << (8 * b);
            m->vm_data = d; m->vm_last = rq.sent == rq.beats - 1;
        }
        m->eval();
        bool acc = push && m->in_ready;
        if (!rq.on && m->vm_req && m->vm_ready) { rq.on = true; rq.addr = m->vm_addr; rq.beats = m->vm_burst ? (m->vm_v32 && (m->vm_addr & 1) ? 12 : 4) : 1; if (m->vm_burst && m->vm_v32) rq.addr &= ~1u;   /* bit 3 set: the 12-beat read (dc_vmem) */ rq.wait = I(0, 3) ? I(3, 20) : I(0, 2); rq.sent = 0; reqs++; }
        bool beat = m->vm_valid;
        if (m->out_valid) {
            const Px &p = px[got];
            fm::Out e = p.bg ? fm::front_bg(bg, bgtsp) : fm::front(tris[p.tri].r, p.X, p.Y, p.z, mem, pal, pf, stride);
            int pix = (p.Y & 31) << 5 | (p.X & 31);
            bool bad = m->out_pix != pix || m->out_buf != p.buf || m->out_base != e.base || m->out_tex != e.tex ||
                       m->out_offs != e.offs || m->out_fog != e.fog || m->out_sf != e.sf || m->out_df != e.df ||
                       m->out_shd != (p.shd && e.shd && !p.bg);
            if (!p.bg) {
                bad |= m->out_off != e.off || m->out_inst != e.inst || m->out_ita != e.ita || m->out_ua != e.ua;
                if (e.fog) bad |= m->out_fogf != e.fogf || m->out_fogv != e.fogv;
                if (e.tex) {
                    bad |= m->out_fu != e.fu || m->out_fv != e.fv;
                    for (int k = 0; k < 4; k++) bad |= m->out_t[k] != e.t[k];
                }
            } else bad |= m->out_ua != e.ua;
            if (bad) {
                if (errs < 6) {
                    printf("pixel %zu (tri %d bg %d X %d Y %d z %08x): base %08x/%08x off %08x/%08x fu %d/%d fv %d/%d t0 %08x/%08x t3 %08x/%08x flags %d%d%d%d %d%d%d/%d%d%d%d %d%d%d\n",
                           got, p.tri, p.bg, p.X, p.Y, p.z, m->out_base, e.base, m->out_off, e.off, m->out_fu, e.fu, m->out_fv, e.fv,
                           m->out_t[0], e.t[0], m->out_t[3], e.t[3], m->out_tex, m->out_offs, m->out_fog, m->out_ua, m->out_inst, m->out_sf, m->out_df,
                           e.tex, e.offs, e.fog, e.ua, e.inst, e.sf, e.df);
                }
                errs++;
            }
            got++; outn++;
        }
        tick(); cyc++;
        if (acc) pi++;
        if (beat) { rq.sent++; if (rq.sent == rq.beats) rq.on = false; }
        else if (rq.on && rq.wait > 0) rq.wait--;
    }
    bool ok = errs == 0 && got == px.size();
    printf("table fog: %ld pixels below the table, %ld in it, %ld above\n", fm::fogstat[0], fm::fogstat[1], fm::fogstat[2]);
    printf("tsp_front seed %d: %zu pixels of %zu triangles, %ld cycles (%.2f pixels/clk), %ld memory reads: %s (%ld errors)\n",
           seed, got, tris.size(), cyc, (double)got / cyc, reqs, ok ? "PASS" : "FAIL", errs);
    delete m;
    return ok ? 0 : 1;
}
