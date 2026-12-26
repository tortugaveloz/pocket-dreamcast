#include <array>
// tb_snap.cpp : a snapshot of a running game (tools/flycast_snap.patch: CPU, main RAM, video memory, sound RAM, Holly / PowerVR /
// on-chip registers, taken at the game's write of TA_LIST_INIT) on the whole console as the Pocket has it: dc_sys with the SDRAM
// controller and chip model and dc_vmem on two timed PSRAM models (snap_top.sv). The boot ROM is tools/snap_stub.py's: it writes the
// registers and jumps into the game. The bench counts what the game does per picture.
//   Vsnap_top <snapdir> <stub.rom> [+cycles=N] [+every=N] [+pad=0xHHHH] [+jy=N] [+flash=file] [+dump=prefix]
// Every +every clocks (default 1 M) one line of counters; and one line per event (render start / end, V-blank in / out, list ends).
#include "Vsnap_top.h"
#include "verilated.h"
#include "Vsnap_top___024root.h"
#include "Vsnap_top_snap_top.h"
// Parameterized hierarchy names vary with the Verilator version and
// selected features. The symbol table includes the matching definitions.
#include "Vsnap_top__Syms.h"
#include "sdram_chip.h"
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include <memory>

static std::vector<uint8_t> slurp(const std::string &fn, size_t n)
{
    std::vector<uint8_t> v(n, 0);
    FILE *f = fopen(fn.c_str(), "rb"); if (!f) { perror(fn.c_str()); exit(2); }
    size_t got = fread(v.data(), 1, n, f); fclose(f); (void)got;
    return v;
}
static uint64_t arg(int argc, char **argv, const char *k, uint64_t d)
{
    for (int i = 1; i < argc; i++) if (strncmp(argv[i], k, strlen(k)) == 0) return strtoull(argv[i] + strlen(k), 0, 0);
    return d;
}
static std::string sarg(int argc, char **argv, const char *k, const char *d)
{
    for (int i = 1; i < argc; i++) if (strncmp(argv[i], k, strlen(k)) == 0) return argv[i] + strlen(k);
    return d;
}

int main(int argc, char **argv)
{
    const std::unique_ptr<VerilatedContext> ctx{new VerilatedContext};
    ctx->commandArgs(argc, argv);
    setvbuf(stdout, nullptr, _IOLBF, 0);
    std::string dir = argv[1], rom = argv[2];
    uint64_t maxcyc = arg(argc, argv, "+cycles=", 20000000), every = arg(argc, argv, "+every=", 1000000);
    uint16_t padbtn = (uint16_t)arg(argc, argv, "+pad=", 0x10);
    int jy = (int)arg(argc, argv, "+jy=", 0x80);
    std::string cap = sarg(argc, argv, "+cap=", ""); uint64_t capfrom = arg(argc, argv, "+capfrom=", 1), capto = arg(argc, argv, "+capto=", 1000000); uint64_t rdat = arg(argc, argv, "+rd=", 750000); std::string discimg = sarg(argc, argv, "+disc=", ""); std::string flash = sarg(argc, argv, "+flash=", ""), dumpp = sarg(argc, argv, "+dump=", "");
    Vsnap_top *m = new Vsnap_top{ctx.get()};
    auto *R = m->rootp;
    SdramChip chip;
    // ---- images: the boot ROM (the stub), flash, main RAM, sound RAM
    { auto r = slurp(rom, 2 << 20); for (uint32_t a = 0; a < r.size(); a++) chip.wr8_aux(a, r[a]); }
    for (uint32_t a = 0; a < (128u << 10); a++) chip.wr8_aux(0x200000 + a, 0xFF);
    if (!flash.empty()) { auto fl = slurp(flash, 128 << 10); for (uint32_t a = 0; a < fl.size(); a++) chip.wr8_aux(0x200000 + a, fl[a]); }
    { auto ram = slurp(dir + "/ram.bin", 16 << 20); for (uint32_t a = 0; a < ram.size(); a++) chip.wr8_main(a, ram[a]); }
    { auto ar = slurp(dir + "/aram.bin", 2 << 20); for (uint32_t h = 0; h < (1u << 20); h++) chip.mem[SdramChip::k_snd(h)] = ar[2 * h] | ar[2 * h + 1] << 8; }
    // a disc: the flat image of tools/make_disc_image.py (information block, then 2352 bytes a sector from LBA 0); the ring is filled on disc_req
    FILE *df = nullptr; uint64_t disc_due = 0; uint32_t disc_f = 0, disc_c = 0; int disc_n = 0;
    if (!discimg.empty()) {
        df = fopen(discimg.c_str(), "rb"); if (!df) { perror(discimg.c_str()); return 2; }
        std::vector<uint8_t> info(0x1000); if (fread(info.data(), 1, info.size(), df) != info.size()) { printf("short disc image\n"); return 2; }
        for (uint32_t a = 0; a < 0x1000; a++) chip.wr8_aux(0x7FF000 + a, info[a]);
    }
    // Flycast's video memory array is the console's 64-bit view (byte offset B); the PSRAMs hold the 32-bit view: byte B of the 64-bit view is byte {B[2], B[22:3], B[1:0]} of it
    auto vram = slurp(dir + "/vram.bin", 8 << 20);
    { std::vector<uint8_t> v32(8 << 20); for (uint32_t b = 0; b < (8u << 20); b++) v32[((b >> 2 & 1) << 22) | ((b >> 3) << 2) | (b & 3)] = vram[b]; vram.swap(v32); }
    // +emptyrgn=<address>: Flycast draws its pictures itself and never writes the object lists into video memory, so the first render after
    // the snapshot, of a TA context made before it (double-buffered: the previous picture's, REGION_BASE written just before STARTRENDER),
    // reads no lists (the walker may loop for ever). The region array at <address> has every list pointer marked empty up to the end of that
    // render (the background only), then its words are put back: the game's later renders of that context use lists the TA made
    std::vector<std::pair<uint32_t, uint32_t>> rgn_keep;           // (byte address in the 32-bit view, original word)
    if (uint32_t rgn = arg(argc, argv, "+emptyrgn=", 0)) {
        FILE *rf = fopen((dir + "/regs.bin").c_str(), "rb"); uint32_t ab[2], cfg = 0;
        while (rf && fread(ab, 4, 2, rf) == 2) if (ab[0] == 0x5F807C) cfg = ab[1];
        if (rf) fclose(rf);
        uint32_t esz = (cfg >> 21 & 1) ? 6 : 5, a = rgn & 0x7FFFFC, n = 0;
        auto rd32 = [&](uint32_t x) { return (uint32_t)vram[x] | vram[x + 1] << 8 | vram[x + 2] << 16 | (uint32_t)vram[x + 3] << 24; };
        for (; n < 2000; n++, a += 4 * esz) {
            uint32_t c = rd32(a);
            for (uint32_t k = 1; k < esz; k++) { rgn_keep.push_back({a + 4 * k, rd32(a + 4 * k)}); vram[a + 4 * k + 3] |= 0x80; }
            if (c >> 31) { n++; break; }
        }
        printf("emptyrgn: the region array at %06x (%u entries of %u words) made empty up to the first render's end\n", rgn & 0x7FFFFC, n, esz);
    }
    // the PowerVR's registers as the snapshot has them (offsets from 0x005F8000, below 0x800 and the palette at 0x1000), then every write the game makes: a picture's capture
    std::map<uint32_t, uint32_t> preg; std::vector<uint64_t> tastream;
    FILE *talog = nullptr; { std::string tl = sarg(argc, argv, "+talog=", ""); if (!tl.empty()) talog = fopen(tl.c_str(), "w"); }
    if (!cap.empty()) { FILE *rf = fopen((dir + "/regs.bin").c_str(), "rb"); uint32_t ab[2]; while (rf && fread(ab, 4, 2, rf) == 2) if (ab[0] >= 0x5F8000 && ab[0] < 0x5FA000 && ((ab[0] & 0x1FFF) < 0x800 || (ab[0] & 0x1000))) preg[ab[0] & 0x1FFF] = ab[1]; if (rf) fclose(rf); }
    // ---- reset and run
    m->rst_n = 0; m->man_rst_n = 1; m->nmi_in = 0; m->run = 0; m->ld_req = 0; m->ld_main = 0; m->ld_addr = 0; m->ld_data = 0; m->ld_be = 0;
    m->pad_dq_i = 0; m->disc_present = df ? 1 : 0; m->disc_done = 0; m->cd_l = 0; m->cd_r = 0; m->rtc_set = 0; m->rtc_val = 0;
    m->pad_btn = padbtn; m->pad_lt = 0; m->pad_rt = 0; m->pad_jx = 0x80; m->pad_jy = jy; m->pad_j2x = 0x80; m->pad_j2y = 0x80; m->wake = 0;
    uint64_t cyc = 0;
#ifdef WI_FPUFAST
    int fticks = (int)arg(argc, argv, "+fticks=", 48), gotick = (int)arg(argc, argv, "+gotick=", 0);   // what-if WI_FPUFAST: the FPU runs on fclk, ticked fticks times per core clock (the first together with the core's edge)
#endif
    auto half = [&](int clk, int clkp) {                 // 5 ns: the delayed assignments of the chips' pads fall between the clock's edges
#ifdef WI_TAFAST
        auto *TC = R->snap_top->u_sys->u_top;
        if (clk) { TC->u_gpu__DOT__tt0 = 1; TC->u_gpu__DOT__tclk = 1; } else TC->u_gpu__DOT__tt0 = 0;
#endif
#ifdef WI_FPUFAST
        auto *KC = R->snap_top->u_sys->u_top;
        if (clk) { KC->u_cpu__DOT__core__DOT__ft0 = 1; KC->u_cpu__DOT__core__DOT__ftg = (gotick == 0); KC->u_cpu__DOT__core__DOT__fclk = 1; m->clk = clk; m->clkp = clkp; m->eval(); KC->u_cpu__DOT__core__DOT__fclk = 0; KC->u_cpu__DOT__core__DOT__ft0 = 0; KC->u_cpu__DOT__core__DOT__ftg = 0; }
        else { m->clk = clk; m->clkp = clkp; m->eval();
               // the FPU's fast ticks: until it has nothing left to do (at most fticks); a go in the first tick (gotick 1), the one-shot loads / FPUL / FPSCR writes after it has settled
               auto tick = [&](bool g, bool l) { KC->u_cpu__DOT__core__DOT__fclk = 0; m->eval(); KC->u_cpu__DOT__core__DOT__ftg = g; KC->u_cpu__DOT__core__DOT__ftl = l; KC->u_cpu__DOT__core__DOT__fclk = 1; m->eval(); KC->u_cpu__DOT__core__DOT__ftg = 0; KC->u_cpu__DOT__core__DOT__ftl = 0; };
               auto settle = [&](int mx) { for (int k = 0; k < mx && !KC->u_cpu__DOT__core__DOT__fpu_qsc; k++) tick(false, false); };
               bool lpend = KC->u_cpu__DOT__core__DOT__fpu_ld_v || KC->u_cpu__DOT__core__DOT__fpul_wr || KC->u_cpu__DOT__core__DOT__fpscr_wr;
               if (KC->u_cpu__DOT__core__DOT__fpu_busy || lpend) {
                   if (gotick == 1) tick(true, false);
                   settle(fticks);
                   if (lpend) { tick(false, true); settle(fticks); }
               }
               KC->u_cpu__DOT__core__DOT__fclk = 0; m->eval(); }
#else
        m->clk = clk; m->clkp = clkp; m->eval();
#endif
#ifdef WI_TAFAST
        if (clk) { TC->u_gpu__DOT__tclk = 0; TC->u_gpu__DOT__tt0 = 0; }
        else { for (int k = 0; k < 4096 && TC->u_gpu__DOT__u_ta__DOT__busy; k++) { TC->u_gpu__DOT__tclk = 0; m->eval(); TC->u_gpu__DOT__tclk = 1; m->eval(); } TC->u_gpu__DOT__tclk = 0; m->eval(); }
#endif
        uint64_t target = ctx->time() + 5000;
        while (m->eventsPending() && m->nextTimeSlot() <= target) { ctx->time(m->nextTimeSlot()); m->eval(); }
        ctx->time(target);
    };
    auto sdram = [&](long c) {
        uint16_t dq = 0;
        chip.step(c, m->pad_cke, m->pad_ras_n, m->pad_cas_n, m->pad_we_n, m->pad_ba, m->pad_a, m->pad_dqm, m->pad_dq_oe, m->pad_dq_o, dq, [&](const char *e) { printf("cyc %llu: SDRAM chip: %s\n", (unsigned long long)c, e); });
        m->pad_dq_i = dq;
    };
    for (int i = 0; i < 8; i++) { half(0, i & 1 ? 1 : 0); half(1, i & 1 ? 0 : 1); }
    m->rst_n = 1;
    bool loaded = false; uint64_t t_run = 0;
    // ---- the observation
    auto *U = R->snap_top; auto *S = U->u_sys; auto *T = S->u_top;
    uint64_t bk[12] = {0}; uint64_t rb[8] = {0}; static std::map<uint32_t, uint64_t> uops; uint64_t fh[5] = {0}, xop[32] = {0}; static std::map<uint32_t, uint64_t> fstall; uint64_t tah[16] = {0}, tab_[8] = {0}, tadr = 0; int nintev = 0; uint64_t gs[8] = {0}; uint64_t pb[12] = {0}, p_ret = 0, p_idle = 0, p_taacc = 0, p_ren = 0, p_start = 0; int npic = 0; uint64_t vc[24] = {0}; bool rdout = false; int rdown = 0; bool rdlong = false; uint64_t w_sq = 0, w_dwf = 0, w_hzm = 0, w_hzfp = 0, w_hzld = 0, w_idlecyc = 0, w_busycyc = 0, w_wqf = 0; uint64_t n_ret = 0, n_idle = 0, w_ret = 0, w_idle = 0, w_ren = 0, w_tastall = 0, w_taacc = 0, w_cyc = 0, w_rd = 0, w_wr = 0;
    uint32_t pc = 0; int pr = 0, pv = 0, pvo = 0, ple = 0; bool pbusy = false; uint64_t t_start = 0, t_lastrd = 0, n_rd = 0, n_start = 0, ren_sum = 0;
    std::map<uint32_t, uint64_t> pcs; std::string profp = sarg(argc, argv, "+prof=", ""); uint64_t proffrom = arg(argc, argv, "+proffrom=", 0); std::vector<std::array<uint64_t,10>> prf(1 << 19); std::vector<std::array<uint64_t,15>> prf2(1 << 19); uint64_t isb[15] = {0}; uint64_t feb[16] = {0}, frc[7] = {0}; int lrk = 6; static uint64_t fpm[32][11] = {{0}}; static uint64_t brm[32][2] = {{0}}; static uint64_t srwc[3] = {0}; std::vector<uint32_t> lastpc; uint32_t vbr = (uint32_t)arg(argc, argv, "+vbr=", 0); int nexc = 0;
    // +idle=8c6420,8c0517,...: the 256-byte blocks (address >> 8, hex) of the game's frame-wait loops; the default is Sonic Adventure's. Jet Set Radio has none (it never waits in a loop of its own)
    std::vector<uint32_t> idle_blk; { std::string il = sarg(argc, argv, "+idle=", "8c6420,8c0517,8c6416"); size_t q = 0; while (q < il.size()) { size_t e = il.find(',', q); if (e == std::string::npos) e = il.size(); if (e > q) idle_blk.push_back((uint32_t)strtoul(il.substr(q, e - q).c_str(), 0, 16)); q = e + 1; } }
    auto is_idle = [&](uint32_t p) { for (uint32_t b : idle_blk) if ((p >> 8) == b) return true; return false; };
    // counters of the memory side of the CPU, per picture (PIC2 line): I-cache fills and the clocks one is outstanding, operand-cache line fills and single (uncached) reads likewise, bus writes, store-queue bursts
    uint64_t c2[16] = {0}; bool i_out = false, d_out_f = false, d_out_s = false;
    // +fillacct: where the clocks of a CPU line fill (a burst read of the main RAM through dc_top) go; dc_sdram's state per clock
    bool fillacct = arg(argc, argv, "+fillacct=", 0) != 0; uint64_t fa[40] = {0}; bool fa_out = false, fa_ram = false, fa_first = false, fa_req = false; uint64_t fa_t0 = 0, fa_tacc = 0, fa_tfirst = 0, fa_rdcmd = 0; int fa_hit = 0;
    for (cyc = 0; cyc < maxcyc; cyc++) {
        sdram((long)cyc);
        if (!loaded && m->vm_ready && m->sdram_ready && cyc > 100) {
            // the video memory: the 32-bit view's word p is {chip0[p], chip1[p]}
            for (uint32_t p = 0; p < (1u << 21); p++) {
                uint32_t w = vram[4 * p] | vram[4 * p + 1] << 8 | vram[4 * p + 2] << 16 | (uint32_t)vram[4 * p + 3] << 24;
                U->chip0__DOT__mem[p] = w >> 16; U->chip1__DOT__mem[p] = w & 0xFFFF;
            }
            loaded = true; m->run = 1; t_run = cyc; printf("%11llu video memory loaded, the CPU starts\n", (unsigned long long)cyc);
        }
        m->wake = cyc > 15000;
        half(0, (cyc & 1) ? 1 : 0);              // clkp (clk / 2) changes with the rising edge of clk: high from an even cycle's edge to the next one's
        half(1, (cyc & 1) ? 0 : 1);
        if (df) {                                           // the bridge fetches the sectors of a request into the ring
            if (m->disc_req) { disc_f = m->disc_fad; disc_c = m->disc_cnt; disc_due = cyc + 300; disc_n++; printf("%11llu disc request #%d: FAD %u, %u sectors\n", (unsigned long long)cyc, disc_n, disc_f, disc_c); }
            m->disc_done = disc_due && cyc == disc_due;
            if (m->disc_done) {
                std::vector<uint8_t> b(2352);
                for (uint32_t s2 = 0; s2 < disc_c; s2++) {
                    uint32_t fad = disc_f + s2, lba = fad >= 150 ? fad - 150 : 0;
                    fseek(df, 0x1000 + (long)lba * 2352, SEEK_SET); if (fread(b.data(), 1, 2352, df) != 2352) std::fill(b.begin(), b.end(), 0);
                    for (uint32_t i = 0; i < 2352; i++) chip.wr8_aux(0x800000 + (fad & 1023) * 2352 + i, b[i]);
                }
                disc_due = 0;
            }
        }
        if (!loaded) continue;
        // the render the game started just before the snapshot (its STARTRENDER is not repeated: the lists are not in the video memory) ends 7.5 ms after it, as in Flycast
        // +spudma=N: the end of a sound-RAM (G2) DMA raised N clocks after the start (ISTNRM 15): a game that feeds the sound RAM by DMA all the time
        // (Street Fighter III) may have one in flight at the snapshot, whose registers the snapshot does not keep: it would wait for its end forever
        { static uint64_t spud = arg(argc, argv, "+spudma=", 0); if (spud && cyc == t_run + spud) { T->u_sb__DOT__istnrm |= 1u << 15; printf("%11llu the end of a sound-RAM DMA is raised (ISTNRM 15)\n", (unsigned long long)cyc); } }
        if (cyc == t_run + rdat) { T->u_sb__DOT__istnrm |= 7; printf("%11llu the end of the snapshot's render is raised (ISTNRM 7)\n", (unsigned long long)cyc); }
        // the CPU: retired instructions and their program counters
        if (getenv("MAPLE_LOG")) {                    // MAPLE_LOG=1: each request the Maple host evaluates and the header word of its answer
            static int pst = 0, pwq = 0; static long nml = 0; int st = S->u_maple__DOT__st;
            if (st == 8 && pst != 8 && nml < 2000) { nml++; printf("%11llu MAPLE cmd %02x to %02x from %02x plen %u port0 %d fn %x par1 %08x fmt %d pc %08x\n", (unsigned long long)cyc, (unsigned)(S->u_maple__DOT__hdr & 0xFF), (unsigned)((S->u_maple__DOT__hdr >> 8) & 0xFF), (unsigned)((S->u_maple__DOT__hdr >> 16) & 0xFF), (unsigned)S->u_maple__DOT__plen, (int)S->u_maple__DOT__portz, (unsigned)S->u_maple__DOT__fn, (unsigned)S->u_maple__DOT__par1, (int)S->u_maple__DOT__fmt_ok, pc); }
            int wq = S->u_maple__DOT__wq && !S->u_maple__DOT__w_aux && S->u_maple__DOT__wsrc == 0 && S->u_maple__DOT__wi == 1;
            if (wq && !pwq && nml < 2000) printf("%11llu MAPLE answer header %08x kind %u len %u\n", (unsigned long long)cyc, (unsigned)S->u_maple__DOT__wd, (unsigned)S->u_maple__DOT__r_kind, (unsigned)S->u_maple__DOT__r_len);
            pwq = wq; pst = st;
            static int pstart = 0; int sv = S->u_maple__DOT__start;
            if (sv && !pstart) {                          // the descriptors of the list that starts (main RAM, from the DMA address)
                uint32_t a = ((uint32_t)S->u_maple__DOT__dma_addr << 2) & 0xFFFFFF; printf("%11llu MAPLE-DMA start at %06x:", (unsigned long long)cyc, a);
                for (int i = 0; i < 40; i++) { uint32_t w = 0; for (int b = 3; b >= 0; b--) w = w << 8 | chip.rd8_main(a + 4 * i + b); printf(" %08x", w); }
                printf("\n");
            }
            pstart = sv;
        }
        { static FILE *rtf = nullptr; static uint64_t rtfrom = arg(argc, argv, "+rtfrom=", 0), rtto = arg(argc, argv, "+rtto=", maxcyc); static bool rtinit = false; if (!rtinit) { rtinit = true; std::string rtn = sarg(argc, argv, "+rtrace=", ""); if (!rtn.empty()) rtf = fopen(rtn.c_str(), "wb"); }
          if (rtf && cyc >= rtfrom && cyc < rtto && m->ret_n) { uint32_t rec[2] = {(uint32_t)cyc, (uint32_t)((T->trc_pc & 0xffffff) | ((uint32_t)m->ret_n << 24))}; fwrite(rec, 4, 2, rtf); } }   // +rtrace=<file> +rtfrom= +rtto=: every retiring clock (clock, pc | ret_n << 24)
        { // +ctrace=<file> +ctfrom= +ctto=: one 16-byte record per clock (fps15 bounds model): pc of the instruction in the issue register / queue head, pc of the micro-op committed in MEM,
          // a mask of the issue stage's state (bit 0 issue, 1 ib0 valid, 2 replay, 3 fp_ser_act, 4 x_busy, 5 blk, 6 hz_fp, 7 hz_ld, 8 hz_misc, 9 hz_cr, 10 hz_mac, 11 need_ds, 12 redirect pending, 13 dq_v, 14 I-cache busy, 15 retire, 16 commit, 17 dw_full,
          // 18 ta stall, 19 replay_hold, 20 dec_take, 21 fpu busy) and the FPU hazard reason / queue count
          static FILE *ctf = nullptr; static uint64_t ctfrom = arg(argc, argv, "+ctfrom=", 0), ctto = arg(argc, argv, "+ctto=", 0); static bool ctinit = false;
          if (!ctinit) { ctinit = true; std::string cn = sarg(argc, argv, "+ctrace=", ""); if (!cn.empty()) ctf = fopen(cn.c_str(), "wb"); }
          if (ctf && cyc >= ctfrom && cyc < ctto) { auto *Q = T; uint32_t k = 0; auto C = [&](bool b, int i) { if (b) k |= 1u << i; };
            C(Q->u_cpu__DOT__core__DOT__iss, 0); C(Q->u_cpu__DOT__core__DOT__dbg_ib0_v, 1); C(Q->u_cpu__DOT__core__DOT__rp_wait || Q->u_cpu__DOT__core__DOT__rp_v, 2); C(Q->u_cpu__DOT__core__DOT__fp_ser_act, 3);
            C(Q->u_cpu__DOT__core__DOT__x_busy, 4); C(Q->u_cpu__DOT__core__DOT__blk, 5); C(Q->u_cpu__DOT__core__DOT__hz_fp, 6); C(Q->u_cpu__DOT__core__DOT__hz_ld, 7); C(Q->u_cpu__DOT__core__DOT__hz_misc, 8);
            C(Q->u_cpu__DOT__core__DOT__hz_cr, 9); C(Q->u_cpu__DOT__core__DOT__hz_mac, 10); C(Q->u_cpu__DOT__core__DOT__need_ds, 11); C(Q->u_cpu__DOT__core__DOT__rr_e_v || Q->u_cpu__DOT__core__DOT__rr_i_v || Q->u_cpu__DOT__core__DOT__rp_v, 12);
            C(Q->u_cpu__DOT__core__DOT__dq_v, 13); C(Q->u_cpu__DOT__ic__DOT__st != 0, 14); C(Q->u_cpu__DOT__core__DOT__ret_n != 0, 15); C(Q->u_cpu__DOT__core__DOT__trc_v, 16); C(Q->u_cpu__DOT__dw_full, 17);
            C(Q->ta_valid && !Q->ta_ready, 18); C(Q->u_cpu__DOT__replay_hold, 19); C(Q->u_cpu__DOT__core__DOT__dec_take, 20); C(Q->u_cpu__DOT__core__DOT__fpu_busy, 21);
            uint32_t rec[4] = {(uint32_t)Q->u_cpu__DOT__core__DOT__dbg_pc, (uint32_t)Q->u_cpu__DOT__core__DOT__trc_pc, k,
                               (uint32_t)(Q->u_cpu__DOT__core__DOT__fpu_dbg_hz & 15) | ((uint32_t)(Q->u_cpu__DOT__core__DOT__qc & 15) << 4) | ((uint32_t)(Q->u_cpu__DOT__core__DOT__ret_n & 3) << 8)};
            fwrite(rec, 4, 4, ctf); } }
        if (m->ret_n) { { static FILE *ptf = nullptr; static uint64_t ptn = 0, ptmax = arg(argc, argv, "+pctracen=", 0); static std::string ptn_ = sarg(argc, argv, "+pctrace=", "");   // +pctrace=<file> +pctracen=N: the first N game pcs (>= 0x8c000000), 32-bit words
            // trc_pc and ret_n are registered together. A dual packet
            // commits the instruction at trc_pc and its adjacent halfword.
            for (unsigned lane=0; lane<unsigned(m->ret_n); ++lane) {
                uint32_t q = T->trc_pc + 2u*lane;
                if (ptmax && !ptn_.empty() && (q >> 24) == 0x8c && ptn < ptmax) {
                    if (ptn < 40 && getenv("PCTRACE_T")) printf("PCT %llu %08x\n", (unsigned long long)cyc, q);
                    if (!ptf) ptf = fopen(ptn_.c_str(), "wb");
                    fwrite(&q, 4, 1, ptf);
                    if (++ptn == ptmax) fclose(ptf);
                }
            }
          }
          pc = T->trc_pc;
          for (unsigned lane=0; lane<unsigned(m->ret_n); ++lane) {
              uint32_t addr = pc + 2u*lane;
              ++n_ret; ++w_ret; ++pcs[addr >> 4];
              if (is_idle(addr)) { ++n_idle; ++w_idle; }
          } { static bool inrom = false; bool r = (pc >> 28) == 0xa && pc < 0xa0100000; if (r != inrom) { inrom = r; printf("%11llu %s the boot ROM at pc %08x; expevt %03x tea %08x spc %08x ssr %08x tra %02x; last pcs:", (unsigned long long)cyc, r ? "entering" : "leaving", pc, (unsigned)T->u_cpu__DOT__core__DOT__reg_expevt, (unsigned)T->u_cpu__DOT__core__DOT__reg_tea, (unsigned)T->u_cpu__DOT__core__DOT__spc, (unsigned)T->u_cpu__DOT__core__DOT__ssr, (unsigned)T->u_cpu__DOT__core__DOT__reg_tra); if (r) for (size_t i = lastpc.size() > 12 ? lastpc.size() - 12 : 0; i < lastpc.size(); i++) printf(" %08x", lastpc[i]); printf("\n"); } } { static bool insys = false; bool r = (pc & 0x1fffffff) >= 0x0c000000 && (pc & 0x1fffffff) < 0x0c000800; if (r != insys) { insys = r; if (r) { printf("%11llu entering the system area at pc %08x, SR.BL?; last pcs:", (unsigned long long)cyc, pc); for (size_t i = lastpc.size() > 16 ? lastpc.size() - 16 : 0; i < lastpc.size(); i++) printf(" %08x", lastpc[i]); printf("\n"); } } }
            lastpc.push_back(pc); if (lastpc.size() > 64) lastpc.erase(lastpc.begin());
            if (vbr && ((pc == vbr + 0x100 || pc == vbr + 0x400 || pc == 0xa0000000 + 0) || (pc == vbr + 0x600 && nexc < 4)) && nexc < 40 && cyc > t_run + 1000) {
                nexc++; printf("%11llu EXC pc %08x expevt %03x spc %08x ssr %08x tea %08x; last pcs:", (unsigned long long)cyc, pc, (unsigned)T->u_cpu__DOT__core__DOT__reg_expevt, (unsigned)T->u_cpu__DOT__core__DOT__spc,
                       (unsigned)T->u_cpu__DOT__core__DOT__ssr, (unsigned)T->u_cpu__DOT__core__DOT__reg_tea);
                for (auto p : lastpc) printf(" %08x", p); printf("\n"); } }
        bool busy = T->rend_busy;
        if (!cap.empty()) {
            if (T->u_gpu__DOT__reg_we) { uint32_t a = (uint32_t)T->u_gpu__DOT__reg_addr << 2; preg[a] = T->u_gpu__DOT__reg_wdata; if (a == 0x144 && (T->u_gpu__DOT__reg_wdata >> 31)) tastream.clear(); }
            if (T->u_gpu__DOT__ta_valid && T->u_gpu__DOT__ta_ready) { tastream.push_back((uint64_t)T->u_gpu__DOT__ta_area << 1 | T->u_gpu__DOT__ta_last); tastream.push_back(T->u_gpu__DOT__ta_data); }

            if (busy && !pbusy && n_start + 1 >= capfrom && n_start + 1 <= capto) {            // a picture's render starts: its registers, TA stream and video memory
                char fn[600]; snprintf(fn, sizeof fn, "%s.pic%llu", cap.c_str(), (unsigned long long)(n_start + 1));
                std::vector<uint32_t> rv; for (auto &e : preg) { rv.push_back(e.first); rv.push_back(e.second); }
                FILE *o = fopen((std::string(fn) + ".regs").c_str(), "wb"); fwrite(rv.data(), 4, rv.size(), o); fclose(o);
                o = fopen((std::string(fn) + ".ta").c_str(), "wb"); fwrite(tastream.data(), 8, tastream.size(), o); fclose(o);
                std::vector<uint8_t> out(8 << 20);
                for (uint32_t p = 0; p < (1u << 21); p++) { uint32_t w = (uint32_t)U->chip0__DOT__mem[p] << 16 | U->chip1__DOT__mem[p]; out[4 * p] = w; out[4 * p + 1] = w >> 8; out[4 * p + 2] = w >> 16; out[4 * p + 3] = w >> 24; }
                o = fopen((std::string(fn) + ".vram").c_str(), "wb"); fwrite(out.data(), 1, out.size(), o); fclose(o);
                printf("%11llu capture %s: %zu TA beats, %zu registers\n", (unsigned long long)cyc, fn, tastream.size() / 2, preg.size());
            }
        }
        if (busy) { if (T->u_gpu__DOT__w_busy) gs[0]++; if (!T->u_gpu__DOT__isp_idle) gs[1]++; if (!T->u_gpu__DOT__fe_idle) gs[2]++; if (!T->u_gpu__DOT__tsp_idle) gs[3]++; if (T->u_gpu__DOT__wb_busy[0] || T->u_gpu__DOT__wb_busy[1]) gs[4]++;
            if (T->u_gpu__DOT__w_busy || !T->u_gpu__DOT__isp_idle || !T->u_gpu__DOT__fe_idle || !T->u_gpu__DOT__tsp_idle || T->u_gpu__DOT__wb_busy[0] || T->u_gpu__DOT__wb_busy[1]) gs[5]++; }
        { auto *C = T;
          if (C->u_cpu__DOT__i_rd_req && C->u_cpu__DOT__i_rd_ready) { c2[0]++; i_out = true; }
          if (i_out) { c2[1]++; if (C->u_cpu__DOT__i_rd_valid && C->u_cpu__DOT__i_rd_last) i_out = false; }
          if (C->u_cpu__DOT__d_rd_req && C->u_cpu__DOT__d_rd_ready) { if (C->u_cpu__DOT__d_rd_burst) { c2[2]++; d_out_f = true; } else { c2[4]++; d_out_s = true; } }
          if (d_out_f) { c2[3]++; if (C->u_cpu__DOT__d_rd_valid && C->u_cpu__DOT__d_rd_last) d_out_f = false; }
          if (d_out_s) { c2[5]++; if (C->u_cpu__DOT__d_rd_valid) d_out_s = false; }
          if (C->u_cpu__DOT__wr_req && C->u_cpu__DOT__wr_ready) { c2[6]++; if (C->u_cpu__DOT__wr_burst) c2[7]++; }
          if (C->u_cpu__DOT__dw_req) c2[8]++;
          if (C->u_cpu__DOT__dr_miss && C->u_cpu__DOT__dr_mv) c2[9]++;
          if (C->u_cpu__DOT__dc__DOT__pref_commit && !C->u_cpu__DOT__dc__DOT__w_sq) { c2[10]++; if (C->u_cpu__DOT__dc__DOT__w_cacheable) c2[11]++; if (C->u_cpu__DOT__dc__DOT__w_cacheable && C->u_cpu__DOT__dc__DOT__tag_hit) c2[12]++; }
          if (C->u_cpu__DOT__dc__DOT__kind_pf && C->u_cpu__DOT__dc__DOT__rd_req && C->u_cpu__DOT__dc__DOT__rd_ready) c2[13]++; }
#ifdef SDR_SB
        if (fillacct) { auto *Q = S; static uint64_t n_hit = 0, n_pf = 0, n_blk = 0, n_miss = 0; static uint64_t last_print = 0;
          if (Q->u_sdram__DOT__hit_go) n_hit++; if (Q->u_sdram__DOT__pf_launch) n_pf++; if (Q->u_sdram__DOT__blk_a) n_blk++;
          if (Q->u_sdram__DOT__a_rd_req && Q->u_sdram__DOT__a_miss_ok && Q->u_sdram__DOT__a_rd_burst) n_miss++;
          if (cyc == maxcyc - 1) printf("== SDR_SB hits %llu, demand misses %llu, prefetches %llu, clocks a demand waited for a prefetch on its way %llu\n", (unsigned long long)n_hit, (unsigned long long)n_miss, (unsigned long long)n_pf, (unsigned long long)n_blk); }
#endif
        if (fillacct) { auto *Q = S;
          bool rq = T->rd_req, acc = T->rd_req && T->rd_ready, burst = T->rd_burst;
          if (rq && !fa_req && !fa_out) { fa_req = true; fa_t0 = cyc; }
          if (acc && burst && ((T->rd_addr >> 26) & 7) == 3) { uint32_t ln = (T->rd_addr >> 5) & 0xFFFFFF; int kd = T->rd_pick_d ? 1 : 0; static uint32_t lastk[2] = {0xFFFFFFFF, 0xFFFFFFFF}, lasta = 0xFFFFFFFF, hist[4] = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF};
              fa[20 + kd]++; if (ln == lastk[kd] + 1) fa[22 + kd]++; if (ln == lasta + 1) fa[24]++; if (ln == lastk[kd]) fa[25 + kd]++; if (ln + 1 == lastk[kd]) fa[27 + kd]++;
              if (ln == hist[0] + 1 || ln == hist[1] + 1 || ln == hist[2] + 1 || ln == hist[3] + 1) fa[29]++;
              lastk[kd] = ln; lasta = ln; for (int i = 3; i > 0; i--) hist[i] = hist[i - 1]; hist[0] = ln; }
          if (acc && burst) { fa_out = true; fa_ram = false; fa_first = false; fa_tacc = cyc; fa_rdcmd = 0; fa[0]++; fa[1] += cyc - fa_t0; fa_hit = -1; }
          if (acc) fa_req = false;
          if (fa_out) {
            if (Q->ram_rd_req) fa_ram = true;
            int k;
            if (!fa_ram) k = 0;                                                  // dc_top: the request is not at dc_sdram yet
            else if (Q->ram_rd_req && !Q->ram_rd_ready) k = 1;                   // dc_sdram not free (the expander busy with another operation / write beat)
            else if (Q->u_sdram__DOT__q_run && !Q->u_sdram__DOT__q_we) {
                if (Q->u_sdram__DOT__g_mcas) { k = 2; fa_rdcmd++; }               // a READ command goes out
                else if (Q->u_sdram__DOT__g_scas || Q->u_sdram__DOT__g_sprep) k = 3;     // the sound lane has the command bus
                else if (Q->u_sdram__DOT__g_mprep) k = 4;                        // PRECHARGE / ACTIVATE of this lane
                else if (Q->u_sdram__DOT__ref_due || Q->u_sdram__DOT__g_rpre || Q->u_sdram__DOT__g_rref) k = 5;   // refresh
                else k = 6;                                                      // waiting for a timer (tRCD, tRP, tRAS ... or the data bus turn)
            } else if (fa_rdcmd == 0) k = 7;                                     // accepted, the operation not yet loaded (one clock) or a write beat in front
            else k = 8;                                                          // all commands out: the data on its way (RL)
            fa[2 + k]++;
            if (fa_ram && fa_hit < 0 && Q->u_sdram__DOT__q_run && !Q->u_sdram__DOT__q_we) fa_hit = (Q->u_sdram__DOT__m_hit ? 1 : (Q->u_sdram__DOT__open >> Q->u_sdram__DOT__m_bank & 1) ? 2 : 3);   // 1 row open, 2 another row open, 3 bank closed
            if (T->rd_valid && !fa_first) { fa_first = true; fa[12] += cyc - fa_tacc; }
            if (T->rd_valid && T->rd_last) { fa_out = false; fa[13] += cyc - fa_tacc; if (fa_ram) { fa[14]++; if (fa_hit > 0) fa[14 + fa_hit]++; } }
          }
        }
        w_cyc++; if (busy) { w_ren++; p_ren++; } if (T->ta_valid && T->ta_ready) p_taacc++; if (m->ret_n) p_ret += m->ret_n;
        { auto *A = T;                                                                // the video memory port: reads by kind, who waits
          if (A->u_arb__DOT__vram_rd_req && A->u_arb__DOT__vram_rd_ready) { rdout = true; rdown = A->u_gpu__DOT__rd_own; rdlong = A->u_arb__DOT__vram_rd_long;
              vc[A->u_arb__DOT__vram_rd_long ? 0 : (A->u_arb__DOT__vram_rd_burst ? (A->u_arb__DOT__vram_rd_v32 ? 1 : 2) : 3)]++; }
          if (rdout) { vc[4]++; vc[5 + (rdown & 3)]++; if (busy) vc[9]++; }
          if (A->u_arb__DOT__vram_rd_valid && A->u_arb__DOT__vram_rd_last) rdout = false;
          if (A->u_arb__DOT__vram_wr_req) { if (A->u_arb__DOT__vram_wr_ready) vc[10 + (A->u_arb__DOT__vram_wr_burst ? (A->u_arb__DOT__vram_wr_v32 ? 1 : 2) : 3)]++; else { vc[14]++; if (T->u_gpu__DOT__wsel_ta) vc[15]++; } }
          if (busy && T->u_gpu__DOT__wsel_ta && A->u_arb__DOT__vram_wr_req) vc[16]++; }
        if (T->u_cpu__DOT__dw_sqbusy) w_sq++; if (T->u_cpu__DOT__dw_full) w_dwf++; if (T->u_cpu__DOT__core__DOT__hz_misc) w_hzm++; if (T->u_cpu__DOT__core__DOT__hz_fp) w_hzfp++; if (T->u_cpu__DOT__core__DOT__hz_ld) w_hzld++;
        if (is_idle(pc)) w_idlecyc++; else w_busycyc++;
        { auto *Q = T; unsigned b = Q->u_cpu__DOT__core__DOT__dbg_br; if ((b & 0xF00) && !is_idle(pc)) { int k; if (b & 0x100) k = ((b >> 7) & 1) * 8 + ((b >> 4) & 1) * 4 + ((b >> 6) & 1) * 2 + ((b >> 5) & 1);   // cond: dly, backward, taken, predicted
              else if (b & 0x800) k = 16; else if (b & 0x400) k = 17; else k = 18; brm[k][(b >> 3) & 1]++; } }
        { auto *Q = T; if (Q->u_cpu__DOT__core__DOT__iss && Q->u_cpu__DOT__core__DOT__ib0_srw && !is_idle(pc)) { int f = Q->u_cpu__DOT__core__DOT__dbg_ifop; srwc[f == 23 ? 0 : f == 22 ? 1 : 2]++; } }
        if (getenv("ISST")) { static uint32_t ist_pc = strtoul(getenv("ISST"), 0, 16); static long ist_n = getenv("ISSN") ? atol(getenv("ISSN")) : 200; static uint64_t ist_c = getenv("ISSC") ? strtoull(getenv("ISSC"), 0, 10) : 0; static bool ist_on = false;
          auto *Q = T; if (Q->u_cpu__DOT__core__DOT__iss) { uint32_t ip = Q->u_cpu__DOT__core__DOT__dbg_pc; if (!ist_on && ip == ist_pc && cyc > ist_c) ist_on = true; if (ist_on && ist_n > 0) { ist_n--; printf("ISS %llu %08x fop %d\n", (unsigned long long)cyc, ip, (int)Q->u_cpu__DOT__core__DOT__dbg_ifop); } } }
        { auto *Q = T; int rk = -1; if (Q->u_cpu__DOT__core__DOT__x_fire) rk = 0; else if (Q->u_cpu__DOT__core__DOT__rp_v) rk = 1; else if (Q->u_cpu__DOT__core__DOT__rr_e_v) rk = 2; else if (Q->u_cpu__DOT__core__DOT__rr_i_v) rk = 3; else if (Q->u_cpu__DOT__core__DOT__fe_qg) rk = 4; else if (Q->u_cpu__DOT__core__DOT__fe_dg) rk = 5; if (rk >= 0) { lrk = rk; if (!is_idle(pc)) frc[rk]++; } }
        { bool idl = is_idle(pc), tab = T->u_gpu__DOT__u_ta__DOT__busy; int k;
          if (idl) k = busy ? 0 : (tab ? 1 : 2);                                     // waiting: render busy / TA busy / the rest (V-blank, flags)
          else if (m->ret_n) k = 3;                                                  // executing
          else if (T->ta_valid && !T->ta_ready) k = 4;                               // a store-queue beat waits for the TA
          else if (T->u_cpu__DOT__dw_full) k = 5;                                    // stores wait (the store queue / write buffer busy) for another reason
          else if (T->u_cpu__DOT__core__DOT__hz_fp) k = 6;                           // FPU
          else if (T->u_cpu__DOT__replay_hold) k = 7;                                // data-side memory (cache miss, uncached access)
          else if (!T->u_cpu__DOT__core__DOT__dq_v && !T->u_cpu__DOT__core__DOT__iss) k = 8;   // front end empty (instruction-cache miss, redirect)
          else k = 9;                                                                // the rest: load-use, decode holds, pipeline latency
          bk[k]++; pb[k]++;
          if (!idl) { auto *C = T; int r;                                        // the issue slot: taken, or why not (the first reason in this order)
            if (C->u_cpu__DOT__core__DOT__iss) r = 0; else if (!C->u_cpu__DOT__core__DOT__dbg_ib0_v) r = (C->u_cpu__DOT__core__DOT__rr_e_v || C->u_cpu__DOT__core__DOT__rr_i_v || C->u_cpu__DOT__core__DOT__rp_v) ? 1 : 2;
            else if (C->u_cpu__DOT__core__DOT__rp_wait || C->u_cpu__DOT__core__DOT__rp_v) r = 3; else if (C->u_cpu__DOT__core__DOT__fp_ser_act) r = 4; else if (C->u_cpu__DOT__core__DOT__x_busy) r = 5;
            else if (C->u_cpu__DOT__core__DOT__blk) r = 6; else if (C->u_cpu__DOT__core__DOT__hz_fp) r = 7; else if (C->u_cpu__DOT__core__DOT__hz_ld) r = 8; else if (C->u_cpu__DOT__core__DOT__hz_misc) r = 9;
            else if (C->u_cpu__DOT__core__DOT__hz_cr) r = 10; else if (C->u_cpu__DOT__core__DOT__hz_mac) r = 11; else if (C->u_cpu__DOT__core__DOT__need_ds) r = 12; else if (C->u_cpu__DOT__core__DOT__rr_e_v || C->u_cpu__DOT__core__DOT__rr_i_v) r = 13; else r = 14;
            if (r == 1 || r == 2) { auto *Q = T; int c;                          // FEPIC: the clocks the issue register is empty, by what the front end is doing
              if (Q->u_cpu__DOT__ic__DOT__st != 0) c = 0; else if (!Q->u_cpu__DOT__core__DOT__dq_v && Q->u_cpu__DOT__core__DOT__qc == 0) c = 1 + lrk; else if (Q->u_cpu__DOT__core__DOT__dq_v) { c = Q->u_cpu__DOT__core__DOT__srw_pend ? 8 : (Q->u_cpu__DOT__core__DOT__x_busy ? 10 : (Q->u_cpu__DOT__core__DOT__rp_fe || Q->u_cpu__DOT__core__DOT__rp_v) ? 11 : Q->u_cpu__DOT__core__DOT__fe_redir ? 12 : 13); } else c = 9;
              feb[c]++; }
            isb[r]++; if (!profp.empty() && cyc >= proffrom) prf2[(pc & 0xFFFFFF) >> 5][r]++; } if (!profp.empty() && cyc >= proffrom) prf[(pc & 0xFFFFFF) >> 5][k]++;
          { auto *G = T; int ms = G->u_gpu__DOT__u_ta__DOT__mst & 15; tah[ms]++; if (ms == 11) tab_[G->u_gpu__DOT__u_ta__DOT__bst & 7]++; if (!G->u_gpu__DOT__u_ta__DOT__drained) tadr++; }
          { static uint32_t lip = 0; auto *C = T;                                     // extra micro-ops: an issue at the same pc as the previous issue, by opcode
            if (C->u_cpu__DOT__core__DOT__iss) { uint32_t ip = C->u_cpu__DOT__core__DOT__dbg_pc; if (ip == lip) uops[C->u_cpu__DOT__core__DOT__dq_ir & 0xFFFF]++; lip = ip; } }
          if (k == 6) { fstall[T->u_cpu__DOT__core__DOT__dbg_pc]++; } if (k == 6) { int h = T->u_cpu__DOT__core__DOT__fpu_dbg_hz; fh[(h & 1) ? 0 : (h & 2) ? 1 : (h & 4) ? 2 : (h & 8) ? 3 : 4]++; if (h & 1) xop[T->u_cpu__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop & 31]++; }
          if (k == 9) { auto *C = T; int r;                                          // the rest, by the issue stage's first reason
            if (C->u_cpu__DOT__core__DOT__iss) r = 7; else if (!C->u_cpu__DOT__core__DOT__stall) r = 6; else if (C->u_cpu__DOT__core__DOT__hz_ld) r = 0; else if (C->u_cpu__DOT__core__DOT__hz_misc) r = 1; else if (C->u_cpu__DOT__core__DOT__hz_cr) r = 2;
            else if (C->u_cpu__DOT__core__DOT__hz_mac) r = 3; else if (C->u_cpu__DOT__core__DOT__blk) r = 4; else if (C->u_cpu__DOT__core__DOT__need_ds) r = 5; else r = 3;
            rb[r]++; } }
        if (T->ta_valid) { if (T->ta_ready) w_taacc++; else w_tastall++; }
        // +disp=<dir>: the picture as the video output shows it (the pixels with DE, one PPM a field) and the read-out's late pixels (vid_uf)
        { static std::string dd = sarg(argc, argv, "+disp=", ""); static std::vector<uint8_t> img; static int row = -1, col = 0, fno = 0, rows_n = 0; static bool pde = false, pvs = false; static uint64_t ufn = 0, ufl[8][8] = {{0}};
          if (!dd.empty()) {
            if (T->u_gpu__DOT__vid_uf) { ufn++; int lc = (int)T->u_gpu__DOT__u_video__DOT__lc, hc = (int)T->u_gpu__DOT__u_video__DOT__hc; ufl[std::min(7, lc / 70)][std::min(7, hc / 110)]++; }
            if (T->u_gpu__DOT__vid_ce) {
                bool vs = T->u_gpu__DOT__vid_vs, de = T->u_gpu__DOT__vid_de;
                if (vs && !pvs) {   // end of a field's picture: write it
                    if (rows_n > 0 && fno < (int)arg(argc, argv, "+dispmax=", 40)) { char fn[600]; snprintf(fn, sizeof fn, "%s/f%03d.ppm", dd.c_str(), fno); FILE *o = fopen(fn, "wb"); fprintf(o, "P6\n640 %d\n255\n", rows_n); fwrite(img.data(), 1, (size_t)rows_n * 640 * 3, o); fclose(o);
                        printf("%11llu DISP field %d rows %d render-busy %d late pixels so far %llu\n", (unsigned long long)cyc, fno, rows_n, (int)(busy), (unsigned long long)ufn); }
                    fno++; rows_n = 0; row = -1; img.assign(640 * 600 * 3, 0);
                }
                pvs = vs;
                if (de && !pde) { row++; col = 0; if (row < 600) rows_n = row + 1; }
                if (de && row >= 0 && row < 600 && col < 640) { uint32_t p = T->u_gpu__DOT__vid_rgb; img[(row * 640 + col) * 3] = p >> 16; img[(row * 640 + col) * 3 + 1] = p >> 8; img[(row * 640 + col) * 3 + 2] = p; col++; }
                pde = de;
            }
            if (cyc == maxcyc - 1) { printf("== VIDEO late pixels %llu; by line/70 x pixel/110:\n", (unsigned long long)ufn); for (int a = 0; a < 8; a++) { for (int b = 0; b < 8; b++) printf(" %6llu", (unsigned long long)ufl[a][b]); printf("\n"); } }
          } }
        { static bool regw = arg(argc, argv, "+regw=", 0) != 0;      // +regw=1: the writes to the frame-buffer addresses, FB_R_CTRL, TA_LIST_INIT and STARTRENDER, with the picture's raster position
          if (regw && T->u_gpu__DOT__reg_we) { uint32_t ra = (uint32_t)T->u_gpu__DOT__reg_addr << 2; if (ra == 0x50 || ra == 0x54 || ra == 0x60 || ra == 0x64 || ra == 0x5c || ra == 0x144 || ra == 0x14)
            printf("%11llu REGW %03x %08x pc=%08x lc=%d hc=%d field=%d vid_vs=%d\n", (unsigned long long)cyc, ra, (unsigned)T->u_gpu__DOT__reg_wdata, pc, (int)T->u_gpu__DOT__u_video__DOT__lc, (int)T->u_gpu__DOT__u_video__DOT__hc, (int)T->u_gpu__DOT__vid_field, (int)T->u_gpu__DOT__vid_vs); } }
        auto ev = [&](const char *n, int a = 0) { printf("%11llu EV %s %d lc=%d field=%d vc=%d xvc=%d ret=%llu idle=%llu pc=%08x\n", (unsigned long long)cyc, n, a, (int)T->u_gpu__DOT__u_video__DOT__lc, (int)T->u_gpu__DOT__vid_field, (int)T->u_gpu__DOT__u_video__DOT__u_spg__DOT__vc, (int)T->u_gpu__DOT__u_video__DOT__u_spg__DOT__g_x__DOT__xvc, (unsigned long long)n_ret, (unsigned long long)n_idle, pc); };
        if (talog) {                                             // +talog=<file>: every TA beat (cycle, area, last, data) and every TA_LIST_INIT / STARTRENDER
            if (T->u_gpu__DOT__ta_valid && T->u_gpu__DOT__ta_ready) fprintf(talog, "B %llu %d %d %016llx %08x\n", (unsigned long long)cyc, (int)T->u_gpu__DOT__ta_area, (int)T->u_gpu__DOT__ta_last, (unsigned long long)T->u_gpu__DOT__ta_data, pc);
            { static uint64_t clo = getenv("CLO") ? strtoull(getenv("CLO"), 0, 10) : ~0ull, chi = getenv("CHI") ? strtoull(getenv("CHI"), 0, 10) : 0;   // CLO/CHI: every operand-cache access in those clocks
              static uint32_t alo = getenv("ALO") ? strtoul(getenv("ALO"), 0, 16) : 0, ahi = getenv("AHI") ? strtoul(getenv("AHI"), 0, 16) : 0xFFFFFFFF;
              if (cyc >= clo && cyc < chi) {
                uint32_t ea = T->u_cpu__DOT__dc__DOT__e_addr, wa = T->u_cpu__DOT__dc__DOT__w_addr, ipc = T->u_cpu__DOT__core__DOT__dbg_pc;
                if (T->u_cpu__DOT__dc__DOT__e_req && (ea & 0x1FFFFFFF) >= alo && (ea & 0x1FFFFFFF) < ahi) fprintf(talog, "E %llu %08x st%d hold%d %08x\n", (unsigned long long)cyc, ea, (int)T->u_cpu__DOT__dc__DOT__e_st, (int)T->u_cpu__DOT__dc__DOT__hold, ipc);
                if (T->u_cpu__DOT__dc__DOT__m_mv && T->u_cpu__DOT__dc__DOT__m_done) fprintf(talog, "Q %llu %08x miss%d %08x\n", (unsigned long long)cyc, (unsigned)T->u_cpu__DOT__dc__DOT__m_rdata, (int)T->u_cpu__DOT__dc__DOT__m_miss, ipc);
                #ifndef WI_NOTB
if (T->u_cpu__DOT__dc__DOT__w_req && T->u_cpu__DOT__dc__DOT__w_op == 1) { auto *D = T; fprintf(talog, "O %llu %08x tag_hit%d st_hit%d cach%d ea_q %08x tq0 %04x tq1 %04x st%d fill_w%d tag_we%d wa %03x wd %04x we %d%d wa_we%d\n", (unsigned long long)cyc, wa,
                    (int)D->u_cpu__DOT__dc__DOT__tag_hit, (int)D->u_cpu__DOT__dc__DOT__st_hit, (int)D->u_cpu__DOT__dc__DOT__w_cacheable, (unsigned)D->u_cpu__DOT__dc__DOT__ea_q << 0,
                    (unsigned)D->u_cpu__DOT__dc__DOT__g_tb__DOT__tq0, (unsigned)D->u_cpu__DOT__dc__DOT__g_tb__DOT__tq1, (int)D->u_cpu__DOT__dc__DOT__st, (int)D->u_cpu__DOT__dc__DOT__fill_w,
                    (int)D->u_cpu__DOT__dc__DOT__tag_we, (unsigned)D->u_cpu__DOT__dc__DOT__tag_wa, (unsigned)D->u_cpu__DOT__dc__DOT__tag_wd, (int)D->u_cpu__DOT__dc__DOT__g_tb__DOT__we0, (int)D->u_cpu__DOT__dc__DOT__g_tb__DOT__we1, (int)D->u_cpu__DOT__dc__DOT__g_tb__DOT__wa_we); }
#endif
                if (T->u_cpu__DOT__dc__DOT__w_req && (wa & 0x1FFFFFFF) >= alo && (wa & 0x1FFFFFFF) < ahi) fprintf(talog, "S %llu %08x %08x be%x op%d full%d %08x\n", (unsigned long long)cyc, wa, (unsigned)T->u_cpu__DOT__dc__DOT__w_data, (unsigned)T->u_cpu__DOT__dc__DOT__w_be, (int)T->u_cpu__DOT__dc__DOT__w_op, (int)T->u_cpu__DOT__dc__DOT__w_full, ipc);
              } }
            if (S->u_dma__DOT__m_rd_valid && S->u_dma__DOT__d == 2 && !S->u_dma__DOT__who)                   // the channel-2 DMA's reads (D_RDW): source address, data
                fprintf(talog, "D %llu %07x %016llx\n", (unsigned long long)cyc, (unsigned)S->u_dma__DOT__src << 3, (unsigned long long)S->u_dma__DOT__m_rd_data);
            { static uint32_t wlo = getenv("WLO") ? strtoul(getenv("WLO"), 0, 16) : 1, whi = getenv("WHI") ? strtoul(getenv("WHI"), 0, 16) : 0;   // WLO/WHI: the CPU's bus writes in [WLO, WHI) (29-bit addresses)
              if (T->u_cpu__DOT__wr_req && T->u_cpu__DOT__wr_ready && T->u_cpu__DOT__wr_addr >= wlo && T->u_cpu__DOT__wr_addr < whi)
                fprintf(talog, "M %llu %07x %016llx %02x b%d l%d %08x\n", (unsigned long long)cyc, (unsigned)T->u_cpu__DOT__wr_addr, (unsigned long long)T->u_cpu__DOT__wr_data,
                        (unsigned)T->u_cpu__DOT__wr_be, (int)T->u_cpu__DOT__wr_burst, (int)T->u_cpu__DOT__wr_last, pc); }
            if (T->u_cpu__DOT__wr_req && T->u_cpu__DOT__wr_ready && ((T->u_cpu__DOT__wr_addr >> 25) & 0xF) == 0x8)   // the CPU's writes into 0x10000000-0x11FFFFFF (the TA's area)
                fprintf(talog, "W %llu %07x %016llx %02x b%d l%d %08x\n", (unsigned long long)cyc, (unsigned)T->u_cpu__DOT__wr_addr, (unsigned long long)T->u_cpu__DOT__wr_data,
                        (unsigned)T->u_cpu__DOT__wr_be, (int)T->u_cpu__DOT__wr_burst, (int)T->u_cpu__DOT__wr_last, pc);
            if (T->u_gpu__DOT__reg_we) { uint32_t ra = (uint32_t)T->u_gpu__DOT__reg_addr << 2; if (ra == 0x144 || ra == 0x160 || ra == 0x14 || ra == 0x2C || ra == 0x124) fprintf(talog, "R %llu %03x %08x\n", (unsigned long long)cyc, ra, (unsigned)T->u_gpu__DOT__reg_wdata); }
        }
        if (busy && !pbusy) { ev("STARTRENDER"); t_start = cyc; n_start++;
            printf("%11llu PIC %d clocks %llu: wait-render %llu wait-TA %llu wait-other %llu exec %llu TA-beat-stall %llu store-wait %llu fpu %llu dmem %llu front %llu rest %llu; retired %llu, TA beats %llu, render busy %llu (of it walker %llu, ISP %llu, TSP front %llu, TSP %llu, write-back %llu, any %llu)\n", (unsigned long long)cyc, npic, (unsigned long long)(cyc - p_start),
                   (unsigned long long)pb[0], (unsigned long long)pb[1], (unsigned long long)pb[2], (unsigned long long)pb[3], (unsigned long long)pb[4], (unsigned long long)pb[5], (unsigned long long)pb[6], (unsigned long long)pb[7], (unsigned long long)pb[8], (unsigned long long)pb[9], (unsigned long long)p_ret, (unsigned long long)p_taacc, (unsigned long long)p_ren, (unsigned long long)gs[0], (unsigned long long)gs[1], (unsigned long long)gs[2], (unsigned long long)gs[3], (unsigned long long)gs[4], (unsigned long long)gs[5]);
            printf("%11llu ISSPIC %d issued %llu; no issue: buffer empty after a redirect %llu, buffer empty %llu, replay %llu, serial FIPR/FTRV %llu, sequence %llu, SR block %llu, FP %llu, load-use %llu, misc %llu, ctrl-reg %llu, mac %llu, delay slot %llu, redirect %llu, other %llu\n", (unsigned long long)cyc, npic,
                   (unsigned long long)isb[0], (unsigned long long)isb[1], (unsigned long long)isb[2], (unsigned long long)isb[3], (unsigned long long)isb[4], (unsigned long long)isb[5], (unsigned long long)isb[6], (unsigned long long)isb[7], (unsigned long long)isb[8], (unsigned long long)isb[9], (unsigned long long)isb[10], (unsigned long long)isb[11], (unsigned long long)isb[12], (unsigned long long)isb[13], (unsigned long long)isb[14]);
            printf("%11llu FEPIC %d empty-clocks: I-fill %llu, after exception %llu, after replay %llu, after EX redirect %llu, after ISS redirect %llu, after DQ prediction %llu, after DEC prediction %llu, no redirect %llu, DQ held by SR/FPSCR writer %llu, queue-to-DQ %llu, DQ held by x_busy %llu, replay %llu, redirect %llu, other %llu; redirects: exception %llu replay %llu EX %llu ISS %llu DQ %llu DEC %llu\n", (unsigned long long)cyc, npic,
                   (unsigned long long)feb[0], (unsigned long long)feb[1], (unsigned long long)feb[2], (unsigned long long)feb[3], (unsigned long long)feb[4], (unsigned long long)feb[5], (unsigned long long)feb[6], (unsigned long long)feb[7], (unsigned long long)feb[8], (unsigned long long)feb[9], (unsigned long long)feb[10], (unsigned long long)feb[11], (unsigned long long)feb[12], (unsigned long long)feb[13],
                   (unsigned long long)frc[0], (unsigned long long)frc[1], (unsigned long long)frc[2], (unsigned long long)frc[3], (unsigned long long)frc[4], (unsigned long long)frc[5]);
            memset(feb, 0, sizeof feb); memset(frc, 0, sizeof frc);
            for (auto &x : isb) x = 0;
            printf("%11llu RESTPIC %d load-use %llu misc %llu ctrl-reg %llu mac+other-hold %llu sr-block %llu delay-slot %llu no-hazard-no-issue %llu issued-not-retired %llu\n", (unsigned long long)cyc, npic,
                   (unsigned long long)rb[0], (unsigned long long)rb[1], (unsigned long long)rb[2], (unsigned long long)rb[3], (unsigned long long)rb[4], (unsigned long long)rb[5], (unsigned long long)rb[6], (unsigned long long)rb[7]);
            printf("%11llu TAPIC %d IN %llu GO %llu OPEN %llu PROG %llu PWAIT %llu TRI %llu TWAIT %llu EMIT %llu EWAIT %llu BIN %llu NEXT %llu CLOSE %llu; BIN by state %llu %llu %llu %llu %llu %llu %llu; not drained %llu\n", (unsigned long long)cyc, npic,
                   (unsigned long long)tah[0], (unsigned long long)tah[1], (unsigned long long)(tah[2]+tah[3]+tah[4]), (unsigned long long)tah[5], (unsigned long long)tah[6], (unsigned long long)tah[7], (unsigned long long)tah[8], (unsigned long long)tah[9], (unsigned long long)tah[10], (unsigned long long)tah[11], (unsigned long long)tah[12], (unsigned long long)tah[13],
                   (unsigned long long)tab_[0], (unsigned long long)tab_[1], (unsigned long long)tab_[2], (unsigned long long)tab_[3], (unsigned long long)tab_[4], (unsigned long long)tab_[5], (unsigned long long)tab_[6], (unsigned long long)tadr);
            memset(tah, 0, sizeof tah); memset(tab_, 0, sizeof tab_); tadr = 0;
            printf("%11llu FPUPIC %d exclusive-busy %llu exclusive-waits-idle %llu operand-not-ready %llu write-calendar %llu other %llu\n", (unsigned long long)cyc, npic,
                   (unsigned long long)fh[0], (unsigned long long)fh[1], (unsigned long long)fh[2], (unsigned long long)fh[3], (unsigned long long)fh[4]);
            printf("%11llu XOPPIC %d by the exclusive op in flight: div %llu sqrt %llu ipr %llu trv %llu sca %llu others %llu\n", (unsigned long long)cyc, npic,
                   (unsigned long long)xop[4], (unsigned long long)xop[9], (unsigned long long)xop[11], (unsigned long long)xop[12], (unsigned long long)xop[27],
                   (unsigned long long)(fh[0] - xop[4] - xop[9] - xop[11] - xop[12] - xop[27]));
            printf("%11llu PIC2 %d I-fills %llu (%llu clocks outstanding), D-line-fills %llu (%llu clocks), uncached reads %llu (%llu clocks), bus writes %llu (store-queue bursts %llu), core store requests %llu, load misses %llu, PREFs (not SQ) %llu, cacheable %llu, hitting %llu, prefetch fills %llu\n", (unsigned long long)cyc, npic,
                   (unsigned long long)c2[0], (unsigned long long)c2[1], (unsigned long long)c2[2], (unsigned long long)c2[3], (unsigned long long)c2[4], (unsigned long long)c2[5], (unsigned long long)c2[6], (unsigned long long)c2[7], (unsigned long long)c2[8], (unsigned long long)c2[9], (unsigned long long)c2[10], (unsigned long long)c2[11], (unsigned long long)c2[12], (unsigned long long)c2[13]);
            memset(c2, 0, sizeof c2);
            memset(xop, 0, sizeof xop);
            memset(fh, 0, sizeof fh);
            memset(rb, 0, sizeof rb);
            memset(gs, 0, sizeof gs); memset(pb, 0, sizeof pb); p_ret = p_taacc = p_ren = 0; p_start = cyc; npic++; }
        if (T->irq_render_done && !rgn_keep.empty()) {          // +emptyrgn: the region array's words back
            for (auto &kw : rgn_keep) { uint32_t p = kw.first >> 2; U->chip0__DOT__mem[p] = kw.second >> 16; U->chip1__DOT__mem[p] = kw.second & 0xFFFF; }
            printf("%11llu emptyrgn: the region array put back\n", (unsigned long long)cyc); rgn_keep.clear();
        }
        if (T->irq_render_done) { ev("RENDERDONE"); ren_sum += cyc - t_start; printf("%11llu render took %llu clocks\n", (unsigned long long)cyc, (unsigned long long)(cyc - t_start)); n_rd++; }
        pbusy = busy;
        { static uint32_t pe = 0xFFFF; uint32_t e = T->u_cpu__DOT__core__DOT__reg_intevt; if (e != pe) { pe = e; if (nintev++ < 4000) printf("%11llu INTEVT %03x pc %08x istnrm %06x\n", (unsigned long long)cyc, e, pc, (unsigned)T->u_sb__DOT__istnrm); } }
        { static bool inv = false; bool nv = m->ret_n && vbr && (pc - (vbr + 0x600)) < 0x20; if (m->ret_n) { if (nv && !inv && nintev < 4000) { nintev++; printf("%11llu IRQ-TAKEN intevt %03x istnrm %06x ret=%llu pc %08x\n", (unsigned long long)cyc, (unsigned)T->u_cpu__DOT__core__DOT__reg_intevt, (unsigned)T->u_sb__DOT__istnrm, (unsigned long long)n_ret, pc); } inv = nv; } }
        if (T->u_gpu__DOT__reg_we && ((uint32_t)T->u_gpu__DOT__reg_addr << 2) == 0x144 && (T->u_gpu__DOT__reg_wdata >> 31)) ev("LISTINIT");
        if (T->irq_vblank_in) ev("VBI"); if (T->irq_vblank_out) ev("VBO");
        if (T->irq_list_end) ev("LISTEND", T->irq_list_end);
        { static bool pg = false; bool g = S->u_dma__DOT__pv_busy; if (g && !pg) printf("%11llu EV DMASTART len %llu dst %08x\n", (unsigned long long)cyc, (unsigned long long)(S->u_dma__DOT__pv_lens << 5), (unsigned)(S->u_dma__DOT__pv_dsts << 5)); if (!g && pg) printf("%11llu EV DMAEND\n", (unsigned long long)cyc); pg = g; }
        if ((cyc - t_run) % every == every - 1) {
#ifdef DBG_PROF_TB
            { auto &w = T->dbg_s; printf("%11llu PROF %08x %08x %08x %08x\n", (unsigned long long)cyc, (unsigned)w[3], (unsigned)w[2], (unsigned)w[1], (unsigned)w[0]); }
#endif
            printf("%11llu VM rd: long %llu v32b %llu v64b %llu single %llu; rd busy clocks %llu (front %llu walker %llu readout %llu, while rendering %llu); wr beats v32b %llu v64b %llu single %llu, wr stalled clocks %llu (TA %llu), TA writing during render %llu\n", (unsigned long long)cyc, (unsigned long long)vc[0], (unsigned long long)vc[1], (unsigned long long)vc[2], (unsigned long long)vc[3], (unsigned long long)vc[4], (unsigned long long)vc[6], (unsigned long long)vc[7], (unsigned long long)vc[8], (unsigned long long)vc[9], (unsigned long long)vc[11], (unsigned long long)vc[12], (unsigned long long)vc[13], (unsigned long long)vc[14], (unsigned long long)vc[15], (unsigned long long)vc[16]); memset(vc, 0, sizeof vc);
            printf("%11llu IRQ istnrm %06x istext %x iml2/4/6 %06x %06x %06x irl_req %d lvl %d; sr.bl %d imask %d md %d; ipra %04x iprb %04x iprc %04x icr %04x; tcr0 %04x tstr %x\n", (unsigned long long)cyc, T->u_sb__DOT__istnrm, T->u_sb__DOT__istext, (uint32_t)T->u_sb__DOT__m_nrm[0], (uint32_t)T->u_sb__DOT__m_nrm[1], (uint32_t)T->u_sb__DOT__m_nrm[2], (int)T->u_sb__DOT__irl_req, (int)T->u_sb__DOT__irl_lvl,
                   (int)T->u_cpu__DOT__core__DOT__sr_bl, (int)T->u_cpu__DOT__core__DOT__sr_imask, (int)T->u_cpu__DOT__core__DOT__sr_md, (unsigned)S->u_onchip__DOT__ipra, (unsigned)S->u_onchip__DOT__iprb, (unsigned)S->u_onchip__DOT__iprc, (unsigned)S->u_onchip__DOT__icr, (unsigned)S->u_onchip__DOT__tcr0, (unsigned)S->u_onchip__DOT__tstr);
            printf("%11llu BK wait-render %llu wait-TA %llu wait-other %llu exec %llu TA-beat-stall %llu store-wait %llu fpu %llu dmem %llu front %llu rest %llu\n", (unsigned long long)cyc, (unsigned long long)bk[0], (unsigned long long)bk[1], (unsigned long long)bk[2], (unsigned long long)bk[3], (unsigned long long)bk[4], (unsigned long long)bk[5], (unsigned long long)bk[6], (unsigned long long)bk[7], (unsigned long long)bk[8], (unsigned long long)bk[9]);
            memset(bk, 0, sizeof bk);
            printf("%11llu WIN %llu clocks: ret %llu (idle %llu), idle-pc clocks %llu, render busy %llu, TA stalled %llu accepted %llu, SQ busy %llu, store wait (dw_full) %llu, hz_misc %llu hz_fp %llu hz_ld %llu; pc %08x\n", (unsigned long long)cyc, (unsigned long long)w_cyc,
                   (unsigned long long)w_ret, (unsigned long long)w_idle, (unsigned long long)w_idlecyc, (unsigned long long)w_ren, (unsigned long long)w_tastall, (unsigned long long)w_taacc, (unsigned long long)w_sq, (unsigned long long)w_dwf, (unsigned long long)w_hzm, (unsigned long long)w_hzfp, (unsigned long long)w_hzld, pc);
            { static uint64_t th0[16] = {0}; printf("%11llu WTA states:", (unsigned long long)cyc); for (int i = 0; i < 14; i++) { printf(" %llu", (unsigned long long)(tah[i] >= th0[i] ? tah[i] - th0[i] : tah[i])); th0[i] = tah[i]; } printf("  (IN GO OPEN0-2 PROG PWAIT TRI TWAIT EMIT EWAIT BIN NEXT CLOSE)\n"); }
            w_ret = w_idle = w_ren = w_tastall = w_taacc = w_cyc = w_sq = w_dwf = w_hzm = w_hzfp = w_hzld = w_idlecyc = w_busycyc = 0;
        }
    }
    { auto *G = T; printf("== TA at the end: mst %d bst %d hi_pend %d pk_done %d drained %d seq_vdone %d seq_reset %d busy %d; vram wr req %d ready %d, rd req %d ready %d\n", (int)G->u_gpu__DOT__u_ta__DOT__mst, (int)G->u_gpu__DOT__u_ta__DOT__bst, (int)G->u_gpu__DOT__u_ta__DOT__hi_pend, (int)G->u_gpu__DOT__u_ta__DOT__pk_done, (int)G->u_gpu__DOT__u_ta__DOT__drained, (int)G->u_gpu__DOT__u_ta__DOT__seq_vdone, (int)G->u_gpu__DOT__u_ta__DOT__seq_reset, (int)G->u_gpu__DOT__u_ta__DOT__busy, (int)G->u_gpu__DOT__u_ta__DOT__vm_req, (int)G->u_gpu__DOT__u_ta__DOT__vm_ready, (int)G->vram_rd_req, (int)G->vram_rd_ready); }
    printf("== vmem dbg %04x; chip0 ce %d%d clk %d; sdram_ready %d vm_ready %d\n", (unsigned)U->vm_dbg, (int)U->c0_ce0, (int)U->c0_ce1, (int)U->c0_clk, (int)m->sdram_ready, (int)m->vm_ready);
    printf("== %llu clocks, %llu retired (%llu in the idle loops), %llu renders started, %llu ended\n", (unsigned long long)cyc, (unsigned long long)n_ret, (unsigned long long)n_idle, (unsigned long long)n_start, (unsigned long long)n_rd);
    { std::vector<std::pair<uint64_t, uint32_t>> v; for (auto &e : pcs) v.push_back({e.second, e.first << 4}); std::sort(v.rbegin(), v.rend());
    printf("== SR/FPSCR writers issued: FSCHG %llu FRCHG %llu other %llu\n", (unsigned long long)srwc[0], (unsigned long long)srwc[1], (unsigned long long)srwc[2]);
    { printf("== BRSTAT (cond: dly bwd taken pred -> executed, redirected; 16 RTS, 17 JMP/JSR, 18 BRA/BSR/BRAF/BSRF):"); for (int k = 0; k < 19; k++) if (brm[k][0] + brm[k][1]) printf("\nBRSTAT %2d dly%d bwd%d taken%d pred%d: %llu %llu", k, k < 16 ? (k >> 3) & 1 : 0, k < 16 ? (k >> 2) & 1 : 0, k < 16 ? (k >> 1) & 1 : 0, k < 16 ? k & 1 : 0, (unsigned long long)brm[k][0], (unsigned long long)brm[k][1]); printf("\n"); }
    { std::vector<std::pair<uint64_t,uint32_t>> v; for (auto &x : fstall) v.push_back({x.second, x.first}); std::sort(v.rbegin(), v.rend()); printf("== FPU stalls by pc:"); for (size_t i = 0; i < v.size() && i < 30; i++) printf(" %08x:%llu", v[i].second, (unsigned long long)v[i].first); printf("\n"); }
    { std::vector<std::pair<uint64_t,uint32_t>> v; for (auto &x : uops) v.push_back({x.second, x.first}); std::sort(v.rbegin(), v.rend()); printf("== extra micro-ops by opcode:"); for (size_t i = 0; i < v.size() && i < 24; i++) printf(" %04x:%llu", v[i].second, (unsigned long long)v[i].first); printf("\n"); }
      printf("== hottest 16-byte blocks:"); for (int i = 0; i < 16 && i < (int)v.size(); i++) printf(" %08x:%llu", v[i].second, (unsigned long long)v[i].first); printf("\n"); }
    if (!profp.empty()) { FILE *pf = fopen(profp.c_str(), "w"); for (size_t bi = 0; bi < prf.size(); bi++) { auto &e = prf[bi]; uint64_t sm = 0; for (int i = 0; i < 10; i++) sm += e[i]; if (!sm) continue; fprintf(pf, "%08x", (uint32_t)(0x8c000000 | (bi << 5))); for (int i = 0; i < 10; i++) fprintf(pf, " %llu", (unsigned long long)e[i]); fprintf(pf, "\n"); } fclose(pf); pf = fopen((profp + ".iss").c_str(), "w"); for (size_t bi = 0; bi < prf2.size(); bi++) { auto &e = prf2[bi]; uint64_t sm = 0; for (int i = 0; i < 15; i++) sm += e[i]; if (!sm) continue; fprintf(pf, "%08x", (uint32_t)(0x8c000000 | (bi << 5))); for (int i = 0; i < 15; i++) fprintf(pf, " %llu", (unsigned long long)e[i]); fprintf(pf, "\n"); } fclose(pf); }   // clocks by 32-byte block of the last retired pc, by bucket
    if (!dumpp.empty()) {                                    // the video memory as the chips hold it, in the console's 32-bit view
        std::vector<uint8_t> out(8 << 20);
        for (uint32_t p = 0; p < (1u << 21); p++) { uint32_t w = (uint32_t)U->chip0__DOT__mem[p] << 16 | U->chip1__DOT__mem[p]; out[4 * p] = w; out[4 * p + 1] = w >> 8; out[4 * p + 2] = w >> 16; out[4 * p + 3] = w >> 24; }
        FILE *o = fopen((dumpp + ".vram").c_str(), "wb"); fwrite(out.data(), 1, out.size(), o); fclose(o);
    }
    if (fillacct) { printf("== FILLACCT fills %llu (of them at the main RAM %llu), request->accept %llu, accept->first beat %llu, accept->last beat %llu clocks; row state at the first READ: open %llu, other row %llu, closed %llu\n", (unsigned long long)fa[0], (unsigned long long)fa[14], (unsigned long long)fa[1], (unsigned long long)fa[12], (unsigned long long)fa[13], (unsigned long long)fa[15], (unsigned long long)fa[16], (unsigned long long)fa[17]);
      printf("== FILLSEQ main-RAM line fills: I %llu, D %llu; next line of the last fill of the same kind: I %llu D %llu; of the last fill of any kind %llu; of one of the last four %llu; same line again: I %llu D %llu; previous line: I %llu D %llu\n", (unsigned long long)fa[20], (unsigned long long)fa[21], (unsigned long long)fa[22], (unsigned long long)fa[23], (unsigned long long)fa[24], (unsigned long long)fa[29], (unsigned long long)fa[25], (unsigned long long)fa[26], (unsigned long long)fa[27], (unsigned long long)fa[28]);
      const char *nm[9] = {"dc_top hand-over", "dc_sdram not free", "READ commands", "sound lane has the bus", "PRE/ACT of the lane", "refresh", "timer / data-bus turn wait", "loading / write beat in front", "data on its way (RL)"};
      for (int i = 0; i < 9; i++) printf("== FILLACCT %-32s %llu clocks (%.2f a fill)\n", nm[i], (unsigned long long)fa[2 + i], fa[0] ? (double)fa[2 + i] / fa[0] : 0.0); }
    m->final(); delete m;
    return 0;
}
