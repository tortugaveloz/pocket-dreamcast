#include "Vaica_null.h"
#include "verilated.h"
#include <cstdio>
int main(int argc, char **argv) {
    Verilated::commandArgs(argc, argv);
    auto *m = new Vaica_null;
    auto tick = [&]() { m->clk = 0; m->eval(); m->clk = 1; m->eval(); };
    m->rst = 1; m->s_req = 0; m->s_we = 0; m->rtc_set = 0; m->ram_ack = 0; m->ram_rdata = 0; m->cd_l = 0; m->cd_r = 0;
    for (int i = 0; i < 4; i++) tick();
    m->rst = 0; tick();
    m->rtc_set = 1; m->rtc_val = 0x12345678; tick(); m->rtc_set = 0; tick();
    auto rd = [&](unsigned sel, unsigned addr) { m->s_sel = sel; m->s_addr = addr >> 2; m->s_we = 0; m->s_req = 1; for (int i = 0; i < 3; i++) tick(); unsigned v = m->s_rdata; unsigned ack = m->s_ack; m->s_req = 0; tick(); tick(); return std::make_pair(v, ack); };
    auto wr = [&](unsigned sel, unsigned addr, unsigned d) { m->s_sel = sel; m->s_addr = addr >> 2; m->s_we = 1; m->s_wdata = d; m->s_be = 0xF; m->s_req = 1; tick(); m->s_req = 0; m->s_we = 0; tick(); tick(); };
    int bad = 0;
    auto a = rd(1, 0), b = rd(1, 4), c = rd(1, 8);
    printf("RTC1 %04x (ack %u) RTC2 %04x (ack %u) EN %04x\n", a.first, a.second, b.first, b.second, c.first);
    if (a.first != 0x1234 || b.first != 0x5678 || c.first != 0) bad = 1;
    wr(1, 8, 1); wr(1, 0, 0xABCD); wr(1, 4, 0x4321);   // enabled: a write sets the clock (the high half clears the enable)
    a = rd(1, 0); b = rd(1, 4);
    printf("after the write: %04x %04x\n", a.first, b.first);
    if (a.first != 0xABCD) bad = 1;
    wr(1, 4, 0x9999);                                   // the enable is off now: ignored
    b = rd(1, 4); printf("low half after a disabled write: %04x\n", b.first);
    if (b.first == 0x9999) bad = 1;
    // a second passes after 100 M clocks
    unsigned before = (rd(1, 0).first << 16) | rd(1, 4).first;
    for (long i = 0; i < 100000000; i++) { m->clk = 0; m->eval(); m->clk = 1; m->eval(); }
    unsigned after = (rd(1, 0).first << 16) | rd(1, 4).first;
    printf("a second: %08x -> %08x\n", before, after);
    if (after != before + 1) bad = 1;
    printf(bad ? "FAIL\n" : "PASS\n");
    return bad;
}
