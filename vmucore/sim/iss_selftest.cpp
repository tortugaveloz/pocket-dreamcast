// the model against hand-written programs (assembled by tools/lc86asm.py: the build script passes the binary)
#include "lc86_iss.h"
#include <cstdio>
#include <cstdlib>
int main(int argc, char** argv) {
  Lc86* m = new Lc86;
  FILE* f = fopen(argv[1], "rb"); if (!f) return 2; fread(m->rom, 1, 65536, f); fclose(f);
  if (argc > 2) { f = fopen(argv[2], "rb"); if (f) { fread(m->flash, 1, 131072, f); fclose(f); } }
  int fails = 0;
  for (int i = 0; i < 200000 && m->pc != 0x0FF0; i++) m->mc(0);
  auto chk = [&](const char* n, int got, int want) { if (got != want) { printf("FAIL %s: got %#x want %#x\n", n, got, want); fails++; } };
  chk("pc reached the end", m->pc, 0x0FF0);
  chk("ram[0x20] (add)", m->ram[0][0x20], 0x30);
  chk("ram[0x21] (sub flags)", m->ram[0][0x21], 0x00);
  chk("ram[0x22] (mul lo)", m->ram[0][0x22], 0x20);
  chk("ram[0x23] (div q)", m->ram[0][0x23], 0x0C);
  chk("ram[0x24] (call/ret)", m->ram[0][0x24], 0x77);
  chk("ram[0x25] (indirect)", m->ram[0][0x25], 0x5A);
  chk("flash[0] after the program protocol", m->flash[0], 0xA5);
  chk("flash[1]", m->flash[1], 0x5A);
  chk("flash[0x7f] (last byte of the page)", m->flash[0x7F], 0x7F);
  chk("flash[0x80] (the 129th byte is refused)", m->flash[0x80], 0xFF);
  chk("IRBK=01: @R0 through cell 4", m->ram[0][0x26], 0x66);
  chk("IRBK=10: @R0 through cell 8", m->ram[0][0x27], 0x77);
  chk("VTRBF auto-increment read 1", m->ram[0][0x28], 0x11);
  chk("VTRBF auto-increment read 2", m->ram[0][0x29], 0x22);
  chk("VRMAD1 after two reads", m->ram[0][0x2a], 0x02);
  chk("program in flash ran and came back", m->ram[0][0x2c], 0x5A);
  chk("P3 reads 0xFF with no key", m->ram[0][0x30], 0xFF);
  chk("PSW parity bit for ACC=7", m->ram[0][0x2e] & 1, 1);
  chk("PSW parity bit for ACC=3", m->ram[0][0x2f] & 1, 0);
  chk("flash program: acc+1 stored", m->ram[0][0x2d], 0x5B);
  printf(fails ? "iss_selftest FAILED (%d)\n" : "iss_selftest PASS\n", fails);
  return fails != 0;
}
