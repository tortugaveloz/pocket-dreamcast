// tb_soc.cpp : dc_top end to end (tests/soc/smoke.S). Models behind the external ports: main RAM (16 MiB), video memory
// (8 MiB: an array by the address in the 32-bit view, a request served in the view its v32 says, as sim/gpu/tb_gpu.cpp;
// the layout too is tb_gpu's: the 32-bit view's users low in each bank, the textures from 0x500000 of the 64-bit view)
// and the external channel (a boot ROM stub at 0 that turns the caches on and jumps to 0x8C010000;
// the exit register at 0x1FFF0000), each with random latency and random ready. Before reset the testbench builds a
// frame of random tiles (opaque and translucent triangles) with the GPU's models (sim/gpu/isp_model.h, front_model.h,
// tsp_model.h): every triangle's TSP record, a texture block, the palette and - for the object-list walker - the ISP
// records, the object lists and the region array are written to main RAM with the parameters, and the program copies
// them into video memory and the palette before it starts the render. Odd seeds render with the walker (REGION_BASE,
// STARTRENDER) on data the testbench prepared; even seeds send the scene as the PowerVR2's parameter stream (global and
// vertex parameters, 32 bytes each) through the store queues to the TA FIFO area: the tile accelerator writes the records
// and the object lists (sim/gpu/ta_model.h), the program waits for the list-end interrupts, reads TA_NEXT_OPB and
// TA_ITP_CURRENT and starts the render (+ta=0/1, +walker=0/1 override; +ta=0 +walker=0 sends the interim command
// packets and needs a build with TA_INTERIM=1). Before any of that the program sends one or two YUV420 macroblocks to
// the TA FIFO's YUV area: the converter's texture is among those the render reads. After the program exits: the exit
// code, all of video memory against the expected contents, and the words the program read back.
//   Vdc_top <smoke.bin> [+seed=N] [+tiles=N] [+ta=0|1] [+walker=0|1] [+maxcyc=N] [+lat=N] [+v]
#ifdef SYS
// dc_sys: the same program on the SDRAM controller (rtl/mem/dc_sdram.sv, a chip model for main RAM, sound RAM and the
// boot ROM image in the aux space); video memory stays the testbench's array behind dc_top's port
#include "Vdc_sys.h"
#include "verilated.h"
#include "Vdc_sys___024root.h"
#include "Vdc_sys_dc_sys.h"
#if __has_include("Vdc_sys_dc_top__pi1.h")
#include "Vdc_sys_dc_top__pi1.h"         // (the class name Verilator gives dc_top when its video FIFO parameters are not the defaults)
#elif defined(VLONG)
#include "Vdc_sys_dc_top__Fz1_FBz1_Oz1_Vz1_VB3.h"
#else
#include "Vdc_sys_dc_top__Fz1_FBz1_Oz1_Vz2_VB3.h"
#endif
#include "sdram_chip.h"
#define Vdc_top Vdc_sys
#define DUTCORE rootp->dc_sys->u_top
#define U_GPU_UNDERFLOW u_gpu__DOT__vid_underflow
#else
#include "Vdc_top.h"
#include "verilated.h"
#include "Vdc_top___024root.h"
#include "Vdc_top_dc_top.h"
#define DUTCORE rootp->dc_top
#define U_GPU_UNDERFLOW u_gpu__DOT__vid_underflow
#endif
#include <cstdio>
#include <cstring>
#include <deque>
#include <tuple>
#include <random>
#include <string>
#include <vector>
#define LANES 4
#include "isp_model.h"
#include "tsp_model.h"
#include "front_model.h"
#include "ta_model.h"
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }
static void put(std::vector<uint64_t> &w, int lo, int n, uint64_t v) {
    for (int b = 0; b < n; b++) if ((v >> b) & 1) w[(lo + b) >> 6] |= 1ull << ((lo + b) & 63);
}

// a read channel with one request outstanding (as sh4_top's protocol): beats after a random latency, random gaps
struct RdChan {
    bool busy = false, v32 = true; uint64_t due = 0; uint32_t addr = 0; int beats = 0, sent = 0;
};
// video memory: the index (the address in the 32-bit view) of a byte of the 64-bit view, and the memory as that view shows it
static uint32_t v64to32(uint32_t a) { return ((a >> 2) & 1) << 22 | ((a >> 3) << 2 & 0x3FFFFC) | (a & 3); }
static uint32_t vidx(bool v32, uint32_t a) { a &= 0x7FFFFF; return v32 ? a : v64to32(a); }
struct View64 {
    const std::vector<uint8_t> &v;
    uint8_t operator[](uint32_t a) const { return v[v64to32(a & 0x7FFFFF)]; }
    size_t size() const { return v.size(); }
};

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    std::string img; int seed = 1, ntiles = 6, lat = 6, walker = -1, tamode = -1; uint64_t maxcyc = 3000000; bool verbose = false;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a.rfind("+seed=", 0) == 0) seed = atoi(a.c_str() + 6);
        else if (a.rfind("+tiles=", 0) == 0) ntiles = atoi(a.c_str() + 7);
        else if (a.rfind("+maxcyc=", 0) == 0) maxcyc = strtoull(a.c_str() + 8, 0, 10);
        else if (a.rfind("+lat=", 0) == 0) lat = atoi(a.c_str() + 5);
        else if (a.rfind("+walker=", 0) == 0) walker = atoi(a.c_str() + 8);
        else if (a.rfind("+ta=", 0) == 0) tamode = atoi(a.c_str() + 4);
        else if (a == "+v") verbose = true;
        else if (a[0] != '+') img = a;
    }
    // odd seeds: the object-list walker on prepared data; even: the tile accelerator fed by the program, then the walker
    if (tamode < 0) tamode = walker < 0 ? !(seed & 1) : 0;
    if (walker < 0) walker = 1;
    if (tamode) walker = 1;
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

    // ---- the frame (as sim/gpu/tb_gpu.cpp builds it): every triangle's ISP side and its TSP record from one float triangle
    // vfin = video memory as the GPU must find it when the render starts (random bytes: any address is a texture); the
    // program copies the regions listed below from main RAM (they are zero in video memory before that)
    std::vector<uint8_t> vfin(8 << 20, 0);
    View64 tex64{vfin};
    for (size_t a = 0; a < vfin.size(); a += 8) { uint64_t v = rng(); memcpy(&vfin[a], &v, 8); }
    // the YUV converter: one or two macroblocks of YUV420 (384 bytes each: U, V, four blocks of Y) and the YUV422 texture
    // they must become (U Y V Y for every two pixels; one texture two macroblocks wide, or a texture a macroblock), in
    // the 64-bit view among the textures. Its own generator: the scene of a seed is the one it was. (The four layouts
    // go by the seed, so that seeds 1 to 7 have them all, with the walker and with the tile accelerator)
    std::mt19937_64 yrng(0x59555600u + (uint32_t)seed);
    int yusz = (seed >> 1) & 1, ytex = (seed >> 2) & 1;
    uint32_t yuva = 0x570000 + 8 * (uint32_t)(yrng() % 0x1000);
    std::vector<uint8_t> ymb(384 * (yusz + 1));
    for (auto &b : ymb) b = (uint8_t)yrng();
    std::vector<uint32_t> ywhere;
    for (int mb = 0; mb <= yusz; mb++) for (int r = 0; r < 16; r++) for (int x = 0; x < 16; x++) {
        const uint8_t *d = &ymb[384 * mb];
        uint32_t a = yuva + (ytex ? mb * 512 + r * 32 : r * 32 * (yusz + 1) + mb * 32) + 2 * x;
        vfin[v64to32(a)] = d[(x & 1 ? 64 : 0) + (r / 2) * 8 + x / 2];
        vfin[v64to32(a + 1)] = d[128 + ((r / 8) * 2 + x / 8) * 64 + (r % 8) * 8 + x % 8];
        ywhere.push_back(v64to32(a)); ywhere.push_back(v64to32(a + 1));
    }
    std::vector<uint32_t> pal(1024);
    for (auto &q : pal) q = (uint32_t)rng();
    int pf = I(0, 3), txstride = I(1, 31);
    int mode = I(0, 6), dither = I(0, 1), kval = I(0, 255), kbit = kval >> 7, athr = I(0, 255);
    int bpp = mode >= 5 ? 4 : mode == 4 ? 3 : 2;
    // the clip rectangle of the frame buffer (FB_X_CLIP, FB_Y_CLIP: they reset to nothing): everything, or part of it
    int cx0 = 0, cx1 = 2047, cy0 = 0, cy1 = 1023;
    if (I(0, 2) == 0) { cx0 = I(0, 400); cx1 = cx0 + I(0, 400); cy0 = I(0, 300); cy1 = cy0 + I(0, 300); }
    // the frame buffer: in bank 0 of the 32-bit view, or (one in four, not with the tile accelerator, whose data is in
    // bank 1) a render to a texture: FB_W_SOF bit 24, the address then in the 64-bit view
    int rtt = !tamode && I(0, 3) == 0;
    uint32_t stride8 = 640 * bpp / 8 + I(0, 4), sof = (rtt ? 0x200000 : 0x100000) + 8 * I(0, 1000);
    auto fa = [&](uint32_t a) { return rtt ? v64to32(a) : a; };
    // the background: with the walker, a plane in the PowerVR2's format the program writes through the 32-bit view (one
    // time in four KallistiOS's words; else whatever the random memory holds), ISP_BACKGND_T its tag relative to
    // PARAM_BASE; with the interim commands (no STARTRENDER) the register's low 24 bits are the colour
    uint32_t bgcol = (uint32_t)rng() & 0xFFFFFF, bgpb = 0, bgpa = 0x0FC000 + 4 * I(0, 256);
    fm::Out bgout = fm::front_bg(0xFF000000u | bgcol, 0x20100000);
    if (walker) {
        int kos = I(0, 3) == 0;
        auto pw = [&](int i, uint32_t v) { memcpy(&vfin[bgpa + 4 * i], &v, 4); };
        if (kos) { pw(0, 0x90800000); pw(1, 0x20800440); pw(2, 0); }
        bgpb = (uint32_t)I(0, 7) << 20 | ((uint32_t)rng() & 0xFF0FFFFF);
        bgcol = (kos ? 0 : I(0, 7)) << 24 | (((bgpa - (bgpb & 0x700000)) & 0x7FFFFF) >> 2) << 3 | (kos ? 0 : I(0, 7)) | ((uint32_t)rng() & 0xF8000000);
        if (kos) bgcol = (bgcol & 0x07FFFFFF) | 0x01000000;
        bgout = fm::front_bg_plane(vfin, bgpb, bgcol);
    }
    float bgf = (float)U(1e-4, 1e-3); uint32_t bgz; memcpy(&bgz, &bgf, 4);
    uint32_t fogc = (uint32_t)rng() & 0xFFFFFF, fogcv = (uint32_t)rng() & 0xFFFFFF;
    fm::fogcfg.den = (I(0, 15) ? I(1, 255) : 0) << 8 | (I(-3, 19) & 0xFF);      // FOG_DENSITY and FOG_TABLE, as tb_gpu draws them
    for (auto &e : fm::fogcfg.tab) e = (uint16_t)rng();
    int aref = I(0, 255);
    // FPU_SHAD_SCALE: the modifier volumes' shadow (intensity mode on or off, the scale; 255 is 1)
    int shen = I(0, 7) != 0, shsc = I(0, 7) ? I(0, 255) : 255, shadf = shsc + (shsc >> 7);
    long nvol = 0, ninvol = 0, nshd = 0, nptpass = 0, nptpix = 0, nptfail = 0;
    const uint32_t TEXA = 0x580000, TEXL = 0x2000;     // the texture block the program writes (64-bit view)
    auto mkpx = [&](const fm::Out &o, int p, int shf = 256) {
        Px x{}; x.shf = shf;
        for (int k = 0; k < 4; k++) x.t[k] = o.t[k];
        x.fu = o.fu; x.fv = o.fv; x.base = o.base; x.off = o.off; x.fogf = o.fogf; x.tex = o.tex; x.inst = o.inst;
        x.ita = o.ita; x.ua = o.ua; x.offs = o.offs; x.fog = o.fog; x.fogv = o.fogv; x.sf = o.sf; x.df = o.df; x.at = 0; x.pix = p;
        return x;
    };
    std::vector<fm::TRec> recs(tamode ? 1 << 18 : 1 << 15);      // (by tag: the tile accelerator's records are in bank 1)
    int next_tag = 0x100, nrec = 0, next_blk = 0x40;   // (records from 0x2000: the program's own checks write below)
    int gouraud = 0, textured = 0;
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
        uint32_t ta_ = I(0, 1) ? TEXA + 8 * I(0, 0x1000 / 8) : 0x500000 + 8 * I(0, 0xA0000 / 8);
        uint32_t tex = (uint32_t)(ta_ / 8) | (uint32_t)fmt << 27 | (uint32_t)vq << 30 | (uint32_t)mipm << 31;
        if (fmt >= 5) tex |= (uint32_t)I(0, 63) << 21; else tex |= (uint32_t)scan << 26 | (uint32_t)(scan && I(0, 1)) << 25;
        int tag = next_tag; next_tag += 3 + I(0, 2); nrec++;         // a record is 96 bytes: three tags
        if (walker) { tag = next_blk * 4 + 1; next_blk++; }         // a 128-byte block: ISP record, then the TSP record
        int texon = I(0, 5) != 0;
        if (texon) textured++; else gouraud++;
        fm::ta_tsp(v, tsp, tex, texon, I(0, 1), recs[tag]);
        recs[tag].shd = I(0, 1);
        uint64_t b[12]; fm::pack(recs[tag], b);
        for (int i = 0; i < 12; i++) memcpy(&vfin[tag * 32 + i * 8], &b[i], 8);
        return (uint32_t)tag;
    };
    auto isp_rec = [&](const Rec &r) {
        std::vector<uint64_t> w(4, 0);
        for (int i = 0; i < 3; i++) { put(w, 40 * i, 20, r.x[i] & 0xFFFFF); put(w, 40 * i + 20, 20, r.y[i] & 0xFFFFF); }
        put(w, 120, 3, r.bias[0] | r.bias[1] << 1 | r.bias[2] << 2); put(w, 123, 8, r.ze); put(w, 131, 32, r.z0);
        put(w, 163, 34, r.dzx & 0x3FFFFFFFFull); put(w, 197, 34, r.dzy & 0x3FFFFFFFFull); put(w, 231, 3, r.cmp); put(w, 234, 1, r.zwd);
        uint32_t a = (r.tag - 1) / 4 * 128;
        memcpy(&vfin[a], w.data(), 32);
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
    struct TW { int tx, ty; std::vector<uint32_t> o, t, pt, mv; };
    // the region array's entries: six words (with a punch-through list) or five; the tile accelerator's scene has
    // punch-through polygons: six words
    int type2 = tamode ? 1 : I(0, 1);
    std::vector<TW> tiles_w;
    std::vector<std::pair<uint32_t, uint8_t>> fb_bytes;
    int tx0 = 0, ty0 = 0;
    std::vector<int> used(20 * 15, 0);
    // ---- +ta=1: the scene as the tile accelerator's parameters (as sim/gpu/tb_gpu.cpp +ta=1 makes it)
    std::vector<uint8_t> tamem;
    tam::TA tam1;
    std::vector<uint32_t> strm;
    std::vector<std::pair<int, int>> ttile;
    auto fbits = [](double d) { float f = (float)d; uint32_t u; memcpy(&u, &f, 4); return u; };
    auto gen_scene = [&](tam::TA &T, std::vector<uint32_t> &st, uint32_t ispb, uint32_t olb) {
        T.mem = &tamem; T.glob_clip = 19 | 14 << 16; T.alloc = 0;
        int words = 0;
        for (int l = 0; l < 5; l++) { int c = l == 1 ? (I(0, 3) ? I(1, 3) : 0) : l == 3 ? I(0, 1) : I(1, 3); T.alloc |= c << (4 * l); words += (4 << c) * (c ? 300 : 0); }
        T.ol_base = olb; T.next_opb_init = olb + words * 4; T.ol_limit = T.next_opb_init + 0x30000;
        T.isp_base = ispb; T.isp_limit = ispb + 0x38000; T.list_init();
        // the opaque modifier-volume list in most streams, anywhere among the others (without its object pointer
        // blocks the list is not built)
        std::vector<int> lists = {0, 2, 4}; if (I(0, 1)) std::swap(lists[0], lists[1]);
        if (I(0, 5)) lists.insert(lists.begin() + I(0, (int)lists.size()), 1);
        for (int l : lists) {
            if (l == 1) {
                // a volume: its faces but the last under global parameters with instruction 0, the last under its own
                // (1 inside last polygon, 2 outside last polygon; 3 now and then); three vertices a vertex parameter
                for (auto &tl : ttile) {
                    int nvl = I(0, 2);
                    for (int k = 0; k < nvl; k++) {
                        int nf = I(1, 4), instr = I(0, 7) == 0 ? 3 : I(0, 3) ? 1 : 2;
                        double cx = tl.first * 32 + U(-8, 40), cy = tl.second * 32 + U(-8, 40);
                        for (int f = 0; f < nf; f++) {
                            bool lastf = f == nf - 1;
                            if (f == 0 || lastf) {
                                uint32_t g[8];
                                for (auto &x : g) x = fbits(U(0, 1));
                                g[0] = 4u << 29 | 1u << 24 | ((uint32_t)rng() & 0x7F);
                                g[1] = (uint32_t)(lastf ? instr : 0) << 29 | (I(0, 7) ? 0 : I(2, 3)) << 27 | ((uint32_t)rng() & 0x7FFFFFF);
                                st.insert(st.end(), g, g + 8);
                            }
                            uint32_t v[16]; double sz = std::pow(2.0, U(3, 6.5));
                            for (auto &x : v) x = fbits(U(0, 1));
                            v[0] = 7u << 29 | (uint32_t)I(0, 1) << 28;
                            for (int i = 0; i < 3; i++) { v[1 + 3 * i] = fbits(cx + U(-sz, sz)); v[2 + 3 * i] = fbits(cy + U(-sz, sz)); v[3 + 3 * i] = fbits(std::pow(10.0, U(-3, 0.3))); }
                            if (I(0, 9) == 0) { v[4] = v[1]; v[5] = v[2]; }      // no area: not kept
                            st.insert(st.end(), v, v + 16);
                        }
                    }
                }
                uint32_t e[8] = {0, 0, 0, 0, 0, 0, 0, 0}; st.insert(st.end(), e, e + 8);
                continue;
            }
            for (auto &tl : ttile) {
                int ns = l == 0 ? I(0, 4) : I(0, 2);
                for (int k = 0; k < ns; k++) {
                    int ct = I(0, 2), tex = I(0, 5) != 0, off = I(0, 1), gour = I(0, 3) != 0, u16 = I(0, 3) == 0;
                    int mipm = I(0, 2) == 0, fmt = I(0, 6), vq = fmt <= 4 && I(0, 3) == 0, usz = I(0, 7), vsz = mipm ? usz : I(0, 7);
                    int scan = !vq && fmt <= 4 && I(0, 3) == 0;
                    if (scan) mipm = 0;
                    uint32_t tsp = ((uint32_t)rng() & ~0x3Fu) | usz << 3 | vsz;
                    uint32_t texw = (uint32_t)((0x500000 + 8 * I(0, 0xA0000 / 8)) / 8) | (uint32_t)fmt << 27 | (uint32_t)vq << 30 | (uint32_t)mipm << 31;
                    if (fmt >= 5) texw |= (uint32_t)I(0, 63) << 21; else texw |= (uint32_t)scan << 26 | (uint32_t)(scan && I(0, 1)) << 25;
                    int cmp = I(0, 4) ? 6 : I(0, 7), zwd = I(0, 7) == 0, cull = I(0, 7) ? I(0, 1) : I(2, 3);
                    uint32_t g[16];
                    for (auto &x : g) x = fbits(U(0, 1));
                    g[0] = 4u << 29 | (uint32_t)l << 24 | I(0, 1) << 7 | ct << 4 | tex << 3 | off << 2 | gour << 1 | u16;
                    g[1] = (uint32_t)cmp << 29 | cull << 27 | zwd << 26 | ((uint32_t)rng() & 0x3FFFFFF); g[2] = tsp; g[3] = texw;
                    bool big = ct == 2 && tex && off;
                    st.insert(st.end(), g, g + (big ? 16 : 8));
                    double sz = std::pow(2.0, U(0, I(0, 9) < 7 ? 5 : 9)), cx = tl.first * 32 + U(-8, 40), cy = tl.second * 32 + U(-8, 40);
                    // (punch-through: large, so that layers overlap; half the opaque ones too, for the volumes to have pixels to shade)
                    if (l == 4 || (l == 0 && I(0, 1))) sz = std::pow(2.0, U(3, 6));
                    int nv = I(3, 6);
                    for (int i = 0; i < nv; i++) {
                        uint32_t v[16];
                        for (auto &x : v) x = fbits(U(0, 1));
                        v[0] = 7u << 29 | (uint32_t)(i == nv - 1) << 28;
                        v[1] = fbits(cx + U(-sz, sz)); v[2] = fbits(cy + U(-sz, sz)); v[3] = fbits(std::pow(10.0, U(-3, 0.3)));
                        if (tex) { if (u16) v[4] = (fbits(U(-2, 2)) & 0xFFFF0000u) | fbits(U(-2, 2)) >> 16; else { v[4] = fbits(U(-2, 2)); v[5] = fbits(U(-2, 2)); } }
                        if (ct == 0) { v[6] = (uint32_t)rng(); v[7] = (uint32_t)rng(); }
                        st.insert(st.end(), v, v + ((tex && ct == 1) ? 16 : 8));
                    }
                }
            }
            uint32_t e[8] = {0, 0, 0, 0, 0, 0, 0, 0}; st.insert(st.end(), e, e + 8);
        }
        for (size_t i = 0; i + 8 <= st.size(); i += 8) T.feed(&st[i]);
    };
    auto ta_rec = [&](tam::TA &T, uint32_t blk) {
        const tam::Tri &q = T.tris[blk - ((T.isp_base + 127) >> 7)];
        Rec r = q.s.isp; r.tag = blk * 4 + 1; r.cmp = q.cmp; r.zwd = q.zwd; recs[r.tag] = q.s.tsp; return r;
    };
    if (tamode) {
        for (int t = 0; t < ntiles; t++) {
            int tx, ty;
            do { tx = I(0, 19); ty = I(0, 14); } while (used[ty * 20 + tx]);
            used[ty * 20 + tx] = 1; ttile.push_back({tx, ty});
        }
        tamem = vfin;
        gen_scene(tam1, strm, 0x440000, 0x4C0000);      // (bank 1; the frame buffer is in bank 0 and ends below 0x22E000)
        nrec = (int)tam1.tris.size();
        for (auto &q : tam1.tris) { if (q.s.tsp.texon) textured++; else gouraud++; }
    }
    for (int t = 0; t < ntiles; t++) {
        int tx, ty;
        if (tamode) { tx = ttile[t].first; ty = ttile[t].second; }
        else {
            do { tx = I(0, 19); ty = I(0, 14); } while (used[ty * 20 + tx]);
            used[ty * 20 + tx] = 1;
        }
        if (t == 0) { tx0 = tx; ty0 = ty; }
        std::vector<uint32_t> olist, tlist, plist, vlist;
        double ox = tx * 32, oy = ty * 32;
        auto rtri = [&](bool trans, bool big = false) {
            FTri f; double sz = std::pow(2.0, big ? U(3, 6) : U(0, I(0, 9) < 7 ? 5 : 9)), cx = ox + U(-8, 40), cy = oy + U(-8, 40);
            for (int i = 0; i < 3; i++) { f.x[i] = cx + U(-sz, sz); f.y[i] = cy + U(-sz, sz); f.z[i] = std::pow(10.0, U(-3, 0.3)); }
            f.cmp = I(0, 4) ? 6 : I(0, 7); f.zwd = I(0, 7) == 0;
            f.tag = mkrec(f);
            (void)trans;
            return f;
        };
        mk(0, 0, 0, tx, ty, 0, 0, nullptr);
        std::vector<uint32_t> zb(1024, bgz), tg(1024, 0), zf(1024, 0); std::vector<uint8_t> hit(1024, 0);
        mk(1, 0, 0, tx, ty, 0, 0, nullptr);
        std::vector<Rec> ops;
        if (tamode) for (uint32_t blk : tam1.lists[0][ty * 64 + tx]) ops.push_back(ta_rec(tam1, blk));
        else {
            int nt = I(1, 10);
            for (int k = 0; k < nt; k++) {
                Rec r; if (!ta(rtri(false, I(0, 1)), r)) continue;      // (half of them large: pixels for the volumes to shade)
                if (walker) { isp_rec(r); olist.push_back((r.tag - 1) / 4); }
                ops.push_back(r);
            }
        }
        for (auto &r : ops) {
            mk(2, 0, 0, tx, ty, 0, 0, &r);
            raster(r, tx, ty, [&](int p, uint32_t z) { if (zcmp(r.cmp, z, zb[p])) { if (!r.zwd) zb[p] = z; tg[p] = r.tag; zf[p] = z; hit[p] = 1; } });
        }
        // modifier volumes of the opaque pass (docs/gpu.md 5.7): a face in front of the pixel's depth, or at it, flips
        // the pixel's parity; the volume's end puts the parity into the shadow (or takes it out) and clears it
        std::vector<uint8_t> par(1024, 0), shd(1024, 0);
        auto vface = [&](const Rec &r) { raster(r, tx, ty, [&](int p, uint32_t z) { if (zcmp(6, z, zb[p])) par[p] ^= 1; }); };
        auto vend = [&](int instr) { for (int p = 0; p < 1024; p++) { shd[p] = (instr & 2) ? (shd[p] & ~par[p]) : (shd[p] | par[p]); par[p] = 0; } };
        if (tamode) {
            // every triangle of the list in the stream's order, whatever tiles the tile accelerator entered it in
            for (auto &ev : tam1.mvlog) { if (ev.first >= 0) vface(ta_rec(tam1, ev.first)); if (ev.second) vend(ev.second); if (ev.second && t == 0) nvol++; }
        } else if (walker) {
            int nvl = I(0, 3);
            for (int k = 0; k < nvl; k++) {
                int nf = I(1, 4), instr = I(0, 7) == 0 ? 3 : I(0, 3) ? 1 : 2; nvol++;
                for (int f = 0; f < nf; f++) {
                    FTri ft; double sz = std::pow(2.0, U(3, 6.5)), cx = ox + U(-8, 40), cy = oy + U(-8, 40);
                    for (int i = 0; i < 3; i++) { ft.x[i] = cx + U(-sz, sz); ft.y[i] = cy + U(-sz, sz); ft.z[i] = std::pow(10.0, U(-3, 0.3)); }
                    ft.tag = 0; ft.cmp = 0; ft.zwd = I(0, 1);
                    Rec r; bool kept = ta(ft, r), lastf = f == nf - 1, own = kept && I(0, 3) != 0;
                    // the last face carries the instruction, or a void entry behind it does (always when it is not kept)
                    if (kept) {
                        r.tag = next_blk * 4 + 1; next_blk++; r.cmp = (lastf && own ? instr : 0) | I(0, 1) << 2;
                        isp_rec(r); vlist.push_back((r.tag - 1) / 4); vface(r);
                    }
                    if (lastf) { if (!own) vlist.push_back(1u << 16 | (uint32_t)instr << 17); vend(instr); }
                }
            }
        }
        std::vector<Rec> trs; int ntr = tamode ? 0 : I(0, 4);
        if (tamode) for (uint32_t blk : tam1.lists[2][ty * 64 + tx]) trs.push_back(ta_rec(tam1, blk));
        for (int k = 0; k < ntr; k++) { Rec r; if (ta(rtri(true), r)) { trs.push_back(r); if (walker) { isp_rec(r); tlist.push_back((r.tag - 1) / 4); } } }
        bool last_tile = t == ntiles - 1;
        std::vector<uint32_t> &cb = cbm[t & 1];
        auto tsp_out = [&](int p, uint32_t tag, uint32_t z) {
            return fm::front(recs[tag], tx * 32 + p % 32, ty * 32 + p / 32, z, tex64, pal, pf, txstride);
        };
        for (int p = 0; p < 1024; p++) {
            bool insh = hit[p] && shd[p] && !ops.empty(), sh = insh && shen && recs[tg[p]].shd; ninvol += insh; nshd += sh;
            Px x = mkpx(hit[p] ? tsp_out(p, tg[p], zf[p]) : bgout, p, sh ? shadf : 256); bool pass;
            uint32_t o = shade(x, cb[p], fogc, fogcv, aref, pass); if (pass) cb[p] = o;
        }
        mk(3, trs.empty(), trs.empty() && last_tile, tx, ty, 0, 0, nullptr);
        // punch-through (six-word region entries): the nearest layer first; a pixel that passes the alpha test is written
        // with the layer's depth and leaves the later passes; another pass while a pixel failed and a layer is left
        std::vector<Rec> pts;
        if (tamode) for (uint32_t blk : tam1.lists[4][ty * 64 + tx]) pts.push_back(ta_rec(tam1, blk));
        else if (walker && type2) {
            int np = I(0, 2) ? I(0, 6) : 0;
            for (int k = 0; k < np; k++) { Rec r; if (ta(rtri(true, true), r)) { pts.push_back(r); isp_rec(r); plist.push_back((r.tag - 1) / 4); } }
        }
        if (!pts.empty()) {
            std::vector<uint8_t> pv(1024, 0); std::vector<uint64_t> pk(1024, 0);
            for (int pass = 0;; pass++) {
                std::vector<uint8_t> cv(1024, 0); std::vector<uint64_t> ck(1024, 0); bool more = false, fail = false;
                for (auto &r : pts) raster(r, tx, ty, [&](int p, uint32_t z) {
                    uint64_t key = ((uint64_t)z << 24) | r.tag;
                    bool ltp = pass == 0 || (pv[p] && key < pk[p]), bet = !cv[p] || key > ck[p];
                    if (zcmp(r.cmp, z, zb[p]) && ltp) { if (!bet || cv[p]) more = true; if (bet) { cv[p] = 1; ck[p] = key; } }
                });
                for (int p = 0; p < 1024; p++) if (cv[p]) {
                    Px x = mkpx(tsp_out(p, (uint32_t)(ck[p] & 0xFFFFFF), (uint32_t)(ck[p] >> 24)), p); bool ps; x.at = 1;
                    uint32_t o = shade(x, cb[p], fogc, fogcv, aref, ps); nptpix++;
                    if (ps) { cb[p] = o; zb[p] = (uint32_t)(ck[p] >> 24); cv[p] = 0; } else { fail = true; nptfail++; }
                }
                pv = cv; pk = ck; nptpass++;
                if (!(more && fail)) break;
            }
        }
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
                    uint32_t o = shade(x, cb[p], fogc, fogcv, aref, ps); if (ps) cb[p] = o;
                }
                mk(3, !more, !more && last_tile, tx, ty, 0, 0, nullptr);
                pv = cv; pk = ck;
                if (!more) break;
            }
        }
        for (int p = 0; p < 1024; p++) {
            uint32_t v = pack(cb[p], p, mode, dither, athr, kbit);
            if (mode == 5) v = (v & 0xFFFFFF) | (uint32_t)kval << 24;
            int px = tx * 32 + p % 32, py = ty * 32 + p / 32;
            if (px < cx0 || px > cx1 || py < cy0 || py > cy1) continue;
            uint32_t a = sof + ((ty * 32 + p / 32) * stride8 * 8) + (tx * 32 + p % 32) * bpp;
            for (int b = 0; b < bpp; b++) fb_bytes.push_back({fa(a + b), (uint8_t)((v >> (8 * b)) & 0xFF)});
        }
        if (walker) tiles_w.push_back({tx, ty, olist, tlist, plist, vlist});
    }
    // the regions the program copies into video memory: {first byte, length, the view}. The texture goes through the
    // 64-bit view, everything else through the 32-bit view, as software writes them
    struct Region { uint32_t a, len; bool v32; };
    std::vector<Region> regions;
    regions.push_back({TEXA, TEXL, false});
    uint32_t rbase = 0, pcfg = 0;
    if (walker) {
        // object lists at 0x0C0000 (blocks of 64 bytes, links, a random start inside the first block), region array
        const uint32_t LP0 = 0x0C0000;
        uint32_t lp = LP0, ra = 0x0F0000 + 4 * I(0, 15);
        auto v32 = [&](uint32_t a, uint32_t v) { memcpy(&vfin[a], &v, 4); };
        auto mklist = [&](const std::vector<uint32_t> &l) {
            if (l.empty()) return 0x80000000u;
            uint32_t start = lp + 4 * I(0, 7), a = start, end = lp + 64; lp += 64;
            for (size_t i = 0; i < l.size(); i++) {
                if (a + 8 > end || I(0, 5) == 0) { uint32_t nb = lp + 4 * I(0, 7); v32(a, 0x80000000u | nb); a = nb; end = lp + 64; lp += 64; }
                v32(a, l[i]); a += 4;
            }
            v32(a, 0xC0000000u);
            return start;
        };
        rbase = ra;
        for (size_t t = 0; t < tiles_w.size(); t++) {
            const TW &w = tiles_w[t];
            v32(ra, (uint32_t)w.ty << 8 | (uint32_t)w.tx << 2 | (t + 1 == tiles_w.size() ? 0x80000000u : 0));
            if (tamode) {                       // the lists the tile accelerator makes: list-major blocks from TA_OL_BASE
                // (a list the stream never sent has no end marks in its blocks: its pointer says empty too)
                auto lp0 = [&](int l) {
                    if (!tam1.opbn(l) || !tam1.irq[l]) return 0x80000000u;
                    uint32_t a = tam1.ol_base;
                    for (int k = 0; k < l; k++) a += tam1.opbn(k) * 300 * 4;
                    return a + (uint32_t)(w.ty * 20 + w.tx) * tam1.opbn(l) * 4;
                };
                v32(ra + 4, lp0(0)); v32(ra + 8, lp0(1)); v32(ra + 12, lp0(2)); v32(ra + 16, 0x80000000u);
                if (type2) v32(ra + 20, lp0(4));
            } else {
                v32(ra + 4, mklist(w.o)); v32(ra + 8, mklist(w.mv)); v32(ra + 12, mklist(w.t)); v32(ra + 16, 0x80000000u);
                if (type2) v32(ra + 20, mklist(w.pt));
            }
            ra += type2 ? 24 : 20;
        }
        pcfg = type2 ? 0x0027df77u : 0;
        cmds.clear();
        if (!tamode) {
            if ((uint32_t)next_blk * 128 > LP0 || lp > 0x0F0000) { fprintf(stderr, "the scene does not fit its layout\n"); return 2; }
            regions.push_back({0x2000, (uint32_t)next_blk * 128 - 0x2000, true});
            regions.push_back({LP0, lp - LP0, true});
        }
        regions.push_back({rbase, ra - rbase, true});
        regions.push_back({bgpa, 400, true});               // the background plane (98 words at most)
    } else regions.push_back({0x2000, (uint32_t)next_tag * 32 - 0x2000, true});
    vram = vfin;
    expect = vfin;
    for (uint32_t x : ywhere) vram[x] = 0;      // (the converter's texture is not there before the program sends it)
    int lwant = 0;
    if (tamode) {       // what the tile accelerator must leave: its records and lists (the region array is the testbench's)
        for (uint32_t a = 0; a < (8u << 20); a++) if (a < 0x0F0000 || a >= 0x0F8000) expect[a] = tamem[a];
        for (int l = 0; l < 5; l++) lwant += tam1.irq[l];
    }
    for (auto &q : fb_bytes) expect[q.first] = q.second;
    // parameters, palette, regions and packets in main RAM
    uint32_t fb0 = sof + ty0 * 32 * stride8 * 8 + tx0 * 32 * bpp;      // the first tile's first pixel, in the view of the render
    uint32_t fb0_32 = fa(fb0);                                           // its word in the 32-bit view and in the 64-bit view
    uint32_t fb0_64 = rtt ? fb0 : ((fb0 & 0x3FFFFC) << 1) | ((fb0 >> 20) & 4);
    uint32_t par[16] = {(uint32_t)(mode | dither << 3 | kval << 8 | athr << 16), stride8, sof | (uint32_t)rtt << 24, bgz, bgcol, (uint32_t)txstride,
                        (uint32_t)pf, fogc, (uint32_t)aref, 0xA4000000u + fb0_64, (uint32_t)cmds.size(), 0xA5000000u + fb0_32,
                        (uint32_t)walker, rbase, pcfg, (uint32_t)regions.size()};
    for (int i = 0; i < 16; i++) w32(ram, 0x1F0000 + 4 * i, par[i]);
#ifdef SYS
    w32(ram, 0x1F0098, 1);                                  // the flash is there to be written
    w32(ram, 0x1F00B0, (seed & 2) ? 1 : 0);                 // seeds 2, 3, 6, 7 ...: the tile accelerator's stream goes by PVR DMA, not by store queue
    {   // the testbench's disc (docs/periph.md 3): raw sector f byte i = (f * 131 + i * 7 + (i >> 8) * 13 + (i >> 4) * 5) & 255; the TOC byte i = (i * 3 + 1) & 255
        auto raw = [](uint32_t f, uint32_t i) { return (uint8_t)(f * 131 + i * 7 + (i >> 8) * 13 + (i >> 4) * 5); };
        auto sumsec = [&](uint32_t f0, uint32_t cnt) {
            uint32_t sum = 0;
            for (uint32_t f = f0; f < f0 + cnt; f++) for (uint32_t k = 0; k < 1024; k++) sum += raw(f, 16 + 2 * k) | raw(f, 17 + 2 * k) << 8;
            return sum; };
        uint32_t toc = 0; for (uint32_t k = 0; k < 204; k++) toc += ((2 * k * 3 + 1) & 255) | (((2 * k + 1) * 3 + 1) & 255) << 8;
        uint32_t toc1 = 0; for (uint32_t k = 0; k < 204; k++) toc1 += ((2 * k * 5 + 2) & 255) | (((2 * k + 1) * 5 + 2) & 255) << 8;
        w32(ram, 0x1F00AC, toc1); w32(ram, 0x1F00A0, toc); w32(ram, 0x1F00A4, sumsec(150, 2)); w32(ram, 0x1F00A8, sumsec(152, 2));
    }
#endif
    w32(ram, 0x1F0070, cx1 << 16 | cx0); w32(ram, 0x1F0074, cy1 << 16 | cy0); w32(ram, 0x1F0078, bgpb);
    w32(ram, 0x1F007C, fogcv | (uint32_t)I(0, 255) << 24); w32(ram, 0x1F0080, fm::fogcfg.den | (uint32_t)I(0, 65535) << 16);
    for (int i = 0; i < 128; i++) w32(ram, 0x1F0C00 + 4 * i, fm::fogcfg.tab[i] | (uint32_t)I(0, 65535) << 16);
    for (int i = 0; i < 1024; i++) w32(ram, 0x1F1000 + 4 * i, pal[i]);
    // the YUV converter's part (PAR + 0x84): TA_YUV_TEX_BASE and TA_YUV_TEX_CTRL (with bits they ignore), the bursts of
    // 32 bytes to send from 0x8C1F2000, the macroblocks TA_YUV_TEX_CNT must count
    w32(ram, 0x1F0084, yuva | ((uint32_t)yrng() & 0xFF000007)); w32(ram, 0x1F0088, (uint32_t)(yusz | ytex << 16) | ((uint32_t)yrng() & 0xFEFEC0C0));
    w32(ram, 0x1F008C, (uint32_t)ymb.size() / 32); w32(ram, 0x1F0090, (uint32_t)yusz + 1);
    w32(ram, 0x1F0094, (uint32_t)(shsc | shen << 8) | ((uint32_t)yrng() & 0xFFFFFE00));     // FPU_SHAD_SCALE
    memcpy(&ram[0x1F2000], ymb.data(), ymb.size());
    uint32_t src = 0x400000; long copied = 0;
    for (size_t k = 0; k < regions.size(); k++) {
        uint32_t a = regions[k].a, nw = (regions[k].len + 3) / 4; bool v32 = regions[k].v32;
        w32(ram, 0x1F0100 + 12 * k, (v32 ? 0xA5000000u : 0xA4000000u) + a); w32(ram, 0x1F0104 + 12 * k, 0x8C000000u + src); w32(ram, 0x1F0108 + 12 * k, nw);
        for (uint32_t b = 0; b < 4 * nw; b++) { uint32_t x = vidx(v32, a + b); ram[src + b] = vfin[x]; vram[x] = 0; }
        src += 4 * nw; copied += 4 * nw;
    }
    for (size_t k = 0; k < cmds.size(); k++) memcpy(&ram[0x200000 + 64 * k], cmds[k].data(), 64);
    // the tile accelerator's part of the parameter block (PAR + 0x40) and the stream, 32 bytes a parameter
    uint32_t tpar[10] = {(uint32_t)tamode, (uint32_t)(strm.size() / 8), tam1.ol_base, tam1.isp_base, tam1.ol_limit, tam1.isp_limit,
                         tam1.glob_clip, tam1.alloc, tam1.next_opb_init, (uint32_t)lwant};
    for (int i = 0; i < 10; i++) w32(ram, 0x1F0040 + 4 * i, tpar[i]);
    if (tamode) memcpy(&ram[0x200000], strm.data(), 4 * strm.size());

    // ---- run
    Vdc_top *m = new Vdc_top;
    auto tick = [&]() { m->clk = 0; m->eval(); main_time++; m->clk = 1; m->eval(); main_time++; };
#ifdef SYS
    m->rst_n = 0; m->man_rst_n = 1; m->nmi_in = 0; m->run = 1; m->ld_req = 0; m->ld_main = 0; m->ld_addr = 0; m->ld_data = 0; m->ld_be = 0; m->lr_req = 0; m->lr_main = 0; m->lr_addr = 0;
    m->vram_rd_ready = 0; m->vram_rd_valid = 0; m->vram_wr_ready = 0; m->pad_dq_i = 0;
    m->cd_l = 0; m->cd_r = 0; m->rtc_set = 0; m->rtc_val = 0;
    m->pad_btn = 0x0014; m->pad_lt = 0x11; m->pad_rt = 0x22; m->pad_jx = 0x70; m->pad_jy = 0x90; m->pad_j2x = 0x80; m->pad_j2y = 0x80;
    SdramChip chip;
    // the disc's information block (aux 0x7FF000): the TOCs, the type, the number of TOCs and sessions, the sessions' entries
    for (uint32_t i = 0; i < 408; i++) { chip.wr8_aux(0x7FF000 + i, (i * 3 + 1) & 255); chip.wr8_aux(0x7FF200 + i, (i * 5 + 2) & 255); }
    chip.wr8_aux(0x7FF400, 0x80); chip.wr8_aux(0x7FF401, 2); chip.wr8_aux(0x7FF402, 2);
    for (uint32_t n = 0; n < 4; n++) { chip.wr8_aux(0x7FF408 + 4 * n, 0xA0 + n); chip.wr8_aux(0x7FF409 + 4 * n, 1); chip.wr8_aux(0x7FF40A + 4 * n, 2); chip.wr8_aux(0x7FF40B + 4 * n, 3); }
    m->disc_present = 1; m->disc_done = 0;
    uint64_t disc_due = 0; uint32_t disc_f = 0, disc_c = 0;
    // the images come in through the loader port (dc_sys ld_*), beat by beat, the non-zero ones; the CPU is held in reset until done
    std::vector<std::tuple<bool, uint32_t, uint64_t>> ldq;           // main?, byte address, beat
    // (as dc_loader does: a word at a time, in both halves of the beat, with the byte enables of its own half)
    auto ldpush = [&](bool mn, uint32_t a, uint64_t d) {
        uint32_t lo = (uint32_t)d, hi = (uint32_t)(d >> 32);
        if (lo) ldq.push_back({mn, a, (uint64_t)lo << 32 | lo}); if (hi) ldq.push_back({mn, a | 4, (uint64_t)hi << 32 | hi}); };
    for (uint32_t a = 0; a < (2u << 20); a += 8) { uint64_t d; memcpy(&d, &rom[a], 8); ldpush(false, a, d); }
    for (uint32_t a = 0; a < (16u << 20); a += 8) { uint64_t d; memcpy(&d, &ram[a], 8); ldpush(true, a, d); }
    size_t ldi = 0; bool ld_acc = false; m->run = 0; uint64_t run_cyc = 0;
    std::vector<uint16_t> snd(1 << 20, 0);
    long chip_err = 0;
    int snd_wait = -1; uint32_t snd_rng = 0, snd_acc = 0, snd_shown = 0; long nsmp = 0, nsnd = 0, snd_bad = 0;
#else
    m->rst_n = 0; m->man_rst_n = 1; m->sb_nrm_in = 0; m->sb_ext_in = 0; m->sb_err_in = 0; m->nmi_in = 0; m->x_irq_req = 0; m->x_irq_lvl = 0; m->x_irq_code = 0; m->dma_wr_req = 0; m->dma_wr_addr = 0; m->dma_wr_data = 0; m->dma_wr_be = 0xFF; m->dma_wr_burst = 1; m->dma_wr_last = 0; m->g2_s_req = 0; m->g2_s_sel = 0; m->g2_s_addr = 0; m->g2_s_wdata = 0;
    m->ram_rd_ready = 0; m->ram_rd_valid = 0; m->ram_wr_ready = 0; m->vram_rd_ready = 0; m->vram_rd_valid = 0;
    m->vram_wr_ready = 0; m->ext_rd_ready = 0; m->ext_rd_valid = 0; m->ext_wr_ready = 0;
    m->snd_ack = 0; m->snd_rdata = 0; m->cd_l = 0; m->cd_r = 0; m->rtc_set = 0; m->rtc_val = 0;
    // the sound RAM (16-bit words) with its own random wait of 0 to 3 clocks an access; the samples put out
    std::vector<uint16_t> snd(1 << 20, 0);
    int snd_wait = -1; uint32_t snd_rng = 12345 + seed, snd_acc = 0, snd_shown = 0; long nsmp = 0, nsnd = 0, snd_bad = 0;
#endif
    for (int i = 0; i < 8; i++) tick();
    m->rst_n = 1;
    RdChan cr, cv, ce;
    uint64_t cyc = 0; bool done = false; uint32_t exit_code = 0;
    long nrd[3] = {0, 0, 0}, nwr[3] = {0, 0, 0}, nv32[2] = {0, 0};      // (nv32: video-memory reads, write beats in the 32-bit view)
    auto chan = [&](RdChan &c, bool req, uint32_t addr, bool burst, std::vector<uint8_t> *mem, uint32_t mask,
                    bool &ready, bool &valid, uint64_t &data, bool &last, long &cnt) {      // (c.v32: video memory's view)
        // inputs for this clock
        ready = !c.busy && I(0, 3) != 0;
        valid = false; last = false; data = 0;
        if (c.busy && c.due <= cyc && I(0, 3) != 0) {
            uint32_t a = (c.addr + 8 * c.sent) & mask;
            if (mem) for (int b = 0; b < 8; b++) data |= (uint64_t)(*mem)[c.v32 ? a + b : v64to32(a + b)] << (8 * b);
            valid = true; last = c.sent == c.beats - 1;
        }
        (void)req; (void)addr; (void)burst; (void)cnt;
    };
    long vnz = 0;                               // picture pixels that are not black (the read-out shows the texture block)
    while (!done && cyc < maxcyc) {
        bool rr, rv, rl, vr, vv, vl, er, ev, el; uint64_t rd, vd, ed;
#ifndef SYS
        chan(cr, 0, 0, 0, &ram, (16 << 20) - 1, rr, rv, rd, rl, nrd[0]);
#endif
        chan(cv, 0, 0, 0, &vram, (8 << 20) - 1, vr, vv, vd, vl, nrd[1]);
#ifndef SYS
        chan(ce, 0, 0, 0, &rom, (2 << 20) - 1, er, ev, ed, el, nrd[2]);
        if (ce.busy && ce.addr >= (2u << 20)) ed = 0;
        m->ram_rd_ready = rr; m->ram_rd_valid = rv; m->ram_rd_data = rd; m->ram_rd_last = rl;
#endif
        m->vram_rd_ready = vr; m->vram_rd_valid = vv; m->vram_rd_data = vd; m->vram_rd_last = vl;
#ifndef SYS
        m->ext_rd_ready = er; m->ext_rd_valid = ev; m->ext_rd_data = ed; m->ext_rd_last = el;
        m->ram_wr_ready = I(0, 3) != 0;
#endif
        m->vram_wr_ready = I(0, 3) != 0;
#ifndef SYS
        m->ext_wr_ready = I(0, 3) != 0;
#endif
        m->rtc_set = cyc == 20; m->rtc_val = 0x5A5A1234;
#ifdef SYS
        if (ld_acc) { m->ld_req = 0; ldi++; ld_acc = false; }
        if (ldi < ldq.size()) {                             // one beat at a time, random gaps
            if (!m->ld_req && I(0, 2) != 0) { auto &e = ldq[ldi]; m->ld_req = 1; m->ld_main = std::get<0>(e); m->ld_addr = std::get<1>(e) >> 3; m->ld_data = std::get<2>(e); m->ld_be = (std::get<1>(e) & 4) ? 0xF0 : 0x0F; }
        } else { m->ld_req = 0; if (!m->run) run_cyc = cyc; m->run = 1; }
        if (m->disc_req) { disc_f = m->disc_fad; disc_c = m->disc_cnt; disc_due = cyc + 300; }     // the bridge fetches sectors
        m->disc_done = disc_due && cyc == disc_due;
        if (m->disc_done) {
            for (uint32_t s2 = 0; s2 < disc_c; s2++) for (uint32_t i = 0; i < 2352; i++)
                chip.wr8_aux(0x800000 + ((disc_f + s2) & 1023) * 2352 + i, (uint8_t)((disc_f + s2) * 131 + i * 7 + (i >> 8) * 13 + (i >> 4) * 5));
            disc_due = 0;
        }
        { uint16_t dq = 0;                                  // the SDRAM chip sees the pads as the controller drove them
          chip.step((long)cyc, m->pad_cke, m->pad_ras_n, m->pad_cas_n, m->pad_we_n, m->pad_ba, m->pad_a, m->pad_dqm, m->pad_dq_oe, m->pad_dq_o, dq,
                    [&](const char *e) { if (chip_err++ < 10) printf("cyc %llu: SDRAM chip: %s\n", (unsigned long long)cyc, e); });
          m->pad_dq_i = dq; }
        m->clk = 0; m->eval();
        if (m->ld_req && m->ld_ready) ld_acc = true;
#else
        m->snd_ack = 0;
        m->clk = 0; m->eval();
        if (m->snd_req) {
            uint32_t acc = m->snd_addr | m->snd_we << 20 | m->snd_be << 21 | (m->snd_we ? m->snd_wdata : 0) << 23;
            if (snd_wait < 0) { snd_rng = snd_rng * 1664525u + 1013904223u; snd_wait = (snd_rng >> 24) & 3; snd_acc = acc; }
            else if (acc != snd_acc) snd_bad++;                 // an access shown must stay until its answer
            if (snd_wait == 0) { m->snd_ack = 1; m->snd_rdata = snd[m->snd_addr]; m->eval(); }
            snd_shown = 1;
        } else { if (snd_shown && snd_wait >= 0) snd_bad++; snd_shown = 0; }
#endif
        if (m->vid_ce && m->vid_de && m->vid_rgb) vnz++;
#ifdef TBDBG
        { auto *r = m->rootp->dc_top; static long nb = 0, np = 0, nw = 0;
          if (r->wr_req && r->wr_ready && (r->wr_addr >> 26) == 4 && nw++ < 40)
            printf("%8llu cpu wr %08x burst %d last %d\n", (unsigned long long)cyc, r->wr_addr, r->wr_burst, r->wr_last);
          if (r->ta_valid && r->ta_ready) { nb++; if (r->ta_last) np++;
            if (nb < 40) printf("%8llu ta beat area %d last %d data %016llx\n", (unsigned long long)cyc, r->ta_area, r->ta_last, (unsigned long long)r->ta_data); }
          if (cyc % 200000 == 0) printf("%8llu ta beats %ld packets %ld cmd_v %d endq_w %d\n", (unsigned long long)cyc, nb, np, r->u_gpu__DOT__cmd_v, r->u_gpu__DOT__endq_w); }
#endif
        // sample the handshakes
        auto rdacc = [&](RdChan &c, bool beat, bool req, bool ready, uint32_t addr, bool burst, long &cnt, int lbeats = 4) {
            if (beat) { c.sent++; if (c.sent == c.beats) c.busy = false; }
            if (req && ready) { c.busy = true; c.addr = addr & ~7u; c.beats = burst ? lbeats : 1; c.sent = 0; c.due = cyc + 1 + I(0, lat); cnt++; }
        };
#ifndef SYS
        rdacc(cr, rv, m->ram_rd_req, rr, (uint32_t)m->ram_rd_addr << 3, m->ram_rd_burst, nrd[0]);
#endif
        if (m->vram_rd_req && vr) { cv.v32 = m->vram_rd_v32; nv32[0] += cv.v32; }
        rdacc(cv, vv, m->vram_rd_req, vr, ((uint32_t)m->vram_rd_addr << 3) & ~(m->vram_rd_long && m->vram_rd_v32 ? 8u : 0u), m->vram_rd_burst, nrd[1], m->vram_rd_long ? (m->vram_rd_v32 && (m->vram_rd_addr & 1) ? 12 : 32) : 4);   // a long read with bit 3 set: 12 beats (dc_vmem)
#ifndef SYS
        rdacc(ce, ev, m->ext_rd_req, er, (uint32_t)m->ext_rd_addr << 3, m->ext_rd_burst, nrd[2]);
#endif
        auto wrb = [&](std::vector<uint8_t> &mem, uint32_t a, uint64_t d, uint32_t be) {
            for (int b = 0; b < 8; b++) if ((be >> b) & 1) mem[a + b] = (d >> (8 * b)) & 0xFF;
        };
#ifndef SYS
        if (m->ram_wr_req && m->ram_wr_ready) { wrb(ram, ((uint32_t)m->ram_wr_addr << 3) & 0xFFFFFF, m->ram_wr_data, m->ram_wr_be); nwr[0]++; }
#endif
        if (m->vram_wr_req && m->vram_wr_ready) {
            uint32_t a = (uint32_t)m->vram_wr_addr << 3; nwr[1]++; nv32[1] += m->vram_wr_v32;
            for (int b = 0; b < 8; b++) if ((m->vram_wr_be >> b) & 1) vram[vidx(m->vram_wr_v32, a + b)] = (m->vram_wr_data >> (8 * b)) & 0xFF;
        }
#ifndef SYS
        if (m->snd_req) {
            if (m->snd_ack) {
                uint16_t mk = (m->snd_be & 1 ? 0x00FF : 0) | (m->snd_be & 2 ? 0xFF00 : 0);
                if (m->snd_we) snd[m->snd_addr] = (snd[m->snd_addr] & ~mk) | (m->snd_wdata & mk);
                snd_wait = -1; nsnd++;
            } else snd_wait--;
        }
#endif
        if (m->aud_valid) nsmp++;
#ifndef SYS
#endif
#ifdef SYS
        if (m->exit_v) { done = true; exit_code = m->exit_code; }
#else
        if (m->ext_wr_req && m->ext_wr_ready) {
            uint32_t a = (uint32_t)m->ext_wr_addr << 3; nwr[2]++;
            if (verbose) printf("%8llu ext write %08x %016llx %02x\n", (unsigned long long)cyc, a, (unsigned long long)m->ext_wr_data, m->ext_wr_be);
            if (a == 0x1FFF0000) { done = true; exit_code = (m->ext_wr_be & 0x0F) ? (uint32_t)m->ext_wr_data : (uint32_t)(m->ext_wr_data >> 32); }
        }
#endif
#if defined(SYS) && defined(PULLSYS)
        {   // macro PADS_PULL: the answer of dc_padpull (the APF side): the word of port A's inputs after 6 clocks, ports B-D have no controller
            static int plcnt = -1, plport = 0;
            if (m->pl_start) { plcnt = 6; plport = m->pl_port; m->pl_valid = 0; }
            else if (plcnt > 0) plcnt--;
            else if (plcnt == 0) {
                m->pl_valid = 1; plcnt = -1;
                m->pl_dat = ((uint64_t)m->pad_btn << 48) | ((uint64_t)m->pad_lt << 40) | ((uint64_t)m->pad_rt << 32) | ((uint64_t)m->pad_jx << 24) | ((uint64_t)m->pad_jy << 16) | 0x8080;
                m->pl_conn = plport == 0;
            }
        }
#endif
        m->clk = 1; m->eval(); main_time += 2; cyc++;
    }
    for (int k = 0; k < 100; k++) tick();
#ifdef SYS
    for (uint32_t a = 0; a < (16u << 20); a++) ram[a] = chip.rd8_main(a);                           // what the chip holds, back
    for (uint32_t w = 0; w < (1u << 20); w++) snd[w] = chip.mem[SdramChip::k_snd(w)];
#endif
    int errors = 0;
#ifdef SYS
    if (chip_err) { printf("%ld SDRAM chip rule violations\n", chip_err); errors++; }
#endif
    if (!done) { printf("timeout\n"); errors++; }
    else if (exit_code) { printf("program failed check %u\n", exit_code); errors++; }
    long bad = 0;
    for (uint32_t a = 0; a < (8u << 20); a++) if ((a & 0x3FFFFF) >= 0x2000 && vram[a] != expect[a]) {     // (the start of each bank is the program's)
        if (bad < 8) printf("vram %06x: %02x, expected %02x\n", a, vram[a], expect[a]);
        bad++;
    }
    if (bad) errors++;
    // words the program read back (64-bit view from fb0's word there: the two banks alternate; 32-bit view from fb0)
    int rbad = 0;
    for (int i = 0; i < 16; i++) if (r32(ram, 0x1E0020 + 4 * i) != r32(expect, v64to32(fb0_64 + 4 * i))) rbad++;
    for (int i = 0; i < 8; i++) if (r32(ram, 0x1E0060 + 4 * i) != r32(expect, fb0_32 + 4 * i)) rbad++;
    if (rbad) { printf("%d words read back by the program differ\n", rbad); errors++; }
    // the read-out ran while the frame was rendered (it shares the video-memory read channel): it showed something and
    // never lacked a pixel. Its pixels themselves are checked in sim/gpu (tb_gpu, tb_video), not here.
    if (done && (vnz < 500 || m->DUTCORE->U_GPU_UNDERFLOW)) {
        printf("read-out: %ld picture pixels not black, underflow %d\n", vnz, (int)m->DUTCORE->U_GPU_UNDERFLOW); errors++;
    }
    // the sound block: what the program and the sound CPU left in the sound RAM, a sample every 100 MHz / 44.1 kHz
    // clocks from reset, the port's protocol
    if (done && !exit_code) {
        static const struct { uint32_t w; uint16_t v; } SW[] = {{0x80, 0x3344}, {0x81, 0xBEEF}, {0x82, 0x5A88}, {0x83, 0x5566},
            {0x00, 0x1C02}, {0x01, 0xE3A0}, {0x08, 0x0001}, {0x09, 0xC0DE}, {0x100, 0x0001}, {0x101, 0xC0DE}};
        for (auto &e : SW) if (snd[e.w] != e.v) { printf("sound RAM word %05x: %04x, expected %04x\n", e.w, snd[e.w], e.v); errors++; }
#ifdef SYS
        long want = (long)((cyc - run_cyc) * 441 / 1000000);
#else
        long want = (long)(cyc * 441 / 1000000);
#endif
        if (labs(nsmp - want) > 2) { printf("%ld samples, expected %ld\n", nsmp, want); errors++; }
    }
    if (snd_bad) { printf("the sound RAM's port changed or dropped an access %ld times\n", snd_bad); errors++; }
    printf("sound: %ld samples, %ld sound RAM accesses\n", nsmp, nsnd);
#ifdef SYS
    // the Pocket's read-back of the two nonvolatile images (the flash at aux 0x200000 and the memory card at 0x220000, 128 KiB each) through the loader's read
    // port (lr_*, dc_loader): every beat must be what the chip holds, with the program's flash and card writes in it
    long rb_bad = 0, rb_n = 0;
    uint64_t rcyc = cyc;
    auto rtick = [&]() { uint16_t dq = 0; chip.step((long)rcyc++, m->pad_cke, m->pad_ras_n, m->pad_cas_n, m->pad_we_n, m->pad_ba, m->pad_a, m->pad_dqm, m->pad_dq_oe, m->pad_dq_o, dq, [&](const char *){ chip_err++; }); m->pad_dq_i = dq; tick(); };
    for (uint32_t base : {0x200000u, 0x220000u}) for (uint32_t a = base; a < base + 0x20000; a += 8) {
        m->lr_req = 1; m->lr_main = 0; m->lr_addr = a >> 3;
        int guard = 0; while (!m->lr_ready && guard++ < 100000) { rtick(); m->eval(); }
        rtick(); m->lr_req = 0;
        guard = 0; while (!m->lr_valid && guard++ < 100000) rtick();
        uint64_t want = 0; for (int i = 0; i < 8; i++) want |= (uint64_t)chip.rd8_aux(a + i) << (8 * i);
        if (m->lr_data != want) { if (rb_bad < 4) printf("read-back %06x: %016llx, chip %016llx\n", a, (unsigned long long)m->lr_data, (unsigned long long)want); rb_bad++; }
        rb_n++;
    }
    printf("read-back through the loader's read port: %ld beats, %ld differ\n", rb_n, rb_bad);
    if (rb_bad) errors++;
#endif
    uint32_t rcount = r32(ram, 0x1E0000), vcount = r32(ram, 0x1E0004);
    if (tamode && done) {
        uint32_t lc = r32(ram, 0x1E0014), opb = r32(ram, 0x1E0018), itp = r32(ram, 0x1E001C);
        if ((int)lc != lwant) { printf("list-end interrupts counted %u, expected %d\n", lc, lwant); errors++; }
        if (opb != tam1.next_opb * 4 || itp != tam1.itp * 128) {
            printf("TA_NEXT_OPB %08x (model %08x), TA_ITP_CURRENT %08x (model %08x)\n", opb, tam1.next_opb * 4, itp, tam1.itp * 128); errors++;
        }
    }
    printf("volumes %ld (%ld pixels inside one, %ld shadowed, scale %d%s), punch-through %ld passes, %ld pixels, %ld failed the alpha test\n",
           nvol, ninvol, nshd, shsc, shen ? "" : ", off", nptpass, nptpix, nptfail);
    printf("dc_top seed %d: mode %d%s, %s, %d tiles, %d triangles (%d textured), %ld bytes copied, %zu packets, %llu cycles, render-done irq %u, vblank irq %u, "
           "reads ram/vram/ext %ld/%ld/%ld, writes %ld/%ld/%ld, video memory in the 32-bit view %ld reads %ld beats, exit %u: %s (%ld bytes differ)\n",
           seed, mode, rtt ? " to a texture" : "", tamode ? "TA" : walker ? "walker" : "commands", ntiles, nrec, textured, copied, tamode ? strm.size() / 8 : cmds.size(), (unsigned long long)cyc, rcount, vcount, nrd[0], nrd[1], nrd[2],
           nwr[0], nwr[1], nwr[2], nv32[0], nv32[1], exit_code, errors ? "FAIL" : "PASS", bad);
    delete m;
    return errors ? 1 : 0;
}
