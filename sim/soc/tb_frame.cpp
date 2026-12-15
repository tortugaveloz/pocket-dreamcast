// tb_frame.cpp : one captured picture (tb_snap +cap=: <prefix>.vram the video memory at STARTRENDER, .regs the PowerVR registers, .ta the TA stream the game sent
// for it) replayed on the GPU alone with the Pocket's video-memory timing (frame_top.sv: gpu_top, the video-memory arbiter, dc_vmem, two timed PSRAM models): the registers,
// TA_LIST_INIT, the TA stream, then STARTRENDER; the clocks of each phase and of the render's stages are printed.
//   Vframe_top <prefix> [+mode=3 (1 TA, 2 render, 3 both)] [+png=<out.vram>]
#include "Vframe_top.h"
#include "verilated.h"
#include "Vframe_top___024root.h"
#include <cstdio>
#include <cstring>
#include <map>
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
    std::string pre = argv[1], png; int mode = 3;
    for (int i = 2; i < argc; i++) { if (!strncmp(argv[i], "+mode=", 6)) mode = atoi(argv[i] + 6); else if (!strncmp(argv[i], "+png=", 5)) png = argv[i] + 5; }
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
    auto tick = [&]() { half(0, (cyc & 1) ? 1 : 0); half(1, (cyc & 1) ? 0 : 1); cyc++; };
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
    printf("%zu registers written, %zu TA beats, mode %d\n", nreg, nta, mode);
    uint64_t gs[8] = {0}, vc[8] = {0}, ic[8] = {0}, nc[8] = {0}, nuf = 0, fc[8] = {0};
    auto observe = [&]() {
        bool busy = m->rend_busy; if (m->vid_uf) nuf++;
        if (busy && R->frame_top__DOT__u_gpu__DOT__u_isp__DOT__in_valid && R->frame_top__DOT__u_gpu__DOT__u_isp__DOT__in_ready) { int op = R->frame_top__DOT__u_gpu__DOT__u_isp__DOT__in_op;
            if (op == 0) nc[0]++; else if (op == 2) nc[1]++; else if (op == 3) nc[2]++; else if (op == 1) { if (R->frame_top__DOT__u_gpu__DOT__u_isp__DOT__in_trans) nc[3]++; else if (R->frame_top__DOT__u_gpu__DOT__u_isp__DOT__in_pt) nc[4]++; else nc[5]++; } }
        if (busy) { auto *F = R; bool pm = F->frame_top__DOT__u_gpu__DOT__u_front__DOT__v1 && !F->frame_top__DOT__u_gpu__DOT__u_front__DOT__bg1 && !F->frame_top__DOT__u_gpu__DOT__u_front__DOT__hit1;
                    bool tb = F->frame_top__DOT__u_gpu__DOT__u_front__DOT__u_tc__DOT__busy; int fs = F->frame_top__DOT__u_gpu__DOT__u_front__DOT__u_tc__DOT__fs;
                    if (pm) fc[0]++; if (tb) fc[1]++; if (pm && tb) fc[2]++; if (fs == 1 || fs == 2) fc[3]++; if (fs == 3 || fs == 4) fc[4]++; if (!F->frame_top__DOT__u_gpu__DOT__fe_idle && !pm && !tb) fc[5]++; }
        if (busy) { if (R->frame_top__DOT__u_gpu__DOT__w_busy) gs[0]++; if (!R->frame_top__DOT__u_gpu__DOT__isp_idle) gs[1]++; if (!R->frame_top__DOT__u_gpu__DOT__fe_idle) gs[2]++; if (!R->frame_top__DOT__u_gpu__DOT__tsp_idle) gs[3]++; if (R->frame_top__DOT__u_gpu__DOT__wb_busy[0] || R->frame_top__DOT__u_gpu__DOT__wb_busy[1]) gs[4]++;
                    { bool ispb = !R->frame_top__DOT__u_gpu__DOT__isp_idle; bool tspb = !R->frame_top__DOT__u_gpu__DOT__fe_idle || !R->frame_top__DOT__u_gpu__DOT__tsp_idle || R->frame_top__DOT__u_gpu__DOT__fe_v;
                      bool wbb = R->frame_top__DOT__u_gpu__DOT__wb_busy[0] || R->frame_top__DOT__u_gpu__DOT__wb_busy[1];
                      if (ispb) ic[0]++; else if (R->frame_top__DOT__u_gpu__DOT__rd_own == 2 || R->frame_top__DOT__u_gpu__DOT__w_vm_req) ic[1]++; else if (R->frame_top__DOT__u_gpu__DOT__cmd_v) ic[2]++; else if (tspb) ic[3]++; else if (wbb) ic[4]++; else ic[5]++; }
                    if (R->frame_top__DOT__u_gpu__DOT__rd_own == 1) gs[5]++; else if (R->frame_top__DOT__u_gpu__DOT__rd_own == 2) gs[6]++; else if (R->frame_top__DOT__u_gpu__DOT__rd_own == 3) gs[7]++; }
    };
    uint64_t t_ta0 = 0, t_ta1 = 0, t_taidle = 0, t_r0 = 0, t_r1 = 0, ta_stall = 0;
    uint64_t tsh[16] = {0}, ntri = 0, nrec = 0, nlimk = 0, nnb = 0, nsoft = 0, hist[8] = {0}, lstc[8] = {0}; static uint64_t edh[64][8];  int pst = 0, pbst = 0;
    auto tacnt = [&]() { int st = R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__mst; int bs = R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__bst;
        tsh[st & 15]++; if (st == 7 && pst != 7) ntri++;
        if (st == 9 && pst != 9) { nrec++; auto *U = R; int w = U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__px1 - U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__px0 + 1, h = U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__py1 - U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__py0 + 1; int a = w * h; hist[a <= 1 ? 0 : a <= 2 ? 1 : a <= 4 ? 2 : a <= 8 ? 3 : a <= 16 ? 4 : a <= 64 ? 5 : a <= 256 ? 6 : 7]++; lstc[U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__list & 7]++; { int e = (int)(((int)(U->frame_top__DOT__u_gpu__DOT__u_ta__DOT__ed) & 0x1ff) << 23) >> 23; int ei = e + 32; if (ei < 0) ei = 0; if (ei > 63) ei = 63; edh[ei][a <= 1 ? 0 : a <= 2 ? 1 : a <= 4 ? 2 : a <= 8 ? 3 : a <= 16 ? 4 : a <= 64 ? 5 : a <= 256 ? 6 : 7]++; } }
        if (st == 8 && R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__pg_done && R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__pg_abort && (R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__itp >= R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__lim_i)) nlimk++;
        if (st == 11 && bs == 4 && pbst != 4 && !R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__nb_ok && R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__cl == 1) nnb++;
        pst = st; pbst = bs; };
    if (mode & 1) {
        int npass = getenv("PASSES") ? atoi(getenv("PASSES")) : 1; 
        for (int pass = 0; pass < npass; pass++) {
        ntri = nrec = nlimk = nnb = 0; memset(hist, 0, sizeof hist); memset(lstc, 0, sizeof lstc); nsoft = 0; ta_stall = 0;
        regw(0x144, 0x80000000u); for (int i = 0; i < 20; i++) tick();
        printf("pass %d\n", pass);
        t_ta0 = cyc; size_t k = 0;
        while (k < nta) {
            m->ta_valid = 1; m->ta_area = ta[2 * k] >> 1; m->ta_last = ta[2 * k] & 1; m->ta_data = ta[2 * k + 1];
            half(0, (cyc & 1) ? 1 : 0); bool rdy = m->ta_ready;
            half(1, (cyc & 1) ? 0 : 1); cyc++;
            if (rdy) k++; else ta_stall++;
            tacnt();
            if (cyc - t_ta0 > 400000000) { printf("TA stream did not finish\n"); break; }
        }
        m->ta_valid = 0; t_ta1 = cyc;
        int idle = 0; while (idle < 50) { tick(); tacnt(); if (R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__busy || !R->frame_top__DOT__u_gpu__DOT__u_ta__DOT__drained) idle = 0; else idle++; }
        t_taidle = cyc - 50;
        { auto rdr = [&](uint32_t off) { m->reg_re = 1; m->reg_addr = off >> 2; tick(); tick(); uint32_t v = m->reg_rdata; m->reg_re = 0; tick(); return v; };
          uint32_t nopb = rdr(0x134), itpc = rdr(0x138);
          printf("TA pointers after the stream: TA_NEXT_OPB %06x TA_ITP_CURRENT %06x\n", nopb, itpc);
          uint32_t isb = 0, isl = 0, oll = 0, opi = 0, olb = 0; for (size_t i = 0; i < nreg; i++) { uint32_t o = rg[2*i], v = rg[2*i+1]; if (o == 0x124) olb = v; if (o == 0x12c) oll = v; if (o == 0x130) isl = v; if (o == 0x128) isb = v; if (o == 0x164) opi = v; }
          printf("CNT regs ISP_LIMIT %06x OL_LIMIT %06x NEXT_OPB_INIT %06x OL_BASE %06x ISP_BASE %06x\n", isl, oll, opi, olb, isb);
          printf("CNT triangles %llu records %llu limit_killed %llu nb_fail %llu\n", (unsigned long long)ntri, (unsigned long long)nrec, (unsigned long long)nlimk, (unsigned long long)nnb);
          printf("CNT pixel-box area of the records: 1:%llu 2:%llu 3-4:%llu 5-8:%llu 9-16:%llu 17-64:%llu 65-256:%llu >256:%llu\n", (unsigned long long)hist[0], (unsigned long long)hist[1], (unsigned long long)hist[2], (unsigned long long)hist[3], (unsigned long long)hist[4], (unsigned long long)hist[5], (unsigned long long)hist[6], (unsigned long long)hist[7]);
          if (getenv("EDH")) for (int i = 0; i < 64; i++) { uint64_t t = 0; for (int j = 0; j < 8; j++) t += edh[i][j]; if (t) { printf("ED %d:", i - 32); for (int j = 0; j < 8; j++) printf(" %llu", (unsigned long long)edh[i][j]); printf("\n"); } }
          printf("CNT records by list: opaque %llu opaque-mod %llu translucent %llu trans-mod %llu punch-through %llu\n", (unsigned long long)lstc[0], (unsigned long long)lstc[1], (unsigned long long)lstc[2], (unsigned long long)lstc[3], (unsigned long long)lstc[4]); }
        printf("TA: %zu beats in %llu clocks (the last accepted after %llu), idle %llu clocks after it; %.1f clocks a 32-byte parameter\n", nta, (unsigned long long)(t_ta1 - t_ta0), (unsigned long long)(t_ta1 - t_ta0), (unsigned long long)(t_taidle - t_ta1), (double)(t_taidle - t_ta0) / (nta / 4.0));
        }
    }
    if (mode & 1) { const char *nm[14] = {"IN","GO","OPEN0","OPEN1","OPEN2","PROG","PWAIT","TRI","TWAIT","EMIT","EWAIT","BIN","NEXT","CLOSE"};
        printf("TA states (%llu triangles):", (unsigned long long)ntri); for (int i = 0; i < 14; i++) printf(" %s %llu", nm[i], (unsigned long long)tsh[i]); printf("\n"); }
    if (mode & 2) {
        regw(0x014, 1); t_r0 = cyc;
        { uint64_t rlim = getenv("RLIM") ? strtoull(getenv("RLIM"), 0, 10) : 400000000ull;      // RLIM=<clocks>: give up on the render after that many
          static uint64_t dumpt = getenv("DUMPT") ? strtoull(getenv("DUMPT"), 0, 10) : 0; static uint32_t dsof = getenv("DSOF") ? strtoul(getenv("DSOF"), 0, 16) : 0x600000; int dn = 0;
          while (!m->irq_render_done && cyc - t_r0 < rlim) { tick(); observe();
              if (dumpt && (cyc - t_r0) % dumpt == 0) {            // DUMPT=<clocks> DSOF=<hex address>: the frame buffer's 240 rows of 640 bytes every so many clocks of the render (the tile order)
                  char fn[300]; snprintf(fn, sizeof fn, "%s.t%04d", getenv("DUMPP") ? getenv("DUMPP") : "/tmp/fbdump", dn++); FILE *o = fopen(fn, "wb");
                  for (int y = 0; y < 240; y++) for (int x = 0; x < 320; x++) { uint32_t p = (dsof + y * 1280 + x * 2) >> 2; uint32_t w = (uint32_t)R->frame_top__DOT__chip0__DOT__mem[p] << 16 | R->frame_top__DOT__chip1__DOT__mem[p]; uint16_t v = (x & 1) ? w >> 16 : w & 0xFFFF; fwrite(&v, 2, 1, o); }
                  fclose(o); } }
          if (!m->irq_render_done) printf("the render did not end in %llu clocks\n", (unsigned long long)rlim); }
        t_r1 = cyc;
        printf("video read-out: %llu late pixels (vid_uf pulses) up to the end of the render\n", (unsigned long long)nuf);
        printf("ISP busy %llu; ISP idle: walker reading %llu, command waiting %llu, TSP busy %llu, write-back only %llu, nothing %llu\n", (unsigned long long)ic[0], (unsigned long long)ic[1], (unsigned long long)ic[2], (unsigned long long)ic[3], (unsigned long long)ic[4], (unsigned long long)ic[5]);
        printf("ISP commands: %llu tiles, %llu triangle-tile pairs, %llu ENDs, passes: %llu translucent, %llu punch-through, %llu opaque\n", (unsigned long long)nc[0], (unsigned long long)nc[1], (unsigned long long)nc[2], (unsigned long long)nc[3], (unsigned long long)nc[4], (unsigned long long)nc[5]);
        printf("render: %llu clocks (%.1f ms): walker %llu ISP %llu TSP front %llu TSP %llu write-back %llu; read channel owned by front end %llu walker %llu read-out %llu\n", (unsigned long long)(t_r1 - t_r0), (t_r1 - t_r0) / 1e5,
               (unsigned long long)gs[0], (unsigned long long)gs[1], (unsigned long long)gs[2], (unsigned long long)gs[3], (unsigned long long)gs[4], (unsigned long long)gs[5], (unsigned long long)gs[6], (unsigned long long)gs[7]);
        printf("TSP front: parameter miss held %llu, texel fill busy %llu (both %llu; lines %llu, code book %llu), busy with neither %llu\n", (unsigned long long)fc[0], (unsigned long long)fc[1], (unsigned long long)fc[2], (unsigned long long)fc[3], (unsigned long long)fc[4], (unsigned long long)fc[5]);
        for (int i = 0; i < 2000; i++) tick();
    }
    if (!png.empty()) {
        std::vector<uint8_t> out(8 << 20);
        for (uint32_t p = 0; p < (1u << 21); p++) { uint32_t w = (uint32_t)R->frame_top__DOT__chip0__DOT__mem[p] << 16 | R->frame_top__DOT__chip1__DOT__mem[p]; out[4 * p] = w; out[4 * p + 1] = w >> 8; out[4 * p + 2] = w >> 16; out[4 * p + 3] = w >> 24; }
        FILE *o = fopen(png.c_str(), "wb"); fwrite(out.data(), 1, out.size(), o); fclose(o);
    }
    printf("== TA %llu + %llu clocks, render %llu clocks\n", (unsigned long long)(t_ta1 - t_ta0), (unsigned long long)(t_taidle - t_ta1), (unsigned long long)(t_r1 - t_r0));
    m->final(); delete m;
    return 0;
}
