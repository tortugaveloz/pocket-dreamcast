// tb_maple.cpp : dc_maple alone (make maple): the controller and the memory card (VMU) on port A, against a memory model (main RAM and aux space,
// random ready and latency). Usage: build_maple/Vdc_maple <empty-card.bin> [+seed=N]
//   <empty-card.bin>: 128 KiB, a freshly formatted card as the reference emulator writes it (its system blocks 241-255 are what the core must write)
// Checks: the controller's device info and condition (sender 0x21: a unit in slot 1), the card's device info, memory information on a blank card
// (the core formats it: blocks 241-255 equal the reference, user blocks untouched), block writes (four phases) and reads back, the clock read,
// a screen write, unknown command / function answers, an empty port; then the same list on a card already formatted (no write to the aux space).
#include "Vdc_maple.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>
#include <string>
static Vdc_maple *T;
static uint64_t cyc = 0, lcg = 1;
static uint32_t rnd() { lcg = lcg * 6364136223846793005ull + 1442695040888963407ull; return (uint32_t)(lcg >> 33); }
static std::vector<uint64_t> mainm(1 << 21), auxm(1 << 21);      // 16 MB each, 64-bit beats
static int rd_lat = -1; static uint64_t rd_beat; static bool rd_aux; static long aux_writes = 0;
static int fails = 0;
#define CHECK(c, ...) do { if (!(c)) { printf("FAIL: "); printf(__VA_ARGS__); printf("\n"); fails++; } } while (0)
static void tick() {
    // memory model, evaluated on the falling side: ready / valid are presented for the next rising edge
    T->m_rd_ready = (rnd() % 3) != 0;
    T->m_wr_ready = (rnd() % 3) != 0;
    T->m_rd_valid = 0;
    if (rd_lat == 0) { T->m_rd_valid = 1; T->m_rd_data = rd_aux ? auxm[rd_beat] : mainm[rd_beat]; rd_lat = -1; }
    T->eval();
    bool take_rd = T->m_rd_req && T->m_rd_ready, take_wr = T->m_wr_req && T->m_wr_ready;
    uint32_t ra = T->m_rd_addr; bool raux = T->m_rd_aux;
    uint32_t wa = T->m_wr_addr; bool waux = T->m_wr_aux; uint64_t wd = T->m_wr_data; uint8_t be = T->m_wr_be;
    T->clk = 1; T->eval(); T->clk = 0; T->eval(); cyc++;
    if (rd_lat > 0) rd_lat--;
    if (take_rd) { rd_beat = ra; rd_aux = raux; rd_lat = 1 + rnd() % 20; }
    if (take_wr) {
        uint64_t &m = waux ? auxm[wa] : mainm[wa];
        for (int b = 0; b < 8; b++) if (be >> b & 1) m = (m & ~(0xFFull << 8 * b)) | (wd & (0xFFull << 8 * b));
        if (waux) aux_writes++;
    }
}
static void preg(int a, uint32_t v) { T->p_sel = 1; T->p_we = 1; T->p_addr = a >> 2; T->p_be = 0xF; T->p_wdata = v; tick(); T->p_sel = 0; T->p_we = 0; }
static uint32_t rd32(std::vector<uint64_t> &m, uint32_t a) { a &= 0xFFFFFF; uint64_t b = m[a >> 3]; return (a & 4) ? (uint32_t)(b >> 32) : (uint32_t)b; }
static void wr32(std::vector<uint64_t> &m, uint32_t a, uint32_t v) { a &= 0xFFFFFF; uint64_t &b = m[a >> 3]; if (a & 4) b = (b & 0xFFFFFFFFull) | ((uint64_t)v << 32); else b = (b & ~0xFFFFFFFFull) | v; }
static uint8_t rd8(std::vector<uint64_t> &m, uint32_t a) { a &= 0xFFFFFF; return (uint8_t)(m[a >> 3] >> 8 * (a & 7)); }
// a command list: frames appended, each answered at its own result buffer
struct Frame { uint32_t port, hdr; std::vector<uint32_t> par; uint32_t res = 0; int nops = 0; };   // nops: lone words (patterns 7, 2, 3, 4) before the frame, as games put between frames
static bool tail_nop = false;                                      // the list ends with a lone word that carries the last bit
static const uint32_t LIST = 0x0C100000, RES0 = 0x0C200000, VMU = 0x220000;
static void run(std::vector<Frame> &fl) {
    uint32_t a = LIST, r = RES0;
    for (size_t i = 0; i < fl.size(); i++) {
        Frame &f = fl[i]; f.res = r; r += 0x400;
        for (int k = 0; k < f.nops; k++) { static const uint32_t pat[4] = {0x700, 0x200, 0x300, 0x400}; wr32(mainm, a, pat[k & 3] | (k & 1 ? 0x00010000u : 0)); a += 4; }
        for (uint32_t k = 0; k < 140; k++) wr32(mainm, f.res + 4 * k, 0xDEADBEEF);
        wr32(mainm, a, (i + 1 == fl.size() && !tail_nop ? 0x80000000u : 0) | (f.port << 16) | (uint32_t)f.par.size()); wr32(mainm, a + 4, f.res);
        wr32(mainm, a + 8, f.hdr | ((uint32_t)f.par.size() << 24));
        for (size_t k = 0; k < f.par.size(); k++) wr32(mainm, a + 12 + 4 * k, f.par[k]);
        a += 12 + 4 * f.par.size();
    }
    if (tail_nop) wr32(mainm, a, 0x80000700u);
    preg(0x04, LIST); preg(0x14, 1); preg(0x18, 1);
    uint64_t t0 = cyc; bool irq = false;
    while (cyc - t0 < 2000000) { tick(); if (T->irq_done) { irq = true; break; } }
    CHECK(irq, "the DMA did not end");
    T->p_sel = 1; T->p_we = 0; T->p_addr = 0x18 >> 2; T->eval(); CHECK((T->p_rdata & 1) == 0, "busy after the end"); T->p_sel = 0;
}
static uint32_t hdrw(int code, int dst, int src, int len) { return (uint32_t)code | dst << 8 | src << 16 | (uint32_t)len << 24; }
// request header as the CPU writes it: command 7:0, recipient 15:8, sender 23:16 (the length is added by run)
static uint32_t req(int cmd, int recip) { return (uint32_t)cmd | recip << 8 | 0x00 << 16; }
static void check_word(const Frame &f, int i, uint32_t want, const char *what) {
    uint32_t got = rd32(mainm, f.res + 4 * i); CHECK(got == want, "%s word %d: %08x, want %08x", what, i, got, want);
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    if (argc < 2) { fprintf(stderr, "usage: %s <empty-card.bin> [+seed=N]\n", argv[0]); return 2; }
    std::vector<uint8_t> blank(131072);
    FILE *bf = fopen(argv[1], "rb"); if (!bf || fread(blank.data(), 1, blank.size(), bf) != blank.size()) { perror(argv[1]); return 2; } fclose(bf);
    for (int i = 2; i < argc; i++) if (!strncmp(argv[i], "+seed=", 6)) lcg = strtoull(argv[i] + 6, 0, 0) * 2654435761u + 1;
    T = new Vdc_maple;
    T->pad_btn = 0x0004; T->pad_lt = 0x11; T->pad_rt = 0x22; T->pad_jx = 0x33; T->pad_jy = 0x44; T->pad_j2x = 0x55; T->pad_j2y = 0x66;
    T->rst = 1; for (int i = 0; i < 5; i++) tick(); T->rst = 0; tick();
    for (int pass = 0; pass < 2; pass++) {
        // pass 0: the aux space holds noise (no format mark); pass 1: the reference's empty card plus a user block of data (no write expected before the first block write)
        for (uint32_t b = 0; b < 16384; b++) auxm[(VMU >> 3) + b] = ((uint64_t)rnd() << 32) | rnd();
        std::vector<uint8_t> user5(512); for (auto &x : user5) x = rnd();
        if (pass == 1) {
            for (uint32_t k = 0; k < 131072; k += 8) { uint64_t v = 0; for (int j = 0; j < 8; j++) v |= (uint64_t)blank[k + j] << 8 * j; auxm[(VMU + k) >> 3] = v; }
            T->rst = 1; tick(); tick(); T->rst = 0; tick();          // (a new reset: the card is checked again)
        }
        for (int k = 0; k < 512; k += 8) { uint64_t v = 0; for (int j = 0; j < 8; j++) v |= (uint64_t)user5[k + j] << 8 * j; auxm[(VMU + 5 * 512 + k) >> 3] = v; }
        std::vector<Frame> fl;
        fl.push_back({0, req(1, 0x20), {}});                                   // 0 controller info
        fl.push_back({0, req(9, 0x20), {0x01000000}});                         // 1 controller condition
        fl.push_back({0, req(1, 0x01), {}});                                   // 2 card info
        fl.push_back({0, req(10, 0x01), {0x02000000, 0}});                     // 3 memory information (formats a blank card)
        fl.push_back({1, req(1, 0x60), {}});                                   // 4 port B: nothing
        fl.push_back({0, req(11, 0x01), {0x02000000, 5u << 24}});              // 5 read user block 5
        fl.push_back({0, req(11, 0x08), {0x02000000, 5u << 24}});              // 6 a unit that is not there (slot 4)
        fl.push_back({0, req(2, 0x01), {}});                                   // 7 unknown command
        fl.push_back({0, req(11, 0x01), {0x40000000, 0}});                     // 8 a function the card does not have
        fl.push_back({0, req(11, 0x01), {0x08000000, 0}});                     // 9 the clock
        { Frame f{0, req(12, 0x01), {0x04000000, 0}}; for (int k = 0; k < 48; k++) f.par.push_back(rnd()); fl.push_back(f); }   // 10 the screen
        uint32_t aw0 = aux_writes;
        run(fl);
        CHECK(rd32(mainm, fl[0].res) == hdrw(5, 0, 0x21, 28), "controller info header %08x", rd32(mainm, fl[0].res));
        check_word(fl[0], 1, 0x01000000, "controller info");
        check_word(fl[1], 0, hdrw(8, 0, 0x21, 3), "condition");
        check_word(fl[1], 2, 0x1122FFFB, "condition"); check_word(fl[1], 3, 0x66554433, "condition");
        check_word(fl[2], 0, hdrw(5, 0, 0x01, 28), "card info"); check_word(fl[2], 1, 0x0E000000, "card info"); check_word(fl[2], 2, 0x403F7E7E, "card info");
        check_word(fl[2], 3, 0x00100500, "card info"); check_word(fl[2], 4, 0x00410F00, "card info"); check_word(fl[2], 5, 0x695600FF, "card info (area, direction, name)");
        { std::string nm; for (int k = 0; k < 13; k++) nm += (char)rd8(mainm, fl[2].res + 4 + 18 + k); CHECK(nm == "Visual Memory", "card name '%s'", nm.c_str()); }
        check_word(fl[2], 28, 0x0082007C, "card info (power)");
        check_word(fl[2], 29, 0xDEADBEEF, "card info (nothing after)");
        // memory information: the root block's 24 bytes at 0x40, as the reference has them
        check_word(fl[3], 0, hdrw(8, 0, 0x01, 7), "memory info"); check_word(fl[3], 1, 0x02000000, "memory info");
        for (int k = 0; k < 6; k++) { uint32_t w = 0; for (int j = 0; j < 4; j++) w |= (uint32_t)blank[255 * 512 + 0x40 + 4 * k + j] << 8 * j; check_word(fl[3], 2 + k, w, "memory info"); }
        check_word(fl[3], 8, 0xDEADBEEF, "memory info (nothing after)");
        // the card's system blocks: the reference's; user block 5 untouched
        int bad = 0; for (uint32_t k = 241 * 512; k < 131072; k++) if (rd8(auxm, VMU + k) != blank[k]) { if (!bad) printf("  first difference at card byte %05x: %02x, want %02x\n", k, rd8(auxm, VMU + k), blank[k]); bad++; }
        CHECK(bad == 0, "pass %d: %d bytes of the system blocks differ from the reference's empty card", pass, bad);
        if (pass == 1) CHECK(aux_writes == aw0, "pass 1: %ld writes to a formatted card before any block write", aux_writes - aw0);
        else CHECK(aux_writes - aw0 == 1920, "pass 0: %ld words written by the format (1920 expected)", aux_writes - aw0);
        check_word(fl[4], 0, 0xFFFFFFFF, "empty port"); check_word(fl[4], 1, 0xDEADBEEF, "empty port");
        check_word(fl[5], 0, hdrw(8, 0, 0x01, 130), "block read"); check_word(fl[5], 1, 0x02000000, "block read"); check_word(fl[5], 2, 5u << 24, "block read");
        { int b2 = 0; for (int k = 0; k < 512; k++) if (rd8(mainm, fl[5].res + 12 + k) != user5[k]) b2++; CHECK(b2 == 0, "block 5 read: %d bytes differ", b2); }
        check_word(fl[5], 131, 0xDEADBEEF, "block read (nothing after)");
        check_word(fl[6], 0, 0xFFFFFFFF, "absent sub-unit");
        check_word(fl[7], 0, hdrw(0xFD, 0, 0x01, 0), "unknown command");
        check_word(fl[8], 0, hdrw(0xFE, 0, 0x01, 0), "unknown function");
        check_word(fl[9], 0, hdrw(8, 0, 0x01, 3), "clock"); check_word(fl[9], 1, 0x08000000, "clock"); check_word(fl[9], 2, 0x010107D1, "clock"); check_word(fl[9], 3, 0, "clock");
        check_word(fl[10], 0, hdrw(7, 0, 0x01, 0), "screen write");
        // block writes: two blocks, four phases each (the phases out of order for the second), the sync, then both read back
        for (int blk : {199, 0}) {
            std::vector<uint8_t> data(512); for (auto &x : data) x = rnd();
            std::vector<Frame> wl; int order[4] = {0, 1, 2, 3}; if (blk == 0) { order[0] = 3; order[3] = 0; }
            for (int i = 0; i < 4; i++) {
                int ph = order[i];
                Frame f{0, req(12, 0x01), {0x02000000, (uint32_t)blk << 24 | (uint32_t)ph << 8}};
                for (int k = 0; k < 32; k++) { uint32_t w = 0; for (int j = 0; j < 4; j++) w |= (uint32_t)data[ph * 128 + 4 * k + j] << 8 * j; f.par.push_back(w); }
                wl.push_back(f);
            }
            wl.push_back({0, req(13, 0x01), {0x02000000, (uint32_t)blk << 24 | 4u << 8}});
            wl.push_back({0, req(11, 0x01), {0x02000000, (uint32_t)blk << 24}});
            run(wl);
            for (int i = 0; i < 5; i++) check_word(wl[i], 0, hdrw(7, 0, 0x01, 0), "block write / sync acknowledge");
            int b3 = 0, b4 = 0;
            for (int k = 0; k < 512; k++) { if (rd8(auxm, VMU + blk * 512 + k) != data[k]) b3++; if (rd8(mainm, wl[5].res + 12 + k) != data[k]) b4++; }
            CHECK(b3 == 0, "block %d written: %d bytes differ in the card", blk, b3);
            CHECK(b4 == 0, "block %d read back: %d bytes differ", blk, b4);
            check_word(wl[5], 2, (uint32_t)blk << 24, "block read location");
        }
        int b5 = 0; for (uint32_t k = 241 * 512; k < 131072; k++) if (rd8(auxm, VMU + k) != blank[k]) b5++;
        CHECK(b5 == 0, "pass %d: the system blocks changed by the block writes (%d bytes)", pass, b5);
    }
    // a game's probe (the list ChuChu Rocket! sends, seen in the console emulator and in the snapshot: the controller's condition, five lone words,
    // the card's device info, then ports B-C-D; the last frame closes the list), then the card's media information and a block read in a second list
    // that ends with a lone word carrying the last bit. The card must answer although the lone words sit between the frames.
    for (int pass = 0; pass < 2; pass++) {
        T->rst = 1; tick(); tick(); T->rst = 0; tick();                                    // (a new reset: the card is checked again)
        for (uint32_t b = 0; b < 16384; b++) auxm[(VMU >> 3) + b] = pass ? ~0ull : ((uint64_t)rnd() << 32) | rnd();        // noise, then a blank (0xFF) slot as the Pocket's loader leaves it
        std::vector<Frame> gl;
        gl.push_back({0, req(1, 0x20), {}});                                  // 0 the scan: the main unit
        gl.push_back({1, req(1, 0x60), {}}); gl.push_back({2, req(1, 0xA0), {}}); gl.push_back({3, req(1, 0xE0), {}});
        run(gl);
        CHECK(rd32(mainm, gl[0].res) == hdrw(5, 0, 0x21, 28), "game scan: the main unit's header %08x (sender 0x21: a card in slot 1)", rd32(mainm, gl[0].res));
        for (int p = 1; p < 4; p++) check_word(gl[p], 0, 0xFFFFFFFF, "game scan: empty port");
        std::vector<Frame> hl;
        { Frame f{0, req(9, 0x20), {0x01000000}}; hl.push_back(f); }
        { Frame f{0, req(1, 0x01), {}}; f.nops = 5; hl.push_back(f); }       // 1 the card's device info after five lone words
        { Frame f{0, req(1, 0x02), {}}; hl.push_back(f); }                   // 2 slot 2: nothing there
        { Frame f{1, req(1, 0x60), {}}; f.nops = 1; hl.push_back(f); }
        { Frame f{2, req(1, 0xA0), {}}; hl.push_back(f); }
        { Frame f{3, req(1, 0xE0), {}}; hl.push_back(f); }
        run(hl);
        check_word(hl[0], 0, hdrw(8, 0, 0x21, 3), "game probe: condition");
        check_word(hl[1], 0, hdrw(5, 0, 0x01, 28), "game probe: the card's device info (after lone words)"); check_word(hl[1], 1, 0x0E000000, "game probe: card functions");
        check_word(hl[2], 0, 0xFFFFFFFF, "game probe: slot 2 empty");
        for (int p = 3; p < 6; p++) check_word(hl[p], 0, 0xFFFFFFFF, "game probe: empty port");
        tail_nop = true;
        std::vector<Frame> il;
        { Frame f{0, req(10, 0x01), {0x02000000, 0}}; f.nops = 2; il.push_back(f); }      // 0 media information (formats a blank or noisy card)
        { Frame f{0, req(11, 0x01), {0x02000000, 0xC8u << 24}}; f.nops = 1; il.push_back(f); }   // 1 block read (user block 200: 0xFF or noise, the format leaves it)
        { Frame f{0, req(1, 0x20), {}}; f.nops = 3; il.push_back(f); }
        run(il);
        tail_nop = false;
        check_word(il[0], 0, hdrw(8, 0, 0x01, 7), "game probe: media information"); check_word(il[0], 1, 0x02000000, "game probe: media information function");
        check_word(il[0], 2, 0x000000FF, "game probe: media information (last block 255)");
        check_word(il[1], 0, hdrw(8, 0, 0x01, 130), "game probe: block read"); check_word(il[1], 1, 0x02000000, "game probe: block read function");
        check_word(il[1], 2, 0xC8u << 24, "game probe: block read location");
        check_word(il[2], 0, hdrw(5, 0, 0x21, 28), "game probe: main unit's device info");
    }
    printf("%s (%d failures, %llu clocks)\n", fails ? "MAPLE FAIL" : "MAPLE PASS", fails, (unsigned long long)cyc);
    delete T;
    return fails ? 1 : 0;
}
