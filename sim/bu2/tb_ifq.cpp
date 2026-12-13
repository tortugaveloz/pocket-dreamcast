// unit test of bu_ifq: random redirects, random consumer stalls, random bus latency; checks that the halfword stream is pc, pc+2, ... from each redirect target
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <deque>
#include "Vbu2_ifq.h"
#include "verilated.h"
static uint64_t s = 88172645463325252ull;
static uint32_t rnd() { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return (uint32_t)(s >> 11); }
static uint16_t hw(uint32_t a) { uint32_t x = ((a & 0x1FFFFFFFu) >> 1) * 2654435761u; return (uint16_t)(x >> 13); }
int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  int pstall = argc > 1 ? atoi(argv[1]) : 30, predir = argc > 2 ? atoi(argv[2]) : 5, lat = argc > 3 ? atoi(argv[3]) : 6; long N = argc > 4 ? atol(argv[4]) : 400000;
  Vbu2_ifq* t = new Vbu2_ifq;
  uint32_t expect = 0; bool have = false; long ok = 0, bad = 0, cyc = 0, delivered = 0, redirs = 0, fills = 0;
  int busy = 0, beat = 0, wait = 0; uint32_t baddr = 0; bool req_seen = false;
  t->rst = 1; t->redir_vv = 0; t->dq_pop = 0; t->rd_ready = 0; t->rd_valid = 0; t->rd_last = 0; t->rd_data = 0;
  for (int i = 0; i < 4; i++) { t->clk = 0; t->eval(); t->clk = 1; t->eval(); }
  t->rst = 0;
  // first redirect to start
  for (cyc = 0; cyc < N; cyc++) {
    bool redir = (cyc == 0) || ((int)(rnd() % 1000) < predir * 10 / 10 && (rnd() % 100) < (uint32_t)predir);
    uint32_t tgt = 0xA0000000u + ((rnd() % 3) ? (rnd() % 0x4000) * 2 : (rnd() % 64) * 2);   // small area: hits and conflicts
    if (rnd() % 4 == 0) tgt = 0x80000000u + (rnd() % 0x20000) * 2;
    t->redir_vv = redir ? 7 : 0; t->redir_pc = tgt;
    bool pop = (int)(rnd() % 100) >= pstall;
    // bus model
    t->rd_ready = 0; t->rd_valid = 0; t->rd_last = 0;
    t->clk = 0; t->eval();
    if (!busy && t->rd_req) { t->rd_ready = 1; }
    bool cur_valid = t->dq_v; uint32_t cur_pc = t->dq_pc; uint16_t cur_ir = t->dq_ir;
    t->dq_pop = pop && cur_valid; 
    bool accept = pop && cur_valid;
    if (busy) {
      if (wait > 0) wait--; else {
        uint32_t a = baddr + beat * 8; uint64_t d = 0;
        for (int k = 0; k < 4; k++) d |= (uint64_t)hw(a + 2 * k) << (16 * k);
        t->rd_valid = 1; t->rd_data = d; t->rd_last = (beat == 3);
        wait = (rnd() % 3 == 0) ? rnd() % 3 : 0;
      }
    }
    t->eval();
    if (getenv("DBG") && cyc < 40) printf("c%ld redir=%d rdreq=%d rdy=%d val=%d data=%016llx addr=%08x dq_v=%d pc=%08x ir=%04x\n", cyc, (int)redir, t->rd_req, t->rd_ready, t->rd_valid, (unsigned long long)t->rd_data, t->rd_addr, t->dq_v, t->dq_pc, t->dq_ir);
    if (t->rd_valid) { beat++; if (beat == 4) { busy = 0; fills++; } }
    if (!busy && t->rd_req && t->rd_ready) { busy = 1; beat = 0; baddr = t->rd_addr | ((t->rd_addr >> 28) ? 0 : 0); wait = rnd() % lat; baddr = t->rd_addr; }
    // check consumption (the register outputs are those before this clock edge)
    if (redir) { have = true; expect = tgt; redirs++; }
    else if (accept) {
      if (!have) { bad++; }
      else if (cur_pc == expect && cur_ir == hw(cur_pc)) { ok++; expect += 2; delivered++; }
      else { if (bad < 10) printf("cyc %ld: got pc %08x ir %04x, expected pc %08x ir %04x\n", cyc, cur_pc, cur_ir, expect, hw(expect)); bad++; expect = cur_pc + 2; }
    }
    t->clk = 1; t->eval();
  }
  printf("cycles=%ld delivered=%ld redirects=%ld fills=%ld ok=%ld bad=%ld  ipc(halfwords per cycle when never stalled by the consumer)\n", cyc, delivered, redirs, fills, ok, bad);
  return bad != 0;
}
