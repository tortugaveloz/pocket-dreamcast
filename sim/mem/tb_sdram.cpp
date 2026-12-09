// tb_sdram.cpp : rtl/mem/dc_sdram.sv against a model of the SDRAM chip (CL 3, burst length 1, the datasheet's times
// checked in clocks of 10 ns) and a plain array. Three clients at random: the sound RAM (S), the CPU's main RAM (A),
// the others (B: main RAM in its own part and the aux space). Every read word is compared with what the array holds
// for what the client wrote; the chip's rules, the refresh interval and the bus are checked every clock.
//   Vdc_sdram [seed] [clocks]
#include "Vdc_sdram.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <random>

static Vdc_sdram *t;
static std::mt19937_64 rng;
static uint32_t R(uint32_t n) { return (uint32_t)(rng() % n); }
static long errors, cyc;
#define ERR(...) do { if (errors++ < 20) { printf("cyc %ld: ", cyc); printf(__VA_ARGS__); printf("\n"); fflush(stdout); } } while (0)

// ---------------------------------------------------------------------------------------------- the chip
#include "sdram_chip.h"
static SdramChip chip;
static std::vector<uint16_t> &mem = chip.mem;
static long &n_act = chip.n_act, &n_pre = chip.n_pre, &n_rd = chip.n_rd, &n_wr = chip.n_wr, &n_ref = chip.n_ref;
static void chip_step()
{
    uint16_t dq = 0;
    chip.step(cyc, t->pad_cke, t->pad_ras_n, t->pad_cas_n, t->pad_we_n, t->pad_ba, t->pad_a, t->pad_dqm, t->pad_dq_oe, t->pad_dq_o, dq,
              [&](const char *m) { if (errors++ < 20) { printf("cyc %ld: %s\n", cyc, m); fflush(stdout); } });
    t->pad_dq_i = dq;
}

// ---------------------------------------------------------------------------------------------- the clients
struct Rd { bool busy = false; uint32_t addr; bool burst; int beats; int got; };
static int step_count;
// reference arrays: what the clients wrote (the same words as the chip's, kept apart)
static std::vector<uint16_t> ref_snd(1u << 20);
static std::vector<uint8_t> ref_main(1u << 24), ref_aux(1u << 24);
static std::vector<uint8_t> ref_main_ok(1u << 24), ref_aux_ok(1u << 24);        // 1 once written

int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    uint64_t seed = argc > 1 ? strtoull(argv[1], 0, 0) : 1;
    long clocks = argc > 2 ? strtol(argv[2], 0, 0) : 300000;
    int b_rate = argc > 3 ? atoi(argv[3]) : 12;                  // B's requests a hundred clocks (the stream buffers' tests: a quiet B)
    rng.seed(seed);
    t = new Vdc_sdram;
    // client state
    struct { bool busy; bool we; uint32_t addr; uint16_t d; uint8_t be; int wait; } S = {};
    struct Cl {
        bool rd_busy = false, wr_busy = false;
        uint32_t rd_addr = 0, wr_addr = 0; bool rd_burst = false; bool main = true; int got = 0; int wait = 0;
        uint64_t wd = 0; uint8_t be = 0; uint32_t base = 0;
        int tag; int kind = 0; long t_acc = 0; int cool = 0;
    } A, B;
    uint32_t lastA = 0;                                         // the last line A asked for (the stream buffers: runs of consecutive lines, writes into them)
    A.base = 0x000000; B.base = 0x800000;                       // A: main 0-8 MiB; B: main 8-16 MiB and the aux space
    long reads = 0, writes = 0, snd_reads = 0, snd_writes = 0, fast_reads = 0;
    long s_lat_max = 0, s_lat_sum = 0, s_lat_n = 0, s_t0 = 0;
    long a_lat_max = 0, a_t0 = 0;
    // the first 64 KiB of the main RAM hold known, different words from the start (the stream buffers' tests: a read of a neighbour line that returns the wrong line is seen)
    for (uint32_t a = 0; a < 65536; a++) { uint8_t v = (uint8_t)(R(256)); chip.wr8_main(a, v); ref_main[a] = v; ref_main_ok[a] = 1; }
    // reset
    t->clk = 0; t->rst = 1; t->snd_req = 0; t->a_rd_req = 0; t->a_wr_req = 0; t->b_rd_req = 0; t->b_wr_req = 0;
    for (int i = 0; i < 4; i++) { t->clk = 0; t->eval(); t->clk = 1; t->eval(); }
    t->rst = 0;
    bool started = false;
    for (cyc = 0; cyc < clocks; cyc++) {
        // ---- the second half of the previous cycle done: this cycle's inputs
        t->clk = 0;
        // chip: sees the pads as they are after the edge
        chip_step();
        // clients decide (they act on the outputs as of this cycle)
        if (t->ready && !started) { started = true; }
        if (started) {
            // S
            if (!S.busy) {
                if (R(100) < 40) {
                    S.busy = true; S.we = R(100) < 40;
                    uint32_t region = R(8) == 0 ? R(1u << 20) : (R(4) << 10) | R(1u << 10) | (R(2) ? 0 : (R(1u << 10) << 10));
                    S.addr = region & 0xFFFFF; S.d = R(65536); S.be = S.we ? (R(4) ? 3 : 1 + R(2)) : 3;
                    s_t0 = cyc;
                }
            }
            t->snd_req = S.busy; t->snd_we = S.we; t->snd_be = S.be; t->snd_addr = S.addr; t->snd_wdata = S.d;
            // A and B: new requests
            auto newreq = [&](Cl &c, bool isB) {
                if (c.cool > 0) c.cool--;
                if (!c.rd_busy && !c.wr_busy && c.cool == 0 && R(100) < (isB ? b_rate : 12)) {
                    bool wr = R(100) < (isB ? 45 : 20);
                    c.main = !isB || R(2);
                    uint32_t span = (c.main ? 0x800000u : 0x1000000u);
                    uint32_t off = (R(3) == 0 ? R(span) : (R(8) << 12) | R(1u << 12)) % span;
                    if (!isB && R(100) < 55) off = (lastA + 32 * (R(8) == 0 ? 0 : R(5) == 0 ? 2 : 1)) % span;       // A: mostly the next line (SDR_SB), now and then the same or one on
                    else if (!isB && R(100) < 20) off = (lastA + 32 + 8 * R(4)) % span;
                    if (!isB && c.main && R(2)) off %= 65536;                              // (half of A's accesses in the primed 64 KiB)
                    uint32_t base = c.main ? (isB ? 0x800000u : 0u) : 0u;
                    if (wr) {
                        c.wr_busy = true; c.wr_addr = (base + off) & ~7u & 0xFFFFFF; c.wd = ((uint64_t)R(1u << 31) << 32) | R(1u << 31) | (uint64_t)R(2) << 63;
                        c.be = R(3) ? 0xFF : R(256);
                    } else {
                        c.rd_busy = true; c.rd_burst = R(2); c.rd_addr = (base + off) & 0xFFFFFF; if (c.rd_burst) c.rd_addr &= (R(3) == 0 ? ~7u : ~31u); else c.rd_addr &= ~7u;     // (a burst may start at the beat it needs first: the line's beats wrap)
                        c.kind = R(2); if (!isB) lastA = c.rd_addr & ~31u;
                        c.got = 0;
                    }
                }
            };
            newreq(A, false); newreq(B, true);
            t->a_rd_req = A.rd_busy && !(A.wait & 0x100); t->a_rd_addr = A.rd_addr >> 3; t->a_rd_burst = A.rd_burst; t->a_rd_kind = A.kind;
            t->a_wr_req = A.wr_busy; t->a_wr_addr = A.wr_addr >> 3; t->a_wr_data = A.wd; t->a_wr_be = A.be;
            t->b_rd_req = B.rd_busy && !(B.wait & 0x100); t->b_rd_main = B.main; t->b_rd_addr = B.rd_addr >> 3; t->b_rd_burst = B.rd_burst;
            t->b_wr_req = B.wr_busy; t->b_wr_main = B.main; t->b_wr_addr = B.wr_addr >> 3; t->b_wr_data = B.wd; t->b_wr_be = B.be;
        }
        t->eval();
        // ---- what the DUT answers in this cycle (outputs of the registers/comb)
        if (started) {
            // S answers
            if (S.busy && t->snd_ack) {
                uint16_t &r = ref_snd[S.addr];
                if (S.we) {
                    r = (r & ~((S.be & 1 ? 0xff : 0) | (S.be & 2 ? 0xff00 : 0))) | (S.d & ((S.be & 1 ? 0xff : 0) | (S.be & 2 ? 0xff00 : 0)));
                    snd_writes++;
                } else {
                    if (t->snd_rdata != r) ERR("sound RAM read %05x: got %04x expected %04x", S.addr, t->snd_rdata, r);
                    snd_reads++;
                }
                long lat = cyc - s_t0; s_lat_sum += lat; s_lat_n++; if (lat > s_lat_max) s_lat_max = lat;
                S.busy = false;
            }
            auto check_wr = [&](Cl &c, bool ready) {
                if (c.wr_busy && ready) {
                    std::vector<uint8_t> &m = c.main ? ref_main : ref_aux, &ok = c.main ? ref_main_ok : ref_aux_ok;
                    for (int i = 0; i < 8; i++) if (c.be >> i & 1) { m[c.wr_addr + i] = (c.wd >> (8 * i)) & 0xff; ok[c.wr_addr + i] = 1; }
                    c.wr_busy = false; writes++; if (&c == &A) c.cool = 2;       // (dc_top's write queue: a read comes two clocks after a write was taken at the earliest; the stream buffers rely on it)
                }
            };
            check_wr(A, t->a_wr_ready); check_wr(B, t->b_wr_ready);
            auto rd_accept = [&](Cl &c, bool ready) { if (c.rd_busy && c.got == 0 && ready && !(c.wait & 0x100)) { c.wait |= 0x100; c.tag = 0; c.t_acc = cyc; } };
            rd_accept(A, t->a_rd_ready); rd_accept(B, t->b_rd_ready);
            auto rd_data = [&](Cl &c, bool valid, uint64_t d, bool last) {
                if (!valid) return;
                if (!c.rd_busy || !(c.wait & 0x100)) { ERR("read data nobody asked for"); return; }
                std::vector<uint8_t> &m = c.main ? ref_main : ref_aux, &ok = c.main ? ref_main_ok : ref_aux_ok;
                uint32_t addr = c.rd_burst ? (c.rd_addr & ~31u) + 8 * (((c.rd_addr >> 3) + c.got) & 3) : c.rd_addr;
                for (int i = 0; i < 8; i++) if (ok[addr + i]) {
                    uint8_t g = (d >> (8 * i)) & 0xff;
                    if (g != m[addr + i]) ERR("%s read %06x+%d: got %02x expected %02x", c.main ? "main" : "aux", addr, i, g, m[addr + i]);
                }
                if (c.got == 0 && cyc - c.t_acc < 9) fast_reads++;       // (a stream buffer's hit: a read from the chip takes 14 clocks to its first beat)
                c.got++;
                bool should_last = !c.rd_burst || c.got == 4;
                if (last != should_last) ERR("rd_last %d at beat %d of %d", last, c.got, c.rd_burst ? 4 : 1);
                if (should_last) { c.rd_busy = false; c.wait = 0; reads++; if (R(2)) c.cool = 25 + R(40); }       // (the CPU computes a while between fills: the idle memory prefetches)
            };
            rd_data(A, t->a_rd_valid, t->a_rd_data, t->a_rd_last);
            rd_data(B, t->b_rd_valid, t->b_rd_data, t->b_rd_last);
        }
        {
            static long a_t = 0, b_t = 0, s_t = 0;
            a_t = (A.rd_busy || A.wr_busy) ? a_t + 1 : 0; b_t = (B.rd_busy || B.wr_busy) ? b_t + 1 : 0; s_t = S.busy ? s_t + 1 : 0;
            if (a_t > 3000 || b_t > 3000 || s_t > 3000) { ERR("a client waits for more than 3000 clocks (A %ld B %ld S %ld)", a_t, b_t, s_t); break; }
        }
        t->clk = 1; t->eval();
        (void)a_lat_max; (void)a_t0; (void)step_count;
    }
    printf("seed %llu: %ld clocks, init done %d; ACT %ld PRE %ld RD %ld WR %ld REF %ld; client reads %ld (%ld answered in under 9 clocks) writes %ld; sound reads %ld writes %ld; sound latency avg %.1f max %ld; errors %ld\n",
           (unsigned long long)seed, clocks, (int)started, n_act, n_pre, n_rd, n_wr, n_ref, reads, fast_reads, writes, snd_reads, snd_writes,
           s_lat_n ? (double)s_lat_sum / s_lat_n : 0.0, s_lat_max, errors);
    if (!started) errors++;
    printf(errors ? "FAIL\n" : "PASS\n");
    return errors ? 1 : 0;
}
