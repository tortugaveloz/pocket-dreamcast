// tb_cdsys.cpp : CD-DA through the whole console (docs/cdda.md). A program (tests/soc/cdda.S) in main RAM on dc_sys (SDRAM controller + chip model) with the macro CDDA:
// it sets the sound block's volumes and sends CD_PLAY to the GD-ROM unit; the testbench is the disc supply (the ring filled on disc_req, raw sector f byte i =
// (f * 131 + i * 7 + (i >> 8) * 13 + (i >> 4) * 5) & 255) and records what the sound block puts out (aud_l, aud_r, a pair every aud_valid).
// The left CD input goes to the left output and the right one to the right, at full level, so the output pairs must be the disc's samples (the sector's bytes 4k..4k+3: left,
// right, 16 bits little-endian) of the range FAD 2000 .. 2005 in order, 588 a sector, from the first non-zero pair on, with nothing before and zeros after.
//   Vdc_sys <prog.bin> [+cycles=N] [+lat=N]   (N: the disc service's wait in clocks)
// With +disc=<file> the supply is the Pocket's: the sectors of a real file (raw 2352-byte audio, little-endian, as Redump has it; sector +dsec=N of the file is FAD 2000, the
// first one played) reach the ring through the loader port as dc_loader sends them: one 32-bit word of the bridge a beat ({w, w}, the byte enables of its half), the file's
// bytes in order in each word (core_top: bridge_endian_little = 1), one word every +pace=N clocks (default 11: the bridge's 74.25 MHz against 100 MHz with its gaps);
// the answer comes when the last word was taken. The expected samples are then the file's own (+swap=1 expects them byte-swapped: what a big-endian file gives).
#include "Vdc_sys.h"
#include "verilated.h"
#include "sdram_chip.h"
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <cstdlib>
static uint8_t raw(uint32_t f, uint32_t i) { return (uint8_t)(f * 131 + i * 7 + (i >> 8) * 13 + (i >> 4) * 5); }
int main(int argc, char **argv)
{
    Verilated::commandArgs(argc, argv);
    std::string img, discf; uint64_t maxcyc = 40000000; uint64_t lat = 300; long dsec = 0; int pace = 11; int swp = 0;
    for (int i = 1; i < argc; i++) {
        std::string a = argv[i];
        if (a.rfind("+cycles=", 0) == 0) maxcyc = strtoull(a.c_str() + 8, 0, 10);
        else if (a.rfind("+lat=", 0) == 0) lat = strtoull(a.c_str() + 5, 0, 10);
        else if (a.rfind("+disc=", 0) == 0) discf = a.substr(6);
        else if (a.rfind("+dsec=", 0) == 0) dsec = atol(a.c_str() + 6);
        else if (a.rfind("+pace=", 0) == 0) pace = atoi(a.c_str() + 6);
        else if (a.rfind("+swap=", 0) == 0) swp = atoi(a.c_str() + 6);
        else if (a[0] != '+') img = a;
    }
    FILE *f = fopen(img.c_str(), "rb"); if (!f) { perror(img.c_str()); return 2; }
    std::vector<uint8_t> prog(1 << 20, 0); size_t n = fread(prog.data(), 1, prog.size(), f); fclose(f);
    Vdc_sys *m = new Vdc_sys; SdramChip chip;
    {   // boot ROM stub (tb_soc's): CCR = 0x909, jump to 0x8C010000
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
    // the disc's information block (aux 0x7FF000): the TOCs, the type (GD-ROM), the number of TOCs and sessions
    for (uint32_t i = 0; i < 408; i++) { chip.wr8_aux(0x7FF000 + i, (i * 3 + 1) & 255); chip.wr8_aux(0x7FF200 + i, (i * 5 + 2) & 255); }
    chip.wr8_aux(0x7FF400, 0x80); chip.wr8_aux(0x7FF401, 2); chip.wr8_aux(0x7FF402, 2);
    m->rst_n = 0; m->man_rst_n = 1; m->nmi_in = 0; m->run = 1; m->ld_req = 0; m->ld_main = 0; m->ld_addr = 0; m->ld_data = 0; m->ld_be = 0;
    m->vram_rd_ready = 0; m->vram_rd_valid = 0; m->vram_wr_ready = 1; m->pad_dq_i = 0;
    m->disc_present = 1; m->disc_done = 0; m->cd_l = 0; m->cd_r = 0; m->rtc_set = 0; m->rtc_val = 0; m->pad_btn = 0; m->pad_lt = 0; m->pad_rt = 0;
    m->pad_jx = 0x80; m->pad_jy = 0x80; m->pad_j2x = 0x80; m->pad_j2y = 0x80;
    for (int i = 0; i < 8; i++) { m->clk = 0; m->eval(); m->clk = 1; m->eval(); }
    m->rst_n = 1;
    std::vector<std::pair<int16_t, int16_t>> out;
    FILE *df = discf.empty() ? nullptr : fopen(discf.c_str(), "rb");
    if (!discf.empty() && !df) { perror(discf.c_str()); return 2; }
    std::vector<uint32_t> qw; std::vector<uint32_t> qa; size_t qi = 0; int qgap = 0; bool qacc = false, qdone = false;      // the loader's words (byte address, word)
    long qwords = 0;
    long chip_err = 0; uint64_t disc_due = 0; uint32_t disc_f = 0, disc_c = 0; long nreq = 0; bool done = false; uint32_t code = 0; uint64_t cyc;
    for (cyc = 0; cyc < maxcyc; cyc++) {
        uint16_t dq = 0;
        chip.step((long)cyc, m->pad_cke, m->pad_ras_n, m->pad_cas_n, m->pad_we_n, m->pad_ba, m->pad_a, m->pad_dqm, m->pad_dq_oe, m->pad_dq_o, dq,
                  [&](const char *e) { if (chip_err++ < 5) printf("cyc %llu: SDRAM chip: %s\n", (unsigned long long)cyc, e); });
        m->pad_dq_i = dq;
        if (m->disc_req) { disc_f = m->disc_fad; disc_c = m->disc_cnt; disc_due = cyc + lat; nreq++; }
        if (df && m->disc_req) {                           // the bridge's words of the chunk, queued
            disc_due = 0; qw.clear(); qa.clear(); qi = 0; qdone = false;
            for (uint32_t s = 0; s < disc_c; s++) {
                long fs = dsec + (long)(disc_f + s) - 2000; uint8_t buf[2352] = {0};
                if (fs >= 0 && fseek(df, fs * 2352, SEEK_SET) == 0) { size_t r = fread(buf, 1, 2352, df); (void)r; }
                for (uint32_t i = 0; i < 2352; i += 4) { qa.push_back(0x800000 + ((disc_f + s) & 1023) * 2352 + i); qw.push_back(buf[i] | buf[i + 1] << 8 | buf[i + 2] << 16 | (uint32_t)buf[i + 3] << 24); }
            }
        }
        if (df) {
            if (qacc) { m->ld_req = 0; qi++; qacc = false; qgap = pace - 1; if (qi == qw.size() && !qw.empty()) qdone = true; }
            if (qgap > 0) qgap--;
            if (qi < qw.size() && !m->ld_req && qgap == 0) { m->ld_req = 1; m->ld_main = 0; m->ld_addr = qa[qi] >> 3; m->ld_data = ((uint64_t)qw[qi] << 32) | qw[qi]; m->ld_be = (qa[qi] & 4) ? 0xF0 : 0x0F; qwords++; }
            m->disc_done = qdone; if (qdone) { qdone = false; qw.clear(); qi = 0; }
        } else
        m->disc_done = disc_due && cyc == disc_due;
        if (m->disc_done && !df) {
            for (uint32_t s = 0; s < disc_c; s++) for (uint32_t i = 0; i < 2352; i++) chip.wr8_aux(0x800000 + ((disc_f + s) & 1023) * 2352 + i, raw(disc_f + s, i));
            disc_due = 0;
        }
        m->clk = 0; m->eval();
        if (df && m->ld_req && m->ld_ready) qacc = true;
        m->clk = 1; m->eval();
        if (m->aud_valid) out.push_back({(int16_t)m->aud_l, (int16_t)m->aud_r});
        if (m->exit_v && !done) { done = true; code = m->exit_code; maxcyc = cyc + 30000; }      // (the last samples are still on their way out)
    }
    int errors = 0;
    if (!done) { printf("timeout\n"); errors++; }
    else if (code) { printf("program failed check %u\n", code); errors++; }
    if (chip_err) errors++;
    // the expected stream
    const uint32_t F0 = 2000, NS = 6; std::vector<std::pair<int16_t, int16_t>> want;
    for (uint32_t s = 0; s < NS; s++) for (uint32_t k = 0; k < 588; k++) {
        uint32_t f = F0 + s, i = 4 * k;
        if (df) {
            uint8_t b[4] = {0}; fseek(df, (dsec + s) * 2352L + i, SEEK_SET); size_t r = fread(b, 1, 4, df); (void)r;
            if (swp) { std::swap(b[0], b[1]); std::swap(b[2], b[3]); }
            want.push_back({(int16_t)(b[0] | b[1] << 8), (int16_t)(b[2] | b[3] << 8)});
            continue;
        }
        want.push_back({(int16_t)(raw(f, i) | raw(f, i + 1) << 8), (int16_t)(raw(f, i + 2) | raw(f, i + 3) << 8)});
    }
    size_t i0 = 0; while (i0 < out.size() && out[i0].first == 0 && out[i0].second == 0) i0++;
    long bad = 0, nz_after = 0;
    if (i0 + want.size() > out.size()) { printf("%zu samples out, the first non-zero at %zu: not enough for %zu\n", out.size(), i0, want.size()); errors++; }
    else {
        for (size_t k = 0; k < want.size(); k++) if (out[i0 + k] != want[k]) { if (bad < 6) printf("sample %zu (sector %zu, sample %zu): out %d %d, disc %d %d\n", k, k / 588, k % 588, out[i0 + k].first, out[i0 + k].second, want[k].first, want[k].second); bad++; }
        for (size_t k = i0 + want.size(); k < out.size(); k++) if (out[k].first || out[k].second) nz_after++;
    }
    if (bad) errors++;
    if (nz_after) { printf("%ld non-zero samples after the range\n", nz_after); errors++; }
    printf("cdda_sys: %llu cycles, %zu samples out (the first at %zu), %ld disc requests, %ld differences, exit %u: %s\n", (unsigned long long)cyc, out.size(), i0, nreq, bad, code, errors ? "FAIL" : "PASS");
    delete m;
    return errors ? 1 : 0;
}
