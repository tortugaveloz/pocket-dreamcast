// ta_model.h : the tile accelerator's specification (rtl/gpu/gpu_ta.sv, docs/gpu.md 5f). Integer arithmetic exactly as
// the RTL's sequential datapath does it; tb_ta.cpp checks this model against ideal (double) arithmetic.
// Needs isp_model.h (Rec) and front_model.h (fm::TRec, fm::pack) included first.
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>
#include <algorithm>

namespace tam {
typedef int64_t i64;
static i64 sx(i64 v, int b) { return (v << (64 - b)) >> (64 - b); }
// ---- the datapath's three post-operations on a signed value of up to 56 bits
// right shift with rounding half up (floor(v / 2^sh + 1/2)), sh 0..63
static i64 rsh(i64 v, int sh) { if (sh > 63) sh = 63; return sh == 0 ? v : (((v >> (sh - 1)) + 1) >> 1); }
// to fixed, saturated to n bits signed; a negative shift count saturates by the sign
static i64 fixsat(i64 v, int sh, int n) {
    i64 hi = (1ll << (n - 1)) - 1, lo = -(1ll << (n - 1));
    if (sh < 0) return v == 0 ? 0 : v > 0 ? hi : lo;
    i64 r = rsh(v, sh); return r > hi ? hi : r < lo ? lo : r;
}
// to fixed, modulo 2^n; a negative shift count gives 0
static i64 fixwrap(i64 v, int sh, int n) { return sh < 0 ? 0 : sx(rsh(v, sh), n); }
// normalise: v ~ m * 2^e with m of 27 bits signed, |m| in [2^25, 2^26] (floor)
static void norm(i64 v, i64 &m, int &e) {
    if (v == 0) { m = 0; e = 0; return; }
    v = sx(v, 56); int c = 0;
    while (c < 55 && (((v >> 55) & 1) == ((v >> (54 - c)) & 1))) c++;
    m = sx(v << c, 56) >> 29; e = 29 - c;
}
// float (IEEE single) * 2^s -> fixed: floor(x * 2^s + 1/2); denormals are 0
static i64 f2v(uint32_t f) { i64 m = ((f >> 23) & 0xFF) ? ((f & 0x7FFFFF) | 0x800000) : 0; return (f >> 31) ? -m : m; }
static int f2sh(uint32_t f, int s) { return 150 - s - (int)((f >> 23) & 0xFF); }
static i64 f2i_sat(uint32_t f, int s, int n) { return fixsat(f2v(f), f2sh(f, s), n); }
static i64 f2i_wrap(uint32_t f, int s, int n) { return fixwrap(f2v(f), f2sh(f, s), n); }
static int col8(uint32_t f) { i64 v = f2i_sat(f, 8, 12); return v < 0 ? 0 : v > 255 ? 255 : (int)v; }   // unconfirmed rounding
static int int9(uint32_t f) { i64 v = f2i_sat(f, 8, 12); return v < 0 ? 0 : v > 256 ? 256 : (int)v; }
static int log16(i64 g) {                       // 16 log2 |g|, the mantissa's log taken as linear; 0 -> -2048
    if (g < 0) g = ~g;                          // the normaliser's view of a negative value
    if (g == 0) return -2048;
    int p = 63; while (!((g >> p) & 1)) p--;
    return 16 * p + (int)(((p >= 4) ? (g >> (p - 4)) : (g << (4 - p))) & 15);
}

struct Vtx { int32_t x, y; uint32_t zf; int32_t u, v; uint32_t base, off; bool bad = false; };   // bad: a coordinate that is not a number or huge (x, y exponent >= 211, z >= 252)
static bool badxy(uint32_t f) { return ((f >> 23) & 0xFF) >= 211; }
static bool badz(uint32_t f) { return ((f >> 23) & 0xFF) >= 252; }   // x, y 20 bits (1/16 pixel); u, v 25 bits
struct Setup { bool keep; bool sw; Rec isp; fm::TRec tsp; int tx0, tx1, ty0, ty1; };

// culling (ISP word 28:27: 0 none, 1 small, 2 and 3 by orientation) -- unconfirmed senses, isolated here.
// d: the determinant as submitted; par: odd triangle of a strip. "Small" culling (FPU_CULL_VAL) is not done: it only
// spares work on triangles that almost never cover a pixel centre.
static bool culled(int mode, i64 d, int par) {
    bool neg = (d < 0) != (par != 0);
    return mode == 2 ? neg : mode == 3 ? !neg : false;
}

// one triangle: v[0..2] in role order (v[0] the oldest vertex). zb3: >= 0 gives role 2's block-fixed depth directly
// (a sprite's fourth corner); ezf: >= 0 forces the block exponent (the sprite's)
// um, vm: the mask that brings U0, V0 into the texture's period (wrap, flip), -1 when clamped
static void setup(const Vtx vin[3], int par, int cullmode, i64 zb3, int ezf, int32_t um, int32_t vm, Setup &s, bool nolog = false) {
    Vtx v[3] = {vin[0], vin[1], vin[2]};
    s.keep = false;
    if (v[0].bad || v[1].bad || v[2].bad) return;     // the TA drops the triangles of a vertex that is not a number (gpu_ta.sv, vbad)
    i64 d = (i64)(v[1].x - v[0].x) * (v[2].y - v[0].y) - (i64)(v[1].y - v[0].y) * (v[2].x - v[0].x);
    if (d == 0 || culled(cullmode, d, par)) return;
    s.sw = d < 0;
    // block-fixed 1/w: 26 bits on the largest exponent
    int e[3], ez = 0; i64 Z[3];
    for (int k = 0; k < 3; k++) { e[k] = (v[k].zf >> 31) ? 0 : (v[k].zf >> 23) & 0xFF; if (!(k == 2 && zb3 >= 0)) ez = std::max(ez, e[k]); }
    if (ezf >= 0) ez = ezf;
    for (int k = 0; k < 3; k++) Z[k] = e[k] ? fixsat((i64)((v[k].zf & 0x7FFFFF) | 0x800000) << 2, ez - e[k], 28) : 0;
    if (zb3 >= 0) Z[2] = zb3;
    int e0 = e[0]; uint32_t m0 = v[0].zf & 0x7FFFFF;
    int ee1 = e[1], ee2 = e[2]; uint32_t mm1 = v[1].zf & 0x7FFFFF, mm2 = v[2].zf & 0x7FFFFF;
    if (s.sw) { std::swap(v[1], v[2]); std::swap(Z[1], Z[2]); d = -d; std::swap(ee1, ee2); std::swap(mm1, mm2); }
    i64 dx1 = v[1].x - v[0].x, dy1 = v[1].y - v[0].y, dx2 = v[2].x - v[0].x, dy2 = v[2].y - v[0].y;
    Rec &r = s.isp;
    for (int k = 0; k < 3; k++) {
        r.x[k] = v[k].x; r.y[k] = v[k].y;
        i64 a = v[k].y - v[(k + 1) % 3].y, b = v[(k + 1) % 3].x - v[k].x;
        r.bias[k] = ((a > 0) || (a == 0 && b > 0)) ? 0 : 1;
    }
    i64 dm, rr; int ed; norm(d, dm, ed); rr = ((1ll << 51) - 1) / dm;
    int xr = std::max(0, std::min(2047, v[0].x >> 4)), yr = std::max(0, std::min(2047, v[0].y >> 4));
    i64 cxd = 16 * xr + 8 - v[0].x, cyd = 16 * yr + 8 - v[0].y;
    i64 nm[4]; int en[4];
    norm(cxd * dy2 - cyd * dx2, nm[0], en[0]); norm(cyd * dx1 - cxd * dy1, nm[1], en[1]);
    i64 dZ1 = Z[1] - Z[0], dZ2 = Z[2] - Z[0];
    norm(dZ1 * dy2 - dZ2 * dy1, nm[2], en[2]); norm(dZ2 * dx1 - dZ1 * dx2, nm[3], en[3]);
    i64 qm[2]; int eq[2];
    norm(Z[1] * rr, qm[0], eq[0]); norm(Z[2] * rr, qm[1], eq[1]);
    r.ze = ez; r.z0 = (uint32_t)(Z[0] << 6);
    r.dzx = fixsat(nm[2] * rr, 41 + ed - en[2], 34); r.dzy = fixsat(nm[3] * rr, 41 + ed - en[3], 34);
    fm::TRec &t = s.tsp;
    t.xr = xr; t.yr = yr; t.sp = std::max(ez - 151, -128);
    t.A[0] = fixsat(dy2 * qm[0], 48 + ed - eq[0], 27);  t.B[0] = fixsat(-dx2 * qm[0], 48 + ed - eq[0], 27);
    t.A[1] = fixsat(-dy1 * qm[1], 48 + ed - eq[1], 27); t.B[1] = fixsat(dx1 * qm[1], 48 + ed - eq[1], 27);
    for (int k = 0; k < 2; k++) t.C[k] = fixwrap(nm[k] * qm[k], 52 + ed - en[k] - eq[k], 27);
    t.U0 = um < 0 ? v[0].u : (v[0].u & um); t.V0 = vm < 0 ? v[0].v : (v[0].v & vm);
    t.dU1 = sx(v[1].u - v[0].u, 25); t.dU2 = sx(v[2].u - v[0].u, 25);
    t.dV1 = sx(v[1].v - v[0].v, 25); t.dV2 = sx(v[2].v - v[0].v, 25);
    // the level constant: the largest of the four partial derivatives at each of the three vertices (at vertex 0: A dU1 + A' dU2; at vertex i the same less
    // Q dU_i, Q the gradient of 1/w in the scale of A and B), K = the smallest of the vertices' constants (gpu_ta.sv, docs/sa2-ground.md)
    i64 qx = fixsat(nm[2] * rr, 48 + ed - en[2], 27), qy = fixsat(nm[3] * rr, 48 + ed - en[3], 27);
    auto lmv = [&](i64 ga, i64 gb, i64 gc, i64 gd, i64 q_x, i64 q_y, i64 d_u, i64 d_v) {     // the four logs at one vertex
        return std::max({log16(ga - q_x * d_u), log16(gb - q_y * d_u), log16(gc - q_x * d_v), log16(gd - q_y * d_v)});
    };
    i64 gx_u = t.A[0] * t.dU1 + t.A[1] * t.dU2, gy_u = t.B[0] * t.dU1 + t.B[1] * t.dU2;
    i64 gx_v = t.A[0] * t.dV1 + t.A[1] * t.dV2, gy_v = t.B[0] * t.dV1 + t.B[1] * t.dV2;
    // vertex 2's steps in the RTL: (T - q dU1) + q (U1 - U2), the difference taken modulo 2^25
    i64 d21u = sx(v[1].u - v[2].u, 25), d21v = sx(v[1].v - v[2].v, 25);
    int lmx[3];
    lmx[0] = std::max({log16(gx_u), log16(gy_u), log16(gx_v), log16(gy_v)});
    lmx[1] = lmv(gx_u, gy_u, gx_v, gy_v, qx, qy, t.dU1, t.dV1);
    {
        auto l2 = [&](i64 g, i64 q, i64 d1, i64 d21) { return log16(g - q * d1 + q * d21); };
        lmx[2] = std::max({l2(gx_u, qx, t.dU1, d21u), l2(gy_u, qy, t.dU1, d21u), l2(gx_v, qx, t.dV1, d21v), l2(gy_v, qy, t.dV1, d21v)});
    }
    if (nolog) lmx[0] = lmx[1] = lmx[2] = -2048;        // TA_NOMIPK: a texture that is not mipmapped has no level: the logs are not made (the constant is not used)
    int kk[3]; bool kvld[3];
    for (int i = 0; i < 3; i++) {
        int ei = i == 0 ? e0 : i == 1 ? ee1 : ee2; uint32_t mi = i == 0 ? m0 : i == 1 ? mm1 : mm2;
        kk[i] = lmx[i] + 16 * (t.sp - 8) + 16 * (ei - 127) + (int)(mi >> 19) + 3;     // + 3: centres the two linear logs' error
        kvld[i] = ei != 0 && (i == 0 || zb3 < 0);          // a sprite's second triangle (zb3 >= 0) keeps vertex 0's
    }
    bool kany = kvld[0] || kvld[1] || kvld[2];
    int k = 8191;
    for (int i = 0; i < 3; i++) if (kvld[i] || (i == 0 && !kany)) k = std::min(k, kk[i]);
    t.k = std::max(-2048, std::min(2047, k));
    t.c0 = v[0].base; t.o0 = v[0].off;
    for (int j = 0; j < 4; j++) {
        auto ch = [&](uint32_t c) { return (int)((c >> (8 * j)) & 0xFF); };
        t.bd1[j] = ch(v[1].base) - ch(v[0].base); t.bd2[j] = ch(v[2].base) - ch(v[0].base);
        t.od1[j] = ch(v[1].off) - ch(v[0].off);   t.od2[j] = ch(v[2].off) - ch(v[0].off);
    }
    // the box in tiles (the ISP's covered pixel range)
    int mnx = std::min({v[0].x, v[1].x, v[2].x}), mxx = std::max({v[0].x, v[1].x, v[2].x});
    int mny = std::min({v[0].y, v[1].y, v[2].y}), mxy = std::max({v[0].y, v[1].y, v[2].y});
    int px0 = (mnx + 7) >> 4, px1 = (mxx - 8) >> 4, py0 = (mny + 7) >> 4, py1 = (mxy - 8) >> 4;
    if (px0 > px1 || py0 > py1) return;         // covers no pixel centre
    s.tx0 = px0 >> 5; s.tx1 = px1 >> 5; s.ty0 = py0 >> 5; s.ty1 = py1 >> 5;
    s.keep = true;
}

// ---- the whole TA: registers, parser, binning; writes video memory (64-bit view, byte addresses)
#ifdef TA_SPILL
#ifndef TA_SP_BITS
#define TA_SP_BITS 15
#endif
#ifndef TA_SP_RES
#define TA_SP_RES 4
#endif
#define TA_MEM_MASK 0xFFFFFF
#else
#define TA_MEM_MASK 0x7FFFFF
#endif
struct Tri { int list, blk; Setup s; int cmp, zwd, frame; };
struct TA {
    std::vector<uint8_t> *mem = nullptr;
    // registers
    uint32_t ol_base = 0, isp_base = 0, ol_limit = 0, isp_limit = 0, glob_clip = 0, alloc = 0, next_opb_init = 0;
    // state
    uint32_t next_opb = 0, itp = 0;             // words; 128-byte blocks
    int list = -1;                              // the open list
    std::vector<uint32_t> ptr = std::vector<uint32_t>(1024), left = std::vector<uint32_t>(1024);
    uint32_t pcw = 0, isp = 0, tsp = 0, tex = 0;
    int fb[4] = {0, 0, 0, 0}, fo[4] = {0, 0, 0, 0};     // face colours A R G B
    uint32_t spr_base = 0, spr_off = 0;
    int nv = 0; Vtx vs[3];
    int ucx0 = 0, ucx1 = 0, ucy0 = 0, ucy1 = 0;
    uint32_t buf[16]; int have = 0;
    int irq[5] = {0, 0, 0, 0, 0};
    std::vector<Tri> tris;                      // every triangle written, in order
    std::vector<uint32_t> lists[5][1024];       // the blocks appended per list and tile ({ty, tx})
    long dropped = 0; int frame = 0; bool dbg = false;

#ifdef TA_SPILL
    // the spill pool (gpu_ta TA_SPILL, docs/ta-spill.md): when the game's pool is full (or, in the shared pool, given up TA_SP_RES x 256 blocks before the lists' lowest block) the records go
    // to 2^SPB blocks outside the 8 MiB of video memory (byte addresses 0x800000 +; half of them for each picture in turn), their entries carry bit 19
    uint32_t spn = 0; int sp_par = 0; long spilled = 0;
    static constexpr int SPB = TA_SP_BITS;
    uint32_t lim_i() const {
        if (!pool()) return isp_limit >> 7;
        int nbh = (int)((next_opb >> 13) & 0xFF) - TA_SP_RES;
        return nbh < 0 ? 0 : (((uint32_t)nbh & 0xFF) << 8) | ((next_opb >> 5) & 0xFF);
    }
#endif
    void w32(uint32_t a, uint32_t v) { for (int b = 0; b < 4; b++) (*mem)[(a + b) & 0x7FFFFF] = (uint8_t)(v >> (8 * b)); }
    int tw() const { return (glob_clip & 63) + 1; }
    int th() const { return ((glob_clip >> 16) & 15) + 1; }
    // the shared pool (gpu_ta, docs/chuchu.md): grown blocks going down and TA_OL_LIMIT = TA_ISP_LIMIT + 256 (+ up to two blocks of 128 bytes of rounding): the records and the
    // object lists' blocks meet in the middle instead of stopping at the game's two limits
    bool pool() const { return ((alloc >> 20) & 1) && (uint16_t)((ol_limit >> 7) - (isp_limit >> 7)) <= 2; }
    bool nomv = false;                          // the TA built with MODVOL = 0: the volume lists are taken as lists of no blocks
    int opbn_raw(int l) const { int c = (alloc >> (4 * l)) & 3; return c ? 4 << c : 0; }      // the layout of the lists' first blocks (as software sets it)
    int opbn(int l) const { return (nomv && (l == 1 || l == 3)) ? 0 : opbn_raw(l); }
    // (the vertex format of the last global parameter stays, but not its being a sprite: only seen with vertices sent
    // before any accepted global parameter)
    void list_init() {
#ifdef TA_SPILL
        spn = 0; sp_par ^= 1;
#endif
        next_opb = next_opb_init >> 2; itp = (isp_base + 127) >> 7; list = -1; nv = 0; have = 0; is_sprite = false; v_any = false; }
    void list_cont() { list = -1; nv = 0; have = 0; is_sprite = false; v_any = false; }
    void open(int l) {
        list = l; nv = 0; v_any = false;
        uint32_t p = ol_base >> 2;
        for (int k = 0; k < l; k++) p += opbn_raw(k) * tw() * th();
        for (int y = 0; y < th(); y++) for (int x = 0; x < tw(); x++) { ptr[y * 64 + x] = p; left[y * 64 + x] = opbn(l); p += opbn(l); }
    }
    void close() {
        if (opbn(list)) for (int y = 0; y < th(); y++) for (int x = 0; x < tw(); x++) w32(ptr[y * 64 + x] * 4, 0xC0000000u);
        irq[list]++; list = -1; nv = 0;
    }
    void append(int tile, uint32_t blk) {
        int n = opbn(list);
        if (left[tile] == 1) {
            uint32_t nb;                        // the new block: upwards from TA_NEXT_OPB_INIT, or downwards (TA_ALLOC_CTRL bit 20)
            if ((alloc >> 20) & 1) { if (next_opb < n + (pool() ? (itp & 0xFFFF) << 5 : ol_limit >> 2)) { dropped++; return; } nb = next_opb - n; next_opb = nb; }
            else { if ((next_opb + n) * 4 > ol_limit) { dropped++; return; } nb = next_opb; next_opb += n; }
            w32(ptr[tile] * 4, 0x80000000u | (nb << 2)); ptr[tile] = nb; left[tile] = n;
        }
        w32(ptr[tile] * 4, blk); ptr[tile]++; left[tile]--;
        lists[list][tile].push_back(blk);
    }
    // the size of a parameter from its first word (and the state)
    bool is64(uint32_t w0) const {
        int pt = w0 >> 29, ct = (w0 >> 4) & 3, texb = (w0 >> 3) & 1, offb = (w0 >> 2) & 1, vol = (w0 >> 6) & 1;
        bool mv = list == 1 || list == 3 || (list < 0 && (((w0 >> 24) & 7) == 1 || ((w0 >> 24) & 7) == 3));
        if (pt == 4 && !mv) return ct == 2 && ((texb && offb) || vol);
        if (pt == 7) {
            if (list == 1 || list == 3 || is_sprite) return true;
            int ctg = (pcw >> 4) & 3, tg = (pcw >> 3) & 1, vg = (pcw >> 6) & 1;
            return tg && (ctg == 1 || vg);
        }
        return false;
    }
    bool is_sprite = false;
    void feed(const uint32_t w[8]) {            // 32 bytes
        if (have == 0) { memcpy(buf, w, 32); if (is64(w[0])) { have = 8; return; } }
        else memcpy(buf + 8, w, 32);
        have = 0; param(buf);
    }
    void emit(const Vtx v[3], int par, i64 zb3, int ezf) {
#ifdef TA_NOMIPK
        bool nolog = ((pcw >> 3) & 1) && !((tex >> 31) & 1);
#else
        bool nolog = false;
#endif
        Setup s; setup(v, par, (isp >> 27) & 3, zb3, ezf, uvmask(false), uvmask(true), s, nolog);
        size_t n0 = tris.size(); struct G { TA *t; size_t n; const Vtx *v; ~G() { if (t->dbg) printf("D %d x %d %d %d y %d %d %d\n", (int)(t->tris.size() > n), v[0].x, v[1].x, v[2].x, v[0].y, v[1].y, v[2].y); } } g{this, n0, v};
        // a modifier volume ends with the triangle whose instruction (the ISP word's 31:29) is not 0. The volume's
        // triangles reach the tiles of their own boxes; the end must reach every tile that holds one of them, so the
        // last triangle is entered in every tile of the volume's box (the union of its kept triangles' boxes): as
        // itself where it lies, as a void entry elsewhere (bit 16; 18:17 the instruction) -- also when it is not kept
        bool mv = list == 1 || list == 3, last = mv && ((isp >> 29) & 3);
        int uc = (pcw >> 16) & 3;
        auto ucin = [&](int x, int y) { return uc == 3 && x >= ucx0 && x <= ucx1 && y >= ucy0 && y <= ucy1; };
        int x0 = 0, x1 = 0, y0 = 0, y1 = 0; uint32_t blk = 0;
        bool kept = record(s, mv, uc, x0, x1, y0, y1, blk);
        if (list == 1) mvlog.push_back({kept ? (int)blk : -1, (int)((isp >> 29) & 3)});
        if (!last) {
            if (!kept) return;
            for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) if (!ucin(x, y)) append(y * 64 + x, blk);
            if (mv) vbox(x0, x1, y0, y1);
            return;
        }
        if (kept) vbox(x0, x1, y0, y1);
        if (!v_any) return;
        v_any = false;
        for (int y = vy0; y <= vy1; y++) for (int x = vx0; x <= vx1; x++) {
            bool own = kept && x >= x0 && x <= x1 && y >= y0 && y <= y1 && !ucin(x, y);
            append(y * 64 + x, own ? blk : (1u << 16 | ((isp >> 29) & 3) << 17));
            if (!own) { voids++; if (!kept) voids_nk++; }
        }
    }
    long voids = 0, voids_nk = 0;               // void entries; those of a last triangle that was not kept
    // the opaque modifier list's triangles in the stream's order: {block or -1 (not kept), volume instruction}. A
    // testbench works the volumes out from this, without the object lists
    std::vector<std::pair<int, int>> mvlog;
    bool v_any = false; int vx0 = 0, vx1 = 0, vy0 = 0, vy1 = 0;     // the open volume's box
    void vbox(int x0, int x1, int y0, int y1) {
        if (!v_any) { vx0 = x0; vx1 = x1; vy0 = y0; vy1 = y1; v_any = true; return; }
        vx0 = std::min(vx0, x0); vx1 = std::max(vx1, x1); vy0 = std::min(vy0, y0); vy1 = std::max(vy1, y1);
    }
    // the triangle's record, if it is kept: its box in tiles and its block
    bool record(Setup &s, bool mv, int uc, int &x0, int &x1, int &y0, int &y1, uint32_t &blk) {
        if (!s.keep) return false;
        s.tsp.tsp = tsp; s.tsp.tex = tex; s.tsp.texon = (pcw >> 3) & 1; s.tsp.offon = ((pcw >> 3) & 1) && ((pcw >> 2) & 1);
        s.tsp.shd = !mv && ((pcw >> 7) & 1);
        x0 = std::max(s.tx0, 0); x1 = std::min(s.tx1, tw() - 1); y0 = std::max(s.ty0, 0); y1 = std::min(s.ty1, th() - 1);
        if (uc == 2) { x0 = std::max(x0, ucx0); x1 = std::min(x1, ucx1); y0 = std::max(y0, ucy0); y1 = std::min(y1, ucy1); }
        if (x0 > x1 || y0 > y1) return false;
#ifdef TA_SPILL
        bool sp = itp >= lim_i() || itp > 0xFFFF;
        if (sp && spn >= (1u << SPB)) { dropped++; return false; }
        uint32_t idx = sp ? ((uint32_t)sp_par << SPB | spn) : itp;
        blk = sp ? (1u << 19 | idx) : idx; uint32_t a = (sp ? 0x800000u : 0u) + idx * 128;
#else
        if (pool() ? itp >= ((next_opb >> 5) & 0xFFFF) : (itp + 1) * 128 > isp_limit) { dropped++; return false; }
        if (itp > 0xFFFF) { dropped++; return false; }
        blk = itp; uint32_t a = blk * 128;
#endif
        bool any = false;
        for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) {
            if (uc == 3 && x >= ucx0 && x <= ucx1 && y >= ucy0 && y <= ucy1) continue;
            any = true;
        }
        if (!any) return false;
#ifdef TA_SPILL
        if (sp) { spn++; spilled++; } else itp++;
        Rec &r = s.isp; r.tag = (sp ? 1u << 18 : 0u) | idx * 4 + 1;
#else
        itp++;
        Rec &r = s.isp; r.tag = blk * 4 + 1;
#endif
        r.cmp = isp >> 29; r.zwd = (isp >> 26) & 1;
        uint64_t iw[4] = {0, 0, 0, 0};
        auto put = [&](int lo, int n, uint64_t v) { for (int b = 0; b < n; b++) if ((v >> b) & 1) iw[(lo + b) >> 6] |= 1ull << ((lo + b) & 63); };
        for (int i = 0; i < 3; i++) { put(40 * i, 20, r.x[i] & 0xFFFFF); put(40 * i + 20, 20, r.y[i] & 0xFFFFF); }
        put(120, 3, r.bias[0] | r.bias[1] << 1 | r.bias[2] << 2); put(123, 8, r.ze); put(131, 32, r.z0);
        put(163, 34, r.dzx & 0x3FFFFFFFFull); put(197, 34, r.dzy & 0x3FFFFFFFFull); put(231, 3, r.cmp); put(234, 1, r.zwd);
        uint64_t tb[12]; fm::pack(s.tsp, tb);
        for (int i = 0; i < 4; i++) for (int k = 0; k < 8; k++) (*mem)[(a + i * 8 + k) & TA_MEM_MASK] = (uint8_t)(iw[i] >> (8 * k));
        if (!mv) for (int i = 0; i < 12; i++) for (int k = 0; k < 8; k++) (*mem)[(a + 32 + i * 8 + k) & TA_MEM_MASK] = (uint8_t)(tb[i] >> (8 * k));
        tris.push_back({list, (int)blk, s, r.cmp, r.zwd, frame});
        return true;
    }
    static uint32_t argb(const int c[4]) { return (uint32_t)c[0] << 24 | c[1] << 16 | c[2] << 8 | c[3]; }
    uint32_t inten(const int f[4], uint32_t fi) const {
        int i = int9(fi); int c[4] = {f[0], (f[1] * i + 128) >> 8, (f[2] * i + 128) >> 8, (f[3] * i + 128) >> 8}; return argb(c);
    }
    int32_t uvfix(uint32_t f, bool isv) const {
        int usz = ((tsp >> 3) & 7) + 3, vsz = (tex >> 31) ? usz : (tsp & 7) + 3, sz = isv ? vsz : usz;
        bool clamp = (tsp >> (isv ? 15 : 16)) & 1;
        return (int32_t)(clamp ? f2i_sat(f, sz + 8, 25) : f2i_wrap(f, sz + 8, 25));
    }
    int32_t uvmask(bool isv) const {            // wrap, flip: U0 into [0, 2 size)
        int usz = ((tsp >> 3) & 7) + 3, vsz = (tex >> 31) ? usz : (tsp & 7) + 3, sz = isv ? vsz : usz;
        return ((tsp >> (isv ? 15 : 16)) & 1) ? -1 : (1 << (sz + 9)) - 1;
    }
    void param(const uint32_t *w) {
        int pt = w[0] >> 29;
        if (pt == 0) { if (list >= 0) close(); return; }
        if (pt == 1) { ucx0 = w[4] & 63; ucy0 = w[5] & 15; ucx1 = w[6] & 63; ucy1 = w[7] & 15; return; }
        if (pt == 2 || pt == 3 || pt == 6) return;
        if (pt == 7 && list < 0) return;
        if (list < 0) { int l = (w[0] >> 24) & 7; if (l > 4) return; open(l); }
        bool mv = list == 1 || list == 3;
        if (pt == 4 || pt == 5) {
            pcw = w[0]; isp = w[1]; nv = 0; is_sprite = pt == 5 && !mv;
            if (mv) return;
            tsp = w[2]; tex = w[3];
            // the parameter control word's texture, offset, Gouraud and 16-bit UV bits rule (they overwrite the ISP word's)
            if (pt == 5) { spr_base = w[4]; spr_off = w[5]; return; }
            int ct = (pcw >> 4) & 3;
            if (ct == 2) {
                bool big = (((pcw >> 3) & 1) && ((pcw >> 2) & 1)) || ((pcw >> 6) & 1);
                for (int j = 0; j < 4; j++) { fb[j] = col8(w[(big ? 8 : 4) + j]); if (big && !((pcw >> 6) & 1)) fo[j] = col8(w[12 + j]); }
            }
            return;
        }
        if (!opbn(list)) return;                // a list without object pointer blocks is not built
        // ---- vertex parameters
        if (mv || is_sprite) {
            Vtx q[4];
            for (int k = 0; k < 4; k++) {
                q[k].x = (int32_t)f2i_sat(w[1 + 3 * k], 4, 20); q[k].y = (int32_t)f2i_sat(w[2 + 3 * k], 4, 20);
                q[k].zf = k < 3 ? w[3 + 3 * k] : 0; q[k].bad = badxy(w[1 + 3 * k]) || badxy(w[2 + 3 * k]) || (k < 3 && badz(w[3 + 3 * k])); q[k].u = q[k].v = 0; q[k].base = spr_base; q[k].off = (((pcw >> 3) & 1) && ((pcw >> 2) & 1)) ? spr_off : 0;
            }
            if (mv) { for (auto &x : q) x.base = x.off = 0; emit(q, 0, -1, -1); return; }
            if ((pcw >> 3) & 1) for (int k = 0; k < 3; k++) { q[k].u = uvfix(w[13 + k] & 0xFFFF0000u, false); q[k].v = uvfix(w[13 + k] << 16, true); }
            // the fourth corner completes the parallelogram: its depth and texture coordinates are A + C - B
            int e[3], ez = 0; i64 Z[3];
            for (int k = 0; k < 3; k++) { e[k] = (q[k].zf >> 31) ? 0 : (q[k].zf >> 23) & 0xFF; ez = std::max(ez, e[k]); }
            for (int k = 0; k < 3; k++) Z[k] = e[k] ? fixsat((i64)((q[k].zf & 0x7FFFFF) | 0x800000) << 2, ez - e[k], 28) : 0;
            i64 zd = std::max<i64>(0, std::min<i64>((1 << 26) - 1, Z[0] + Z[2] - Z[1]));
            q[3].u = (int32_t)sx(q[0].u + q[2].u - q[1].u, 25); q[3].v = (int32_t)sx(q[0].v + q[2].v - q[1].v, 25);
            emit(q, 0, -1, ez);
            Vtx t2[3] = {q[0], q[2], q[3]}; emit(t2, 0, zd, ez);
            return;
        }
        Vtx v{}; int ct = (pcw >> 4) & 3; bool texb = (pcw >> 3) & 1, vol = (pcw >> 6) & 1;
        v.x = (int32_t)f2i_sat(w[1], 4, 20); v.y = (int32_t)f2i_sat(w[2], 4, 20); v.zf = w[3]; v.bad = badxy(w[1]) || badxy(w[2]) || badz(w[3]);
        if (texb) {
            if (pcw & 1) { v.u = uvfix(w[4] & 0xFFFF0000u, false); v.v = uvfix(w[4] << 16, true); }
            else { v.u = uvfix(w[4], false); v.v = uvfix(w[5], true); }
        }
        int cw = (!texb && vol) ? 4 : 6;        // two-volume untextured vertices carry volume 0's colour in word 4
        if (ct == 0) { v.base = w[cw]; v.off = w[7]; }
        else if (ct == 1) {
            int b[4], o[4] = {0, 0, 0, 0};
            for (int j = 0; j < 4; j++) { b[j] = col8(w[(texb ? 8 : 4) + j]); if (texb) o[j] = col8(w[12 + j]); }
            v.base = argb(b); v.off = argb(o);
        } else { v.base = inten(fb, w[cw]); v.off = inten(fo, w[7]); }
        if (!(texb && ((pcw >> 2) & 1))) v.off = 0;
        vs[nv % 3] = v; nv++;
        if (nv >= 3) {
            int i = nv - 3; Vtx t[3] = {vs[i % 3], vs[(i + 1) % 3], vs[(i + 2) % 3]};
            if (!((pcw >> 1) & 1)) for (int k = 0; k < 2; k++) { t[k].base = t[2].base; t[k].off = t[2].off; }   // flat: the last vertex's
            emit(t, i & 1, -1, -1);
        }
        if ((w[0] >> 28) & 1) nv = 0;
    }
};
}  // namespace tam
