// the card formatter against tools/vmu_blank.py's image and, with a game, against tools/vmu_mkcard.py's:
//   tb_fmt <blank.bin>                      an unformatted card (0xFF), then one with the mark and user data (untouched)
//   tb_fmt <blank.bin> <game.vms> <card.vmu> the same game staged in the staging RAM: an unformatted card (0xFF) must become exactly <card.vmu> (all 131072 bytes), and a card
//                                            with the mark must not be written at all
#include "Vvmu_fmt.h"
#include "verilated.h"
#include <cstdio>
#include <cstring>
#include <vector>
static Vvmu_fmt* d;
static std::vector<uint32_t> stage(16384, 0);
static uint32_t sd_q = 0; static uint32_t sd_q2 = 0;
static void clk() { d->clk = 0; d->eval(); d->clk = 1; d->eval(); }
static std::vector<uint8_t> readf(const char* n, size_t want = 0) {
  FILE* f = fopen(n, "rb"); std::vector<uint8_t> v; if (!f) { printf("cannot read %s\n", n); exit(2); }
  uint8_t b[4096]; size_t k; while ((k = fread(b, 1, sizeof b, f)) > 0) v.insert(v.end(), b, b + k); fclose(f);
  if (want && v.size() != want) { printf("%s: %zu bytes, want %zu\n", n, v.size(), want); exit(2); }
  return v;
}
// one run: flash image in, flash image out
static int run(std::vector<uint32_t>& mem, int gwords, int* writes) {
  d->rst_n = 0; d->start = 0; d->gw = 0; clk(); clk(); d->rst_n = 1; clk();
  d->gw = gwords; d->start = 1; clk(); d->start = 0;
  int n = 0; *writes = 0;
  for (; n < 200000 && !d->done; n++) {
    // the staging RAM answers like a registered read port: the word of the address of the previous clock edge
    d->sd = sd_q2; d->rd = mem[d->ra];
    if (d->we) { mem[d->wa] = d->wd; (*writes)++; }
    uint32_t a = d->sa; clk(); sd_q2 = sd_q; sd_q = stage[a];
  }
  if (d->we) { mem[d->wa] = d->wd; (*writes)++; }
  return n;
}
int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  d = new Vvmu_fmt;
  auto ref = readf(argv[1], 131072);
  auto word = [&](const std::vector<uint8_t>& v, int i) { return (uint32_t)(v[4*i] | v[4*i+1] << 8 | v[4*i+2] << 16 | (uint32_t)v[4*i+3] << 24); };
  int bad = 0;
  for (int pass = 0; pass < 2; pass++) {
    std::vector<uint32_t> mem(32768, 0xFFFFFFFF);
    if (pass == 1) { for (int i = 0; i < 32768; i++) mem[i] = word(ref, i); mem[100] = 0x12345678; mem[30850] = 0xCAFEBABE; }
    int writes; int n = run(mem, 0, &writes);
    int diff = 0;
    for (int i = 241 * 128; i < 32768; i++) if (pass == 0 && mem[i] != word(ref, i)) { if (diff++ < 5) printf("word %d: %08x want %08x\n", i, mem[i], word(ref, i)); }
    if (pass == 0) { for (int i = 0; i < 241 * 128; i++) if (mem[i] != 0xFFFFFFFF) diff++; printf("unformatted card: %d clocks, %d words written (want 1920), %d differences from vmu_blank.py\n", n, writes, diff); bad += diff + (writes != 1920); }
    else { printf("formatted card: %d words written (want 0), user words untouched: %s\n", writes, (mem[100] == 0x12345678 && mem[30850] == 0xCAFEBABE) ? "yes" : "NO"); bad += writes != 0 || mem[100] != 0x12345678 || mem[30850] != 0xCAFEBABE; }
  }
  if (argc > 3) {
    auto vms = readf(argv[2]); auto card = readf(argv[3], 131072);
    if (vms.size() > 65536) { printf("game larger than the staging RAM\n"); return 2; }
    std::fill(stage.begin(), stage.end(), 0);
    for (size_t i = 0; i < vms.size(); i++) stage[i / 4] |= (uint32_t)vms[i] << (8 * (i % 4));
    int gwords = (vms.size() + 3) / 4;
    std::vector<uint32_t> mem(32768, 0xFFFFFFFF); int writes;
    int n = run(mem, gwords, &writes);
    int diff = 0; for (int i = 0; i < 32768; i++) if (mem[i] != word(card, i)) { if (diff++ < 5) printf("word %d (block %d): %08x want %08x\n", i, i / 128, mem[i], word(card, i)); }
    printf("game of %zu bytes on an unformatted card: %d clocks, %d words written, %d of 32768 words differ from vmu_mkcard.py's card\n", vms.size(), n, writes, diff);
    bad += diff != 0;
    std::vector<uint32_t> mem2(32768); for (int i = 0; i < 32768; i++) mem2[i] = word(ref, i); mem2[5] = 0xA5A5A5A5; mem2[100] = 0x12345678;
    n = run(mem2, gwords, &writes);
    printf("game staged, card with the mark: %d words written (want 0), user words untouched: %s\n", writes, (mem2[5] == 0xA5A5A5A5 && mem2[100] == 0x12345678) ? "yes" : "NO");
    bad += writes != 0 || mem2[5] != 0xA5A5A5A5 || mem2[100] != 0x12345678;
  }
  printf(bad ? "tb_fmt FAILED\n" : "tb_fmt PASS\n");
  return bad != 0;
}
