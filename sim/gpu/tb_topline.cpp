// tb_topline: the 240p picture's first line on the video output (docs/top-line.md). gpu_video with the registers of ChuChu Rocket (480i, FB_R_SIZE 320 words x 240
// lines, modulus 321, VO_STARTY 18) and rs_x = rs_y = 1 (the half-size drawing: gpu_top's RSCALE), a frame buffer whose every pixel says where it is, a video
// memory with a latency; every field's picture is taken off vid_de and compared with what the frame buffer holds: 240 lines of 640 pixels (each source pixel twice).
//   Vgpu_video [+fields=N] [+lat=N] [+rdy=pct] [+gap=pct] [+busy=N +every=M (the channel takes no request for N clocks at every M-th line)] [+v=1]
// Without the fix: the odd field's picture has 241 data-enable lines, the first of 375 pixels and the last of 265 (FAIL). With it: 240 lines of 640 in both fields (PASS).
#include "Vgpu_video.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>

static Vgpu_video *d;
static std::vector<uint8_t> vram(8 << 20);
static std::mt19937 rng;
static unsigned rnd(unsigned n) { return n ? rng() % n : 0; }
static struct { bool on; int lat; uint32_t addr; int beat; int n; } rq;
static int maxlat = 3, rdy_pct = 75, gap_pct = 0, busy_n = 0, busy_every = 0, busy_left = 0;
static uint64_t clocks = 0;
static const uint32_t FB = 0x600000;

// the pixel (x, y) of the frame buffer: row in bits 14:7, the column's low 7 bits below (0555; a green / blue / red field of 5 bits each is read back from the top bits)
static uint16_t pix(unsigned x, unsigned y) { return (uint16_t)((((y + 1) & 0xFF) << 7) | (x & 0x7F)); }
static void step() {
    d->vm_ready = (int)rnd(100) < rdy_pct && busy_left == 0;
    d->vm_valid = 0; d->vm_last = 0;
    if (rq.on) {
        if (rq.lat > 0) rq.lat--;
        else if ((int)rnd(100) >= gap_pct) {
            uint32_t a = ((rq.addr + rq.beat) & 0xFFFFF) << 3; uint64_t v; memcpy(&v, &vram[a], 8);
            d->vm_valid = 1; d->vm_data = v; d->vm_last = rq.beat == rq.n - 1; rq.beat++;
        }
    }
    d->eval();
    bool acc = !rq.on && d->vm_req && d->vm_ready;
    bool done = d->vm_valid && d->vm_last;
    uint32_t addr = d->vm_addr;
    d->clk = 1; d->eval(); d->clk = 0; d->eval();
    if (done) rq.on = false;
    if (acc) { rq.on = true; rq.lat = rnd(maxlat + 1); rq.addr = addr; rq.beat = 0; rq.n = d->vm_long ? 32 : 4; }
    clocks++;
    if (busy_left > 0) busy_left--;
}
static void wreg(uint32_t off, uint32_t v) {
    while (!d->vid_ce) step();
    d->reg_we = 1; d->reg_addr = off >> 2; d->reg_wdata = v;
    step();
    d->reg_we = 0;
}
int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    unsigned fields = 8, seed = 1; bool verbose = false;
    for (int i = 1; i < argc; i++) {
        sscanf(argv[i], "+fields=%u", &fields); sscanf(argv[i], "+lat=%d", &maxlat); sscanf(argv[i], "+rdy=%d", &rdy_pct); sscanf(argv[i], "+gap=%d", &gap_pct);
        sscanf(argv[i], "+busy=%d", &busy_n); sscanf(argv[i], "+every=%d", &busy_every); sscanf(argv[i], "+seed=%u", &seed);
        int x; if (sscanf(argv[i], "+v=%d", &x) == 1) verbose = x;
    }
    rng.seed(seed);
    for (unsigned y = 0; y < 480; y++) for (unsigned x = 0; x < 640; x++) { uint16_t p = pix(x, y); memcpy(&vram[FB + y * 1280 + x * 2], &p, 2); }
    d = new Vgpu_video;
    d->rst = 1; d->reg_we = 0; d->rs_x = 1; d->rs_y = 1; d->xs_on = 1; d->vm_ready = 0;
    for (int i = 0; i < 4; i++) step();
    d->rst = 0;
    // ChuChu Rocket's registers (a picture of its Puzzle mode, 480i NTSC)
    wreg(0x0D8, 0x20C0359); wreg(0x0D0, 0x150); wreg(0x0D4, 0x7E0345); wreg(0x0DC, 0x240204); wreg(0x0E0, 0x07D6C63F);
    wreg(0x0CC, 0x150104); wreg(0x0C8, 0x3450000); wreg(0x040, 0); wreg(0x0E8, 0x160000); wreg(0x0EC, 0xA4); wreg(0x0F0, 0x120012);
    wreg(0x050, FB); wreg(0x054, FB + 0x500); wreg(0x05C, 0x1413B93F); wreg(0x044, 1);
    // read the output: lines of the picture of each field (vid_de)
    unsigned col = 0, nf = 0, de_prev = 0, vs_prev = 0, bad_fields = 0;
    std::vector<uint16_t> line(640);
    unsigned errs = 0; bool in_field = false; unsigned fld = 0; unsigned shown_lines = 0;
    uint64_t maxc = (uint64_t)(fields + 2) * 525 * 858 * 8 / 1;   // (generous bound in clocks)
    uint64_t c0 = clocks;
    unsigned bad_in_field = 0;
    while (nf < fields && clocks - c0 < maxc) {
        step();
        if (!d->vid_ce) continue;
        // a busy channel every `every` lines at the line's start
        static unsigned hsq = 0; if (d->vid_hs && !hsq && busy_every && busy_n) { static unsigned ln = 0; if (++ln % busy_every == 0) busy_left = busy_n; } hsq = d->vid_hs;
        bool de = d->vid_de;
        if (d->vid_vs && !vs_prev) {            // a new field's sync: the previous field is over
            if (in_field) {
                if (nf >= 3 && shown_lines != 240) { printf("  field %u (vid_field %u): %u data-enable lines, 240 expected\n", nf + 1, fld, shown_lines); errs++; bad_in_field++; }
                nf++; if (verbose) printf("field %u (vid_field %u): %u lines, %u bad\n", nf, fld, shown_lines, bad_in_field);
                if (bad_in_field && nf > 3) bad_fields++;
            }
            in_field = true; shown_lines = 0; bad_in_field = 0; fld = d->vid_field;
        }
        vs_prev = d->vid_vs;
        if (de) {
            if (col < 640) {
                uint16_t v = ((d->vid_rgb >> 19 & 31) << 10) | ((d->vid_rgb >> 11 & 31) << 5) | (d->vid_rgb >> 3 & 31);     // r g b top 5 bits (0555 -> 5 bits each)
                line[col] = v;
            }
            col++;
        }
        if (!de && de_prev) {                   // a picture line is over
            if (in_field && col) {
                if (verbose && nf >= 3 && nf < 7 && (shown_lines < 4 || shown_lines > 236)) { unsigned nz = 0, r0 = 0; for (unsigned x = 0; x < col && x < 640; x++) { if (line[x]) { nz++; r0 = (line[x] >> 7) - 1; } }
                    printf("    [field %u vid_field %u] DE line %u: %u pixels, %u not black, first pixel: row %u col&127 %u, last pixel row %u col&127 %u\n", nf + 1, fld, shown_lines, col, nz, (line[0] >> 7) - 1, line[0] & 127, r0, line[col - 1] & 127); }
                unsigned y = shown_lines, bad = 0; long fbad = -1; unsigned ndark = 0;
                for (unsigned x = 0; x < col && x < 640; x++) {
                    uint16_t e = y < 239 ? pix(x >> 1, y) : 0;     // (FB_R_SIZE.y 238: 239 lines; the 240th line of the field is the border colour, black)
                    if (line[x] != e) { bad++; if (fbad < 0) fbad = x; if (line[x] == 0) ndark++; }
                }
                if (col != 640) { bad += 1000; if (verbose) printf("  line %u: %u pixels\n", y, col); }
                if (bad) {
                    if (nf >= 3) { if (errs < 40 || verbose) printf("  field %u (vid_field %u) picture line %u: %u of 640 pixels differ (first at %ld, %u of them black)\n", nf + 1, fld, y, bad, fbad, ndark);
                    errs++; bad_in_field++; }
                }
                shown_lines++;
            }
            col = 0;
        }
        de_prev = de;
    }
    printf("%u fields, %u with a wrong line, %u wrong lines in all, %llu clocks\n", nf, bad_fields, errs, (unsigned long long)(clocks - c0));
    if (errs) { printf("FAIL\n"); return 1; }
    printf("PASS\n");
    return 0;
}
