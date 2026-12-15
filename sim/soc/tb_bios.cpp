// tb_bios.cpp : a Dreamcast boot ROM (supplied by the owner, loaded from a path given on the command line, never kept in the
// repository) on dc_sys: the SDRAM controller with the chip model, video memory as a plain array behind dc_top's port. It
// runs the CPU from reset and reports what the program touches that the system does not answer (ext reads that return
// zeros, writes that are dropped), the interrupts it enables, the most visited program counters, and the last ones.
//   Vdc_sys <bios.bin> [+cycles=N] [+trace]
#include "ck2.h"
#ifdef CPU200BU
#define CPU_SPC u_cpu__DOT__u_cpu__DOT__core__DOT__spc_cap
#define CPU_SSR u_cpu__DOT__u_cpu__DOT__core__DOT__ssr_cap
#define CPU_BL u_cpu__DOT__u_cpu__DOT__core__DOT__sr_bl
#define CPU_IM u_cpu__DOT__u_cpu__DOT__core__DOT__sr_im
#define CPU_MD u_cpu__DOT__u_cpu__DOT__core__DOT__sr_md
#define CPU_VBR u_cpu__DOT__u_cpu__DOT__core__DOT__vbr_q
#else
#define CPU_SPC u_cpu__DOT__core__DOT__spc
#define CPU_SSR u_cpu__DOT__core__DOT__ssr
#define CPU_BL u_cpu__DOT__core__DOT__sr_bl
#define CPU_IM u_cpu__DOT__core__DOT__sr_imask
#define CPU_MD u_cpu__DOT__core__DOT__sr_md
#define CPU_VBR u_cpu__DOT__core__DOT__vbr
#endif
#include "Vdc_sys.h"
#include "verilated.h"
#include "Vdc_sys___024root.h"
#include "Vdc_sys_dc_sys.h"
#if __has_include("Vdc_sys_dc_top__Fz1_FBz2_Oz1_Vz2_VB3.h")
#include "Vdc_sys_dc_top__Fz1_FBz2_Oz1_Vz2_VB3.h"
#else
#include "Vdc_sys_dc_top__pi1.h"                  // (the name Verilator gives dc_top with this parameter set now)
#endif
#include "Vdc_sys_aica_top__Fz2.h"
#include "sdram_chip.h"
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include <unistd.h>
#include <sys/wait.h>
static int g_pk = 0;
static uint32_t v64to32(uint32_t a) { return ((a >> 2) & 1) << 22 | ((a >> 3) << 2 & 0x3FFFFC) | (a & 3); }
static uint32_t vidx(bool v32, uint32_t a) { a &= 0x7FFFFF; return v32 ? a : v64to32(a); }
int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    setvbuf(stdout, nullptr, _IOLBF, 0);
    std::string img, discimg; uint64_t maxcyc = 20000000; bool trace = false;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a.rfind("+cycles=", 0) == 0) maxcyc = strtoull(a.c_str() + 8, 0, 10);
        else if (a == "+trace") trace = true;
        else if (a.rfind("+disc=", 0) == 0) discimg = a.substr(6);
        else if (a[0] != '+') img = a;
    }
    FILE *f = fopen(img.c_str(), "rb");
    if (!f) { perror(img.c_str()); return 2; }
    std::vector<uint8_t> rom(2 << 20, 0);
    size_t n = fread(rom.data(), 1, rom.size(), f); fclose(f);
    Vdc_sys *m = new Vdc_sys;
    SdramChip chip;
    for (uint32_t a = 0; a < n; a++) chip.wr8_aux(a, rom[a]);
    for (uint32_t a = 0; a < (128u << 10); a++) chip.wr8_aux(0x200000 + a, 0xFF);                 // an erased flash
    if (getenv("FLASH")) {                                                                          // FLASH=file: the flash image the Pocket's SD holds (dc_flash.bin, 128 KiB), not an erased one
        FILE *ff = fopen(getenv("FLASH"), "rb"); if (!ff) { perror(getenv("FLASH")); return 2; }
        std::vector<uint8_t> fl(128 << 10, 0xFF); size_t nf = fread(fl.data(), 1, fl.size(), ff); fclose(ff); (void)nf;
        for (uint32_t a = 0; a < fl.size(); a++) chip.wr8_aux(0x200000 + a, fl[a]);
    }
    // a disc: the flat image of tools/make_disc_image.py (information block, then 2352 bytes a sector from LBA 0); the ring is filled on disc_req
    FILE *df = nullptr; uint64_t disc_due = 0; uint32_t disc_f = 0, disc_c = 0; int disc_n = 0;
    if (!discimg.empty()) {
        df = fopen(discimg.c_str(), "rb"); if (!df) { perror(discimg.c_str()); return 2; }
        std::vector<uint8_t> info(0x1000); if (fread(info.data(), 1, info.size(), df) != info.size()) { printf("short disc image\n"); return 2; }
        for (uint32_t a = 0; a < 0x1000; a++) chip.wr8_aux(0x7FF000 + a, info[a]);
    }
    std::vector<uint8_t> vram(8 << 20, 0);
    m->rst_n = 0; m->man_rst_n = 1; m->nmi_in = 0; m->run = 1; m->ld_req = 0; m->ld_main = 0; m->ld_addr = 0; m->ld_data = 0; m->ld_be = 0;
    m->vram_rd_ready = 0; m->vram_rd_valid = 0; m->vram_wr_ready = 1; m->pad_dq_i = 0;
    m->disc_present = df ? 1 : 0; m->disc_done = 0;
    m->cd_l = 0; m->cd_r = 0; m->rtc_set = 0; m->rtc_val = 0; m->pad_btn = 0; m->pad_lt = 0; m->pad_rt = 0;
    m->pad_jx = 0x80; m->pad_jy = 0x80; m->pad_j2x = 0x80; m->pad_j2y = 0x80;
    int excn = 0; long v_ce = 0, v_de = 0, v_vs = 0, v_hs = 0; bool v_pvs = false, v_phs = false;
    for (int i = 0; i < 8; i++) { CLK_FALL(m); CLK_RISE(m); }
    m->rst_n = 1;
    auto *R = m->rootp->dc_sys;
    std::map<uint32_t, long> rd_zero, wr_drop, pcs; std::vector<uint32_t> lastpc;
    bool g1log = getenv("GD_LOG") != nullptr;
    int tmuskip = getenv("TMUSKIP") ? atoi(getenv("TMUSKIP")) : 0;
    std::vector<std::pair<uint64_t, uint32_t>> firstvisit; std::map<uint32_t, bool> seen; long ntr = 0; uint64_t trfrom = getenv("BUSTRACE") ? strtoull(getenv("BUSTRACE"), 0, 10) : ~0ull; bool bustrace = false;
    uint32_t rd_pend_addr = 0; bool rd_pend = false;
    long chip_err = 0, nvr = 0, nvw = 0;
    bool vbusy = false; uint32_t vaddr = 0; int vbeats = 0, vsent = 0; uint64_t vdue = 0; bool vv32 = false;
    uint32_t pc = 0; long aw_reg = 0, aw_ram = 0, arm_f = 0, ch_r = 0, aud_n = 0, aud_nz = 0; uint64_t aud_first = 0; int aud_max = 0;
    // after the first DMA end of the drive: the 16-byte blocks of code the CPU visits until the drive gets the next packet (what the BIOS does with
    // the data it was given), in order of first visit; then the RAM is dumped (DUMPRAM) and the run ends
    bool win = false, win_done = false; std::vector<std::pair<uint64_t, uint32_t>> wblocks; std::map<uint32_t, bool> wseen; int win_np = -1; long win_ret = 0;
    // SNAP_AT=cycle SNAP_N=k SNAP_RUN=cycles SNAP_DIR=dir: at that cycle the process forks k-1 children; child i applies hack i to the drive (bit 0: the
    // status without DSC, bit 1: the sector-number register's status PAUSE instead of STANDBY) from then on, logs into dir/snap_i.log, and all run
    // SNAP_RUN more cycles, printing the BIOS's wait variables every million (a diagnostic of the boot: the long wait to the first read is done once)
    uint64_t snap_at = getenv("SNAP_AT") ? strtoull(getenv("SNAP_AT"), 0, 10) : ~0ull; int snap_n = getenv("SNAP_N") ? atoi(getenv("SNAP_N")) : 0;
    uint64_t snap_run = getenv("SNAP_RUN") ? strtoull(getenv("SNAP_RUN"), 0, 10) : 60000000ull; int hack = 0; std::vector<pid_t> kids;
    auto rd32 = [&](uint32_t a) { return (uint32_t)chip.rd8_main(a) | (uint32_t)chip.rd8_main(a + 1) << 8 | (uint32_t)chip.rd8_main(a + 2) << 16 | (uint32_t)chip.rd8_main(a + 3) << 24; };
    // ASIC_FROM=cycle: from then on, every change of Holly's interrupt state (ISTNRM, ISTEXT, the three masks, the level the CPU sees) and the retirement of the
    // BIOS's wait-flag writes (0x8c09b918 sets 0x8c202cfc, 0x8c09aeb2 clears it: the frame event's handler) with the cycle and the PC
    uint64_t asic_from = getenv("ASIC_FROM") ? strtoull(getenv("ASIC_FROM"), 0, 10) : ~0ull;
    uint32_t a_ist = ~0u, a_ext = ~0u, a_m0 = ~0u, a_m1 = ~0u, a_m2 = ~0u, a_lvl = ~0u; long a_n = 0;
    for (uint64_t cyc = 0; cyc < maxcyc; cyc++) {
        if (cyc >= asic_from && a_n < 200000) {
            auto *Tc = m->rootp->dc_sys->u_top;
            uint32_t ist = Tc->u_sb__DOT__istnrm, ext = Tc->u_sb__DOT__istext, m0 = (uint32_t)Tc->u_sb__DOT__m_nrm[0], m1 = (uint32_t)Tc->u_sb__DOT__m_nrm[1], m2 = (uint32_t)Tc->u_sb__DOT__m_nrm[2];
            uint32_t lvl = Tc->u_sb__DOT__irl_req ? (uint32_t)Tc->u_sb__DOT__irl_lvl : 0;
            if (ist != a_ist || ext != a_ext || m0 != a_m0 || m1 != a_m1 || m2 != a_m2 || lvl != a_lvl) {
                a_n++; printf("%11llu ASIC istnrm %06x istext %x iml2 %06x iml4 %06x iml6 %06x irl %u pc %08x\n", (unsigned long long)cyc, ist, ext, m0, m1, m2, lvl, (unsigned)m->dbg_pc);
                a_ist = ist; a_ext = ext; a_m0 = m0; a_m1 = m1; a_m2 = m2; a_lvl = lvl;
            }
            if (m->ret_n && (m->dbg_pc == 0x8c09b918 || m->dbg_pc == 0x8c09aeb2)) { a_n++; printf("%11llu FLAG %s pc %08x\n", (unsigned long long)cyc, m->dbg_pc == 0x8c09b918 ? "set" : "clear", (unsigned)m->dbg_pc); }
        }
        if (cyc == snap_at) {
            fflush(stdout);
            for (int k = 1; k < snap_n; k++) {
                pid_t p = fork();
                if (p == 0) {
                    hack = k; char fn[512]; snprintf(fn, sizeof fn, "%s/snap_%d.log", getenv("SNAP_DIR") ? getenv("SNAP_DIR") : ".", k);
                    if (!freopen(fn, "w", stdout)) return 1;
                    setvbuf(stdout, nullptr, _IOLBF, 0); kids.clear();
                    snprintf(fn, sizeof fn, "%s/snap_%d.ram", getenv("SNAP_DIR") ? getenv("SNAP_DIR") : ".", k); setenv("DUMPRAM", fn, 1);
                    break;
                } else kids.push_back(p);
            }
            maxcyc = cyc + snap_run;
        }
        if (cyc >= snap_at) {
            if (hack & 1) R->u_g1__DOT__status &= ~0x10;
            if ((hack & 2) && (R->u_g1__DOT__secnum & 15) == 2) R->u_g1__DOT__secnum = (R->u_g1__DOT__secnum & 0xF0) | 1;
            if ((cyc - snap_at) % 1000000 == 0)
                printf("%11llu hack %d W 2303b0 %08x (->%08x) 2303ac %08x 230268 %08x 23026c %08x 2302ac %08x 2302b0 %08x; pc %08x\n", (unsigned long long)cyc, hack,
                       rd32(0x2303b0), rd32(rd32(0x2303b0) & 0xFFFFFF), rd32(0x2303ac), rd32(0x230268), rd32(0x23026c), rd32(0x2302ac), rd32(0x2302b0), (unsigned)m->dbg_pc);
        }
        // video memory: one read at a time, 8 clocks of wait, a beat a clock
        m->vram_rd_ready = !vbusy; m->vram_rd_valid = 0; m->vram_rd_last = 0; m->vram_rd_data = 0;
        if (vbusy && vdue <= cyc) {
            uint64_t d = 0; uint32_t a = (vaddr + 8 * vsent) & 0x7FFFFF;
            for (int b = 0; b < 8; b++) d |= (uint64_t)vram[vidx(vv32, a + b)] << (8 * b);
            m->vram_rd_valid = 1; m->vram_rd_data = d; m->vram_rd_last = vsent == vbeats - 1;
        }
        bustrace = cyc >= trfrom;
        m->rtc_set = cyc == 20; m->rtc_val = 0x5A5A1234;
        uint16_t dq = 0;
        chip.step((long)cyc, m->pad_cke, m->pad_ras_n, m->pad_cas_n, m->pad_we_n, m->pad_ba, m->pad_a, m->pad_dqm, m->pad_dq_oe, m->pad_dq_o, dq,
                  [&](const char *e) { if (chip_err++ < 5) printf("cyc %llu: SDRAM chip: %s\n", (unsigned long long)cyc, e); });
        m->pad_dq_i = dq;
        if (df) {                                           // the bridge fetches the sectors of a request into the ring
            if (m->disc_req) { disc_f = m->disc_fad; disc_c = m->disc_cnt; disc_due = cyc + 300; disc_n++;
                printf("%11llu disc request #%d: FAD %u, %u sectors\n", (unsigned long long)cyc, disc_n, disc_f, disc_c); fflush(stdout); }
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
            if (R->u_g1__DOT__irq_dma && !win && !win_done) { win = true; win_np = R->u_g1__DOT__d_np; printf("%11llu first DMA end: recording the code visited\n", (unsigned long long)cyc); }
            static int last_np = -1, pk_total = 0;
            if (win && (int)R->u_g1__DOT__d_np != win_np) { win = false; win_done = true; printf("%11llu next GD packet (opcode %02x) after %ld retired instructions: %zu blocks visited\n", (unsigned long long)cyc, (unsigned)R->u_g1__DOT__d_op, win_ret, wblocks.size()); for (auto &b : wblocks) printf("   %11llu %08x\n", (unsigned long long)b.first, b.second << 4); maxcyc = cyc + 2000; }
            if ((int)R->u_g1__DOT__d_np != last_np) { last_np = R->u_g1__DOT__d_np; pk_total++; g_pk = pk_total; printf("%11llu GD packet #%d opcode %02x (CD_READs %d) FAD %u scnt %u status %02x\n", (unsigned long long)cyc, pk_total, (unsigned)R->u_g1__DOT__d_op, (int)R->u_g1__DOT__d_nr, (unsigned)R->u_g1__DOT__fad, (unsigned)R->u_g1__DOT__scnt, (unsigned)R->u_g1__DOT__status); fflush(stdout); }
        }
        CLK_FALL(m);
        // what the system does not answer
        if (R->ext_rd_req && R->ext_rd_ready) {
            uint32_t a = (uint32_t)R->ext_rd_addr << 3 | (R->ext_rd_a2 ? 4 : 0);
            bool known = (a < 0x00220000) || ((a >> 8) == 0x5F6C) || ((a >> 23) == 0x3F);
            if (!known) rd_zero[a]++;
        }
        if (getenv("MAPLE_REGS") && R->ext_rd_req && R->ext_rd_ready) {     // MAPLE_REGS=1: the CPU's reads of Maple's registers (0x005F6C00-0x5F6CFF)
            uint32_t a = (uint32_t)R->ext_rd_addr << 3 | (R->ext_rd_a2 ? 4 : 0);
            if ((a >> 8) == 0x5F6C) printf("%11llu MAPLE-REG read %08x pc %08x\n", (unsigned long long)cyc, a, pc);
        }
        if (getenv("MAPLE_REGS") && R->ext_wr_req && R->ext_wr_ready) {
            uint32_t a = (uint32_t)R->ext_wr_addr << 3;
            if ((a >> 8) == 0x5F6C) printf("%11llu MAPLE-REG write %08x %016llx be %02x pc %08x\n", (unsigned long long)cyc, a, (unsigned long long)R->ext_wr_data, R->ext_wr_be, pc);
        }
        if (bustrace && R->ext_wr_req && R->ext_wr_ready && ntr < 3000) { uint32_t a = (uint32_t)R->ext_wr_addr << 3; if (!(a >= 0x200000 && a < 0x220000)) { ntr++; printf("%9llu W %08x %016llx be %02x pc %08x\n", (unsigned long long)cyc, a, (unsigned long long)R->ext_wr_data, R->ext_wr_be, pc); } }
        if (bustrace && R->ext_rd_req && R->ext_rd_ready) { rd_pend_addr = (uint32_t)R->ext_rd_addr << 3 | (R->ext_rd_a2 ? 4 : 0); rd_pend = rd_pend_addr >= 0x00220000 && ntr < 3000; }
        if (bustrace && rd_pend && R->ext_rd_valid) { ntr++; printf("%9llu R %08x %016llx pc %08x\n", (unsigned long long)cyc, rd_pend_addr, (unsigned long long)R->ext_rd_data, pc); rd_pend = false; }
        if (R->ext_wr_req && R->ext_wr_ready) {
            uint32_t a = (uint32_t)R->ext_wr_addr << 3;
            bool known = (a >= 0x00200000 && a < 0x00220000) || ((a >> 8) == 0x5F6C) || ((a >> 23) == 0x3F);
            if (!known) wr_drop[a | ((m->exit_v) ? 0 : 0)]++;
        }
        if (m->vram_rd_req && m->vram_rd_ready) { vbusy = true; vaddr = (uint32_t)m->vram_rd_addr << 3; vv32 = m->vram_rd_v32; vbeats = m->vram_rd_burst ? 4 : 1; vsent = 0; vdue = cyc + 8; nvr++; }
        else if (vbusy && m->vram_rd_valid) { if (++vsent == vbeats) vbusy = false; }
        if (m->vram_wr_req && m->vram_wr_ready) {
            uint32_t a = (uint32_t)m->vram_wr_addr << 3; nvw++;
            for (int b = 0; b < 8; b++) if ((m->vram_wr_be >> b) & 1) vram[vidx(m->vram_wr_v32, a + b)] = (m->vram_wr_data >> (8 * b)) & 0xFF;
        }
        if (g1log) {                                  // GD_LOG=1: the unit's register accesses after the first disc request, and its interrupts
            static int nlog = 0; static bool pi = false, pd = false;
            if (g_pk >= 18 && nlog < 4000) {
                if (R->u_g1__DOT__p_sel && R->u_g1__DOT__p_we) { nlog++; printf("%11llu G1 W %03x <- %08x be %x\n", (unsigned long long)cyc, (unsigned)R->u_g1__DOT__p_addr << 2, (unsigned)R->u_g1__DOT__p_wdata, (unsigned)R->u_g1__DOT__p_be); }
                if (R->u_g1__DOT__p_rdone) { nlog++; printf("%11llu G1 R %03x -> %08x\n", (unsigned long long)cyc, (unsigned)R->u_g1__DOT__p_raddr << 2, (unsigned)R->u_g1__DOT__p_rdata); }
                if ((bool)R->u_g1__DOT__irq_cmd != pi) { pi = R->u_g1__DOT__irq_cmd; nlog++; printf("%11llu G1 irq_cmd %d\n", (unsigned long long)cyc, (int)pi); }
                if ((bool)R->u_g1__DOT__irq_dma != pd) { pd = R->u_g1__DOT__irq_dma; nlog++; printf("%11llu G1 irq_dma %d\n", (unsigned long long)cyc, (int)pd); }
            }
        }
        if (getenv("TMUDBG") && cyc % 2000000 == 0) printf("%11llu tcnt0 %08x tcr0 %04x tstr %x pc %08x\n", (unsigned long long)cyc, (unsigned)R->u_onchip__DOT__tm[0], (unsigned)R->u_onchip__DOT__tcr0, (unsigned)R->u_onchip__DOT__tstr, (unsigned)m->dbg_pc);
        if (tmuskip && cyc > 25000000 && g_pk < 18 && (cyc & 63) == 0) R->u_onchip__DOT__tm[0] = R->u_onchip__DOT__tm[0] - 7 * tmuskip;   // TMUSKIP=k: the TMU0 counts (1+k) times as fast until the first sector read (a boot of 10 s of the console's time)
        if (m->ret_n && win) { win_ret++; uint32_t pb = m->dbg_pc >> 4; if (!wseen[pb]) { wseen[pb] = true; wblocks.push_back({cyc, pb}); } }
        {   // the video mode registers as the game leaves them (dc_top dbg_pv: FB_R_CTRL, FB_R_SIZE, FB_R_SOF1, SPG_CONTROL, VO_CONTROL, SPG_LOAD): a line on each change
            static uint32_t pvq[6] = {0}; const char *nm[6] = {"VO_CONTROL/SPG_LOAD?", "", "", "", "", ""}; (void)nm;
            static const char *nmw[6] = {"SPG_LOAD", "VO_CONTROL", "SPG_CONTROL", "FB_R_SOF1", "FB_R_SIZE", "FB_R_CTRL"};
            for (int w = 0; w < 6; w++) { uint32_t v = m->dbg_h[w]; if (v != pvq[w]) { pvq[w] = v; if (w != 3) printf("%11llu PV %s %08x pc %08x\n", (unsigned long long)cyc, nmw[w], v, pc); } }
        }
        if (getenv("MAPLE_LOG")) {                    // MAPLE_LOG=1: each request the Maple host evaluates (command, recipient, sender) and whether the card's format ran
            static int pst = 0; static long nml = 0; int st = R->u_maple__DOT__st;
            if (st == 8 && pst != 8 && nml < 400) { nml++; printf("%11llu MAPLE cmd %02x to %02x from %02x (card formatted %d) pc %08x\n", (unsigned long long)cyc, (unsigned)(R->u_maple__DOT__hdr & 0xFF), (unsigned)((R->u_maple__DOT__hdr >> 8) & 0xFF), (unsigned)((R->u_maple__DOT__hdr >> 16) & 0xFF), (int)R->u_maple__DOT__fmt_ok, pc); }
            pst = st;
        }
#ifdef CPU200BU
        { auto *Tx = m->rootp->dc_sys->u_top; static int nf = 0;
          if (Tx->u_cpu__DOT__u_cpu__DOT__core__DOT__u_flt && nf < 8 && getenv("FLTLOG") && cyc >= (uint64_t)atol(getenv("FLTLOG"))) { nf++; printf("FLT cycle %llu dq_ir %04x dq_v %d md %d\n", (unsigned long long)cyc, (unsigned)Tx->u_cpu__DOT__u_cpu__DOT__core__DOT__dq_ir, (int)Tx->u_cpu__DOT__u_cpu__DOT__core__DOT__dq_v, (int)Tx->u_cpu__DOT__u_cpu__DOT__core__DOT__sr_md); } }
#endif
        { static long inv_at = getenv("INV_AT") ? atol(getenv("INV_AT")) : -1; static long inv_n = getenv("INV_N") ? atol(getenv("INV_N")) : 1;      // INV_AT=cycle [INV_N=count]: a GD-DMA end pulse (oc_inv: both caches are invalidated) forced at that cycle: what the stale instruction line of the boot ROM's copy loop would need (docs/soc-cpu200.md)
          if (inv_at >= 0 && cyc >= (uint64_t)inv_at && cyc < (uint64_t)(inv_at + inv_n)) R->u_g1__DOT__irq_dma = 1; }
        if (getenv("RAMRD")) { auto *Tx = m->rootp->dc_sys->u_top; if (Tx->rd_req && Tx->rd_ready && (Tx->rd_addr & 0x1FFFF000u) == 0x0C000000u) printf("RAMRD cycle %llu addr %08x burst %d pick_d %d\n", (unsigned long long)cyc, (unsigned)Tx->rd_addr, (int)Tx->rd_burst, (int)Tx->rd_pick_d); }
        static long pclog = getenv("PCLOG") ? atol(getenv("PCLOG")) : 0; static long pcfrom = getenv("PCLOG_FROM") ? atol(getenv("PCLOG_FROM")) : 0; if (m->ret_n && cyc < (uint64_t)pclog && cyc >= (uint64_t)pcfrom) printf("PC %llu %08x\n", (unsigned long long)cyc, (unsigned)m->dbg_pc);
        if (m->ret_n) { pc = m->dbg_pc; if (!seen[pc >> 5]) { seen[pc >> 5] = true; firstvisit.push_back({cyc, pc}); } pcs[pc >> 4]++; if (trace && cyc % 50 == 0) printf("%llu pc %08x\n", (unsigned long long)cyc, pc); lastpc.push_back(pc); if (lastpc.size() > 400) lastpc.erase(lastpc.begin()); }
#ifdef CPU200BU
        if (m->ret_n && (pc == 0x100 || pc == 0x600) && excn < 3) {              // the boot ROM's own vectors (VBR 0): which exception, with the 400 pcs before
            auto *Tc = m->rootp->dc_sys->u_top; excn++;
            printf("== exception #%d at cycle %llu pc %08x: expevt %03x tea %08x tra %02x spc %08x ssr %08x; the 24 retired PCs before:", excn, (unsigned long long)cyc, pc, (unsigned)Tc->u_cpu__DOT__u_cpu__DOT__expevt, (unsigned)Tc->u_cpu__DOT__u_cpu__DOT__tea, (unsigned)Tc->u_cpu__DOT__u_cpu__DOT__tra, (unsigned)Tc->CPU_SPC, (unsigned)Tc->CPU_SSR);
            for (size_t i = lastpc.size() > 24 ? lastpc.size() - 24 : 0; i < lastpc.size(); i++) printf(" %08x", lastpc[i]);
            printf("\n"); fflush(stdout);
        }
#endif
        if (m->ret_n && pc == 0x8c00c104 && excn < 3) {          // the general exception vector: who raised it
            excn++;
            auto *Tc = m->rootp->dc_sys->u_top;
            printf("== exception #%d at cycle %llu: spc %08x ssr %08x; the 40 retired PCs before:", excn, (unsigned long long)cyc, (unsigned)Tc->CPU_SPC, (unsigned)Tc->CPU_SSR);
            for (size_t i = lastpc.size() > 40 ? lastpc.size() - 40 : 0; i < lastpc.size(); i++) printf(" %08x", lastpc[i]);
            printf("\n"); fflush(stdout);
            if (excn == 3) maxcyc = cyc + 1;
        }
        CLK_RISE(m);
        { auto *Ta = m->rootp->dc_sys->u_top;               // the sound block: the main CPU's accesses (dc_top's port to it), the sound CPU's state
          static bool pa = false; bool acc = Ta->s_req && Ta->s_ack;
          if (acc && !pa) { aw_ram++; if (aw_reg++ < 80) printf("%11llu AICA access a_a %07x pc %08x\n", (unsigned long long)cyc, (unsigned)Ta->a_a, pc); }
          pa = acc;
          bool rel = !Ta->u_aica->arm_rst; static bool prel = false;
          if (rel != prel) { printf("%11llu sound CPU reset %s\n", (unsigned long long)cyc, rel ? "released" : "asserted"); prel = rel; }
          if (rel && Ta->u_aica->m_req && Ta->u_aica->m_fetch && Ta->u_aica->m_ack) arm_f++;
          if (Ta->u_aica->ch_req) ch_r++; }
        if (m->aud_valid) { aud_n++; int l = (int16_t)m->aud_l, r = (int16_t)m->aud_r; if (l || r) { if (!aud_nz) aud_first = cyc; aud_nz++; } if (abs(l) > aud_max) aud_max = abs(l); if (abs(r) > aud_max) aud_max = abs(r); }
        if (getenv("AUDLOG") && cyc % 10000000 == 0) printf("%11llu audio: %ld samples, %ld non-zero (first at %llu, largest %d); accesses %ld, ARM fetches %ld, channel reads %ld; pc %08x\n", (unsigned long long)cyc, aud_n, aud_nz, (unsigned long long)aud_first, aud_max, aw_ram, arm_f, ch_r, pc);
        if (m->vid_ce) { v_ce++; if (m->vid_de) v_de++; }
        if (m->vid_vs && !v_pvs) v_vs++; v_pvs = m->vid_vs;
        if (m->vid_hs && !v_phs) v_hs++; v_phs = m->vid_hs;
        if (m->exit_v) { printf("exit register written: %08x\n", m->exit_code); break; }
    }
    { auto *Tc = m->rootp->dc_sys->u_top;
#ifndef CPU200BU
      printf("== fpu busy %d st %d fop %d fpul %08x; fetch/issue pc %08x\n", (int)Tc->u_cpu__DOT__core__DOT__fpu_busy, (int)Tc->u_cpu__DOT__core__DOT__g_fpu__DOT__fpu__DOT__st, (int)Tc->u_cpu__DOT__core__DOT__g_fpu__DOT__fpu__DOT__c_fop, (unsigned)Tc->u_cpu__DOT__core__DOT__g_fpu__DOT__fpu__DOT__fpul, pc);
#endif
    }
    printf("== audio: %ld samples, %ld non-zero, largest %d; main CPU accesses to the sound block %ld; sound CPU fetches %ld; channel RAM reads %ld\n", aud_n, aud_nz, aud_max, aw_ram, arm_f, ch_r);
    printf("== video: %ld pixel enables, %ld with DE, %ld VS, %ld HS pulses\n", v_ce, v_de, v_vs, v_hs);
    printf("== %llu cycles, last pc %08x, sleeping %d, video memory reads %ld writes %ld, SDRAM chip errors %ld\n", (unsigned long long)maxcyc, pc, (int)m->sleeping, nvr, nvw, chip_err);
    printf("== last retired pcs:"); for (auto p : lastpc) printf(" %08x", p); printf("\n");
    auto top = [&](std::map<uint32_t, long> &mp, const char *name, int k) {
        std::vector<std::pair<long, uint32_t>> v; for (auto &e : mp) v.push_back({e.second, e.first});
        std::sort(v.rbegin(), v.rend()); printf("== %s (%zu addresses):\n", name, v.size());
        for (int i = 0; i < k && i < (int)v.size(); i++) printf("   %08x x%ld\n", v[i].second, v[i].first);
    };
    printf("== first visits (32-byte blocks), cycle: pc\n"); for (size_t i = 0; i < firstvisit.size() && i < 150; i++) printf("   %9llu %08x\n", (unsigned long long)firstvisit[i].first, firstvisit[i].second);
    top(rd_zero, "ext reads that returned zeros", 30);
    top(wr_drop, "ext writes that were dropped", 30);
    { std::map<uint32_t, long> p2; for (auto &e : pcs) p2[e.first << 4] = e.second; top(p2, "program counters (16-byte blocks) by visits", 12); }
    {   // the interrupt state at the end
        auto *T = R->u_top; auto *O = R;
        printf("== CPU sr.bl %d sr.imask %d sr.md %d vbr %08x\n", (int)T->CPU_BL, (int)T->CPU_IM, (int)T->CPU_MD, (uint32_t)T->CPU_VBR);
        printf("== INTC icr %04x ipra %04x iprb %04x iprc %04x; TMU tstr %x tcr0 %04x tcnt0 %08x tcor0 %08x tcr1 %04x tcr2 %04x; irl_req %d lvl %d\n",
               O->u_onchip__DOT__icr, O->u_onchip__DOT__ipra, O->u_onchip__DOT__iprb, O->u_onchip__DOT__iprc, O->u_onchip__DOT__tstr,
               O->u_onchip__DOT__tcr0, O->u_onchip__DOT__tm[0], O->u_onchip__DOT__tcor0, O->u_onchip__DOT__tcr1, O->u_onchip__DOT__tcr2,
               (int)T->u_sb__DOT__irl_req, (int)T->u_sb__DOT__irl_lvl);
        printf("== Holly ISTNRM %06x ISTEXT %x ISTERR %08x; IML2/4/6 NRM %06x %06x %06x\n", T->u_sb__DOT__istnrm, T->u_sb__DOT__istext, T->u_sb__DOT__isterr,
               (uint32_t)T->u_sb__DOT__m_nrm[0], (uint32_t)T->u_sb__DOT__m_nrm[1], (uint32_t)T->u_sb__DOT__m_nrm[2]);
    }
    if (getenv("DUMPVRAM")) { FILE *o = fopen(getenv("DUMPVRAM"), "wb"); fwrite(vram.data(), 1, vram.size(), o); fclose(o); }
    if (getenv("DUMPRAM")) {                                                  // main RAM 0x0C000000.. as the chip holds it
        FILE *o = fopen(getenv("DUMPRAM"), "wb");
        for (uint32_t a = 0; a < (1u << 22); a++) fputc(chip.rd8_main(a), o);
        fclose(o);
    }
    for (pid_t p : kids) waitpid(p, nullptr, 0);
    return 0;
}
