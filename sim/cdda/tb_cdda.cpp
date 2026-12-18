// tb_cdda.cpp (sim/cdda/run.sh): CD-DA on the GD-ROM unit (dc_g1 with CDDA) and the CD's part of the output mixer (aica_cdmix), against a model written from the
// reference emulator's drive (Flycast, gdromv3.cpp: CD_PLAY / CD_SEEK / REQ_STAT / CD_SCD, the repeat count, the end of a range) and from aica_mix's rules for the CD's levels
// and pans (docs/aica.md 6).
//   * the host is a program on the ATA registers (packets as the BIOS and the games send them), the backing store answers after random waits, the disc service
//     fills the ring (RING 0x800000, 1024 sectors of 2352 bytes, slot = FAD & 1023) after a configurable wait and answers disc_done;
//     the sound block's sample clock is a pulse every 2267.57 clocks (44.1 kHz at 100 MHz);
//   * every sample that goes to the mixer (cd_go with cd_val) is compared with the sample the model expects at that place of the range (sector, sample): the order,
//     the loops, the stops, the chunks' arrival; the mixer's sums (fx_l, fx_r) are compared with the model's, in every clock from 120 clocks after a sample (the engine reads
//     them in the first clocks of its step: they must be steady from the tick on);
//   * the answers of REQ_STAT and CD_SCD (status, repeats, control / ADR, FAD, audio status code) and the sector-number register's status nibble are compared with the model's;
//   * data reads (CD_READ by PIO) and GET_TOC while playing give the right bytes; a CD_READ ends the audio.
// Exit code 0 = no difference.
#include "Vcd_top.h"
#include "verilated.h"
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>
#include <string>
static std::mt19937 rng(1);
static Vcd_top *m;
static long cyc = 0, bad = 0;
static void fail(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
#include <cstdarg>
static void fail(const char *fmt, ...) {
    if (bad < 12) { va_list ap; va_start(ap, fmt); printf("%ld: ", cyc); vprintf(fmt, ap); va_end(ap); printf("\n"); }
    bad++;
}

// ---- the disc: sector f, sample k (of 588): left and right, 16 bits each
static uint32_t hsh(uint32_t a, uint32_t b) { uint32_t h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA6Bu; h ^= h >> 15; h *= 0xC2B2AE35u; h ^= h >> 13; return h; }
static int16_t smpL(uint32_t f, int k) { return (int16_t)(hsh(f, k * 2) >> 8); }
static int16_t smpR(uint32_t f, int k) { return (int16_t)(hsh(f, k * 2 + 1) >> 8); }
static uint8_t sectorByte(uint32_t f, int i) { int k = i >> 2, r = i & 3; if (k >= 588) return (uint8_t)hsh(f, 5000 + i); int16_t v = r < 2 ? smpL(f, k) : smpR(f, k); return (r & 1) ? (uint8_t)((uint16_t)v >> 8) : (uint8_t)v; }
// ---- the ring and the other contents of the aux space
static uint8_t ring[1024 * 2352];
static uint8_t dtype = 0x80, ntoc = 2, nsess = 2;
static const uint32_t INFO_B = 0x0FFE00, RING_B = 0x100000;
static uint64_t infobeat(uint32_t a) {
    if (a == INFO_B + (0x400 >> 3)) return (uint64_t)dtype | ((uint64_t)ntoc << 8) | ((uint64_t)nsess << 16) | (0x55ull << 24);
    uint64_t x = a * 0x9E3779B97F4A7C15ull; x ^= x >> 29; x *= 0xBF58476D1CE4E5B9ull; return x ^ (x >> 32);
}
static uint64_t mem(uint32_t a) {
    if (a >= RING_B && a < RING_B + 1024 * 294) { uint64_t v; memcpy(&v, ring + (a - RING_B) * 8, 8); return v; }
    return infobeat(a);
}
// ---- the environment: the backing store, the disc service, the sample clock
static int rpend = 0; static uint32_t raddr = 0;
static int dpend = 0; static uint32_t dfad = 0, dcnt = 0;
static int dlat_min = 200, dlat_max = 600;
static long nreq = 0, tick_n = 0; static int tick_ctr = 100;
static long last_go = -1000000, last_tick = 0, n_late = 0; static bool allow_late = false;
static int exp_l = 0, exp_r = 0;             // the mixer's sums as the model has them
// ---- the model
static uint8_t sdl[2] = {0, 0}, pan[2] = {0, 0}; static bool mono = false;
struct Model {
    int st = 0; uint32_t start = 0, end = 0; int rep = 0; uint32_t f = 0; int k = 0; int nib = 1;
} M;
static long n_samples = 0, n_loops = 0, n_stall_ticks = 0;
static long samples_since_cmd = 0;
static int term(int s, int ch, int side) {
    int lv = sdl[ch], pn = pan[ch];
    int att = (!mono && ((pn >> 4) & 1) == side) ? (pn & 15) : 0;
    if (lv == 0 || att == 15) return 0;
    int e = lv - att;
    if (e < 0) return s < 0 ? -1 : 0;
    return (int)(((int64_t)s * ((int64_t)1 << e)) >> 15);
}
static void advance() {
    if (++M.k == 588) {
        M.k = 0; M.f++;
        if ((M.f & 0xFFFFF) == (M.end & 0xFFFFF)) {      // (equality: a position beyond the end does not stop it; docs/cdda.md)
            if (M.rep == 0) { M.st = 3; M.nib = 1; }
            else { if (M.rep != 15) M.rep--; M.f = M.start; n_loops++; }
        }
    }
}
static int min_gap_ticks = 0;
// the checks of one clock (after the low phase's evaluation)
static void monitor() {
    if (m->cd_go) {
        last_go = cyc;
        { long ph = cyc - last_tick; if (ph > 2170 || ph < 5) { n_late++; if (getenv("CDLATE")) printf("%ld: a sample at %ld clocks after the tick\n", cyc, ph); } }
        if (getenv("CDTRACE") && n_samples < 40) printf("%ld: cd_go val=%d odd=%d model st=%d f=%u k=%d\n", cyc, (int)m->cd_val, (int)m->cd_odd, M.st, M.f, M.k);
        if (m->cd_val) {
            if (M.st != 1) fail("a sample goes to the mixer while the model is not playing (state %d)", M.st);
            else {
                uint32_t h = m->cd_odd ? (uint32_t)(m->cd_q >> 32) : (uint32_t)m->cd_q;
                int16_t l = smpL(M.f, M.k), r = smpR(M.f, M.k);
                if (m->cd_odd != (M.k & 1)) fail("sample %u/%d: the beat's half is %d", M.f, M.k, (int)m->cd_odd);
                if ((int16_t)(h & 0xFFFF) != l || (int16_t)(h >> 16) != r)
                    fail("sample %u/%d: got %04x %04x, wanted %04x %04x", M.f, M.k, h & 0xFFFF, h >> 16, (uint16_t)l, (uint16_t)r);
                exp_l = term(l, 0, 0) + term(r, 1, 0); exp_r = term(l, 0, 1) + term(r, 1, 1);
                n_samples++; samples_since_cmd++;
                advance();
            }
        } else { exp_l = exp_r = 0; }
    }
    if (cyc - last_go > 120) {
        int gl = ((int)((uint32_t)m->fx_l << 11)) >> 11, gr = ((int)((uint32_t)m->fx_r << 11)) >> 11;
        if (gl != exp_l || gr != exp_r) fail("the mixer's sums are %d %d, wanted %d %d", gl, gr, exp_l, exp_r);
    }
}
static void tick() {
    m->m_rd_ready = rng() % 2; m->m_wr_ready = rng() % 3 != 0;
    m->m_rd_valid = 0;
    if (rpend > 0 && --rpend == 0) { m->m_rd_valid = 1; m->m_rd_data = mem(raddr); }
    m->disc_done = 0;
    if (dpend > 0 && --dpend == 0) {
        m->disc_done = 1;
        for (uint32_t i = 0; i < dcnt; i++) { uint32_t f = dfad + i; for (int b = 0; b < 2352; b++) ring[(f & 1023) * 2352 + b] = sectorByte(f, b); }
    }
    m->cd_tick = 0;
    if (--tick_ctr == 0) { m->cd_tick = 1; last_tick = cyc; tick_ctr = (tick_n++ % 100) < 57 ? 2268 : 2267; }
    m->clk = 0; m->eval();
    monitor();
    bool rtake = m->m_rd_req && m->m_rd_ready; uint32_t ra = m->m_rd_addr;
    if (m->disc_req) {
        if (dpend > 0) fail("a disc request while one is out");
        dpend = dlat_min + rng() % (dlat_max - dlat_min + 1); dfad = m->disc_fad; dcnt = m->disc_cnt; nreq++;
        if (getenv("CDTRACE")) printf("%ld: disc request FAD %u x %u\n", cyc, dfad, dcnt);
        if (dcnt > 64 || dcnt == 0) fail("a request of %u sectors", dcnt);
    }
    m->clk = 1; m->eval(); cyc++;
    if (rtake) { rpend = 1 + rng() % 6; raddr = ra; }
    m->p_sel = 0; m->p_we = 0; m->p_rdone = 0; m->fx_we = 0;
    if (!m->p_rdone) m->p_raddr = 0x3FF;
}
static void idle(long n) { for (long i = 0; i < n; i++) tick(); }
static void wr(int a, uint32_t v, int be = 15) { m->p_sel = 1; m->p_we = 1; m->p_addr = a; m->p_be = be; m->p_wdata = v; tick(); idle(3 + rng() % 3); }
static uint32_t rd(int a) { m->p_raddr = a; m->p_rdone = 1; m->clk = 0; m->eval(); uint32_t v = m->p_rdata; tick(); idle(2 + rng() % 2); return v; }
// the mixer's registers: written when the mixer is idle (a write in the middle of a mix is a different test: the registers are read when a term starts)
static void fxw(int word, uint16_t v, int be = 3) {
    while (cyc - last_go < 130) tick();
    m->fx_we = 1; m->fx_be = be; m->fx_addr = word; m->fx_wdata = v; tick();
    if (word == 16 || word == 17) {
        int c = word - 16;
        if (be & 2) sdl[c] = (v >> 8) & 15;
        if (be & 1) pan[c] = v & 31;
    }
}
static void setcd(int ch, int level, int pn) { fxw(16 + ch, (level << 8) | pn); }
static void setmono(bool b) { while (cyc - last_go < 130) tick(); m->mono = b; mono = b; tick(); }

// ---- the host: a packet command, its data and its end
static std::vector<uint8_t> last_data;
static uint32_t cmd_status = 0;
static void command(const uint8_t *pk, bool dma = false, int maxwords = 100000) {
    last_data.clear();
    wr(0x021, dma ? 1 : 0);
    wr(0x027, 0xA0);
    for (int i = 0; i < 6; i++) wr(0x020, pk[2 * i] | (pk[2 * i + 1] << 8));
    for (int t = 0; t < 4000000; t++) {
        uint32_t st = rd(0x027);
        if (st & 0x80) { idle(rng() % 20); continue; }
        if (st & 0x08) {
            uint32_t cnt = rd(0x024) | (rd(0x025) << 8);
            int words = cnt / 2;
            for (int i = 0; i < words; i++) { uint32_t w = rd(0x020); last_data.push_back(w & 255); last_data.push_back(w >> 8); }
            continue;
        }
        cmd_status = st;
        return;
    }
    fail("a command never ended (opcode %02x)", pk[0]);
}
static uint8_t PK[12];
static uint8_t *pkt(int op, int b1 = 0) { memset(PK, 0, 12); PK[0] = op; PK[1] = b1; return PK; }
static int curnib() { return rd(0x023) & 15; }
// each command's effect on the model, applied when the command has ended
static void play(uint32_t start, uint32_t end, int rep) {
    uint8_t *p = pkt(0x20, 1); p[2] = start >> 16; p[3] = start >> 8; p[4] = start; p[6] = rep; p[8] = end >> 16; p[9] = end >> 8; p[10] = end;
    command(p);
    M.st = 1; M.start = start; M.end = end; M.rep = rep; M.f = start; M.k = 0; M.nib = 3; samples_since_cmd = 0;
}
static void resume() {
    command(pkt(0x20, 7));
    if (M.st == 2) { M.st = 1; M.nib = 3; }
}
static void seek(int type, uint32_t fad = 0) {
    uint8_t *p = pkt(0x21, type); p[2] = fad >> 16; p[3] = fad >> 8; p[4] = fad;
    command(p);
    M.nib = type == 3 ? 2 : 1;
    if (M.st == 1) M.st = 2;
    if (type == 1) { M.start = fad; M.f = fad; M.k = 0; }
    if (type == 3) M.st = 0;
}
static void pause_() { seek(4); }
// REQ_STAT / CD_SCD against the model: the position is compared when no sample has gone for a while
static void check_status(const char *where) {
    while (cyc - last_go < 400 && M.st == 1) { idle(50); if (M.st != 1) break; if (cyc - last_go > 400) break; }
    // wait for a quiet moment between two samples' mixing (the model and the drive move together at a sample's end)
    uint8_t *p = pkt(0x10, 0); p[4] = 10; command(p);
    if (last_data.size() != 10) { fail("%s: REQ_STAT gives %zu bytes", where, last_data.size()); return; }
    const uint8_t *d = last_data.data();
    int nib = curnib();
    if ((d[0] & 15) != M.nib || nib != M.nib) fail("%s: status %d / register %d, wanted %d (audio state %d)", where, d[0] & 15, nib, M.nib, M.st);
    if (d[1] != (uint8_t)(dtype | (M.st ? M.rep : 0)) && d[1] != (uint8_t)(dtype | M.rep)) fail("%s: byte 1 = %02x, wanted %02x", where, d[1], dtype | M.rep);
    if (d[2] != (M.st ? 0x01 : 0x41)) fail("%s: control/ADR %02x", where, d[2]);
    if (d[4] != 1) fail("%s: index %02x", where, d[4]);
#ifdef FADCHK
    if (M.st) { uint32_t fad = (d[5] << 16) | (d[6] << 8) | d[7]; if (fad != M.f && fad != M.f - 1 && fad != M.f + 1) fail("%s: FAD %u, model %u", where, fad, M.f); }
#else
    if (d[5] || d[6] || d[7]) fail("%s: FAD bytes %02x%02x%02x without CDDA_FAD", where, d[5], d[6], d[7]);
#endif
    p = pkt(0x40, 1); p[4] = 14; command(p);
    if (last_data.size() != 14) { fail("%s: CD_SCD gives %zu bytes", where, last_data.size()); return; }
    static const int code[4] = {0x15, 0x11, 0x12, 0x13};
    if (last_data[1] != code[M.st] || last_data[3] != 14) fail("%s: CD_SCD status %02x len %d, wanted %02x", where, last_data[1], last_data[3], code[M.st]);
}
static void wait_samples(long n) {          // until n more samples have gone to the mixer (or the model stops playing)
    long t0 = n_samples, t = 0;
    while (n_samples - t0 < n && M.st == 1) { idle(997); if (++t > 40000000 / 997) { fail("no samples (%ld of %ld)", n_samples - t0, n); return; } }
}
static void wait_end() {      // until the range is over (the model's end); a bound from its length (a sector is 1.33 M clocks; the slow supply doubles it)
    long left = (long)M.end - (long)M.f + 3, t = 0, lim = (left * 2800000L * (M.rep == 15 ? 1 : M.rep + 1) + 60000000L) / 2000;
    while (M.st == 1) { idle(2000); if (++t > lim) { fail("the range never ends"); return; } }
    idle(3000);
}
static void read_check(uint32_t fad, int nsect) {   // CD_READ by PIO, user data: bytes 16.. of the sector as the disc service wrote it
    uint8_t *p = pkt(0x30, 0x20); p[2] = fad >> 16; p[3] = fad >> 8; p[4] = fad; p[9] = nsect >> 8; p[10] = nsect;
    command(p);
    if (M.st) { M.st = 0; if (M.nib == 3) M.nib = 1; }
    if (last_data.size() != (size_t)nsect * 2048) { fail("CD_READ gave %zu bytes", last_data.size()); return; }
    for (int s = 0; s < nsect; s++) for (int i = 0; i < 2048; i++)
        if (last_data[s * 2048 + i] != sectorByte(fad + s, 16 + i)) { fail("CD_READ sector %u byte %d: %02x, wanted %02x", fad + s, i, last_data[s * 2048 + i], sectorByte(fad + s, 16 + i)); return; }
}
static void toc_check(int area) {
    uint8_t *p = pkt(0x14, area); p[3] = 0x01; p[4] = 0x98; command(p);
    if (last_data.size() != 408) { fail("GET_TOC gave %zu bytes", last_data.size()); return; }
    for (int i = 0; i < 408; i++) { uint64_t b = infobeat(INFO_B + (area ? 64 : 0) + i / 8); if (last_data[i] != (uint8_t)(b >> (8 * (i & 7)))) { fail("GET_TOC byte %d: %02x, wanted %02x", i, last_data[i], (uint8_t)(b >> (8 * (i & 7)))); return; } }
}
static void expect_silence_after(long clocks, const char *where) {
    long n0 = n_samples; idle(clocks);
    if (n_samples != n0) fail("%s: %ld samples went to the mixer while the audio is not playing", where, n_samples - n0);
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    int seed = argc > 1 ? atoi(argv[1]) : 1; std::string test = argc > 2 ? argv[2] : "all";
    rng.seed(seed);
    m = new Vcd_top;
    memset(ring, 0x5A, sizeof ring);
    dtype = (uint8_t[]){0x80, 0x80, 0x20}[rng() % 3]; ntoc = 2; nsess = 2;
    m->rst = 1; m->mono = 0; m->p_raddr = 0x3FF; idle(4); m->rst = 0; idle(20);
    m->disc_present = 1; idle(60);
    command(pkt(0x71, 0));
    M.nib = (dtype == 0x80 || dtype == 0x20) ? 1 : 2;
    int ntests = 0;
    auto run = [&](const char *name) { return test == "all" || test == name; };
    // levels: full, centre (the games set the left input to 0x0f and the right one to 0x1f)
    if (run("once")) {      // a range once; its end; the status on the way
        ntests++; setcd(0, 15, 0x0f); setcd(1, 15, 0x1f);
        check_status("idle");
        play(2001 + 7, 2001 + 7 + 30, 0);
        check_status("playing, start");
        wait_samples(3000); check_status("playing");
        wait_end();
        check_status("ended");
        expect_silence_after(20000, "after the end");
    }
    if (run("repeat")) {    // a repeat count: the range three times, then it ends
        ntests++; setcd(0, 15, 0x1f); setcd(1, 15, 0x0f);
        long l0 = n_loops;
        play(5000, 5000 + 6, 2);
        wait_end();
        if (n_loops - l0 != 2) fail("repeat 2 looped %ld times", n_loops - l0);
        check_status("repeat ended");
    }
    if (run("forever")) {   // 15: until paused; the loop count and the status while it goes round
        ntests++; setcd(0, 12, 0x03); setcd(1, 9, 0x13);
        long l0 = n_loops;
        play(70000, 70000 + 5, 15);
        long t = 0; while (n_loops - l0 < 3 && ++t < 100000) idle(5000);
        if (n_loops - l0 < 3) fail("repeat 15 did not loop");
        check_status("looping");
        pause_(); idle(3000); check_status("paused (looping)");
        expect_silence_after(30000, "paused");
        seek(3); check_status("stopped");
    }
    if (run("pause")) {     // pause and resume: no sample lost, none repeated; a seek while paused
        ntests++; setcd(0, 15, 0x1f); setcd(1, 15, 0x0f);
        play(9000 + 3, 9000 + 40, 0);
        wait_samples(2500);
        pause_(); idle(10000);
        check_status("paused");
        long n0 = n_samples; expect_silence_after(40000, "paused"); (void)n0;
        resume(); check_status("resumed");
        wait_samples(1800);
        pause_(); idle(6000);
        seek(1, 9000 + 20); idle(60000);
        check_status("seek while paused");
        resume();
        wait_samples(1500);
        check_status("playing after seek");
        wait_end();
        check_status("ended after seek");
        // a seek to a place whose chunk is not in the ring, then a resume: the drive has to fetch it
        play(9100, 9100 + 60, 0); wait_samples(800);
        pause_(); idle(4000);
        seek(1, 14000 + 5); idle(300000);
        resume(); wait_samples(1500);
        check_status("playing after a far seek");
        seek(3);
    }
    if (run("stop")) {      // a stop, a play over a play, a seek that stops
        ntests++; setcd(0, 15, 0x1f); setcd(1, 15, 0x0f);
        play(12000, 12000 + 50, 0);
        wait_samples(1200);
        play(13000 + 31, 13000 + 80, 1);     // over a play
        wait_samples(4000);
        seek(3); idle(5000); check_status("stop"); expect_silence_after(30000, "stopped");
        resume();                              // nothing to resume
        expect_silence_after(30000, "resume of nothing");
        play(14000, 14000 + 3, 0);
        wait_end();
    }
    if (run("read")) {      // data reads end the audio and give the right bytes; a TOC and a session read while playing do not disturb it
        ntests++; setcd(0, 15, 0x1f); setcd(1, 15, 0x0f);
        play(20000 + 5, 20000 + 70, 0);
        wait_samples(2000);
        toc_check(0); toc_check(1);
        { uint8_t *p = pkt(0x15, 0); p[2] = 0; p[4] = 6; command(p); if (last_data.size() != 6) fail("REQ_SES gave %zu bytes", last_data.size()); }
        wait_samples(1500);
        check_status("TOC while playing");
        wait_samples(2000);
        read_check(20050, 2);                  // ends the audio
        check_status("after the read"); expect_silence_after(20000, "after a read");
        play(20100, 20100 + 12, 0);            // and again
        wait_end();
        read_check(150, 1);
        // a data window that the audio has overwritten: sectors 20050-20051 are in the ring's window; the audio takes their slots (FAD + 1024); the read has to ask again
        read_check(20050, 2);
        play(20050 + 1024 - 3, 20050 + 1024 + 40, 0); wait_end();
        read_check(20050, 2);
    }
    if (run("readslow")) {  // a data read while a chunk's request is out (a slow supply): it waits for the supply, the data are right, the audio is over
        ntests++; setcd(0, 15, 0x1f); setcd(1, 15, 0x0f);
        dlat_min = 300000; dlat_max = 2000000;
        play(25000 + 7, 25000 + 90, 0);
        wait_samples(20);                      // (the first chunk is there; the next one's request is out for 3 to 20 ms)
        read_check(25500, 1);
        check_status("after the slow read"); expect_silence_after(20000, "after the slow read");
        play(25100, 25100 + 5, 0); wait_end();
        dlat_min = 200; dlat_max = 600;
    }
    if (run("tocstress")) { // GET_TOC and REQ_SES over and over while the audio plays: the backing-store port is shared (a sample may be a little late then; the data and the samples must be right)
        ntests++; setcd(0, 15, 0x1f); setcd(1, 15, 0x0f); allow_late = true;
        play(50000, 50000 + 40, 0);
        for (int i = 0; i < 60 && M.st == 1; i++) {
            toc_check(i & 1);
            if (i % 4 == 0) { uint8_t *p = pkt(0x15, 0); p[2] = i & 1; p[4] = 6; command(p); if (last_data.size() != 6) fail("REQ_SES gave %zu bytes", last_data.size()); }
            idle(rng() % 3000);
        }
        wait_end(); allow_late = false;
    }
    if (run("levels")) {    // levels and pans of the CD inputs, MONO, every value of the level and of the pan, changed between samples
        ntests++;
        play(30000, 30000 + 4, 15);
        for (int i = 0; i < 60; i++) {
            wait_samples(300 + rng() % 400);
            int ch = rng() % 2;
            switch (rng() % 6) {
            case 0: setcd(ch, rng() % 16, rng() % 32); break;
            case 1: fxw(16 + ch, rng(), 1 + rng() % 3); break;
            case 2: fxw(rng() % 32, rng()); break;                  // other words (the effect outputs' levels): not the CD's
            case 3: setmono(rng() % 2); break;
            case 4: setcd(0, 15, 0x1f); setcd(1, 15, 0x0f); break;
            default: setcd(ch, 1 + rng() % 15, (rng() % 2) * 16 + rng() % 16); break;
            }
        }
        pause_(); idle(5000);
        setmono(false);
    }
    if (run("slow")) {      // a slow supply: the chunk is not there when its first sector is due; nothing but the right samples may go
        ntests++; setcd(0, 15, 0x1f); setcd(1, 15, 0x0f);
        dlat_min = 800000; dlat_max = 40000000;      // up to 0.4 s a chunk (a chunk lasts 0.43 s)
        play(40000 + 11, 40000 + 100, 0);
        wait_end();
        dlat_min = 200; dlat_max = 600;
    }
    if (run("rand")) {      // random commands
        ntests++; setcd(0, 15, 0x1f); setcd(1, 15, 0x0f);
        for (int i = 0; i < 40 && bad == 0; i++) {
            switch (rng() % 9) {
            case 0: case 1: { uint32_t s = rng() % 3 ? 1000 + rng() % 300000 : 3 + rng() % 40, len = 1 + rng() % 70; play(s, s + len, rng() % 3 == 0 ? rng() % 3 : 0); break; }
            case 2: pause_(); break;
            case 3: resume(); break;
            case 4: seek(1, 1000 + rng() % 300000); break;
            case 5: seek(3); break;
            case 6: read_check(150 + rng() % 5000, 1); break;
            case 7: toc_check(rng() % 2); break;
            default: check_status("random"); break;
            }
            { int r = rng() % 10; idle(r < 5 ? rng() % 20000 : r < 8 ? 20000 + rng() % 300000 : rng() % 3000000); }
            if (rng() % 5 == 0) { setcd(rng() % 2, rng() % 16, rng() % 32); }
        }
        pause_(); seek(3);
    }
    idle(2000);
#ifdef EQREF
    if (m->mism) fail("lock-step: an output differs from the reference dc_g1");
#endif
    if (n_late && !allow_late) fail("%ld samples were given to the mixer within 85 clocks of the tick (the engine reads the sums in the first clocks of its step)", n_late);
    printf("seed %d: %ld clocks, %d tests, samples %ld, loops %ld, disc requests %ld, late %ld: %s (%ld differences)\n", seed, cyc, ntests, n_samples, n_loops, nreq, n_late, bad ? "FAIL" : "PASS", bad);
    return bad ? 1 : 0;
}
