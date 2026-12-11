// lc86_iss.h : the reference model ("instruction-set simulator") of the VMU core: the LC86 CPU of the Dreamcast Visual Memory Unit with its
// timers, base timer, interrupt controller, port 3 (buttons), XRAM / work RAM and the flash program protocol (docs/vmucore.md 2-3).
// Written from the public documentation (Comstedt's VMS pages, the reference emulator libElysianVMU's behaviour for the details the pages leave open);
// the RTL (rtl/vmu_core.sv) is checked against it instruction by instruction (sim/tb_vmu.cpp).
//
// TIME.  The model is driven by machine-cycle strobes: mc(qn) is one machine cycle of the CPU (the oscillator selected by OCR divided by 6 or 12)
// and qn is the number of 32.768 kHz quartz ticks that happened since the previous strobe (only the base timer uses it).  In one strobe:
//   1. the peripherals advance one cycle (timers, base timer, port 3) with the register values the previous instruction left;
//   2. if the CPU is not still busy with an earlier instruction (wait > 0, which counts the cycles an instruction takes beyond its first), it takes
//      an interrupt if one is eligible, or executes the next instruction (all its effects at once; wait = cycles - 1).
// An instruction's operands are therefore read before its own cycles pass.  HOLD (PCON bit 1) freezes everything but the wake-up by port 3.
#pragma once
#include <cstdint>
#include <cstring>
#include <vector>

struct Lc86 {
  // ---- memories
  uint8_t rom[65536];
  uint8_t flash[131072];
  uint8_t ram[2][256];
  uint8_t sfr[256];            // backing store of the special function registers 0x100..0x1FF (plain registers; counters live in the fields below)
  uint8_t xram[3][128];        // LCD frame buffer banks (address & 0x7F)
  uint8_t wram[512];           // the work RAM behind VTRBF
  // ---- CPU
  uint16_t pc;
  bool ext_rom;                // program source: true = ROM (EXT bit 0 = 0), false = flash bank 0
  int  ext_pend;               // 0 none; 1 = EXT write whose next instruction is a JMPF: the new source applies after it
  bool ext_new_rom;
  bool inhibit;                // no interrupt is taken at the next boundary (a write of IE / IP / PCON, a RETI)
  int  wait;                   // cycles of the current instruction still to pass
  // ---- peripherals
  uint8_t t0l, t0h, t1l, t1h;
  uint16_t t0pre;              // Timer 0 prescaler counter (cycles)
  uint16_t btc;                // base timer counter, 14 bits
  uint8_t wmad_lo; uint8_t wmad_hi;   // VRMAD1, VRMAD2 live in sfr[]
  int  prg;                    // flash program state: 0, 1, 2 = unlock sequence progress, 3 = unlocked, 4..130 = bytes written
  uint8_t btn;                 // buttons pressed (1 = pressed): up down left right A B mode sleep
  uint8_t btn_q;
  uint16_t intreq;             // latched requests (port 3)
  uint8_t istack[3];           // active handler (irq number + 1) at each priority 0 low, 1 high, 2 highest; 0 = none
  // the clock preset: the firmware asks for the date at every cold start (its RAM is not kept); when enabled, the values of a clock are written into its RAM the first time
  // the ROM reaches the instruction that tests "date set" (0x02AF: LD 0x031, in both known firmware versions), so that it goes on to the main menu
  bool inj_en = false, inj_ok = false, inj_done = false; uint32_t inj_date = 0, inj_time = 0;
  uint64_t cycles;             // machine cycles since reset
  uint64_t insns;
  uint64_t irqs;
  uint32_t opcount[256];
  uint32_t rdcnt[512], wrcnt[512];     // accesses to each data address (for the bring-up with a real firmware)
  uint64_t qticks;

  enum { A_ACC=0x100, A_PSW=0x101, A_B=0x102, A_C=0x103, A_TRL=0x104, A_TRH=0x105, A_SP=0x106, A_PCON=0x107, A_IE=0x108, A_IP=0x109,
         A_EXT=0x10D, A_OCR=0x10E, A_T0CON=0x110, A_T0PRR=0x111, A_T0L=0x112, A_T0LR=0x113, A_T0H=0x114, A_T0HR=0x115,
         A_T1CNT=0x118, A_T1LC=0x11A, A_T1L=0x11B, A_T1HC=0x11C, A_T1H=0x11D, A_MCR=0x120, A_XBNK=0x125, A_VCCR=0x127,
         A_P1=0x144, A_P1DDR=0x145, A_P1FCR=0x146, A_P3=0x14C, A_P3DDR=0x14D, A_P3INT=0x14E, A_FPR=0x154, A_P7=0x15C, A_ISL=0x15F,
         A_VSEL=0x163, A_VRMAD1=0x164, A_VRMAD2=0x165, A_VTRBF=0x166, A_BTCR=0x17F };
  uint8_t& S(int a) { return sfr[a & 0xFF]; }
  uint8_t S(int a) const { return sfr[a & 0xFF]; }

  Lc86() { memset(rom, 0, sizeof rom); memset(flash, 0xFF, sizeof flash); reset(); }

  void reset() {
    memset(ram, 0, sizeof ram); memset(sfr, 0, sizeof sfr); memset(xram, 0, sizeof xram); memset(wram, 0, sizeof wram);
    pc = 0; ext_rom = true; ext_pend = 0; ext_new_rom = true; inhibit = false; wait = 0;
    t0l = t0h = t1l = t1h = 0; t0pre = 0; btc = 0; prg = 0; btn = 0; btn_q = 0; intreq = 0; memset(istack, 0, sizeof istack);
    inj_done = false;
    cycles = insns = qticks = irqs = 0; memset(opcount, 0, sizeof opcount); memset(rdcnt, 0, sizeof rdcnt); memset(wrcnt, 0, sizeof wrcnt);
    S(A_SP) = 0x7F; S(A_P7) = 0x02;
    S(A_P1FCR) = 0xBF; S(A_P3INT) = 0xFD; S(A_ISL) = 0xC0; S(A_VSEL) = 0xFC; S(A_BTCR) = 0x41;      // the reset values of the hardware manual (as the reference emulators use)
  }

  // ---------------------------------------------------------------- memory access
  bool xram_ok(int addr) const {
    if (S(A_VCCR) & 0x40) return false;
    int bank = S(A_XBNK) & 3;
    int a = addr;
    if (bank != 2) return (a & 0x0F) < 0x0C;
    return a <= 0x18B || (a >= 0x190 && a <= 0x19B) || (a >= 0x1A0 && a <= 0x1A3) || (a >= 0x1B0 && a <= 0x1B3);
  }
  int rambk() const { return (S(A_PSW) >> 1) & 1; }
  static int parity(uint8_t v) { v ^= v >> 4; v ^= v >> 2; v ^= v >> 1; return v & 1; }
  uint8_t p3_value() const {
    // P3DDR | ~P3 latch | ~pressed : a pressed key reads 0 only on a pin that is an input with its latch at 1
    return S(A_P3DDR) | (uint8_t)~S(A_P3) | (uint8_t)~btn;
  }
  uint16_t wmad() const { return ((S(A_VRMAD2) & 1) << 8) | S(A_VRMAD1); }
  void wmad_inc() { if (!++S(A_VRMAD1)) S(A_VRMAD2) ^= 1; }

  // a read with its side effects (the VTRBF auto-increment)
  uint8_t rd(int a) {
    a &= 0x1FF; rdcnt[a]++;
    if (a < 0x100) return ram[rambk()][a];
    if (a >= 0x180) return xram_ok(a) ? xram[(S(A_XBNK) & 3)][a & 0x7F] : 0xFF;
    switch (a) {
      case A_P1DDR: case A_P1FCR: case A_P3DDR: case A_MCR: case A_VCCR: return 0xFF;
      case 0x116: case 0x117: case 0x119: case 0x11E: case 0x11F: return 0xFF;
      case A_VTRBF: { uint8_t v = wram[wmad()]; if (S(A_VSEL) & 0x10) wmad_inc(); return v; }
      case A_T0L: return t0l; case A_T0H: return t0h; case A_T1L: return t1l; case A_T1H: return t1h;
      case A_EXT: return S(a) | 0xF0;
      case A_VRMAD2: return 0xFE | (S(a) & 1);
      case A_P1: return 0;
      case A_P3: return p3_value();
      case A_XBNK: return 0xFC | S(a);
      case A_P7: return 0xF0 | S(a);
      case A_PCON: return 0xFC | S(a);
      case A_OCR: return 0x4C | S(a);
      case A_PSW: return (S(a) & ~1) | parity(S(A_ACC));
      default: return S(a);
    }
  }
  // the value without the auto-increment (the operand of ST, XCH)
  uint8_t view(int a) { a &= 0x1FF; if (a == A_VTRBF) return wram[wmad()]; return rd(a); }
  // a read-modify-write instruction reads the latch, not the pin
  uint8_t rdl(int a) {
    a &= 0x1FF;
    switch (a) {
      case A_VTRBF: return view(a);
      case A_T1L: case A_T1H: case A_P1: case A_P3: case A_P7: case A_EXT: return S(a);
      default: return rd(a);
    }
  }
  static bool t1_high_running(uint8_t c) { return (c & 0x20) ? (c & 0x40) != 0 : (c & 0x80) != 0; }

  void wr(int a, uint8_t v) {
    a &= 0x1FF; wrcnt[a]++;
    if (a < 0x100) { ram[rambk()][a] = v; return; }
    if (a >= 0x180) { if (xram_ok(a)) xram[(S(A_XBNK) & 3)][a & 0x7F] = v; return; }
    switch (a) {
      case A_VTRBF: wram[wmad()] = v; if (S(A_VSEL) & 0x10) wmad_inc(); return;
      case A_VRMAD2: S(a) = v & 1; return;
      case A_EXT: {
        bool nr = !(v & 1);
        if (nr != ext_rom || ext_pend) {
          // the instruction after the write is fetched from the old source; if it is a JMPF the new source applies after it
          uint8_t nxt = ext_rom ? rom[pc] : flash[pc];
          if (nr != ext_rom) { if (nxt == 0x21) { ext_pend = 1; ext_new_rom = nr; } else { ext_rom = nr; ext_pend = 0; } }
        }
        S(a) = v; return;
      }
      case A_XBNK: if ((v & 3) == 3) return; S(a) = v & 3; return;
      case A_PSW: S(a) = v; return;
      case A_T0PRR: S(a) = v; t0pre = 0; return;
      case A_T0CON: S(a) = v; if (!(v & 0x40)) t0l = S(A_T0LR); if (!(v & 0x80)) t0h = S(A_T0HR); return;
      case A_T0LR: S(a) = v; if (!(S(A_T0CON) & 0x40)) t0l = v; return;
      case A_T0HR: S(a) = v; if (!(S(A_T0CON) & 0x80)) t0h = v; return;
      case A_T0L: S(a) = v; if (!(S(A_T0CON) & 0x40)) t0l = v; return;
      case A_T0H: S(a) = v; if (!(S(A_T0CON) & 0x80)) t0h = v; return;
      case A_T1CNT: S(a) = v; if (!(v & 0x40)) t1l = S(A_T1L); if (!t1_high_running(v)) t1h = S(A_T1H); return;
      case A_T1L: S(a) = v; if (!(S(A_T1CNT) & 0x40)) t1l = v; return;       // T1LR (the same address)
      case A_T1H: S(a) = v; if (!t1_high_running(S(A_T1CNT))) t1h = v; return;
      case A_BTCR: S(a) = v; if (!(v & 0x40)) btc = 0; return;
      case A_IE: case A_IP: case A_PCON: S(a) = v; inhibit = true; return;
      default: S(a) = v; return;
    }
  }

  // ---------------------------------------------------------------- stack and addressing
  void push(uint8_t v) { S(A_SP)++; ram[0][S(A_SP)] = v; }
  uint8_t pop() { uint8_t v = ram[0][S(A_SP)]; S(A_SP)--; return v; }
  int ind(int mode) {
    int cell = mode | ((S(A_PSW) & 0x18) >> 1);
    return ram[rambk()][cell] | ((mode & 2) << 7);
  }
  uint8_t fetch(int off) { uint16_t a = pc + off; return ext_rom ? rom[a] : flash[a]; }
  uint8_t prog(uint16_t a) { return ext_rom ? rom[a] : flash[a]; }

  // ---------------------------------------------------------------- the instruction set
  // CALL a12 is 0x08-0x0F and 0x18-0x1F, JMP a12 0x28-0x2F and 0x38-0x3F (bit 4 is a11); the bit instructions BPC 0x48-0x4F / 0x58-0x5F, BP 0x68.., BN 0x88.., NOT1 0xA8.., CLR1 0xC8.., SET1 0xE8..
  static bool is_call12(uint8_t op) { return (op & 0xE8) == 0x08; }
  static bool is_jmp12(uint8_t op) { return (op & 0xE8) == 0x28; }
  static bool is_bitop(uint8_t op) { return op >= 0x40 && (op & 8); }
  static bool is_bitbr(uint8_t op) { return is_bitop(op) && ((op & 0xE0) == 0x40 || (op & 0xE0) == 0x60 || (op & 0xE0) == 0x80); }
  static int length_of(uint8_t op) {
    if (is_bitop(op)) return is_bitbr(op) ? 3 : 2;          // BPC BP BN take a relative byte; NOT1 CLR1 SET1 do not
    if (is_call12(op) || is_jmp12(op)) return 2;
    switch (op) {
      case 0x00: case 0x30: case 0x40: case 0x50: case 0x51: case 0xA0: case 0xB0: case 0xC0: case 0xC1: case 0xD0: case 0xE0: case 0xF0: return 1;
      case 0x10: case 0x11: case 0x20: case 0x21: case 0x22: case 0x23: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
      case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: case 0x52: case 0x53: return 3;
      case 0x24: case 0x25: case 0x26: case 0x27: case 0x54: case 0x55: case 0x56: case 0x57: case 0x01: case 0x80: case 0x90: return 2;
    }
    if ((op & 0x0C) == 0x04) return 1;                       // the @Ri forms (0x24/34/44/54 were taken above)
    return 2;                                                // #i8 and d9 forms
  }
  static int cycles_of(uint8_t op) {
    if (op == 0x30 || op == 0x40) return 7;
    if (op == 0x10 || op == 0x11) return 4;
    if (is_call12(op) || is_jmp12(op)) return 2;
    if (is_bitop(op)) return is_bitbr(op) ? 2 : 1;
    switch (op) {
      case 0x01: case 0x20: case 0x21: case 0xA0: case 0xB0: case 0xC1: case 0x50: case 0x51: case 0x22: case 0x23: case 0x60: case 0x61: case 0x70: case 0x71:
      case 0x80: case 0x90: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46:
      case 0x47: case 0x52: case 0x53: case 0x54: case 0x55: case 0x56: case 0x57: return 2;
    }
    return 1;
  }
  static bool valid(uint8_t) { return true; }

  void alu(uint8_t op, uint8_t b) {
    int a = S(A_ACC), c = (S(A_PSW) >> 7) & 1;
    int r, ac, cy, ov;
    int8_t sa = (int8_t)a, sb = (int8_t)b;
    int sr;
    switch (op & 0xF0) {
      case 0x80: r = a + b; ac = ((a & 15) + (b & 15)) > 15; cy = r > 255; sr = sa + sb; break;
      case 0x90: r = a + b + c; ac = ((a & 15) + (b & 15) + c) > 15; cy = r > 255; sr = sa + sb + c; break;
      case 0xA0: r = a - b; ac = ((a & 15) - (b & 15)) < 0; cy = r < 0; sr = sa - sb; break;
      default:   r = a - b - c; ac = ((a & 15) - (b & 15) - c) < 0; cy = r < 0; sr = sa - sb - c; break;
    }
    ov = sr < -128 || sr > 127;
    uint8_t p = S(A_PSW) & ~0xC4; p |= (cy << 7) | (ac << 6) | (ov << 2);
    S(A_ACC) = (uint8_t)r; S(A_PSW) = p;
  }
  // BE / BNE style compare: the left value, the right value; CY = left < right
  void cmp_cy(uint8_t l, uint8_t r) { S(A_PSW) = (S(A_PSW) & 0x7F) | ((l < r) << 7); }

  static int bin2(int b) { return (b >> 4 & 15) * 10 + (b & 15); }
  void inject_clock() {
    int cc = inj_date >> 24 & 255, yy = inj_date >> 16 & 255, mo = inj_date >> 8 & 255, dd = inj_date & 255;
    int hh = inj_time >> 16 & 255, mi = inj_time >> 8 & 255, ss = inj_time & 255;
    int year = bin2(cc) * 100 + bin2(yy);
    bool leap = bin2(yy) == 0 ? (bin2(cc) & 3) == 0 : (bin2(yy) & 3) == 0;
    uint8_t* r = ram[0];
    r[0x10] = cc; r[0x11] = yy; r[0x12] = mo; r[0x13] = dd; r[0x14] = hh; r[0x15] = mi; r[0x16] = ss;
    r[0x17] = year >> 8; r[0x18] = year & 255; r[0x19] = bin2(mo); r[0x1A] = bin2(dd); r[0x1B] = bin2(hh); r[0x1C] = bin2(mi); r[0x1D] = bin2(ss);
    r[0x1E] = 0; r[0x1F] = leap; r[0x31] = 0xFF; r[0x50] = (year >> 2) >> 8 & 255; r[0x51] = (year >> 2) & 255;
    inj_done = true;
  }
  // one instruction; returns its cycle count
  int exec() {
    if (inj_en && inj_ok && !inj_done && ext_rom && pc == 0x02AF && rom[0x02AF] == 0x02 && rom[0x02B0] == 0x31) inject_clock();
    uint8_t op = fetch(0);
    uint8_t b1 = fetch(1), b2 = fetch(2);
    int len = length_of(op), cc = cycles_of(op);
    uint16_t next = pc + len;
    int d9 = ((op & 1) << 8) | b1;                 // direct address of the d9 forms (the opcode's bit 0)
    int bd9 = ((op >> 4 & 1) << 8) | b1;           // direct address of the bit forms (the opcode's bit 4)
    int bit = op & 7;
    auto rel = [&](uint8_t r) { return (uint16_t)(next + (int8_t)r); };
    pc = next;
    insns++; opcount[op]++;
    if (is_call12(op)) { push(pc & 255); push(pc >> 8); pc = (pc & 0xF000) | ((op & 0x10) << 7) | ((op & 7) << 8) | b1; return cc; }
    if (is_jmp12(op)) { pc = (pc & 0xF000) | ((op & 0x10) << 7) | ((op & 7) << 8) | b1; return cc; }
    switch (op) {
      case 0x00: break;
      case 0x01: pc = rel(b1); break;
      case 0x02: case 0x03: S(A_ACC) = rd(d9); break;
      case 0x04: case 0x05: case 0x06: case 0x07: S(A_ACC) = rd(ind(op & 3)); break;
      case 0x10: { uint16_t t = (uint16_t)(pc - 1 + (b1 | b2 << 8)); push(pc & 255); push(pc >> 8); pc = t; break; }     // CALLR
      case 0x11: pc = (uint16_t)(pc - 1 + (b1 | b2 << 8)); break;                                                           // BRF
      case 0x12: case 0x13: wr(d9, view(A_ACC)); break;
      case 0x14: case 0x15: case 0x16: case 0x17: wr(ind(op & 3), view(A_ACC)); break;
      case 0x20: push(pc & 255); push(pc >> 8); pc = b1 << 8 | b2; break;
      case 0x21: pc = b1 << 8 | b2; if (ext_pend) { ext_rom = ext_new_rom; ext_pend = 0; } break;
      case 0x22: case 0x23: wr(d9, b2); break;
      case 0x24: case 0x25: case 0x26: case 0x27: wr(ind(op & 3), b1); break;
      case 0x30: { unsigned t = (S(A_C) | S(A_ACC) << 8) * S(A_B); S(A_C) = t & 255; S(A_ACC) = t >> 8 & 255; S(A_B) = t >> 16 & 255;
                   S(A_PSW) = (S(A_PSW) & ~0x84) | ((t > 65535) << 2); break; }
      case 0x31: { uint8_t a = S(A_ACC); cmp_cy(a, b1); if (a == b1) pc = rel(b2); break; }
      case 0x32: case 0x33: { uint8_t a = S(A_ACC), m = rd(d9); b1 = b1; cmp_cy(a, m); if (a == m) pc = rel(b2); break; }
      case 0x34: case 0x35: case 0x36: case 0x37: { uint8_t m = rd(ind(op & 3)); cmp_cy(m, b1); if (m == b1) pc = rel(b2); break; }
      case 0x40: { unsigned dv = S(A_B);
                   if (dv) { unsigned v = S(A_C) | S(A_ACC) << 8; unsigned q = v / dv, r = v % dv; S(A_B) = r; S(A_C) = q & 255; S(A_ACC) = q >> 8 & 255; }
                   else { S(A_B) = S(A_C); S(A_C) = 0xFF; S(A_ACC) = 0xFF; }
                   S(A_PSW) = (S(A_PSW) & ~0x84) | ((dv == 0) << 2); break; }
      case 0x41: { uint8_t a = S(A_ACC); cmp_cy(a, b1); if (a != b1) pc = rel(b2); break; }
      case 0x42: case 0x43: { uint8_t a = S(A_ACC), m = rd(d9); cmp_cy(a, m); if (a != m) pc = rel(b2); break; }
      case 0x44: case 0x45: case 0x46: case 0x47: { uint8_t m = rd(ind(op & 3)); cmp_cy(m, b1); if (m != b1) pc = rel(b2); break; }
      case 0x50: S(A_ACC) = flash[((S(A_FPR) & 1) << 16) | S(A_TRH) << 8 | S(A_TRL)]; break;                               // LDF
      case 0x51: stf(); break;                                                                                              // STF
      case 0x52: case 0x53: { uint8_t v = rdl(d9) - 1; wr(d9, v); if (v) pc = rel(b2); break; }
      case 0x54: case 0x55: case 0x56: case 0x57: { int a = ind(op & 3); uint8_t v = rdl(a) - 1; wr(a, v); if (v) pc = rel(b1); break; }
      case 0x60: case 0x61: push(rd(d9)); break;
      case 0x62: case 0x63: wr(d9, rdl(d9) + 1); break;
      case 0x64: case 0x65: case 0x66: case 0x67: { int a = ind(op & 3); wr(a, rdl(a) + 1); break; }
      case 0x70: case 0x71: wr(d9, pop()); break;
      case 0x72: case 0x73: wr(d9, rdl(d9) - 1); break;
      case 0x74: case 0x75: case 0x76: case 0x77: { int a = ind(op & 3); wr(a, rdl(a) - 1); break; }
      case 0x80: if (!S(A_ACC)) pc = rel(b1); break;
      case 0x90: if (S(A_ACC)) pc = rel(b1); break;
      case 0xA0: pc = pop() << 8; pc |= pop(); break;                                                                       // RET
      case 0xB0: pc = pop() << 8; pc |= pop(); reti(); break;                                                               // RETI
      case 0xC0: { uint8_t v = S(A_ACC); S(A_ACC) = v >> 1 | v << 7; break; }
      case 0xC1: S(A_ACC) = prog((uint16_t)((S(A_TRH) << 8 | S(A_TRL)) + S(A_ACC))); break;                                // LDC
      case 0xD0: { uint8_t v = S(A_ACC), c = S(A_PSW) >> 7 & 1; S(A_PSW) = (S(A_PSW) & 0x7F) | (v & 1) << 7; S(A_ACC) = v >> 1 | c << 7; break; }
      case 0xE0: { uint8_t v = S(A_ACC); S(A_ACC) = v << 1 | v >> 7; break; }
      case 0xF0: { uint8_t v = S(A_ACC), c = S(A_PSW) >> 7 & 1; S(A_PSW) = (S(A_PSW) & 0x7F) | (v & 0x80); S(A_ACC) = v << 1 | c; break; }
      case 0x81: case 0x91: case 0xA1: case 0xB1: alu(op, b1); break;
      case 0x82: case 0x83: case 0x92: case 0x93: case 0xA2: case 0xA3: case 0xB2: case 0xB3: alu(op, rd(d9)); break;
      case 0x84: case 0x85: case 0x86: case 0x87: case 0x94: case 0x95: case 0x96: case 0x97:
      case 0xA4: case 0xA5: case 0xA6: case 0xA7: case 0xB4: case 0xB5: case 0xB6: case 0xB7: alu(op, rd(ind(op & 3))); break;
      case 0xC2: case 0xC3: { uint8_t a = S(A_ACC), m = view(d9); S(A_ACC) = m; wr(d9, a); break; }
      case 0xC4: case 0xC5: case 0xC6: case 0xC7: { int ad = ind(op & 3); uint8_t a = S(A_ACC), m = view(ad); S(A_ACC) = m; wr(ad, a); break; }
      case 0xD1: S(A_ACC) |= b1; break;   case 0xD2: case 0xD3: S(A_ACC) |= rd(d9); break;
      case 0xD4: case 0xD5: case 0xD6: case 0xD7: S(A_ACC) |= rd(ind(op & 3)); break;
      case 0xE1: S(A_ACC) &= b1; break;   case 0xE2: case 0xE3: S(A_ACC) &= rd(d9); break;
      case 0xE4: case 0xE5: case 0xE6: case 0xE7: S(A_ACC) &= rd(ind(op & 3)); break;
      case 0xF1: S(A_ACC) ^= b1; break;   case 0xF2: case 0xF3: S(A_ACC) ^= rd(d9); break;
      case 0xF4: case 0xF5: case 0xF6: case 0xF7: S(A_ACC) ^= rd(ind(op & 3)); break;
      default:
        if ((op & 0xE8) == 0x48) {                                                                       // BPC (0x48-0x4F, 0x58-0x5F)
          uint8_t v = rdl(bd9);
          if (v & (1 << bit)) { wr(bd9, v & ~(1 << bit)); pc = rel(b2); }
        } else if ((op & 0xE8) == 0x68) { if (rd(bd9) & (1 << bit)) pc = rel(b2); }                      // BP
        else if ((op & 0xE8) == 0x88) { if (!(rd(bd9) & (1 << bit))) pc = rel(b2); }                     // BN
        else if ((op & 0xE8) == 0xA8) wr(bd9, rdl(bd9) ^ (1 << bit));                                    // NOT1
        else if ((op & 0xE8) == 0xC8) wr(bd9, rdl(bd9) & ~(1 << bit));                                   // CLR1
        else if ((op & 0xE8) == 0xE8) wr(bd9, rdl(bd9) | (1 << bit));                                    // SET1
        break;
    }
    return cc;
  }

  void stf() {
    uint16_t a16 = S(A_TRH) << 8 | S(A_TRL); uint8_t acc = S(A_ACC), fpr = S(A_FPR);
    if (S(A_EXT) & 1) return;                                       // only the ROM's code programs the flash
    if (fpr & 2) {
      if (prg == 0) { if (a16 == 0x5555 && acc == 0xAA) prg = 1; }
      else if (prg == 1) prg = (a16 == 0x2AAA && acc == 0x55) ? 2 : 0;
      else if (prg == 2) prg = (a16 == 0x5555 && acc == 0xA0) ? 3 : 0;
      else prg = 0;
    } else if (prg < 3) prg = 0;
    else {
      uint32_t fa = a16 | (uint32_t)(fpr & 1) << 16;
      if (prg == 3 && (fa & 0x7F)) prg = 0;
      else { flash[fa] = acc; if (++prg == 3 + 128) prg = 0; }
    }
  }

  // ---------------------------------------------------------------- interrupts
  void reti() {
    for (int p = 2; p >= 0; p--) if (istack[p]) { istack[p] = 0; break; }
    inhibit = true;
  }
  // pending sources: bit i of the result: 3 INT2/T0L (0x13), 4 INT3/base timer (0x1B), 5 T0H (0x23), 6 T1 (0x2B), 10 P3 (0x4B)
  uint16_t pending() const {
    uint16_t p = intreq;
    uint8_t btcr = S(A_BTCR), t0 = S(A_T0CON), t1 = S(A_T1CNT);
    if ((btcr & 3) == 3 || (btcr & 12) == 12) p |= 1 << 4;
    if ((t0 & 3) == 3) p |= 1 << 3;
    if ((t0 & 12) == 12) p |= 1 << 5;
    if ((t1 & 3) == 3 || (t1 & 12) == 12) p |= 1 << 6;
    return p;
  }
  uint16_t enabled_at(int prio) const {       // prio 1 high, 0 low
    uint16_t m = 0;
    if (!(S(A_IE) & 0x80)) return 0;
    uint8_t ip = S(A_IP);
    auto bitv = [&](int ipbit, int irq) { if (((ip >> ipbit) & 1) == prio) m |= 1 << irq; };
    bitv(7, 10); bitv(3, 6); bitv(2, 5); bitv(1, 4); bitv(0, 3);
    return m;
  }
  // the interrupt to take: irq number, priority; -1 = none
  int select(int* prio) const {
    uint16_t pend = pending();
    if (!pend) return -1;
    bool active = istack[0] || istack[1] || istack[2];
    for (int p = active ? 2 : 1; p >= 0; p--) {
      if (istack[p]) break;
      if (p == 2) continue;                        // INT0 / INT1 (the highest level) have no source here
      uint16_t el = enabled_at(p) & pend;
      for (int i = 0; i < 16; i++) if (el >> i & 1) { *prio = p; return i; }
    }
    return -1;
  }
  static uint16_t vector_of(int irq) { switch (irq) { case 3: return 0x13; case 4: return 0x1B; case 5: return 0x23; case 6: return 0x2B; case 10: return 0x4B; } return 0; }

  // ---------------------------------------------------------------- time
  static int rate1(uint8_t btcr) {
    switch (btcr & 0xB0) { case 0x00: case 0x80: return 0x20; case 0x10: case 0x90: return 0x80; case 0x20: return 0x200; case 0x30: return 0x800;
                           case 0xA0: return 2; case 0xB0: return 8; }
    return 0;
  }
  static int adv8(uint8_t& v, int ticks, uint8_t reload) {     // returns the number of overflows
    if (!ticks) return 0;
    int to = 256 - v;
    if (ticks < to) { v += ticks; return 0; }
    ticks -= to; int period = 256 - reload;
    int n = 1 + ticks / period; v = (uint8_t)(reload + ticks % period); return n;
  }
  void tick_periph(int qn) {
    // Timer 0: the prescaler counts machine cycles, one tick every (256 - T0PRR) of them
    int scale = 256 - S(A_T0PRR); int pticks = 0;
    if (++t0pre >= scale) { t0pre = 0; pticks = 1; }
    // base timer
    uint8_t btcr = S(A_BTCR);
    if (btcr & 0x40) {
      int src = (S(A_ISL) >> 4) & 3, el = src == 1 ? 1 : src == 3 ? pticks : qn;
      if (el) {
        unsigned cur = btc, nxt = cur + el; int r1 = rate1(btcr), r0 = (btcr & 0x80) ? 0x40 : 0x4000;
        if (r1 && cur / r1 < nxt / r1) S(A_BTCR) |= 0x08;
        if (cur / r0 < nxt / r0) S(A_BTCR) |= 0x02;
        btc = nxt & 0x3FFF;
      }
    }
    // Timer 0 counters
    if (pticks) {
      uint8_t& c = S(A_T0CON);
      bool lrun = c & 0x40, hrun = c & 0x80, luse = !(c & 0x10);
      bool done = false;
      if (c & 0x20) {                                                 // 16 bits
        if (!lrun || !luse) done = true;
        else if (hrun) {
          unsigned v = t0h << 8 | t0l;
          if (v == 0xFFFF) { v = S(A_T0HR) << 8 | S(A_T0LR); c |= 0x0A; } else v++;
          t0l = v & 255; t0h = v >> 8; done = true;
        } else if (t0h != 0xFF) { t0l++; done = true; }
      }
      if (!done) {
        if (lrun && luse && adv8(t0l, 1, S(A_T0LR))) c |= 0x02;
        if (hrun && adv8(t0h, 1, S(A_T0HR))) c |= 0x08;
      }
    }
    // Timer 1: one tick per machine cycle
    {
      uint8_t& c = S(A_T1CNT);
      bool lrun = c & 0x40, hrun = c & 0x80, lng = c & 0x20;
      if (lng) {
        if (lrun) {
          int ticks = hrun ? 1 : 2;
          int lo = adv8(t1l, ticks, S(A_T1L)), hi = adv8(t1h, lo, S(A_T1H));
          { if (lo) c |= 0x02; if (hi) c |= 0x08; }
        }
      } else {
        if (lrun && adv8(t1l, 1, S(A_T1L))) c |= 0x02;
        if (hrun && adv8(t1h, 1, S(A_T1H))) c |= 0x08;
      }
    }
    // port 3: a newly pressed key raises the interrupt when P32INT allows it (and breaks HOLD)
    uint8_t newly = btn & ~btn_q; btn_q = btn;
    if (newly && (S(A_P3DDR) != 0xFF) && (S(A_P3INT) & 4)) {
      S(A_P3INT) |= 2; S(A_PCON) &= ~2;
      if (S(A_P3INT) & 1) intreq |= 1 << 10;
    }
  }

  // one machine-cycle strobe (see the top of the file)
  void mc(int qn = 0) {
    cycles++; qticks += qn;
    if (S(A_PCON) & 2) {                                   // HOLD: nothing runs; only a key can wake it
      uint8_t newly = btn & ~btn_q; btn_q = btn;
      if (newly && (S(A_P3DDR) != 0xFF) && (S(A_P3INT) & 4)) { S(A_P3INT) |= 2; S(A_PCON) &= ~2; if (S(A_P3INT) & 1) intreq |= 1 << 10; }
      return;
    }
    tick_periph(qn);
    if (wait > 0) { wait--; return; }
    int prio = 0, irq = -1;
    if (inhibit) inhibit = false; else irq = select(&prio);
    if (irq >= 0) {
      irqs++; intreq &= ~(1 << irq); istack[prio] = irq + 1;
      push(pc & 255); push(pc >> 8); pc = vector_of(irq); S(A_PCON) &= ~1;
      wait = 1; return;
    }
    if (S(A_PCON) & 1) return;                             // HALT
    wait = exec() - 1;
  }

  uint8_t acc() const { return S(A_ACC); }
};
