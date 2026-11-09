# SH-4 CPU: microarchitecture

Source of truth for the instruction set, exceptions and pipeline: Hitachi SH7750 Programming Manual
(ADE-602-156B) and Hardware Manual. Section numbers below refer to the Programming Manual.

## 1. Pipeline (stage A: integer core)

`rtl/sh4_core.sv`, parameter `DUAL` (0 single issue, 1 dual issue). Five stages, in order:

| Stage | Work |
|---|---|
| F | fetch queue: 64-bit windows (4 halfwords) from the instruction port, 16 halfword entries, address-error "poisoned" entries |
| D | decode (`sh4_decode.sv`), hazard check, issue of 1 or 2 micro-ops, register read with S-stage bypass, static branch prediction |
| E | operand forwarding from M and S, ALU / compare units / address generation / branch resolution / multiplier start |
| M | data access (load data returns here), exception detection, architectural state commit |
| S | register-file write-back |

Real SH-4: I, D, EX, MA/NA, S (and F1-F3 for the FPU), two instructions per cycle from the six groups MT, EX, BR,
LS, FE, CO. The same five stage names are used here; the commit point is the end of M.

### Issue groups and pairing (Tables 8.1 / 8.2)

`sh4_decode` assigns each instruction its group exactly as in Table 8.1 (checked by the decoder dump). With
`DUAL=1` the instruction at the head of the queue and the next one issue together when the pair is allowed by
Table 8.2 (any two groups except CO with anything, and equal groups, except MT with MT), **and**

* the second does not read a register, T/M/Q or control register the first writes, and they do not write the same
  register (the real chip stalls the second one instead; here it simply issues alone in the next cycle);
* the pair writes at most two general registers (two register-file write ports);
* neither is a multi-micro-op instruction, a delay-slot instruction (a delay slot ends its issue group) or an
  instruction that raises a decode-time exception;
* the first is not a conditional branch predicted taken (the second would be on the wrong path);
* a delayed branch in the second slot does not pair (its delay slot would need a third queue entry).

Shared units: one ALU (EX group), one address generator (LS), one branch unit, one multiplier, two MT compare units.
The unit that serves a slot is picked by the slot that holds the instruction of that group.

### Latencies implemented

| | Real SH-4 (Table 8.3) | Here |
|---|---|---|
| ALU result to next instruction | 1 | 1 (forwarding E to E) |
| MOV Rm,Rn | 0 | 1 |
| load to use | 2 | 2 (one bubble) |
| taken conditional branch | 2 (one bubble) | predicted taken (backward) or BRA/BSR: the fetch is redirected from D through a register: **two bubbles** with the delay slot filled (one when it is unfilled); mispredicted: four bubbles |
| JMP/JSR/RTS/BRAF/BSRF | 3 (issue 2) | resolved in E, three bubbles after the delay slot |
| MUL.L/MULS.W/DMULS.L ... to STS MACL | 4 | 3 (multiplier is a 3-stage pipeline on DSP blocks) |
| MAC.L / MAC.W | 2-4 | 3 micro-ops + one start bubble (the instruction is a sequence: 2 loads and the multiply-accumulate) |
| LDC/STC SR, SPC ... | 1-4 | blocks D until the write has committed (about 3 cycles) |
| TAS.B, AND.B/OR.B/XOR.B/TST.B @(R0,GBR) | 4-5 | sequences of 4 / 3 / 2 micro-ops (the TAS is not bus-locked: there is no other master to lock out) |
| LDC.L/LDS.L, STC.L/STS.L | 1-2 | 2 micro-ops through a hidden temporary register |

The fetch redirect is registered because a combinational path from the decoder to the instruction-port address
cannot meet 100 MHz on this device; see docs/area.md for the timing status.

### Multi-micro-op instructions

MAC.W, MAC.L, TAS.B, TST.B/AND.B/OR.B/XOR.B #imm,@(R0,GBR) and every LDC.L/LDS.L/STC.L/STS.L expand in D into
ordinary micro-ops (`sh4_decode.sv`, sequence part), which use two hidden register-file entries (24, 25) and
flow through the normal pipeline, hazard checks and forwarding. One bubble to start. A fault in a later micro-op of
MAC leaves the pointer registers already incremented (the real chip is precise here); documented deviation.

### Register file

24 architectural registers (R0-R7 bank 0, R0-R7 bank 1, R8-R15) plus the two temporaries, `sh4_regfile.sv`:
six asynchronous read ports and two write ports built from MLAB memory blocks as a live-value table (each read
port owns two copies of the array, one per write port, plus a 32-bit flip-flop table that says which copy is newer).
Bank selection (`SR.MD & SR.RB`) happens in D; `LDC/STC Rm_BANK` use the other bank.

## 2. Exceptions, interrupts, reset

Per section 5. General exceptions are detected in D (illegal instruction, slot illegal, privileged instruction in
user mode, FPU disable, instruction address error carried by a poisoned queue entry) or E (data address errors
including user-mode accesses to P1-P4), travel down the pipe with the instruction and are taken at M in program
order. Taking one: the younger instructions are discarded, the older finish, two idle cycles let the register file
settle, then `SPC, SSR, SGR, EXPEVT/INTEVT, TRA, TEA` are written, `SR.MD/RB/BL` are set and the fetch goes to
`VBR + 0x100` (`+0x400` for TLB misses, `+0x600` for interrupts). An exception with `SR.BL = 1` is a manual reset
(`EXPEVT = 0x20`, PC `0xA0000000`). The fixed latency is about 6 cycles.

`SPC` rules: re-execution type: the instruction's address (the **branch's** address if it is in a delay slot, as
qemu does and as the PR-write inhibit rule of 5.6.4 implies; the text of 5.7-3a says the delay slot's address,
which is contradicted by the slot-illegal rule); TRAPA: the next instruction; interrupts: the next instruction to
execute. The `PR` write of a BSR/JSR whose delay slot faults is **not** inhibited (it is rewritten identically when
the branch re-executes).

Interrupts (INTC side of the interface): `irq_req / irq_lvl[3:0] / irq_code[11:0]`, `nmi_req`, `nmi_bl_en`; the CPU
asserts `irq_ack` (and `irq_ack_nmi`) when it takes one. Accepted when `SR.BL = 0` and level > `SR.IMASK`; NMI is
not maskable by IMASK. The pipe is drained first, so the saved PC is exact; they are not taken between a delayed
branch and its delay slot or in the middle of a multi-micro-op instruction. SLEEP stops issue; any
acceptable interrupt (BL ignored) wakes it. `sleeping` is an output.

Reset: `rst_n` (power-on) and `man_rst_n` (manual): `PC = 0xA0000000`, `SR = 0x700000F0`, `VBR = 0`, `EXPEVT = 0` or
`0x20`.

## 3. Memory interfaces (core side)

All on the 100 MHz clock.

* **Instruction port**: `if_req, if_addr[31:0] (8-byte aligned, virtual), if_tag; if_ready; if_rvalid, if_rdata[63:0]`.
  In-order responses, any latency, up to three requests outstanding. After a redirect the responses of the old stream
  are counted and dropped.
* **Data read** (request in E, data in M): `dr_req, dr_addr, dr_size; dr_data[31:0]` (the aligned 32-bit word containing
  the address; the core extracts, extends and, in big-endian mode, byte-swaps).
* **Data write / maintenance** (presented in M): `dw_req, dw_addr, dw_data, dw_be[3:0], dw_op` (0 store, 1 OCBI, 2 PREF).
* `d_wait`: the memory cannot accept the E-stage load request or complete the M-stage access this cycle; the
  pipeline freezes. A load in E never overtakes an older store in M (the memory model applies the store first).
* On-chip registers at `0xFF00_0000-0xFF00_FFFF` are answered inside the core (stage A: TEA `0xFF00000C`,
  TRA `0x20`, EXPEVT `0x24`, INTEVT `0x28`; the MMU and cache registers join them in stages C and D); the rest of
  P4 goes to the external port for the INTC/TMU/BSC ... peripherals.
* Endianness: `big_endian` (static; the real chip samples MD5 at reset). Little endian is the Dreamcast's mode.

## 4. What is not bit-exact with the real SH-4 (stage A)

* Cycle counts differ as tabulated above; the instruction results do not.
* `DIV1 Rn,Rn` reads the old Rm; the manual's C text reads the already shifted value. (Hardware reads the register
  file once.) Unverified on real hardware.
* `MAC.W @Rm+,@Rn+` and `MAC.L` with `Rm == Rn` read the second operand after the first increment, as in the
  manual's text (qemu loads both before incrementing).
* `MAC.W` with `SR.S = 1`: saturation and the MACH bit 0 overflow flag as in the text of 10.55 (the manual's C code does
  not set MACH).
* `LDC/STC` of SGR: SH7750 has `STC SGR` only; `LDC Rm,SGR` is illegal here (it is an SH-4A addition).
* PREF to the store-queue area, `LDTLB`, user break controller, `SLEEP` standby: stages C and later or not
  implemented (UBC is not implemented).
