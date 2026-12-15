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
    for (int pass = 0; pass < passes; pass++) {
        regw(0x144, 0x80000000u); for (int i = 0; i < 20; i++) tick();
        t_ta0 = cyc; size_t k = 0;
        while (k < nta) {
            m->ta_valid = 1; m->ta_area = ta[2 * k] >> 1; m->ta_last = ta[2 * k] & 1; m->ta_data = ta[2 * k + 1];
            half(0, (cyc & 1) ? 1 : 0); bool rdy = m->ta_ready;
            half(1, (cyc & 1) ? 0 : 1); cyc++; sample();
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
    printf("RESULT ta=%llu ta_idle=%llu render=%llu late=%llu vhash=%016llx vpix=%llu\n", (unsigned long long)(t_ta1 - t_ta0), (unsigned long long)(t_taidle - t_ta1), (unsigned long long)(t_r1 - t_r0),
           (unsigned long long)nuf, (unsigned long long)vh, (unsigned long long)npix);
    m->final(); delete m;
    return 0;
}
