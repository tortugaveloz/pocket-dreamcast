// Verilator testbench of sh4n_core: bus read model for the instruction fetch (4-beat line bursts, +rlat latency), ideal data memory (data in the next clock), stores applied at once.
//   tb_n <image.bin> +dump=<file> +dumpbase=<hex> +dumplen=<hex> [+base= +entry= +maxcyc= +rlat=n +v]
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <string>
#include <vector>
#include "Vsh4n_core.h"
#include "verilated.h"
static const uint32_t MEMSZ = 64u << 20;
static std::vector<uint8_t> mem(MEMSZ, 0);
static uint32_t rd32(uint32_t a) { a &= (MEMSZ - 1); uint32_t v; memcpy(&v, &mem[a & ~3u], 4); return v; }
static void wr_be(uint32_t a, uint32_t d, uint32_t be) { a &= (MEMSZ - 1) & ~3u; for (int i = 0; i < 4; i++) if (be & (1u << i)) mem[a + i] = (d >> (8 * i)) & 0xff; }
int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  std::string img, dumpf; uint32_t base = 0x00400000, entry = 0, dumpbase = 0, dumplen = 0; bool have_entry = false, verbose = false;
  uint64_t maxcyc = 2000000; int rlat = 6;
  for (int i = 1; i < argc; i++) {
    std::string a = argv[i];
    if (a.rfind("+base=", 0) == 0) base = strtoul(a.c_str() + 6, 0, 16);
    else if (a.rfind("+entry=", 0) == 0) { entry = strtoul(a.c_str() + 7, 0, 16); have_entry = true; }
    else if (a.rfind("+dump=", 0) == 0) dumpf = a.substr(6);
    else if (a.rfind("+dumpbase=", 0) == 0) dumpbase = strtoul(a.c_str() + 10, 0, 16);
    else if (a.rfind("+dumplen=", 0) == 0) dumplen = strtoul(a.c_str() + 9, 0, 16);
    else if (a.rfind("+maxcyc=", 0) == 0) maxcyc = strtoull(a.c_str() + 8, 0, 10);
    else if (a.rfind("+rlat=", 0) == 0) rlat = atoi(a.c_str() + 6);
    else if (a == "+v") verbose = true;
    else if (a[0] != '+') img = a;
  }
  if (!have_entry) entry = base;
  FILE* f = fopen(img.c_str(), "rb"); if (!f) { perror(img.c_str()); return 2; }
  fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
  if (fread(&mem[base], 1, n, f) != (size_t)n) { perror("read"); return 2; } fclose(f);
  { uint16_t stub[4] = { 0xD001, 0x402B, 0x0009, 0x0009 }; memcpy(&mem[0], stub, 8); uint32_t e = entry; memcpy(&mem[8], &e, 4); }
  Vsh4n_core* top = new Vsh4n_core;
  uint64_t cyc = 0, retired = 0; bool done = false; uint32_t exit_code = 0, rd_reg = 0;
  int busy = 0, beat = 0, wait = 0; uint32_t baddr = 0;
  top->clk = 0; top->rst = 1; top->rd_ready = 0; top->rd_valid = 0; top->rd_last = 0; top->rd_data = 0; top->dr_data = 0;
  for (int i = 0; i < 4; i++) { top->clk = 0; top->eval(); top->clk = 1; top->eval(); }
  top->rst = 0;
  while (!done && cyc < maxcyc) {
    top->rd_ready = 0; top->rd_valid = 0; top->rd_last = 0;
    top->dr_data = rd_reg;
    top->clk = 0; top->eval();
    if (!busy && top->rd_req) top->rd_ready = 1;
    if (busy) {
      if (wait > 0) wait--; else {
        uint32_t a = (baddr + beat * 8) & (MEMSZ - 1); uint64_t d; memcpy(&d, &mem[a], 8);
        top->rd_valid = 1; top->rd_data = d; top->rd_last = (beat == 3);
      }
    }
    top->eval();
    if (top->rd_valid) { beat++; if (beat == 4) busy = 0; }
    if (!busy && top->rd_req && top->rd_ready) { busy = 1; beat = 0; baddr = top->rd_addr; wait = rlat; }
    if (top->dw_req) {
      uint32_t a = top->dw_addr;
      if (verbose) printf("%8llu ST %08x %08x be=%x\n", (unsigned long long)cyc, a, top->dw_data, top->dw_be);
      if ((a & 0x1FFFFFFF) == 0x1FFF0000) { done = true; exit_code = top->dw_data; }
      else wr_be(a, top->dw_data, top->dw_be);
    }
    if (top->dr_req) { rd_reg = rd32(top->dr_addr); if (verbose) printf("%8llu LD %08x -> %08x\n", (unsigned long long)cyc, top->dr_addr, rd_reg); }
    if (verbose && top->ret_n) printf("%8llu RET %08x\n", (unsigned long long)cyc, top->trc_pc);
#ifdef BU_DBG
    if (top->dbg_w0) printf("W0 %u %u %08x\n", top->dbg_sn0, top->dbg_i0, top->dbg_d0);
    if (top->dbg_w1) printf("W1 %u %u %08x\n", top->dbg_sn1, top->dbg_i1, top->dbg_d1);
    if (top->dbg_ret) printf("R %u %08x %d\n", top->dbg_snr, top->trc_pc, (int)top->dbg_last);
#endif
    retired += top->ret_n;
    top->clk = 1; top->eval();
    cyc++;
  }
  printf("cycles=%llu retired=%llu cpi=%.3f done=%d exit=%u\n", (unsigned long long)cyc, (unsigned long long)retired, retired ? (double)cyc / retired : 0.0, (int)done, exit_code);
  if (!dumpf.empty()) { FILE* o = fopen(dumpf.c_str(), "wb"); fwrite(&mem[dumpbase & (MEMSZ - 1)], 1, dumplen, o); fclose(o); }
  delete top; return done ? 0 : 3;
}
