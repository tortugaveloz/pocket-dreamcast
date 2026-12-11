// iss_run : run the reference model with a firmware image and a card, with scripted keys, and show the LCD as text.
//   iss_run <bios.bin> <card.vmu|-> [--seconds S] [--press T:MASK:DUR]... [--dump T]... [--regs] [--out card.out]
// --rc HZ: the RC oscillator's frequency (default 600000, the data sheet's; the reference emulator libElysianVMU uses 879236).
// T and DUR are seconds of VMU time; MASK is the key byte (bit 0 up, 1 down, 2 left, 3 right, 4 A, 5 B, 6 MODE, 7 SLEEP) in hex.
#include "lc86_iss.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <cmath>
#include <algorithm>
struct Press { double t, dur; int mask; };
static void dump(Lc86& m, double t) {
  printf("---- t = %.2f s  pc=%04x ocr=%02x pcon=%02x ie=%02x ext=%s ----\n", t, m.pc, m.S(0x10E), m.S(0x107), m.S(0x108), m.ext_rom ? "ROM" : "flash");
  for (int y = 0; y < 32; y++) {
    std::string row;
    for (int x = 0; x < 48; x++) {
      int bank = y >> 4, line = y & 15;
      int addr = (line >> 1) * 16 + (line & 1) * 6 + (x >> 3);
      row += (m.xram[bank][addr] >> (7 - (x & 7)) & 1) ? '#' : '.';
    }
    printf("%s\n", row.c_str());
  }
  printf("icons: file %d game %d clock %d flash %d   display %s\n", m.xram[2][1] >> 6 & 1, m.xram[2][2] >> 4 & 1, m.xram[2][3] >> 2 & 1, m.xram[2][4] & 1,
         ((m.S(0x127) & 0x80) && (m.S(0x120) & 8)) ? "on" : "off");
}
int main(int argc, char** argv) {
  if (argc < 3) { fprintf(stderr, "usage: iss_run bios.bin card.vmu|- [--seconds S] [--press T:MASK:DUR] [--dump T] [--regs] [--out file]\n"); return 2; }
  Lc86* m = new Lc86;
  FILE* f = fopen(argv[1], "rb"); if (!f || fread(m->rom, 1, 65536, f) < 1) return 2; fclose(f);
  if (strcmp(argv[2], "-")) { f = fopen(argv[2], "rb"); if (!f || fread(m->flash, 1, 131072, f) < 1) return 2; fclose(f); }
  double secs = 5, rc = 600000.0; std::vector<Press> presses; std::vector<double> dumps; bool clockram = false, regs = false, pcs = false; const char* out = nullptr;
  for (int i = 3; i < argc; i++) {
    std::string a = argv[i];
    if (a == "--seconds") secs = atof(argv[++i]);
    else if (a == "--press") { Press p; int mk; sscanf(argv[++i], "%lf:%x:%lf", &p.t, &mk, &p.dur); p.mask = mk; presses.push_back(p); }
    else if (a == "--dump") dumps.push_back(atof(argv[++i]));
    else if (a == "--rc") rc = atof(argv[++i]);
    else if (a == "--rtc") { unsigned dt, tm; sscanf(argv[i + 1], "%x", &dt); sscanf(argv[i + 2], "%x", &tm); i += 2; m->inj_en = m->inj_ok = true; m->inj_date = dt; m->inj_time = tm; }
    else if (a == "--regs") regs = true;
    else if (a == "--clockram") clockram = true;
    else if (a == "--pcs") pcs = true;
    else if (a == "--out") out = argv[++i];
  }
  std::sort(dumps.begin(), dumps.end());
  double t = 0, qacc = 0; size_t nd = 0; static uint32_t pch[65536];
  while (t < secs) {
    uint8_t ocr = m->S(0x10E);
    double src = (ocr >> 4 & 3) == 0 ? rc : (ocr >> 4 & 3) == 2 ? 32768.0 : 6e6;
    double rate = src / (ocr & 0x80 ? 6 : 12);
    qacc += 32768.0 / rate; int qn = (int)qacc; qacc -= qn;
    uint8_t b = 0; for (auto& p : presses) if (t >= p.t && t < p.t + p.dur) b |= p.mask;
    m->btn = b;
    if (m->wait == 0) pch[m->pc]++;
    m->mc(qn);
    t += 1.0 / rate;
    while (nd < dumps.size() && t >= dumps[nd]) dump(*m, dumps[nd++]);
  }
  printf("end: t=%.2f pc=%04x cycles=%llu insns=%llu irqs=%llu\n", t, m->pc, (unsigned long long)m->cycles, (unsigned long long)m->insns, (unsigned long long)m->irqs);
  if (pcs) { std::vector<std::pair<uint32_t,int>> v; for (int i = 0; i < 65536; i++) if (pch[i]) v.push_back({pch[i], i}); std::sort(v.rbegin(), v.rend()); for (size_t i = 0; i < v.size() && i < 12; i++) printf("  pc %04x: %u\n", v[i].second, v[i].first); }
  if (clockram) { printf("clock RAM: BCD %02x%02x-%02x-%02x %02x:%02x:%02x  bin year %d month %d day %d %02d:%02d:%02d half %d leap %d  DateSet %02x\n", m->ram[0][0x10], m->ram[0][0x11], m->ram[0][0x12], m->ram[0][0x13], m->ram[0][0x14], m->ram[0][0x15], m->ram[0][0x16], m->ram[0][0x17] << 8 | m->ram[0][0x18], m->ram[0][0x19], m->ram[0][0x1a], m->ram[0][0x1b], m->ram[0][0x1c], m->ram[0][0x1d], m->ram[0][0x1e], m->ram[0][0x1f], m->ram[0][0x31]); }
  if (regs) {
    printf("SFR accesses (reads/writes) by address:\n");
    for (int a = 0x100; a < 0x180; a++) if (m->rdcnt[a] || m->wrcnt[a]) printf("  %03x  r %-8u w %-8u\n", a, m->rdcnt[a], m->wrcnt[a]);
  }
  if (out) { f = fopen(out, "wb"); fwrite(m->flash, 1, 131072, f); fclose(f); }
  return 0;
}
