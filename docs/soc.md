# The combined CPU + GPU design (`dc_top`)

`rtl/soc/dc_top.sv`: the SH-4 (`sh4_top`: core, FPU, caches, store queues, no MMU) and the PowerVR2 as far as it is built
(`gpu_top`: ISP, TSP back end, registers, palette, interim command decoder, tile sequencer, write-back, sync generator) on
**one 100 MHz clock**, with the glue between them. The point is a measured floor for "CPU + GPU" on the Pocket's
5CEBA4F23C8 and a first check that the two blocks work together.

Merged on branch `soc`:

| Source | Branch | Commit | What |
|---|---|---|---|
| CPU | `main` | `9c2bee6` | `sh4_top` and everything under `rtl/sh4_*`, the CPU's tests and tools |
| GPU | `gpu` | `9d37ce7` (RTL = checkpoint `a37a01b`; `9d37ce7` adds docs only) | `rtl/gpu/*`, `sim/gpu`, docs/gpu.md, docs/gpu-area.md |

The merge changed no RTL of either side. Conflicts: `.gitignore` (both lists kept) and `tools/fit_summary.py` (both
additions kept: the CPU side's worst setup / hold over all corners and clocks, the GPU side's per-corner setup and hold).

**This design holds a partial GPU** (no TA, no TSP front end, no frame-buffer read-out, interim shading). Its ALM count is
therefore a **floor** for CPU + GPU, not the total; section 7 adds the estimates for the rest.

## 1. Block diagram

```
                 +-------------------- dc_top (one clock) -----------------------------------------------+
  rst_n -------> | reset sync                                                                            |
                 |  sh4_top  --wr--> write queue (2) --+--> ram_wr_*                                     | -> main RAM controller
                 |  (u_cpu)          decode at entry   +--> ext_wr_*                                     | -> boot ROM / G1 / G2 / AICA side
                 |           --rd--> read engine  -----+--> ram_rd_*, ext_rd_*                           |
                 |   ^ IRL 6/4/2                       +--> gpu_top register port (0x005F8000-9FFF)      |
                 |   |                                 +--> dc_sb (0x005F6880-8F, 0x005F6900-3F)         |
                 |  dc_sb <--- gpu_top irq pulses      +--> gpu_top TA port (area 4 bursts)              |
                 |   ^ sb_nrm_in / sb_ext_in / sb_err_in (blocks not built)                              |
                 |                                     +--> 32-bit view conversion --> dc_vram_arb --+   |
                 |  gpu_top (u_gpu) --vm_wr/vm_rd------------------------------------> dc_vram_arb --+-->| vram_* -> video-memory controller
                 |          --vid_*----------------------------------------------------------------------| -> video out / APF bridge
                 +---------------------------------------------------------------------------------------+
```

## 2. Address map implemented

The SH-4 presents 29-bit physical addresses (P0-P3 with `MMUCR.AT = 0`, docs/cpu.md 3.2); P4 (the store queues, the cache
registers) never reaches the bus. Sources (public only; no emulator code, no Sega documents):

* [KOS] KallistiOS, `kernel/arch/dreamcast/include/dc/pvr/pvr_regs.h` (PVR register offsets, `0x10000000` polygon input,
  `0x10800000` YUV, `0x11000000` 64-bit and `0x13000000` 32-bit texture path), `include/dc/asic.h` and `hardware/asic.c`
  (SB_ISTNRM/EXT/ERR at `0x005F6900/04/08`, the IML2/4/6 masks at `0x005F6910-38`, the event bit numbers, IRL codes 9/B/D
  for the masks of 0x6930/0x6920/0x6910), `hardware/pvr/pvr_dma.c` (SB_LMMODE0/1 at `0x005F6884/88`, 0 = 64-bit path,
  1 = 32-bit), `kernel/startup.S` (the main-RAM mirror at +16 MiB), `include/arch/irq.h` (EXC_IRQ9 = 0x320, IRQB = 0x360,
  IRQD = 0x3A0). Checked at KallistiOS commit `38aeee7`.
* [MC] Marcus Comstedt, <http://mc.pp.se/dc/memory.html> (areas 0-5) and <http://mc.pp.se/dc/pvr.html> (the two views of
  video memory, address bit 24).
* [WIKI] <https://dreamcast.wiki/Memory_map>, <https://dreamcast.wiki/VRAM> (64-bit and 32-bit views, the `x800000-xFFFFFF`
  holes, the `0x06000000` / `0x07000000` mirrors, the example address mapping).
* [LINUX] `arch/sh/boards/mach-dreamcast/irq.c` and `arch/sh/include/mach-dreamcast/mach/sysasic.h` (the same registers and
  bits, write-1-to-clear).
* [SH7750] Renesas SH7750 group hardware manual (public): IRL priority = 15 - IRL code, INTEVT = 0x200 + 0x20 x code.

### 2.1 Decode (`dec()` in dc_top.sv)

| Physical address | Target | Notes |
|---|---|---|
| `0x005F8000-0x005F9FFF` | `gpu_top` register port | PVR registers `0x000-0x7FF`, palette `0x1000-0x1FFF` [KOS] |
| `0x005F6880-0x005F688F` | `dc_sb` | TFREM (reads 0), **LMMODE0**, **LMMODE1**, FFST (reads 0: no TA FIFO yet) |
| `0x005F6900-0x005F693F` | `dc_sb` | **ISTNRM, ISTEXT, ISTERR, IML2/4/6 NRM/EXT/ERR** |
| rest of area 0 (`0x00000000-0x03FFFFFF`) | `ext_*` | boot ROM, flash, the other Holly system registers (DMA, Maple, G1, G2, PDT ...), AICA, RTC, the expansion |
| `0x04000000-0x047FFFFF` (mirror `0x06000000`) | video memory, 64-bit view | [WIKI] |
| `0x05000000-0x057FFFFF` (mirror `0x07000000`) | video memory, 32-bit view | converted (2.2) |
| `0x04800000-0x04FFFFFF` etc. | none | reads all ones, writes ignored (the holes of [WIKI]) |
| area 2 `0x08000000-0x0BFFFFFF` | `ext_*` | |
| area 3 `0x0C000000-0x0FFFFFFF` | `ram_*` (16 MiB, address bits 23:3) | mirror at +16 MiB [KOS startup.S]; the mirrors at `0x0E000000/0x0F000000` are inferred, not confirmed |
| `0x10000000-0x107FFFFF` | `gpu_top` TA port, area 0 (polygons) | store-queue / DMA bursts only; `TA_INTERIM = 1`: area 3 (interim ISP commands, 2.4) |
| `0x10800000-0x10FFFFFF` | `gpu_top` TA port, area 1 (YUV) | bursts |
| `0x11000000-0x117FFFFF` | video memory writes, view by **LMMODE0** | texture-memory direct path [KOS] |
| `0x13000000-0x137FFFFF` | video memory writes, view by **LMMODE1** | [KOS]; `0x12000000-0x127FFFFF` decodes as the TA FIFO (mirror inferred, not confirmed) |
| reads of area 4, single writes to the TA FIFO | none | reads all ones; single writes dropped (the FIFO takes 32-byte bursts) |
| areas 5, 6, 7 | `ext_*` | G2 expansion and the rest |

### 2.2 Video memory: the two views

8 MiB in two 4 MiB banks. The 64-bit view (`0x04000000`) is the memory as the GPU sees it, 8 bytes a beat; in the 32-bit
view (`0x05000000`) the banks follow each other. Byte offset `A` of the 32-bit view is byte
`{A[21:2], A[22], A[1:0]}` of the 64-bit view ([WIKI] "Example Address Mapping": 64-bit `0x04000004` = 32-bit
`0x05400000`, 64-bit `0x04000008` = 32-bit `0x05000004`; [MC] pvr.html). The external port is the 64-bit view only;
the glue converts:

* a write beat of the 32-bit view becomes one single-beat write of the 64-bit view per 32-bit word with byte enables
  (a store-queue burst: 8 single writes);
* a read of the 32-bit view becomes two requests of the 64-bit view (two single beats for an uncached read, two 4-beat
  bursts for a cache-line fill), the word of bank `A[22]` taken from each beat, two words a beat for the CPU.

### 2.3 Holly interrupts (`rtl/soc/dc_sb.sv`)

| Register | Implemented |
|---|---|
| SB_ISTNRM `0x005F6900` | bits 21:0 latched events, a 1 written clears; bit 30 = some ISTEXT bit, bit 31 = some ISTERR bit |
| SB_ISTEXT `0x005F6904` | the four lines `sb_ext_in` (GD-ROM 0, AICA 1, modem 2, expansion 3), registered; writes ignored (cleared at the source) |
| SB_ISTERR `0x005F6908` | 32 latched events (`sb_err_in`), a 1 written clears |
| SB_IML2/4/6 NRM/EXT/ERR `0x005F6910-38` | masks (22, 4 and 32 bits) |

ISTNRM events from `gpu_top` [KOS asic.h]: render done -> bits 0, 1 and 2 together (video, ISP, TSP: the GPU has one
"render done", raised when the last tile of the render is written back), V-blank in -> 3, V-blank out -> 4, H-blank -> 5,
list ends `irq_list_end[3:0]` -> 7-10 (opaque, opaque modifier, translucent, translucent modifier) and `irq_list_end[4]`
-> 21 (punch-through). **Assumption**: `gpu_top`'s list-end bits are in that order (docs/gpu.md does not say; they are zero
until the TA exists). The other bits (YUV 6, DMA ends 11-20) come from `sb_nrm_in` (pulses from the blocks not built).

A level is pending when `(ISTNRM & IMLnNRM) | (ISTEXT & IMLnEXT) | (ISTERR & IMLnERR)` is not zero; the highest of 6, 4, 2
drives the SH-4's interrupt input (registered) with `INTEVT = 0x200 + 0x20 x (15 - level)`: **0x320, 0x360, 0x3A0**
[SH7750, KOS irq.h]. `sh4_top` has no INTC of its own (docs/cpu.md 2): the glue gives it the level and the code, as the
SH7750's INTC does for IRL interrupts in the console's configuration. The request is a level; the handler clears it by
writing ISTNRM and should read the register back before RTE (the read waits for the write, as on the console), which the
smoke test's handler does.

**Not confirmed by a public source**: which of ISTNRM bits 30 / 31 summarises ISTEXT and which ISTERR (taken as 30 = EXT,
31 = ERR), and whether ISTEXT ignores writes (KOS and NetBSD write it back; here it ignores them).

### 2.4 TA FIFO and the interim commands

`gpu_top` takes 64-bit beats with an area and a "last" flag. The SH-4 sends a store-queue burst as four beats with their own
addresses (docs/cpu.md 3.5). Until the TA exists, `gpu_top` takes one **interim ISP command** per packet, up to 6 beats (307
bits: a triangle). A store-queue burst is only 4 beats, so an interim packet cannot be one burst. The glue therefore frames
interim packets as **64 bytes: SQ0 then SQ1**, and `ta_last` is the last beat of a burst whose address has bit 5 set (the
second half of the 64-byte block); `gpu_top` ignores beats 6 and 7. On the YUV area every burst ends a packet. When the TA
exists, packet lengths come from the parameter control word as on the console, `TA_INTERIM` becomes 0 and the polygon
area goes to `ta_area` 0 with `ta_last` at each burst's end.

## 3. The glue

* **Reset**: `rst_n` synchronised (two flops); the CPU gets the synchronised `rst_n`, the GPU, the arbiter and the system
  block an active-high copy.
* **Write queue** (2 entries, ~110 bits each): CPU write beats, decoded at entry (target, TA area, TA packet end).
  `wr_ready` = not full (a register), one beat a clock. The head is dispatched to its target: main RAM, ext, the GPU's
  register port, `dc_sb`, the TA port, the video-memory arbiter (through the 32-bit-view converter; the view of the texture
  path is taken at the head, so a write of LMMODE applies to the bursts behind it), or dropped.
* **Read engine**: one read at a time (as `sh4_top`). A read is taken only when the write queue is empty and no write is
  offered, so a read sees every earlier write (the SH-4 drains its own write buffer first, docs/cpu.md 3.3); a write is not
  presented to RAM / ext while a read request waits there. Register reads (GPU: two reads of the 32-bit port, `dc_sb`: one
  clock) return both words of the 8-byte address (the CPU picks the half). Data from RAM, ext and video memory is
  registered once before the CPU (one clock of latency, so that the external ports' input delay never meets the CPU's
  logic). A cache-line fill of a register area returns the first beat four times (not meaningful; nothing reads Holly's
  registers through the cache).
* **Video-memory arbiter** (`rtl/soc/dc_vram_arb.sv`): CPU side and GPU, read channel and write channel. Writes: a two-entry
  queue drives the external port from registers; a burst keeps the grant to its last beat, otherwise the two alternate.
  Reads: one outstanding; taken only when the write queue is empty and no write is taken in the same clock, and no write is
  presented while a read request waits, so the external slave sees the accesses in the arbiter's order. GPU reads exist on
  the port but `gpu_top` does not issue any yet (no object-list walker, no TSP front end).
* **External ports** (virtual pins in the fit): `ram_*`, `vram_*`, `ext_*` with `sh4_top`'s channel protocol, driven from
  registers or from one gate after a register; `sb_nrm_in`, `sb_ext_in`, `sb_err_in`, `nmi_in` (registered); `vid_*` from
  `gpu_top`; `ret_n`, `dbg_pc`, `sleeping` for a testbench (`OBS = 0` ties the first two off in the fit).
* **Not invented**: DMA (SH-4 DMAC channel 2 and Holly's PVR / G2 / Maple DMA), Maple, GD-ROM, AICA, the SH-4's on-chip
  TMU / SCIF / RTC / INTC registers / BSC. Their Holly addresses go to `ext_*`; their interrupts come in on `sb_*_in`.

## 4. Verification

* `tools/soc_smoke.sh` (`sim/soc/tb_soc.cpp`, `tests/soc/smoke.S`): the SH-4 boots from a boot-ROM model on `ext_*` (the
  stub turns the caches on), runs from main RAM at `0x8C010000` and
  * A: reads the PVR ID, writes and reads FB_W_SOF1 and a palette entry, writes and reads IML6NRM / IML4NRM, reads ISTEXT;
  * B: writes through the 32-bit view and reads through the 64-bit view and back (both banks), reads 8 words written in the
    64-bit view through the **cached** 32-bit view (one line fill = two 4-beat bursts), sends a store-queue burst to the
    texture path in the 64-bit view, then with LMMODE0 = 1 in the 32-bit view, and checks both;
  * C: sets the PVR up (frame-buffer format, stride, address, background, texture stride, palette format, the palette, a
    short frame from SPG_LOAD), copies the data the render reads (6.7) from main RAM into video memory, clears ISTNRM, unmasks render done (TSP) on level 6 and V-blank in on level 4, sets VBR and opens SR.IMASK,
    and sends the frame's interim command packets **through the store queues to `0x10000000`**; the interrupt handler reads
    INTEVT and ISTNRM, acknowledges, reads back and counts; the program waits for one render done and two V-blanks and
    checks that both INTEVT values (0x320, 0x360) were seen and that ISTNRM had bits 0-2 at render done;
  * D: reads part of the first tile back through both views into main RAM.

  The testbench builds the frame (random tiles of opaque and translucent triangles, a random frame-buffer format, dither,
  shading registers) with the GPU's C++ models (`sim/gpu/isp_model.h`, `tsp_model.h`), and checks the whole frame buffer
  in its video-memory model and the words the program read back. Random latency and ready on every external port.
  Result: **10 seeds x 20 tiles x both FIPR_SER builds: all pass**; 6-tile runs too.
* `tools/soc_check.sh`: the CPU's regression (`tools/regress.sh`, FIPR_SER = 0 and 1), the GPU's tests (`tb_isp`,
  `tb_tsp`, `tb_gpu`, 10 seeds each) and the smoke test, unchanged, on this tree. Result: see section 6.4.

## 5. Problems found in the blocks

### 5.1 CPU: a PREF right behind a PREF is lost (`rtl/sh4_mem.sv`)

`sq_st` leaves `SQ_IDLE` only on `pref_commit && w_sq` (line ~295); `w_full = ... | (sq_st != SQ_IDLE)` is a register and stops
instructions **at issue**, so a PREF already past issue when the first PREF commits (any PREF within about three
instructions of the previous one) commits while `sq_st` is `SQ_WAIT` and is silently dropped. Store-queue code on the
console issues PREFs back to back (alternating SQ0 / SQ1, as KallistiOS's `sq_cpy` and its direct-rendering helpers do), so
real software loses every second burst. Observed in the smoke test: with two back-to-back PREFs per 64-byte packet only the
SQ0 bursts reached the TA, the GPU never saw a complete command and no render-done came (`-DNO_SQ_WORKAROUND`
reproduces it). The same window also lets a store to the store queue **being transferred** reach `bq` while its burst is
read (lines ~164-165), which would corrupt the burst's data.

**Fixed** in the CPU's branch (main `7f5e31f`, merged here in `a0366ef`): a PREF to a store queue, or a store into the queue
being sent, that reaches MEM while a burst is pending is replayed like a cache miss; `tests/asm/sq2.S` covers it. The smoke
test now sends its packets with the real back-to-back sequence; `-DSQ_WORKAROUND` assembles the old work-around (an
uncached load before each PREF).

### 5.2 GPU: the interim command does not fit one store-queue burst

Interface, not a bug: `gpu_top`'s interim triangle is 6 beats, a store-queue burst 4. Handled in the glue (2.4) without a
GPU change. For the GPU's agent: the interim decoder could take its packet length from the op field (TRI = 2 bursts) as
the TA will from the PCW; then `ta_last` would not be needed for framing.

### 5.3 Notes

* `gpu_top`'s `irq_list_end[4:0]` order is assumed (2.3).
* The ID register value `0x17FD11DB` returned by `gpu_top` is not stated by any public non-emulator source we found.

## 6. Measured

Quartus Prime Standard 25.1, 5CEBA4F23C8, one clock at 100 MHz, balanced, seeds 1 and 2, every port a virtual pin
(`tools/soc_fits.sh`; snapshot of `rtl/`, `rtl/gpu`, `rtl/soc` = commit `357d863`). `dc_top` with `OBS = 0`, timed by
`quartus/soc.sdc`; the standalone CPU (`sh4_top`, `OBS = 0`, `quartus/top.sdc`) and GPU (`gpu_top`, `quartus/gpu.sdc`)
fitted from the **same snapshot**. Worst setup / hold: over the four corners (slow and fast models, 85 C and 0 C) and all
clocks. "Closes": no negative setup or hold slack anywhere. Everything in this section is **measured**.

### 6.1 Per seed

| Configuration | Seed | ALMs | Registers | DSP | M10K | Memory bits | LABs (of 1,848) | Worst setup (ns) | Worst hold (ns) | Fmax slow 85 C (MHz) | Closes |
|---|---|---|---|---|---|---|---|---|---|---|---|
| **dc_top, FIPR_SER = 1** | 1 | 9,643 | 10,531 | 27 | 79 | 566,918 | 1,322 | +0.241 | +0.078 | 102.47 | yes |
| **dc_top, FIPR_SER = 1** | 2 | 9,648 | 10,519 | 27 | 79 | 566,918 | 1,335 | +0.077 | +0.099 | 100.78 | yes |
| **dc_top, FIPR_SER = 0** | 1 | 10,633 | 11,337 | 31 | 82 | 567,059 | 1,436 | +0.294 | +0.025 | 103.03 | yes |
| **dc_top, FIPR_SER = 0** | 2 | 10,673 | 11,437 | 31 | 82 | 567,059 | 1,442 | +0.026 | +0.085 | 100.26 | yes |
| sh4_top, FIPR_SER = 1 | 1 | 5,534 | 4,380 | 4 | 26 | 209,188 | 744 | +0.369 | +0.059 | 105.61 | yes |
| sh4_top, FIPR_SER = 1 | 2 | 5,583 | 4,347 | 4 | 26 | 209,188 | 741 | +0.335 | +0.093 | 103.47 | yes |
| sh4_top, FIPR_SER = 0 | 1 | 6,515 | 5,261 | 8 | 28 | 209,296 | 872 | -0.300 | -0.097 | 97.46 | no |
| sh4_top, FIPR_SER = 0 | 2 | 6,530 | 5,272 | 8 | 28 | 209,296 | 869 | +0.201 | +0.005 | 103.25 | yes |
| gpu_top | 1 | 3,664 | 5,213 | 23 | 54 | 357,730 | 589 | +0.553 | +0.050 | 105.85 | yes |
| gpu_top | 2 | 3,666 | 5,185 | 23 | 54 | 357,730 | 558 | +0.223 | +0.108 | 103.00 | yes |

**Both configurations of `dc_top` close 100 MHz on both seeds.** (The standalone `sh4_top` with the parallel dot unit
fails on seed 1: -0.30 ns setup on one internal endpoint (seed-to-seed variation; seed 2 has +0.20) and -0.097 ns hold at
its bus outputs, which top.sdc analyses for hold against the virtual clock; inside `dc_top` those ports are internal.)

### 6.2 Inside dc_top (the fitter's split, ALMs of each subtree / registers / M10K / DSP)

| Entity | FIPR_SER = 1, s1 | FIPR_SER = 1, s2 | FIPR_SER = 0, s1 | FIPR_SER = 0, s2 |
|---|---|---|---|---|
| `sh4_top` (CPU) | 5,280 / 4,342 / 25 / 4 | 5,291 / 4,351 / 25 / 4 | 6,260 / 5,212 / 27 / 8 | 6,301 / 5,310 / 27 / 8 |
| -- `sh4_core` | 4,867 | 4,876 | 5,853 | 5,881 |
| ---- `sh4_fpu` | 1,895 / 1,461 / 0 / 1 | 1,890 / 1,476 / 0 / 1 | 2,878 / 2,378 / 2 / 5 | 2,892 / 2,432 / 2 / 5 |
| -- `sh4_dcache` | 312 / 463 / 17 / 0 | 310 / 477 / 17 / 0 | 308 / 454 / 17 / 0 | 321 / 453 / 17 / 0 |
| -- `sh4_icache` | 90 / 123 / 8 / 0 | 94 / 124 / 8 / 0 | 88 / 118 / 8 / 0 | 88 / 124 / 8 / 0 |
| `gpu_top` (GPU) | 3,396 / 5,156 / 54 / 23 | 3,390 / 5,144 / 54 / 23 | 3,409 / 5,097 / 55 / 23 | 3,396 / 5,106 / 55 / 23 |
| -- `isp_tile` | 2,372 / 3,066 / 29 / 2 | 2,372 / 3,059 / 29 / 2 | 2,399 / 3,030 / 29 / 2 | 2,377 / 3,035 / 29 / 2 |
| -- `tsp_shade` | 494 / 685 / 14 / 20 | 494 / 687 / 14 / 20 | 497 / 667 / 15 / 20 | 498 / 671 / 15 / 20 |
| glue: `dc_top`'s own logic | 629 | 628 | 627 | 634 |
| glue: `dc_vram_arb` | 153 / 288 | 151 / 286 | 154 / 286 | 157 / 287 |
| glue: `dc_sb` | 185 / 312 | 187 / 308 | 183 / 309 | 186 / 300 |
| **glue, total** | **967** | **966** | **964** | **977** |

(`sh4_core` includes `sh4_fpu`; the rest of the core is the integer pipeline, decoder, register file, multiplier. The
glue's own logic is mostly the 2-entry write queue of ~110-bit beats, the read engine's 64-bit return path with five
sources, the 32-bit-view converter and the output registers.)

### 6.3 Combined against the sum of the parts (means of the two seeds)

| | ALMs | Registers | DSP | M10K | LABs |
|---|---|---|---|---|---|
| dc_top, FIPR_SER = 1 | 9,646 | 10,525 | 27 | 79 | 1,328 |
| sh4_top (FIPR_SER = 1) + gpu_top, standalone | 9,224 | 9,562 | 27 | 80 | 1,316 |
| **difference** | **+422 (+4.6 %)** | +963 | 0 | -1 | +12 |
| dc_top, FIPR_SER = 0 | 10,653 | 11,387 | 31 | 82 | 1,439 |
| sh4_top (FIPR_SER = 0) + gpu_top, standalone | 10,188 | 10,466 | 31 | 82 | 1,444 |
| **difference** | **+466 (+4.6 %)** | +921 | 0 | 0 | -5 |

The glue costs about 970 ALMs; the two blocks come out about 270 ALMs smaller each inside `dc_top` than alone (logic
behind ports that are constant or unused in the combination is removed: `gpu_top`'s video-memory read channel, which is
tied off until the TSP front end exists, `sh4_top`'s parts that drove its ports, and the fitter's port-related
duplication). Against the device: 52-58 % of the ALMs, 41-47 % of the DSP blocks, 26-27 % of the M10K, **72-78 % of the
LABs**. The LAB figure is high for the ALM figure because the fitter spreads logic thinly when the device is roomy (about
7.3 ALMs per LAB used, of 10); it packs harder as the design grows, so the LAB count is not yet a limit, but it is the
number to watch (MIRLO64 failed near 1,850 LABs on this device).

### 6.4 Timing: where the critical paths are (`tools/soc_paths.sh`, slow 85 C and 0 C, worst path per endpoint, 300 endpoints)

| Fit | Worst | Where | Paths through the glue or across blocks |
|---|---|---|---|
| dc_top FIPR_SER = 0, s2 | +0.026 (85 C), +0.065 (0 C) | **inside the CPU**: `sh4_core` `ib0.pa[2]` -> `ib0.u.imm[4]`, `ib0.u.imm[6]`, `rr_id_tgt[15]` (issue register to the immediate / branch-target operand arrangement) | none among the worst 300 at 0 C; at 85 C the first is `wq_r` -> `dc_sb` (ISTERR, masks) at +0.98 |
| dc_top FIPR_SER = 1, s2 | +0.077 (85 C), +0.164 (0 C) | **inside the GPU**: `isp_tile` `s1_in` (the shift-register RAM Quartus made of the stage-1 delay line) -> the candidate / tag RAMs `bank[1..2]` | one: `wq_r` -> `gpu_top` `r_tctl` (a register write) at +1.35 |

267-271 of the worst 300 endpoints are inside the CPU, 28-32 inside the GPU; none crosses between the CPU and the GPU
through the glue with less than about 1 ns of slack. Nothing in the glue needed fixing. For the owners (not changed here):
CPU, the path from `ib0.pa` into the immediate and `rr_id_tgt` is the one with the least margin in the combined design
(+0.03 ns); GPU, the `altshift_taps` RAM inferred for the ISP's stage-1 input delay line feeds the buffer RAMs' address /
write registers directly (+0.08 ns); keeping that delay line in flops (`ramstyle "logic"` or a register between the taps
RAM and the buffer port) would give that path a full stage. Hold: worst +0.025 ns (internal; port hold is not analysed, as
in gpu.sdc).

### 6.5 Functional checks on this tree

`tools/soc_check.sh full`: CPU regression FIPR_SER = 0 **PASS**, FIPR_SER = 1 **PASS**; GPU tests (tb_isp L = 4 with
autosort, tb_tsp, tb_gpu; 10 seeds each) **PASS**; dc_top smoke test (10 seeds x 20 tiles x both builds) **PASS**.

### 6.6 Re-fit with the final CPU (main `97c16e9`, merge `a0366ef`; GPU unchanged)

| Config | seed | ALMs | DSP | M10K | worst setup | worst hold | closes |
|---|---|---|---|---|---|---|---|
| dc_top FIPR_SER=1 | 1 | 9,667 | 27 | 79 | +0.041 | +0.065 | yes |
| dc_top FIPR_SER=1 | 2 | 9,686 | 27 | 79 | +0.325 | +0.101 | yes |
| dc_top FIPR_SER=0 | 1 | 10,629 | 31 | 82 | -0.015 | +0.079 | no |
| dc_top FIPR_SER=0 | 2 | 10,631 | 31 | 82 | -0.119 | +0.093 | no |

The failing paths of FIPR_SER=0 are inside the CPU's issue stage (slow 85 C): `ib0.pa[2] -> rr_id_tgt[26]` (-0.119, seed 2) and
`dq_ir[14] -> sh4_regfile g_rd[0] rdaddr_reg[2]` (-0.015, seed 1); the same CPU closes on 3/3 seeds standalone (+0.2 to +0.6).
The tightest path of FIPR_SER=1 is the GPU's (`isp_tile` `s1_in` delay line, inferred as a RAM, to the tag RAMs' ports,
+0.041). `tools/soc_check.sh full` passes on this tree with the work-around of 5.1 removed.

### 6.7 With the GPU's checkpoint `231ec50` (real TSP: texel cache, front end, object-list walker) and CPU `96ce1c8`

Merged: `231ec50` (branch `gpu`) and main `96ce1c8` (the R0 port's bypass selects prepared a clock early, the ISS redirect
target taken from `e.va`, `w_full` from two registered flags; no cycle-count change in `tools/bench.sh`). `gpu_top`'s ports
did not change, so dc_top did not either. The smoke test did (section 4): the interim shading registers are gone, the tag is
the address of a TSP record, and the render reads video memory, so the SH-4 program now copies the TSP records, an 8 KiB
texture block, the palette (1024 entries, register port) and, on odd seeds, the walker's ISP records, object lists and region
array from main RAM into video memory, and starts the render either with interim packets through the store queues (even
seeds) or with REGION_BASE / FPU_PARAM_CFG / STARTRENDER (odd seeds). The testbench predicts the whole of video memory with
`sim/gpu/front_model.h` + `tsp_model.h`. `tools/soc_check.sh` now also runs tb_tex, tb_tcache, tb_front and tb_gpu with
`+walker=1`. Result: full check **PASS**.

All measured (Quartus 25.1, balanced, 5CEBA4F23C8; setup and hold are the worst over the four corners):

| Design | seed | ALMs | LABs | DSP | M10K | worst setup | worst hold | closes |
|---|---|---|---|---|---|---|---|---|
| dc_top FIPR_SER=1, `ce27044` | 1 | 13,097 | 1,678 | 48 | 145 | -0.048 | +0.086 | no |
| dc_top FIPR_SER=1, `ce27044` | 2 | 13,092 | 1,672 | 48 | 145 | +0.210 | +0.086 | yes |
| dc_top FIPR_SER=0, `ce27044` | 1 | 14,056 | 1,714 | 52 | 147 | -0.081 | +0.083 | no |
| dc_top FIPR_SER=0, `ce27044` | 2 | 14,085 | 1,721 | 52 | 147 | -0.284 | +0.063 | no |
| dc_top FIPR_SER=1, + arbiter read grant (below) | 1 | 13,105 | 1,665 | 48 | 145 | -0.051 | +0.090 | no |
| dc_top FIPR_SER=1, + arbiter read grant | 2 | 13,140 | 1,676 | 48 | 145 | -0.284 | +0.087 | no |
| dc_top FIPR_SER=0, + arbiter read grant | 1 | 14,082 | 1,715 | 52 | 147 | -0.323 | +0.068 | no |
| dc_top FIPR_SER=0, + arbiter read grant | 2 | 14,119 | 1,711 | 52 | 147 | -0.419 | +0.057 | no |
| sh4_top FIPR_SER=1 alone | 1 / 2 | 5,520 / 5,513 | 743 / 742 | 4 | 26 | +0.134 / -0.058 | +0.098 / +0.083 | yes / no |
| sh4_top FIPR_SER=0 alone | 1 / 2 | 6,531 / 6,524 | 871 / 865 | 8 | 28 | +0.588 / +0.367 | -0.026 / +0.010 | no / yes |
| gpu_top alone | 1 / 2 | 7,261 / 7,248 | 1,070 / 1,071 | 44 | 120 | +0.134 / +0.394 | +0.034 / +0.016 | yes / yes |

The device has 18,480 ALMs and 1,848 LABs: the design uses 71 % / 76 % of the ALMs but **91 % / 93 % of the LABs**.
Combined against the parts: +324 ALMs (FIPR_SER=1) and +288 (FIPR_SER=0); most of it is the glue.

Inside dc_top (`ce27044`, ALMs of the subtree, the two seeds): sh4_top 5,233-5,241 (FIPR_SER=1) / 6,224-6,234 (FIPR_SER=0);
gpu_top 6,808-6,837 (isp_tile 2,469-2,496, tsp_shade 524); dc_vram_arb 190-194; dc_sb 133-137; dc_top's own logic 690-706
(of which about 348 are not logic: the fitter charges the 693 virtual pins of this pin-less fit to the top entity).

Critical paths (`tools/soc_paths.sh`, 300 endpoints, slow 85 C and 0 C):

* `ce27044`: one path from the glue into the GPU failed: dc_top's write-queue count `wq_n` -> `c_wr_req` -> the arbiter's
  write accept -> its read grant -> `tsp_tcache` `fs.F_MREQ` (-0.284 at 85 C, FIPR_SER=0 seed 2). The arbiter refused a read
  in a clock in which it accepted a write. It no longer does (`dc_vram_arb`: the read grant comes from registers only; a
  write accepted in the same clock is queued behind the read, which is the order the masters asked in). After that **no
  path through the glue or between the blocks is among the 300 worst with negative slack in any of the four fits**.
* Every failing path of the four fits after that change is inside gpu_top:
  `tsp_front` `cp[..]` -> `tsp_tcache` `u_fp` RAM data input (-0.323, -0.284, -0.051 at 0 C),
  `tsp_texel` `usz1` / `vq1` -> `g2[..]` (-0.419 at 0 C, -0.194 at 85 C),
  `isp_tile` `s4_zb[..]` -> tag / candidate RAM write enables (-0.380 at 85 C; -0.269 before),
  `tsp_front` `lvl9` -> `tsp_shade` `wb_v1` delay line (-0.013 before). They close in gpu_top alone (+0.134 / +0.394) and
  lose 0.4-0.8 ns in the fuller device. For the GPU's owner; not touched here.
* The CPU's worst path in each fit after the change: `e.sa2 -> m.rsel` +0.027, `dq_ir -> qc` +0.181 (FIPR_SER=0);
  `e.sbl -> m.t_val` +0.239, `dstep -> ib0.pa` +0.106 (FIPR_SER=1). In the `ce27044` fits it was -0.058
  (`w_p1.data -> m.t_val`, 7 levels, 2.0 ns of its first net is routing), -0.012 (`ib0.pa -> e.va`), -0.001 (icache tag RAM
  -> `qt`) and +0.036. So the CPU is within +-0.1 ns of zero in this design, seed dependent, where it had +0.1 to +0.4 with
  the partial GPU (section 6.8); the issue-stage paths that failed in 6.6 (`ib0.pa -> rr_id_tgt`, `dq_ir -> regfile`) are no
  longer the worst, and `sq_st -> w_full -> stall` is gone.

### 6.8 CPU margin and glue area with the partial GPU (before 6.7; GPU `a37a01b`)

| dc_top | seed | ALMs | LABs | worst setup | worst hold | worst path |
|---|---|---|---|---|---|---|
| FIPR_SER=0, CPU `24d4143` | 1 | 10,647 | 1,450 | -0.121 | +0.093 | GPU: `isp_tile` `s4_z` -> tag RAM (CPU worst +0.105) |
| FIPR_SER=0, CPU `24d4143` | 2 | 10,635 | 1,424 | +0.209 | +0.070 | CPU worst +0.396 |
| FIPR_SER=1, CPU `24d4143` | 1 | 9,641 | 1,330 | -0.064 | +0.096 | CPU: dcache `sq_st -> w_full -> stall -> qc` (fixed in `96ce1c8`) |
| FIPR_SER=1, CPU `24d4143` | 2 | 9,630 | 1,333 | +0.138 | +0.097 | CPU: FMA `eff4 -> lz6` |
| FIPR_SER=0, + glue `46556da` | 1 / 2 | 10,648 / 10,628 | 1,445 / 1,434 | +0.392 / -0.223 | +0.068 / +0.095 | seed 2: GPU `s1_in` delay line |
| FIPR_SER=1, + glue `46556da` | 1 / 2 | 9,664 / 9,647 | 1,330 / 1,342 | +0.433 / -0.102 | +0.112 / +0.104 | seed 2: CPU `e.pw1 -> dq_pc` |

Glue (`46556da`: both write queues as a head register plus one waiting entry, the read values put together in the return
register, dc_sb's read value combinational):

| Block | ALMs before | ALMs after | ALUTs before -> after | registers before -> after |
|---|---|---|---|---|
| dc_top own | 632 | 689-697 | 527 -> 491 | 432 -> 332-348 |
| dc_sb | 189 | 139-142 | 278 -> 197 | 307 -> 262 |
| dc_vram_arb | 150 | 155-158 | 243 -> 150 | 286 -> 285 |
| total | 971 | about 988 | 1,048 -> 838 | 1,025 -> about 885 |

210 ALUTs and about 140 registers fewer, but the fitter's "ALMs needed" did not move (probably because the fitter does not
pack registers and ALUTs tightly while the device has room; not verified), and neither did the design's total. About 348 of dc_top's own ALMs are the virtual pins
(above), so the glue's logic is about 620-640 ALMs; the 600 target for the table's figure is not reachable while the top
level has virtual pins. With the new GPU the arbiter is 189-196 (the GPU now also reads).

## 7. Headroom for the rest of the console

Measured floor: 9,646 ALMs (FIPR_SER = 1) / 10,653 (FIPR_SER = 0), 27 / 31 DSP, 79 / 82 M10K. Practical ceiling about
18,000 ALMs (MIRLO64's experience on this device), so **8,350 / 7,350 ALMs remain** for everything else. What still has to
go in (**estimates**, not measurements):

| Still to build | ALMs | DSP | M10K | Basis |
|---|---|---|---|---|
| Rest of the GPU: TA, TSP front end (texturing), object-list walker, frame-buffer read-out, ISP additions, YUV | 3,800-6,200 | 11-17 | 35-55 | docs/gpu-area.md (kept from round 1; the ISP came out at twice its first estimate, so probably optimistic) |
| AICA (ARM7, 64 channels, DSP), Holly's system side (DMA, Maple, G1/G2, GD-ROM interface), memory controllers (SDRAM / PSRAM), APF bridge, video output | 6,100-8,100 | ~6-10 | ~20-40 | the figure used in docs/gpu-area.md; the ~970 ALMs of glue measured here are a part of "Holly's system side" already counted |
| SH-4 on-chip peripherals the CPU does not have (TMU, DMAC channel 2 for the TA, SCIF, INTC priority registers) | 300-600 | 0 | 0 | estimate |
| **Total still to build** | **10,200-14,900** | ~17-27 | ~55-95 | |

So: FIPR_SER = 1: 9,646 + 10,200-14,900 = **19,850-24,550 ALMs, 1,850-6,550 over the ceiling**; FIPR_SER = 0: **20,850-25,550,
2,850-7,550 over**. DSP (about 44-58 of 66) and M10K (about 135-180 of 308) fit; **ALMs are the limit**, and LABs will be
watched alongside them. FIPR_SER = 1 is worth its 1,000 ALMs here. To make it fit, the cuts already identified are the
GPU's (docs/gpu.md 8.3, docs/gpu-area.md: L = 2 in the ISP about -900, the ISP's key compares about -150) and the CPU's
(docs/area.md), plus whatever the AICA and the memory controllers can share; the glue itself could lose perhaps 100-200
ALMs (one return register instead of two, fewer error-mask bits) but is not where the gap is.

## 8. Re-running

```
tools/soc_check.sh            # CPU regression (both FIPR_SER), GPU tests, dc_top smoke test; 'quick' for fewer seeds
tools/soc_smoke.sh "1 2 3"    # only the smoke test (SOCARGS="+tiles=20 +lat=12" for bigger frames)
tools/soc_fits.sh "1 2" 4     # snapshot rtl/, rtl/gpu, rtl/soc; dc_top FIPR_SER=1/0, sh4_top FIPR_SER=1/0, gpu_top; table
python3 tools/soc_table.py    # the table and the per-entity split again ($FITROOT)
```

After merging newer `main` / `gpu` commits: run the three commands; nothing in `rtl/soc` depends on the internals of the
blocks, only on `sh4_top`'s and `gpu_top`'s ports (docs/cpu.md 3.6, docs/gpu.md 11).
