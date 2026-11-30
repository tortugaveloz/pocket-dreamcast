# SH-4 CPU: microarchitecture

Source of truth for the instruction set, exceptions and pipeline: Hitachi SH7750 Programming Manual
(ADE-602-156B) and Hardware Manual. Section numbers below refer to the Programming Manual.

The design was written twice. The first version (stage A of the history in docs/area.md: 5 stages, optional dual issue,
decode and pair checking in one stage) was functionally complete but its critical path was 18 ns; it never came close
to 100 MHz. The version described here was restructured around one rule: **every stage has a few logic levels and
everything that decides late is registered before it acts**. It is single issue (see 1.3).

## 1. Pipeline

`rtl/sh4_core.sv` (parameters `BP` static prediction, `FPU`, `FIPR_SER`, `BE` big-endian support), `rtl/sh4_top.sv` (core +
caches; parameter `OBS` keeps the testbench observation outputs).

| Stage | Work |
|---|---|
| F | fetch queue: 64-bit windows (4 halfwords) from the instruction port, 8 halfword entries, address-error "poisoned" entries; a response goes straight to the DQ register when the queue is empty (bypass). A backward BT/BF without delay slot is recognised as it enters DQ (opcode bits and one adder) and redirects the fetch in the next cycle |
| DQ | output register of the queue: the halfword being decoded. A multi-micro-op instruction stays here while its micro-ops are decoded, one per cycle (`dstep`) |
| DEC | decode (`sh4_decode.sv`) into the issue register `ib0` (one entry): micro-op, bank-resolved register numbers, the control registers it reads, FPR read-index flags, static prediction; BRA/BSR and BT/S, BF/S with a negative displacement redirect the fetch from here (registered, acting once the delay slot is in DQ) |
| ISS | exception flags (illegal, privileged, FPU disabled: from SR now), hazards, register read with the write-back bypass, **operand arrangement** (below), forwarding selects (registered), FPR operand read. RTS, and JMP/JSR whose register needs no forwarding, redirect from here |
| EX | operand forwarding with the registered selects, ALU / compare / address generation / branch resolution, multiplier and FPU start |
| MEM | data access result, exceptions, architectural commit |
| WB | register-file write |

Real SH-4: five integer stages, two instructions per cycle. Here seven stages in order, one instruction per cycle.

### 1.1 Rules that make 100 MHz possible

* **Operand arrangement at issue.** The load/store unit, the branch unit and the ALU each add *two registered-select values*:
  at ISS the issue logic puts the base (register, GBR or 0), the index (R0, displacement, minus the access size or 0), the
  immediate (as the second ALU operand), the store data (R0 for the `R0,@(disp,Rn)` forms) and the branch operands (target
  = va + vb: register, register + pc + 4, PR, SPC, or the decoded pc-relative target) into `va/vb/vr`. In EX only the
  forwarding mux (4:1, 2-bit registered select, two copies of the select) remains in front of one adder.
* **Registered redirects.** A branch resolved in EX, a jump known at ISS, a static prediction in DEC or DQ, a cache replay and an
  exception request a redirect through a register; the fetch of the target starts in the cycle the request is acted on. Only
  the delay slot of a *delayed* redirecting branch is kept (in `ib0` and the rest of its micro-ops in DQ); everything else
  behind the branch is dropped, so a wrong-path slot is never issued (`tests/asm/wrongpath1.S`).
* **Replay instead of freeze.** A data-cache miss does not stop the pipeline: the load is flushed with everything behind it
  and fetched again after `replay_hold` drops (the line has arrived). No signal fans out from the cache to the whole core.
  Multi-micro-op instructions are built so that a replay from the instruction's first micro-op is harmless (the loads come
  first, pointer updates last).
* **Decode-time flags.** Everything the issue logic needs about the instruction in E and M (does it read/write SR, is it an
  RTE, a multiply, an FP op, a load that writes a register ...) is a registered bit (`ef`), not a decode of the uop.
* **Deferred exception flags.** Illegal/privileged/FPU-disabled are evaluated at ISS from the live SR, not at DEC.
* **Issue register.** One decoded entry; its data is either held or loaded with the decoded entry (one select), only the valid
  bit depends on the flush rules. A delayed branch issues when its slot is in DQ. Flushes clear only valid bits.
* **Late selects at the end.** The DEC fields are formed for the plain decode and for the sequence step in parallel and the
  multi-micro-op flag (a flat function of the opcode) selects last; the EX result is an AND-OR of the adder, shifter, other ALU,
  control-register and address results with a one-hot select decided at issue; the SHAD/SHLD shift amount is prepared at issue.
* **Pipelined units.** FPU and multiplier units are pipelined (FMA 7 stages, dot 8, FLOAT/FTRC 4, MAC 4); see fpu.md.
* **Overlapped FP issue** (branch `cpu-pipe`, docs/cpu-perf.md 6): FP loads / stores / moves and the single-precision arithmetic of the pipelined units issue back to back; the
  issue stage asks the FPU (`hz`) which checks a scoreboard of the FPRs / FPUL with a write in flight and a calendar of the FPR write port. FDIV, FSQRT, FIPR, FTRV, FSCA, FCMP in
  PR = 1, FPSCR transfers and everything with exceptions enabled stay exclusive. `h_mf & e_ld` still keeps irreversible FP starts and multiplies out of the shadow of a load.

### 1.2 Latencies and cycle counts

Measured on the RTL with an ideal memory (`tools/bench.sh`, steady-state cycles per loop iteration); "SH-4" is the estimate
of `tools/sh4_timing.py` from the Table 8.3 latencies and Table 8.2 pairing for a 200 MHz chip:

| kernel (instructions per iteration) | first version (5 stages, not 100 MHz) | start of the 100 MHz rework | now | SH-4 estimate, cycles at 200 MHz | time ratio now |
|---|---|---|---|---|---|
| memcpy, 2 words per iteration (7) | 8 | 10 | 8 | 6 | 2.7x slower |
| memcpy1, 1 word (5) | 8 | 9 | 7 | 4 | 3.5x |
| sumload, 2 loads + adds (6) | 8 | 9 | 7 | 6 | 2.3x |
| multiply loop (7) | 13 | 16 | 14 | 13 | 2.2x |
| `mac.l` loop (3) | 8 | 12 | 9 | not estimated | (MAC.L is a 5 micro-op sequence here) |
| calls: JSR / RTS of a leaf (9) | 15 | 20 | 15 | not estimated | |

(The ratio is the time ratio: cycles here x 10 ns over cycles there x 5 ns.) What brought the cycles back: static prediction
redirects from DEC (BRA, BSR, BT/S, BF/S) or as the halfword enters DQ (BT, BF without slot) instead of from ISS; RTS, and JMP/JSR
whose register needs no forwarding, redirect from ISS instead of EX; a delayed branch issues as soon as its slot is in DQ (the
first version waited for the slot to be decoded); one issue register instead of a two-entry buffer.

The penalties below are read off the pipeline (they add up to the kernel counts above; they were not measured one by one):

| | Real SH-4 (Table 8.3) | Here |
|---|---|---|
| ALU result to next instruction | 1 | 1 (forwarding E to E) |
| FP instruction to the next independent FP instruction (FMOV, FADD, FMUL ...) | 1 | 1 (overlapped issue; dependent: FMA 9 / FLOAT 5 / FP load 4 clocks until the next reader issues) |
| MOV Rm,Rn | 0 | 1 |
| load to use | 2 | 2 (one bubble) |
| CMP, then BT/BF | 1 | 1 |
| BRA / BSR / BT/S / BF/S (backward) taken, predicted in DEC | 2 | the target issues 2 cycles after the delay slot (1 bubble) |
| BT / BF backward, no slot, predicted as it enters DQ | 2 | 2 bubbles (3 when the branch came straight from a fetch response: predicted in DEC) |
| RTS, JMP/JSR without forwarding (redirect at ISS) | 3 | 2 bubbles after the delay slot |
| mispredicted BT/BF, BRAF/BSRF, RTE, JMP/JSR with a forwarded register (EX) | 3 | 3-4 bubbles |
| MUL.L ... to STS MACL | 4 | 5-6 (multiplier is a 4-stage pipeline on DSP blocks, then the register write) |
| SHAD/SHLD | 1 | 2 (two micro-ops) |
| LDC/STC SR, SPC ... | 1-4 | blocks decode until the write has committed; STC SR also waits for T/M/Q writers in EX/MEM |
| TAS.B, AND.B/OR.B/XOR.B/TST.B @(R0,GBR) | 4-5 | sequences of 4 / 3 / 2 micro-ops |

### 1.3 Single or dual issue

The first version had a `DUAL` parameter with the Table 8.2 pairing rules (any two groups except CO with anything, and
equal groups, except MT with MT; no register dependence inside a pair, at most two register writes, no pair with a delay
slot or a multi-micro-op instruction). Measured at that time (stage A, area-balanced fit, seeds 1-3):

| | ALMs | cycles/iteration (memcpy, sumload, mulloop, calls) | worst setup slack at 100 MHz |
|---|---|---|---|
| single issue | 3810 | 8, 8, 13, 15 | -8.50 ns |
| dual issue | 5018 (+32 %) | 7, 8, 13, 14 | -10.75 ns |

Dual issue buys 0-12 % in cycles for 32 % more logic and 2 ns more on the critical path (the pairing check sits between the
queue and the register read). Because the target is 100 MHz first, the restructured core is single issue, and the pairing
rules were removed from the RTL (the old file is kept in git history).

### Multi-micro-op instructions

MAC.W, MAC.L, SHAD, SHLD, TAS.B, TST.B/AND.B/OR.B/XOR.B #imm,@(R0,GBR), every LDC.L/LDS.L/STC.L/STS.L, FMOV with
SZ=1 (and FMOV @(R0,Rm) in that mode: address first) expand in DEC into ordinary micro-ops (`sh4_decode.sv`, sequence part):
the instruction stays in DQ and one micro-op per cycle is decoded into the issue register. They use two hidden register-file
entries (24, 25) and flow through the normal pipeline. The loads of a sequence come first and the pointer updates last; a
cache-miss replay resumes at the micro-op that missed (`dstep` is reloaded with its index), so two loads of one instruction
that map to the same line cannot evict each other for ever. Interrupts are not taken between the micro-ops of one instruction.
A fault in a later micro-op of MAC leaves the pointer registers already incremented (the real chip is precise here).

### Register file

24 architectural registers (R0-R7 bank 0, R0-R7 bank 1, R8-R15) plus the two temporaries, `sh4_regfile.sv`: three
read ports (Rm/Rn, the other operand, R0; the read address is the issue register's field, absorbed into the MLAB address
register) and two write ports (ALU/pointer result, load data) built from MLAB memory blocks as a live-value table. SGR is
read through the R0 port when an exception starts (the port's index is forced to R15). Bank selection (`SR.MD & SR.RB`)
happens in DEC; `LDC/STC Rm_BANK` use the other bank.

## 2. Exceptions, interrupts, reset

Per section 5. General exceptions (illegal instruction, slot illegal, privileged instruction in user mode, FPU disable,
instruction address error carried by a poisoned queue entry; data address errors including user-mode accesses to
P1-P4) travel down the pipe with the instruction and are taken at MEM in program order. Taking one: the younger instructions
are discarded, the older finish, two idle cycles let the register file settle, then `SPC, SSR, SGR, EXPEVT/INTEVT, TRA, TEA` are
written, `SR.MD/RB/BL` are set and the fetch goes to `VBR + 0x100` (`+0x600` for interrupts). An exception with
`SR.BL = 1` is a manual reset (`EXPEVT = 0x20`, PC `0xA0000000`). About 6 cycles of fixed latency.

`SPC` rules: the instruction's address (the **branch's** address if it is in a delay slot, as qemu does and as the PR-write
inhibit rule of 5.6.4 implies; the text of 5.7-3a says the delay slot's address, which is contradicted by the slot-illegal
rule); TRAPA: the next instruction; interrupts: the next instruction to execute.

Interrupts: `irq_req / irq_lvl[3:0] / irq_code[11:0]`, `nmi_req`, `nmi_bl_en` (registered on entry, so one cycle late); the CPU
asserts `irq_ack` (and `irq_ack_nmi`) when it takes one. Accepted when `SR.BL = 0` and level > `SR.IMASK`; NMI is not maskable by
IMASK. The pipe is drained first, so the saved PC is exact; they are not taken between a delayed branch and its delay slot or in
the middle of a multi-micro-op instruction. SLEEP stops issue; any acceptable interrupt (BL ignored) wakes it.

Reset: `rst_n` (power-on) and `man_rst_n` (manual): `PC = 0xA0000000`, `SR = 0x700000F0`, `VBR = 0`, `EXPEVT = 0` or `0x20`.

## 3. Memory system

### 3.1 Core ports (`sh4_core`)

All on the 100 MHz clock.

* **Instruction port**: `if_req, if_addr[31:0] (8-byte aligned, virtual), if_tag; if_ready; if_rvalid, if_rdata[63:0], if_rtag`.
  In-order responses, any latency; after a redirect the responses of the old stream are counted and dropped.
* **Data access, EX**: `dr_req` (any load, store or OCBI/PREF: the cache reads its tags now), `dr_st` (not a load),
  `dr_addr`, `dr_size`. The request is speculative (the instruction can still fault or be flushed).
* **Data access, MEM**: `dr_data[31:0]` (the aligned word containing the address; the core extracts, extends and, in
  big-endian mode, byte-swaps) and `dr_miss`. `dr_miss` makes the core flush the load and everything behind it and wait
  for `replay_hold` to fall before fetching the load again. `dr_mv` / `dr_done` tell the cache that a genuine load is in
  MEM / completes now. `dr_miss` must be 0 for loads of the on-chip register space.
* **Stores and maintenance, MEM** (committed): `dw_req, dw_addr, dw_data, dw_be[3:0], dw_op` (0 store, 1 OCBI, 2 PREF);
  `dw_full` stops stores and maintenance at issue (a few already in the pipe still arrive).
* **On-chip registers**: TEA `0xFF00000C`, TRA `0xFF000020`, EXPEVT `0xFF000024`, INTEVT `0xFF000028` are inside the core.
  The rest of `0xFF00xxxx` and `0xF0000000-0xF7FFFFFF` is presented as `creg_we/creg_re/creg_addr/creg_wdata`
  to the cache block (CCR, QACR0/1; cache arrays are not implemented and read 0). The cache block returns its registers on
  `dr_data` (and 0 for the rest of P4), so that the core only ORs its own four registers into the load data; the
  `creg_rdata` port is kept but not used.
* Endianness: `big_endian` (static). Little endian is the Dreamcast's mode; the caches are byte-lane agnostic.

### 3.2 Address space, no translation (`AT = 0`)

The MMU's translation is not built (see 5). The mapping of the SH7750 with `MMUCR.AT = 0`:

| Region | Addresses | Treatment |
|---|---|---|
| U0 / P0 | `0x00000000-0x7FFFFFFF` | physical address = bits 28:0; cached (if enabled); user mode allowed |
| P1 | `0x80000000-0x9FFFFFFF` | physical = bits 28:0; cached; privileged |
| P2 | `0xA0000000-0xBFFFFFFF` | physical = bits 28:0; **not cached**; privileged |
| P3 | `0xC0000000-0xDFFFFFFF` | as P1 with `AT = 0` |
| P4 | `0xE0000000-0xFFFFFFFF` | on-chip: store queues `E0000000-E3FFFFFF`, registers `FF000000-`, arrays `F0000000-F7FFFFFF`; privileged |

The cache decides cacheability from address bits 31:29 and `CCR.OCE / ICE`. Accesses with `SR.MD = 0` to anything above
`0x7FFFFFFF` (except the store queues, which are user-accessible as on the chip) raise the address error.

### 3.3 Operand cache (`sh4_dcache`): write-through, no write-allocate

16 KiB, direct mapped, 32-byte lines, 512 lines: tag array 512 x 16 (15 tag bits + valid), data as two 32-bit-wide RAMs
(even / odd word). Read in EX, tag compare and data select in MEM. Behaviour:

* **Load hit**: data in MEM. **Load miss**: `dr_miss`; the cache waits for the write buffer to drain, reads the 32-byte line
  as four 64-bit beats on the bus, writes the line and its tag, drops `replay_hold`; the core re-executes the load and hits.
* **Store**: always queued in an 8-entry write buffer (word + byte enables, drained in order on the bus write channel); if the
  line is present its data array is updated at the same time (**write-through**). A store miss does **not** allocate a line
  (**no write-allocate**). A load issued right behind a store to the same word, or behind an OCBI of the same line, is
  replayed (the arrays were read before the write landed).
* **Uncached (P2, or `CCR.OCE = 0`)**: a load is one 64-bit bus read of the word (after the write buffer has drained, so loads
  are never reordered with earlier stores); the word is kept in a two-entry buffer for the re-executed load and forgotten when
  the instruction commits. A store is queued like any other.
* **Maintenance**: `OCBI` invalidates the line if present. `OCBP` and `OCBWB` are **no-ops** (a write-through cache has no
  dirty lines). `MOVCA.L` is a plain store (a miss does not allocate). `PREF` of a cacheable address is a no-op; `PREF`
  to the store-queue area starts the burst (3.5). `CCR.OCI = 1` starts a 512-cycle sweep that clears all valid bits; loads
  in the meantime replay.
* `CCR` (`0xFF00001C`): `OCE` bit 0, `ICE` bit 8, `OCI` bit 3, `ICI` bit 11 act; `WT`, `CB`, `ORA`, `OIX`, `IIX` read back
  what was written but have no effect (RAM mode and the index modes are not implemented). Reset value 0 (caches off).

System consequences (the chip has the same ones; here they are simply the whole story because there are no dirty lines):

* Data the CPU writes is in RAM as soon as the write buffer has drained, in program order. **To know that the writes have
  reached memory before starting a DMA / PowerVR operation, read any P2 location** (an uncached read waits for the buffer).
  Without copy-back, nothing has to be flushed or purged before a device reads RAM.
* Data another master (DMA, PowerVR, the audio processor) writes into RAM is **not** seen through a line that is already in the
  cache: invalidate with `OCBI` on each line (or `CCR.OCI`) before the CPU reads it. A load to an address that was never cached
  or was invalidated reads the current RAM.
* Stores do not update the instruction cache: self-modifying code needs `CCR.ICI` (as on the chip).

Estimated cost of copy-back with write-allocate instead (not built; estimate, not a measurement): one dirty bit per line
(tag RAM width + 1), a 32-byte write-back buffer (256 flip-flops or one MLAB set), the eviction state machine and a
write-allocate fill path: about +350 ALMs (range 250-500) and +0.5 M10K on top of the numbers in area.md.

### 3.4 Instruction cache (`sh4_icache`)

8 KiB, direct mapped, 32-byte lines (256 lines), tag RAM 256 x 17, data RAM 1024 x 64. One request at a time (hit
latency one cycle, a request accepted every second cycle: 8 bytes each). Miss: 32-byte line fill (burst of four beats), then
the line is read again. Uncached fetch (P2, `ICE = 0`): one 64-bit bus read per request. `ICI` sweeps 256 cycles.

### 3.5 Store queues

`E0000000-E3FFFFFF`: word stores go to `SQ0` (`addr[5] = 0`) / `SQ1` (`addr[5] = 1`), 8 words each. `PREF` with such an address
waits for the write buffer, then sends a 32-byte burst (four 64-bit write beats with `wr_burst`) to the physical address
`{QACRn[4:2], addr[25:5], 5'b0}`; `dw_full` stays high until it is done. `dw_full` only holds instructions at issue: a PREF to
a store queue, or a store into the queue being sent, that is already past issue when a burst starts (back-to-back PREF of SQ0
and SQ1, as KallistiOS' `sq_cpy` does) is replayed from MEM like a cache miss and runs after the burst (`tests/asm/sq2.S`).
Stores into the other queue proceed.

### 3.6 System bus interface (`sh4_top`)

One read channel with one request outstanding (the arbiter gives the data cache priority) and one write channel:

* read: `rd_req, rd_addr[28:0], rd_burst (4 beats) ; rd_ready` handshake; data `rd_valid, rd_data[63:0], rd_last` in order.
  The address is 8-byte aligned except bit 2 of a single data read, which names the half wanted (for targets where
  reading the other half is not harmless: docs/soc.md 2.5).
* write: `wr_req, wr_addr[28:0] (8-byte aligned), wr_data[63:0], wr_be[7:0], wr_burst, wr_last ; wr_ready`. A single write is one
  beat with the byte enables in the half selected by address bit 2; a store-queue burst is four beats with their own addresses.
* The slave must perform accesses in arrival order (a read behind a write sees it).
* Interrupts: as in 2. Observation: `ret_n, dbg_pc, trc_v, trc_pc` (retired instruction, for the testbench).

## 4. What is not bit-exact with the real SH-4

* Cycle counts differ as tabulated above; the instruction results do not.
* `DIV1 Rn,Rn` reads the old Rm; the manual's C text reads the already shifted value. Unverified on real hardware.
* `MAC.W @Rm+,@Rn+` and `MAC.L` with `Rm == Rn` read the second operand after the first increment, as in the manual's text.
* `MAC.W` with `SR.S = 1`: saturation and the MACH bit 0 overflow flag as in the text of 10.55.
* `LDC/STC` of SGR: SH7750 has `STC SGR` only; `LDC Rm,SGR` is illegal here (it is an SH-4A addition).
* The delay slot of `RTE` waits until the RTE has committed (it runs with the restored SR: the real chip runs it with the old
  SR). Bank-dependent register numbers of the slot are resolved at decode, i.e. with the old bank.
* PREF of a cacheable line, OCBP, OCBWB are no-ops (see 3.3); `MOVCA.L` does not allocate.
* FPSCR *cause* field (bits 17:12): with the overlapped FPU (docs/cpu-perf.md 6) it holds the flags of the FP operation that completed last, which for FMA / FLOAT / FCMP in flight at the same time is not always the last in program order
  (the accumulated *flag* bits are exact; a read of FPSCR waits for the FPU to be idle).

## 5. Not implemented

* UTLB / ITLB, `LDTLB`, the MMU registers and TLB exceptions (an optional later stage, to be measured separately). `LDTLB` is a no-op.
* Cache arrays through P4 (`F0xxxxxx`), cache RAM mode (`ORA`), index modes (`OIX`, `IIX`).
* User break controller, standby modes, `SLEEP` is the plain sleep.
* FSCA / FSRRA (SH-4A; illegal here), FPU: docs/fpu.md.

## Timing changes for the combined design (`24d4143`, `96ce1c8`)

Measured in dc_top (docs/soc.md 6.7, 6.8 on branch `soc`); no cycle-count change (`tools/bench.sh` identical before and
after, with and without `+dwait=10`), no area growth (sh4_top inside dc_top 5,233-5,241 / 6,224-6,234 ALMs).

* **R0 port of the register file**: its read index is known a clock early ({0, bank, 000} when the issue register loads,
  `ib0.pr` when it holds), so the LVT set select and the W-stage bypass hits of that port are registered (`r_ld`, `r_h0l`,
  `r_h1l`, `r_lsl` and the held versions) and `bvr` is built from them. `sh4_regfile` has the ports `ls_ext`, `ls`,
  `lvt_nx` for it. A Verilator-only reference register file checks every read.
* **ISS redirect target**: taken from `e.va` when the redirect comes from ISS; `rr_id_tgt` is only the DEC target. This
  removed `ib0.pa -> LVT mux -> bypass -> rr_id_tgt`, the path that failed in the combined design.
* **`w_full`** (`sh4_dcache`): two registered flags (`wf_hi` = write buffer at 5 or more, `sq_nz` = store queue busy)
  computed with the state they describe, instead of compares of `wf_n` and `sq_st` in front of the core's stall. A
  Verilator assertion compares them with the state every clock.
