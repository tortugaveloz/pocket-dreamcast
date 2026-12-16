// tb_gframe.cpp : a captured picture (sim/soc/tb_frame.cpp's files: <prefix>.vram .regs .ta) replayed on gpu_top + dc_vram_arb + dc_vmem + the PSRAM models (frame_top.sv) with the
// parameters of the shipping core. Black-box: no hierarchical probes, so it runs on any gpu_top with the same ports (the reference rtl/gpu and the new rtl/gpun).
//   Vframe_top <prefix> [+out=<file>: the 8 MiB video memory after the render] [+outta=<file>: ... after the TA stream (before STARTRENDER)] [+video=<clocks>: run that many clocks
//   after the render and print a hash of the video output pixels] [+passes=n: the TA stream n times (as tb_frame's PASSES)] [+rlim=clocks]
// Prints one line "RESULT ta=<clocks> ta_idle=<clocks> render=<clocks> late=<pixels> vhash=<hash>" for tools/gpun_cmp.sh.
#include "Vframe_top.h"
#include "verilated.h"
#include "Vframe_top___024root.h"
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

static std::vector<uint8_t> slurp(const std::string &fn)
{
    std::vector<uint8_t> v; FILE *f = fopen(fn.c_str(), "rb"); if (!f) { perror(fn.c_str()); exit(2); }
    uint8_t b[65536]; size_t n; while ((n = fread(b, 1, sizeof b, f)) > 0) v.insert(v.end(), b, b + n); fclose(f); return v;
}
int main(int argc, char **argv)
{
    const std::unique_ptr<VerilatedContext> ctx{new VerilatedContext};
    ctx->commandArgs(argc, argv);
    setvbuf(stdout, nullptr, _IOLBF, 0);
    std::string pre = argv[1], out, outta; uint64_t vclk = 0, rlim = 400000000ull; int passes = 1;
    for (int i = 2; i < argc; i++) {
        if (!strncmp(argv[i], "+out=", 5)) out = argv[i] + 5; else if (!strncmp(argv[i], "+outta=", 7)) outta = argv[i] + 7;
        else if (!strncmp(argv[i], "+video=", 7)) vclk = strtoull(argv[i] + 7, 0, 10); else if (!strncmp(argv[i], "+passes=", 8)) passes = atoi(argv[i] + 8);
        else if (!strncmp(argv[i], "+rlim=", 6)) rlim = strtoull(argv[i] + 6, 0, 10);
    }
    auto vram = slurp(pre + ".vram"); auto regb = slurp(pre + ".regs"); auto tab = slurp(pre + ".ta");
    const uint32_t *rg = (const uint32_t *)regb.data(); size_t nreg = regb.size() / 8;
    const uint64_t *ta = (const uint64_t *)tab.data(); size_t nta = tab.size() / 16;
    Vframe_top *m = new Vframe_top{ctx.get()};
    auto *R = m->rootp;
    uint64_t cyc = 0;
    auto half = [&](int clk, int clkp) {
        m->clk = clk; m->clkp = clkp; m->eval();
        uint64_t target = ctx->time() + 5000;
        while (m->eventsPending() && m->nextTimeSlot() <= target) { ctx->time(m->nextTimeSlot()); m->eval(); }
        ctx->time(target);
    };
    uint64_t nuf = 0, vh = 1469598103934665603ull, npix = 0; bool vsample = false;
    auto sample = [&]() { if (m->vid_uf) nuf++; if (vsample && m->vid_ce && m->vid_de) { vh = (vh ^ m->vid_rgb) * 1099511628211ull; npix++; } };
    auto tick = [&]() { half(0, (cyc & 1) ? 1 : 0); half(1, (cyc & 1) ? 0 : 1); cyc++; sample(); };
    auto dump = [&](const std::string &fn) {
        std::vector<uint8_t> o(8 << 20);
        for (uint32_t p = 0; p < (1u << 21); p++) { uint32_t w = (uint32_t)R->frame_top__DOT__chip0__DOT__mem[p] << 16 | R->frame_top__DOT__chip1__DOT__mem[p]; o[4*p] = w; o[4*p+1] = w >> 8; o[4*p+2] = w >> 16; o[4*p+3] = w >> 24; }
        FILE *f = fopen(fn.c_str(), "wb"); fwrite(o.data(), 1, o.size(), f); fclose(f);
    };
    m->rst = 1; m->wake = 0; m->reg_we = 0; m->reg_re = 0; m->reg_addr = 0; m->reg_wdata = 0; m->ta_valid = 0; m->ta_area = 0; m->ta_data = 0; m->ta_last = 0;
    for (int i = 0; i < 8; i++) tick();
    m->rst = 0;
    while (!m->vm_ready) { m->wake = cyc > 15000; tick(); if (cyc > 400000) { printf("the video memory did not come up\n"); return 1; } }
    for (uint32_t p = 0; p < (1u << 21); p++) {
        uint32_t w = vram[4 * p] | vram[4 * p + 1] << 8 | vram[4 * p + 2] << 16 | (uint32_t)vram[4 * p + 3] << 24;
        R->frame_top__DOT__chip0__DOT__mem[p] = w >> 16; R->frame_top__DOT__chip1__DOT__mem[p] = w & 0xFFFF;
    }
    auto regw = [&](uint32_t off, uint32_t v) { m->reg_we = 1; m->reg_addr = off >> 2; m->reg_wdata = v; tick(); m->reg_we = 0; };
    for (size_t i = 0; i < nreg; i++) {
        uint32_t off = rg[2 * i], v = rg[2 * i + 1];
        if (off == 0x008 || off == 0x014 || off == 0x144 || off == 0x160 || off < 0x008) continue;
        regw(off, v);
    }
    for (int i = 0; i < 200; i++) tick();
    uint64_t t_ta0 = 0, t_ta1 = 0, t_taidle = 0;
    uint64_t hist[16][2] = {}; uint64_t nop = 0, nem = 0, nrun = 0, nwait = 0, nbeats = 0; uint64_t kr[16] = {}; uint64_t pth[8][2][2] = {}; uint64_t ntri = 0; uint64_t rq_w = 0, rq_g = 0, rq_idle_run = 0, rq_n = 0; FILE *wlog = nullptr; uint64_t tc[2][2][2] = {}; uint64_t trA = 0, trN = 0; uint64_t pgc[256] = {}; uint64_t nemit = 0, nbin = 0; bool hon = false; int prevm = 0; bool dohist = false;
    for (int i = 2; i < argc; i++) { if (!strncmp(argv[i], "+trace=", 7)) { sscanf(argv[i] + 7, "%llu,%llu", (unsigned long long *)&trA, (unsigned long long *)&trN); dohist = true; } if (!strcmp(argv[i], "+hist")) dohist = true; if (!strncmp(argv[i], "+wlog=", 6)) { wlog = fopen(argv[i] + 6, "w"); dohist = true; } }
    for (int pass = 0; pass < passes; pass++) {
        regw(0x144, 0x80000000u); for (int i = 0; i < 20; i++) tick();
        t_ta0 = cyc; size_t k = 0;
        while (k < nta) {
            m->ta_valid = 1; m->ta_area = ta[2 * k] >> 1; m->ta_last = ta[2 * k] & 1; m->ta_data = ta[2 * k + 1];
            half(0, (cyc & 1) ? 1 : 0); bool rdy = m->ta_ready;
            half(1, (cyc & 1) ? 0 : 1); cyc++; sample();
            if (dohist) { int ms = R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__mst; hist[ms][R->frame_top__DOT__u_gpu__DOT__tf_v ? 1 : 0]++; if (ms == 9 && prevm != 9) nemit++; 
              if (R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__chk_stop) { auto *T = R; int cull = (R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__i_cull == 2 && R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__d_neg_eff) || (R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__i_cull == 3 && !R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__d_neg_eff); (void)T;
                  int idx = (R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__dzero ? 1 : 0) | (cull ? 2 : 0) | (R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__kill_box ? 4 : 0) | (R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__bad_tri ? 8 : 0); kr[idx]++; }
              
              if (ms == 1 && prevm != 1) { pth[R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__c_pt][R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__p64][R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__is_sprite]++; }
              if (ms == 7 && prevm != 7) { ntri++; tc[R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__texon][(R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__tex >> 31) & 1][R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__g_gour]++; }
              { bool rq = R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__vm_req, rd = R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__vm_ready; if (rq && !rd) rq_w++; if (rq && rd) rq_g++; if (!rq) rq_n++; }
              if (wlog && R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__vm_req && R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__vm_ready) { auto *U = R; fprintf(wlog, "%llu %c %06x %d %d\n", (unsigned long long)(cyc - t_ta0), U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__vm_burst ? 'B' : 'S', (unsigned)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__vm_addr, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__vm_last, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__vm_be); }
              if (trN && cyc - t_ta0 >= trA && cyc - t_ta0 < trA + trN) { auto *U = R; printf("T %llu mst=%d bst=%d bcnt=%d tfv=%d rdy=%d run=%d rqv=%d pk=%d hi=%d wburst=%d fcnt=%d tar=%d wp=%d di=%d sdn=%d inok=%d dr=%d\n", (unsigned long long)(cyc - t_ta0), (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__mst, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__bst, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__bcnt, (int)U->frame_top__DOT__u_gpu__DOT__tf_v, (int)rdy, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__running, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__rq_v, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__pk_done, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__hi_pend, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__wburst, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__f_cnt, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__ta_ready, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__wp_ok, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__di_ok, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__seq_vdone, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__in_ok, (int)U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__drained); }
              if (R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__pg_start && ms != 9 && ms != 7) pgc[R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__pg_entry]++;
              nop += R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__op0; nem += R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__em0; nrun += R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__running; nwait += R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__is_wait; if (R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__beat) nbeats++; prevm = ms; }
            if (rdy) k++;
            if (cyc - t_ta0 > 400000000) { printf("TA stream did not finish\n"); break; }
        }
        m->ta_valid = 0; t_ta1 = cyc;
        int idle = 0; while (idle < 50) { tick(); if (!m->ta_empty || m->rend_busy) idle = 0; else idle++; }   // (ta_empty: nothing in the TA's input FIFO; the TA's own busy is not a port: wait for the pointers to settle)
        { uint32_t a = 0, b = 1; int stable = 0;
          auto rdr = [&](uint32_t off) { m->reg_re = 1; m->reg_addr = off >> 2; tick(); tick(); uint32_t v = m->reg_rdata; m->reg_re = 0; tick(); return v; };
          while (stable < 20) { uint32_t na = rdr(0x134), nb = rdr(0x138); if (na == a && nb == b) stable++; else stable = 0; a = na; b = nb; for (int i = 0; i < 20; i++) tick(); } }
        t_taidle = cyc;
    }
    if (!outta.empty()) dump(outta);
    regw(0x014, 1); uint64_t t_r0 = cyc;
    while (!m->irq_render_done && cyc - t_r0 < rlim) tick();
    uint64_t t_r1 = cyc; if (!m->irq_render_done) printf("the render did not end in %llu clocks\n", (unsigned long long)rlim);
    for (int i = 0; i < 2000; i++) tick();
    if (vclk) { vsample = true; for (uint64_t i = 0; i < vclk; i++) tick(); }
    if (!out.empty()) dump(out);
    if (dohist) { static const char *nm[] = {"IN","GO","OPEN0","OPEN1","OPEN2","PROG","PWAIT","TRI","TWAIT","EMIT","EWAIT","BIN","NEXT","CLOSE","14","15"};
        for (int i = 0; i < 14; i++) printf("HIST %-6s fifo_empty %9llu fifo_has %9llu\n", nm[i], (unsigned long long)hist[i][0], (unsigned long long)hist[i][1]);
        for (int i = 0; i < 16; i++) if (kr[i]) printf("KILL dzero=%d cull=%d box=%d bad=%d : %llu\n", i & 1, (i >> 1) & 1, (i >> 2) & 1, (i >> 3) & 1, (unsigned long long)kr[i]);
        for (int a = 0; a < 8; a++) for (int b = 0; b < 2; b++) for (int c = 0; c < 2; c++) if (pth[a][b][c]) printf("PARAM type=%d p64=%d sprite=%d : %llu\n", a, b, c, (unsigned long long)pth[a][b][c]);
        for (int a=0;a<2;a++) for (int b=0;b<2;b++) for (int c=0;c<2;c++) if (tc[a][b][c]) printf("TRIKIND texon=%d mip=%d gouraud=%d : %llu\n", a,b,c,(unsigned long long)tc[a][b][c]);
        for (int i = 0; i < 256; i++) if (pgc[i]) printf("PGSTART entry %d : %llu\n", i, (unsigned long long)pgc[i]);
        printf("HIST tris %llu\n", (unsigned long long)ntri);
        printf("VMREQ waiting %llu granted %llu none %llu\n", (unsigned long long)rq_w, (unsigned long long)rq_g, (unsigned long long)rq_n);
        printf("HIST emits %llu ops %llu embeats %llu running %llu waitslots %llu beats %llu\n", (unsigned long long)nemit, (unsigned long long)nop, (unsigned long long)nem, (unsigned long long)nrun, (unsigned long long)nwait, (unsigned long long)nbeats); }
    printf("RESULT ta=%llu ta_idle=%llu render=%llu late=%llu vhash=%016llx vpix=%llu\n", (unsigned long long)(t_ta1 - t_ta0), (unsigned long long)(t_taidle - t_ta1), (unsigned long long)(t_r1 - t_r0),
           (unsigned long long)nuf, (unsigned long long)vh, (unsigned long long)npix);
    m->final(); delete m;
    return 0;
}
