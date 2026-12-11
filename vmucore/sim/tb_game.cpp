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
  // BEEP=1: the setting "Startup beep" on (bridge word 0x1000010C, value 1 in the byte order the framework sends); default off.
  if (getenv("BEEP") && atoi(getenv("BEEP"))) bwrite(0x1000010C, 0x01000000);
  // what the Pocket does for a game: the firmware, the card, the .vms through their windows, then slots done
  auto load = [&](const std::vector<uint8_t>& bios_, const std::vector<uint8_t>& vms_, bool have_card_, const std::vector<uint8_t>& card_) {
    for (size_t i = 0; i < 16384; i++) bwrite(0x00300000 + 4 * i, word(bios_, i));
    for (size_t i = 0; i < 32768; i++) bwrite(0x00220000 + 4 * i, have_card_ ? word(card_, i) : 0xFFFFFFFFu);
    for (size_t i = 0; i < (vms_.size() + 3) / 4; i++) bwrite(0x00240000 + 4 * i, word(vms_, i));
    d->slots_done = 1;
  };
  load(bios, vms, have_card, card);
  // RELOAD_AT=<seconds>, GAME2_VMS=<vms|->, GAME2_CARD=<card|->: after that VMU time the slots are loaded again while the core runs (the Pocket's Load Game): slots_done falls, the files of the
  // second game are written, slots_done rises; the key script starts over at that moment.  The checks at the end are of the second game.
  double reload_at = getenv("RELOAD_AT") ? atof(getenv("RELOAD_AT")) : -1; bool reloaded = false; double t_load = 0;
  struct P { double t, dur; int mask; };
  std::vector<P> ps; for (int i = 0; i < 5; i++) ps.push_back({6.0 + 2 * i, 0.15, 0x10});
  ps.push_back({16, 0.15, 0x08}); ps.push_back({18, 0.15, 0x10}); ps.push_back({22, 0.15, 0x40}); ps.push_back({24, 0.15, 0x10});
  if (getenv("KEYS_AFTER")) { double ka = atof(getenv("KEYS_AFTER")); for (int i = 0; i < 6; i++) ps.push_back({ka + 1.0 * i, 0.15, i & 1 ? 0x20 : 0x10}); }   // KEYS_AFTER=<s>: keys of the game after the script (A, B, A ...)
  uint64_t end = (uint64_t)(secs * CPS); uint64_t t0 = clks;
  // audio: the non-zero samples (a sample is every 1546 clocks) in the windows [0, WIN) of each start and after it, in VMU seconds of that start
  double win = getenv("BEEP_WIN") ? atof(getenv("BEEP_WIN")) : 3.0; long nz_in = 0, nz_after = 0, n_in = 0, nz_first = -1; double first_t = -1;
  while (clks - t0 < end) {
    double t = (double)(clks - t0) / CPS;
    if (reload_at >= 0 && !reloaded && t >= reload_at) {
      reloaded = true; d->slots_done = 0; for (int k = 0; k < 8; k++) clk1();
      std::vector<uint8_t> v2; if (getenv("GAME2_VMS") && strcmp(getenv("GAME2_VMS"), "-")) v2 = readf(getenv("GAME2_VMS"));
      bool hc2 = getenv("GAME2_CARD") && strcmp(getenv("GAME2_CARD"), "-"); std::vector<uint8_t> c2; if (hc2) c2 = readf(getenv("GAME2_CARD"));
      load(bios, v2, hc2, c2); t_load = (double)(clks - t0) / CPS; nz_in = nz_after = n_in = 0; first_t = -1;
      printf("reloaded at %.2f s: running %d\n", t, d->running);
    }
    double tl = t - t_load;
    int b = 0; for (auto& p : ps) if (tl >= p.t && tl < p.t + p.dur) b |= p.mask;
    d->btn = b; for (int k = 0; k < 64; k++) { clk1(); if (d->aud_valid) { if (tl < win) { n_in++; if (d->aud_sample) { nz_in++; if (first_t < 0) first_t = tl; } } else if (d->aud_sample) nz_after++; } }
  }
  printf("audio: window [0, %.1f s) of the last start: %ld samples, %ld non-zero (first at %.3f s); after it: %ld non-zero\n", win, n_in, nz_in, first_t, nz_after);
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
