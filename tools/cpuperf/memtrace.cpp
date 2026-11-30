// memtrace.cpp : trace-driven model of the CPU's memory system (docs/cpu-perf.md). Input: the address trace of tools/cpuperf/README (written by the
// patched Flycast: 8-byte records {addr, kind, size, aux}); output: I-cache / D-cache miss rates for the current design and for variants, the cost
// of the memory side in cycles per 1000 instructions with the latencies measured in the RTL (tests/cpuperf/memlat.S), uncached reads, stores and the
// store queues.   memtrace <trace> [<trace> ...]   (the traces are processed one after the other, each from cold caches, results summed)
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <deque>
#include <map>
#include <algorithm>
typedef uint32_t u32; typedef uint16_t u16; typedef uint8_t u8; typedef uint64_t u64;
struct Rec { u32 addr; u8 kind; u8 size; u16 aux; };
enum { K_IF = 0, K_LD = 1, K_ST = 2, K_PSQ = 3, K_PREF = 4, K_EV = 5, K_OCBI = 6, K_OCBP = 7, K_OCBWB = 8 };

// ------------------------------------------------------------------------------------------------ a set-associative cache (LRU)
struct Cache {
    int sets, ways, lsh; std::vector<u32> tag; std::vector<u8> val; std::vector<u32> age; u32 clk = 0;
    Cache(int kb, int w, int line = 32) : ways(w) { lsh = __builtin_ctz(line); sets = kb * 1024 / line / w; tag.assign(sets * w, 0); val.assign(sets * w, 0); age.assign(sets * w, 0); }
    int idx(u32 a) const { return (a >> lsh) % sets; }
    u32 tg(u32 a) const { return a >> lsh; }
    int find(u32 a) const { int s = idx(a); for (int w = 0; w < ways; w++) if (val[s * ways + w] && tag[s * ways + w] == tg(a)) return s * ways + w; return -1; }
    bool probe(u32 a) { int i = find(a); if (i >= 0) { age[i] = ++clk; return true; } return false; }
    bool has(u32 a) const { return find(a) >= 0; }
    void fill(u32 a) {
        if (find(a) >= 0) return;
        int s = idx(a), v = s * ways;
        for (int w = 0; w < ways; w++) { int i = s * ways + w; if (!val[i]) { v = i; break; } if (age[i] < age[v]) v = i; }
        val[v] = 1; tag[v] = tg(a); age[v] = ++clk;
    }
    void inval(u32 a) { int i = find(a); if (i >= 0) val[i] = 0; }
    void inval_all() { std::fill(val.begin(), val.end(), 0); }
};

// ------------------------------------------------------------------------------------------------ configurations
struct DCfg { std::string name; int kb, ways; bool walloc; int nlp; Cache c; u64 loads = 0, lmiss = 0, stores = 0, shit = 0, smiss = 0, fills = 0, pff = 0, pfuse = 0; std::vector<u8> pf;
    DCfg(std::string n, int k, int w, bool wa = false, int p = 0) : name(n), kb(k), ways(w), walloc(wa), nlp(p), c(k, w) { pf.assign(c.sets * c.ways, 0); } };
struct ICfg { std::string name; int kb, ways; int nlp; int sbuf; Cache c; std::deque<u32> sb; u64 req = 0, miss = 0, nlp_used = 0, nlp_fetch = 0, sb_hit = 0;
    ICfg(std::string n, int k, int w, int p = 0, int s = 0) : name(n), kb(k), ways(w), nlp(p), sbuf(s), c(k, w) {} };

static bool cacheable(u32 a) { u32 r = a >> 29; return r < 5 && !(r == 5); }       // P0/U0/P1/P3 cacheable; P2 (5) not; P4 (7) not
static u32 phys(u32 a) { return a & 0x1FFFFFFF; }

int main(int argc, char **argv)
{
    if (argc < 2) { fprintf(stderr, "usage: memtrace <trace>...\n"); return 2; }
    std::vector<DCfg> D; std::vector<ICfg> I;
    D.emplace_back("D 16K DM  (now)", 16, 1); D.emplace_back("D 16K 2-way", 16, 2); D.emplace_back("D 16K 4-way", 16, 4);
    D.emplace_back("D 32K DM", 32, 1); D.emplace_back("D 32K 2-way", 32, 2); D.emplace_back("D 64K DM", 64, 1); D.emplace_back("D 8K DM", 8, 1);
    D.emplace_back("D 16K DM +write-alloc", 16, 1, true); D.emplace_back("D 16K DM +tagged next-line pf", 16, 1, false, 1); D.emplace_back("D 16K 2-way +tagged next-line pf", 16, 2, false, 1); D.emplace_back("D 32K 2-way +tagged next-line pf", 32, 2, false, 1); D.emplace_back("D 16K DM +tagged pf, no presence check", 16, 1, false, 2); D.emplace_back("D 16K DM +next-line pf on a miss only (64 B fill)", 16, 1, false, 3); D.emplace_back("D 16K 2-way +next-line pf on a miss only", 16, 2, false, 3); D.emplace_back("D infinite (compulsory only)", 16384, 16);
    I.emplace_back("I 8K DM  (now)", 8, 1); I.emplace_back("I 16K DM", 16, 1); I.emplace_back("I 8K 2-way", 8, 2); I.emplace_back("I 16K 2-way", 16, 2);
    I.emplace_back("I 32K DM", 32, 1); I.emplace_back("I 32K 2-way", 32, 2); I.emplace_back("I 8K DM +next-line pf", 8, 1, 1); I.emplace_back("I 8K DM +stream buf 2", 8, 1, 0, 2);
    I.emplace_back("I 16K DM +next-line pf", 16, 1, 1); I.emplace_back("I 8K 2-way +next-line pf", 8, 2, 1); I.emplace_back("I 16K 2-way +next-line pf", 16, 2, 1); I.emplace_back("I 8K 2-way +stream buf 1", 8, 2, 0, 1); I.emplace_back("I 4K 2-way", 4, 2); I.emplace_back("I 12K 3-way", 12, 3);
    u64 ninstr = 0, nld = 0, nst = 0, nsq = 0, npref = 0, nev = 0, nocb = 0, nuld = 0, nust = 0, nora = 0, nregld = 0, nregst = 0, nvramld = 0, nvramst = 0, nramp2ld = 0;
    u64 nld_by_size[9] = {0}; u64 nbranch_taken = 0; u64 nsq_st = 0;
    u64 nstore_same_beat = 0, nstore_consec = 0;
    std::map<u32, u64> uld_region, ust_region, ev_count;
    u64 ndma_inv = 0, noci = 0, nici = 0; std::map<u32, u64> miss_region, miss_pc, imiss_pc; u64 curpc = 0;
    u64 fetch_req = 0;
    // for the I side: new request when the 8-byte window changes or after a taken branch
    for (int ai = 1; ai < argc; ai++) {
        FILE *f = fopen(argv[ai], "rb"); if (!f) { perror(argv[ai]); return 2; }
        for (auto &d : D) d.c.inval_all(); for (auto &i : I) { i.c.inval_all(); i.sb.clear(); }
        std::vector<Rec> buf(1 << 16); u32 lastw = ~0u, lastpc = 0; bool havelast = false; u32 last_store_beat = ~0u;
        size_t n;
        while ((n = fread(buf.data(), sizeof(Rec), buf.size(), f)) > 0) {
            for (size_t k = 0; k < n; k++) {
                const Rec &r = buf[k]; u32 a = r.addr;
                switch (r.kind) {
                case K_IF: {
                    ninstr++; curpc = a;
                    bool seq = havelast && a == lastpc + 2;
                    if (havelast && !seq) nbranch_taken++;
                    u32 w = a >> 3;
                    if (!seq || w != lastw) {
                        fetch_req++;
                        for (auto &c : I) {
                            c.req++;
                            u32 pa = phys(a);
                            if (!cacheable(a)) { c.miss++; continue; }
                            if (c.c.probe(pa)) continue;
                            if (&c == &I[0]) imiss_pc[a >> 5]++;
                            bool sbh = false;
                            if (c.sbuf) { for (auto it = c.sb.begin(); it != c.sb.end(); ++it) if (*it == (pa >> 5)) { sbh = true; c.sb.erase(it); break; } }
                            if (sbh) { c.sb_hit++; c.c.fill(pa); }
                            else { c.miss++; c.c.fill(pa); }
                            if (c.nlp) { u32 nx = pa + 32; if (!c.c.has(nx)) { c.c.fill(nx); c.nlp_fetch++; } }
                            if (c.sbuf && !sbh) { c.sb.push_back((pa >> 5) + 1); while ((int)c.sb.size() > c.sbuf) c.sb.pop_front(); }
                            else if (c.sbuf && sbh) { c.sb.push_back((pa >> 5) + 1); while ((int)c.sb.size() > c.sbuf) c.sb.pop_front(); }
                        }
                    }
                    lastw = w; lastpc = a; havelast = true;
                    break; }
                case K_LD: {
                    nld++; nld_by_size[std::min<int>(r.size, 8)]++;
                    u32 r3 = a >> 29;
                    if (a >> 26 == 0x1F) { nora++; break; }                 // 0x7C000000..: the on-chip RAM (CCR.ORA)
                    if (r3 == 5 || r3 == 7) {
                        nuld++; u32 pa = phys(a);
                        u32 reg = (r3 == 7) ? 7 : (pa >> 23 == 0xB ? 3 : (pa >= 0x05F00000 && pa < 0x06000000) ? 1 : (pa >= 0x04000000 && pa < 0x05000000) ? 2 : (pa >= 0x0C000000 && pa < 0x10000000) ? 0 : 4);
                        uld_region[reg]++; break; }
                    for (auto &d : D) {
                        d.loads++; u32 pa = phys(a); int hi = d.c.find(pa);
                        auto pfetch = [&](u32 nx) { if (d.nlp == 2 ) { d.pff++; d.fills++; if (d.c.has(nx)) d.c.inval(nx); d.c.fill(nx); int j = d.c.find(nx); d.pf[j] = 1; } else if (!d.c.has(nx)) { d.c.fill(nx); d.fills++; d.pff++; int j = d.c.find(nx); d.pf[j] = 1; } };
                        if (hi < 0) { d.lmiss++; if (&d == &D[0]) { miss_region[pa >> 16]++; miss_pc[curpc >> 4]++; } d.c.fill(pa); d.fills++; if (d.nlp) pfetch(pa + 32); }
                        else { d.c.probe(pa); if (d.nlp == 1 && d.pf[hi]) { d.pf[hi] = 0; d.pfuse++; pfetch(pa + 32); } }
                    }
                    break; }
                case K_ST: {
                    nst++;
                    u32 r3 = a >> 29; u32 pa = phys(a);
                    if (r3 == 7) {
                        if ((a >> 26) == 0x38) nsq_st++;                  // store queue word
                        else if (a >= 0xFF000000u && a < 0xFF010000u) {      // cache registers
                            if (a == 0xFF00001C) { if (r.aux & 8) { noci++; for (auto &d : D) d.c.inval_all(); } if (r.aux & 0x800) { nici++; for (auto &i : I) i.c.inval_all(); } }
                        } else if ((a >> 24) == 0xF4) {                      // operand cache address array
                            if (!(r.aux & 1)) for (auto &d : D) d.c.inval((a & 0x3FE0) | 0x0C000000u);     // (only meaningful for the 16K DM now case; approximate others)
                        }
                        break;
                    }
                    if (a >> 26 == 0x1F) { nora++; break; }
                    if (r3 == 5) { nust++; u32 reg = (pa >> 23 == 0xB) ? 3 : (pa >= 0x05F00000 && pa < 0x06000000) ? 1 : (pa >= 0x04000000 && pa < 0x05000000) ? 2 : (pa >= 0x0C000000 && pa < 0x10000000) ? 0 : 4; ust_region[reg]++; }
                    if (r3 != 5) {
                        u32 beat = pa >> 3; if (last_store_beat == beat) nstore_same_beat++; last_store_beat = beat; nstore_consec++;
                    }
                    if (r3 == 5) break;
                    for (auto &d : D) { d.stores++; if (d.c.probe(pa)) d.shit++; else { d.smiss++; if (d.walloc) { d.c.fill(pa); d.fills++; } } }
                    break; }
                case K_PSQ: nsq++; break;
                case K_PREF: npref++; break;
                case K_OCBI: case K_OCBP: nocb++; for (auto &d : D) d.c.inval(phys(a)); break;
                case K_OCBWB: break;
                case K_EV: nev++; ev_count[r.aux]++; if (r.aux == 14) { ndma_inv++; for (auto &d : D) d.c.inval_all(); } break;
                }
            }
        }
        fclose(f);
    }
    printf("instructions %llu, fetch requests (8-byte windows) %llu (%.3f per instruction), taken non-sequential %llu (%.1f%%)\n", (unsigned long long)ninstr, (unsigned long long)fetch_req, (double)fetch_req / ninstr, (unsigned long long)nbranch_taken, 100.0 * nbranch_taken / ninstr);
    printf("loads %llu (%.1f%% of instructions: by size 1:%llu 2:%llu 4:%llu 8:%llu), stores %llu (%.1f%%), store-queue words %llu, SQ prefetch %llu, other PREF %llu, OCBI/OCBP %llu, on-chip RAM accesses %llu\n",
           (unsigned long long)nld, 100.0 * nld / ninstr, (unsigned long long)nld_by_size[1], (unsigned long long)nld_by_size[2], (unsigned long long)nld_by_size[4], (unsigned long long)nld_by_size[8], (unsigned long long)nst, 100.0 * nst / ninstr, (unsigned long long)nsq_st, (unsigned long long)nsq, (unsigned long long)npref, (unsigned long long)nocb, (unsigned long long)nora);
    printf("OCI writes %llu, ICI writes %llu, GD-DMA end events %llu; uncached loads %llu (%.2f per 1000 instr), uncached stores %llu\n", (unsigned long long)noci, (unsigned long long)nici, (unsigned long long)ndma_inv, (unsigned long long)nuld, 1000.0 * nuld / ninstr, (unsigned long long)nust);
    const char *rn[] = {"main RAM (P2)", "Holly/PVR/SB registers", "video memory", "AICA/other 0x00xxxxxx", "other", "", "", "P4"};
    for (auto &e : uld_region) printf("   uncached loads  %-26s %llu\n", rn[e.first], (unsigned long long)e.second);
    for (auto &e : ust_region) printf("   uncached stores %-26s %llu\n", rn[e.first], (unsigned long long)e.second);
    printf("stores to the same 64-bit beat as the previous store: %llu of %llu cached-space stores (%.1f%%)\n", (unsigned long long)nstore_same_beat, (unsigned long long)nstore_consec, 100.0 * nstore_same_beat / std::max<u64>(1, nstore_consec));
    printf("\nOperand cache (loads: %llu)\n  %-26s %10s %9s %9s %12s\n", (unsigned long long)nld - nuld - nora, "config", "load miss", "miss %", "per 1000i", "store hit %");
    for (auto &d : D) printf("  %-32s %10llu %8.2f%% %9.2f %11.1f%%  (fills %llu, prefetched %llu, used %llu)\n", d.name.c_str(), (unsigned long long)d.lmiss, 100.0 * d.lmiss / std::max<u64>(1, d.loads), 1000.0 * d.lmiss / ninstr, 100.0 * d.shit / std::max<u64>(1, d.stores), (unsigned long long)d.fills, (unsigned long long)d.pff, (unsigned long long)d.pfuse);
    printf("\nInstruction cache (requests: %llu)\n  %-26s %10s %9s %9s %10s\n", (unsigned long long)fetch_req, "config", "line fills", "miss %", "per 1000i", "sbuf hits");
    for (auto &c : I) printf("  %-26s %10llu %8.2f%% %9.2f %10llu   (next-line fetches %llu)\n", c.name.c_str(), (unsigned long long)c.miss, 100.0 * c.miss / std::max<u64>(1, c.req), 1000.0 * c.miss / ninstr, (unsigned long long)c.sb_hit, (unsigned long long)c.nlp_fetch);
    { std::vector<std::pair<u64, u32>> v; for (auto &e : miss_region) v.push_back({e.second, e.first}); std::sort(v.rbegin(), v.rend());
      printf("\ncurrent operand cache: load misses by 64 KB region of the physical address (top 8):"); for (int i = 0; i < 8 && i < (int)v.size(); i++) printf(" %08x:%.1f%%", v[i].second << 16, 100.0 * v[i].first / D[0].lmiss); printf("\n");
      v.clear(); for (auto &e : miss_pc) v.push_back({e.second, e.first}); std::sort(v.rbegin(), v.rend());
      u64 top = 0; for (int i = 0; i < (int)v.size() && i < 20; i++) top += v[i].first; printf("load misses by 16-byte block of the load's PC (top 10, of %zu blocks; top 20 = %.1f%%):", v.size(), 100.0 * top / D[0].lmiss); for (int i = 0; i < 10 && i < (int)v.size(); i++) printf(" %08x:%.1f%%", v[i].second << 4, 100.0 * v[i].first / D[0].lmiss); printf("\n");
      v.clear(); for (auto &e : imiss_pc) v.push_back({e.second, e.first}); std::sort(v.rbegin(), v.rend());
      top = 0; for (int i = 0; i < (int)v.size() && i < 50; i++) top += v[i].first; printf("current instruction cache: misses by 32-byte line (top 10 of %zu lines; top 50 = %.1f%% of %llu):", v.size(), 100.0 * top / I[0].miss, (unsigned long long)I[0].miss); for (int i = 0; i < 10 && i < (int)v.size(); i++) printf(" %08x:%.1f%%", v[i].second << 5, 100.0 * v[i].first / I[0].miss); printf("\n"); }
    printf("\nevents (Holly interrupt id: count):"); for (auto &e : ev_count) printf(" %u:%llu", e.first, (unsigned long long)e.second); printf("\n");
    return 0;
}
