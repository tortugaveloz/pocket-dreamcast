// tb_bringup.cpp : rtl/soc/dc_bringup_core.sv against behavioural memories (random latencies): the boot ROM hash, passes over the four
// memory regions with no error, injected corruption counted in the right region, a hung region marked, and the picture's timing
// (858 x 525 pixels of the 27/100 enable, 640 x 480 of them with DE, the squares' colours at known places).
//   Vdc_bringup_core [seed] [clocks]
#include "Vdc_bringup_core.h"
#include "Vdc_bringup_core___024root.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <random>
static const int NA = 1 << 10, NB = 1 << 10, NS = 1 << 10, NP = 1 << 10, NROM = 1 << 8;     // the sizes the testbench builds the core with
int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    uint64_t seed = argc > 1 ? strtoull(argv[1], 0, 0) : 1;
    long clocks = argc > 2 ? strtol(argv[2], 0, 0) : 3000000;
    int inject = getenv("INJECT") ? atoi(getenv("INJECT")) : -1;       // region whose reads are corrupted now and then
    int hangrg = getenv("HANG") ? atoi(getenv("HANG")) : -1;           // region that never answers
    std::mt19937_64 rng(seed);
    Vdc_bringup_core *t = new Vdc_bringup_core;
    std::vector<uint64_t> ma(1 << 21), mb(1 << 21), mp(1 << 20);
    std::vector<uint16_t> ms(1 << 20);
    uint64_t hash = 0;
    for (int i = 0; i < NROM; i++) { mb[i] = rng(); hash = ((hash << 1) | (hash >> 63)) ^ mb[i]; }
    t->ld_cnt = 0x1234; t->dbg_in = 0xBEEF; t->rst = 1; t->run = 0; t->sdram_ready = 1; t->vm_ready = 1; t->slots_done = 1; t->clk = 0;
    t->a_rd_ready = t->a_wr_ready = t->b_rd_ready = t->b_wr_ready = t->snd_ack = t->v_rd_ready = t->v_wr_ready = 0;
    t->a_rd_valid = t->b_rd_valid = t->v_rd_valid = 0; t->pad_btn = 0xA5C3; t->pad_lt = 0xF0; t->pad_rt = 0x0F; t->pad_jx = 0x80;
    for (int i = 0; i < 4; i++) { t->clk = 0; t->eval(); t->clk = 1; t->eval(); }
    t->rst = 0;
    // pending reads: a valid a few clocks after the request is taken
    struct Rd { int cnt = -1; uint64_t d = 0; } ra, rb, rv; struct Sn { int cnt = -1; } sn;
    long errors = 0, frames = 0, ces = 0, de_px = 0, line_ces = 0; int lines = 0; bool prev_vs = false, prev_hs = false;
    long frame_px = 0, frame_lines = 0, frame_de = 0; long first_frame_de = -1;
    std::vector<uint32_t> pic(640 * 480, 0xFF00FF); long px_i = 0; bool cap = false;      // the third frame's active pixels
    long cyc = 0;
    auto lat = [&]() { return (int)(rng() % 6) + 2; };
    for (; cyc < clocks; cyc++) {
        if (cyc == 20) t->run = 1;
        // controllers' answers (combinational ready of this cycle from random state)
        bool arr = rng() % 3 == 0, awr = rng() % 3 == 0, brr = rng() % 3 == 0, bwr = rng() % 3 == 0, vrr = rng() % 3 == 0, vwr = rng() % 3 == 0;
        if (hangrg == 0) { arr = awr = false; } if (hangrg == 1) { brr = bwr = false; if (cyc < 0) ; } if (hangrg == 3) { vrr = vwr = false; }
        t->a_rd_ready = arr && ra.cnt < 0; t->a_wr_ready = awr; t->b_rd_ready = brr && rb.cnt < 0; t->b_wr_ready = bwr;
        t->v_rd_ready = vrr && rv.cnt < 0; t->v_wr_ready = vwr;
        t->a_rd_valid = t->b_rd_valid = t->v_rd_valid = 0;
        if (ra.cnt == 0) { t->a_rd_valid = 1; t->a_rd_data = ra.d; } if (ra.cnt >= 0) ra.cnt--;
        if (rb.cnt == 0) { t->b_rd_valid = 1; t->b_rd_data = rb.d; } if (rb.cnt >= 0) rb.cnt--;
        if (rv.cnt == 0) { t->v_rd_valid = 1; t->v_rd_data = rv.d; } if (rv.cnt >= 0) rv.cnt--;
        t->snd_ack = 0;
        t->clk = 0; t->eval();
        // the requests as the core drives them now (after the falling edge: registered state of the last clock)
        if (t->a_wr_req && t->a_wr_ready) ma[t->a_wr_addr & 0x1FFFFF] = t->a_wr_data;
        if (t->b_wr_req && t->b_wr_ready) mb[t->b_wr_addr & 0x1FFFFF] = t->b_wr_data;
        if (t->v_wr_req && t->v_wr_ready) mp[t->v_wr_addr & 0xFFFFF] = t->v_wr_data;
        if (t->a_rd_req && t->a_rd_ready) { ra.cnt = lat(); ra.d = ma[t->a_rd_addr & 0x1FFFFF]; if (inject == 0 && rng() % 50 == 0) ra.d ^= 1ull << 17; }
        if (t->b_rd_req && t->b_rd_ready) { rb.cnt = lat(); rb.d = mb[t->b_rd_addr & 0x1FFFFF]; if (inject == 1 && (t->b_rd_addr & 0x100000) && rng() % 50 == 0) rb.d ^= 1ull << 40; }
        if (t->v_rd_req && t->v_rd_ready) { rv.cnt = lat(); rv.d = mp[t->v_rd_addr & 0xFFFFF]; if (inject == 3 && rng() % 50 == 0) rv.d ^= 1ull << 3; }
        if (t->snd_req && hangrg != 2) {
            if (sn.cnt < 0) sn.cnt = lat();
        }
        if (sn.cnt == 0 && t->snd_req) {
            t->snd_ack = 1;
            if (t->snd_we) ms[t->snd_addr] = t->snd_wdata; else { t->snd_rdata = ms[t->snd_addr]; if (inject == 2 && rng() % 50 == 0) t->snd_rdata ^= 4; }
            sn.cnt = -1;
        } else if (sn.cnt > 0) sn.cnt--;
        t->eval();
        t->clk = 1; t->eval();
        // the picture
        if (t->vid_ce) {
            ces++;
            if (t->vid_de) { de_px++; if (frames == 3 && px_i < 640 * 480) pic[px_i++] = t->vid_rgb; }
        }
        if (t->vid_vs && !prev_vs) { frames++; if (frames == 2) first_frame_de = de_px; if (frames == 3) { frame_de = de_px - first_frame_de; frame_px = ces; } }
        prev_vs = t->vid_vs;
    }
    auto *R = t->rootp;
    unsigned expect_hash_ok = 1;
    uint64_t hv = R->dc_bringup_core__DOT__hash;
    printf("hash %016llx want %016llx; rom_done %d\n", (unsigned long long)hv, (unsigned long long)hash, (int)R->dc_bringup_core__DOT__rom_done);
    if (hv != hash && hangrg != 1) { printf("the boot ROM's hash is wrong\n"); errors++; }
    for (int i = 0; i < 4; i++) {
        int e = R->dc_bringup_core__DOT__errs[i], p = R->dc_bringup_core__DOT__passes[i];
        printf("region %d: passes %d errors %d\n", i, p, e);
        bool hung = (R->dc_bringup_core__DOT__hung >> i) & 1;
        if (hangrg == i) { if (!hung) { printf("region %d should be hung\n", i); errors++; } continue; }
        if (hangrg >= 0 && i == 0 && false) continue;
        if (hung) { printf("region %d hung\n", i); errors++; }
        if (inject == i) { if (e == 0) { printf("region %d: no error counted\n", i); errors++; } }
        else if (e != 0) { printf("region %d: %d errors with no corruption\n", i, e); errors++; }
        if (hangrg < 0 && p < 2) { printf("region %d: only %d passes\n", i, p); errors++; }
    }
    printf("video: %ld frames, %ld pixel enables in %ld clocks (expect %.0f), DE pixels in a frame %ld (expect 307200)\n", frames, ces, cyc, cyc * 0.27, frame_de);
    if (frames < 3 || frame_de != 307200) errors++;
    if (labs(ces - (long)(cyc * 0.27)) > 2) { printf("the pixel enable's rate is wrong\n"); errors++; }
    // the squares: (column, row) -> the centre pixel
    auto cell = [&](int c, int r) { return pic[(r * 32 + 16) * 640 + c * 32 + 16]; };
    const uint32_t GREY = 0x383838, GREEN = 0x20C020, RED = 0xE02020, WHITE = 0xF0F0F0;
    auto chk = [&](const char *what, uint32_t got, uint32_t want) { if (got != want) { printf("cell %s: %06x, expected %06x\n", what, got, want); errors++; } };
    if (px_i == 640 * 480) {
        chk("PLL", cell(0, 0), GREEN); chk("sdram ready", cell(1, 0), GREEN); chk("psram ready", cell(2, 0), GREEN); chk("slots", cell(3, 0), GREEN);
        chk("rom", cell(4, 0), hv == 0x180f224811807faaull && seed == 1 ? GREEN : RED);     // (the core is built with the hash of seed 1)
        for (int i = 0; i < 4; i++) {
            bool hung = (R->dc_bringup_core__DOT__hung >> i) & 1; int e = R->dc_bringup_core__DOT__errs[i];
            if (hangrg < 0) chk("pass", cell(5 + i, 0), hung ? RED : GREEN);
            if (hangrg < 0) chk("err", cell(9 + i, 0), e ? RED : GREEN);
            if (inject != i && hangrg != i) for (int b = 0; b < 16; b++) chk("errs bits", cell(2 + b, 7 + i), (e >> (15 - b)) & 1 ? WHITE : GREY);
        }
        if (hangrg != 1) for (int r = 0; r < 4; r++) for (int b = 0; b < 16; b++) chk("hash bits", cell(2 + b, 2 + r), (hash >> (63 - 16 * r - b)) & 1 ? WHITE : GREY);
        for (int b = 0; b < 16; b++) chk("buttons", cell(2 + b, 13), (0xA5C3 >> (15 - b)) & 1 ? WHITE : GREY);
        for (int b = 0; b < 8; b++) { chk("lt", cell(2 + b, 14), (0xF0 >> (7 - b)) & 1 ? WHITE : GREY); chk("rt", cell(10 + b, 14), (0x0F >> (7 - b)) & 1 ? WHITE : GREY); }
        for (int b = 0; b < 16; b++) { chk("ld_cnt", cell(2 + b, 1), (0x1234 >> (15 - b)) & 1 ? WHITE : GREY); chk("beat0", cell(2 + b, 6), (0xBEEF >> (15 - b)) & 1 ? WHITE : GREY); }
        chk("outside", pic[0], 0x101010);                         // the border of a square
        if (getenv("PPM")) { FILE *f = fopen(getenv("PPM"), "wb"); fprintf(f, "P6 640 480 255\n"); for (auto v : pic) { fputc(v >> 16, f); fputc(v >> 8, f); fputc(v, f); } fclose(f); }
    } else { printf("no complete picture captured (%ld pixels)\n", px_i); errors++; }
    printf("%s\n", errors ? "FAIL" : "PASS");
    return errors ? 1 : 0;
}
