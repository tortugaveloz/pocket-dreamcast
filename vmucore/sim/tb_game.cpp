// tb_game : the whole core (vmu_sim_top, the clocks 16 times faster than the VMU's) with the REAL firmware and a game named by an instance JSON.
//   Vvmu_sim_top_game <bios.bin> <vms|-> <card|-> <vmu seconds> <expected card|-> <lcd out|->
// It does what the Pocket does: the firmware through the ROM window, the card (the file, or 0xFF words when there is none: parameter bit 5) through the card window, the .vms
// through the VMU game window, slots done; then the keys of tools/vmu_boot_script.sh (the clock wizard, MODE, A) at VMU time; at the end it prints whether the game is
// running from flash, whether the core formatted / installed a game, compares the flash with the expected card file and writes the LCD as text.
#include "Vvmu_sim_top.h"
#include "Vvmu_sim_top___024root.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
static Vvmu_sim_top* d; static uint64_t clks = 0; static int vdiv = 0;
#define R(x) (d->rootp->vmu_sim_top__DOT__u_sys__DOT__u_core__DOT__##x)
static void clk1() { d->clk = 0; d->eval(); d->clk = 1; if (++vdiv == 12) { vdiv = 0; d->clk_v = 1; } else if (vdiv == 6) d->clk_v = 0; d->eval(); clks++; }
static void bwrite(uint32_t a, uint32_t v) { d->bridge_addr = a; d->bridge_wr_data = v; d->bridge_wr = 1; clk1(); d->bridge_wr = 0; clk1(); }
static std::vector<uint8_t> readf(const char* n) { FILE* f = fopen(n, "rb"); std::vector<uint8_t> v; if (!f) { printf("cannot read %s\n", n); exit(2); } uint8_t b[4096]; size_t k; while ((k = fread(b, 1, sizeof b, f)) > 0) v.insert(v.end(), b, b + k); fclose(f); return v; }
static uint32_t word(const std::vector<uint8_t>& v, size_t i) { uint32_t w = 0; for (int k = 0; k < 4; k++) if (4 * i + k < v.size()) w |= (uint32_t)v[4 * i + k] << (8 * k); return w; }
int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  d = new Vvmu_sim_top;
  const int SPEED = 16; const double CPS = 74.25e6 / SPEED;      // clocks per VMU second
  auto bios = readf(argv[1]);
  std::vector<uint8_t> vms; if (strcmp(argv[2], "-")) vms = readf(argv[2]);
  std::vector<uint8_t> card; bool have_card = strcmp(argv[3], "-") != 0; if (have_card) card = readf(argv[3]);
  double secs = atof(argv[4]);
  d->rst_n = 0; d->slots_done = 0; d->bridge_wr = 0; d->btn = 0; d->clk_v = 0;
  for (int i = 0; i < 20; i++) clk1(); d->rst_n = 1; for (int i = 0; i < 10; i++) clk1();
  for (size_t i = 0; i < 16384; i++) bwrite(0x00300000 + 4 * i, word(bios, i));
  for (size_t i = 0; i < 32768; i++) bwrite(0x00220000 + 4 * i, have_card ? word(card, i) : 0xFFFFFFFFu);
  for (size_t i = 0; i < (vms.size() + 3) / 4; i++) bwrite(0x00240000 + 4 * i, word(vms, i));
  d->slots_done = 1;
  struct P { double t, dur; int mask; };
  std::vector<P> ps; for (int i = 0; i < 5; i++) ps.push_back({6.0 + 2 * i, 0.15, 0x10});
  ps.push_back({16, 0.15, 0x08}); ps.push_back({18, 0.15, 0x10}); ps.push_back({22, 0.15, 0x40}); ps.push_back({24, 0.15, 0x10});
  uint64_t end = (uint64_t)(secs * CPS); uint64_t t0 = clks;
  while (clks - t0 < end) {
    double t = (double)(clks - t0) / CPS; int b = 0; for (auto& p : ps) if (t >= p.t && t < p.t + p.dur) b |= p.mask;
    d->btn = b; for (int k = 0; k < 64; k++) clk1();
  }
  int fails = 0;
  printf("formatted by the core: %d, game installed by the core: %d, running: %d, overrun: %d\n", d->formatted, d->game_installed, d->running, d->overrun);
  printf("the program runs from %s (pc %04x)\n", R(ext_rom) ? "ROM" : "flash", R(pc));
  if (argc > 5 && strcmp(argv[5], "-")) {
    auto exp = readf(argv[5]); int diff = 0;
    for (int i = 0; i < 32768; i++) {
      uint32_t w = (uint32_t)R(fl0)[i] | (uint32_t)R(fl1)[i] << 8 | (uint32_t)R(fl2)[i] << 16 | (uint32_t)R(fl3)[i] << 24;
      if (w != word(exp, i)) { if (diff++ < 4) printf("flash word %d (block %d): %08x want %08x\n", i, i / 128, w, word(exp, i)); }
    }
    printf("flash against the expected card: %d of 32768 words differ\n", diff); fails += diff != 0;
  }
  if (argc > 6 && strcmp(argv[6], "-")) {
    FILE* o = fopen(argv[6], "w");
    for (int y = 0; y < 32; y++) { for (int x = 0; x < 48; x++) { int bank = y >> 4, line = y & 15; int addr = (line >> 1) * 16 + (line & 1) * 6 + (x >> 3); fputc((R(xram)[bank * 128 + addr] >> (7 - (x & 7))) & 1 ? '#' : '.', o); } fputc('\n', o); }
    fclose(o);
  }
  printf("RESULT %s\n", fails ? "FAIL" : "ok");
  return fails;
}
