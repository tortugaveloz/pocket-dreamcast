// sdram_chip.h : a model of the Pocket's SDR SDRAM (AS4C32M16: 4 banks x 8192 rows x 1024 columns x 16 bits) for the
// benches of dc_sdram: CL 3, burst length 1, the datasheet's times checked in clocks of 10 ns, DQ contention, the
// refresh interval, the mode register. step() is called once a clock with the pads as the controller drives them in
// that clock; it returns what the chip puts on DQ in the same clock (rubbish when nobody drives).
#pragma once
#include <cstdint>
#include <cstdio>
#include <vector>

struct SdramChip {
    std::vector<uint16_t> mem = std::vector<uint16_t>(1u << 25, 0);
    int rows[4] = {}; bool opened[4] = {};
    long t_act[4], t_pre[4], t_wr[4], t_ref = -1000, t_actany = -1000, t_mrs = -1000, t_lastref = 0;
    bool mode_set = false;
    uint16_t rd_v[16]; long rd_c[16]; int rd_b[16];
    long n_act = 0, n_pre = 0, n_rd = 0, n_wr = 0, n_ref = 0, errors = 0;
    SdramChip() { for (int i = 0; i < 16; i++) rd_c[i] = -1; for (int b = 0; b < 4; b++) t_act[b] = t_pre[b] = t_wr[b] = -1000; }
    static uint32_t key(int ba, int row, int col) { return (uint32_t)ba << 23 | (uint32_t)row << 10 | (col & 0x3ff); }
    // the controller's map of the spaces to chip keys, written again from the header comment of dc_sdram.sv
    static uint32_t k_snd(uint32_t h) { return key(3, h >> 10, h & 0x3ff); }                       // sound RAM halfword
    static uint32_t k_main(uint32_t byte) { return key((byte >> 11) & 1, byte >> 12, (byte >> 1) & 0x3ff); }
    static uint32_t k_aux(uint32_t byte) { return key(2, byte >> 11, (byte >> 1) & 0x3ff); }
    uint8_t  rd8_main(uint32_t a) const { uint16_t w = mem[k_main(a & ~1u)]; return (a & 1) ? w >> 8 : w & 0xff; }
    void     wr8_main(uint32_t a, uint8_t v) { uint16_t &w = mem[k_main(a & ~1u)]; w = (a & 1) ? (w & 0xff) | v << 8 : (w & 0xff00) | v; }
    uint8_t  rd8_aux(uint32_t a) const { uint16_t w = mem[k_aux(a & ~1u)]; return (a & 1) ? w >> 8 : w & 0xff; }
    void     wr8_aux(uint32_t a, uint8_t v) { uint16_t &w = mem[k_aux(a & ~1u)]; w = (a & 1) ? (w & 0xff) | v << 8 : (w & 0xff00) | v; }

    template <class F> void step(long cyc, bool cke, int ras_n, int cas_n, int we_n, int ba, int a, int dqm, bool oe, uint16_t dq_o, uint16_t &dq_i, F err)
    {
        static const long N_RCD = 2, N_RP = 2, N_RAS = 5, N_RFC = 7, N_RRD = 2, N_WR = 3, N_MRD = 2;
        bool driving = false;
        for (int i = 0; i < 16; i++) if (rd_c[i] == cyc) { dq_i = rd_v[i]; driving = true; if (oe) { err("DQ contention"); errors++; } }
        if (!driving) dq_i = 0xDEAD ^ (uint16_t)cyc;
        if (!cke) return;
        int c = ras_n << 2 | cas_n << 1 | we_n;
        auto E = [&](const char *m) { err(m); errors++; };
        if (c != 7 && cyc - t_ref < N_RFC) E("command inside tRFC");
        if (c != 7 && c != 0 && c != 1 && c != 2 && !mode_set) E("command before the mode register");
        if (c != 7 && mode_set && cyc - t_mrs < N_MRD) E("command inside tMRD");
        switch (c) {
        case 3:
            if (opened[ba]) E("ACT to an open bank");
            if (cyc - t_pre[ba] < N_RP) E("tRP before ACT");
            if (cyc - t_actany < N_RRD) E("tRRD");
            if (cyc - t_act[ba] < N_RAS + N_RP) E("tRC");
            opened[ba] = true; rows[ba] = a; t_act[ba] = cyc; t_actany = cyc; n_act++; break;
        case 2:
            for (int b = 0; b < 4; b++) if ((a & 0x400) || b == ba) {
                if (opened[b] && cyc - t_act[b] < N_RAS) E("tRAS");
                if (opened[b] && cyc - t_wr[b] < N_WR) E("tWR");
                for (int i = 0; i < 16; i++) if (rd_c[i] >= cyc + 3 && rd_b[i] == b) E("PRECHARGE cuts a read short");
                opened[b] = false; t_pre[b] = cyc;
            }
            n_pre++; break;
        case 4: {
            if (!opened[ba]) E("WRITE to a closed bank");
            if (cyc - t_act[ba] < N_RCD) E("tRCD (write)");
            if (!oe) E("WRITE without DQ driven");
            uint32_t k = key(ba, rows[ba], a & 0x3ff);
            uint16_t v = mem[k];
            if (!(dqm & 1)) v = (v & 0xff00) | (dq_o & 0x00ff);
            if (!(dqm & 2)) v = (v & 0x00ff) | (dq_o & 0xff00);
            mem[k] = v; t_wr[ba] = cyc; n_wr++;
            break;
        }
        case 5: {
            if (!opened[ba]) E("READ from a closed bank");
            if (cyc - t_act[ba] < N_RCD) E("tRCD (read)");
            if (oe) E("READ while DQ driven");
            int s = (int)((cyc + 3) & 15);
            rd_c[s] = cyc + 3; rd_v[s] = mem[key(ba, rows[ba], a & 0x3ff)]; rd_b[s] = ba; n_rd++;
            break;
        }
        case 1:
            for (int b = 0; b < 4; b++) {
                if (opened[b]) E("REF with a bank open");
                if (cyc - t_pre[b] < N_RP) E("REF inside tRP");
            }
            if (mode_set && cyc - t_lastref > 800) E("refresh interval over 800 clocks");
            t_ref = cyc; t_lastref = cyc; n_ref++; break;
        case 0:
            for (int b = 0; b < 4; b++) if (opened[b]) E("MRS with a bank open");
            if (a != 0x030) E("mode register is not 0030 (CL 3, BL 1)");
            mode_set = true; t_mrs = cyc; break;
        default: break;
        }
        if (mode_set && n_ref > 0 && cyc - t_lastref > 800) { E("no refresh for 800 clocks"); t_lastref = cyc; }
    }
};
