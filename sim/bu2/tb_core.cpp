// Verilator testbench of bu2_core (step 2 ...): instruction fetch through a bus model (4-beat line bursts, +rlat latency), optional ideal data memory (later steps),
// retire trace for tools/bu2_cmp.py: "R <pc>" per retired micro-op and "W <phys idx> <data>" for its register write.
//   tb_core <image.bin> +base=<hex> +n=<retired micro-ops to run> [+rlat=n] [+maxcyc=n] [+v]
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <string>
#include <vector>
#include "Vbu2_core.h"
#include "verilated.h"
static const uint32_t MEMSZ = 64u << 20;
static std::vector<uint8_t> mem(MEMSZ, 0);
int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  std::string img; uint32_t base = 0x00400000; uint64_t nret = 1000, maxcyc = 2000000; int rlat = 6;
  for (int i = 1; i < argc; i++) {
    std::string a = argv[i];
    if (a.rfind("+base=", 0) == 0) base = strtoul(a.c_str() + 6, 0, 16);
    else if (a.rfind("+n=", 0) == 0) nret = strtoull(a.c_str() + 3, 0, 10);
    else if (a.rfind("+maxcyc=", 0) == 0) maxcyc = strtoull(a.c_str() + 8, 0, 10);
    else if (a.rfind("+rlat=", 0) == 0) rlat = atoi(a.c_str() + 6);
    else if (a[0] != '+') img = a;
  }
  FILE* f = fopen(img.c_str(), "rb"); if (!f) { perror(img.c_str()); return 2; }
  fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
  if (fread(&mem[base], 1, n, f) != (size_t)n) { perror("read"); return 2; } fclose(f);
  Vbu2_core* top = new Vbu2_core;
  uint64_t cyc = 0, retired = 0;
  int busy = 0, beat = 0, wait = 0; uint32_t baddr = 0; uint32_t rd_reg = 0;
  top->clk = 0; top->rst = 1; top->rd_ready = 0; top->rd_valid = 0; top->rd_last = 0; top->rd_data = 0;
  top->f_dwe = 0; top->f_twe = 0;
  for (int i = 0; i < 4; i++) { top->clk = 0; top->eval(); top->clk = 1; top->eval(); }
  // preload the data cache with the 16 KiB at 0x400000 (every line valid, tag 0x100): the loads of the tests all hit (the miss path is a later slice)
  for (int i = 0; i < 4096 + 512; i++) {
    top->clk = 0;
    if (i < 4096) { uint32_t w; memcpy(&w, &mem[0x400000 + 4 * i], 4); top->f_dwe = 1; top->f_dwa = i; top->f_dwd = w; top->f_twe = 0; }
    else { top->f_dwe = 0; top->f_twe = 1; top->f_twa = i - 4096; top->f_twd = 0x8000 | 0x100; }
    top->eval(); top->clk = 1; top->eval();
  }
  top->f_dwe = 0; top->f_twe = 0;
  top->rst = 0;
  while (retired < nret && cyc < maxcyc) {
    top->rd_ready = 0; top->rd_valid = 0; top->rd_last = 0;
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
    if (top->dw_req) { uint32_t a = top->dw_addr & (MEMSZ - 1); int n = 1 << top->dw_size; for (int i = 0; i < n; i++) mem[(a + i) & (MEMSZ - 1)] = (top->dw_data >> (8 * i)) & 0xff; }
    if (getenv("CDBG")) printf("c%llu a=%x b=%x u=%x fl=%02x\n", (unsigned long long)cyc, top->dbg_a, top->dbg_b, top->dbg_u, top->dbg_fl);
    if (getenv("RDBG") && top->dbg_redir) printf("X redirect %08x\n", top->dbg_rpc);
    if (top->wb_we) printf("W %u %08x %u\n", (unsigned)top->wb_wi, top->wb_wd, (unsigned)top->dbg_sn_w);
    if (top->dbg_ret) { printf("R %08x %u\n", top->dbg_pc, (unsigned)top->dbg_sn_r); retired++; }
    top->clk = 1; top->eval();
    cyc++;
  }
  printf("cycles=%llu retired=%llu cpi=%.3f\n", (unsigned long long)cyc, (unsigned long long)retired, retired ? (double)cyc / retired : 0.0);
  { const char* df = getenv("DUMP"); if (df) { FILE* o = fopen(df, "wb"); fwrite(&mem[0x402800], 1, 0x400, o); fclose(o); } }
  delete top; return retired >= nret ? 0 : 3;
}
