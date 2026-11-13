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
                 |                                     +--> (address, view) ---------> dc_vram_arb --+   |
                 |  gpu_top (u_gpu) --vm_wr/vm_rd (address, view) -------------------> dc_vram_arb --+-->| vram_* -> video-memory controller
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
| `0x05000000-0x057FFFFF` (mirror `0x07000000`) | video memory, 32-bit view | the same port, `v32` set (2.2) |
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

8 MiB in two 4 MiB banks. In the 32-bit view (`0x05000000`) the banks follow each other; in the 64-bit view
(`0x04000000`) they alternate by 32-bit word. Byte offset `A` of the 32-bit view is byte `{A[21:2], A[22], A[1:0]}` of
the 64-bit view ([WIKI] "Example Address Mapping": 64-bit `0x04000004` = 32-bit `0x05400000`, 64-bit `0x04000008` =
32-bit `0x05000004`; [MC] pvr.html).

Both views are used by the CPU and by the GPU: software writes textures through the 64-bit view (or the texture path),
and the tile accelerator's output, the region array and the frame buffers through the 32-bit view (docs/gpu.md 6; until
2026-11-10 `gpu_top` addressed all of it linearly in the 64-bit view, which no real program's data would have matched).
So nothing in `dc_top` converts an address. Every request of the video-memory port carries its view (`vram_rd_v32`,
`vram_wr_v32`): the address is the byte offset in that view, and a beat is the 8 bytes that follow each other in that
view. A beat of the 64-bit view is one word of each bank at the same offset; a beat of the 32-bit view is two
consecutive words of one bank. A burst is four such beats (a cache line or a store queue, 32 bytes of the view).

The permutation is the memory controller's. With one bank in each of the Pocket's two cellular-RAM chips, a beat of the
64-bit view reads or writes both chips at once at the same address, and a beat of the 32-bit view is two words of one
chip; with the memory in SDRAM it is one address multiplexer. The CPU's view is bit 24 of the address (area 1) or the
SB_LMMODE bit of the texture path (area 4), the GPU's comes from `gpu_top` (`vm_rd_v32`, `vm_wr_v32`).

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
until the TA exists). The YUV converter's last macroblock (`irq_yuv`, docs/gpu.md 5h) -> 6. The other bits (DMA ends
11-20) come from `sb_nrm_in` (pulses from the blocks not built).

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

Since 2026-11-10 the tile accelerator exists and **`TA_INTERIM` = 0 is the default**: a store-queue burst to
`0x10000000` is four beats of TA parameters (32 bytes: one 32-byte parameter, or half a 64-byte one). The interim
framing above is still built with `TA_INTERIM = 1` and the smoke test covers both (below).

A burst to `0x10800000` is four beats for the **YUV converter** (`gpu_yuv`, docs/gpu.md 5h): a macroblock of YUV420 is
twelve bursts (384 bytes). The converter holds a beat of Y on the port while it writes its two words of texture, and
all of them while the tile accelerator is busy: the store queue's burst waits as it does on the polygon area.

### 2.5 The sound block (`aica_top`, docs/aica.md 8)

Since 2026-11-12 `dc_top` holds the sound block. From the main CPU's bus (area 0; [KOS] `dc/sound/aica_comm.h`,
`dc/g2bus.h`, [MC] <http://mc.pp.se/dc/sound.html>):

| Addresses | What | `aica_top`'s select |
|---|---|---|
| `0x00700000-0x00707FFF` | AICA registers (16 bits in 32-bit words) | 0 |
| `0x00710000-0x0071000B` | real-time clock | 1 |
| `0x00800000-0x009FFFFF` | sound RAM, 2 MiB (decoded through `0x00FFFFFF`) | 2 |

* One 32-bit access at a time. A write is the half of the queue's head that has byte enables (as the PVR's registers),
  with those byte enables. A read is the word the address names: `sh4_top` now gives bit 2 of a single read's address
  (`rd_addr[2]`; it was 0), because reading the other word too is not harmless here (reading `0x2810` clears a flag).
  The word is returned in both halves of the beat.
* The answer is used a clock after `aica_top` gives it, so that the sound RAM's answer does not reach the write queue
  in the same clock.
* The block's line to the main CPU is bit 1 of SB_ISTEXT (OR-ed with `sb_ext_in`).
* New ports: `snd_*` (the sound RAM, 16-bit words, one access at a time: the memory controller's side), `cd_l/cd_r`,
  `rtc_set/rtc_val`, `aud_valid/aud_l/aud_r` (44.1 kHz; the resampling to the Pocket's 48 kHz is outside).
* Limits: a burst read (through the cache) returns the first word in every beat, and a write with bytes in both halves
  (a store-queue burst, a 64-bit store) writes only the high half: the sound block has to be reached through P2 with
  accesses of 32 bits or less, as the console's software does. The G2 bus's own timing (the real console's accesses
  are slower than these) and its DMA are not built. The sound RAM has to answer the DSP within 12 clocks
  (docs/aica.md 8.3): the memory controller's requirement, not checked here.

## 3. The glue

* **Reset**: `rst_n` synchronised (two flops); the CPU gets the synchronised `rst_n`, the GPU, the arbiter and the system
  block an active-high copy.
* **Write queue** (2 entries, ~110 bits each): CPU write beats, decoded at entry (target, TA area, TA packet end).
  `wr_ready` = not full (a register), one beat a clock. The head is dispatched to its target: main RAM, ext, the GPU's
  register port, `dc_sb`, the TA port, the video-memory arbiter (with the view of the access; the view of the texture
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
  presented while a read request waits, so the external slave sees the accesses in the arbiter's order. The view of a
  request (2.2) goes through with its address.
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
    64-bit view through the **cached** 32-bit view (one line fill = one 4-beat burst of that view), sends a store-queue burst to the
    texture path in the 64-bit view, then with LMMODE0 = 1 in the 32-bit view, and checks both;
  * C: sets the PVR up (frame-buffer format, stride, address, background, texture stride, palette format, the palette, a
    short frame from SPG_LOAD), copies the data the render reads (6.7) from main RAM into video memory, clears ISTNRM, unmasks render done (TSP) on level 6 and V-blank in on level 4, sets VBR and opens SR.IMASK,
    and sends the frame's interim command packets **through the store queues to `0x10000000`**; the interrupt handler reads
    INTEVT and ISTNRM, acknowledges, reads back and counts; the program waits for one render done and two V-blanks and
    checks that both INTEVT values (0x320, 0x360) were seen and that ISTNRM had bits 0-2 at render done;
  * D: reads part of the first tile back through both views into main RAM.

  The video-memory model is an array by the address in the 32-bit view, each request served in the view it carries; the
  scene keeps the layout software keeps (the 32-bit view's users low in each bank, textures from `0x500000` of the 64-bit
  view; the tile accelerator's output in bank 1, the frame buffer in bank 0 or, one seed in four without the tile
  accelerator, a render to a texture in the 64-bit view). `tools/soc_mutate.sh` (`tools/soc_mutations.txt`) injects
  wrong views on each side of the glue and the arbiter and checks that this test notices.

  The testbench builds the frame (random tiles of opaque and translucent triangles, a random frame-buffer format, dither,
  shading registers) with the GPU's C++ models (`sim/gpu/isp_model.h`, `tsp_model.h`), and checks the whole frame buffer
  in its video-memory model and the words the program read back. Random latency and ready on every external port.
  Result: **10 seeds x 20 tiles x both FIPR_SER builds: all pass**; 6-tile runs too.
  Since 2026-11-10 (soc `f2b2e1e`) the same program also
  * sends the frame **as TA parameters** on even seeds (`TA_INTERIM = 0`: global parameters, vertex strips and end of
    list through the store queues to `0x10000000`, TA_LIST_INIT and STARTRENDER by register, the list-end interrupt
    counted in the handler); odd seeds build `TA_INTERIM = 1` and send the interim commands as before;
  * writes FB_X_CLIP / FB_Y_CLIP (one frame in three with a random clip rectangle; the testbench expects the pixels
    outside it untouched) and uses every FB_W_CTRL format 0 to 6 (4: packed 888, three bytes a pixel; 5: 0888 with the
    K value as the top byte; 6: 8888);
  * turns the frame-buffer read-out on during the render (SPG_HBLANK / VBLANK, VO_STARTX / Y, FB_R_SOF1 at a block the
    program wrote, FB_R_SIZE, FB_R_CTRL): the testbench counts the non-black pixels on `vid_rgb` (at least 500) and
    fails on a FIFO underflow in the read-out. The read-out's pixel values are **not** compared here (they are in
    `tb_video`).
  Since the YUV converter (6.18) the program also, before the render (step B2), writes TA_YUV_TEX_BASE and
  TA_YUV_TEX_CTRL, sends one or two macroblocks from main RAM **through the store queues to `0x10800000`**, polls
  ISTNRM bit 6, acknowledges it and checks TA_YUV_TEX_CNT. The texture is at a random address among the scene's
  textures; the testbench computes it from the macroblocks on its own, clears it in the memory the run starts from and
  finds it (or not) in the compare of all of video memory at the end. Seeds 1 to 7 have the four layouts (one or two
  macroblocks; one texture, or a texture a macroblock) with the walker and with the tile accelerator.
  Since 2026-11-10 the scene also has a **punch-through list and modifier volumes** (docs/gpu.md 5.6, 5.7). With the
  walker: six-word region entries one seed in two, with a punch-through list of up to six large triangles a tile, and
  up to three volumes a tile (faces, the last one's instruction, void entries). With the tile accelerator: the stream
  has list 4 and, five times in six, list 1 (volumes of one to four faces, the last face under its own global
  parameters), in any order among the others, and the region array points at every list the accelerator wrote. The
  polygons' shadow flag is random, the program writes FPU_SHAD_SCALE, and PT_ALPHA_REF (which it wrote before, with
  nothing to use it) now decides pixels. Half the opaque triangles are large, for the volumes to have pixels to shade.
  **48 seeds x 8 tiles (FIPR_SER = 1): all pass**; 430 volumes, 7,783 pixels inside one, 3,151 of them drawn darker
  (the shadow on, the polygon's flag set, a scale other than 1) in 27 of the runs; 201 punch-through passes in 37 of
  the runs, 34,769 pixels through the alpha test, 6,052 failed. Four mutations added to `tools/soc_mutations.txt` (in
  the GPU's files: the punch-through pointer never followed, the alpha test off, the volume list never walked, the
  shadow register not written): all caught on seed 1; before the large opaque triangles the two about volumes were
  not (too few pixels in shadow in seeds 1 to 8). Not in this test: pre-sorted lists, the region entries' flags, a
  second render (`tb_gpu` has them).
  On this tree `tools/soc_check.sh full` passes (with `tb_gpu`'s second render in the walker's runs, and the smoke
  test at 20 tiles on seeds 1 to 10 with both FIPR_SER builds) and `tools/soc_mutate.sh` catches 19 of 19. No RTL
  changed: no new fit.
* `tools/soc_check.sh [quick|full]`: the CPU's regression (`tools/regress.sh`, FIPR_SER = 0 and 1), the GPU's tests
  (`tb_isp`, `tb_tsp`, `tb_tex`, `tb_tcache`, `tb_front`, `tb_ta`, `tb_gpu` with the interim commands, with the walker and
  with the tile accelerator, 10 seeds each; `tb_video`, 2 seeds for each sync polarity build) and the smoke test.
  `full` adds the texel cache's contract check (`sim/gpu/tcache_sets.cpp`: every texture layout, size and base address,
  exhaustive) and **`tb_gpu` over seeds 1 to 240 in each of its three modes** (720 runs, each under a 300 s limit: a
  render that never ends is a failure). 240 is the number that showed the texel cache's hang of 2026-11-10 (2 of 240
  seeds in TA mode, docs/gpu.md 5c); the contract check is what proves that class of hang gone, the sweep is the net
  for others. A full run took 11 minutes on this machine (measured twice, eight sweep runs at a time).

Since 2026-11-12 the smoke test has a part E for the sound block (2.5): words, a half and a byte written to the
sound RAM and read back; a channel register, a fixed register and the real-time clock read; five words of ARM code
loaded at 0, the sound CPU let go and its mark read at `0x200`; the sample interrupt enabled for the main CPU, bit 1 of
SB_ISTEXT up and, disabled, down. The testbench's sound RAM answers in 0 to 3 clocks and checks that an access shown
stays until its answer, the words left in it, and one sample every 100 MHz / 44.1 kHz clocks. The sound itself is
checked in `sim/aica` (docs/aica.md 8.4), not here. Ten mutations of this glue (`tools/soc_mutations.txt`, the last
ten).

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

### 6.9 2026-11-10: GPU timing and area work (`gpu-opt`), then with the tile accelerator

**Latest closing combination: soc `106722b` = main `41e4c49` + gpu-opt `258e9b2`** (gpu-opt holds gpu `16794e5`: the tile
accelerator in `gpu_top`). dc_top FIPR_SER = 1, TA_INTERIM = 0, closes 100 MHz on seeds 1 and 2; `tools/soc_check.sh full`
passes on that tree. FIPR_SER = 0 closes on seed 1 only (the failing path of seed 2 is in the CPU).

All rows measured (balanced, `NO_PARTS=1 tools/soc_fits.sh "1 2" 4`; setup and hold are the worst of the four corners;
"GPU worst" is the smallest setup slack of a path ending in `gpu_top`, from `tools/soc_paths.sh`, slow corners).
Device: 18,480 ALMs, 1,848 LABs, 66 DSP, 308 M10K.

Without the tile accelerator (the GPU this work started from, a49a61d):

| Tree | Config | Seed | ALMs | LABs | DSP | M10K | Setup | Hold | GPU worst | The worst path |
|---|---|---|---|---|---|---|---|---|---|---|
| before (soc c015c58) | FIPR_SER=1 | 1 | 13,105 | ~1,670 | 48 | 145 | -0.051 | +0.090 | | |
| before | FIPR_SER=0 | 1 / 2 | 14,082-14,119 | | 52 | | -0.323 / -0.419 | | | |
| soc 61a30de (gpu-opt 8876d30) | FIPR_SER=1 | 1 | 12,727 | 1,640 | 48 | 154 | +0.142 | +0.055 | +0.296 | CPU `dq_ir -> ib0.pw0` |
| | FIPR_SER=1 | 2 | 12,749 | 1,638 | 48 | 154 | +0.247 | +0.098 | +0.631 | CPU icache tags `-> qc` |
| | FIPR_SER=0 | 1 | 13,689 | 1,691 | 52 | 156 | -0.002 | +0.065 | +0.320 | CPU `dq_ir -> ib0.pw0` |
| | FIPR_SER=0 | 2 | 13,678 | 1,695 | 52 | 156 | -0.335 | +0.074 | -0.335 | GPU `tsp_tcache fkc -> busy` (fixed next) |
| soc e342c14 (gpu-opt 84e01f5) | FIPR_SER=1 | 1 | 12,655 | 1,636 | 48 | 154 | +0.319 | +0.116 | +0.352 | CPU `dq_ir -> ib0.pw0` |
| | FIPR_SER=1 | 2 | 12,652 | 1,625 | 48 | 154 | **-0.094** | +0.072 | +0.843 | CPU `dq_ir -> ib0.pw0` |
| | FIPR_SER=0 | 1 | 13,570 | 1,685 | 52 | 156 | +0.051 | +0.034 | +0.307 | CPU `dq_ir -> ib0.pw0` |
| | FIPR_SER=0 | 2 | 13,544 | 1,691 | 52 | 156 | +0.033 | +0.091 | +0.033 | GPU texture cache tag `-> rd` |

With the tile accelerator (TA_INTERIM = 0):

| Tree | Config | Seed | ALMs | LABs | DSP | M10K | Setup | Hold | GPU worst | The worst path |
|---|---|---|---|---|---|---|---|---|---|---|
| soc 177701d (gpu-opt 14cc491) | FIPR_SER=1 | 1 | 14,389 | 1,728 | 50 | 163 | -0.254 | +0.097 | +0.118 | CPU `e.v -> qc`, `dq_ir -> ib0.pw0` |
| | FIPR_SER=1 | 2 | 14,387 | 1,727 | 50 | 163 | +0.092 | +0.109 | +0.092 | CPU icache tags `-> qt`; GPU `lq7 -> half8` |
| | FIPR_SER=0 | 1 | 15,372 | 1,740 | 54 | 165 | +0.197 | +0.041 | +0.197 | GPU `lq7 -> half8` |
| | FIPR_SER=0 | 2 | 15,388 | 1,740 | 54 | 165 | -0.081 | +0.123 | +0.023 | CPU `rp_v -> dq_ir` |
| **soc 106722b (gpu-opt 258e9b2)** | FIPR_SER=1 | 1 | 14,390 | 1,716 | 50 | 163 | **+0.258** | +0.037 | +0.713 | CPU `w_p1.data -> m.t_val` |
| | FIPR_SER=1 | 2 | 14,408 | 1,710 | 50 | 163 | **+0.162** | +0.079 | +0.162 | GPU `isp_tile issuing -> m0_a1` |
| | FIPR_SER=0 | 1 | 15,353 | 1,741 | 54 | 165 | +0.250 | +0.072 | +0.250 | GPU texture cache code-book tag `-> rd` |
| | FIPR_SER=0 | 2 | 15,369 | 1,739 | 54 | 165 | -0.225 | +0.024 | +0.278 | CPU `e.vr -> m.creg` |

What this says:

- The GPU's own paths no longer fail in any of the fits of the last two trees. With the tile accelerator the device is
  at 78 % of its ALMs and 93 % of its LABs, and the GPU's worst path is +0.16 to +0.71 ns in FIPR_SER = 1: the goal of
  +0.3 ns on both seeds is met on seed 1 only (seed 2: `isp_tile issuing -> m0_a1`, the setup products' operand select).
- The path that decides whether a seed closes is now in the CPU, and it moves by about 0.4 ns between seeds and trees
  with no change in the CPU: `dq_ir -> ib0.pw0` (decode of the instruction register into the register file's write
  port), `e.v / icache tags -> qc, qt`, `e.va / e.sal / w_p1.data -> m.t_val, m_p0.data`, `e.vr -> m.creg`,
  `rp_v -> dq_ir`, and in FIPR_SER = 0 `ib0.pr -> e.sbl` and the FMA's `eff4 -> lz6` (seen in earlier trees). Soc
  e342c14 is the example: the GPU at +0.84 and the fit failing by 0.09 on `dq_ir -> ib0.pw0`.
- Equal-length register chains of the CPU and the GPU are merged by Quartus into shared shift-register RAMs
  (`altshift_taps`), which ties distant registers to one block RAM; two GPU registers needed
  `AUTO_SHIFT_REGISTER_RECOGNITION OFF` for that reason (docs/gpu.md 11.1). The CPU's FPU chain `qr[1][6]` is in such a
  shared RAM as well.

Inside dc_top, FIPR_SER = 1, seed 1 (ALMs of the subtree):

| | before (c015c58, no TA) | e342c14 (no TA) | 106722b (with TA) |
|---|---|---|---|
| dc_top | 13,105 | 12,655 | 14,390 |
| sh4_top | 5,237 | 5,272 | 5,259 |
| gpu_top | 6,824 | 6,351 | 8,013 |
| - isp_tile | 2,453 | 2,330 | 2,227 |
| - tsp_front (with the texel cache) | 2,883 | 2,545 | 2,537 |
| - tsp_shade | 525 | 504 | 496 |
| - gpu_olw | 188 | 191 | 182 |
| - gpu_ta | | | 1,882 |
| - gpu_top's own | 775 | 782 | 688 |
| dc_sb / dc_vram_arb / dc_top's own | 139 / 189 / 715 | 135 / 190 / 706 | 150 / 256 / 712 |

The GPU without the tile accelerator went from 6,824 to 6,351 ALMs (-473) while its timing was being fixed; the stretch
goal of 6,000 at L = 4 was not reached. `dc_vram_arb` grew by about 65 ALMs with the tile accelerator's writes.

**Experiments (measured, not adopted).** All on dc_top FIPR_SER = 1 without the tile accelerator.

| Experiment | Seed | ALMs | LABs | Setup | Hold |
|---|---|---|---|---|---|
| reference: balanced, soc 61a30de | 1 / 2 | 12,727 / 12,749 | 1,640 / 1,638 | +0.142 / +0.247 | +0.055 / +0.098 |
| ISP with L = 2 (the default stays 4), on soc 2b0de52 | 1 / 2 | 11,800 / 11,802 | 1,596 / 1,583 | +0.434 / +0.391 | +0.107 / +0.044 |
| Optimization mode "High Performance Effort", 61a30de | 1 / 2 | 13,451 / 13,406 | 1,669 / 1,668 | +0.666 / +0.268 | +0.116 / +0.107 |
| Optimization mode "Aggressive Performance", 61a30de | 1 / 2 | 14,265 / 14,268 | 1,706 / 1,705 | +0.025 / +0.648 | +0.057 / +0.108 |

L = 2 in the ISP is worth about 950 ALMs and 50 LABs in the combined design (half the ISP's pixel rate). "High
Performance Effort" bought 0.02 to 0.5 ns for about 700 ALMs and 30 LABs: more margin while there is room, but it spends
exactly what the rest of the console needs. "Aggressive Performance" costs 1,500 ALMs for no consistent gain. The other settings ("Aggressive Area", register
packing, sparse placement, shift-register recognition off, higher effort) were run later: section 6.10.

The tile accelerator driven by the CPU through dc_top, not verified when this section was written, is now part of the
smoke test (section 4).

### 6.10 2026-11-10: with the read-out, closing baseline and the second area round

All dc_top FIPR_SER = 1, TA_INTERIM = 0, ISP L = 4, 100 MHz, seeds 1 / 2, measured. "Closes" = worst setup and hold
slack over the four corners are not negative.

**Latest closing combination: soc = main `41e4c49` + gpu-opt `ba49562` (RTL), fitted balanced with no extra settings.**

| | ALMs | Registers | LABs (of 1,848) | DSP | M10K | Setup (ns) | Hold (ns) |
|---|---|---|---|---|---|---|---|
| Baseline: with the read-out, before the area round (soc `f2b2e1e`), balanced | 14,694 / 14,711 | 16,035 / 16,135 | 1,731 / 1,729 | 50 | 165 | -0.107 / +0.108 | +0.034 / +0.033 |
| Baseline with quartus/effort.qsf | 14,694 / 14,711 | | 1,732 / 1,742 | 50 | 165 | +0.137 / +0.313 | +0.096 / +0.050 |
| `gpu_ta` ROM + one shifter (gpu-opt `c404009`), balanced | 14,463 / 14,481 | 15,991 / 15,995 | 1,727 / 1,730 | 50 | 167 | +0.274 / -0.095 | +0.078 / +0.045 |
| same with quartus/effort.qsf | 14,463 / 14,481 | 15,899 / 16,005 | 1,731 / 1,743 | 50 | 167 | -0.073 / +0.137 | +0.092 / +0.027 |
| **+ one tag-word register (gpu-opt `ba49562`), balanced** | **14,356 / 14,360** | 15,762 / 15,715 | 1,730 / 1,726 | 50 | 166 | **+0.156 / +0.052** | +0.082 / +0.056 |
| same with quartus/effort.qsf | 14,356 / 14,360 | 15,830 / 15,710 | 1,726 / 1,727 | 50 | 166 | -0.146 / +0.011 | +0.093 / +0.109 |
| FIPR_SER = 0 on the baseline (for reference) | 15,594 / 15,593 | | | | | -0.828 / -0.278 | |

Read this table as: **the design sits within about 0.15 ns of 10 ns and which seed closes is placement noise.** The
baseline closes on both seeds only with the effort settings, the final tree only without them, the step between on one
seed with either. Every failing case is a few paths (total negative slack 0.19 to 0.29 ns) at the slow 0 C corner. On
the baseline the failing paths are all inside the CPU (`sh4_core` `m.v` -> `x_spcv[25]` / `[31]`; at 0 C also
`sh4_fpu_fma` `eff4` -> `lz6[2]` and `dq_ir[7]` -> `ib0.pw0[2]`); of the worst 300 endpoints 228 are CPU to CPU and 72
GPU to GPU, none in the glue or between blocks. The failing paths of the later fits were not listed (their databases
were deleted before the path report was run). Until the CPU has more margin, a release fit needs a seed sweep.

Inside dc_top (seed 1; ALMs of each subtree):

| Block | Baseline | Final | |
|---|---|---|---|
| `sh4_top` | 5,264 | 5,250 | unchanged RTL |
| `gpu_top` | 8,342 | 8,021 | |
| - own logic (sequencer, registers, write-back) | 695 | 603 | tag-word register |
| - `gpu_ta` | 1,865 | 1,692 | ROM in block RAM, one shifter (1,672 in the fit of that step) |
| - `isp_tile` | 2,239 | 2,184 | unchanged RTL |
| - `tsp_front` (of it `tsp_tcache` 1,170, `tsp_texel` 505) | 2,530 | 2,535 | unchanged RTL |
| - `tsp_shade` | 503 | 503 | |
| - `gpu_video` (`gpu_fbread` 224, `gpu_spg` 101) | 330 | 325 | |
| - `gpu_olw` | 180 | 180 | |
| `dc_vram_arb` | 272 | 269 | |
| `dc_sb` | 135 | 133 | |
| dc_top's own | 682 | 683 | about 348 of it are the 693 virtual pins' registers |
| **dc_top** | **14,694** | **14,356** | **-338 (seed 2: -351)**; +1 M10K |

The stretch goal of 13,600 ALMs was not reached (756 short). What the area changes cost: 2 M10K for the micro-program,
one M10K less for the tag words; no clock in any path, render rate within 0.1 % (docs/gpu.md 11.1); results bit-exact.

**Glue** (target: under 600 ALMs without the pins; not reached, nothing changed): `dc_vram_arb` 269 (336 ALUTs, 314
registers), `dc_sb` 133 (189 ALUTs, 266 registers), dc_top's own 683 (523 ALUTs, 356 registers) of which about 348 hold
the virtual pins: about 335 + 269 + 133 = **about 740 ALMs of logic**. It is bound by registers, not by logic: the
arbiter's two-entry write queue (2 x 94 bits) and 64-bit return register, the store-queue bridge's burst words. The
two-entry queues are what gives a registered ready at one beat a clock. **Estimate, not built:** a one-entry queue
(ready = empty) would save 60-100 ALMs in the arbiter and take a beat every other clock from a memory that is always
ready (one extra clock a beat otherwise); deriving the queue's 3-bit target from the address a handful more.

**Fitter settings** (on the baseline snapshot, 2 seeds each; adopt only if smaller and still closing):

| Setting | ALMs | LABs | M10K | Setup (ns) | Verdict |
|---|---|---|---|---|---|
| Balanced (reference) | 14,694 / 14,711 | 1,731 / 1,729 | 165 | -0.107 / +0.108 | |
| "Aggressive Area" | 14,536 / 14,533 | 1,719 / 1,726 | 165 | -0.414 / -0.277 | -160 ALMs, does not close: no |
| Shift-register recognition off | 14,660 / 14,676 | 1,730 / 1,719 | 162 | -0.571 / -0.364 | -35 ALMs, -3 M10K, does not close: no |
| Register packing at minimum area | 14,694 / 14,711 | 1,731 / 1,729 | 165 | -0.107 / +0.108 | no effect at all |
| Sparse placement | 14,694 / 14,711 | 1,731 / 1,729 | 165 | -0.107 / +0.108 | no effect at all |
| Effort (router timing maximum, placement effort 3, logic duplication; quartus/effort.qsf) | 14,694 / 14,711 | 1,732 / 1,742 | 165 | +0.137 / +0.313 | same area; helped here, hurt seed 1 on the two later trees: not a default |

**YUV after the filter**: not built. Measured bound and estimate in docs/gpu-area.md (at most 203 ALMs and 8 M10K at
stake, estimated net 100-150 ALMs; not bit-exact). **Not verified**: the pixel values of the read-out through dc_top
(the smoke test counts non-black pixels and checks for underflow; values are checked in `tb_gpu` and `tb_video`);
FIPR_SER = 0 does not close; closure on seeds other than 1 and 2.

**What is left, as estimates**: ISP L = 2 about -950 (measured earlier, halves the ISP's rate); the ISP's key compares
about -150; YUV after the filter 100-150; the arbiter's one-entry queue 60-100; the tile accelerator's rows in
docs/gpu-area.md (each 15-40, all with a visible or rate cost). Together they do not reach 13,600 with L = 4: the
remaining 14,356 are the CPU (5,250), the ISP (2,184), the TSP front end with its cache (2,535), the tile accelerator
(1,692), the glue with its pins (1,085) and 1,610 for the shader, the read-out, the walker and `gpu_top`'s sequencer.

### 6.11 2026-11-10: with the view on the video-memory port (2.2)

The glue's 32-bit-view converter is gone and every video-memory request carries its view. `dc_top`, FIPR_SER = 1,
OBS = 0, TA_INTERIM = 0, `quartus/soc.sdc` (10.000 ns, never relaxed), balanced, six seeds; `gpu_top` alone, two seeds:

| | seed | ALMs | registers | LABs | DSP | M10K | worst setup | worst hold | closes |
|---|---|---|---|---|---|---|---|---|---|
| dc_top | 1 | 14,302 | 15,739 | 1,741 | 50 | 166 | -0.274 | +0.087 | no |
| dc_top | 2 | 14,272 | 15,753 | 1,719 | 50 | 166 | -0.428 | +0.076 | no |
| dc_top | 3 | 14,296 | 15,718 | 1,721 | 50 | 166 | **+0.109** | +0.008 | **yes** |
| dc_top | 4 | 14,303 | 15,719 | 1,715 | 50 | 166 | -0.045 | +0.070 | no |
| dc_top | 5 | 14,283 | 15,704 | 1,721 | 50 | 166 | -0.059 | +0.016 | no |
| dc_top | 6 | 14,311 | 15,701 | 1,737 | 50 | 166 | **+0.306** | +0.070 | **yes** |
| gpu_top | 1 | 8,435 | 10,596 | 1,224 | 46 | 141 | +0.551 | +0.041 | yes |
| gpu_top | 2 | 8,431 | 10,580 | 1,209 | 46 | 141 | +0.651 | +0.018 | yes |

About 55-85 ALMs less than 6.10 (the converter), and **two seeds of six close**: seeds 1 and 2, which closed in 6.10 by
+0.156 and +0.052, do not. Nothing of the new logic is on a failing path. The paths that fail are the ones that were
within 0.2 ns before:

* `sh4_core` `dq_ir -> ib0.pw0` (seed 1 -0.131 at 85 C, seed 2 -0.428 at 0 C, seed 5 the worst endpoint): the decoded
  instruction, the sequence kind (`up.seqk`, fan-out 67), the micro-op's destination, `phys()`; 9 LUT levels;
* `isp_tile` `iy0 / ix0 -> cst` (seed 1 -0.221): the box clamped to the tile, then the empty test, two 16-bit compares
  in series;
* `sh4_core` `e.va -> m_p0.data` (seed 2 -0.029 at 0 C).

So the margin of 6.10 was the luck of two seeds, and the first two are being shortened in the blocks (the flat `wd0_of`
in `sh4_pkg.sv`, the empty test of `isp_tile` written from the unclamped box); the numbers with both are in 6.12.

### 6.12 2026-11-10: with the background plane and punch-through

Three rounds of `dc_top` (FIPR_SER = 1, OBS = 0, TA_INTERIM = 0, `quartus/soc.sdc`, 10.000 ns never relaxed, balanced,
six seeds each; DSP 51 and M10K 166 in all of them). "Worst setup" is the worse of the slow 85 C and 0 C corners.

**(a) `eb6edff`: the two shortened paths of 6.11 and the background plane (docs/gpu.md 5e.4). All six seeds fail.**

| seed | ALMs | registers | LABs | worst setup | worst hold | closes |
|---|---|---|---|---|---|---|
| 1 | 14,303 | 15,600 | 1,719 | -3.347 | +0.018 | no |
| 2 | 14,291 | 15,598 | 1,727 | -3.954 | +0.095 | no |
| 3 | 14,288 | 15,583 | 1,722 | -3.324 | +0.014 | no |
| 4 | 14,321 | 15,524 | 1,724 | -3.916 | +0.102 | no |
| 5 | 14,308 | 15,561 | 1,735 | -3.325 | +0.092 | no |
| 6 | 14,275 | 15,542 | 1,709 | -3.495 | +0.050 | no |

One path, and it was new: `gpu_top` `r_bg_cfg -> gpu_olw lp` (-2.77 at 85 C on seed 1), the address of the background
plane's colour word, written as ISP_BACKGND_T's skipped-vertex count times the vertex size, plus the plane's address,
plus the texture coordinates' words, all in one clock. The other endpoints of those fits were between -0.5 and -1.0 ns
(the ISP's `m_a`, the CPU's `qh`, the texel cache's `rd`): the fitter's effort went to the one path that could not be
met. The background plane had been merged with simulations only, no fit: that was the mistake. Since then a block
change is fitted in `dc_top` before it is merged.

**(b) `a7cff19`: the address in three registered steps (`gpu_olw`, gpu `8d5cf14`). Four seeds of six close.**

| seed | ALMs | registers | LABs | worst setup | worst hold | closes |
|---|---|---|---|---|---|---|
| 1 | 14,367 | 15,818 | 1,719 | **+0.301** | +0.020 | **yes** |
| 2 | 14,316 | 15,813 | 1,718 | **+0.278** | +0.011 | **yes** |
| 3 | 14,361 | 15,802 | 1,723 | -0.115 | +0.076 | no |
| 4 | 14,340 | 15,894 | 1,716 | **+0.071** | +0.096 | **yes** |
| 5 | 14,326 | 15,848 | 1,720 | **+0.377** | +0.068 | **yes** |
| 6 | 14,341 | 15,767 | 1,728 | -0.297 | +0.038 | no |

The product is a register of its own (ISP_BACKGND_T does not change during a render), its sum with the plane's
address is taken when the plane's first word arrives and the last term is added a clock later, where the walker
already waited: same addresses, same clocks. With the two paths of 6.11 shortened as well (`wd0_of`, the ISP's empty
test), four seeds close where two did. The two that miss do so only at 0 C, by one endpoint each: seed 3 the
instruction cache's tag RAM to `sh4_core` `qt` (-0.115), seed 6 the ISP's candidate RAM to its key compare `s4_bet`
(-0.297; `e.vba` from the register file -0.110 behind it). The background plane and the two timing changes together
cost about 50 ALMs (the means: 14,295 in 6.11, 14,342 here).

**(c) `21eaf5a`: with punch-through (docs/gpu.md 5.6; gpu `c5aa2da`). Four seeds of six close.**

| seed | ALMs | registers | LABs | worst setup | worst hold | closes |
|---|---|---|---|---|---|---|
| 1 | 14,411 | 15,868 | 1,738 | **+0.072** | +0.002 | **yes** |
| 2 | 14,410 | 15,901 | 1,733 | **+0.259** | +0.063 | **yes** |
| 3 | 14,414 | 15,894 | 1,718 | **+0.158** | +0.051 | **yes** |
| 4 | 14,394 | 15,850 | 1,727 | -0.185 | +0.061 | no |
| 5 | 14,389 | 15,916 | 1,733 | **+0.075** | +0.081 | **yes** |
| 6 | 14,395 | 15,850 | 1,720 | -0.104 | +0.117 | no |

Punch-through costs **60 ALMs** in the total (means 14,342 -> 14,402) and about 100 inside `gpu_top` (8,072 -> 8,172 on
seeds 1 and 2: `isp_tile` 2,155 -> 2,245, `gpu_olw` 248 -> 271, the sequencer the rest, `tsp_shade` unchanged); no DSP
block, no block RAM. Its logic is on the tightest GPU path -- the candidate RAM's output through the key compare, now
with an equality beside it, into `s4_bet` / `s4_gtp` -- which is the worst endpoint of seed 6 (-0.104; +0.073 on seed
4, whose failing endpoints are the CPU's: the instruction cache's tags to `f_stale` -0.185, `dq_ir -> qc` -0.140). Seed
1's hold margin of +0.002 ns is positive and nothing more.

Where this leaves the two blocks together: **14,400 ALMs (78 %), 1,718-1,738 LABs (93-94 %)**, closing on four seeds of
six with at most +0.26 ns. The margin is the fitter's, not the design's: a dozen endpoints of both blocks sit within
0.3 ns of the clock (the instruction cache's tags into the fetch stage, the ISP's candidate compare, `dq_ir` into the
rename, the TA's record RAM into `pa`, the texel cache's `rd`), and which of them fails changes with the seed. Checks
on `21eaf5a`: `tools/soc_check.sh full` passes (CPU regression with both FIPR_SER, the GPU's tests, the smoke test);
the smoke test's program does not submit a punch-through list yet (it does since later the same day: section 4).

Against section 7's ceiling of about 18,000 ALMs: 3,600 are left. Still to build, **estimates**: the GPU's remainder
(modifier volumes, pre-sort, table fog, YUV converter, the video-memory arbitration: 580-1,050, docs/gpu.md 8.1), the
SH-4's peripherals (300-600), and the AICA, Holly's system side, the memory controllers and the APF side (6,100-8,100,
of which the 650 ALMs of glue here are already built): **about 20,700-23,500 ALMs, 2,700-5,500 over**. Section 7's
conclusion stands with a better-known first term: the two blocks fit and close, the console does not fit without cuts.

### 6.13 2026-11-10: with table fog

`5faafcb` (gpu `648b663`: table fog and the vertex fog colour, docs/gpu.md 5d), fitted before the merge from a snapshot
that is this tree file for file. Same build as 6.12 (FIPR_SER = 1, OBS = 0, TA_INTERIM = 0, 10.000 ns, balanced, six
seeds); DSP 53 and M10K 168 in all of them.

| seed | ALMs | registers | LABs | worst setup | worst hold | closes |
|---|---|---|---|---|---|---|
| 1 | 14,484 | 16,005 | 1,734 | **+0.023** | +0.093 | **yes** |
| 2 | 14,496 | 15,996 | 1,741 | **+0.207** | +0.087 | **yes** |
| 3 | 14,461 | 16,011 | 1,730 | -0.198 | +0.112 | no |
| 4 | 14,482 | 15,956 | 1,734 | -0.136 | +0.133 | no |
| 5 | 14,477 | 15,979 | 1,731 | -0.018 | +0.018 | no |
| 6 | 14,420 | 16,091 | 1,731 | +0.189 | -0.040 | no (hold) |

**Two seeds of six close** (four in 6.12 (c)); setup is met on three. Table fog costs **68 ALMs** in the total (means
14,402 -> 14,470) and 79 inside `gpu_top` on seed 1 (`tsp_front` +60, the registers and the density's normaliser +12),
two DSP blocks (the density product, the interpolation) and two block RAMs (the table, a delay line).

None of the failing endpoints is in the fog's logic; they are the ones of 6.12 with less room around them:

* seed 3: the CPU's `e.vba -> m.t_val` (-0.198 at 0 C: the operand select, then six levels of logic to the T bit, a
  nanosecond of routing between most of them), and the ISP's candidate RAM to `s4_bet` (-0.051);
* seed 4: the ISP's candidate RAM to `s4_bet` (-0.136 at 0 C, +0.128 at 85 C);
* seed 5: `e.va -> m.t_val` (-0.018);
* seed 6: hold, at the fast 0 C corner, on five bits of `tsp_shade`'s `s10_src -> s11_s` (-0.040 to -0.019). The
  destination is a DSP block's input register, whose clock arrives 0.52 ns after the source's; the router pads such
  paths and did not finish here. The same paths are what left +0.002 to +0.020 of hold margin in 6.12.

The ISP path starts with 2.9 ns of the block RAM's clock-to-output (its output register is not used: the compare is
made in the cycle the word arrives). Reading the buffers a stage earlier through the RAM's own output register is the
next change (docs/gpu.md 5.4).

The criterion from here on (the project owner's, 2026-11-10): **one seed in three closing is enough**. Checks on
`5faafcb`: the CPU regressions and the GPU tests of `tools/soc_check.sh full` pass; the smoke test did not build there
(the shading model takes the vertex fog colour as well). From `d8e1c2b` the smoke program writes FOG_COL_VERT,
FOG_DENSITY and FOG_TABLE from the parameter block and passes (ten seeds, both FIPR builds); a wrong density, a short
table or a wrong vertex fog colour each fail it.

### 6.14 2026-11-10: the ISP's buffers read through the RAM output register

`984852c` (gpu `f5bef89`, docs/gpu.md 5.3), fitted before the merge from a snapshot that is this tree file for file.
Same build as 6.13; DSP 53 and M10K 168 in all six.

| seed | ALMs | registers | LABs | setup 85 C | setup 0 C | worst hold | closes |
|---|---|---|---|---|---|---|---|
| 1 | 14,486 | 16,051 | 1,728 | +0.273 | **+0.016** | +0.109 | **yes** |
| 2 | 14,499 | 16,131 | 1,729 | +0.393 | **+0.368** | +0.033 | **yes** |
| 3 | 14,439 | 16,089 | 1,737 | +0.666 | **+0.595** | +0.101 | **yes** |
| 4 | 14,488 | 16,016 | 1,742 | +0.457 | **+0.333** | +0.075 | **yes** |
| 5 | 14,478 | 16,105 | 1,749 | **+0.122** | +0.216 | +0.040 | **yes** |
| 6 | 14,485 | 15,985 | 1,724 | +0.643 | **+0.287** | +0.040 | **yes** |

**Six seeds of six close** (two in 6.13). Mean 14,479 ALMs (+9), 16,063 registers; `isp_tile` 2,258 -> 2,196 ALMs on
seed 1 (the words' registers are the RAMs' own). The depth and candidate buffers' address is taken at the end of S1
instead of S2 and the word comes out of the block RAM's output register in S3, the stage it arrived in before: no
latency changes, and the wait at a triangle's start covers three segments instead of two (a triangle whose first
segment is one of the previous triangle's last three: one clock more, there only). The CPU's `m.t_val` paths that
failed in two seeds of 6.13 are met here without a change to the CPU (not analysed further; the likely reason is
that the fitter no longer spends its effort on the ISP's paths).

Checks on `984852c`: `tools/soc_check.sh full` passes.

### 6.15 2026-11-10: with modifier volumes

`9f849c1` (gpu `8772754`, docs/gpu.md 5.7), fitted before the merge from a snapshot that is this tree file for file.
Same build as 6.13; DSP 56 and M10K 171 in all six.

| seed | ALMs | registers | LABs | setup 85 C | setup 0 C | worst hold | closes |
|---|---|---|---|---|---|---|---|
| 1 | 14,682 | 16,284 | 1,741 | **+0.282** | +0.551 | +0.087 | **yes** |
| 2 | 14,693 | 16,282 | 1,741 | +0.560 | **+0.422** | +0.076 | **yes** |
| 3 | 14,655 | 16,314 | 1,729 | +0.108 | **-0.084** | +0.012 | no |
| 4 | 14,669 | 16,216 | 1,748 | +0.272 | **+0.003** | +0.080 | **yes** |
| 5 | 14,627 | 16,269 | 1,738 | +0.446 | **+0.201** | +0.037 | **yes** |
| 6 | 14,655 | 16,232 | 1,732 | +0.135 | +0.126 | **-0.042** | no |

**Four seeds of six close** (six in 6.14). Mean 14,664 ALMs (+185), 16,266 registers (+203), 3 DSP and 3 M10K more.
On seed 1: `isp_tile` 2,196 -> 2,272 (the parity and shadow buffers, the fold's sweep), `gpu_ta` 1,687 -> 1,738 (the
volume's box, the void entries), `gpu_top`'s own logic 625 -> 674, `gpu_olw` 268 -> 295, `tsp_shade` 519 -> 510 with 3
DSP blocks more (the six products of the shadow's scale, two to a block; six blocks before they were paired, a fit
that closed on five seeds). Neither failure is in the new logic: seed 3 misses setup at 0 C on a CPU path (the
instruction cache's tag RAM -> `qt[0]` in `sh4_core`), seed 6 misses hold at the fast 0 C corner on one path of
`gpu_top` that was there before (`cur_ty[0]` -> the input register of the end queue's RAM, clock skew 0.379 ns), which
the router left short.

Checks on `9f849c1`: `tools/soc_check.sh full` passes (the CPU regression in both FIPR builds, the GPU tests, the
`dc_top` smoke test).

### 6.16 2026-11-10: with pre-sorted translucency

`bf84534` (gpu `b4ee136`, docs/gpu.md 5.5b), fitted before the merge from a snapshot that is this tree file for file.
Same build as 6.13; DSP 56 and M10K 171 in all six.

| seed | ALMs | registers | LABs | setup 85 C | setup 0 C | worst hold | closes |
|---|---|---|---|---|---|---|---|
| 1 | 14,643 | 16,229 | 1,738 | +0.383 | **+0.374** | +0.080 | **yes** |
| 2 | 14,687 | 16,233 | 1,729 | +0.544 | **+0.502** | +0.076 | **yes** |
| 3 | 14,640 | 16,179 | 1,732 | +0.305 | **+0.180** | +0.052 | **yes** |
| 4 | 14,687 | 16,220 | 1,742 | +0.361 | **-0.082** | +0.023 | no |
| 5 | 14,682 | 16,305 | 1,722 | +0.338 | **+0.319** | +0.028 | **yes** |
| 6 | 14,645 | 16,225 | 1,741 | +0.582 | +0.410 | **-0.005** | no |

**Four seeds of six close**, as in 6.15, and not the same four. Mean 14,664 ALMs (+0), 16,232 registers (-34): the
pre-sort is one more input of a LUT in the ISP's key compare and a bit from the walker, below what the seeds differ by
(seed 1: `isp_tile` 2,272 -> 2,253, `gpu_olw` 295 -> 288). Neither failure is in the new logic. Seed 4 misses setup at
0 C on the CPU path that failed on seed 3 in 6.15 (the instruction cache's tag RAM -> `qt[1]` in `sh4_core`): it is
the path to work on if more seeds are wanted. Seed 6 misses hold by 5 ps at the fast 0 C corner on one bit of the
frame-buffer read-out's FIFO (`fw_d[60]` -> the RAM's input register, clock skew 0.382 ns).

### 6.17 2026-11-10: with several passes over a tile

`6812102` (gpu `9514653`, docs/gpu.md 5.5c: the region entry's bits 30 and 28), fitted before the merge from a snapshot
that is this tree file for file. Same build as 6.13; DSP 56 and M10K 171 in all six.

| seed | ALMs | registers | LABs | setup 85 C | setup 0 C | worst hold | closes |
|---|---|---|---|---|---|---|---|
| 1 | 14,661 | 16,293 | 1,741 | **+0.281** | +0.334 | +0.075 | **yes** |
| 2 | 14,651 | 16,299 | 1,731 | **+0.020** | +0.155 | +0.013 | **yes** |
| 3 | 14,648 | 16,295 | 1,728 | +0.546 | **+0.260** | +0.038 | **yes** |
| 4 | 14,662 | 16,270 | 1,732 | +0.716 | **+0.300** | +0.089 | **yes** |
| 5 | 14,685 | 16,213 | 1,738 | -0.333 | **-0.409** | +0.023 | no |
| 6 | 14,669 | 16,228 | 1,728 | +0.324 | **+0.013** | +0.067 | **yes** |

**Five seeds of six close.** Mean 14,663 ALMs (-1), 16,266 registers (+34): the two bits cost nothing the seeds can
show (seed 1: `gpu_top`'s own logic 665 -> 697, `gpu_olw` 288 -> 291, `isp_tile` 2,253 -> 2,244). Seed 5 fails in the
CPU, on one endpoint: the T flag the execute stage computes (`m.t_val` in `sh4_core`: a forwarded operand, the ALU's
compare, the flag), from `w_p1.data[24]` -0.409, from `e.va[21]` -0.229, from `m_p0.data[23]` -0.169; nothing of the
GPU is below zero.

### 6.18 2026-11-10: with the YUV converter

`21c6e5c` (gpu `e782c64`, docs/gpu.md 5h: `gpu_yuv`, `irq_yuv` on ISTNRM bit 6), fitted before the merge from a snapshot
that is this tree file for file. Same build as 6.13; DSP 56 and M10K 175 (+4: the two chroma RAMs) in all six.

| seed | ALMs | registers | LABs | setup 85 C | setup 0 C | worst hold | closes |
|---|---|---|---|---|---|---|---|
| 1 | 14,862 | 16,462 | 1,730 | +0.489 | **+0.242** | +0.085 | **yes** |
| 2 | 14,884 | 16,477 | 1,741 | +0.344 | **-0.107** | +0.084 | no |
| 3 | 14,895 | 16,436 | 1,737 | +0.425 | **+0.306** | +0.097 | **yes** |
| 4 | 14,879 | 16,472 | 1,751 | +0.131 | **-0.073** | +0.094 | no |
| 5 | 14,845 | 16,470 | 1,742 | +0.311 | **-0.056** | +0.091 | no |
| 6 | 14,895 | 16,511 | 1,736 | **+0.057** | +0.170 | +0.063 | **yes** |

**Three seeds of six close.** Mean 14,877 ALMs (+214), 16,471 registers (+205). Seed 1: `gpu_yuv` 158 ALMs, 182
registers, 4 M10K; `dc_vram_arb` 213 -> 259 (the write side's second sender); the rest is `gpu_top`'s registers and its
write multiplexer. The three that fail do so by a tenth of a nanosecond or less, each somewhere else and none in the
converter: seed 2 in the FPU (`sh4_fpu_fma` `ep2[2]` -> `d3[4]`), seed 4 in the ISP (`isp_tile` `s` -> `s4_bet[1]`,
-0.073 and -0.042), seed 5 from the instruction cache's tag RAM to `sh4_core` `qt[1]`. 6.17 had five of six; six seeds
do not say whether the difference is the 214 ALMs or the seeds.

### 6.19 2026-11-12: with the sound block

`ed96a00` plus the integration of 2.5 (snapshot `ed96a00+dirty`: `aica_top`, `sh4_mem.sv`'s bit 2 of a single read,
`dc_top`'s glue). FIPR_SER = 1, OBS = 0, TA_INTERIM = 0, 10.000 ns, balanced, **four seeds** (the limit for a whole-system
fit); DSP 61 (+5) and M10K 223 (+48) in all of them.

| seed | ALMs | registers | LABs | setup 85 C | setup 0 C | worst hold | closes |
|---|---|---|---|---|---|---|---|
| 1 | 17,055 | 17,945 | 1,790 | **-0.246** | -0.022 | +0.079 | no |
| 2 | 17,025 | 17,902 | 1,782 | **-0.078** | -0.014 | +0.116 | no |
| 3 | 17,005 | 17,895 | 1,782 | **-0.051** | +0.095 | +0.098 | no |
| 4 | 17,058 | 17,924 | 1,783 | **-0.015** | +0.021 | +0.091 | no |

**No seed of four closes** (6.18 had three of six). Mean 17,036 ALMs (+2,159 over 6.18's 14,877), 17,916 registers
(+1,445). The sound block is about 2,121 ALMs here (`dc_top` 17,005 minus the other entities of seed 3), 2,113-2,116
alone with the area technique: the glue itself costs nothing measurable (`dc_top`'s own logic 763-770, as before).
The paths that fail are the ones that failed before, none in the sound block or the glue: seed 1 in the ISP
(`isp_tile` `k` -> `m0_a2`, -0.246 at 85 C), then the issue stage (`ib0` -> `e.vba`) and the fog-colour register write
(`rs.R_REQ` -> `r_fog_colv`, -0.032); seed 2 in the issue stage (`rr_i_v` -> `fpc`, `dstep`); seeds 3 and 4 in the
core (`dstep` -> `q_h`, `e.sal` -> `m.t_val`). Paths of these kinds were the near-misses of 6.18 too (-0.07 to -0.11 ns);
here the design is 2,159 ALMs larger (17,036 of 18,480, 92 %), and whether the cause is the placer's lack of room or
the seeds, four seeds do not say. Not tried yet: the area technique per entity for the sound block (docs/aica.md 1), the
effort assignments (`quartus/effort.qsf`), more seeds (the limit is four, eight at most).

The whole console is not here: the SH-4's peripherals (TMU, INTC, DMAC), the Holly system side, the memory
controllers, Maple, the GD-ROM and the APF side are still to come, on a design that is at 92 % of the ALMs.

### 6.20 2026-11-13: ISP at L = 2, and two measurements that did not become cuts

`ed96a00`-based tree with `dc_top`'s new parameters `ISP_L` (default **2**, was 4 by default in `gpu_top`) and
`ISP_AUTOSORT` (default 1); snapshot `21fc05c+dirty`. FIPR_SER = 1, 10.000 ns, balanced; four seeds (two for the second table).

**L = 2** (the decision of 2026-11-13: recover ALMs where the frame rate allows, docs/gpu.md 4.4):

| seed | ALMs | registers | LABs | worst setup | worst hold | closes |
|---|---|---|---|---|---|---|
| 1 | 16,112 | 17,494 | 1,776 | **+0.173** | +0.064 | **yes** |
| 2 | 16,161 | 17,489 | 1,774 | **-0.175** | +0.031 | no |
| 3 | 16,200 | 17,448 | 1,778 | **-0.203** | +0.086 | no |
| 4 | 16,151 | 17,479 | 1,777 | **-0.098** | +0.077 | no |

Mean 16,156 ALMs (**-880** against 6.19's 17,036), M10K 223 and DSP 61 unchanged, **one seed of four closes**. The failing
paths are three different ones: seed 2 inside the sound CPU (`arm7_core` `ir[14]` -> `rb[28]`, -0.175 at 85 C; the core
alone closes at 104-119 MHz), seed 3 in the texel decoder (`tsp_texel` `vv0` -> `w1`), seed 4 in the CPU's issue stage
(`ib0.u.aop` -> `rr_q_v`). Tests at L = 2: `tb_isp` seeds 1-10 (plain and `+chase=1`), `tb_gpu` in the four modes seeds
1-5, the smoke test seeds 1-3 for both FIPR_SER builds, all pass; `tools/soc_check.sh` now runs `tb_isp` at L = 2 and at
L = 4.

**Without the translucent layers** (`ISP_AUTOSORT = 0`, L = 2, seeds 1-2; area measurement only: the design does not
render translucent or punch-through layers like that): mean 15,854 ALMs, M10K 207, DSP 61. Against L = 2 with layers on
the same two seeds (16,136) that is **-282 ALMs and -16 M10K**: at L = 2 the candidate buffers are half as wide in
lanes, so the 669 ALMs measured at L = 4 (docs/gpu.md 8.3) are about 280 now. Not taken: it would also have to
replace the layer passes with a fragment stream for the translucent order (new ISP-to-TSP path, a read-modify-write
hazard in the colour buffer), for 1.5 % of the device.

**Per-instance synthesis technique**: `set_instance_assignment -name OPTIMIZATION_TECHNIQUE AREA -to <instance>` is
accepted and **ignored** by this Quartus (25.1 std): the whole-system fit with eight instances and four syntaxes on the
sound block alone (`u_arm`, `|aica_top|arm7_core:u_arm`, `*arm7_core:u_arm`) came out bit for bit equal to the fit
without it (2,248 ALMs, same slack). The technique can only be set for the whole design (160 ALMs for `dc_top`, no
closure).

### 6.21 2026-11-13: two path fixes at L = 2

Both are on paths that failed in 6.20 or in the fits after it; both change a pipeline stage only.

* `arm7_core` (docs/aica.md 2.2): the instruction class registered in a clock of its own (`S_PD`). 6.20's seed 2
  failed there by 0.175 ns; no seed fails in the sound CPU after it. Sound block tests unchanged (random programs 1-10,
  six directed tests, `run_top` 1-10); four mutations, all caught. Cost: 23 ALMs.
* `gpu_olw`: the background plane's vertex offset (`b_m <= 6 + (3 + skip) * (2 + first)`) in two clocks. It was the worst
  path in four of the eight seeds fitted after the first fix (`r_bg_cfg` -> `gpu_olw` `b_m[7]`, -0.002 to -0.27 ns); the
  register does not change while the plane is read, so the clock costs nothing. `tb_gpu` seeds 1-5 in four modes, smoke
  test, one mutation.

| tree | seeds | mean ALMs | closes | worst setup of those that fail |
|---|---|---|---|---|
| 6.20 (L = 2) | 1-4 | 16,156 | 1 of 4 | -0.098..-0.203 |
| + ARM7 `S_PD` (`e881cc1`) | 1-4 | 16,179 | 0 of 4 | -0.081..-0.536 |
| same | 5-8 | 16,186 | 1 of 4 (seed 7, +0.027) | -0.144..-0.271 |
| + `gpu_olw` (`47968ef`) | 1-4 | 16,164 | **1 of 4** (seed 4, +0.033) | -0.024 (seed 1), -0.110, -0.194 |

Over the seeds of the two trees that differ only by the ARM7, 2 of 8 close. The failing paths spread out: the CPU's
icache tags -> `qt`, the data cache -> FPU `busy_q`, `rr_i_v` -> `fa`, `e.sa2` -> `m.mem_int`, the texel cache's tag RAM
and the TSP's delay-line RAM -> `s11_fs`, `ISP` `w_y` -> `w_e`. No path is the worst in more than one or two seeds now.
The device is at 16,164 of 18,480 ALMs (87 %) and 1,772 of 1,848 LABs (96 %): the margin is the placer's room, not one
path. The criterion is one seed in three; this tree is at one in four.

### 6.22 2026-11-13: with the memory controllers, Maple, the on-chip peripherals and the loader (FIPR_SER = 1, 10 ns, balanced, seeds 1-4)

`dc_sys` (dc_top + `dc_sdram` + `dc_bmux` + `dc_maple` + `dc_onchip` + the ext routing; the video memory and the loader are not in it):

| | ALMs | registers | M10K | DSP | closes |
|---|---|---|---|---|---|
| seed 1 | 17,052 | 18,774 | 228 | 61 | no (-0.443 at 0 C) |
| seed 2 | 17,019 | 18,699 | 228 | 61 | no (-0.295) |
| seed 3 | 17,074 | 18,794 | 228 | 61 | yes (+0.089) |
| seed 4 | 17,067 | 18,682 | 228 | 61 | no (-0.198) |

Own ALMs of the new blocks (seed 3): `dc_sdram` 543 (+1 M10K for the rows' bypass), `dc_maple` 228, `dc_onchip` 291 (+4 M10K), `dc_bmux` 11,
`dc_sys` glue 462; the rest is `dc_top` with the sound block (15,539 tree) as before. So the memory path and the two peripherals cost about **+900
ALMs** on 16,164. The failing paths: the sound block's request into the SDRAM controller's row compare (`aica_dsp pend -> dc_sdram row`, up to
-0.44 ns; since fixed by taking the request into registers first, +1 clock of latency) and the CPU's `x_cnt -> x_spcv`.

`dc_pocket` (that, plus `dc_vmem` with `psram.sv`, `dc_loader` and the SDRAM's pins; `quartus/pocket.sdc`): see section 6.23 for the fit.

### 6.23 2026-11-13: `dc_pocket` (everything above + the video memory on the PSRAMs, the loader, the SDRAM's pins)

FIPR_SER = 1, 10 ns, balanced, `quartus/pocket.sdc` (the PSRAMs' clock a divide-by-2 of the system's, the bridge's ports against `clk_74a`):

| seed | ALMs | registers | M10K | DSP | LABs | worst setup (ns) | hold | Fmax 85 C |
|---|---|---|---|---|---|---|---|---|
| 1 | 17,264 | 19,448 | 233 | 61 | 1,831 | -0.457 | +0.026 | 100.9 MHz |
| 2 | 17,245 | 19,433 | 233 | 61 | 1,832 | -0.265 | +0.080 | 99.4 |
| 3 | 17,210 | 19,441 | 233 | 61 | 1,828 | -0.278 | +0.020 | 100.9 |
| 4 | 17,190 | 19,408 | 233 | 61 | 1,827 | -0.450 | +0.069 | 97.8 |

**0 of 4 close.** 93 % of the ALMs and **99 % of the LABs** (1,848): the fitter has no room left to move logic. The first run of this fit
showed -6 ns on the bridge's ports: the constraint (a 100 MHz virtual clock on a 74.25 MHz port), fixed in `pocket.sdc`. The memory
subsystem, Maple, the on-chip peripherals and the loader cost about +1,060 ALMs on the 16,164 of 6.21; `dc_vmem` + `psram.sv` + the
SDRAM pins + `dc_loader` about +190 over `dc_sys` alone. docs/remaining.md 7 has the budget for what is still to come.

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
tools/soc_mutate.sh           # deliberate bugs in the glue (tools/soc_mutations.txt): the smoke test must notice each
python3 tools/mut_patterns.py # every mutation of the three lists still applies to the RTL (soc_check.sh runs it first)
tools/soc_fits.sh "1 2" 4     # snapshot rtl/, rtl/gpu, rtl/soc; dc_top FIPR_SER=1/0, sh4_top FIPR_SER=1/0, gpu_top; table
python3 tools/soc_table.py    # the table and the per-entity split again ($FITROOT)
```

After merging newer `main` / `gpu` commits: run the three commands; nothing in `rtl/soc` depends on the internals of the
blocks, only on `sh4_top`'s and `gpu_top`'s ports (docs/cpu.md 3.6, docs/gpu.md 11).

The mutate scripts (`mutate.sh`, `gpu_mutate.sh`, `soc_mutate.sh`) name in their last line the mutations they could not
run (the old text not in the RTL any more, or a build that failed) and exit non-zero for them: until 2026-11-10 they
skipped those without counting them, and eleven of the GPU's list had gone unrun that way (docs/gpu.md 9).

### 6.24 2026-11-13: a deadlock of the video-memory arbiter, found on the board (docs/apf.md)

With the console on the Pocket (no sound block: `AICA_NULL`, `DBG_OVERLAY` showing the CPU's and the glue's state as squares) the BIOS ran about a
minute, then the CPU stopped: pipeline empty, fetch waiting, the write queue of `dc_top` full with a tile-accelerator write at its head, a CPU
read waiting for the queue to empty. The tile accelerator was in its binning state waiting for the video-memory write channel; in `dc_vmem` the
front end was in V_COL (collecting the next beats of a write burst) with a read request standing at its port. The arbiter (`dc_vram_arb`) took a
read between two beats of a burst while its queue was empty for the moment (the TA's beats come with gaps); `dc_vmem` takes a read only when idle
and the arbiter presents no write while a read waits: neither could go. Fix: `rd_free` also needs `!wlock` (no burst half way at the input).
Bench `sim/soc/tb_varb.cpp` (`make varb`): a slave with `dc_vmem`'s rule and masters whose burst beats come with gaps: without the fix it
deadlocks in 2,000-2,400 clocks on three seeds out of three, with it 300,000 clocks, three seeds, no deadlock.

### 6.25 2026-11-14: the picture on the board: black runs, and what the read-out costs

The BIOS menu showed black dashes and lines in about a third of the frames (the picture shifted left by the pixels lost). Observation in the overlay
(`dc_top`'s `ob_*` statistics over windows of 1.3 s: the longest wait of an urgent read-out request for its grant, from the grant to the first beat, the
runs of late pixels): the grant waits at most 75-250 clocks and the first beat comes in 103, yet hundreds of runs of late pixels a window. So it is not
the arbitration (`dc_vram_arb` now also stops new write bursts while an urgent read-out request waits, which was a fix of its own) but the cost of a
request: `sim/mem/tb_vmem.sv` times a burst of four beats of the 32-bit view at **64 clocks** (the memory reads a span of 16 words for 8 useful, the chips'
start-up and the hand-out are paid every time), 72 with the arbiter and the read-out's own state: the read-out needs one beat per 18.5 clocks at VGA
(640 x 480 x 16 bit, 4 pixels a beat, the pixel enable at 27/100 of the clock). **The read-out alone used the whole read path**; every other access
(texture reads, the render's write-back, the CPU) made it late.
Fix: a **long read** (`vram_rd_long`, only with burst and the 32-bit view, 256-byte aligned): 32 beats in one job of 128 words, the beats handed out
as their words arrive (the count of words brought crosses from clkp to clk with a valid flag; `rram` is 128 words, one M10K): **278 clocks for 32
beats, 8.7 a beat** (47 % of the path at VGA, from 100 %). `gpu_fbread` asks for it (`LONG`, `F_PRE` decides in a clock) when the line has 32 beats
left, the beat address is a multiple of 32 and the FIFO has room for them (cnt <= 220); otherwise bursts of four. Benches: `make vmem` (random long
reads against the reference, `tools/mem_mutations.txt`: 7 of 7 caught), `make video POL=1 LONGV=1` in `sim/gpu` (the model returns 32 beats; 4,800
requests for a VGA 565 picture instead of 38,400), `make sys FIPR_SER=1 VID_LONG=1` in `sim/soc` (the smoke program through the whole chain).
On the board a 480i mode needs half of this (a field of 240 lines) if the BIOS or a game picks it.
