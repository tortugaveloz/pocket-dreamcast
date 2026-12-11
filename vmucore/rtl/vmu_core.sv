// vmu_core : the LC86 CPU of the Dreamcast Visual Memory Unit with its peripherals (docs/vmucore.md).  One clock.
//
// The machine-cycle strobe `mc` (from vmu_clk, the oscillator selected by OCR divided by 6 or 12; a few hundred kHz at most, so tens of clocks between
// strobes) starts a cycle in which the peripherals advance one step at once (the registered values of the previous cycle), and on the next clock the CPU
// either counts down the cycles of the instruction it is in (an instruction has all its effects at its first cycle and then takes cycles - 1 more), takes
// an interrupt, or runs the next instruction in a few dozen clocks.  The reference model sim/lc86_iss.h does exactly that; sim/tb_vmu.cpp compares
// the two after every instruction.
module vmu_core (
    input  logic        clk,
    input  logic        rst_n,
    input  logic        clr,               // with rst_n low: sweep the RAMs, the XRAM and the SFR file to zero (512 clocks; the Pocket's Load Game: the next game starts as at power-on)
    input  logic        mc,                // machine-cycle strobe (one clock)
    input  logic [3:0]  qn,                // 32.768 kHz quartz ticks since the previous strobe
    input  logic [7:0]  btn,               // 1 = pressed: up down left right A B mode sleep (P3 bits 0..7)
    // the clock preset (see sim/lc86_iss.h): the Pocket's date and time, written into the firmware's RAM the first time it asks whether the date is set
    input  logic        inj_en,
    input  logic        inj_ok,
    input  logic [31:0] inj_date,          // BCD YYYYMMDD
    input  logic [31:0] inj_time,          // BCD 00HHMMSS
    // the ROM (64 KB) and the flash (128 KB) as 32-bit words: written by the Pocket's loader, the flash read back to be saved
    input  logic        rom_we,
    input  logic [13:0] rom_wa,
    input  logic [31:0] rom_wd,
    input  logic        fl_we,
    input  logic [14:0] fl_a,              // the loader's word address (one port: a word is written or read at it)
    input  logic [31:0] fl_wd,
    output logic [31:0] fl_rd,
    // the LCD's XRAM for the video side
    input  logic        clk_v,
    input  logic [8:0]  vx_a,              // {bank, address & 0x7F}
    output logic [7:0]  vx_q,
    // peripherals' outputs
    output logic [7:0]  o_ocr,             // clock selection for vmu_clk
    output logic        o_lcd_on,          // VCCR bit 7 and MCR bit 3
    output logic        o_buz,             // the piezo's drive (T1 pulse output on P1.7), 1 = high
    output logic        o_buz_en,          // the output is configured as the buzzer (P1DDR.7, P1FCR.7, latch low, T1 8-bit, T1L running)
    output logic        o_overrun,         // sticky: a strobe came while the CPU was still working (the clock is too fast for the instruction sequencer)
    // trace for the bench
    output logic        o_retire,          // an instruction or an interrupt entry finished
    output logic        o_retire_irq
);
  // ------------------------------------------------------------------ registers
  logic [15:0] pc;
  logic [7:0]  acc, psw, regb, regc, trl, trh, sp, pcon, ie, ip, ext, ocr;
  logic [7:0]  t0con, t0prr, t0lr, t0hr, t0l, t0h, t1cnt, t1lr, t1hr, t1l, t1h;
  logic [7:0]  xbnk, vccr, mcr, p1, p1ddr, p1fcr, p3, p3ddr, p3int, fpr, p7, isl, vsel, vrmad1, btcr;
  logic        vrmad2;
  logic [7:0]  gen [0:127];                // every other SFR address keeps what was written (and the write-only registers' data)
  logic [8:0]  t0pre;
  logic [13:0] btc;
  logic [7:0]  btn_q;
  logic        intreq10;
  logic [1:0]  ist;                        // active handlers: [1] high, [0] low
  logic        inhibit;
  logic        ext_rom, ext_pend, ext_new_rom;
  logic [7:0]  prg;                        // flash program state (0..2 unlock progress, 3 unlocked, 4..130 bytes written)
  logic [7:0]  wait_cnt;
  logic        go;

  assign o_ocr = ocr;
  assign o_buz_en = p1ddr[7] & p1fcr[7] & ~p1[7] & ~t1cnt[5] & t1cnt[6];
  assign o_buz = o_buz_en & (t1l >= gen[7'h1A]);
  assign o_lcd_on = vccr[7] & mcr[3];

  // ------------------------------------------------------------------ memories
  logic [7:0] ram [0:511];                 // two banks of 256 bytes; the stack lives in bank 0
  logic [7:0] xram [0:511];                // {bank, addr[6:0]}: the LCD's frame buffer banks 0, 1 and the icon bank 2
  logic [7:0] wram [0:511];                // the work RAM behind VTRBF
  logic [7:0] rom0 [0:16383], rom1 [0:16383], rom2 [0:16383], rom3 [0:16383];

  logic [8:0]  ram_ra;
  logic [7:0]  ram_q;
  logic [8:0]  xr_a;
  logic [7:0]  xram_q;
  logic [8:0]  wr_a;
  logic [7:0]  wram_q;
  logic [15:0] pm_a;                       // program / ROM read address
  logic [16:0] fl_ca;                      // flash read address (program fetch from flash bank 0, LDF)
  logic [7:0]  rom_q, fl_q;
  logic [1:0]  pm_lane, fl_lane;

  // ROM: written by the loader, read by the CPU
  always_ff @(posedge clk) begin
    if (rom_we) begin rom0[rom_wa] <= rom_wd[7:0]; rom1[rom_wa] <= rom_wd[15:8]; rom2[rom_wa] <= rom_wd[23:16]; rom3[rom_wa] <= rom_wd[31:24]; end
  end
  logic [7:0] r0q, r1q, r2q, r3q;
  always_ff @(posedge clk) begin
    r0q <= rom0[pm_a[15:2]]; r1q <= rom1[pm_a[15:2]]; r2q <= rom2[pm_a[15:2]]; r3q <= rom3[pm_a[15:2]];
    pm_lane <= pm_a[1:0];
  end
  assign rom_q = pm_lane == 2'd0 ? r0q : pm_lane == 2'd1 ? r1q : pm_lane == 2'd2 ? r2q : r3q;

  // flash: four byte lanes, each a true dual-port RAM: port A the CPU's (row of fl_ca, one byte written by STF), port B the loader's (a word at fl_a)
  logic       fl_cwe;
  logic [7:0] fl_cwd;
  logic [7:0] f0q, f1q, f2q, f3q;
  (* ramstyle = "M10K, no_rw_check" *) logic [7:0] fl0 [0:32767];
  (* ramstyle = "M10K, no_rw_check" *) logic [7:0] fl1 [0:32767];
  (* ramstyle = "M10K, no_rw_check" *) logic [7:0] fl2 [0:32767];
  (* ramstyle = "M10K, no_rw_check" *) logic [7:0] fl3 [0:32767];
  logic [7:0] b0q, b1q, b2q, b3q;
  always_ff @(posedge clk) begin
    if (fl_cwe && fl_ca[1:0] == 2'd0) fl0[fl_ca[16:2]] <= fl_cwd;
    f0q <= fl0[fl_ca[16:2]];
  end
  always_ff @(posedge clk) begin
    if (fl_cwe && fl_ca[1:0] == 2'd1) fl1[fl_ca[16:2]] <= fl_cwd;
    f1q <= fl1[fl_ca[16:2]];
  end
  always_ff @(posedge clk) begin
    if (fl_cwe && fl_ca[1:0] == 2'd2) fl2[fl_ca[16:2]] <= fl_cwd;
    f2q <= fl2[fl_ca[16:2]];
  end
  always_ff @(posedge clk) begin
    if (fl_cwe && fl_ca[1:0] == 2'd3) fl3[fl_ca[16:2]] <= fl_cwd;
    f3q <= fl3[fl_ca[16:2]];
  end
  always_ff @(posedge clk) begin if (fl_we) fl0[fl_a] <= fl_wd[7:0];   b0q <= fl0[fl_a]; end
  always_ff @(posedge clk) begin if (fl_we) fl1[fl_a] <= fl_wd[15:8];  b1q <= fl1[fl_a]; end
  always_ff @(posedge clk) begin if (fl_we) fl2[fl_a] <= fl_wd[23:16]; b2q <= fl2[fl_a]; end
  always_ff @(posedge clk) begin if (fl_we) fl3[fl_a] <= fl_wd[31:24]; b3q <= fl3[fl_a]; end
  always_ff @(posedge clk) fl_lane <= fl_ca[1:0];
  assign fl_q = fl_lane == 2'd0 ? f0q : fl_lane == 2'd1 ? f1q : fl_lane == 2'd2 ? f2q : f3q;
  assign fl_rd = {b3q, b2q, b1q, b0q};
  logic [7:0] pm_q;
  assign pm_q = ext_rom ? rom_q : fl_q;

  // RAM, XRAM, WRAM
  logic        ram_we, xr_we, wr_we;
  logic [8:0]  cl;                         // the sweep's address
  logic [8:0]  ram_wa, xr_wa, wr_wa;
  logic [7:0]  ram_wd, xr_wd, wr_wd;
  always_ff @(posedge clk) begin
    if (ram_we) ram[ram_wa] <= ram_wd;
    ram_q <= ram[ram_ra];
    if (wr_we) wram[wr_wa] <= wr_wd;
    wram_q <= wram[wr_a];
  end
  always_ff @(posedge clk) begin
    if (xr_we) xram[xr_wa] <= xr_wd;
    xram_q <= xram[xr_a];
  end
  always_ff @(posedge clk_v) vx_q <= xram[vx_a];

  // (the simulation starts every memory in a known state; on the FPGA the loader fills the ROM and the card, the RAMs power up zero and the firmware clears what it uses)
`ifdef VERILATOR
  integer ii;
  initial begin
    for (ii = 0; ii < 512; ii = ii + 1) begin ram[ii] = 8'h00; xram[ii] = 8'h00; wram[ii] = 8'h00; end
    for (ii = 0; ii < 128; ii = ii + 1) gen[ii] = 8'h00;
    for (ii = 0; ii < 16384; ii = ii + 1) begin rom0[ii] = 8'h00; rom1[ii] = 8'h00; rom2[ii] = 8'h00; rom3[ii] = 8'h00; end
    for (ii = 0; ii < 32768; ii = ii + 1) begin fl0[ii] = 8'hFF; fl1[ii] = 8'hFF; fl2[ii] = 8'hFF; fl3[ii] = 8'hFF; end
  end
`endif

  // ------------------------------------------------------------------ decode
  logic [7:0] ib0, ib1, ib2;
  logic [5:0] cls; logic [1:0] form, dlen; logic [2:0] dcyc;
  vmu_dec u_dec (.op(ib0), .cls(cls), .form(form), .len(dlen), .cyc(dcyc));
  localparam [5:0] C_NOP=0, C_LD=1, C_ST=2, C_MOV=3, C_XCH=4, C_ALU=5, C_INC=6, C_DEC=7, C_SET1=8, C_CLR1=9, C_NOT1=10, C_BR=11, C_BZ=12, C_BNZ=13,
                   C_BRF=14, C_BE=15, C_BNE=16, C_BP=17, C_BN=18, C_BPC=19, C_DBNZ=20, C_PUSH=21, C_POP=22, C_CALL12=23, C_CALLF=24, C_CALLR=25,
                   C_JMP12=26, C_JMPF=27, C_RET=28, C_RETI=29, C_ROT=30, C_MUL=31, C_DIV=32, C_LDC=33, C_LDF=34, C_STF=35;
  wire [15:0] npc = pc + {14'd0, dlen} + 16'd1;
  wire is_bitform = (cls == C_SET1) || (cls == C_CLR1) || (cls == C_NOT1) || (cls == C_BP) || (cls == C_BN) || (cls == C_BPC);
  wire [8:0] ea_dir = is_bitform ? {ib0[4], ib1} : {ib0[0], ib1};
  wire [2:0] bitn = ib0[2:0];

  // ------------------------------------------------------------------ SFR reads
  function automatic logic xram_ok(input logic [8:0] a, input logic [7:0] vccr_i, input logic [7:0] xb);
    if (vccr_i[6]) xram_ok = 1'b0;
    else if (xb[1:0] != 2'd2) xram_ok = a[3:0] < 4'hC;
    else xram_ok = (a <= 9'h18B) || (a >= 9'h190 && a <= 9'h19B) || (a >= 9'h1A0 && a <= 9'h1A3) || (a >= 9'h1B0 && a <= 9'h1B3);
  endfunction
  function automatic logic par8(input logic [7:0] v); par8 = ^v; endfunction

  logic [8:0] da;                          // the data address of the access in progress
  wire  [8:0] wmad = {vrmad2, vrmad1};
  logic [7:0] p3_val;
  assign p3_val = p3ddr | ~p3 | ~btn;
  logic [7:0] sfr_rd;                      // the live value of the SFR at da (the read's value; no side effect)
  always_comb begin
    case (da[7:0])
      8'h00: sfr_rd = acc;
      8'h01: sfr_rd = {psw[7:1], par8(acc)};
      8'h02: sfr_rd = regb;
      8'h03: sfr_rd = regc;
      8'h04: sfr_rd = trl;
      8'h05: sfr_rd = trh;
      8'h06: sfr_rd = sp;
      8'h07: sfr_rd = 8'hFC | pcon;
      8'h08: sfr_rd = ie;
      8'h09: sfr_rd = ip;
      8'h0D: sfr_rd = ext | 8'hF0;
      8'h0E: sfr_rd = ocr | 8'h4C;
      8'h10: sfr_rd = t0con;
      8'h11: sfr_rd = t0prr;
      8'h12: sfr_rd = t0l;
      8'h13: sfr_rd = t0lr;
      8'h14: sfr_rd = t0h;
      8'h15: sfr_rd = t0hr;
      8'h16, 8'h17, 8'h19, 8'h1E, 8'h1F: sfr_rd = 8'hFF;
      8'h18: sfr_rd = t1cnt;
      8'h1B: sfr_rd = t1l;
      8'h1D: sfr_rd = t1h;
      8'h20, 8'h27, 8'h45, 8'h46, 8'h4D: sfr_rd = 8'hFF;       // MCR VCCR P1DDR P1FCR P3DDR: write-only
      8'h25: sfr_rd = 8'hFC | xbnk;
      8'h44: sfr_rd = 8'h00;
      8'h4C: sfr_rd = p3_val;
      8'h54: sfr_rd = fpr;
      8'h5C: sfr_rd = 8'hF0 | p7;
      8'h65: sfr_rd = {7'h7F, vrmad2} | 8'hFE;
      8'h66: sfr_rd = wram_q;
      default: sfr_rd = gen[da[6:0]];
    endcase
    // registers that the case does not list keep the generic store, but the ones that are real registers below are mirrored there on every write
    if (da[7:0] == 8'h64) sfr_rd = vrmad1;
    if (da[7:0] == 8'h63) sfr_rd = vsel;
    if (da[7:0] == 8'h5F) sfr_rd = isl;
    if (da[7:0] == 8'h7F) sfr_rd = btcr;
    if (da[7:0] == 8'h4E) sfr_rd = p3int;
  end
  // the latch (read-modify-write) value of the address: the stored value where the pin differs
  logic [7:0] dq, dq_latch;
  logic       da_xok;
  always_comb begin
    da_xok = xram_ok(da, vccr, xbnk);
    if (!da[8]) dq = ram_q;
    else if (da[7]) dq = da_xok ? xram_q : 8'hFF;
    else dq = sfr_rd;
    // latch reads
    dq_latch = dq;
    case (da[7:0])
      8'h66: dq_latch = wram_q;                                      // view: no auto-increment (the increment is done at the capture of a normal read)
      8'h1B: dq_latch = t1lr;  8'h1D: dq_latch = t1hr;
      8'h44: dq_latch = p1;    8'h4C: dq_latch = p3;   8'h5C: dq_latch = p7;
      8'h0D: dq_latch = ext;
      default: ;
    endcase
    if (!da[8] || da[7]) dq_latch = dq;
  end

  // ------------------------------------------------------------------ interrupt selection
  wire pend3  = t0con[1:0] == 2'b11;
  wire pend4  = btcr[1:0] == 2'b11 || btcr[3:2] == 2'b11;
  wire pend5  = t0con[3:2] == 2'b11;
  wire pend6  = t1cnt[1:0] == 2'b11 || t1cnt[3:2] == 2'b11;
  wire [4:0] pendv = {intreq10, pend6, pend5, pend4, pend3};         // irq 10, 6, 5, 4, 3
  wire [4:0] ipv   = {ip[7], ip[3], ip[2], ip[1], ip[0]};
  wire [4:0] en1 = ie[7] ? (ipv & pendv) : 5'd0;                    // high priority sources pending
  wire [4:0] en0 = ie[7] ? (~ipv & pendv) : 5'd0;
  logic       irq_v; logic irq_hi; logic [2:0] irq_i; logic [7:0] irq_vec;
  always_comb begin
    logic [4:0] el; logic hi;
    irq_v = 1'b0; irq_hi = 1'b0; el = 5'd0; hi = 1'b0;
    if (!ist[1]) begin
      if (en1 != 5'd0) begin el = en1; hi = 1'b1; end
      else if (!ist[0]) el = en0;
    end
    irq_hi = hi; irq_v = el != 5'd0;
    // lowest irq number first: order 3, 4, 5, 6, 10 = bit 0, 1, 2, 3, 4
    irq_i = 3'd0; irq_vec = 8'h13;
    if (el[0]) begin irq_i = 3'd0; irq_vec = 8'h13; end
    else if (el[1]) begin irq_i = 3'd1; irq_vec = 8'h1B; end
    else if (el[2]) begin irq_i = 3'd2; irq_vec = 8'h23; end
    else if (el[3]) begin irq_i = 3'd3; irq_vec = 8'h2B; end
    else begin irq_i = 3'd4; irq_vec = 8'h4B; end
  end

  // ------------------------------------------------------------------ the peripherals' step (at a strobe)
  logic [8:0]  n_t0pre; logic [7:0] n_t0l, n_t0h, n_t0con, n_t1l, n_t1h, n_t1cnt, n_btcr, n_p3int, n_pcon; logic [13:0] n_btc;
  logic        n_intreq10;
  function automatic logic [9:0] adv8(input logic [7:0] v, input logic [1:0] ticks, input logic [7:0] rl);
    logic [8:0] to_ov; logic [1:0] t2; logic [8:0] per; logic [1:0] n; logic [7:0] nv; logic [1:0] diff;
    to_ov = 9'd256 - {1'b0, v}; per = 9'd256 - {1'b0, rl};
    if ({7'd0, ticks} < to_ov) begin nv = v + {6'd0, ticks}; n = 2'd0; end
    else begin
      diff = ticks - to_ov[1:0];                 // ticks - to_ov is 0 or 1 here (ticks <= 2, to_ov >= 1)
      if (per == 9'd1) begin n = 2'd1 + diff; nv = rl; end
      else begin n = 2'd1; nv = rl + {6'd0, diff}; end
    end
    adv8 = {n, nv};
  endfunction
  function automatic logic t1_hrun(input logic [7:0] c); t1_hrun = c[5] ? c[6] : c[7]; endfunction
  always_comb begin
    logic [9:0] a0, a1; logic [8:0] scale; logic ptick; logic [14:0] nxt; logic [3:0] el; logic [4:0] k1; logic [4:0] k0; logic newly; logic [15:0] t0v;
    logic done; logic [1:0] lo, hi;
    n_t0pre = t0pre; n_t0l = t0l; n_t0h = t0h; n_t0con = t0con; n_t1l = t1l; n_t1h = t1h; n_t1cnt = t1cnt; n_btcr = btcr; n_btc = btc;
    n_p3int = p3int; n_pcon = pcon; n_intreq10 = intreq10;
    a0 = 10'd0; a1 = 10'd0; t0v = 16'd0; done = 1'b0; lo = 2'd0; hi = 2'd0; newly = 1'b0; ptick = 1'b0; scale = 9'd256;
    // Timer 0 prescaler
    scale = 9'd256 - {1'b0, t0prr}; ptick = 1'b0;
    if ({1'b0, t0pre} + 10'd1 >= {1'b0, scale}) begin n_t0pre = 9'd0; ptick = 1'b1; end else n_t0pre = t0pre + 9'd1;
    // base timer
    el = 4'd0; nxt = 15'd0; k1 = 5'd0; k0 = 5'd0;
    if (btcr[6]) begin
      el = isl[5:4] == 2'd1 ? 4'd1 : isl[5:4] == 2'd3 ? {3'd0, ptick} : qn;
      nxt = {1'b0, btc} + {11'd0, el};
      case ({btcr[7], btcr[5:4]})
        3'b000, 3'b100: k1 = 5'd5;
        3'b001, 3'b101: k1 = 5'd7;
        3'b010: k1 = 5'd9;
        3'b011: k1 = 5'd11;
        3'b110: k1 = 5'd1;
        default: k1 = 5'd3;
      endcase
      k0 = btcr[7] ? 5'd6 : 5'd14;
      if (el != 4'd0) begin
        if ((({1'b0, btc} >> k1) != (nxt >> k1))) n_btcr[3] = 1'b1;
        if ((({1'b0, btc} >> k0) != (nxt >> k0))) n_btcr[1] = 1'b1;
        n_btc = nxt[13:0];
      end
    end
    // Timer 0 counters
    if (ptick) begin
      done = 1'b0;
      if (t0con[5]) begin
        if (!t0con[6] || t0con[4]) done = 1'b1;
        else if (t0con[7]) begin
          t0v = {t0h, t0l};
          if (t0v == 16'hFFFF) begin t0v = {t0hr, t0lr}; n_t0con[3] = 1'b1; n_t0con[1] = 1'b1; end else t0v = t0v + 16'd1;
          n_t0l = t0v[7:0]; n_t0h = t0v[15:8]; done = 1'b1;
        end else if (t0h != 8'hFF) begin n_t0l = t0l + 8'd1; done = 1'b1; end
      end
      if (!done) begin
        if (t0con[6] && !t0con[4]) begin a0 = adv8(t0l, 2'd1, t0lr); n_t0l = a0[7:0]; if (a0[9:8] != 2'd0) n_t0con[1] = 1'b1; end
        if (t0con[7]) begin a1 = adv8(t0h, 2'd1, t0hr); n_t0h = a1[7:0]; if (a1[9:8] != 2'd0) n_t0con[3] = 1'b1; end
      end
    end
    // Timer 1
    if (t1cnt[5]) begin
      if (t1cnt[6]) begin
        a0 = adv8(t1l, t1cnt[7] ? 2'd1 : 2'd2, t1lr); lo = a0[9:8];
        a1 = adv8(t1h, lo, t1hr); hi = a1[9:8];
        n_t1l = a0[7:0]; n_t1h = a1[7:0];
        if (lo != 2'd0) n_t1cnt[1] = 1'b1;
        if (hi != 2'd0) n_t1cnt[3] = 1'b1;
      end
    end else begin
      if (t1cnt[6]) begin a0 = adv8(t1l, 2'd1, t1lr); n_t1l = a0[7:0]; if (a0[9:8] != 2'd0) n_t1cnt[1] = 1'b1; end
      if (t1cnt[7]) begin a1 = adv8(t1h, 2'd1, t1hr); n_t1h = a1[7:0]; if (a1[9:8] != 2'd0) n_t1cnt[3] = 1'b1; end
    end
    // port 3: a newly pressed key
    newly = |(btn & ~btn_q);
    if (newly && p3ddr != 8'hFF && p3int[2]) begin
      n_p3int[1] = 1'b1; n_pcon[1] = 1'b0;
      if (p3int[0]) n_intreq10 = 1'b1;
    end
  end

  // ------------------------------------------------------------------ the sequencer
  typedef enum logic [5:0] {
    S_IDLE, S_FA, S_FB, S_FC, S_DEC, S_INJ, S_IND0, S_IND1, S_IND2, S_OPR, S_RD0, S_RD1, S_RD2, S_EXEC, S_WR0, S_PK0, S_PK1, S_PK2,
    S_PSH, S_POP0, S_POP1, S_POP2, S_CALL1, S_CALL2, S_RET1, S_RET2, S_IRQ1, S_IRQ2, S_DIV, S_LDC1, S_LDC2, S_LDC3, S_FIN
  } st_t;
  st_t st, nx;
  logic [1:0]  fi;
  logic [8:0]  ea;
  logic [7:0]  v, wv, pbyte;
  logic [1:0]  rkind;                      // 0 normal read, 1 latch, 2 view
  logic        post_br;
  logic [15:0] tgt;                        // the target of a taken branch / call
  logic        pk_nr;
  logic        was_irq;
  logic [4:0]  dstep;
  // ---- the clock preset
  logic        inj_done; logic [4:0] inj_i;
  function automatic [7:0] bin2(input [7:0] b); bin2 = {4'd0, b[7:4]} * 8'd10 + {4'd0, b[3:0]}; endfunction
  wire [7:0]  j_cc = inj_date[31:24], j_yy = inj_date[23:16], j_mo = inj_date[15:8], j_dd = inj_date[7:0];
  wire [7:0]  j_hh = inj_time[23:16], j_mi = inj_time[15:8], j_ss = inj_time[7:0];
  wire [7:0]  j_ccb = bin2(j_cc), j_yyb = bin2(j_yy);
  wire [15:0] j_year = {8'd0, j_ccb} * 16'd100 + {8'd0, j_yyb};
  wire        j_leap = (j_yyb == 8'd0) ? (j_ccb[1:0] == 2'd0) : (j_yyb[1:0] == 2'd0);
  logic [7:0] j_val;
  always_comb case (inj_i)
    5'd0: j_val = j_cc;  5'd1: j_val = j_yy;  5'd2: j_val = j_mo;  5'd3: j_val = j_dd;  5'd4: j_val = j_hh;  5'd5: j_val = j_mi;  5'd6: j_val = j_ss;
    5'd7: j_val = j_year[15:8];  5'd8: j_val = j_year[7:0];  5'd9: j_val = bin2(j_mo);  5'd10: j_val = bin2(j_dd);  5'd11: j_val = bin2(j_hh);
    5'd12: j_val = bin2(j_mi);  5'd13: j_val = bin2(j_ss);  5'd14: j_val = 8'd0;  5'd15: j_val = {7'd0, j_leap};  5'd16: j_val = 8'hFF;
    5'd17: j_val = {2'd0, j_year[15:10]};  default: j_val = j_year[9:2];
  endcase
  logic [7:0] j_addr;
  always_comb case (inj_i)
    5'd0: j_addr = 8'h10; 5'd1: j_addr = 8'h11; 5'd2: j_addr = 8'h12; 5'd3: j_addr = 8'h13; 5'd4: j_addr = 8'h14; 5'd5: j_addr = 8'h15; 5'd6: j_addr = 8'h16;
    5'd7: j_addr = 8'h17; 5'd8: j_addr = 8'h18; 5'd9: j_addr = 8'h19; 5'd10: j_addr = 8'h1A; 5'd11: j_addr = 8'h1B; 5'd12: j_addr = 8'h1C; 5'd13: j_addr = 8'h1D;
    5'd14: j_addr = 8'h1E; 5'd15: j_addr = 8'h1F; 5'd16: j_addr = 8'h31; 5'd17: j_addr = 8'h50; default: j_addr = 8'h51;
  endcase
  logic [15:0] dq16; logic [8:0] drem; logic [15:0] dquo;
  logic [7:0]  ptr;
  logic        irq_taken_hi; logic [2:0] irq_taken_i;

  logic overrun_q;
  assign o_overrun = overrun_q;
  logic [15:0] npc_r;                                      // pc after the instruction (the model's `pc = next`)
  logic [15:0] rel8_d, rel8b_d;

  // the PSW after an add / subtract
  logic [7:0] alu_res; logic [7:0] alu_psw;
  always_comb begin
    logic [8:0] r; logic c; logic ac; logic cy; logic ov; logic [8:0] sr;
    logic [7:0] a_, b_;
    a_ = acc; b_ = (form == 2'd1) ? ib1 : v;
    c = psw[7]; r = 9'd0; ac = 1'b0; cy = 1'b0; ov = 1'b0;
    alu_res = acc; alu_psw = psw;
    case (ib0[7:4])
      4'h8: begin r = {1'b0, a_} + {1'b0, b_}; ac = ({1'b0, a_[3:0]} + {1'b0, b_[3:0]}) > 5'd15; cy = r[8]; end
      4'h9: begin r = {1'b0, a_} + {1'b0, b_} + {8'd0, c}; ac = ({1'b0, a_[3:0]} + {1'b0, b_[3:0]} + {4'd0, c}) > 5'd15; cy = r[8]; end
      4'hA: begin r = {1'b0, a_} - {1'b0, b_}; ac = a_[3:0] < b_[3:0]; cy = r[8]; end
      4'hB: begin r = {1'b0, a_} - {1'b0, b_} - {8'd0, c}; ac = ({1'b0, a_[3:0]}) < ({1'b0, b_[3:0]} + {4'd0, c}); cy = r[8]; end
      default: ;
    endcase
    // signed overflow of the 8-bit result
    case (ib0[7:4])
      4'h8, 4'h9: ov = (a_[7] == b_[7]) && (r[7] != a_[7]);
      4'hA, 4'hB: ov = (a_[7] != b_[7]) && (r[7] != a_[7]);
      default: ;
    endcase
    case (ib0[7:4])
      4'h9: begin sr = {a_[7], a_} + {b_[7], b_} + {8'd0, c}; ov = (sr[8] != sr[7]); end
      4'hB: begin sr = {a_[7], a_} - {b_[7], b_} - {8'd0, c}; ov = (sr[8] != sr[7]); end
      4'h8: begin sr = {a_[7], a_} + {b_[7], b_}; ov = (sr[8] != sr[7]); end
      4'hA: begin sr = {a_[7], a_} - {b_[7], b_}; ov = (sr[8] != sr[7]); end
      default: sr = 9'd0;
    endcase
    case (ib0[7:4])
      4'h8, 4'h9, 4'hA, 4'hB: begin alu_res = r[7:0]; alu_psw = {cy, ac, psw[5:3], ov, psw[1:0]}; end
      4'hD: alu_res = a_ | b_;
      4'hE: alu_res = a_ & b_;
      4'hF: alu_res = a_ ^ b_;
      default: ;
    endcase
  end

  // flash program protocol (STF)
  logic [16:0] stf_fa; assign stf_fa = {fpr[0], trh, trl};

  // ------------------------------------------------------------------ main clocked process
  always_ff @(posedge clk) begin
    o_retire <= 1'b0; o_retire_irq <= 1'b0;
    ram_we <= 1'b0; xr_we <= 1'b0; wr_we <= 1'b0; fl_cwe <= 1'b0;
    if (!rst_n) begin
      if (clr) begin                                          // (the sweep: the write ports and the SFR file's own write, a count of 0..511)
        ram_we <= 1'b1; ram_wa <= cl; ram_wd <= 8'd0; xr_we <= 1'b1; xr_wa <= cl; xr_wd <= 8'd0; wr_we <= 1'b1; wr_wa <= cl; wr_wd <= 8'd0;
        gen[cl[6:0]] <= 8'd0; cl <= cl + 9'd1;
      end else cl <= 9'd0;
      pc <= 16'd0; acc <= 0; psw <= 0; regb <= 0; regc <= 0; trl <= 0; trh <= 0; sp <= 8'h7F; pcon <= 0; ie <= 0; ip <= 0; ext <= 0; ocr <= 0;
      t0con <= 0; t0prr <= 0; t0lr <= 0; t0hr <= 0; t0l <= 0; t0h <= 0; t1cnt <= 0; t1lr <= 0; t1hr <= 0; t1l <= 0; t1h <= 0;
      xbnk <= 0; vccr <= 0; mcr <= 0; p1 <= 0; p1ddr <= 0; p1fcr <= 8'hBF; p3 <= 0; p3ddr <= 0; p3int <= 8'hFD; fpr <= 0; p7 <= 8'h02; isl <= 8'hC0; vsel <= 8'hFC; vrmad1 <= 0;
      btcr <= 8'h41; vrmad2 <= 0; t0pre <= 0; btc <= 0; btn_q <= 0; intreq10 <= 0; ist <= 0; inhibit <= 0; ext_rom <= 1; ext_pend <= 0; ext_new_rom <= 1;
      prg <= 0; wait_cnt <= 0; go <= 0; st <= S_IDLE; overrun_q <= 0; inj_done <= 0;
    end else begin
      // ---------------------------------------------------------------- strobe: the peripherals advance
      if (mc) begin
        if (st != S_IDLE || go) overrun_q <= 1'b1;
        btn_q <= btn;
        if (pcon[1]) begin                                    // HOLD: only a key wakes
          if (|(btn & ~btn_q) && p3ddr != 8'hFF && p3int[2]) begin p3int[1] <= 1'b1; pcon[1] <= 1'b0; if (p3int[0]) intreq10 <= 1'b1; end
        end else begin
          t0pre <= n_t0pre; t0l <= n_t0l; t0h <= n_t0h; t0con <= n_t0con; t1l <= n_t1l; t1h <= n_t1h; t1cnt <= n_t1cnt; btcr <= n_btcr; btc <= n_btc;
          p3int <= n_p3int; pcon <= n_pcon; intreq10 <= n_intreq10;
          go <= 1'b1;
        end
      end
      // ---------------------------------------------------------------- the CPU
      else case (st)
        S_IDLE: if (go) begin
          go <= 1'b0;
          if (wait_cnt != 8'd0) wait_cnt <= wait_cnt - 8'd1;
          else if (inhibit) begin
            inhibit <= 1'b0;
            if (!pcon[0]) begin fi <= 2'd0; pm_a <= pc; fl_ca <= {1'b0, pc}; st <= S_FA; end
          end else if (irq_v) begin
            ist[irq_hi] <= 1'b1;
            if (irq_i == 3'd4) intreq10 <= 1'b0;
            tgt <= {8'd0, irq_vec}; pcon[0] <= 1'b0; pbyte <= pc[7:0]; was_irq <= 1'b1;
            irq_taken_hi <= irq_hi; st <= S_PSH; nx <= S_IRQ1;
          end else if (!pcon[0]) begin fi <= 2'd0; pm_a <= pc; fl_ca <= {1'b0, pc}; was_irq <= 1'b0; st <= S_FA; end
        end
        // ---- instruction fetch: three bytes from pc (the model reads all three whatever the length)
        S_FA: st <= S_FB;
        S_FB: st <= S_FC;
        S_FC: begin
          if (fi == 2'd0) ib0 <= pm_q; else if (fi == 2'd1) ib1 <= pm_q; else ib2 <= pm_q;
          if (fi == 2'd2) st <= S_DEC;
          else begin fi <= fi + 2'd1; pm_a <= pc + {14'd0, fi} + 16'd1; fl_ca <= {1'b0, pc + {14'd0, fi} + 16'd1}; st <= S_FA; end
        end
        // the clock preset: the firmware's RAM bank 0 gets the date and time, then the instruction (LD DateSet) is decoded again
        S_INJ: begin
          ram_we <= 1'b1; ram_wa <= {1'b0, j_addr}; ram_wd <= j_val;
          if (inj_i == 5'd18) begin inj_done <= 1'b1; st <= S_DEC; end else inj_i <= inj_i + 5'd1;
        end
        S_DEC: if (inj_en && inj_ok && !inj_done && ext_rom && pc == 16'h02AF && ib0 == 8'h02 && ib1 == 8'h31) begin inj_i <= 5'd0; st <= S_INJ; end
        else begin
          npc_r <= npc; pc <= npc; wait_cnt <= {5'd0, dcyc} - 8'd1; post_br <= 1'b0;
          ea <= ea_dir;
          st <= (form == 2'd3) ? S_IND0 : S_OPR;
          if (cls == C_NOP) begin st <= S_FIN; end
          if (cls == C_BR) begin pc <= rel8_d; st <= S_FIN; end
        end
        // ---- indirect: the pointer cell {irbk1, irbk0, mode} of the current RAM bank; the target is pointer | (mode[1] << 8)
        S_IND0: begin ram_ra <= {psw[1], 4'd0, psw[4:3], ib0[1:0]}; st <= S_IND1; end
        S_IND1: st <= S_IND2;
        S_IND2: begin ea <= {ib0[1], ram_q}; st <= S_OPR; end
        // ---- operand
        S_OPR: begin
          case (cls)
            C_LD, C_ALU, C_XCH, C_BE, C_BNE, C_BP, C_BN, C_INC, C_DEC, C_SET1, C_CLR1, C_NOT1, C_BPC, C_DBNZ, C_PUSH: begin
              if ((cls == C_ALU || cls == C_BE || cls == C_BNE) && form == 2'd1) begin v <= ib1; st <= S_EXEC; end
              else if ((cls == C_BE || cls == C_BNE) && form == 2'd0) begin st <= S_EXEC; end
              else begin
                da <= ea; ram_ra <= {psw[1], ea[7:0]}; xr_a <= {xbnk[1:0], ea[6:0]}; wr_a <= wmad;
                rkind <= (cls == C_INC || cls == C_DEC || cls == C_SET1 || cls == C_CLR1 || cls == C_NOT1 || cls == C_BPC || cls == C_DBNZ) ? 2'd1 : (cls == C_XCH) ? 2'd2 : 2'd0;
                st <= S_RD1;
              end
            end
            C_ST: begin wv <= acc; pbyte <= acc; st <= S_WR0; nx <= S_FIN; end
            C_MOV: begin wv <= (form == 2'd2) ? ib2 : ib1; st <= S_WR0; nx <= S_FIN; end
            C_POP: begin da <= 9'd0; ram_ra <= {1'b0, sp}; st <= S_POP1; nx <= S_EXEC; end
            default: st <= S_EXEC;
          endcase
        end
        S_RD1: st <= S_RD2;
        S_RD2: begin
          // dq / dq_latch are valid: the registered memory outputs for da
          if (rkind == 2'd1) v <= dq_latch; else if (rkind == 2'd2) v <= (da[7:0] == 8'h66 && da[8]) ? wram_q : dq; else v <= dq;
          if (rkind == 2'd0 && da == 9'h166 && vsel[4]) begin vrmad1 <= vrmad1 + 8'd1; if (vrmad1 == 8'hFF) vrmad2 <= ~vrmad2; end
          st <= S_EXEC;
        end
        // ---- execute with the operand in v
        S_EXEC: begin
          st <= S_FIN;
          case (cls)
            C_LD: acc <= v;
            C_ALU: begin acc <= alu_res; psw <= alu_psw; end
            C_XCH: begin wv <= acc; acc <= v; st <= S_WR0; nx <= S_FIN; end
            C_INC: begin wv <= v + 8'd1; st <= S_WR0; nx <= S_FIN; end
            C_DEC: begin wv <= v - 8'd1; st <= S_WR0; nx <= S_FIN; end
            C_SET1: begin wv <= v | (8'd1 << bitn); st <= S_WR0; nx <= S_FIN; end
            C_CLR1: begin wv <= v & ~(8'd1 << bitn); st <= S_WR0; nx <= S_FIN; end
            C_NOT1: begin wv <= v ^ (8'd1 << bitn); st <= S_WR0; nx <= S_FIN; end
            C_BZ: if (acc == 8'd0) pc <= rel8_d;
            C_BNZ: if (acc != 8'd0) pc <= rel8_d;
            C_BRF: pc <= npc_r - 16'd1 + {ib2, ib1};
            C_BE, C_BNE: begin
              logic [7:0] l, r;
              l = (form == 2'd3) ? v : acc;
              r = (form == 2'd2) ? v : ib1;
              psw[7] <= l < r;
              if (cls == C_BE ? (l == r) : (l != r)) pc <= rel8b_d;
            end
            C_BP: if (v[bitn]) pc <= rel8b_d;
            C_BN: if (!v[bitn]) pc <= rel8b_d;
            C_BPC: if (v[bitn]) begin wv <= v & ~(8'd1 << bitn); post_br <= 1'b1; tgt <= rel8b_d; st <= S_WR0; nx <= S_FIN; end
            C_DBNZ: begin
              wv <= v - 8'd1; tgt <= (form == 2'd2) ? rel8b_d : rel8_d; post_br <= (v - 8'd1) != 8'd0; st <= S_WR0; nx <= S_FIN;
            end
            C_PUSH: begin pbyte <= v; st <= S_PSH; nx <= S_FIN; end
            C_POP: begin wv <= v; st <= S_WR0; nx <= S_FIN; end
            C_CALL12: begin tgt <= {npc_r[15:12], ib0[4], ib0[2:0], ib1}; pbyte <= npc_r[7:0]; st <= S_PSH; nx <= S_CALL1; end
            C_CALLF:  begin tgt <= {ib1, ib2}; pbyte <= npc_r[7:0]; st <= S_PSH; nx <= S_CALL1; end
            C_CALLR:  begin tgt <= npc_r - 16'd1 + {ib2, ib1}; pbyte <= npc_r[7:0]; st <= S_PSH; nx <= S_CALL1; end
            C_JMP12: pc <= {npc_r[15:12], ib0[4], ib0[2:0], ib1};
            C_JMPF: begin
              pc <= {ib1, ib2};
              if (ext_pend) begin ext_rom <= ext_new_rom; ext_pend <= 1'b0; end
            end
            C_RET, C_RETI: begin ram_ra <= {1'b0, sp}; da <= 9'd0; st <= S_POP1; nx <= S_RET1; end
            C_ROT: begin
              case (ib0[7:4])
                4'hC: acc <= {acc[0], acc[7:1]};
                4'hD: begin acc <= {psw[7], acc[7:1]}; psw[7] <= acc[0]; end
                4'hE: acc <= {acc[6:0], acc[7]};
                default: begin acc <= {acc[6:0], psw[7]}; psw[7] <= acc[7]; end
              endcase
            end
            C_MUL: begin
              logic [23:0] m; m = {8'd0, acc, regc} * {16'd0, regb};
              regc <= m[7:0]; acc <= m[15:8]; regb <= m[23:16]; psw[7] <= 1'b0; psw[2] <= |m[23:16];
            end
            C_DIV: begin
              psw[7] <= 1'b0;
              if (regb == 8'd0) begin regb <= regc; regc <= 8'hFF; acc <= 8'hFF; psw[2] <= 1'b1; end
              else begin dq16 <= {acc, regc}; drem <= 9'd0; dquo <= 16'd0; dstep <= 5'd16; psw[2] <= 1'b0; st <= S_DIV; end
            end
            C_LDC: begin pm_a <= {trh, trl} + {8'd0, acc}; fl_ca <= {1'b0, {trh, trl} + {8'd0, acc}}; st <= S_LDC1; end
            C_LDF: begin fl_ca <= stf_fa; st <= S_LDC1; end
            C_STF: begin
              if (!ext[0]) begin
                if (fpr[1]) begin
                  if (prg == 8'd0) begin if ({trh, trl} == 16'h5555 && acc == 8'hAA) prg <= 8'd1; end
                  else if (prg == 8'd1) prg <= ({trh, trl} == 16'h2AAA && acc == 8'h55) ? 8'd2 : 8'd0;
                  else if (prg == 8'd2) prg <= ({trh, trl} == 16'h5555 && acc == 8'hA0) ? 8'd3 : 8'd0;
                  else prg <= 8'd0;
                end else if (prg < 8'd3) prg <= 8'd0;
                else begin
                  if (prg == 8'd3 && stf_fa[6:0] != 7'd0) prg <= 8'd0;
                  else begin
                    fl_cwe <= 1'b1; fl_ca <= stf_fa; fl_cwd <= acc;
                    prg <= (prg + 8'd1 == 8'd131) ? 8'd0 : prg + 8'd1;
                  end
                end
              end
            end
            default: ;
          endcase
        end
        S_DIV: begin
          // restoring division, one dividend bit a clock (16 clocks)
          logic [8:0] r2;
          r2 = {drem[7:0], dq16[15]};
          dq16 <= {dq16[14:0], 1'b0};
          if (r2 >= {1'b0, regb}) begin drem <= r2 - {1'b0, regb}; dquo <= {dquo[14:0], 1'b1}; end
          else begin drem <= r2; dquo <= {dquo[14:0], 1'b0}; end
          dstep <= dstep - 5'd1;
          if (dstep == 5'd1) st <= S_LDC3;                  // (S_LDC3 stores the quotient and remainder)
        end
        S_LDC1: st <= S_LDC2;
        S_LDC2: begin
          acc <= (cls == C_LDF) ? fl_q : pm_q;
          st <= S_FIN;
        end
        S_LDC3: begin acc <= dquo[15:8]; regc <= dquo[7:0]; regb <= drem[7:0]; st <= S_FIN; end
        // ---- a write of wv to ea (the model's wr())
        S_WR0: begin
          st <= nx;
          if (!ea[8]) begin ram_we <= 1'b1; ram_wa <= {psw[1], ea[7:0]}; ram_wd <= wv; end
          else if (ea[7]) begin
            if (xram_ok(ea, vccr, xbnk)) begin xr_we <= 1'b1; xr_wa <= {xbnk[1:0], ea[6:0]}; xr_wd <= wv; end
          end else begin
            gen[ea[6:0]] <= wv;                                          // (the model's S(a) = v, for every register that has no rule of its own)
            case (ea[7:0])
              8'h00: acc <= wv;
              8'h01: psw <= wv;
              8'h02: regb <= wv;
              8'h03: regc <= wv;
              8'h04: trl <= wv;
              8'h05: trh <= wv;
              8'h06: sp <= wv;
              8'h07: begin pcon <= wv; inhibit <= 1'b1; end
              8'h08: begin ie <= wv; inhibit <= 1'b1; end
              8'h09: begin ip <= wv; inhibit <= 1'b1; end
              8'h0D: begin
                ext <= wv;
                if ((!wv[0]) != ext_rom) begin pk_nr <= !wv[0]; pm_a <= pc; fl_ca <= {1'b0, pc}; st <= S_PK0; end
              end
              8'h0E: ocr <= wv;
              8'h10: begin t0con <= wv; if (!wv[6]) t0l <= t0lr; if (!wv[7]) t0h <= t0hr; end
              8'h11: begin t0prr <= wv; t0pre <= 9'd0; end
              8'h12: begin if (!t0con[6]) t0l <= wv; end
              8'h13: begin t0lr <= wv; if (!t0con[6]) t0l <= wv; end
              8'h14: begin if (!t0con[7]) t0h <= wv; end
              8'h15: begin t0hr <= wv; if (!t0con[7]) t0h <= wv; end
              8'h18: begin t1cnt <= wv; if (!wv[6]) t1l <= t1lr; if (!t1_hrun(wv)) t1h <= t1hr; end
              8'h1B: begin t1lr <= wv; if (!t1cnt[6]) t1l <= wv; end
              8'h1D: begin t1hr <= wv; if (!t1_hrun(t1cnt)) t1h <= wv; end
              8'h20: mcr <= wv;
              8'h25: begin if (wv[1:0] != 2'd3) xbnk <= {6'd0, wv[1:0]}; end
              8'h27: vccr <= wv;
              8'h44: p1 <= wv;
              8'h45: p1ddr <= wv;
              8'h46: p1fcr <= wv;
              8'h4C: p3 <= wv;
              8'h4D: p3ddr <= wv;
              8'h4E: p3int <= wv;
              8'h54: fpr <= wv;
              8'h5C: p7 <= wv;
              8'h5F: isl <= wv;
              8'h63: vsel <= wv;
              8'h64: vrmad1 <= wv;
              8'h65: vrmad2 <= wv[0];
              8'h66: begin
                wr_we <= 1'b1; wr_wa <= wmad; wr_wd <= wv;
                if (vsel[4]) begin vrmad1 <= vrmad1 + 8'd1; if (vrmad1 == 8'hFF) vrmad2 <= ~vrmad2; end
              end
              8'h7F: begin btcr <= wv; if (!wv[6]) btc <= 14'd0; end
              default: ;
            endcase
          end
        end
        // ---- the EXT write's look at the next instruction (fetched from the old source; a JMPF delays the switch)
        S_PK0: st <= S_PK1;
        S_PK1: st <= S_PK2;
        S_PK2: begin
          if (pm_q == 8'h21) begin ext_pend <= 1'b1; ext_new_rom <= pk_nr; end
          else begin ext_rom <= pk_nr; ext_pend <= 1'b0; end
          st <= nx;
        end
        // ---- the stack
        S_PSH: begin
          ram_we <= 1'b1; ram_wa <= {1'b0, sp + 8'd1}; ram_wd <= pbyte; sp <= sp + 8'd1; st <= nx;
        end
        S_POP1: begin ram_ra <= {1'b0, sp}; st <= S_POP2; end
        S_POP2: st <= S_POP0;
        S_POP0: begin v <= ram_q; sp <= sp - 8'd1; st <= nx; if (nx == S_EXEC) st <= S_EXEC; end
        S_CALL1: begin pbyte <= npc_r[15:8]; st <= S_PSH; nx <= S_CALL2; end
        S_CALL2: begin pc <= tgt; st <= S_FIN; end
        S_RET1: begin pc[15:8] <= v; ram_ra <= {1'b0, sp}; st <= S_POP2; nx <= S_RET2; end
        S_RET2: begin pc[7:0] <= v; if (ib0 == 8'hB0) begin if (ist[1]) ist[1] <= 1'b0; else ist[0] <= 1'b0; inhibit <= 1'b1; end st <= S_FIN; end
        S_IRQ1: begin pbyte <= pc[15:8]; st <= S_PSH; nx <= S_IRQ2; end
        S_IRQ2: begin pc <= tgt; wait_cnt <= 8'd1; st <= S_FIN; end
        S_FIN: begin
          if (post_br) begin pc <= tgt; post_br <= 1'b0; end
          o_retire <= 1'b1; o_retire_irq <= was_irq; st <= S_IDLE;
        end
        default: st <= S_IDLE;
      endcase
    end
  end

  // branch targets with the relative byte (npc_r is set at S_DEC, so these are valid from S_EXEC on; BR uses npc directly)
  assign rel8_d  = (st == S_DEC) ? (npc + {{8{ib1[7]}}, ib1}) : (npc_r + {{8{ib1[7]}}, ib1});
  assign rel8b_d = npc_r + {{8{ib2[7]}}, ib2};
endmodule
