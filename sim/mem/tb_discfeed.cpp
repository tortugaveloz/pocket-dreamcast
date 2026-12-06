// tb_discfeed.cpp : rtl/soc/dc_discfeed.sv against a model of the bridge's target command (discfeed_top.sv).
//   Vdiscfeed_top [seed] [requests] [errors]
// The information block is asked for when info_tgl flips; then random requests (fad, count 1..64) must each produce, in order, one command a
// sector (offset 0x1000 + 2352 (FAD - 150), ring address 0x800000 + (FAD & 1023) << 12, 2352 bytes) and one disc_done at the end. With errors on,
// a command may fail: it is repeated (the same fields), at most three times.
#include "Vdiscfeed_top.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <random>
#include <deque>
#include <vector>
struct Cmd { unsigned id; uint32_t off, addr, len; bool pt; uint32_t pta; };
int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    uint64_t seed = argc > 1 ? strtoull(argv[1], 0, 0) : 1; int nreq = argc > 2 ? atoi(argv[2]) : 40; bool errs = argc > 3 ? atoi(argv[3]) : 0;
    std::mt19937_64 rng(seed);
    Vdiscfeed_top *t = new Vdiscfeed_top;
    t->clk = 0; t->clk_74a = 0; t->rst = 1; t->disc_req = 0; t->info_tgl = 0; t->errs = errs; t->rnd = 0; t->disc_fad = 0; t->disc_cnt = 0;
    long long now = 0, n_clk = 0, n_74 = 5000, errors = 0;           // ps; clk toggles every 5000, clk_74a every 6734
    long long next_clk = 5000, next_74 = 6734;
    std::deque<Cmd> got; long long cmds = 0;
    int phase = 0, req_i = 0; long long deadline = 0; int exp_left = 0; uint32_t exp_fad = 0;
    bool info_asked = false; long long npt = 0; long long clocks = 0; uint32_t fail0 = 0;
    auto tick = [&]() {
        bool c_edge = false, a_edge = false;
        if (next_clk <= next_74) { now = next_clk; next_clk += 5000; t->clk = !t->clk; c_edge = t->clk; }
        else { now = next_74; next_74 += 6734; t->clk_74a = !t->clk_74a; a_edge = t->clk_74a; }
        if (a_edge) t->rnd = (uint32_t)rng();
        t->eval();
        if (a_edge && t->c_valid) { got.push_back({t->c_id, t->c_off, t->c_addr, t->c_len, (bool)t->c_pt_on, t->c_pt_addr}); cmds++; }
        return c_edge;
    };
    for (int i = 0; i < 40; i++) tick();
    t->rst = 0;
    while (clocks < 4000000 && !errors) {
        if (!tick()) continue;
        clocks++;
        t->disc_req = 0;
        if (phase == 0) { if (clocks > 100) { t->info_tgl = 1; info_asked = true; phase = 1; deadline = clocks + 20000; } }
        else if (phase == 1) {                                          // the information block
            if (!got.empty()) {
                Cmd c = got.front(); got.pop_front();
                if (c.id != 2 || c.off != 0 || c.addr != 0x7FF000 || c.len != 0x1000) { printf("bad info command id %u off %x addr %x len %x\n", c.id, c.off, c.addr, c.len); errors++; }
                phase = 2;
            }
            if (clocks > deadline) { printf("no information command\n"); errors++; }
        } else if (phase == 2) {
            if (t->disc_present) {
                phase = 3; deadline = clocks + 20000;
            } else if (clocks > deadline) { printf("disc_present never rose\n"); errors++; }
            else if (!got.empty()) got.pop_front();                      // (a retry of the info after an error)
        } else if (phase == 3) {                                        // a request
            if (req_i >= nreq) break;
            uint32_t fad = 150 + (rng() % 500000); if (rng() % 8 == 0) fad = rng() % 200; if (rng() % 4 == 0) fad = (fad & ~1023u) + 1024 - (rng() % 40); if (rng() % 6 == 0) fad = 547835 - (rng() % 70); int cnt = 1 + rng() % (rng() % 2 == 0 ? 64 : 4);
            t->disc_fad = fad; t->disc_cnt = cnt; t->disc_req = 1;
            exp_fad = fad; exp_left = cnt; fail0 = t->nfail; phase = 4; deadline = clocks + 200000; got.clear();
        } else if (phase == 4) {
            if (t->disc_done) {
                // the commands of the request, retries (identical, at most three more) folded
                std::vector<Cmd> v; int rep = 0;
                for (auto &c : got) {
                    if (!v.empty() && v.back().id == c.id && v.back().off == c.off && v.back().addr == c.addr && v.back().len == c.len) { if (++rep > 3) { printf("a command repeated more than three times\n"); errors++; } }
                    else { v.push_back(c); rep = 0; }
                }
                if (errs && got.size() != (size_t)((exp_left + (int)(exp_fad & 1023) > 1024) ? 2 : 1) + (t->nfail - fail0)) { printf("request %d: %zu commands (count %d, failures %u)\n", req_i, got.size(), exp_left, t->nfail - fail0); errors++; }
                // the commands wanted: runs of the request up to the ring's wrap (2352 bytes a slot, the file contiguous too)
                std::vector<Cmd> want; { uint32_t fad = exp_fad; int left = exp_left; while (left > 0) {
                    int room = 1024 - (fad & 1023); int run = left > room ? room : left; uint32_t lba = fad >= 150 ? fad - 150 : 0;
                    bool pt = 547835 >= fad && 547835 < fad + run;                 // the patch (SF3 USA, dc_discfeed's table) in this run?
                    want.push_back({2, 0x1000 + 2352 * lba, 0x800000 + 2352 * (fad & 1023), (uint32_t)(2352 * run), pt, 0x800000 + 2352 * (547835 & 1023) + 1956}); fad += run; left -= run; } }
                if (v.size() != want.size()) { printf("request %d (fad %u count %d): %zu commands, wanted %zu\n", req_i, exp_fad, exp_left, v.size(), want.size()); errors++; }
                for (size_t k = 0; k < v.size() && k < want.size(); k++)
                    if (v[k].id != 2 || v[k].off != want[k].off || v[k].addr != want[k].addr || v[k].len != want[k].len) {
                        printf("request %d command %zu: off %x addr %x len %u, wanted off %x addr %x len %u\n", req_i, k, v[k].off, v[k].addr, v[k].len, want[k].off, want[k].addr, want[k].len); errors++; }
                for (size_t k = 0; k < v.size() && k < want.size(); k++) {
                    if (v[k].pt != want[k].pt || (v[k].pt && v[k].pta != want[k].pta)) { printf("request %d command %zu: patch %d at %x, wanted %d at %x\n", req_i, k, v[k].pt, v[k].pta, want[k].pt, want[k].pta); errors++; }
                    if (v[k].pt) npt++; }
                got.clear(); phase = 3; req_i++;
            } else if (clocks > deadline) { printf("request %d (fad %u count %d) never done\n", req_i, exp_fad, exp_left); errors++; }
        }
    }
    printf("seed %llu: %d requests, %lld commands (%lld patched), %lld clocks; errors %lld\n%s\n", (unsigned long long)seed, req_i, cmds, npt, clocks, errors, errors ? "FAIL" : "PASS");
    return errors ? 1 : 0;
}
