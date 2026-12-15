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
  std::string img; uint32_t base = 0x00400000; uint64_t nret = 1000, maxcyc = 2000000; int rlat = 6, wrlat = 0; long irqcyc = -1; long pokecyc = -1; uint32_t pokeaddr = 0, pokeval = 0; int irqlvl = 15, irqcode = 0x200;
  for (int i = 1; i < argc; i++) {
    std::string a = argv[i];
    if (a.rfind("+base=", 0) == 0) base = strtoul(a.c_str() + 6, 0, 16);
    else if (a.rfind("+n=", 0) == 0) nret = strtoull(a.c_str() + 3, 0, 10);
    else if (a.rfind("+maxcyc=", 0) == 0) maxcyc = strtoull(a.c_str() + 8, 0, 10);
    else if (a.rfind("+rlat=", 0) == 0) rlat = atoi(a.c_str() + 6);
    else if (a.rfind("+wlat=", 0) == 0) wrlat = atoi(a.c_str() + 6);
    else if (a.rfind("+irq=", 0) == 0) sscanf(a.c_str() + 5, "%ld:%d:%x", &irqcyc, &irqlvl, &irqcode);
    else if (a.rfind("+poke=", 0) == 0) sscanf(a.c_str() + 6, "%ld:%x:%x", &pokecyc, &pokeaddr, &pokeval);       // memory behind the cache: at cycle N the word at <addr> becomes <value> (cache coherence tests)
    else if (a[0] != '+') img = a;
  }
  FILE* f = fopen(img.c_str(), "rb"); if (!f) { perror(img.c_str()); return 2; }
  fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
  if (fread(&mem[base], 1, n, f) != (size_t)n) { perror("read"); return 2; } fclose(f);
  Vbu2_core* top = new Vbu2_core;
  uint64_t cyc = 0, retired = 0; bool irqdone = false;
  int busy = 0, beat = 0, wait = 0; uint32_t baddr = 0; uint32_t rd_reg = 0; int dbsingle = 0, dbusy = 0, dbeat = 0, dwait = 0; uint32_t dbaddr = 0; top->dd_ready = 0; top->dd_valid = 0; top->dd_last = 0; top->dd_data = 0;
  top->clk = 0; top->fpc_rdy = 1; top->irq_req = 0; top->nmi_req = 0; top->irq_lvl = irqlvl; top->irq_code = irqcode; top->rst = 1; top->wr_ready = 0; top->rd_ready = 0; top->rd_valid = 0; top->rd_last = 0; top->rd_data = 0;
  for (int i = 0; i < 4; i++) { top->clk = 0; top->eval(); top->clk = 1; top->eval(); }
  top->rst = 0;
  uint64_t haltcyc = 0; top->halt = 0;
  while (cyc < maxcyc && !(haltcyc && cyc > haltcyc + 700)) {
    if (!haltcyc && retired >= nret) haltcyc = cyc;             // (drain: the loop goes on for 700 clocks so that the write buffer empties; the store trace is compared as a prefix)
    top->rd_ready = 0; top->rd_valid = 0; top->rd_last = 0;
    top->clk = 0; top->eval();
    if (!busy && top->rd_req) top->rd_ready = 1;
    if (busy) {
      if (wait > 0) wait--; else {
        uint32_t a = (baddr + beat * 8) & (MEMSZ - 1); uint64_t d; memcpy(&d, &mem[a], 8);
        top->rd_valid = 1; top->rd_data = d; top->rd_last = (beat == 3);
      }
    }
    top->dd_ready = 0; top->dd_valid = 0; top->dd_last = 0;
    if (!dbusy && top->dd_req) top->dd_ready = 1;
    if (dbusy) { if (dwait > 0) dwait--; else { uint32_t a = (dbaddr + dbeat * 4) & (MEMSZ - 1); memcpy(&rd_reg, &mem[a], 4); top->dd_valid = 1; top->dd_data = rd_reg; top->dd_last = (dbsingle || dbeat == 7); } }
    top->eval();
    if (top->dd_valid) { dbeat++; if (dbeat == 8 || dbsingle) dbusy = 0; }
    if (!dbusy && top->dd_req && top->dd_ready) { dbusy = 1; dbeat = 0; dbaddr = top->dd_addr; dbsingle = top->dd_single; if (dbsingle) printf("U %08x\n", top->dd_addr); dwait = rlat; }
    if (top->rd_valid) { beat++; if (beat == 4) busy = 0; }
    if (!busy && top->rd_req && top->rd_ready) { busy = 1; beat = 0; baddr = top->rd_addr; wait = rlat; }
    { static int wdelay = 0; top->wr_ready = 0; if (top->wr_req) { if (wdelay > 0) wdelay--; else { top->wr_ready = 1; wdelay = wrlat ? rand() % (wrlat + 1) : 0; } }
      top->eval();
      if (top->wr_req && top->wr_ready && top->wr_size == 3) { printf("P %08x\n", top->wr_addr); } else if (top->wr_req && top->wr_ready) { uint32_t a = top->wr_addr & (MEMSZ - 1); int n = 1 << top->wr_size; for (int i = 0; i < n; i++) mem[(a + i) & (MEMSZ - 1)] = (top->wr_data >> (8 * i)) & 0xff; printf("S %08x %d %08x\n", top->wr_addr, n, n >= 4 ? top->wr_data : (top->wr_data & ((1u << (8 * n)) - 1))); } }
    if (getenv("CDBG")) printf("c%llu a=%x b=%x u=%x fl=%02x\n", (unsigned long long)cyc, top->dbg_a, top->dbg_b, top->dbg_u, top->dbg_fl);
    if (getenv("RDBG") && top->dbg_redir) printf("X redirect %08x\n", top->dbg_rpc);
    if (top->wb_we) printf("W %u %08x %u\n", (unsigned)top->wb_wi, top->wb_wd, (unsigned)top->dbg_sn_w);
    if (pokecyc >= 0 && (long)cyc == pokecyc) memcpy(&mem[pokeaddr & (MEMSZ - 1)], &pokeval, 4);
    if (irqcyc >= 0 && (long)cyc >= irqcyc && !irqdone) top->irq_req = 1;
    if (top->irq_ack) { top->irq_req = 0; irqdone = true; printf("IRQ %llu\n", (unsigned long long)retired); }
    if (top->dbg_ret) { printf("R %08x %u\n", top->dbg_pc, (unsigned)top->dbg_sn_r); retired++; }
    top->clk = 1; top->eval();
    cyc++;
  }
  printf("cycles=%llu retired=%llu cpi=%.3f\n", (unsigned long long)cyc, (unsigned long long)retired, retired ? (double)cyc / retired : 0.0);
  { const char* df = getenv("DUMP"); if (df) { FILE* o = fopen(df, "wb"); fwrite(&mem[0x402800], 1, 0x400, o); fclose(o); } }
  delete top; return retired >= nret ? 0 : 3;
}
