// tb_gpu.cpp : gpu_top end to end. Registers, interim ISP commands through the TA port, the ISP, the TSP front end
// (parameter records and textures read from a model of video memory with random latency), the TSP back end and the
// write-back, against the C++ models (isp_model.h, front_model.h, tsp_model.h). The testbench plays the TA: every
// triangle's ISP command and its TSP record come from the same float triangle (random u, v, colours, TSP and texture
// words).    Vgpu_top +seed=N +tiles=N
// Video memory is one 8 MiB array indexed by the address in the 32-bit view (region array, lists, records and frame
// buffers are where the registers say); a request in the 64-bit view (textures, a render to a texture) goes through
// the banks' interleave (v64to32). The layout keeps the two apart as software does: the 32-bit view's users in the
// first 0x280000 bytes of bank 0 and 0x400000-0x67FFFF of bank 1, textures from 0x500000 of the 64-bit view up.
#include "Vgpu_top.h"
#include "Vgpu_top___024root.h"
#include "video_model.h"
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
#include "ta_model.h"
static vluint64_t main_time = 0;
double sc_time_stamp() { return main_time; }

struct Cmd { std::vector<uint64_t> beats; };
// byte address of the 64-bit view -> of the 32-bit view (the two banks interleave by 32-bit word in the 64-bit view)
static uint32_t v64to32(uint32_t a) { return ((a >> 2) & 1) << 22 | ((a >> 3) << 2 & 0x3FFFFC) | (a & 3); }
struct View64 {                                 // the memory as the 64-bit view shows it
    const std::vector<uint8_t> &v;
    uint8_t operator[](uint32_t a) const { return v[v64to32(a & 0x7FFFFF)]; }
    size_t size() const { return v.size(); }
};
static void put(std::vector<uint64_t> &w, int lo, int n, uint64_t v) {
    for (int b = 0; b < n; b++) if ((v >> b) & 1) w[(lo + b) >> 6] |= 1ull << ((lo + b) & 63);
}

// the YUV converter (gpu_yuv): YUV420 macroblocks, 48 beats each (U, V, four blocks of Y), to UYVY texture data in the
// 64-bit view; TA_YUV_TEX_BASE, TA_YUV_TEX_CTRL (macroblocks a row - 1, rows - 1, bit 16: a texture a macroblock)
// -DYUV2 (gpu_top with YUV = 2: no YUV in the texel decoders, gpu_yuv_stub): no YUV422 textures in the scenes, and the converter writes nothing
#ifdef YUV2
#define PICKFMT() ([&]() { int f = I(0, 6); return f == 3 ? 2 : f; })()
#else
#define PICKFMT() I(0, 6)
#endif
struct YuvModel {
    uint32_t base = 0; int usz = 0, vsz = 0, tex = 0, n = 0, mx = 0, my = 0, idx = 0, cnt = 0, irqs = 0; bool fin = false;
    uint8_t u[64], v[64];
    void restart() { n = mx = my = idx = cnt = 0; fin = false; }
    void beat(uint64_t d, std::vector<uint8_t> &mem) {
        if (n < 16) { if (fin) { fin = false; cnt = 0; } for (int b = 0; b < 8; b++) (n < 8 ? u : v)[(n & 7) * 8 + b] = (uint8_t)(d >> (8 * b)); }
        else {
            int blk = (n - 16) / 8, r = (n - 16) % 8 + (blk / 2) * 8, h = blk & 1;
            uint32_t rowb = tex ? 32 : (usz + 1) * 32;
            uint32_t a = (tex ? base + idx * 512 : base + my * 16 * rowb + mx * 32) + r * rowb + h * 16;
            for (int j = 0; j < 8; j++) {
                int c = (r / 2) * 8 + h * 4 + j / 2;
                mem[v64to32((a + 2 * j) & 0x7FFFFF)] = (j & 1) ? v[c] : u[c];
                mem[v64to32((a + 2 * j + 1) & 0x7FFFFF)] = (uint8_t)(d >> (8 * j));
            }
        }
        if (++n < 48) return;
        n = 0; cnt++; idx++;
        if (mx != usz) mx++;
        else { mx = 0; if (my != vsz) my++; else { my = 0; idx = 0; fin = true; irqs++; } }
    }
};

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = 1, ntiles = 12, walker = 0, tamode = 0;
    for (int i = 1; i < argc; i++) { sscanf(argv[i], "+seed=%d", &seed); sscanf(argv[i], "+tiles=%d", &ntiles); sscanf(argv[i], "+walker=%d", &walker); sscanf(argv[i], "+ta=%d", &tamode); }
    if (tamode) walker = 1;
    // +ta=1: the scene is a parameter stream on the TA port's polygon area; the tile accelerator (gpu_ta, against
    // ta_model.h) writes the records and the object lists, the testbench the region array, then STARTRENDER. A second
    // stream, to other addresses, goes in while the first frame is rendered (the two share the write channel)
    // +walker=1: the testbench writes ISP records, object lists and the region array to video memory and starts the
    // render with STARTRENDER (the object-list walker); else it sends interim ISP commands on the TA port
    std::mt19937_64 rng(seed);
    auto U = [&](double a, double b) { return std::uniform_real_distribution<double>(a, b)(rng); };
    auto I = [&](int a, int b) { return std::uniform_int_distribution<int>(a, b)(rng); };
    Vgpu_top *m = new Vgpu_top;
    std::vector<uint8_t> vram(8 << 20, 0), expect(8 << 20, 0);
    View64 tex64{vram};
    for (auto &b : vram) b = (uint8_t)rng();
    std::vector<uint32_t> pal(1024);
    for (auto &p : pal) p = (uint32_t)rng();
    int pf = I(0, 3), txstride = I(1, 31);
    // the sync generator and the frame-buffer read-out against video_model.h, on every clock
    VideoModel vmod; vmod.vram = vram.data();
    long verr = 0, vpics = 0, vticks = 0; bool rgb_ok = true;
    auto vfail = [&](const char *what, uint32_t got, uint32_t exp) {
        if (verr++ < 8) printf("video: %s %x, expected %x (pixel enable %ld, hc %u vc %u)\n", what, got, exp, vticks, vmod.hc, vmod.vc);
    };
    auto tick = [&]() {
        m->clk = 0; m->eval(); main_time++; m->clk = 1; m->eval(); main_time++;
        if (m->rst) return;
        bool ce = vmod.ce, armed0 = vmod.armed;
        vmod.clock();
        if (ce) { vmod.tick(); vticks++; if (vmod.armed && !armed0) rgb_ok = true; }
        if (m->vid_ce != ce) vfail("vid_ce", m->vid_ce, ce);
        if (m->irq_vblank_in != (ce && vmod.o_vin)) vfail("irq_vblank_in", m->irq_vblank_in, ce && vmod.o_vin);
        if (m->irq_vblank_out != (ce && vmod.o_vout)) vfail("irq_vblank_out", m->irq_vblank_out, ce && vmod.o_vout);
        if (m->irq_hblank != (ce && vmod.o_hbi)) vfail("irq_hblank", m->irq_hblank, ce && vmod.o_hbi);
        if (!ce) return;
        if (m->vid_hs != vmod.o_hs || m->vid_vs != vmod.o_vs || m->vid_de != vmod.o_de || m->vid_field != vmod.o_field || m->vid_il != vmod.o_il)
            vfail("syncs {hs, vs, de, field, il}", m->vid_hs << 4 | m->vid_vs << 3 | m->vid_de << 2 | m->vid_field << 1 | m->vid_il,
                  vmod.o_hs << 4 | vmod.o_vs << 3 | vmod.o_de << 2 | vmod.o_field << 1 | vmod.o_il);
        if (rgb_ok) { if (m->vid_rgb != vmod.o_rgb) vfail(vmod.o_pic ? "picture pixel" : "pixel", m->vid_rgb, vmod.o_rgb); vpics += vmod.o_pic; }
    };
    m->rst = 1; m->ta_valid = 0; m->reg_we = 0; m->reg_re = 0; m->vm_wr_ready = 0; tick(); tick(); m->rst = 0;
    for (int k = 0; k < 300; k++) tick();       // the ISP's sweep after reset
    auto wreg = [&](int off, uint32_t v) { m->reg_we = 1; m->reg_addr = off >> 2; m->reg_wdata = v; tick(); m->reg_we = 0; };
    // a register of the sync generator or the read-out: written in the clock after a pixel enable (docs/gpu.md 5g)
    auto wregv = [&](int off, uint32_t v) { while (!m->vid_ce) tick(); vmod.write(off, v); wreg(off, v); };
    auto rreg = [&](int off) { m->reg_re = 1; m->reg_addr = off >> 2; tick(); m->reg_re = 0; m->eval(); return (uint32_t)m->reg_rdata; };
    int errors = 0;
    if (rreg(0) != 0x17FD11DB) { printf("ID register %08x\n", rreg(0)); errors++; }
    int mode = I(0, 6), dither = I(0, 1), kval = I(0, 255), kbit = kval >> 7, athr = I(0, 255);
#ifdef NO888P
    if (mode == 4) mode = 5;                    // (the Pocket's build, not NO_CUTS: no 24-bit packed write-back)
#endif
    int bpp = mode >= 5 ? 4 : mode == 4 ? 3 : 2;
    // the clip rectangle of the frame buffer: everything, or part of it
    int cx0 = 0, cx1 = 2047, cy0 = 0, cy1 = 1023;
    if (I(0, 2) == 0) { cx0 = I(0, 400); cx1 = cx0 + I(0, 400); cy0 = I(0, 300); cy1 = cy0 + I(0, 300); }
    int ftx = 0, fty = 0, tail = 0;
    int wf2 = I(0, 3) == 0;                     // the render goes to FB_W_SOF2
    // now and then a render to a texture (FB_W_SOF bit 24: the address is in the 64-bit view); not with the TA's scenes,
    // whose areas leave no room for it. The register that is not used has the other view's bit
    int rtt = !tamode && I(0, 3) == 0;
    uint32_t stride8 = 640 * bpp / 8 + I(0, 4), sof = (rtt ? 0x200000 : 0x400000) + 8 * I(0, 1000), sof_other = 0x600000 + 8 * I(0, 1000);
    uint32_t sof_r = sof | (uint32_t)rtt << 24, sof_other_r = sof_other | (uint32_t)!rtt << 24;
    auto fa = [&](uint32_t a) { return rtt ? v64to32(a) : a; };
    // the background. With the walker: a plane as software writes it (32-bit view, at PARAM_BASE + 4 * the tag's
    // address, the megabyte sum wrapping), in the gap between the region array and the megabyte's end; its instruction
    // words say textured, 16-bit UV and the blend at random, its vertices have skip words, the tag starts at any vertex.
    // Without it (interim commands, no STARTRENDER): ISP_BACKGND_T's low 24 bits are the colour
    uint32_t bgcol = (uint32_t)rng() & 0xFFFFFF, bgpb = 0;
    fm::Out bgout = fm::front_bg(0xFF000000u | bgcol, 0x20100000);
    if (walker) {
        uint32_t pa = 0x0FC000 + 4 * I(0, 256);
        int kos = I(0, 3) == 0;                 // KallistiOS's: untextured, no skip, opaque
        auto pw = [&](int i, uint32_t v) { for (int b = 0; b < 4; b++) vram[pa + 4 * i + b] = (uint8_t)(v >> (8 * b)); };
        if (kos) { pw(0, 0x90800000); pw(1, 0x20800440); pw(2, 0); }
        bgpb = (uint32_t)I(0, 7) << 20 | ((uint32_t)rng() & 0xFF0FFFFF);
        bgcol = (kos ? 0 : I(0, 7)) << 24 | (((pa - (bgpb & 0x700000)) & 0x7FFFFF) >> 2) << 3 | (kos ? 0 : I(0, 7)) | ((uint32_t)rng() & 0xF8000000);
        if (kos) bgcol = (bgcol & 0x07FFFFFF) | 0x01000000;
        bgout = fm::front_bg_plane(vram, bgpb, bgcol);
    }
    float bgf = (float)U(1e-4, 1e-3); uint32_t bgz; memcpy(&bgz, &bgf, 4);
    wreg(0x048, mode | dither << 3 | kval << 8 | athr << 16);
    wreg(0x068, cx1 << 16 | cx0); wreg(0x06C, cy1 << 16 | cy0);
    wreg(0x0F4, wf2 ? 0x60400 : I(0, 1) ? 0x20400 : 0x400);
    wreg(0x04C, stride8); wreg(0x060, wf2 ? sof_other_r : sof_r); wreg(0x064, wf2 ? sof_r : sof_other_r);
    // a small video mode (200 x 40 pixels a frame, or two fields of 20.5 lines) showing 160 pixels by 26 lines of a part
    // of the memory that nothing writes, while the scene is rendered: the read-out shares the read channel
    int vil = I(0, 2) == 0, vdepth = I(0, 3), vclk = I(0, 3) != 0, vpd = !vclk && I(0, 1);
#ifdef NO888P
    if (vdepth == 2) vdepth = 1;                // (no 24-bit packed read-out either: 565, the smaller window)
#endif
    uint32_t vsof = 0x700000 + 4 * I(0, 10000);
    int vxs = (vdepth == 3 ? 160 : vdepth == 2 ? 120 : 80) / (vpd ? 2 : 1) - 1;
    wregv(0x0D8, (vil ? 40 : 39) << 16 | 199); wregv(0x0D0, 0x100 | vil << 4); wregv(0x0D4, 20 << 16 | 190);
    wregv(0x0DC, (vil ? 6 : 3) << 16 | (vil ? 36 : 36)); wregv(0x0E0, 0x07F1930F); wregv(0x0CC, 3 << 16 | 36);
    wregv(0x0C8, 190 << 16 | I(0, 2) << 12 | I(1, 30)); wregv(0x040, (uint32_t)rng() & 0xFFFFFF);
    wregv(0x0E8, vpd << 8); wregv(0x0EC, 25); wregv(0x0F0, 4 << 16 | 4);
    wregv(0x050, vsof); wregv(0x054, vsof + 4 * (vxs + 1)); wregv(0x05C, (vil ? vxs + 2 : 1) << 20 | (vil ? 12 : 25) << 10 | vxs);
    wregv(0x044, vclk << 23 | I(0, 7) << 4 | vdepth << 2 | 1);
    wreg(0x088, bgz); wreg(0x08C, bgcol); wreg(0x020, bgpb);
    uint32_t fogc = (uint32_t)rng() & 0xFFFFFF, fogcv = (uint32_t)rng() & 0xFFFFFF;
    fm::fogcfg.den = (I(0, 15) ? I(1, 255) : 0) << 8 | (I(-3, 19) & 0xFF);
    for (auto &e : fm::fogcfg.tab) e = (uint16_t)rng();
    int aref = I(0, 255);
    wreg(0x0B0, fogc); wreg(0x0B4, fogcv | (uint32_t)I(0, 255) << 24); wreg(0x0B8, fm::fogcfg.den | (uint32_t)I(0, 65535) << 16);
    for (int i = 0; i < 128; i++) wreg(0x200 + 4 * i, fm::fogcfg.tab[i] | (uint32_t)I(0, 65535) << 16);
    wreg(0x11C, aref); wreg(0x0E4, txstride); wreg(0x108, pf);
    // FPU_SHAD_SCALE: the modifier volumes' shadow (intensity mode on or off, the scale; 255 is 1)
    int shen = I(0, 3) != 0, shsc = I(0, 3) ? I(0, 255) : 255, shadf = shsc + (shsc >> 7);
    wreg(0x074, (uint32_t)I(0, 65535) << 9 | shen << 8 | shsc);
    long nvolw = 0, nvface = 0, nvoid = 0, nshd = 0, ninvol = 0;
    for (int i = 0; i < 1024; i++) wreg(0x1000 + 4 * i, pal[i]);
    auto mkpx = [&](const fm::Out &o, int p, int shf = 256) {
        Px x{}; x.shf = shf;
        for (int k = 0; k < 4; k++) x.t[k] = o.t[k];
        x.fu = o.fu; x.fv = o.fv; x.base = o.base; x.off = o.off; x.fogf = o.fogf; x.tex = o.tex; x.inst = o.inst;
        x.ita = o.ita; x.ua = o.ua; x.offs = o.offs; x.fog = o.fog; x.fogv = o.fogv; x.sf = o.sf; x.df = o.df; x.at = 0; x.pix = p;
        return x;
    };
    // the TSP side of a triangle: its record (tag = address / 32), the float triangle it came from
    std::vector<fm::TRec> recs(tamode ? 1 << 17 : 1 << 15);
    int next_tag = 1, nrec = 0, next_blk = 1;
    auto mkrec = [&](const FTri &f) {
        fm::FVert v[3];
        for (int i = 0; i < 3; i++) {
            v[i].x = f.x[i]; v[i].y = f.y[i]; v[i].w1 = f.z[i]; v[i].u = U(-2, 2); v[i].v = U(-2, 2);
            v[i].base = (uint32_t)rng(); v[i].off = (uint32_t)rng();
        }
        if (I(0, 3) == 0) for (int i = 1; i < 3; i++) { v[i].base = v[0].base; v[i].off = v[0].off; }
        int mipm = I(0, 2) == 0, fmt = PICKFMT(), vq = fmt <= 4 && I(0, 3) == 0, usz = I(0, 7), vsz = mipm ? usz : I(0, 7);
        int scan = !vq && fmt <= 4 && I(0, 3) == 0;
        if (scan) mipm = 0;
        uint32_t tsp = ((uint32_t)rng() & ~0x3Fu) | usz << 3 | vsz;
        uint32_t tex = (uint32_t)((0x500000 + 8 * I(0, 0xA0000 / 8)) / 8) | (uint32_t)fmt << 27 | (uint32_t)vq << 30 | (uint32_t)mipm << 31;
        if (fmt >= 5) tex |= (uint32_t)I(0, 63) << 21; else tex |= (uint32_t)scan << 26 | (uint32_t)(scan && I(0, 1)) << 25;
        int tag = next_tag; next_tag += 3 + I(0, 2); nrec++;         // a record is 96 bytes: three tags
        if (walker) { tag = next_blk * 4 + 1; next_blk++; }         // a 128-byte block: ISP record, then the TSP record
        fm::ta_tsp(v, tsp, tex, getenv("NOTEX") ? 0 : I(0, 5) != 0, I(0, 1), recs[tag]);
        recs[tag].shd = I(0, 1);
        uint64_t b[12]; fm::pack(recs[tag], b);
        for (int i = 0; i < 12; i++) for (int k = 0; k < 8; k++) vram[tag * 32 + i * 8 + k] = (uint8_t)(b[i] >> (8 * k));
        return (uint32_t)tag;
    };
    std::vector<uint32_t> cbm[2] = {std::vector<uint32_t>(1024, 0), std::vector<uint32_t>(1024, 0)};
    if (rreg(0x060) != (wf2 ? sof_other_r : sof_r)) { printf("RENDER_ADDR reads %08x\n", rreg(0x060)); errors++; }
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
    struct TW { int tx, ty; std::vector<uint32_t> o, t, pt, mv, dmv; int rps, kp, nfb; };
    // the region array's entries: six words (with a punch-through list) or five. The tile accelerator's scene has
    // punch-through polygons: six words
    int type2 = tamode ? 1 : I(0, 1);
    // with five-word entries the word after an entry is the next entry's control word: read as a punch-through
    // pointer it names an address below 0x1000 (the tile's x and y). The records leave that room free, and it holds a
    // list (written with the region array) which must not be walked
    if (walker && !type2) next_blk = 33;
    // pre-sorted translucency (the walker's renders): the region entry's bit 29 with six-word entries, ISP_FEED_CFG's
    // bit 0 with five-word ones; the other one is set at random and means nothing
    int feedps = I(0, 1); int npstiles = 0; long npspix = 0;
    int nptpass = 0, maxpt = 0; long nptpix = 0, nptfail = 0, nptlate = 0;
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
    // ---- +ta=1: the scene as the tile accelerator's parameters
    std::vector<uint8_t> tamem;
    tam::TA tam1, tam2;
#ifdef NOMODVOL
    tam1.nomv = tam2.nomv = true;
#endif
    std::vector<uint32_t> strm1, strm2;
    std::vector<std::pair<int, int>> ttile;
    // with a clip rectangle, the first two tiles are the ones with its far and near corners (on the screen)
    auto corner = [&](int t, int &tx, int &ty) {
        if (cx1 != 2047 && t < 2) { tx = std::min(t ? cx0 : cx1, 639) / 32; ty = std::min(t ? cy0 : cy1, 479) / 32; }
    };
    auto fbits = [](double d) { float f = (float)d; uint32_t u; memcpy(&u, &f, 4); return u; };
    auto gen_scene = [&](tam::TA &T, std::vector<uint32_t> &st, uint32_t ispb, uint32_t olb, bool pt) {
        T.mem = &tamem; T.glob_clip = 19 | 14 << 16; T.alloc = 0;
        int words = 0;
        for (int l = 0; l < 5; l++) { int c = l == 1 ? (I(0, 3) ? I(1, 3) : 0) : l == 3 ? I(0, 1) : I(1, 3); T.alloc |= c << (4 * l); words += (4 << c) * (c ? 300 : 0); }
        T.ol_base = olb; T.next_opb_init = olb + words * 4; T.ol_limit = T.next_opb_init + 0x30000;
        T.isp_base = ispb; T.isp_limit = ispb + 0x38000; T.list_init();
        // the opaque modifier-volume list in most streams, anywhere among the others (its object pointer blocks are
        // missing in a scene of four: without them the list is not built)
        std::vector<int> lists = {0, 2}; if (I(0, 1)) std::swap(lists[0], lists[1]);
        if (pt) lists.push_back(4);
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
                int ns = l == 0 ? I(0, 6) : l == 4 ? I(0, 3) : I(0, 2);
                if (getenv("NOTRANS") && l == 2) ns = 0;
                for (int k = 0; k < ns; k++) {
                    int ct = I(0, 2), tex = getenv("NOTEX") ? 0 : I(0, 5) != 0, off = I(0, 1), gour = I(0, 3) != 0, u16 = I(0, 3) == 0;
                    int mipm = I(0, 2) == 0, fmt = PICKFMT(), vq = fmt <= 4 && I(0, 3) == 0, usz = I(0, 7), vsz = mipm ? usz : I(0, 7);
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
                    if (l == 4) sz = std::pow(2.0, U(3, 6));        // punch-through: large, so that layers overlap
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
    auto ta_regs = [&](tam::TA &T) {
        wreg(0x124, T.ol_base); wreg(0x128, T.isp_base); wreg(0x12C, T.ol_limit); wreg(0x130, T.isp_limit); wreg(0x13C, T.glob_clip);
        wreg(0x140, T.alloc); wreg(0x164, T.next_opb_init); wreg(0x144, 0x80000000u);
    };
    auto ta_rec = [&](tam::TA &T, uint32_t blk) {
        const tam::Tri &q = T.tris[blk - ((T.isp_base + 127) >> 7)];
        Rec r = q.s.isp; r.tag = blk * 4 + 1; r.cmp = q.cmp; r.zwd = q.zwd; recs[r.tag] = q.s.tsp; return r;
    };
    if (tamode) {
        for (int t = 0; t < ntiles; t++) { int tx = I(0, 19), ty = I(0, 14); corner(t, tx, ty); ttile.push_back({tx, ty}); }
        tamem = vram;
        gen_scene(tam1, strm1, 0x100000, 0x180000, true);       // bank 0, below the textures' image (from 0x280000)
        nrec = (int)tam1.tris.size();
    }
    // the region entry's bits 30 and 28 (the walker's renders of this testbench's own lists; docs/gpu.md 5.5c): a tile
    // whose depth is kept goes on from the depth buffer of the tile before, and its opaque pass draws its polygons
    // alone, over what the colour buffer holds; a tile that is not written back leaves its colours in the buffer, which
    // the next tile then uses. Half of the tiles after one that is not written back are its second pass: the same
    // tile, depth kept. Bit 28 means nothing in the last tile
    std::vector<uint32_t> zbk(1024, bgz); int cbi = 0, ptx = 0, pty = 0, nkeep = 0, nnf = 0, n2nd = 0; bool pnf = false;
    int ntile2 = 0, n1pix = 0, ndup = 0, n1fail = 0; long nslow = 0;
    auto build = [&](int ntl, bool second) {
        pnf = false; ntile2 += second ? ntl : 0;
        for (int t = 0; t < ntl; t++) {
            int tx = tamode ? ttile[t].first : I(0, 19), ty = tamode ? ttile[t].second : I(0, 14);
            corner(t, tx, ty);
            bool keep = false, nfb = false;
            bool onepix = second && !getenv("NO1PIX") && I(0, 1); int qx = onepix ? I(0, 31) : 0, qy = onepix ? (I(0, 1) ? 31 : I(0, 31)) : 0; n1pix += onepix;   // (the last row: its answer comes when all the tile has been read)
            if (walker && !tamode && !getenv("NOFLAGS")) {
                keep = t > 0 && I(0, 3) == 0; nfb = I(0, 3) == 0;
                if (pnf && t >= 2 && I(0, 1)) { keep = true; tx = ptx; ty = pty; n2nd++; }
            }
            bool nf = nfb && t != ntl - 1;
            nkeep += keep; nnf += nf; pnf = nf; ptx = tx; pty = ty;
            std::vector<uint32_t> olist, tlist, plist;
            double ox = tx * 32, oy = ty * 32;
            auto rtri = [&](bool trans, bool big = false) {
                FTri f; double sz = std::pow(2.0, big ? U(3, 6) : U(0, I(0, 9) < 7 ? 5 : 9)), cx = ox + U(-8, 40), cy = oy + U(-8, 40);
                for (int i = 0; i < 3; i++) { f.x[i] = cx + U(-sz, sz); f.y[i] = cy + U(-sz, sz); f.z[i] = std::pow(10.0, U(-3, 0.3)); }
                if (onepix && trans) {              // the tile's one pixel, wound either way
                    int s = I(1, 2);
                    f.x[0] = ox + qx + 0.1; f.y[0] = oy + qy + 0.1; f.x[s] = f.x[0] + 1.3; f.y[s] = f.y[0]; f.x[3 - s] = f.x[0]; f.y[3 - s] = f.y[0] + 1.3;
                }
                f.cmp = I(0, 4) ? 6 : I(0, 7); f.zwd = I(0, 7) == 0;
                f.tag = mkrec(f);
                return f;
            };
            mk(0, 0, 0, tx, ty, 0, 0, nullptr);
            std::vector<uint32_t> &zb = zbk, tg(1024, 0), zf(1024, 0); std::vector<uint8_t> hit(1024, 0);
            if (!keep) zb.assign(1024, bgz);
            mk(1, 0, 0, tx, ty, 0, 0, nullptr);
            std::vector<Rec> ops;
            if (tamode) for (uint32_t blk : tam1.lists[0][ty * 64 + tx]) ops.push_back(ta_rec(tam1, blk));
            else {
                int n = I(0, 30);
                for (int k = 0; k < n; k++) {
                    Rec r; if (!ta(rtri(false), r)) continue;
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
            std::vector<uint8_t> par(1024, 0), shd(1024, 0); std::vector<uint32_t> vlist, dlist;
            // (the volume list of a tile whose depth is kept is not walked)
            auto vface = [&](const Rec &r) { if (keep) return; raster(r, tx, ty, [&](int p, uint32_t z) {
                if (getenv("DBGT") && t == atoi(getenv("DBGT")) && p == atoi(getenv("DBGP")))
                    printf("EXP tile %d pix %d volume face tag %u z %08x against %08x: %s\n", t, p, r.tag, z, zb[p], zcmp(6, z, zb[p]) ? "counts" : "behind");
                if (zcmp(6, z, zb[p])) par[p] ^= 1; }); };
            auto vend = [&](int instr) { if (keep) return; for (int p = 0; p < 1024; p++) { shd[p] = (instr & 2) ? (shd[p] & ~par[p]) : (shd[p] | par[p]); par[p] = 0; } };
            if (tamode) {
                // every triangle of the list in the stream's order, whatever tiles the tile accelerator entered it in
                for (auto &ev : tam1.mvlog) { if (ev.first >= 0) vface(ta_rec(tam1, ev.first)); if (ev.second) vend(ev.second); if (ev.second && t == 0) nvolw++; }
                for (uint32_t w : tam1.lists[1][ty * 64 + tx]) { if ((w >> 16) & 1) nvoid++; else nvface++; }
            } else if (walker && !getenv("NOVOL")) {
                int nvl = I(0, 3);
                for (int k = 0; k < nvl; k++) {
                    int nf = I(1, 4), instr = I(0, 7) == 0 ? 3 : I(0, 3) ? 1 : 2; nvolw++;
                    for (int f = 0; f < nf; f++) {
                        FTri ft; double sz = std::pow(2.0, U(3, 6.5)), cx = ox + U(-8, 40), cy = oy + U(-8, 40);
                        for (int i = 0; i < 3; i++) { ft.x[i] = cx + U(-sz, sz); ft.y[i] = cy + U(-sz, sz); ft.z[i] = std::pow(10.0, U(-3, 0.3)); }
                        if (I(0, 9) == 0) { ft.x[1] = ft.x[0]; ft.y[1] = ft.y[0]; }     // no area: not kept
                        ft.tag = 0; ft.cmp = 0; ft.zwd = I(0, 1);
                        Rec r; bool kept = ta(ft, r), lastf = f == nf - 1, own = kept && I(0, 3) != 0;
                        // the last face carries the instruction, or a void entry behind it does (always when it is not kept);
                        // the record's third compare bit means nothing in a volume
                        if (kept) {
                            r.tag = next_blk * 4 + 1; next_blk++; r.cmp = (lastf && own ? instr : 0) | I(0, 1) << 2;
                            isp_rec(r); vlist.push_back((r.tag - 1) / 4); vface(r); nvface++;
                        }
                        if (lastf) { if (!own) { vlist.push_back(1u << 16 | (uint32_t)instr << 17); nvoid++; } vend(instr); }
                    }
                }
                // no volume in the tile: half the time the empty pointer's address is a list all the same, of one volume in
                // front of the whole tile, which must not be walked
                if (vlist.empty() && I(0, 1)) {
                    FTri ft; ft.x[0] = ox - 40; ft.y[0] = oy - 40; ft.x[1] = ox + 120; ft.y[1] = oy - 40; ft.x[2] = ox - 40; ft.y[2] = oy + 120;
                    for (int i = 0; i < 3; i++) ft.z[i] = 2.0;
                    ft.tag = 0; ft.cmp = 0; ft.zwd = 0;
                    Rec r; if (ta(ft, r)) { r.tag = next_blk * 4 + 1; next_blk++; r.cmp = 1; isp_rec(r); dlist.push_back((r.tag - 1) / 4); }
                }
            }
            std::vector<Rec> trs; int nt = I(0, 12); if (getenv("NOTRANS")) nt = 0;
            if (tamode) { nt = 0; for (uint32_t blk : tam1.lists[2][ty * 64 + tx]) trs.push_back(ta_rec(tam1, blk)); }
            for (int k = 0; k < nt; k++) { Rec r; if (ta(rtri(true), r)) { trs.push_back(r); if (walker) { isp_rec(r); tlist.push_back((r.tag - 1) / 4); } } }
            bool last_tile = t == ntl - 1;
            // colour buffer of the tile: opaque pass
            std::vector<uint32_t> &cb = cbm[cbi];
            auto tsp_out = [&](int p, uint32_t tag, uint32_t z) {
                return fm::front(recs[tag], tx * 32 + p % 32, ty * 32 + p / 32, z, tex64, pal, pf, txstride);
            };
            for (int p = 0; p < 1024; p++) {
                if (keep && !hit[p]) continue;
#ifdef NOMODVOL
                bool insh = false, sh = false;          // (built with MODVOL = 0: the volumes are dropped, no pixel is in shadow)
#else
                bool insh = hit[p] && shd[p] && !ops.empty(), sh = insh && shen && recs[tg[p]].shd;
#endif
                ninvol += insh; nshd += sh;
                Px x = mkpx(hit[p] ? tsp_out(p, tg[p], zf[p]) : bgout, p, sh ? shadf : 256); bool pass;
                if (getenv("DBGT") && t == atoi(getenv("DBGT")) && p == atoi(getenv("DBGP")))
                    printf("EXP tile %d pix %d tag %d base %08x off %08x tex %d inst %d ita %d ua %d offs %d fog %d sf %d df %d fogf %02x fu %d fv %d t %08x %08x %08x %08x dst %08x\n",
                           t, p, hit[p] ? (int)tg[p] : -1, x.base, x.off, x.tex, x.inst, x.ita, x.ua, x.offs, x.fog, x.sf, x.df, x.fogf, x.fu, x.fv, x.t[0], x.t[1], x.t[2], x.t[3], cb[p]);
                uint32_t o = shade(x, cb[p], fogc, fogcv, aref, pass); if (pass) cb[p] = o;
            }
            mk(3, trs.empty(), trs.empty() && last_tile, tx, ty, 0, 0, nullptr);
            // punch-through (the walker's renders): the nearest layer first; a pixel that passes the alpha test is written
            // with the layer's depth and leaves the later passes; another pass while a pixel failed and a layer is left
            std::vector<Rec> pts;
            if (tamode) for (uint32_t blk : tam1.lists[4][ty * 64 + tx]) pts.push_back(ta_rec(tam1, blk));
            else if (walker && type2 && !getenv("NOPT")) {
                int np = onepix ? I(2, 6) : I(0, 2) ? I(0, 10) : 0;
                for (int k = 0; k < np; k++) { Rec r; if (ta(rtri(true, true), r)) { pts.push_back(r); isp_rec(r); plist.push_back((r.tag - 1) / 4); } }
            }
            // (one pixel: the punch-through polygons are in the translucent list as well, behind its own: a layer whose
            // record and texels the front end has, right behind one it must fetch)
            if (onepix && !getenv("NODUP")) for (size_t k = 0; k < pts.size(); k++) { trs.push_back(pts[k]); tlist.push_back(plist[k]); ndup++; }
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
                        if (getenv("DBGT") && t == atoi(getenv("DBGT")) && p == atoi(getenv("DBGP")))
                            printf("EXP tile %d pix %d punch-through pass %d tag %d z %08x: %s, %08x over %08x\n", t, p, pass, (int)(ck[p] & 0xFFFFFF), (uint32_t)(ck[p] >> 24), ps ? "written" : "failed", o, cb[p]);
                        if (ps) { cb[p] = o; zb[p] = (uint32_t)(ck[p] >> 24); cv[p] = 0; nptlate += pass > 0; } else { fail = true; nptfail++; }
                    }
                    if (onepix && more && fail) n1fail++;
                    if (getenv("DBGPT")) { int nc = 0; for (int p = 0; p < 1024; p++) nc += cv[p]; printf("PT tile %d pass %d: %d left, more %d fail %d, aref %d\n", t, pass, nc, more, fail, aref); }
                    pv = cv; pk = ck; nptpass++; maxpt = std::max(maxpt, pass + 1);
                    if (!(more && fail)) break;
                }
            }
            // translucent: autosort (layers by depth, the farthest first; equal depths in the order of the tags) or
            // pre-sorted (layers in the list's order, whatever the depths)
            int rps = I(0, 1); bool presort = walker && (type2 ? rps : feedps);
            if (getenv("DBGPS")) { printf("PS tile %d (%d, %d) presort %d tags:", t, tx, ty, (int)presort); for (auto &r : trs) printf(" %u", r.tag); printf("\n"); }
            if (!trs.empty()) {
                std::vector<uint8_t> pv(1024, 0); std::vector<uint64_t> pk(1024, 0);
                npstiles += presort;
                for (int pass = 0;; pass++) {
                    std::vector<uint8_t> cv(1024, 0); std::vector<uint64_t> ck(1024, 0); bool more = false;
                    std::vector<uint32_t> ct(1024, 0), cz(1024, 0);
                    mk(1, 0, 0, tx, ty, 1, pass == 0, nullptr);
                    for (size_t k = 0; k < trs.size(); k++) {
                        Rec &r = trs[k];
                        mk(2, 0, 0, tx, ty, 0, 0, &r);
                        raster(r, tx, ty, [&](int p, uint32_t z) {
                            uint64_t key = presort ? (uint64_t)k : ((uint64_t)z << 24) | r.tag;
                            bool gtp = pass == 0 || (pv[p] && key > pk[p]), bet = !cv[p] || key < ck[p];
                            if (zcmp(r.cmp, z, zb[p]) && gtp) { if (!bet || cv[p]) more = true; if (bet) { cv[p] = 1; ck[p] = key; ct[p] = r.tag; cz[p] = z; } }
                        });
                    }
                    for (int p = 0; p < 1024; p++) if (cv[p]) {
                        Px x = mkpx(tsp_out(p, ct[p], cz[p]), p); bool ps;
                        uint32_t o = shade(x, cb[p], fogc, fogcv, aref, ps);
                        if (getenv("DBGT") && t == atoi(getenv("DBGT")) && p == atoi(getenv("DBGP")))
                            printf("EXP tile %d pix %d translucent pass %d tag %d z %08x: %08x over %08x\n", t, p, pass, (int)ct[p], cz[p], o, cb[p]);
                        if (ps) cb[p] = o;
                        npspix += presort;
                    }
                    mk(3, !more, !more && last_tile, tx, ty, 0, 0, nullptr);
                    pv = cv; pk = ck;
                    if (!more) break;
                }
            }
            // the tile in the frame buffer
            if (!nf) cbi ^= 1;
            for (int p = 0; p < 1024 && !nf; p++) {
                uint32_t v = pack(cb[p], p, mode, dither, athr, kbit);
                if (mode == 5) v = (v & 0xFFFFFF) | (uint32_t)kval << 24;
                int px = tx * 32 + p % 32, py = ty * 32 + p / 32;
                if (px < cx0 || px > cx1 || py < cy0 || py > cy1) continue;
                uint32_t a = sof + ((ty * 32 + p / 32) * stride8 * 8) + (tx * 32 + p % 32) * bpp;
                for (int b = 0; b < bpp; b++) fb_bytes.push_back({fa(a + b), (uint8_t)((v >> (8 * b)) & 0xFF)});
                if (t == 0 && p == 0) { ftx = tx; fty = ty; }
                pinfo[fa(a)] = {t, p, hit[p] ? (int)tg[p] : -1, cb[p]};
            }
            nrender += last_tile;
            if (walker) tiles_w.push_back({tx, ty, olist, tlist, plist, vlist, dlist, rps, keep, nfb});
        }
        if (walker) {
            // object lists at 0x0C0000 (blocks of eight entries, links, a random start inside the first block), region array
            uint32_t lp = 0x0C0000, ra = 0x0F0000 + 4 * I(0, 15);
            if (!tamode && next_blk * 128 > 0x0C0000) { printf("the records reach the object lists\n"); errors++; }
            auto w32 = [&](uint32_t a, uint32_t v) { for (int b = 0; b < 4; b++) vram[a + b] = (uint8_t)(v >> (8 * b)); };
            if (!type2) {                           // the list below 0x1000: one triangle in front of the whole screen
                FTri ft; ft.x[0] = -100; ft.y[0] = -100; ft.x[1] = 1500; ft.y[1] = -100; ft.x[2] = -100; ft.y[2] = 1200;
                for (int i = 0; i < 3; i++) ft.z[i] = 2.0;
                ft.tag = 0; ft.cmp = 0; ft.zwd = 0;
                Rec r; ta(ft, r); r.tag = next_blk * 4 + 1; next_blk++; r.cmp = 7; isp_rec(r);
                for (uint32_t a = 0; a < 0x1000; a += 4) w32(a, (r.tag - 1) / 4);
                w32(0x1000, 0xC0000000u);
            }
            // a list in blocks of 64 bytes: entries from a random word of the block, a link to a new block when the block
            // is full or at random
            auto mklist = [&](const std::vector<uint32_t> &l) {
                if (l.empty()) return 0x80000000u | (uint32_t)I(0, 0x7FFFFF);          // an empty list's address means nothing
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
                w32(ra, (uint32_t)w.ty << 8 | (uint32_t)w.tx << 2 | (uint32_t)w.rps << 29 | (uint32_t)w.kp << 30 | (uint32_t)w.nfb << 28 | (t + 1 == tiles_w.size() ? 0x80000000u : 0));
                if (tamode) {                       // the lists the tile accelerator made: list-major blocks from TA_OL_BASE
                    // (a list the stream never sent has no end marks in its blocks: its pointer says empty too)
                    auto lp0 = [&](int l) {
                        if (!tam1.opbn(l) || !tam1.irq[l]) return 0x80000000u | (uint32_t)I(0, 0x7FFFFF);
                        uint32_t a = tam1.ol_base;
                        for (int k = 0; k < l; k++) a += tam1.opbn_raw(k) * 300 * 4;
                        return a + (uint32_t)(w.ty * 20 + w.tx) * tam1.opbn(l) * 4;
                    };
                    w32(ra + 4, lp0(0)); w32(ra + 8, lp0(1)); w32(ra + 12, lp0(2)); w32(ra + 16, 0x80000000u);
                    if (getenv("DBGOL") && (int)t == atoi(getenv("DBGOL"))) for (int l = 0; l < 5; l++) {
                        uint32_t a = lp0(l); printf("OL tile %zu list %d at %08x (%d words a block):", t, l, a, tam1.opbn(l));
                        for (int n = 0; n < 40 && !(a >> 31); n++) {
                            uint32_t v = 0; for (int b = 0; b < 4; b++) v |= (uint32_t)tamem[(a & 0x7FFFFF) + b] << (8 * b);
                            printf(" %08x", v); if (v >> 30 == 3) break; if (v >> 31) a = v & 0xFFFFFF; else a += 4;
                        }
                        printf("\n");
                    }
                    w32(ra + 20, lp0(4));
                } else {
                w32(ra + 4, mklist(w.o)); w32(ra + 8, w.dmv.empty() ? mklist(w.mv) : 0x80000000u | mklist(w.dmv)); w32(ra + 12, mklist(w.t)); w32(ra + 16, 0x80000000u);
                if (type2) w32(ra + 20, mklist(w.pt));
                }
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
            wreg(0x02C, base); wreg(0x07C, type2 ? 0x0027df77u : 0); wreg(0x098, 0x00800408u | (uint32_t)feedps);
            if (!tamode) wreg(0x014, 0xFFFFFFFFu);
        }
    };
    build(ntiles, false);
    if (tamode) {
        for (uint32_t a = 0x0F0000; a < 0x0F8000; a++) tamem[a] = vram[a];      // the region array
        gen_scene(tam2, strm2, 0x140000, 0x200000, true);
        ta_regs(tam1);
        if (rreg(0x124) != tam1.ol_base || rreg(0x134) != tam1.next_opb_init) { printf("TA registers read %08x %08x\n", rreg(0x124), rreg(0x134)); errors++; }
    }
    // run: commands in (with a junk burst on the polygon area now and then), video memory writes taken at random
    expect = tamode ? tamem : vram;             // records, textures; the frame buffer is written below
    for (int t = 0; t < (int)fb_bytes.size(); t++) expect[fb_bytes[t].first] = fb_bytes[t].second;
    // the YUV converter's work, among everything else on the port: a few frames of macroblocks to a part of the 64-bit
    // view that nothing else uses (0x480000-0x4FFFFF: below the textures, above the 32-bit view's users in both banks).
    // A frame may follow the one before without a register write (the converter starts over by itself), and a frame
    // may be cut short by the next one's registers, in the middle of a macroblock too
    struct YEv { bool reg; uint32_t off, val; uint64_t data; };
    std::vector<uint8_t> ymem_dummy(8 << 20, 0);
#ifdef YUV2
    std::vector<uint8_t> &ymem = ymem_dummy;
#else
    std::vector<uint8_t> &ymem = expect;
#endif
    std::vector<YEv> yev; YuvModel ym; size_t ypos = 0; bool yhold = false; int yirq = 0, yframes = 0; long ymb = 0;
    if (!getenv("NOYUV")) {
        int nfr = I(1, 3); bool whole = false;
        for (int f = 0; f < nfr; f++) {
            if (f == 0 || !whole || I(0, 1)) {
                bool wb = f == 0 || I(0, 2) != 0, wc = f == 0 || !wb || I(0, 1);
                if (wb) { ym.base = 0x480000 + 8 * I(0, 0x8000); yev.push_back({true, 0x148, ym.base | (uint32_t)I(0, 7) | 0xFF000000u, 0}); ym.restart(); }
                if (wc) {
                    ym.usz = I(0, 3) ? I(0, 4) : I(0, 9); ym.vsz = I(0, 3); ym.tex = I(0, 2) == 0;
                    yev.push_back({true, 0x14C, (uint32_t)ym.usz | (uint32_t)ym.vsz << 8 | (uint32_t)ym.tex << 16 | ((uint32_t)rng() & 0xFEFEC0C0u), 0}); ym.restart();
                }
            }
            int total = (ym.usz + 1) * (ym.vsz + 1) * 48;
            whole = I(0, 3) != 0;
            int nb = whole ? total : I(0, total - 1);
            for (int b = 0; b < nb; b++) { uint64_t d = (uint64_t)rng() << 32 | (uint32_t)rng(); yev.push_back({false, 0, 0, d}); ym.beat(d, ymem); }
            yframes++; ymb += nb / 48;
        }
    }
    struct RQ { uint32_t addr; int beats, wait, sent; bool on, v32; } rq{0, 0, 0, 0, false, false};
    auto vidx = [](bool v32, uint32_t a) { a &= 0x7FFFFF; return v32 ? a : v64to32(a); };
    long reads = 0;
    long cyc = 0; int beat = 0, irqs = 0, vbl = 0;
    int phase = tamode ? 1 : 0, lirq = 0, lwant = 0; size_t spos = 0;     // 1: the first stream, 2: the render and the second
    for (int l = 0; l < 5; l++) lwant += tam1.irq[l];
    long ta_c0 = 0, ta_clk = 0;
    int wbn = 0, wperr = 0, wlen = 4; uint32_t wba = 0; bool okl = true;
    auto run = [&](bool second) {
        tail = 0;
        while (cyc < 20000000) {
            // a register of the YUV converter: between its beats, with the port and the memory channels quiet for the clock
            if (ypos < yev.size() && yev[ypos].reg && I(0, 7) == 0) {
                m->ta_valid = 0; m->vm_wr_ready = 0; m->vm_rd_ready = 0; m->vm_rd_valid = 0;
                wreg(yev[ypos].off, yev[ypos].val); ypos++;
                if (m->irq_yuv) yirq++;
                if (m->irq_render_done) irqs++;
                if (m->irq_vblank_in) vbl++;
                for (int l = 0; l < 5; l++) if ((m->irq_list_end >> l) & 1) lirq++;
            }
            bool busy_in = !cmds.empty(), junk = false, ybeat = false;
            if (busy_in) {
                Cmd &c = cmds.front();
                m->ta_valid = I(0, 7) != 0; m->ta_area = 3; m->ta_data = c.beats[beat]; m->ta_last = beat == (int)c.beats.size() - 1;
            } else m->ta_valid = 0;
            if (phase) {
                std::vector<uint32_t> &st = phase == 1 ? strm1 : strm2;
                m->ta_valid = spos < st.size() && I(0, 7) != 0; m->ta_area = 0; m->ta_last = (spos & 7) == 6;
                m->ta_data = spos < st.size() ? ((uint64_t)st[spos + 1] << 32 | st[spos]) : 0;
                // now and then a beat for the direct-texture area: accepted, never the TA's
                junk = I(0, 15) == 0;
                if (junk) { m->ta_valid = 1; m->ta_area = 2; m->ta_data = (uint64_t)rng() << 32 | rng(); m->ta_last = I(0, 1); }
            }
            // a beat for the YUV converter: between the others (not inside an interim command), and held until it is taken
            if (ypos < yev.size() && !yev[ypos].reg && !yhold && beat == 0 && I(0, 3) == 0) yhold = true;
            if (yhold) { ybeat = true; junk = false; m->ta_valid = 1; m->ta_area = 1; m->ta_data = yev[ypos].data; m->ta_last = I(0, 1); }
            m->vm_wr_ready = I(0, 3) != 0;
            m->vm_rd_ready = I(0, 1); m->vm_rd_valid = 0; m->vm_rd_last = 0;
            if (rq.on && rq.wait == 0 && I(0, 3)) {
                m->vm_rd_valid = 1; uint64_t d = 0; uint32_t ba = rq.addr * 8 + rq.sent * 8;
                for (int b = 0; b < 8; b++) d |= (uint64_t)vram[vidx(rq.v32, ba + b)] << (8 * b);
                m->vm_rd_data = d; m->vm_rd_last = rq.sent == rq.beats - 1;
            }
            m->eval();
            if (!rq.on && m->vm_rd_req && m->vm_rd_ready) { rq.on = true; rq.addr = m->vm_rd_addr; rq.v32 = m->vm_rd_v32; rq.beats = m->vm_rd_burst ? (m->vm_rd_long && m->vm_rd_v32 && (m->vm_rd_addr & 1) ? 12 : 4) : 1; if (rq.beats == 12) rq.addr &= ~1u;   /* a long read with bit 3 set: the 12-beat read (dc_vmem) */ rq.wait = I(0, 3) ? I(3, 20) : I(0, 2); rq.sent = 0; reads++;
                if (second && !getenv("NOSLOW") && I(0, 31) == 0) { rq.wait = I(1100, 1600); nslow++; } }
            bool rbeat = m->vm_rd_valid;
            bool tacc = m->ta_valid && m->ta_ready;
            if (wbn != 0 && wlen == 16 && !m->vm_wr_req) okl = false;
            if (m->vm_wr_req && m->vm_wr_ready) {
                uint32_t a = (uint32_t)m->vm_wr_addr << 3;
                // the write channel's protocol: a burst is four beats in a row at rising addresses, the last one marked; a long one
                // (vm_wr_long on its beats: the TA's record) is 16 from a 128-byte block's start in the 32-bit view, its request held from the first beat to the last
                if (m->vm_wr_burst && wbn == 0) { wlen = m->vm_wr_long ? 16 : 4; if (m->vm_wr_long && ((m->vm_wr_addr & 15) || !m->vm_wr_v32)) okl = false; }
                else if (m->vm_wr_long != (m->vm_wr_burst && wlen == 16)) okl = false;
                bool okb = okl && (m->vm_wr_burst ? (wbn == 0 || m->vm_wr_addr == wba + 1) && (m->vm_wr_last == (wbn == wlen - 1)) : wbn == 0);
                if (!okb && wperr++ < 4) printf("write channel: beat %d of a burst of %d, burst %d last %d long %d addr %x (previous %x)\n", wbn, wlen, m->vm_wr_burst, m->vm_wr_last, m->vm_wr_long, m->vm_wr_addr, wba);
                okl = true;
                wba = m->vm_wr_addr; wbn = m->vm_wr_burst ? (wbn + 1) % wlen : 0;
                for (int b = 0; b < 8; b++) if ((m->vm_wr_be >> b) & 1) vram[vidx(m->vm_wr_v32, a + b)] = (m->vm_wr_data >> (8 * b)) & 0xFF;
            }
            tick(); cyc++;
            if (rbeat) { rq.sent++; if (rq.sent == rq.beats) rq.on = false; } else if (rq.on && rq.wait > 0) rq.wait--;
            if (m->irq_render_done) irqs++;
            if (m->irq_vblank_in) vbl++;
            if (m->irq_yuv) yirq++;
            if (ybeat) { if (tacc) { yhold = false; ypos++; } }
            else if (tacc && phase) { if (!junk) spos += 2; }
            else if (tacc) { if (m->ta_last) { cmds.pop_front(); beat = 0; } else beat++; }
            for (int l = 0; l < 5; l++) if ((m->irq_list_end >> l) & 1) lirq++;
            if (phase == 1 && spos == strm1.size() && lirq == lwant && !yhold) {      // the lists are closed: render, and the next frame's stream
                ta_clk = cyc - ta_c0;
                m->vm_wr_ready = 0; m->vm_rd_ready = 0; m->vm_rd_valid = 0; m->ta_valid = 0;     // before the register reads' clocks
                if (rreg(0x134) != tam1.next_opb * 4 || rreg(0x138) != tam1.itp * 128) { printf("TA_NEXT_OPB %08x (model %08x), TA_ITP_CURRENT %08x (model %08x)\n", rreg(0x134), tam1.next_opb * 4, rreg(0x138), tam1.itp * 128); errors++; }
                if (!getenv("NORENDER")) wreg(0x014, 0xFFFFFFFFu);
                ta_regs(tam2);
                phase = 2; spos = 0; for (int l = 0; l < 5; l++) lwant += tam2.irq[l];
            }
            if (phase == 2 && !(spos == strm2.size() && lirq == lwant)) continue;
            if (cmds.empty() && irqs == nrender && ypos == yev.size() && ++tail > 2000) break;
        }
    };
    run(false);
    bool uf = m->rootp->gpu_top__DOT__vid_underflow;
    // a second render (the walker's renders of this testbench's own lists), after the first frame is checked: other
    // polygons, their records at the addresses the first render's last ones had and other textures at the same
    // addresses, so that anything the front end or the texel cache kept of the first render shows. Half of its tiles
    // have translucent and punch-through polygons of one pixel (a pass of one pixel, layer after layer: the alpha
    // test's answer for a pass's last pixel is its only one), the punch-through ones in both lists. Now and then a
    // read takes over a thousand clocks, more than a pass does: the layer behind is ready while the pixel waits in the
    // front end. The read-out is off meanwhile (it cannot wait that long, and its picture is in the textures' memory)
    long bad1 = 0;
    for (size_t a = 0; a < vram.size(); a++) bad1 += vram[a] != expect[a];
    if (walker && !tamode && !bad1 && !getenv("ONERENDER")) {
        m->ta_valid = 0; m->vm_wr_ready = 0; m->vm_rd_ready = 0; m->vm_rd_valid = 0;
        rgb_ok = false; wregv(0x044, vclk << 23 | vdepth << 2);
        rng.seed(2ull << 32 | (uint32_t)seed);          // (the scene does not depend on how long the first render took)
        std::vector<uint8_t> before = vram;
        for (uint32_t a = 0x500000; a < 0x800000; a++) vram[v64to32(a)] = (uint8_t)rng();
        next_blk = std::max(type2 ? 1 : 33, next_blk - I(1, 12));
        tiles_w.clear(); fb_bytes.clear();
        build(std::max(2, ntiles / 2), true);
        for (size_t a = 0; a < vram.size(); a++) if (vram[a] != before[a]) expect[a] = vram[a];
        for (auto &b : fb_bytes) expect[b.first] = b.second;
        run(true);
    }
    // the rendered frame read out: FB_R_SOF1 at the first tile, 160 pixels by 26 lines in the format it was written in
    long vpics0 = vpics, rd_v = 0;
    {
        int rdepth = mode == 1 ? 1 : mode <= 3 ? 0 : mode == 4 ? 2 : 3, rxs = (rdepth == 3 ? 160 : rdepth == 2 ? 120 : 80) - 1;
        m->ta_valid = 0; m->vm_wr_ready = 0; m->vm_rd_ready = 0; m->vm_rd_valid = 0;
        rgb_ok = false;                         // until the next picture starts
        // the frame's length changes (interlaced: 41 half lines): not while the line count is at the end of the frame,
        // or it would pass the new maximum (an equality) and go all the way round its ten bits
        for (int g = 0; g < 100000 && (vmod.vc >= 30 || vmod.vc < 2); g++) tick();
        wregv(0x0D0, 0x100); wregv(0x0D8, 39 << 16 | 199); wregv(0x0DC, 3 << 16 | 36); wregv(0x0E8, 0);
        wregv(0x050, sof + fty * 32 * stride8 * 8 + ftx * 32 * bpp); wregv(0x05C, (stride8 * 2 - rxs) << 20 | 25 << 10 | rxs);
        wregv(0x044, 1 << 23 | rdepth << 2 | 1);
        // a picture that was armed during the wait or between these writes (the line before FB_R_SOF changed) has
        // registers of both settings and no memory served: it is not compared either
        rgb_ok = false;
        for (long c = 0; c < 80000; c++) {
            m->vm_wr_ready = 1; m->vm_rd_ready = I(0, 1); m->vm_rd_valid = 0; m->vm_rd_last = 0;
            if (rq.on && rq.wait == 0 && I(0, 3)) {
                m->vm_rd_valid = 1; uint64_t d = 0; uint32_t ba = rq.addr * 8 + rq.sent * 8;
                for (int b = 0; b < 8; b++) d |= (uint64_t)vram[vidx(rq.v32, ba + b)] << (8 * b);
                m->vm_rd_data = d; m->vm_rd_last = rq.sent == rq.beats - 1;
            }
            m->eval();
            if (!rq.on && m->vm_rd_req && m->vm_rd_ready) { rq.on = true; rq.addr = m->vm_rd_addr; rq.v32 = m->vm_rd_v32; rq.beats = m->vm_rd_burst ? (m->vm_rd_long && m->vm_rd_v32 && (m->vm_rd_addr & 1) ? 12 : 4) : 1; if (rq.beats == 12) rq.addr &= ~1u;   /* a long read with bit 3 set: the 12-beat read (dc_vmem) */ rq.wait = I(0, 3) ? I(3, 20) : I(0, 2); rq.sent = 0; rd_v++; }
            bool rbeat = m->vm_rd_valid;
            if (m->vm_wr_req) { printf("a write after the render\n"); errors++; break; }
            tick();
            if (rbeat) { rq.sent++; if (rq.sent == rq.beats) rq.on = false; } else if (rq.on && rq.wait > 0) rq.wait--;
        }
    }
    if (!yev.empty()) {
        uint32_t ycnt = rreg(0x150), ybase = rreg(0x148) & 0xFFFFF8;
        if (ypos != yev.size() || yirq != ym.irqs || ycnt != (uint32_t)ym.cnt || ybase != ym.base) {
            printf("YUV converter: %zu of %zu events, %d interrupts (model %d), TA_YUV_TEX_CNT %u (model %d), TA_YUV_TEX_BASE %06x (model %06x)\n",
                   ypos, yev.size(), yirq, ym.irqs, ycnt, ym.cnt, ybase, ym.base);
            errors++;
        }
    }
    if (uf) { printf("video: underflow while rendering\n"); errors++; }
    if (verr) errors++;
    if (vpics0 == 0 || vpics - vpics0 < 2 * 160 * 26) { printf("video: %ld + %ld picture pixels compared\n", vpics0, vpics - vpics0); errors++; }
    long bad = 0;
    for (size_t a = 0; a < vram.size(); a++) if (vram[a] != expect[a]) {
        if (bad < (getenv("NBAD") ? atol(getenv("NBAD")) : 8)) {
            auto it = pinfo.upper_bound((uint32_t)a); if (it != pinfo.begin()) --it;
            printf("byte %06zx: %02x, expected %02x (tile %d pixel %d opaque tag %d", a, vram[a], expect[a], it->second.tile, it->second.pix, it->second.tag);
            if (it->second.tag >= 0) { const fm::TRec &r = recs[it->second.tag]; printf(" tsp %08x tex %08x texon %d offs %d", r.tsp, r.tex, r.texon, r.offon); }
            printf(")\n");
        }
        bad++;
    }
    if (bad && getenv("DIFFMAP")) {
        long a0 = -1, last = -1;
        for (size_t a = 0; a <= vram.size(); a++) { bool d = a < vram.size() && vram[a] != expect[a];
            if (d) { if (a0 < 0) a0 = a; last = a; } else if (a0 >= 0 && (long)a - last > 4096) { printf("differ %06lx..%06lx\n", a0, last); a0 = -1; } }
        printf("phase %d spos %zu lirq %d lwant %d irqs %d nrender %d\n", phase, spos, lirq, lwant, irqs, nrender);
    }
    if (bad) errors++;
    if (wperr) errors++;
    if (tamode) printf("tile accelerator: %zu + %zu triangles, the first stream %ld clocks\n", tam1.tris.size(), tam2.tris.size(), ta_clk);
    printf("video: %ld pixel enables, %ld picture pixels while rendering and %ld of the rendered frame (%ld bursts), %ld errors\n",
           vticks, vpics0, vpics - vpics0, rd_v, verr);
    if (walker) printf("modifier volumes: %ld volumes, %ld faces and %ld void entries in the lists, %ld opaque pixels inside, %ld shaded as shadow (scale %d, %s)\n",
                       nvolw, nvface, nvoid, ninvol, nshd, shsc, shen ? "on" : "off");
    printf("YUV converter: %d frames, %ld macroblocks, %d interrupts\n", yframes, ymb, yirq);
    if (walker) printf("region flags: %d tiles with the depth kept (%d the second pass of the tile before), %d not written back\n", nkeep, n2nd, nnf);
    if (ntile2) printf("second render: %d tiles, %d with layers of one pixel, %d punch-through polygons in the translucent list too (%d passes of one pixel that failed with a layer behind), %ld slow reads\n", ntile2, n1pix, ndup, n1fail, nslow);
    if (walker) printf("pre-sorted translucency: %d tiles, %ld pixels shaded\n", npstiles, npspix);
    if (walker) printf("punch-through: %d passes (up to %d a tile), %ld pixels shaded, %ld failed the alpha test, %ld written after the first pass\n", nptpass, maxpt, nptpix, nptfail, nptlate);
    printf("table fog: %ld pixels below the table, %ld in it, %ld above\n", fm::fogstat[0], fm::fogstat[1], fm::fogstat[2]);
    printf("gpu_top seed %d: mode %d dither %d, %d tiles, %d triangles, %ld cycles, %ld memory reads, %d render-done, %d vblank-in: %s (%ld bytes differ)\n",
           seed, mode, dither, ntiles, nrec, cyc, reads, irqs, vbl, errors ? "FAIL" : "PASS", bad);
    delete m;
    return errors ? 1 : 0;
}
