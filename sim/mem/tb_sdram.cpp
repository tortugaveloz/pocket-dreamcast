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
static std::vector<uint16_t> mem(1u << 25);
static int rows[4]; static bool opened[4];
static long t_act[4], t_pre[4], t_wr[4], t_ref = -1000, t_actany = -1000, t_rd = -1000, t_mrs = -1000, t_lastref = 0;
static bool mode_set;
static uint16_t rd_v[16]; static long rd_c[16]; static int rd_b[16];
static long n_act, n_pre, n_rd, n_wr, n_ref;
static uint32_t key(int ba, int row, int col) { return (uint32_t)ba << 23 | (uint32_t)row << 10 | (col & 0x3ff); }
// the controller's map of the three spaces to chip keys, written again here from the header comment of dc_sdram.sv
static uint32_t k_snd(uint32_t h) { return key(3, h >> 10, h & 0x3ff); }                       // sound RAM halfword
static uint32_t k_main(uint32_t byte) { return key((byte >> 11) & 1, byte >> 12, (byte >> 1) & 0x3ff); }
static uint32_t k_aux(uint32_t byte) { return key(2, byte >> 11, (byte >> 1) & 0x3ff); }

static void chip_step()
{
    static const long N_RCD = 2, N_RP = 2, N_RAS = 5, N_RFC = 7, N_RRD = 2, N_WR = 3, N_MRD = 2;
    bool cke = t->pad_cke;
    int ba = t->pad_ba, a = t->pad_a, dm = t->pad_dqm;
    bool oe = t->pad_dq_oe;
    // the read data due now
    bool driving = false;
    for (int i = 0; i < 16; i++) if (rd_c[i] == cyc) { t->pad_dq_i = rd_v[i]; driving = true; if (oe) ERR("DQ contention"); }
    if (!driving) t->pad_dq_i = 0xDEAD ^ (uint16_t)cyc;                                       // rubbish when nobody drives
    if (!cke) return;
    int c = t->pad_ras_n << 2 | t->pad_cas_n << 1 | t->pad_we_n;
    if (c != 7 && mode_set == false && c != 0 && cyc - t_mrs < 0) {}
    if (c != 7 && cyc - t_ref < N_RFC) ERR("command %d inside tRFC", c);
    if (c != 7 && c != 0 && c != 1 && c != 2 && !mode_set) ERR("command %d before the mode register", c);
    if (c != 7 && mode_set && cyc - t_mrs < N_MRD) ERR("command %d inside tMRD", c);
    switch (c) {
    case 3:
        if (opened[ba]) ERR("ACT to open bank %d", ba);
        if (cyc - t_pre[ba] < N_RP) ERR("tRP before ACT");
        if (cyc - t_actany < N_RRD) ERR("tRRD");
        if (cyc - t_act[ba] < N_RAS + N_RP) ERR("tRC");
        opened[ba] = true; rows[ba] = a; t_act[ba] = cyc; t_actany = cyc; n_act++; break;
    case 2:
        for (int b = 0; b < 4; b++) if ((a & 0x400) || b == ba) {
            if (opened[b] && cyc - t_act[b] < N_RAS) ERR("tRAS");
            if (opened[b] && cyc - t_wr[b] < N_WR) ERR("tWR");
            for (int i = 0; i < 16; i++) if (rd_c[i] >= cyc + 3 && rd_b[i] == b) ERR("PRECHARGE cuts a read short");
            opened[b] = false; t_pre[b] = cyc;
        }
        n_pre++; break;
    case 4: {
        if (!opened[ba]) ERR("WRITE to closed bank %d", ba);
        if (cyc - t_act[ba] < N_RCD) ERR("tRCD (write)");
        if (!oe) ERR("WRITE without DQ driven");
        for (int i = 0; i < 16; i++) if (rd_c[i] == cyc || rd_c[i] == cyc + 1) {}
        uint32_t k = key(ba, rows[ba], a & 0x3ff);
        uint16_t v = mem[k];
        if (!(dm & 1)) v = (v & 0xff00) | (t->pad_dq_o & 0x00ff);
        if (!(dm & 2)) v = (v & 0x00ff) | (t->pad_dq_o & 0xff00);
        mem[k] = v; t_wr[ba] = cyc; n_wr++;
        break;
    }
    case 5: {
        if (!opened[ba]) ERR("READ from closed bank %d", ba);
        if (cyc - t_act[ba] < N_RCD) ERR("tRCD (read)");
        if (oe) ERR("READ while DQ driven");
        int s = (int)((cyc + 3) & 15);
        rd_c[s] = cyc + 3; rd_v[s] = mem[key(ba, rows[ba], a & 0x3ff)]; rd_b[s] = ba; t_rd = cyc; n_rd++;
        break;
    }
    case 1:
        for (int b = 0; b < 4; b++) {
            if (opened[b]) ERR("REF with bank %d open", b);
            if (cyc - t_pre[b] < N_RP) ERR("REF inside tRP");
        }
        if (mode_set && cyc - t_lastref > 800) ERR("refresh interval %ld clocks", cyc - t_lastref);
        t_ref = cyc; t_lastref = cyc; n_ref++; break;
    case 0:
        for (int b = 0; b < 4; b++) if (opened[b]) ERR("MRS with bank %d open", b);
        if (a != 0x030) ERR("mode register %04x (CL 3, BL 1 is 0030)", a);
        mode_set = true; t_mrs = cyc; break;
    default: break;
    }
    if (mode_set && cyc - t_lastref > 800 && n_ref > 0) { ERR("no refresh for %ld clocks", cyc - t_lastref); t_lastref = cyc; }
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
    rng.seed(seed);
    t = new Vdc_sdram;
    for (auto &x : mem) x = 0;
    for (int i = 0; i < 16; i++) rd_c[i] = -1;
    for (int b = 0; b < 4; b++) t_act[b] = t_pre[b] = t_wr[b] = -1000;
    // client state
    struct { bool busy; bool we; uint32_t addr; uint16_t d; uint8_t be; int wait; } S = {};
    struct Cl {
        bool rd_busy = false, wr_busy = false;
        uint32_t rd_addr, wr_addr; bool rd_burst; bool main; int got; int wait;
        uint64_t wd; uint8_t be; uint32_t base;
        int tag;
    } A, B;
    A.base = 0x000000; B.base = 0x800000;                       // A: main 0-8 MiB; B: main 8-16 MiB and the aux space
    long reads = 0, writes = 0, snd_reads = 0, snd_writes = 0;
    long s_lat_max = 0, s_lat_sum = 0, s_lat_n = 0, s_t0 = 0;
    long a_lat_max = 0, a_t0 = 0;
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
                if (!c.rd_busy && !c.wr_busy && R(100) < 12) {
                    bool wr = R(100) < 45;
                    c.main = !isB || R(2);
                    uint32_t span = (c.main ? 0x800000u : 0x1000000u);
                    uint32_t off = (R(3) == 0 ? R(span) : (R(8) << 12) | R(1u << 12)) % span;
                    uint32_t base = c.main ? (isB ? 0x800000u : 0u) : 0u;
                    if (wr) {
                        c.wr_busy = true; c.wr_addr = (base + off) & ~7u & 0xFFFFFF; c.wd = ((uint64_t)R(1u << 31) << 32) | R(1u << 31) | (uint64_t)R(2) << 63;
                        c.be = R(3) ? 0xFF : R(256);
                    } else {
                        c.rd_busy = true; c.rd_burst = R(2); c.rd_addr = (base + off) & 0xFFFFFF; if (c.rd_burst) c.rd_addr &= ~31u; else c.rd_addr &= ~7u;
                        c.got = 0;
                    }
                }
            };
            newreq(A, false); newreq(B, true);
            t->a_rd_req = A.rd_busy && !(A.wait & 0x100); t->a_rd_addr = A.rd_addr >> 3; t->a_rd_burst = A.rd_burst;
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
                    c.wr_busy = false; writes++;
                }
            };
            check_wr(A, t->a_wr_ready); check_wr(B, t->b_wr_ready);
            auto rd_accept = [&](Cl &c, bool ready) { if (c.rd_busy && c.got == 0 && ready && !(c.wait & 0x100)) { c.wait |= 0x100; c.tag = 0; } };
            rd_accept(A, t->a_rd_ready); rd_accept(B, t->b_rd_ready);
            auto rd_data = [&](Cl &c, bool valid, uint64_t d, bool last) {
                if (!valid) return;
                if (!c.rd_busy || !(c.wait & 0x100)) { ERR("read data nobody asked for"); return; }
                std::vector<uint8_t> &m = c.main ? ref_main : ref_aux, &ok = c.main ? ref_main_ok : ref_aux_ok;
                uint32_t addr = c.rd_addr + 8 * c.got;
                for (int i = 0; i < 8; i++) if (ok[addr + i]) {
                    uint8_t g = (d >> (8 * i)) & 0xff;
                    if (g != m[addr + i]) ERR("%s read %06x+%d: got %02x expected %02x", c.main ? "main" : "aux", addr, i, g, m[addr + i]);
                }
                c.got++;
                bool should_last = !c.rd_burst || c.got == 4;
                if (last != should_last) ERR("rd_last %d at beat %d of %d", last, c.got, c.rd_burst ? 4 : 1);
                if (should_last) { c.rd_busy = false; c.wait = 0; reads++; }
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
    printf("seed %llu: %ld clocks, init done %d; ACT %ld PRE %ld RD %ld WR %ld REF %ld; client reads %ld writes %ld; sound reads %ld writes %ld; sound latency avg %.1f max %ld; errors %ld\n",
           (unsigned long long)seed, clocks, (int)started, n_act, n_pre, n_rd, n_wr, n_ref, reads, writes, snd_reads, snd_writes,
           s_lat_n ? (double)s_lat_sum / s_lat_n : 0.0, s_lat_max, errors);
    if (!started) errors++;
    printf(errors ? "FAIL\n" : "PASS\n");
    return errors ? 1 : 0;
}
