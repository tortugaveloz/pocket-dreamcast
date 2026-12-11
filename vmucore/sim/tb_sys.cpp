// tb_sys : the whole VMU core (clock generator, CPU, card formatter, bridge windows, video, audio) running the clean-room test firmware and its flash program.
//   Vvmu_sim_top <test_rom.bin> <test_game.bin>
// Checks, each with its evidence printed: the card is formatted (root block mark, FAT, user area untouched), the firmware's half-second counter counts,
// a key shows on the LCD, the buzzer makes sound, the flash page program (unlock protocol, 128 bytes, LDF verify) works and reads back through the bridge,
// the program in flash starts with EXT = flash and returns to the ROM, and the video frame equals an independent C++ rendering of the XRAM.
#include "Vvmu_sim_top.h"
#include "Vvmu_sim_top___024root.h"
#include "verilated.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
static Vvmu_sim_top* d;
static uint64_t clks = 0; static int vdiv = 0;
static int audio_nz = 0, audio_max = 0, audio_n = 0; static int buz_edges = 0, buz_prev = 0;
static std::vector<uint32_t> frame(200 * 180); static int fx = 0, fy = -1; static bool frame_ready = false; static int frames = 0;
static bool prev_hs = false, prev_vs = false, prev_de = false;
#define R(x) (d->rootp->vmu_sim_top__DOT__u_sys__DOT__u_core__DOT__##x)
static void clk1() {
  d->clk = 0; d->eval(); d->clk = 1;
  if (++vdiv == 12) { vdiv = 0; d->clk_v = 1; } else if (vdiv == 6) d->clk_v = 0;
  d->eval(); clks++;
  { int bz = R(o_buz_en) && R(o_buz); if (bz != buz_prev) buz_edges++; buz_prev = bz; }
  if (d->aud_valid) { int s = (int16_t)d->aud_sample; audio_n++; if (s != 0) audio_nz++; if (abs(s) > audio_max) audio_max = abs(s); }
  if (vdiv == 1) {                                  // a rising clk_v edge has just happened: sample the pixel stream
    bool de = d->de, vs = d->vs;
    if (de) { if (!prev_de) { fy++; fx = 0; } if (fy >= 0 && fy < 180 && fx < 200) frame[fy * 200 + fx] = d->rgb; fx++; }
    if (vs && !prev_vs) { if (fy >= 179) { frame_ready = true; frames++; } fy = -1; }
    prev_de = de; prev_vs = vs;
  }
}
static void run(uint64_t n) { for (uint64_t i = 0; i < n; i++) clk1(); }
static void bwrite(uint32_t a, uint32_t v) { d->bridge_addr = a; d->bridge_wr_data = v; d->bridge_wr = 1; clk1(); d->bridge_wr = 0; clk1(); }
// the Pocket's read: the address, then the strobe, the word is the one the strobe latched (like the loader of the Dreamcast core); the address moves on at once
static uint32_t bread(uint32_t a) { d->bridge_addr = a; run(2); d->bridge_rd = 1; run(2); d->bridge_rd = 0; run(10); return d->bridge_rd_data; }
static int fails = 0;
static void check(bool ok, const char* what, const char* detail = "") { printf("  %-70s %s %s\n", what, ok ? "ok" : "FAIL", detail); if (!ok) fails++; }

// the independent picture: the same layout, written from video.json / docs/vmucore.md 4 and not from vmu_video.sv
static uint32_t ref_pixel(int x, int y, const uint8_t xr[3][128], bool on, int pal = 0) {
  static const uint32_t ON[3] = {0xA6B895, 0xC6C6C2, 0xD9A83C}, OFF[3] = {0xB4BEA8, 0xD2D2CE, 0xE0B550}, DK[3] = {0x1B2418, 0x1E1E1E, 0x2B1C05}, IO[3] = {0x8C9A80, 0xA2A29E, 0xB88A2C};
  const uint32_t BODY = 0x2A2D31, LCDBG_ON = ON[pal], LCDBG_OFF = OFF[pal], DARK = DK[pal], ICON_OFF = IO[pal];
  bool body_lcd = (x >= 2 && x < 198 && y >= 12 && y < 144) || (x >= 2 && x < 198 && y >= 146 && y < 166);
  if (x >= 4 && x < 196 && y >= 14 && y < 142) {
    int lx = (x - 4) / 4, ly = (y - 14) / 4;
    int bank = ly >> 4, line = ly & 15;
    int addr = (line >> 1) * 16 + (line & 1) * 6 + (lx >> 3);
    int bit = 7 - (lx & 7);
    return (on && (xr[bank][addr] >> bit & 1)) ? DARK : on ? LCDBG_ON : LCDBG_OFF;
  }
  if (y >= 150 && y < 162 && x >= 8 && x < 192) {
    int k = x < 54 ? 0 : x < 100 ? 1 : x < 146 ? 2 : 3; int x0 = 8 + 46 * k;
    if (x - x0 < 40) { static const int bits[4] = {6, 4, 2, 0}; return (on && (xr[2][1 + k] >> bits[k] & 1)) ? DARK : ICON_OFF; }
  }
  if (body_lcd) return on ? LCDBG_ON : LCDBG_OFF;
  return BODY;
}

int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  d = new Vvmu_sim_top;
  std::vector<uint8_t> rom(65536, 0), game(131072, 0xFF);
  FILE* f = fopen(argv[1], "rb"); if (!f || fread(rom.data(), 1, 65536, f) < 1) return 2; fclose(f);
  f = fopen(argv[2], "rb"); if (!f || fread(game.data(), 1, 131072, f) < 1) return 2; fclose(f);
  d->rst_n = 0; d->slots_done = 0; d->bridge_wr = 0; d->btn = 0; d->clk_v = 0;
  run(20); d->rst_n = 1; run(10);
  printf("loading the firmware (64 KiB at 0x00300000) and a card holding the program in flash (128 KiB at 0x00220000) through the bridge window\n");
  for (int i = 0; i < 16384; i++) bwrite(0x00300000 + 4 * i, rom[4*i] | rom[4*i+1] << 8 | rom[4*i+2] << 16 | (uint32_t)rom[4*i+3] << 24);
  for (int i = 0; i < 32768; i++) bwrite(0x00220000 + 4 * i, game[4*i] | game[4*i+1] << 8 | game[4*i+2] << 16 | (uint32_t)game[4*i+3] << 24);
  d->slots_done = 1; run(4000);
  check(d->formatted, "the card had no format mark: formatted by the core");
  check(d->running, "the CPU runs after the format");
  uint32_t root = bread(0x00220000 + 255 * 512);
  check(root == 0x55555555, "root block mark 0x55555555 read back through the bridge window");
  check(bread(0x00220000 + 0 * 512) == (uint32_t)(game[0] | game[1] << 8 | game[2] << 16 | (uint32_t)game[3] << 24), "block 0 (the program) untouched by the format");
  // the whole card read back the way the Pocket does it when the core is quit (a strobe per word, the address moving on at once): every word is its own, none shifted
  { int bad = 0, first = -1;
    for (int i = 0; i < 32768; i++) {
      uint32_t got = bread(0x00220000 + 4 * i), want = game[4*i] | game[4*i+1] << 8 | game[4*i+2] << 16 | (uint32_t)game[4*i+3] << 24;
      if (i >= 30848) continue;                       // blocks 241-255: the format wrote them (checked by tb_fmt)
      if (got != want) { bad++; if (first < 0) first = i; }
    }
    char m[64]; snprintf(m, sizeof m, "(%d wrong, first at word %d)", bad, first);
    check(bad == 0, "the card read back word by word through the bridge: no word shifted", m); }
  // let the firmware start and the counter count (SPEED 64: 0.5 s of the VMU is 7.8 ms = 580k clocks)
  run(2'000'000);
  int c1 = R(xram)[0];
  run(1'200'000);
  int c2 = R(xram)[0];
  char b[80]; snprintf(b, sizeof b, "(%d -> %d)", c1, c2);
  check(c1 >= 2 && c2 > c1, "firmware runs: the half-second counter on the LCD counts (base timer interrupt)", b);
  // keys: right (bit 3) and A (bit 4)
  d->btn = 0x18; run(300'000);
  snprintf(b, sizeof b, "(LCD byte 0x181 = %02x)", R(xram)[1]);
  check(R(xram)[1] == 0x18, "keys right + A show on the LCD (P3 read, inverted)", b);
  snprintf(b, sizeof b, "(%d of %d samples non-zero, peak %d, %d buzzer edges)", audio_nz, audio_n, audio_max, buz_edges);
  check(audio_nz > 100 && audio_max > 1000 && buz_edges > 300, "A held: the buzzer (Timer 1 pulse on P1.7) drives the 48 kHz stream", b);
  d->btn = 0; run(300'000);
  int n0 = audio_nz; run(300'000);
  check(audio_nz == n0, "A released: the buzzer is silent");
  // MODE: flash page program
  d->btn = 0x40; run(400'000); d->btn = 0; run(200'000);
  snprintf(b, sizeof b, "(LCD byte 0x182 = %02x)", R(xram)[2]);
  check(R(xram)[2] == 0xA5, "MODE: the firmware programmed flash block 150 (unlock protocol, 128 bytes) and verified it with LDF", b);
  bool pg = true; for (int i = 0; i < 128; i++) { uint32_t w = bread(0x00220000 + 0x12C00 + (i & ~3)); if (((w >> (8 * (i & 3))) & 255) != (uint32_t)((i & 255) ^ 0xA5)) pg = false; }
  check(pg, "the page reads back through the bridge window: byte i = i ^ 0xA5");
  check(bread(0x00220000 + 0x12C00 + 128) == 0xFFFFFFFF, "the next 4 bytes after the page are still erased (0xFF)");
  // SLEEP: the program in flash
  d->btn = 0x80; run(300'000); d->btn = 0; run(600'000);
  snprintf(b, sizeof b, "ext_rom=%d ram[0x30]=%02x LCD 0x182=%02x", (int)R(ext_rom), R(ram)[0x30], R(xram)[2]);
  check(R(ext_rom) == 0 && R(ram)[0x30] == 0x77 && R(xram)[2] == 0x99, "SLEEP: the program runs from flash (EXT switched by NOT1 EXT + JMPF)", b);
  check(R(xram)[128] == 0xA5 && R(xram)[128 + 0x5B] == 0xA5, "the program drew its pattern in LCD bank 1");
  // a frame of the picture, with the display static (the game does not change it): compare with the independent rendering
  frame_ready = false; int f0 = frames; while (frames < f0 + 2) clk1(); frame_ready = false;
  uint8_t xr[3][128]; for (int bk = 0; bk < 3; bk++) for (int i = 0; i < 128; i++) xr[bk][i] = R(xram)[bk * 128 + i];
  int diff = 0; for (int y = 0; y < 180; y++) for (int x = 0; x < 200; x++) if (frame[y * 200 + x] != ref_pixel(x, y, xr, true)) { if (diff++ < 6) printf("    pixel %d,%d: rtl %06x ref %06x\n", x, y, frame[y * 200 + x], ref_pixel(x, y, xr, true)); }
  snprintf(b, sizeof b, "(%d of 36000 pixels differ)", diff);
  check(diff == 0, "the video frame (200 x 180) equals the independent rendering of the LCD", b);
  { FILE* o = fopen(getenv("VMU_FRAME") ? getenv("VMU_FRAME") : "/tmp/vmu_frame.ppm", "wb"); if (o) fprintf(o, "P6\n200 180\n255\n"); if (o) { for (auto p : frame) { fputc(p >> 16 & 255, o); fputc(p >> 8 & 255, o); fputc(p & 255, o); } fclose(o); } }
  // the setting "LCD colour" (interact.json, id 1, bridge address 0x10000100): the Pocket writes the value byte-swapped (the core sets bridge_endian_little), 1 arrives as 0x01000000
  const struct { uint32_t word; int pal; const char* what; } setv[] = {{0x01000000, 1, "Grey as the framework delivers it (0x01000000)"}, {0x02000000, 2, "Amber as the framework delivers it (0x02000000)"},
                                                                      {0x00000000, 0, "Green (0)"}, {0x00000002, 2, "Amber, unswapped (0x00000002)"}, {0x01000000, 1, "Grey again"}};
  for (auto& sv : setv) {
    bwrite(0x10000100, sv.word); int f1 = frames; while (frames < f1 + 3) clk1();
    int dd = 0; for (int y = 0; y < 180; y++) for (int x = 0; x < 200; x++) if (frame[y * 200 + x] != ref_pixel(x, y, xr, true, sv.pal)) dd++;
    snprintf(b, sizeof b, "(%d of 36000 pixels differ)", dd);
    check(dd == 0, (std::string("the LCD colour setting: ") + sv.what).c_str(), b);
  }
  bwrite(0x10000100, 0);
  // MODE: back to the ROM
  d->btn = 0x40; run(200'000); d->btn = 0; run(900'000);
  check(R(ext_rom) == 1, "MODE in the program: back to the ROM (NOT1 EXT + JMPF 0x0200)");
  int c3 = R(xram)[0]; run(1'300'000);
  check(R(xram)[0] != c3, "the firmware's counter runs again");
  check(!d->overrun, "no strobe came while the sequencer was busy");
  printf(fails ? "tb_sys FAILED (%d)\n" : "tb_sys PASS\n", fails);
  return fails != 0;
}
