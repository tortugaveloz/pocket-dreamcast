// tb_arm: arm7_core with a 2 MiB RAM and the test ports of tools/arm_iss.py (same dumps, same trace).
//   Varm7_core <image.bin> [+dump=prefix] [+fiq=N,N] [+irq=N,N] [+lat=L] [+wait=W] [+seed=S] [+trace=file] [+maxcyc=N] [+memlen=hex]
// The RAM answers L + (0..W) clocks after the clock where a request appears (L = 1, the default: a synchronous RAM;
// L = 0: in the same clock).
#include "Varm7_core.h"
#include "Varm7_core___024root.h"
#include "Varm7_core_arm7_core.h"
#include "Varm7_core_aica_sdpram.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include <vector>

static const uint32_t RAM_SIZE = 0x200000;
static std::vector<uint8_t> ram(RAM_SIZE);
static Varm7_core *top;
#define R(x) (top->rootp->arm7_core->x)

static const char *arg(int argc, char **argv, const char *key) {
    size_t n = strlen(key);
    for (int i = 1; i < argc; i++)
        if (!strncmp(argv[i], key, n)) return argv[i] + n;
    return nullptr;
}
static std::set<long> list(const char *s) {
    std::set<long> r;
    while (s && *s) {
        r.insert(strtol(s, (char **)&s, 10));
        if (*s == ',') s++;
    }
    return r;
}
static int bank_of(int mode, int r) {
    if (r < 8 || r == 15) return 0;
    switch (mode & 15) {
        case 1: return 1;
        case 2: return r >= 13 ? 2 : 0;
        case 3: return r >= 13 ? 3 : 0;
        case 7: return r >= 13 ? 4 : 0;
        case 11: return r >= 13 ? 5 : 0;
    }
    return 0;
}
static uint32_t slot(int bank, int r) { return R(u_ra)->mem[bank * 16 + r]; }
static uint32_t cpsr();
// the ARM7DI data sheet's cycles for the instruction in the decode (classes: the core's decoder, checked on its own)
static int cost() {
    uint32_t ir = R(ir);
    if (!R(cond)) return 1;
    int rd = ir >> 12 & 15, n = __builtin_popcount(ir & 0xffff);
    bool L = ir >> 20 & 1;
    if (R(d_und)) return 4;
    if (R(d_swi)) return 3;
    if (R(d_mul)) {
        uint32_t v = slot(bank_of(R(mode), ir >> 8 & 15), ir >> 8 & 15);
        if ((ir >> 8 & 15) == 15) return -100000;               // not generated
        int bits = v ? 32 - __builtin_clz(v) : 0;
        return 1 + 1 + bits / 2 + (ir >> 21 & 1);               // m = 1 + bits / 2 (17, not 16, with bit 31 set)
    }
    if (R(d_swp)) return 4;
    if (R(d_mrs) || R(d_msr)) return 1;
    if (R(d_dp)) return 1 + R(d_dprs) + (rd == 15 && (ir >> 23 & 3) != 2 ? 2 : 0);
    if (R(d_ls)) return L ? (rd == 15 ? 5 : 3) : 2;
    if (R(d_lm)) return L ? n + 2 + (ir >> 15 & 1 ? 2 : 0) : n + 1;
    return 3;
}
static uint32_t cpsr() {
    uint32_t n = R(fn), z = R(fz);
    if (R(nzp)) { n = R(res) >> 31; z = R(res) == 0; }
    return n << 31 | z << 30 | R(fc) << 29 | R(fv) << 28 | R(fi) << 7 | R(ff) << 6 | R(mode);
}

int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    if (argc < 2) { fprintf(stderr, "usage: %s image.bin [+options]\n", argv[0]); return 2; }
    FILE *f = fopen(argv[1], "rb");
    if (!f) { perror(argv[1]); return 2; }
    size_t got = fread(ram.data(), 1, RAM_SIZE, f);
    (void)got;
    fclose(f);
    const char *a;
    std::set<long> fiq_at = list(arg(argc, argv, "+fiq=")), irq_at = list(arg(argc, argv, "+irq="));
    int maxwait = (a = arg(argc, argv, "+wait=")) ? atoi(a) : 0;
    int lat = (a = arg(argc, argv, "+lat=")) ? atoi(a) : 1;
    long maxcyc = (a = arg(argc, argv, "+maxcyc=")) ? atol(a) : 100000000;
    uint32_t memlen = (a = arg(argc, argv, "+memlen=")) ? strtoul(a, 0, 16) : 0x40000;
    srand((a = arg(argc, argv, "+seed=")) ? atoi(a) : 1);
    double pace = (a = arg(argc, argv, "+pace=")) ? atof(a) : 0, pacc = 0;     // clocks for each `cyc` (0: always, < 0: random)
    long charged = 0, expect = 0, bal = 0;                      // bal: cycles given less cycles in the table
    int stp = 0, c;
    const char *why = nullptr;
    FILE *tr = (a = arg(argc, argv, "+trace=")) ? fopen(a, "w") : nullptr;
    const char *dump = arg(argc, argv, "+dump=");

    top = new Varm7_core;
    top->rst = 1; top->fiq = 0; top->irq = 0; top->m_ack = 0; top->m_rdata = 0;
    for (int i = 0; i < 4; i++) { top->clk = 1; top->eval(); top->clk = 0; top->eval(); }
    top->rst = 0;

    long icount = 0, cyc = 0;
    int waitc = -1;
    bool halt = false, bad = false, pend = false;
    const int S_FETCH = 1, S_DEC = 2;
    if (fiq_at.count(0)) top->fiq = 1;
    if (irq_at.count(0)) top->irq = 1;
    for (; cyc < maxcyc; cyc++) {
        top->clk = 1; top->eval();
        if (halt && R(st) == S_FETCH) break;
        c = R(st) == 14 && stp == S_FETCH ? 3 : R(st) == S_DEC ? cost() : 0;   // S_X1 straight from the fetch: an interrupt
        expect += c; bal -= c;
        stp = R(st);
        if (R(st) == S_DEC) {
            if (tr) {
                fprintf(tr, "%08x %08x", (uint32_t)(R(pcf) - 1) << 2, cpsr());
                for (int k = 0; k < 15; k++) fprintf(tr, " %08x", slot(bank_of(R(mode), k), k));
                fprintf(tr, "\n");
            }
            icount++;
            pend = true;
        }
        if (pend && R(st) == S_FETCH) {                         // the instruction is over: the lines move between instructions
            pend = false;
            if (fiq_at.count(icount)) top->fiq = 1;
            if (irq_at.count(icount)) top->irq = 1;
        }
        top->m_ack = 0;
        if (top->m_req && !halt) {
            if (waitc < 0) waitc = lat + (maxwait ? rand() % (maxwait + 1) : 0);
            if (waitc-- == 0) {
                uint32_t ad = top->m_addr, wa = ad & ~3u;
                waitc = -1;
                top->m_ack = 1;
                top->m_rdata = 0;
                if (wa < RAM_SIZE) {
                    if (top->m_we) {
                        if (top->m_byte) ram[ad] = top->m_wdata >> 8 * (ad & 3);
                        else memcpy(&ram[wa], &top->m_wdata, 4);
                    } else
                        memcpy(&top->m_rdata, &ram[wa], 4);
                } else if (wa >= 0xF00000 && wa < 0xF00010) {
                    if (top->m_we) {
                        if (wa == 0xF00000) halt = true;
                        if (wa == 0xF00004) top->fiq = 0;
                        if (wa == 0xF00008) top->irq = 0;
                    }
                } else {
                    printf("access at %08x (pc %08x)\n", ad, (uint32_t)(R(pcf) - 1) << 2);
                    bad = true;
                    break;
                }
            }
        }
        if (pace == 0) top->cyc = 1;
        else if (pace < 0) top->cyc = rand() % 16 == 0;              // the core needs about 6 clocks a cycle
        else { pacc += 1; top->cyc = pacc >= pace; if (top->cyc) pacc -= pace; }
        top->clk = 0; top->eval();
        charged += R(chg);                                      // what the coming clock edge takes
        // the brake: in the fetch every charge is in, so the core's credit is the bench's, and the fetch goes out
        // exactly when there is a cycle to spend; with `cyc` held high the core never waits
        if (R(st) == S_FETCH && !halt && !why) {
            int cr = (R(cr) ^ 32) - 32;
            if (pace != 0 && cr != bal) why = "the credit is not the cycles given less the table's";
            if (pace != 0 && top->m_req != (bal >= 1)) why = "a fetch without a cycle to spend, or none with one";
            if (pace == 0 && icount >= 16 && !top->m_req) why = "the core waits with cyc held high";
        }
        if (pace != 0 && bal >= 31) why = "the bench's pace let the credit reach its stop";
        if (R(st) == 0) bal = 0; else bal += top->cyc;          // S_RST clears the credit
    }
    if (dump) {
        std::string p(dump);
        FILE *o = fopen((p + ".reg").c_str(), "w");
        for (int k = 0; k < 15; k++) fprintf(o, "r%d %08x\n", k, slot(0, k));
        fprintf(o, "pc %08x\n", (uint32_t)R(pcf) << 2);
        fprintf(o, "cpsr %08x\n", cpsr());
        for (int k = 8; k < 15; k++) fprintf(o, "r%d_fiq %08x\n", k, slot(1, k));
        const char *mn[] = {"irq", "svc", "abt", "und"};
        for (int m = 0; m < 4; m++)
            for (int k = 13; k < 15; k++) fprintf(o, "r%d_%s %08x\n", k, mn[m], slot(m + 2, k));
        fprintf(o, "spsr_fiq %08x\n", slot(1, 15));
        for (int m = 0; m < 4; m++) fprintf(o, "spsr_%s %08x\n", mn[m], slot(m + 2, 15));
        fclose(o);
        o = fopen((p + ".mem").c_str(), "wb");
        fwrite(ram.data(), 1, memlen, o);
        fclose(o);
    }
    if (tr) fclose(tr);
    printf("cycles of the original charged: %ld, by the data sheet's table: %ld%s\n", charged, expect,
           charged == expect ? "" : "  DIFFERENT");
    if (charged != expect) bad = true;
    if (why) { printf("PACE DIFFERENT: %s\n", why); bad = true; }
    printf("%s after %ld instructions, %ld clocks (%.2f clocks an instruction)\n", bad ? "STOPPED" : halt ? "halted" : "TIMEOUT",
           icount, cyc, icount ? (double)cyc / icount : 0.0);
    return halt && !bad ? 0 : 1;
}
