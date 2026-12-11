// tb_vmu : vmu_core against the reference model (sim/lc86_iss.h), clock by clock, machine cycle by machine cycle.
//   Vvmu_core selftest <rom.bin> [flash.bin]   a program, to its end (pc = 0x0FF0) or 200000 cycles, state compared every cycle
//   Vvmu_core random <seed> [cycles]           random programs (about 2/3 of the opcodes with plausible operands, the rest noise), random keys and quartz ticks,
//                                              resets when the CPU stalls (HALT/HOLD without a wake-up)
// Every machine cycle (a strobe of mc every 48 clocks) the model is stepped with the same strobe and the same quartz-tick count and, just before the next
// strobe, every register, the counters, the RAM, XRAM and work RAM of both are compared; the flash and the ROM at the end.
#include "Vvmu_core.h"
#include "Vvmu_core___024root.h"
#include "verilated.h"
#include "lc86_iss.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

static Vvmu_core* d; static Lc86* m;
static uint64_t clks = 0;
static void clk1() { d->clk = 0; d->clk_v = 0; d->eval(); d->clk = 1; d->clk_v = 1; d->eval(); clks++; }

static uint32_t rng_s = 1;
static uint32_t rnd() { rng_s ^= rng_s << 13; rng_s ^= rng_s >> 17; rng_s ^= rng_s << 5; return rng_s; }

#define R(x) (d->rootp->vmu_core__DOT__##x)
static const int own_list[] = {0x100,0x101,0x102,0x103,0x104,0x105,0x106,0x107,0x108,0x109,0x10D,0x10E,0x110,0x111,0x113,0x115,0x118,0x11B,0x11D,0x120,0x125,0x127,
                               0x144,0x145,0x146,0x14C,0x14D,0x14E,0x154,0x15C,0x15F,0x163,0x164,0x165,0x17F};
static bool is_own(int a) { for (int x : own_list) if (x == a) return true; return false; }
static int mism = 0;
static bool cmp(const char* n, int a, int b, uint64_t cyc) {
  if (a == b) return true;
  if (mism++ < 10) printf("MISMATCH at machine cycle %llu (insn %llu, model pc %04x): %s rtl %#x model %#x\n", (unsigned long long)cyc, (unsigned long long)m->insns, m->pc, n, a, b);
  return false;
}
static bool compare_all(uint64_t cyc) {
  bool ok = true;
  auto C = [&](const char* n, int a, int b) { ok &= cmp(n, a, b, cyc); };
  C("pc", R(pc), m->pc); C("acc", R(acc), m->S(0x100)); C("psw", R(psw), m->S(0x101)); C("b", R(regb), m->S(0x102)); C("c", R(regc), m->S(0x103));
  C("trl", R(trl), m->S(0x104)); C("trh", R(trh), m->S(0x105)); C("sp", R(sp), m->S(0x106)); C("pcon", R(pcon), m->S(0x107));
  C("ie", R(ie), m->S(0x108)); C("ip", R(ip), m->S(0x109)); C("ext", R(ext), m->S(0x10D)); C("ocr", R(ocr), m->S(0x10E));
  C("t0con", R(t0con), m->S(0x110)); C("t0prr", R(t0prr), m->S(0x111)); C("t0lr", R(t0lr), m->S(0x113)); C("t0hr", R(t0hr), m->S(0x115));
  C("t0l", R(t0l), m->t0l); C("t0h", R(t0h), m->t0h); C("t1l", R(t1l), m->t1l); C("t1h", R(t1h), m->t1h);
  C("t1cnt", R(t1cnt), m->S(0x118)); C("t1lr", R(t1lr), m->S(0x11B)); C("t1hr", R(t1hr), m->S(0x11D));
  C("mcr", R(mcr), m->S(0x120)); C("xbnk", R(xbnk), m->S(0x125)); C("vccr", R(vccr), m->S(0x127));
  C("p1", R(p1), m->S(0x144)); C("p1ddr", R(p1ddr), m->S(0x145)); C("p1fcr", R(p1fcr), m->S(0x146)); C("p3", R(p3), m->S(0x14C));
  C("p3ddr", R(p3ddr), m->S(0x14D)); C("p3int", R(p3int), m->S(0x14E)); C("fpr", R(fpr), m->S(0x154)); C("p7", R(p7), m->S(0x15C));
  C("isl", R(isl), m->S(0x15F)); C("vsel", R(vsel), m->S(0x163)); C("vrmad1", R(vrmad1), m->S(0x164)); C("vrmad2", R(vrmad2), m->S(0x165) & 1);
  C("btcr", R(btcr), m->S(0x17F)); C("btc", R(btc), m->btc); C("t0pre", R(t0pre), m->t0pre); C("prg", R(prg), m->prg);
  C("ext_rom", R(ext_rom), m->ext_rom); C("ext_pend", R(ext_pend), m->ext_pend); C("inhibit", R(inhibit), m->inhibit);
  C("ist", R(ist), (m->istack[1] ? 2 : 0) | (m->istack[0] ? 1 : 0)); C("intreq10", R(intreq10), (m->intreq >> 10) & 1);
  C("wait", R(wait_cnt), m->wait);
  for (int i = 0; i < 128; i++) {                       // the generic SFR store (every address the model keeps a value for)
    int a = 0x100 + i;
    if (a == 0x166 || is_own(a)) continue;                  // VTRBF is not stored; the registers with a place of their own are checked above
    if (R(gen)[i] != m->S(a)) { ok &= cmp(("gen " + std::to_string(a)).c_str(), R(gen)[i], m->S(a), cyc); }
  }
  for (int i = 0; i < 512; i++) { if (R(ram)[i] != m->ram[i >> 8][i & 255]) { ok &= cmp(("ram " + std::to_string(i)).c_str(), R(ram)[i], m->ram[i >> 8][i & 255], cyc); break; } }
  for (int i = 0; i < 384; i++) { int b = i >> 7; if (R(xram)[(b << 7) | (i & 127)] != m->xram[b][i & 127]) { ok &= cmp(("xram " + std::to_string(i)).c_str(), R(xram)[(b << 7) | (i & 127)], m->xram[b][i & 127], cyc); break; } }
  for (int i = 0; i < 512; i++) { if (R(wram)[i] != m->wram[i]) { ok &= cmp(("wram " + std::to_string(i)).c_str(), R(wram)[i], m->wram[i], cyc); break; } }
  return ok;
}
static bool compare_flash() {
  int bad = 0;
  for (int i = 0; i < 32768 && bad < 5; i++) {
    uint8_t* l[4] = {&R(fl0)[i], &R(fl1)[i], &R(fl2)[i], &R(fl3)[i]};
    for (int k = 0; k < 4; k++) if (*l[k] != m->flash[i * 4 + k]) { printf("flash mismatch at %#x: rtl %02x model %02x\n", i * 4 + k, *l[k], m->flash[i * 4 + k]); bad++; }
  }
  return bad == 0;
}

static void load_images() {
  d->rom_we = 1; for (int i = 0; i < 16384; i++) { d->rom_wa = i; d->rom_wd = m->rom[4*i] | m->rom[4*i+1] << 8 | m->rom[4*i+2] << 16 | (uint32_t)m->rom[4*i+3] << 24; clk1(); } d->rom_we = 0;
  d->fl_we = 1; for (int i = 0; i < 32768; i++) { d->fl_a = i; d->fl_wd = m->flash[4*i] | m->flash[4*i+1] << 8 | m->flash[4*i+2] << 16 | (uint32_t)m->flash[4*i+3] << 24; clk1(); } d->fl_we = 0;
}

// the registers go back to their reset values in both; the RAMs, the XRAM, the work RAM and the generic store keep their contents (the RTL does not clear them)
static void reset_both() {
  d->rst_n = 0; for (int i = 0; i < 4; i++) clk1(); d->rst_n = 1;
  uint8_t ram[2][256], xr[3][128], wr[512], gen[128];
  memcpy(ram, m->ram, sizeof ram); memcpy(xr, m->xram, sizeof xr); memcpy(wr, m->wram, sizeof wr);
  for (int i = 0; i < 128; i++) gen[i] = R(gen)[i];
  uint8_t* rom = new uint8_t[65536]; memcpy(rom, m->rom, 65536); uint8_t* fl = new uint8_t[131072]; memcpy(fl, m->flash, 131072);
  m->reset();
  memcpy(m->ram, ram, sizeof ram); memcpy(m->xram, xr, sizeof xr); memcpy(m->wram, wr, sizeof wr);
  // the plain registers (no place of their own in the RTL) keep what they held through the reset; the others are at their reset values in both
  for (int a = 0x100; a < 0x180; a++) if (!is_own(a)) m->S(a) = gen[a - 0x100];
  memcpy(m->rom, rom, 65536); memcpy(m->flash, fl, 131072); delete[] rom; delete[] fl;
}

static const int PERIOD = 48;
static bool run(uint64_t cycles, bool random_io, uint64_t stall_limit, int stop_pc = -1) {
  uint64_t last_progress = 0, ins_last = 0;
  for (uint64_t cyc = 0; cyc < cycles; cyc++) {
    int qn = random_io ? (rnd() % 4 == 0 ? rnd() % 4 : 0) : 0;
    if (random_io && rnd() % 29 == 0) { uint8_t b = rnd() % 3 == 0 ? 0 : (rnd() & rnd()); d->btn = b; m->btn = b; }
    d->qn = qn; d->mc = 1;
    if (getenv("TRACE") && cyc < 120) printf("c%llu pc=%04x op=%02x wait=%d acc=%02x sp=%02x\n", (unsigned long long)cyc, m->pc, m->ext_rom ? m->rom[m->pc] : m->flash[m->pc], m->wait, m->S(0x100), m->S(0x106));
    m->mc(qn);
    clk1(); d->mc = 0;
    for (int k = 1; k < PERIOD - 1; k++) clk1();
    if (!compare_all(cyc)) return false;
    clk1();
    if (R(overrun_q)) { printf("OVERRUN at machine cycle %llu: the sequencer did not finish in %d clocks\n", (unsigned long long)cyc, PERIOD); return false; }
    if (m->insns + m->irqs != ins_last) { ins_last = m->insns + m->irqs; last_progress = cyc; }
    if (stall_limit && cyc - last_progress > stall_limit) { reset_both(); last_progress = cyc; }
    if (stop_pc >= 0 && m->pc == stop_pc) return true;
  }
  return true;
}

int main(int argc, char** argv) {
  Verilated::commandArgs(argc, argv);
  d = new Vvmu_core; m = new Lc86;
  std::string mode = argc > 1 ? argv[1] : "selftest";
  d->clr = 0; d->inj_en = 0; d->inj_ok = 0; d->inj_date = 0; d->inj_time = 0;
  d->rom_we = 0; d->fl_we = 0; d->btn = 0; d->qn = 0; d->mc = 0; d->rst_n = 0; d->vx_a = 0;
  if (mode == "selftest") {
    FILE* f = fopen(argv[2], "rb"); if (!f) { printf("no rom\n"); return 2; } if (fread(m->rom, 1, 65536, f) < 1) return 2; fclose(f);
    if (argc > 3) { f = fopen(argv[3], "rb"); if (fread(m->flash, 1, 131072, f) < 1) return 2; fclose(f); }
    load_images(); reset_both();
    bool ok = run(200000, false, 0, 0x0FF0);
    ok &= compare_flash();
    printf("tb_vmu selftest: %s (%llu instructions, model pc %04x, flash[0..1] = %02x %02x)\n", ok ? "PASS" : "FAIL", (unsigned long long)m->insns, m->pc, m->flash[0], m->flash[1]);
    return !ok;
  }
  if (mode == "bios") {
    // a real firmware image and a card, scripted keys, VMU time from OCR: Vvmu_core bios <bios.bin> <card.vmu> <seconds> [--press T:MASK:DUR]... [--dumpend]
    FILE* f = fopen(argv[2], "rb"); if (!f || fread(m->rom, 1, 65536, f) < 1) { printf("no firmware\n"); return 2; } fclose(f);
    f = fopen(argv[3], "rb"); if (!f || fread(m->flash, 1, 131072, f) < 1) { printf("no card\n"); return 2; } fclose(f);
    double secs = atof(argv[4]); bool rtc = false; uint32_t rtc_d = 0, rtc_t = 0; struct P { double t, dur; int mask; }; std::vector<P> ps; bool dumpend = false;
    for (int i = 5; i < argc; i++) { std::string a = argv[i]; if (a == "--press") { P p; int mk; sscanf(argv[++i], "%lf:%x:%lf", &p.t, &mk, &p.dur); p.mask = mk; ps.push_back(p); } else if (a == "--dumpend") dumpend = true;
      else if (a == "--rtc") { unsigned dt, tm; sscanf(argv[i + 1], "%x", &dt); sscanf(argv[i + 2], "%x", &tm); i += 2; rtc = true; rtc_d = dt; rtc_t = tm; } }
    load_images(); reset_both();
    if (rtc) { d->inj_en = 1; d->inj_ok = 1; d->inj_date = rtc_d; d->inj_time = rtc_t; m->inj_en = m->inj_ok = true; m->inj_date = rtc_d; m->inj_time = rtc_t; }
    double t = 0, qacc = 0; uint64_t cyc = 0; bool ok = true; uint64_t ins_last = 0;
    bool buz_trace = getenv("BUZ_TRACE") != nullptr; int buz_q = 0; uint64_t buz_rise = 0;
    while (t < secs && ok) {
      uint8_t ocr = m->S(0x10E);
      double src = (ocr >> 4 & 3) == 0 ? 879236.0 : (ocr >> 4 & 3) == 2 ? 32768.0 : 6e6; double rate = src / (ocr & 0x80 ? 6 : 12);
      qacc += 32768.0 / rate; int qn = (int)qacc; qacc -= qn; if (qn > 15) qn = 15;
      uint8_t b = 0; for (auto& p : ps) if (t >= p.t && t < p.t + p.dur) b |= p.mask;
      d->btn = b; m->btn = b; d->qn = qn; d->mc = 1; m->mc(qn); clk1(); d->mc = 0;
      for (int k = 1; k < PERIOD - 1; k++) clk1();
      ok = compare_all(cyc); clk1();
      if (R(overrun_q)) { printf("OVERRUN at cycle %llu\n", (unsigned long long)cyc); ok = false; }
      if (buz_trace) {                                        // BUZ_TRACE=1: when the buzzer's output is configured (o_buz_en) and driven (o_buz), in machine cycles and VMU seconds
        int q = d->o_buz_en; if (q != buz_q) { printf("BUZ_EN %d at machine cycle %llu, t = %.4f s, pc %04x\n", q, (unsigned long long)cyc, t, m->pc); buz_q = q; }
        if (q && d->o_buz) buz_rise++;
      }
      t += 1.0 / rate; cyc++;
    }
    ok &= compare_flash();
    if (buz_trace) printf("BUZ driven high in %llu machine cycles\n", (unsigned long long)buz_rise);
    printf("tb_vmu bios: %s (%.2f s of VMU time, %llu machine cycles, %llu instructions, %llu interrupts; pc %04x, ext=%s)\n", ok ? "PASS" : "FAIL", t, (unsigned long long)m->cycles, (unsigned long long)m->insns, (unsigned long long)m->irqs, m->pc, m->ext_rom ? "ROM" : "flash");
    (void)dumpend; (void)ins_last;
    return !ok;
  }
  uint32_t seed = argc > 2 ? atoi(argv[2]) : 1; uint64_t cycles = argc > 3 ? atoll(argv[3]) : 200000;
  rng_s = seed * 2654435761u + 12345; for (int i = 0; i < 10; i++) rnd();
  const int dsfr[] = {0x100,0x101,0x102,0x103,0x104,0x105,0x106,0x107,0x108,0x109,0x10D,0x10E,0x110,0x111,0x112,0x113,0x114,0x115,0x118,0x11A,0x11B,0x11C,0x11D,
                      0x120,0x125,0x127,0x144,0x145,0x146,0x14C,0x14D,0x14E,0x154,0x15C,0x15F,0x163,0x164,0x165,0x166,0x17F,0x180,0x190,0x1A5,0x1B3};
  // Programs: blocks of 8-30 random instructions with forward-only branches, each ending with a jump to another block; the prologue at the reset
  // vector sets up interrupts and timers; the vectors acknowledge the flags and return.
  std::vector<int> blocks;
  auto gen_prog = [&](uint8_t* mem, int size, bool is_rom) {
    for (int i = 0; i < size; i++) mem[i] = rnd();
    blocks.clear();
    for (int a = 0x100; a < 0x6000; a += 0x40 + (rnd() % 4) * 0x10) blocks.push_back(a);
    auto emit = [&](int& pc, int op, int b1, int b2) { int len = Lc86::length_of(op); mem[pc] = op; if (len > 1) mem[pc + 1] = b1; if (len > 2) mem[pc + 2] = b2; pc += len; };
    int pc = 0;
    // reset entry: a jump past the vectors, where the prologue configures the interrupts and timers, then goes to a block
    emit(pc, 0x21, 0, 0x50); pc = 0x50;
    if (is_rom) {
      auto mov = [&](int addr, int v) { emit(pc, 0x22 | (addr >> 8), addr & 255, v); };
      mov(0x108, 0x80 | (rnd() & 0x03)); mov(0x109, rnd() & 0xFF); mov(0x111, rnd() % 4 == 0 ? rnd() & 0xFF : 0xF0 + rnd() % 16);
      mov(0x113, rnd() & 0xFF); mov(0x115, rnd() & 0xFF); mov(0x110, 0x80 | 0x40 | (rnd() & 0x37));
      mov(0x11B, rnd() & 0xFF); mov(0x11D, rnd() & 0xFF); mov(0x118, 0xC0 | (rnd() & 0x3F)); mov(0x17F, 0x41 | (rnd() & 0xBE)); mov(0x14D, rnd() % 3 ? 0 : rnd() & 0xFF);
      mov(0x14C, rnd() % 4 ? 0xFF : rnd() & 0xFF); mov(0x14E, 0x05 | (rnd() & 2)); mov(0x15F, rnd() & 0x30); mov(0x145, 0x80); mov(0x146, 0xBF); mov(0x11A, rnd() & 0xFF); mov(0x163, rnd() & 0x10);
    }
    emit(pc, 0x21, blocks[0] >> 8, blocks[0] & 255);
    for (int bi = 0; bi < (int)blocks.size(); bi++) {
      pc = blocks[bi];
      int n = 8 + rnd() % 23;
      for (int k = 0; k < n && pc < size - 8; k++) {
        int op;
        do op = rnd(); while (op == 0x01 && 0);          // any opcode
        int len = Lc86::length_of(op);
        int b1 = rnd(), b2 = rnd();
        bool dbit = Lc86::is_bitop(op);
        bool direct = (len >= 2) && (dbit || (op & 0x0F) == 2 || (op & 0x0F) == 3 || op == 0x22 || op == 0x23 || op == 0x32 || op == 0x33 || op == 0x42 || op == 0x43 || op == 0x52 || op == 0x53);
        int r = rnd() % 4;
        if (direct && r < 2) { int a = dsfr[rnd() % (sizeof dsfr / sizeof dsfr[0])]; if (dbit) op = (op & ~0x10) | ((a >> 8) << 4); else op = (op & ~1) | (a >> 8); b1 = a & 255; }
        else if (direct && r == 2) { b1 = rnd() % 0x60; if (dbit) op &= ~0x10; else op &= ~1; }
        bool rel1 = (op == 0x01 || op == 0x80 || op == 0x90 || (op >= 0x54 && op <= 0x57));
        bool rel2 = (len == 3 && ((op >= 0x31 && op <= 0x37) || (op >= 0x41 && op <= 0x47) || (op >= 0x52 && op <= 0x53) || Lc86::is_bitbr(op)));
        if (rel1) b1 = rnd() % 14; if (rel2) b2 = rnd() % 14;                       // forward only
        if (op == 0x10 || op == 0x11) { b1 = 3 + rnd() % 12; b2 = 0; }                // CALLR / BRF: forward
        int tb = blocks[rnd() % blocks.size()];
        if (op == 0x20 || op == 0x21) { b1 = tb >> 8; b2 = tb & 255; }
        if (Lc86::is_call12(op) || Lc86::is_jmp12(op)) { int t = blocks[rnd() % blocks.size()]; int pg = pc & 0xF000; if ((t & 0xF000) != pg) t = (t & 0xFFF) | pg; op = (op & 0xE8) | ((t >> 4) & 0x10) | ((t >> 8) & 7); b1 = t & 255; }
        if ((op == 0xA0 || op == 0xB0) && rnd() % 4) op = 0x00;                       // returns are rare
        if ((op == 0x30 || op == 0x40) && rnd() % 2) op = 0x00;
        emit(pc, op, b1, b2);
      }
      int tb = blocks[rnd() % blocks.size()];
      emit(pc, 0x21, tb >> 8, tb & 255);
    }
  };
  gen_prog(m->rom, 65536, true);
  gen_prog(m->flash, 65536, false);
  for (int i = 65536; i < 131072; i++) m->flash[i] = rnd();
  // the vectors acknowledge the flag of their source and return
  auto vec = [&](int v, int a1, int b1_, int a2, int b2_) {
    int pc = v; auto clr = [&](int addr, int bit) { m->rom[pc++] = 0xC8 | ((addr >> 8) << 4) | bit; m->rom[pc++] = addr & 255; };
    clr(a1, b1_); if (a2) clr(a2, b2_);
    m->rom[pc++] = 0xB0;
  };
  for (int v : {0x03, 0x0B, 0x33, 0x3B, 0x43}) { m->rom[v] = 0xB0; }
  vec(0x13, 0x110, 1, 0, 0); vec(0x1B, 0x17F, 1, 0x17F, 3); vec(0x23, 0x110, 3, 0, 0); vec(0x2B, 0x118, 1, 0x118, 3); vec(0x4B, 0x14E, 1, 0, 0);
  for (int v : {0x13, 0x1B, 0x23, 0x2B, 0x4B}) m->flash[v] = 0xB0;
  load_images(); reset_both();
  bool ok = run(cycles, true, 400);
  ok &= compare_flash();
  if (getenv("COVOUT")) { FILE* cf = fopen(getenv("COVOUT"), "ab"); for (int i = 0; i < 256; i++) fputc(m->opcount[i] ? 1 : 0, cf); fclose(cf); }
  { int n = 0; for (int i = 0; i < 256; i++) n += m->opcount[i] != 0; printf("opcodes executed: %d of 256\n", n); }
  printf("tb_vmu random seed %u: %s (%llu machine cycles, %llu instructions, %llu interrupts)\n", seed, ok ? "PASS" : "FAIL", (unsigned long long)m->cycles, (unsigned long long)m->insns, (unsigned long long)m->irqs);
  return !ok;
}
