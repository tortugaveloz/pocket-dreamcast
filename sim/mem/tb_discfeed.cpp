// tb_discfeed.cpp : rtl/soc/dc_discfeed.sv against a model of the bridge's target command (discfeed_top.sv).
//   Vdiscfeed_top [seed] [requests] [errors] [writes info]
// With writes and info (tools/make_disc_json.py --writes --info of a cue): the instance's memory writes are made through the bridge-write
// inputs first; the information block must then come out of the generator (gen_wr) word for word as tools/make_disc_image.py makes it (words
// 0-263), with no command; a request's sectors are read from the file of the last track starting at or before them (slot 2 + k, offset
// 2352 (LBA - the file's first LBA)), a command ending at the next track's start or the ring's wrap.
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
    std::vector<uint32_t> info; std::vector<uint32_t> tst(16, 0); int ntk = 0;
    std::deque<std::pair<uint32_t,uint32_t>> bw;
    if (argc > 5) {
        FILE *f = fopen(argv[4], "rb"); uint32_t p[2]; while (fread(p, 4, 2, f) == 2) {
            bw.push_back({p[0], p[1]});
            if (p[0] >= 0x05000800 && p[0] < 0x05000840) tst[(p[0] - 0x05000800) / 4] = p[1];
            if (p[0] == 0x05000FFC) ntk = p[1] & 15; }
        fclose(f);
        f = fopen(argv[5], "rb"); uint32_t w; while (fread(&w, 4, 1, f) == 1) info.push_back(w); fclose(f);
    }
    bool tk = ntk != 0;
    std::vector<uint32_t> gen(264, 0xDEADBEEF); long long ngen = 0;
    Vdiscfeed_top *t = new Vdiscfeed_top;
    t->clk = 0; t->clk_74a = 0; t->rst = 1; t->disc_req = 0; t->info_tgl = 0; t->errs = errs; t->rnd = 0; t->disc_fad = 0; t->disc_cnt = 0;
    t->br_wr = 0; t->br_addr = 0; t->br_data = 0;
    long long now = 0, n_clk = 0, n_74 = 5000, errors = 0;           // ps; clk toggles every 5000, clk_74a every 6734
    long long next_clk = 5000, next_74 = 6734;
    std::deque<Cmd> got; long long cmds = 0;
    int phase = 0, req_i = 0; long long deadline = 0; int exp_left = 0; uint32_t exp_fad = 0;
    bool info_asked = false; long long npt = 0; long long clocks = 0; uint32_t fail0 = 0;
    auto tick = [&]() {
        bool c_edge = false, a_edge = false;
        if (next_clk <= next_74) { now = next_clk; next_clk += 5000; t->clk = !t->clk; c_edge = t->clk; }
        else { now = next_74; next_74 += 6734; t->clk_74a = !t->clk_74a; a_edge = t->clk_74a; }
        if (a_edge) {
            t->rnd = (uint32_t)rng();
            if (t->br_wr) t->br_wr = 0;
            else if (!bw.empty()) { t->br_addr = bw.front().first; t->br_data = bw.front().second; t->br_wr = 1; bw.pop_front(); }
        }
        t->eval();
        if (a_edge && t->gen_wr) { uint32_t a = t->gen_word - (0x7FF000 >> 2); if (a < 264) gen[a] = t->gen_data; else { printf("generator word at %x\n", t->gen_word << 2); errors++; } ngen++; }
        if (a_edge && t->c_valid) { got.push_back({t->c_id, t->c_off, t->c_addr, t->c_len, (bool)t->c_pt_on, t->c_pt_addr}); cmds++; }
        return c_edge;
    };
    for (int i = 0; i < 40; i++) tick();
    t->rst = 0;
    while (clocks < 4000000 && !errors) {
        if (!tick()) continue;
        clocks++;
        t->disc_req = 0;
        if (phase == 0) { if (clocks > 100 && bw.empty()) { t->info_tgl = 1; info_asked = true; phase = tk ? 6 : 1; deadline = clocks + 20000; } }
        else if (phase == 6) {                                          // the information block made from the table
            if (!got.empty()) { printf("a command for the information block of a track table\n"); errors++; got.clear(); }
            if (t->disc_present) {
                for (int i = 0; i < 264; i++) if (gen[i] != info[i]) { printf("information word %d (0x%x): %08x, wanted %08x\n", i, 4 * i, gen[i], info[i]); errors++; if (errors > 8) break; }
                if (ngen != 264) { printf("%lld words made, wanted 264\n", ngen); errors++; }
                phase = 3; deadline = clocks + 20000;
            } else if (clocks > deadline) { printf("disc_present never rose\n"); errors++; }
        }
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
            uint32_t fad = 150 + (rng() % 500000); if (rng() % 8 == 0) fad = rng() % 200; if (rng() % 4 == 0) fad = (fad & ~1023u) + 1024 - (rng() % 40); if (rng() % 6 == 0) fad = 547835 - (rng() % 70); if (rng() % 6 == 0) fad = 1126 - (rng() % 80); if (rng() % 7 == 0) fad = 400 + (rng() % 200); if (rng() % 9 == 0) fad = 45100 + (rng() % 120); int cnt = 1 + rng() % (rng() % 2 == 0 ? 64 : 4);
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
                if (errs && !tk && got.size() != (size_t)((exp_left + (int)(exp_fad & 1023) > 1024) ? 2 : 1) + (t->nfail - fail0)) { printf("request %d: %zu commands (count %d, failures %u)\n", req_i, got.size(), exp_left, t->nfail - fail0); errors++; }
                // the commands wanted: runs of the request up to the ring's wrap (2352 bytes a slot, the file contiguous too)
                std::vector<Cmd> want; { uint32_t fad = exp_fad; int left = exp_left; while (left > 0) {
                    int room = 1024 - (fad & 1023); int run = left > room ? room : left; uint32_t lba = fad >= 150 ? fad - 150 : 0;
                    unsigned id = 2; uint32_t off = 0x1000 + 2352 * lba; bool none = false;
                    if (tk) {
                        int k = 0; while (k + 1 < ntk && tst[k + 1] <= lba) k++;
                        if (k + 1 < ntk && (uint32_t)run > tst[k + 1] - lba) run = tst[k + 1] - lba;
                        id = 2 + k; off = 2352 * (lba - tst[k]);
                    }
                    bool pt = 547835 >= fad && 547835 < fad + run;                 // the patch (SF3 USA, dc_discfeed's table) in this run?
                    if (!none) want.push_back({id, off, 0x800000 + 2352 * (fad & 1023), (uint32_t)(2352 * run), pt, 0x800000 + 2352 * (547835 & 1023) + 1956}); fad += run; left -= run; } }
                if (v.size() != want.size()) { printf("request %d (fad %u count %d): %zu commands, wanted %zu\n", req_i, exp_fad, exp_left, v.size(), want.size()); errors++; }
                for (size_t k = 0; k < v.size() && k < want.size(); k++)
                    if (v[k].id != want[k].id || v[k].off != want[k].off || v[k].addr != want[k].addr || v[k].len != want[k].len) {
                        printf("request %d command %zu: id %u off %x addr %x len %u, wanted id %u off %x addr %x len %u\n", req_i, k, v[k].id, v[k].off, v[k].addr, v[k].len, want[k].id, want[k].off, want[k].addr, want[k].len); errors++; }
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
