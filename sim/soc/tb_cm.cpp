// tb_cm.cpp : a program in main RAM (0x8C010000) on dc_sys (SDRAM controller + chip model), the CPU's memory-side signals logged
// every clock for docs/cpu-perf.md: retirements and PCs, the miss/hold flags, the read channel, the write channel, the write buffer
// fill, the SDRAM command. Video memory and the disc are idle.
//   Vdc_sys <prog.bin> [+cycles=N] [+log=file] [+aux=file]    (aux: a file written into main RAM at 0x0C100000 .. for the program's data)
#include "Vdc_sys.h"
#include "verilated.h"
#include "Vdc_sys___024root.h"
#include "Vdc_sys_dc_sys.h"
#include "Vdc_sys_dc_top__pi1.h"
#include "sdram_chip.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
struct Rec { uint32_t pc; uint32_t f; };
int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    std::string img, logf; uint64_t maxcyc = 2000000;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a.rfind("+cycles=", 0) == 0) maxcyc = strtoull(a.c_str() + 8, 0, 10);
        else if (a.rfind("+log=", 0) == 0) logf = a.substr(5);
        else if (a[0] != '+') img = a;
    }
    FILE *f = fopen(img.c_str(), "rb"); if (!f) { perror(img.c_str()); return 2; }
    std::vector<uint8_t> prog(1 << 20, 0); size_t n = fread(prog.data(), 1, prog.size(), f); fclose(f);
    Vdc_sys *m = new Vdc_sys; SdramChip chip;
    // boot ROM stub (tb_soc's): CCR = 0x909 (OCE, OCI, ICE, ICI), jump to 0x8C010000
    {
        uint16_t stub[0x18] = {0};
        stub[0] = 0xD107; stub[1] = 0xD008; stub[2] = 0x2102;
        for (int i = 3; i < 8; i++) stub[i] = 0x0009;
        stub[8] = 0xD005; stub[9] = 0x402B; stub[10] = 0x0009;
        uint8_t rom[0x30] = {0}; memcpy(rom, stub, sizeof stub);
        uint32_t lit[3] = {0xFF00001C, 0x00000909, 0x8C010000}; memcpy(rom + 0x20, lit, 12);
        for (uint32_t a = 0; a < 0x2C; a++) chip.wr8_aux(a, rom[a]);
        for (uint32_t a = 0; a < (128u << 10); a++) chip.wr8_aux(0x200000 + a, 0xFF);
    }
    for (size_t a = 0; a < n; a++) chip.wr8_main(0x10000 + a, prog[a]);
    m->rst_n = 0; m->man_rst_n = 1; m->nmi_in = 0; m->run = 1; m->ld_req = 0; m->ld_main = 0; m->ld_addr = 0; m->ld_data = 0; m->ld_be = 0;
    m->vram_rd_ready = 0; m->vram_rd_valid = 0; m->vram_wr_ready = 1; m->pad_dq_i = 0;
    m->disc_present = 0; m->disc_done = 0; m->cd_l = 0; m->cd_r = 0; m->rtc_set = 0; m->rtc_val = 0; m->pad_btn = 0; m->pad_lt = 0; m->pad_rt = 0;
    m->pad_jx = 0x80; m->pad_jy = 0x80; m->pad_j2x = 0x80; m->pad_j2y = 0x80;
    for (int i = 0; i < 8; i++) { m->clk = 0; m->eval(); m->clk = 1; m->eval(); }
    m->rst_n = 1;
    auto *R = m->rootp->dc_sys->u_top;
    std::vector<Rec> log; log.reserve(maxcyc);
    long chip_err = 0; uint64_t cyc0 = 0; bool started = false; long retired = 0;
    for (uint64_t cyc = 0; cyc < maxcyc; cyc++) {
        uint16_t dq = 0;
        chip.step((long)cyc, m->pad_cke, m->pad_ras_n, m->pad_cas_n, m->pad_we_n, m->pad_ba, m->pad_a, m->pad_dqm, m->pad_dq_oe, m->pad_dq_o, dq,
                  [&](const char *e) { if (chip_err++ < 5) printf("cyc %llu: SDRAM chip: %s\n", (unsigned long long)cyc, e); });
        m->pad_dq_i = dq;
        m->clk = 0; m->eval(); m->clk = 1; m->eval();
        if (m->sleeping) break;
        Rec r; r.pc = m->dbg_pc;
        uint32_t fl = 0;
        fl |= (m->ret_n & 3);
        #define SIG(bit, expr) if (expr) fl |= 1u << (bit)
        SIG(2, R->u_cpu__DOT__replay_hold);
        SIG(3, R->u_cpu__DOT__dr_miss);
        SIG(4, R->u_cpu__DOT__d_rd_req);
        SIG(5, R->u_cpu__DOT__i_rd_req);
        SIG(6, R->u_cpu__DOT__rd_ready);
        SIG(7, R->u_cpu__DOT__rd_valid);
        SIG(8, R->u_cpu__DOT__rd_last);
        SIG(9, R->u_cpu__DOT__wr_req);
        SIG(10, R->u_cpu__DOT__wr_ready);
        SIG(11, R->u_cpu__DOT__dw_full);
        fl |= (uint32_t)(R->u_cpu__DOT__dc__DOT__wf_n & 15) << 12;
        fl |= (uint32_t)((m->pad_ras_n << 2 | m->pad_cas_n << 1 | m->pad_we_n) & 7) << 16;
        SIG(19, R->ram_rd_req);
        SIG(20, R->ram_rd_ready);
        SIG(21, R->ram_wr_req);
        SIG(22, R->ram_wr_ready);
        r.f = fl; log.push_back(r);
        if (m->ret_n) retired += m->ret_n;
        if (m->exit_v) { printf("exit register: %08x at cycle %llu\n", m->exit_code, (unsigned long long)cyc); break; }
    }
    printf("== %zu cycles logged, %ld instructions retired, SDRAM chip errors %ld\n", log.size(), retired, chip_err);
    if (!logf.empty()) { FILE *o = fopen(logf.c_str(), "wb"); fwrite(log.data(), sizeof(Rec), log.size(), o); fclose(o); }
    return 0;
}
