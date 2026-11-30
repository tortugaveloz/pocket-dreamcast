// memtime.cpp : the timeline model of docs/cpu-perf.md. Replays an address trace (tools/cpuperf/memtrace.cpp's input) through a cycle count
// of the CPU as built (one instruction a cycle plus the penalties of the pipeline's integer part, then the memory side with the latencies measured on
// the RTL by tests/cpuperf/memlat.S) and reports where the cycles go, for the current design and for variants of the memory system.
//   memtime [-v variant,...] <trace>...     variants: see the list in main()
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

struct Cache {
    int sets, ways, lsh; std::vector<u32> tag; std::vector<u8> val; std::vector<u32> age; u32 clk = 0; std::vector<double> rdy; std::vector<u8> pfb;
    Cache() {}
    Cache(int kb, int w, int line = 32) : ways(w) { lsh = __builtin_ctz(line); sets = kb * 1024 / line / w; tag.assign(sets * w, 0); val.assign(sets * w, 0); age.assign(sets * w, 0); rdy.assign(sets * w, 0); pfb.assign(sets * w, 0); }
    int idx(u32 a) const { return (a >> lsh) % sets; }
    u32 tg(u32 a) const { return a >> lsh; }
    int find(u32 a) const { int s = idx(a); for (int w = 0; w < ways; w++) if (val[s * ways + w] && tag[s * ways + w] == tg(a)) return s * ways + w; return -1; }
    bool probe(u32 a) { int i = find(a); if (i >= 0) { age[i] = ++clk; return true; } return false; }
    bool has(u32 a) const { return find(a) >= 0; }
    void fill(u32 a) { if (find(a) >= 0) return; int s = idx(a), v = s * ways;
        for (int w = 0; w < ways; w++) { int i = s * ways + w; if (!val[i]) { v = i; break; } if (age[i] < age[v]) v = i; }
        val[v] = 1; tag[v] = tg(a); age[v] = ++clk; rdy[v] = 0; pfb[v] = 0; }
    void inval(u32 a) { int i = find(a); if (i >= 0) val[i] = 0; }
    void inval_all() { std::fill(val.begin(), val.end(), 0); }
};

// ---------------------------------------------------------------------------------------------------- the integer pipeline's penalties
struct Dec { int rd = -1; u32 rs = 0; bool ld = false, st = false; int br = 0; /* 1 BT/BF, 2 BT/S BF/S, 3 BRA/BSR, 4 JMP/JSR/RTS, 5 RTE, 6 BRAF/BSRF, 7 TRAPA */ bool fpu = false, mul = false, mac = false, fpld = false; int disp_neg = 0; };
static Dec decode(u16 op)
{
    Dec d; int n = (op >> 8) & 15, m = (op >> 4) & 15, lo = op & 15, hi = op >> 12;
    auto R = [&](int r) { return 1u << r; };
    switch (hi) {
    case 0:
        if (lo == 4 || lo == 5 || lo == 6) { d.st = true; d.rs = R(m) | R(0) | R(n); }
        else if (lo == 7) { d.rs = R(m) | R(n); d.mul = true; }
        else if (lo == 12 || lo == 13 || lo == 14) { d.ld = true; d.rd = n; d.rs = R(0) | R(m); }
        else if (lo == 15) { d.ld = true; d.mac = true; d.rs = R(m) | R(n); }
        else if (lo == 3) { int sel = m; if (sel == 2 || sel == 0) { d.br = 6; d.rs = R(n); } else if (sel == 12) { d.st = true; d.rs = R(n) | R(0); } else d.rs = R(n); }
        else if (op == 0x000B) { d.br = 4; }
        else if (op == 0x002B) { d.br = 5; }
        else if (lo == 2 || lo == 10 || lo == 9) { d.rd = (op == 0x0009) ? -1 : n; }
        break;
    case 1: d.st = true; d.rs = R(m) | R(n); break;
    case 2: d.rs = R(m) | R(n); if (lo <= 6 && lo != 3) { d.st = true; } else if (lo == 14 || lo == 15) d.mul = true; if (lo >= 7) d.rd = -1; break;
    case 3: d.rs = R(m) | R(n); d.rd = (lo == 0 || lo == 2 || lo == 3 || lo == 6 || lo == 7 || lo == 4 && false) ? -1 : n; if (lo == 5 || lo == 13) d.mul = true; break;
    case 4:
        if (lo == 11) { d.br = 4; d.rs = R(n); }
        else if (lo == 14 || lo == 10 || lo == 6 || lo == 2) { d.rs = R(n); if (lo == 6 || lo == 2) { d.ld = (lo == 6); } }
        else if (lo == 15) { d.ld = true; d.mac = true; d.rs = R(m) | R(n); }
        else { d.rs = R(n) | R(m); d.rd = n; if (lo == 12 || lo == 13) d.rs = R(n) | R(m); }
        break;
    case 5: d.ld = true; d.rd = n; d.rs = R(m); break;
    case 6: d.rs = R(m); d.rd = n; if (lo <= 2 || (lo >= 4 && lo <= 6)) d.ld = true; break;
    case 7: d.rs = R(n); d.rd = n; break;
    case 8: {
        int sub = n;
        if (sub == 0 || sub == 1) { d.st = true; d.rs = R(0) | R(m); }
        else if (sub == 4 || sub == 5) { d.ld = true; d.rd = 0; d.rs = R(m); }
        else if (sub == 8) d.rs = R(0);
        else if (sub == 9 || sub == 11) { d.br = 1; d.disp_neg = (op & 0x80) != 0; }
        else if (sub == 13 || sub == 15) { d.br = 2; d.disp_neg = (op & 0x80) != 0; }
        break; }
    case 9: d.ld = true; d.rd = n; break;
    case 10: d.br = 3; d.disp_neg = (op & 0x800) != 0; break;
    case 11: d.br = 3; d.disp_neg = (op & 0x800) != 0; break;
    case 12: {
        if (n == 0 || n == 1 || n == 2) { d.st = true; d.rs = R(0); }
        else if (n == 4 || n == 5 || n == 6) { d.ld = true; d.rd = 0; }
        else if (n == 3) d.br = 7;
        else if (n == 7) d.rd = 0;
        else if (n == 8 || n == 9 || n == 10 || n == 11) { d.rs = R(0); if (n != 8) d.rd = 0; }
        else d.ld = true;      // 12-15: @(R0,GBR) read-modify-write
        break; }
    case 13: d.ld = true; d.rd = n; break;
    case 14: d.rd = n; break;
    case 15: d.fpu = true;
        if (lo == 6 || lo == 8 || lo == 9) { d.fpld = true; d.rs = R(m); if (lo == 6) d.rs |= R(0); if (lo == 9) d.rd = -1; }
        else if (lo == 7 || lo == 10 || lo == 11) { d.st = true; d.rs = R(n); if (lo == 7) d.rs |= R(0); }
        break;
    }
    return d;
}

// ---------------------------------------------------------------------------------------------------- parameters of one variant
struct Var {
    std::string name;
    int dkb = 16, dways = 1, ikb = 8, iways = 2 - 1;
    bool nlp_i = false;          // next-line prefetch on an instruction miss
    int Pd = 31, PdRow = 4;      // data miss penalty (a new row adds PdRow); cycles from the miss in MEM to the load's retirement after the replay
    int Pi = 26;                 // instruction line fill
    int Pu = 23;                 // an uncached load of main RAM
    int Pu_reg = 14, Pu_vram = 49, Pu_other = 20;
    int W = 4;                   // cycles one write-buffer entry occupies the bus
    int wbn = 8;                 // write buffer entries
    bool coalesce = false;       // a store to the same 64-bit beat as the newest queued entry merges into it
    bool nodrain = false;        // a load miss does not wait for the write buffer to drain (no alias check modelled: upper bound)
    int cwf = 0;                 // cycles saved on a data miss by restarting when the first beat is in
    int ldrain = 6;              // extra cycles a miss waits for the dc_top write queue after the buffer is empty
    int dsb = 0;                 // D stream buffer: lines kept ahead of a missing line (prefetched into a buffer, copied into the cache when used)
    int Psb = 10;                // a miss served from the stream buffer: copy + replay
    bool dpf = false; bool dseq = false; int pfd = 1;     // dseq: only a demand miss to the line after the previous demand miss starts a prefetch (a stream)
               // tagged next-line prefetch of the operand cache (the bus time is charged)
    int Pline = 25;              // bus occupancy of a line fill (first beat + 16 words)
    int sqb = 12;                // cycles a store-queue burst blocks the CPU's stores (PREF issue ... end)
};

struct Stats { u64 instr = 0, cyc = 0, c_base = 0, c_lduse = 0, c_br = 0, c_imiss = 0, c_dmiss = 0, c_drain = 0, c_unc = 0, c_wbfull = 0, c_sq = 0;
               u64 nimiss = 0, ndmiss = 0, nunc = 0, nst = 0, nld = 0, nwb_push = 0, nwb_merged = 0, nsq = 0, nfpu = 0, nbr = 0, nbr_taken = 0, nmul = 0, npf = 0, npfwait = 0, nsbhit = 0; };

static Stats run(const Var &V, const std::vector<std::string> &files)
{
    Stats S;
    Cache dc(V.dkb, V.dways), ic(V.ikb, V.iways);
    for (auto &fn : files) {
        FILE *f = fopen(fn.c_str(), "rb"); if (!f) { perror(fn.c_str()); exit(2); }
        dc.inval_all(); ic.inval_all();
        double t = 0; std::deque<double> wb; double wb_last = 0; u32 wb_tail_beat = ~0u; double wb_tail_issue = 0; double sq_busy_until = 0; double bus_free = 0; u32 last_miss = 0; std::deque<std::pair<u32, double>> sbq;
        std::vector<Rec> buf(1 << 16); size_t n;
        bool have = false; u32 lastpc = 0, lastw = ~0u; Dec pd; bool pdv = false;       // previous instruction decoded
        int pb_kind = 0, pb_slots = 0; bool pb_back = false;
        u32 open_row[2] = {~0u, ~0u};
        while ((n = fread(buf.data(), sizeof(Rec), buf.size(), f)) > 0) {
            for (size_t k = 0; k < n; k++) {
                const Rec &r = buf[k]; u32 a = r.addr;
                if (r.kind == K_IF) {
                    S.instr++;
                    Dec d = decode(r.aux);
                    bool seq = have && a == lastpc + 2;
                    t += 1; S.c_base++;
                    if (pdv && pd.ld && pd.rd >= 0 && (d.rs & (1u << pd.rd))) { t += 1; S.c_lduse++; }
                    if (d.fpu) S.nfpu++;
                    if (d.mul || d.mac) S.nmul++;
                    // branches: pb_kind is the last branch decoded; its slot (delayed kinds) comes first, then the next executed instruction shows taken or not
                    if (have && pb_kind) {
                        if (pb_slots > 0) pb_slots--;
                        else {
                            u32 pen = 0; bool back = pb_back;
                            if (!seq) {
                                S.nbr_taken++;
                                switch (pb_kind) { case 1: pen = back ? 1 : 3; break; case 2: pen = back ? 1 : 3; break; case 3: pen = 1; break; case 4: pen = 2; break; case 5: pen = 4; break; case 6: pen = 3; break; default: pen = 4; }
                            } else if ((pb_kind == 1 || pb_kind == 2) && back) pen = 3;             // predicted taken, not taken
                            t += pen; S.c_br += pen; pb_kind = 0;
                        }
                    } else if (have && !seq) { t += 3; S.c_br += 3; S.nbr_taken++; }                 // interrupt / exception entry, or a fetch redirect I cannot attribute
                    if (d.br) { pb_kind = d.br; pb_back = d.disp_neg; pb_slots = (d.br == 1 || d.br == 7) ? 0 : 1; S.nbr++; }
                    // instruction fetch
                    u32 w = a >> 3;
                    if (!seq || w != lastw) {
                        if ((a >> 29) != 5) {
                            u32 pa = a & 0x1FFFFFFF;
                            if (!ic.probe(pa)) {
                                S.nimiss++; double s0 = t;
                                // the read waits for a write buffer's entry in flight (the dc_top queue, 2 entries): a few cycles at most
                                if (!wb.empty() && wb.front() > t + 0) { double extra = std::min(wb.front() - t, 4.0); t += extra; }
                                if ((V.dpf || V.dsb) && bus_free > t) t = bus_free;                // (a prefetch in flight holds the bus)
                                t += V.Pi; ic.fill(pa); bus_free = t;
                                if (V.nlp_i) { u32 nx = pa + 32; if (!ic.has(nx)) ic.fill(nx); }
                                S.c_imiss += (u64)(t - s0);
                            }
                        } else { S.nunc++; t += V.Pu; S.c_unc += V.Pu; }
                    }
                    lastw = w; lastpc = a; have = true; pd = d; pdv = true;
                    continue;
                }
                // retire finished write-buffer entries
                while (!wb.empty() && wb.front() <= t) wb.pop_front();
                if (r.kind == K_LD) {
                    S.nld++;
                    u32 r3 = a >> 29, pa = a & 0x1FFFFFFF;
                    if (a >> 26 == 0x1F) continue;
                    if (r3 == 5 || r3 == 7) {
                        int pu = (r3 == 7) ? 8 : (pa >= 0x05F00000 && pa < 0x06000000) ? V.Pu_reg : (pa >= 0x04000000 && pa < 0x05000000) ? V.Pu_vram : (pa >= 0x0C000000 && pa < 0x10000000) ? V.Pu : V.Pu_other;
                        if (!V.nodrain && !wb.empty()) { double s0 = t; t = std::max(t, wb.back()); S.c_drain += (u64)(t - s0); }
                        t += pu; S.c_unc += pu; S.nunc++; continue;
                    }
                    int hi = dc.find(pa);
                    if (hi >= 0 && V.dpf) {
                        dc.probe(pa);
                        if (dc.rdy[hi] > t) { double s0 = t; t = dc.rdy[hi] + 8; S.c_dmiss += (u64)(t - s0); S.npfwait++; }      // the line is on its way: wait, then the replay
                        if (dc.pfb[hi]) { dc.pfb[hi] = 0; u32 nx = pa + 32 * V.pfd; if (!dc.has(nx)) { double st0 = std::max(t, bus_free); dc.fill(nx); int j = dc.find(nx); dc.rdy[j] = st0 + V.Pline; dc.pfb[j] = 1; bus_free = st0 + V.Pline; S.npf++; } }
                        hi = 1; 
                    } else if (hi >= 0) dc.probe(pa);
                    if (hi < 0 && V.dsb) {
                        u32 line = pa >> 5; bool found = false;
                        for (auto it = sbq.begin(); it != sbq.end(); ++it) if (it->first == line) {
                            double s0 = t; t = std::max(t, it->second) + V.Psb; S.c_dmiss += (u64)(t - s0); S.nsbhit++;
                            dc.fill(pa); sbq.erase(sbq.begin(), it + 1);
                            u32 nx = sbq.empty() ? line + 1 : sbq.back().first + 1;
                            while ((int)sbq.size() < V.dsb) { double st0 = std::max(t - V.Psb, bus_free); bus_free = st0 + V.Pline; sbq.push_back({nx, bus_free}); nx++; S.npf++; }
                            found = true; break; }
                        if (found) hi = 1;
                    }
                    if (hi < 0) {
                        S.ndmiss++;
                        double s0 = t;
                        if ((V.dpf || V.dsb) && bus_free > t) { t = bus_free + 8; }
                        if (!V.nodrain && !wb.empty()) { t = std::max(t, wb.back() + V.ldrain); S.c_drain += (u64)(t - s0); }
                        double s1 = t;
                        int pen = V.Pd - V.cwf;
                        u32 bank = (pa >> 11) & 1, row = (pa >> 12) & 0xFFF;
                        if (pa >= 0x0C000000 && pa < 0x0D000000) { u32 rr = pa & 0xFFFFFF; bank = (rr >> 11) & 1; row = rr >> 12; if (open_row[bank] != row) { pen += V.PdRow; open_row[bank] = row; } }
                        t += pen; dc.fill(pa); S.c_dmiss += (u64)(t - s1);
                        if (V.dsb) { bus_free = std::max(bus_free, t - 8); sbq.clear(); u32 nx = (pa >> 5) + 1; for (int q = 0; q < V.dsb; q++) { bus_free += V.Pline; sbq.push_back({nx++, bus_free}); S.npf++; } }
                        bool seqm = (pa >> 5) == last_miss + 1; last_miss = pa >> 5;
                        if (V.dpf && (!V.dseq || seqm)) { bus_free = t - 8; for (int q = 1; q <= V.pfd; q++) { u32 nx = pa + 32 * q; if (!dc.has(nx)) { dc.fill(nx); int j = dc.find(nx); dc.rdy[j] = bus_free + V.Pline; dc.pfb[j] = 1; bus_free += V.Pline; S.npf++; } } }
                    }
                } else if (r.kind == K_ST) {
                    u32 r3 = a >> 29, pa = a & 0x1FFFFFFF;
                    S.nst++;
                    if (r3 == 7 && (a >> 26) != 0x38) continue;       // P4 registers (CCR ...): a few cycles, not modelled
                    if (a >> 26 == 0x1F) continue;
                    if ((a >> 26) == 0x38) continue;                  // store queue word: no bus
                    if (r3 != 5 && dc.probe(pa)) { /* write-through into the line */ }
                    // the write buffer
                    if (V.coalesce && !wb.empty() && wb_tail_beat == (pa >> 3) && wb_tail_issue > t) { S.nwb_merged++; continue; }
                    S.nwb_push++;
                    if ((int)wb.size() >= V.wbn) { double s0 = t; t = wb.front(); wb.pop_front(); S.c_wbfull += (u64)(t - s0); }
                    double start = std::max(t + 1, wb.empty() ? 0.0 : wb.back());
                    // an entry takes the bus after the previous one; a fill in flight is not modelled separately (the load path waits)
                    double comp = start + V.W; wb.push_back(comp); wb_tail_beat = pa >> 3; wb_tail_issue = start;
                } else if (r.kind == K_PSQ) {
                    S.nsq++;
                    double s0 = t; if (!wb.empty()) t = std::max(t, wb.back());
                    t += V.sqb; S.c_sq += (u64)(t - s0);
                } else if (r.kind == K_OCBI || r.kind == K_OCBP) { dc.inval(a & 0x1FFFFFFF); }
                else if (r.kind == K_EV && r.aux == 14) dc.inval_all();
                else if (r.kind == K_ST) {}
            }
        }
        fclose(f);
        S.cyc += (u64)t;
    }
    return S;
}

int main(int argc, char **argv)
{
    std::vector<std::string> files; std::string vs = "now";
    for (int i = 1; i < argc; i++) { if (!strcmp(argv[i], "-v") && i + 1 < argc) vs = argv[++i]; else files.push_back(argv[i]); }
    std::vector<Var> V;
    Var nowv; nowv.iways = 2; nowv.Pd = 31; nowv.W = 2; nowv.dpf = true;   // the design now (I 8K 2-way, early hold release, 2-clock write beats, next-line prefetch); the variants below are changes to it
    auto mk = [&](const char *name) { Var v = nowv; v.name = name; return v; };
    { Var v; v.name = "before (commit 5b1676e: I 8K DM, D miss 35)"; v.Pd = 35; V.push_back(v); }
    { Var v = mk("now: I 8K 2-way, early hold release, 2-clock stores, D prefetch"); V.push_back(v); }
    { Var v = mk("ideal memory (no miss, no store stall)"); v.Pd = 0; v.PdRow = 0; v.Pi = 0; v.Pu = 0; v.Pu_reg = 0; v.Pu_vram = 0; v.Pu_other = 0; v.W = 0; v.sqb = 0; v.ldrain = 0; v.dkb = 1024; v.ikb = 1024; V.push_back(v); }
    { Var v = mk("D 32K 2-way"); v.dkb = 32; v.dways = 2; V.push_back(v); }
    { Var v = mk("without the D prefetch"); v.dpf = false; V.push_back(v); }
    { Var v = mk("prefetch only after a sequential miss"); v.dseq = true; V.push_back(v); }
    { Var v = mk("D 16K 2-way + the prefetch"); v.dways = 2; V.push_back(v); }
    { Var v = mk("prefetch two lines ahead"); v.pfd = 2; V.push_back(v); }
    { Var v = mk("prefetch three lines ahead"); v.pfd = 3; V.push_back(v); }
    { Var v = mk("D stream buffer 1 line"); v.dsb = 1; V.push_back(v); }
    { Var v = mk("D stream buffer 2 lines"); v.dsb = 2; V.push_back(v); }
    { Var v = mk("D stream buffer 4 lines"); v.dsb = 4; V.push_back(v); }
    { Var v = mk("I 8K 2-way + D stream buffer 2"); v.iways = 2; v.dsb = 2; V.push_back(v); }
    
    { Var v = mk("I 8K 2-way + D 16K 2-way"); v.iways = 2; v.dways = 2; V.push_back(v); }
    { Var v = mk("I 16K 2-way + D 16K 2-way"); v.ikb = 16; v.iways = 2; v.dways = 2; V.push_back(v); }
    
    
    { Var v = mk("D 16K 2-way"); v.dways = 2; V.push_back(v); }
    { Var v = mk("I 8K DM (undo the 2-way)"); v.iways = 1; V.push_back(v); }
    { Var v = mk("I 16K DM"); v.ikb = 16; v.iways = 1; V.push_back(v); }
    { Var v = mk("I 16K 2-way"); v.ikb = 16; v.iways = 2; V.push_back(v); }
    { Var v = mk("I 8K + next-line prefetch (free)"); v.nlp_i = true; V.push_back(v); }
    { Var v = mk("critical beat first (-6 on a D miss)"); v.cwf = 6; V.push_back(v); }
    { Var v = mk("no wait for the write buffer on a miss (upper bound)"); v.nodrain = true; V.push_back(v); }
    { Var v = mk("write entries of 4 cycles again"); v.W = 4; V.push_back(v); }
    { Var v = mk("stores to one beat merged"); v.coalesce = true; V.push_back(v); }
    
    { Var v = mk("write buffer 16 entries"); v.wbn = 16; V.push_back(v); }
    { Var v = mk("D miss -8 (replay path shortened)"); v.Pd = 23; V.push_back(v); }
    Stats base; u64 ref_cyc = 0;
    printf("%-52s %12s %8s | %7s %7s %7s %7s %7s %7s %7s %7s  (cycles per 1000 instructions)\n", "variant", "cycles", "CPI", "base", "lduse", "branch", "I miss", "D miss", "drain", "uncach", "wbfull");
    for (size_t i = 0; i < V.size(); i++) {
        Stats S = run(V[i], files); if (i == 0) base = S; if (i == 1) ref_cyc = S.cyc;
        auto p = [&](u64 x) { return 1000.0 * x / S.instr; };
        printf("%-52s %12llu %8.3f | %7.0f %7.0f %7.0f %7.0f %7.0f %7.0f %7.0f %7.0f  %+.1f%%\n", V[i].name.c_str(), (unsigned long long)S.cyc, (double)S.cyc / S.instr, p(S.c_base), p(S.c_lduse), p(S.c_br), p(S.c_imiss), p(S.c_dmiss), p(S.c_drain), p(S.c_unc), p(S.c_wbfull),
               100.0 * ((double)S.cyc / (i >= 2 ? ref_cyc : base.cyc) - 1));
        if (i == 0 || V[i].dsb || V[i].dpf) printf("   [per 1000 instr: I misses %.2f, D load misses %.2f, uncached reads %.2f, write-buffer pushes %.1f (merged %.1f), SQ bursts %.2f, D prefetches %.2f (waited for %.2f, stream hits %.2f), FPU instr %.0f, branches %.0f (taken-discontinuities %.0f), mul %.1f; store-queue cycles %.1f]\n",
               1000.0 * S.nimiss / S.instr, 1000.0 * S.ndmiss / S.instr, 1000.0 * S.nunc / S.instr, 1000.0 * S.nwb_push / S.instr, 1000.0 * S.nwb_merged / S.instr, 1000.0 * S.nsq / S.instr, 1000.0 * S.npf / S.instr, 1000.0 * S.npfwait / S.instr, 1000.0 * S.nsbhit / S.instr, 1000.0 * S.nfpu / S.instr, 1000.0 * S.nbr / S.instr, 1000.0 * S.nbr_taken / S.instr, 1000.0 * S.nmul / S.instr, 1000.0 * S.c_sq / S.instr);
    }
    return 0;
}
