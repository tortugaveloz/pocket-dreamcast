# TA_SPILL: the tile accelerator's overflow pool (2026-12-11, branch `ta-spill`)

ChuChu Rocket's Puzzle 1P stage 8 "Lots of mice" needs 7,889 parameter records (128 bytes each) and 27,648 bytes of object-list blocks: 1,041,792 bytes
against the 855,168 of the game's pool (docs/chuchu.md): 22 % too much. **With the macro `TA_SPILL`, when the game's pool is full the TA keeps writing its records
to memory the game cannot see (4 MiB a picture), and the ISP and the TSP read them back through the same tag path: no triangle is dropped.** The graceful overflow
of docs/chuchu.md section 8 (`OV_SOFT`: drop the smallest triangles near the pool's end) is **removed**, with its level counters, the determinant-exponent compare and the
zones: whether or not the macro is on, a full pool drops triangles as a full pool does (the macro off: the tree before chuchu2).

## 1. Result

Frame bench (`tools/spill_check.sh`: the GPU alone on `dc_vram_arb` + `dc_vmem` + the two timed PSRAM models, release GPU parameters, `PASSES=4`), pixels of the
320 x 240 picture that differ from the picture with no limit at all (`tools/ta_nolimit.py`: records and lists in free video memory):

| picture | records | night-final (OV_SOFT) | macro off (no OV_SOFT) | TA_SPILL |
|---|---|---|---|---|
| stage 1, snapshot 88 (the worst: 6,491 records, 856,448 bytes with the lists' blocks) | 6,491 | 46 | 370 | **0** |
| stage 8, snapshot 25 (7,889 records, 1,041,792 bytes) | 7,889 | 1,568 (5,757 records) | 36,617 (6,465 records) | **0** |

(The chuchu2 notes count 29 and 221 pixels for the first column with another pixel measure.) With TA_SPILL every record is kept (6,491 and 7,889; 1,400 of
stage 8's are in the spill pool), no triangle is dropped, and the lists' blocks use 5.2 KB of their reserve. The macro-off numbers are what a full pool does with no
graceful overflow: the last triangles of the picture are lost (stage 8: the whole translucent layer, the side panel, the cursor, 1,200 opaque triangles).

## 2. Where the spill pool is, and why that is safe

The video memory of this core is **not in the SDRAM**: it is the two PSRAMs (`dc_vmem`, `rtl/mem/psram.sv`): 2 chips x 2 dies of 16 MiB side by side, one memory of 32-bit
words addressed by 23 bits (word bit 22 = the die). The console's 8 MiB is word index < 2^21 of die 0; `dc_vmem` fed the controller `{2'b00, 21-bit index}`. The rest
of the PSRAMs (24 MiB: die 0 above 8 MiB, the whole of die 1) was unused: only megabyte 0 of die 0 is touched besides the console's 8 MiB (the controller's calibration
words at 0x40, inside the console's range anyway), and the controller's `x_*` port is tied off. The SDRAM holds main RAM (banks 0 and 1), the aux space (bank 2) and the
sound RAM (bank 3) and is not touched.

* The spill pool is **video-memory addresses 0x800000 .. 0xffffff** (word index bit 21 set: die 0, 8 .. 16 MiB, its whole upper half; die 1 is not used): two halves of
  `2^SP_BITS` records of 128 bytes, one half a picture in turn (the TA toggles at each `TA_LIST_INIT`; the render of the picture before reads the other half while the next
  picture's TA writes). **`SP_BITS` = 15 (a parameter of `gpu_ta`): 32,768 records a picture = 4 MiB, 8 MiB in all**; 15 is the most the 16-bit record index holds
  ({parity, 15-bit count}). 14 would be 16,384 records (2 MiB) a picture, 13 8,192 (1 MiB). Stage 8 needs 1,400 records of it, the biggest picture seen in any capture
  (4P battle demo, 7,700 triangles) fewer than 2,000: a drop is practically impossible, and when it comes the TA stops accepting triangles as a full pool does.
* Nothing the game can address reaches it: the CPU side of `dc_vram_arb` ties address bit 23 to 0, and the 64-bit view (textures, the converter) never uses it.
* Bandwidth: a spilled record is the same 16-beat write and 12 + 4-beat read as any other; the spill is only used in a picture that fills the game's pool. Pictures that
  fit never touch it (JSR snapshot 13, 40 M clocks: 10.58 pictures/s, 83.5 ms build phase, identical for night-final, the macro off and the macro on).

## 3. Design

* **Address.** `vm_*_addr` of `gpu_top`, `dc_vram_arb`, `dc_top`, `dc_sys`, `dc_pocket`, `dc_vmem` is `[23:3]` now (bit 23: the spill pool), whatever the macro: with the
  macro off the bit is a constant 0 from the source and Quartus removes it. `dc_vmem`: `j_idx` / `p_idx` are 22 bits, `b_addr = {1'b0, p_idx}`.
* **The tag.** The record's address in 32-byte units is `{sp, blk[15:0], 2'b01}` (tag bit 18 = spill; the tag was 24 bits with bits 23:18 always 0, and the ISP's tag buffers keep
  the extra bit: their RAM is 59 bits wide instead of 58). Ordering by tag (pre-sorted translucency) is preserved: the spill records come after the game's, in the order written.
  `tsp_front`: the parameter cache's tags are 19 bits (`RW`); `gpu_olw`: the record cache's tag has the spill bit too (a game's pool may start anywhere, the spill's block
  numbers may equal a game's).
* **The object list.** An entry is `{12'b0, sp, 3'b0, blk[15:0]}` (bit 19 = spill; the volume ends use bits 18:16 and are untouched, links and ends use bits 31:30).
* **The TA** (`gpu_ta.sv`). `lim_i` is the game's limit as before, except in the shared pool: there the game's pool is given up **`SP_RES` x 256 blocks (4: 1,024 blocks = 128 KB) before the
  lowest block of the lists** (`next_opb`): the lists have to go on growing while the spill pool fills (every record adds entries), and `nb_ok` stops them at the last record of the
  game's pool. When `itp >= lim_i` (`reach`) a record goes to the spill pool: block `{par, spn[SP_BITS-1:0]}`, `spn` counts them (reset at `TA_LIST_INIT`), `itp` stays (it keeps
  being the lists' limit and `TA_ITP_CURRENT`). A triangle is dropped only when `reach` and the spill pool is full (`spn[SP_BITS]`).
  **The reserve against the capacity:** every spilled record adds about one entry (4 bytes) to the lists (stage 8: 5.2 KB for 1,400 records, 3.7 bytes a record); a full spill pool
  of 32,768 records at one entry each is 128 KB, so the reserve was raised with the pool (32 KB held 8,192 records): 1,024 blocks. A picture of big triangles (several tiles each) needs
  more entries than records and loses entries in the tiles that ask for a new block (`nb_ok`) when the reserve is used up, as a full pool did before. The reserve is wasted memory only
  in the sense that the game's records go to the spill pool 128 KB earlier.
* Non-shared layouts (the lists grow up, a gap between the areas): the spill starts at the game's `TA_ISP_LIMIT`.
* **OV_SOFT removed.** `gpu_ta` lost the parameter, `ov_lvl`, `ov_hit`, `ov_soft`, `zone_r`, `hard_r`, the level-to-exponent tables and the `ed <= ov_e` compare, and `tb_frame` the
  counters that read them. The macro-off build is the tree before chuchu2's soft overflow: it is **not** bit-identical to night-final (night-final has `OV_SOFT = 1` by default)
  but to night-final with `OV_SOFT = 0` (section 4).

## 4. Verification

* Frame bench (section 1): stage 1 snapshot 88 and stage 8 snapshot 25, 0 differing pixels, all records kept, `nb_fail` 0.
* Macro off against night-final with `OV_SOFT = 0` (its default edited): video memory after the run and the render clock counts byte-identical on both pictures (`cmp`), and the
  whole-core `quartus_map` identical (27,426 ALUTs / 23,482 registers at the entity table, 18,734 ALMs, 1,660,012 block memory bits).
* `sim/gpu` `make tasp SP=3` (a pool of 8 records a picture: it fills in a short picture), `SP=5`, `SP=15` (the chip's): `tb_ta` against `ta_model.h` (the model has the spill pool,
  `TA_SPILL`, `TA_SP_BITS`, `TA_SP_RES`): seeds 1 - 24 of each PASS (191 records in the spill pool over the 24 seeds of SP=3, 954 of SP=15; records dropped when it is
  full); `make ta`, `make tan` PASS.
* `tools/gpu_mutations.txt`, 8 mutations of the spill (`ta_spill_*`: the flag stuck, the entry's bit missing, the spill never used, never full, the parity, the counter, the reserve): 12 of 12
  caught (with the 4 of the pool).
* `tools/spill_check.sh` with `MUT` (stage 1, snapshot 88; with the 128 KB reserve 800 of its records are in the spill pool): the walker's `bsp` stuck at 0 (35,255 pixels), the front's tag without
  bit 18 (36,646), `dc_vmem`'s bit 21 dropped on the short and on the long write (35,255, 44,814) are caught; the record cache's tag without the spill bit is **not** (0 pixels, also with the
  odd picture parity: a spill block and a game block of the same number would have to be listed by the same tile; the bit is for layouts where that happens).
* `sim/mem` `tb_vmem`: a long write at 0x800400 and another at 0x000400 read back apart (a mutation of `dc_vmem`'s long write is caught); PASS.
* `tools/regress.sh quick`: REGRESSION PASS. The CPU is untouched.

## 5. Area (whole Pocket core, `tools/area_map.sh`, synthesis only)

| | ALMs (estimate) | ALUTs (entity table) | registers | block memory bits |
|---|---|---|---|---|
| night-final (OV_SOFT on) | 18,748 | 27,446 | 23,488 | 1,660,012 |
| OV_SOFT removed, macro off (= night-final with `OV_SOFT = 0`, same netlist) | 18,734 (-14) | 27,426 (-20) | 23,482 (-6) | 1,660,012 |
| `TA_SPILL` (SP_BITS 15, reserve 1,024 blocks), no OV_SOFT | 18,774 (+26 on night-final, +40 on the line above) | 27,487 (+41, +61) | 23,528 (+40, +46) | 1,662,092 (+2,080) |

So the net is **not a saving**: removing OV_SOFT frees 14 ALMs (its zone was a compare of two small numbers and a level counter), TA_SPILL costs 40: `gpu_ta` +39 ALUTs (the 16-bit spill counter, the
16-bit record-index mux, the reserve subtract, the extra address bit through the FIFO), `tsp_front` +7, `isp_tile` +4 (the tag bit), `dc_vram_arb` +3, `gpu_olw` +1; the other entities' +/- 5 is the
map's placement noise. The block RAMs that grow are the TA's record FIFO (84 -> 85 bits) and the ISP's tag buffer (58 -> 59 bits): the same number of M10K at these widths (the fit of section 6 has 268 of 308 RAM blocks; there is no fit of the same configuration without the macro to difference it with).

## 6. The test fit (no sound, for the Pocket)

`NO_AUDIO=1 MACROS_ADD="TA_SPILL" VQM_REUSE=/tmp/dc-night-vqm-o1/sh4_cpu.vqm tools/prof_fit.sh spu "FPUSHARE FPUOV" 27011 27012` (commit c25f6a4): no sound (the stub keeps the current address at 0),
no CD-DA, no pad macros, VMU / Maple fix / TP8 as in the tree, CPU with FPUSHARE and FPUOV. Seed 27011: 17,028 ALMs (92 %), 268 of 308 RAM blocks, worst slack of the 16 analyses +0.086 ns;
seed 27012: 17,042 ALMs, +0.070 ns. (The first build of the branch, with the 1 MiB pool and OV_SOFT: 27001 and 27002 at 17,087 and 17,058 ALMs, -0.153 and -0.392 ns: not clean.)
Kit `~/pocket-bitstreams/dreamcast-spill-test-27011` (with `spill-test-info.txt`); not installed on any SD card.

## 7. Files

`rtl/gpu/gpu_ta.sv`, `gpu_olw.sv`, `tsp_front.sv`, `gpu_top.sv`, `rtl/soc/dc_vram_arb.sv`, `dc_top.sv`, `dc_sys.sv`, `dc_pocket.sv`, `rtl/mem/dc_vmem.sv`; `sim/gpu/ta_model.h`, `tb_ta.cpp`, `Makefile`
(`tasp`; `tas` and `-GOV_SOFT` gone); `sim/mem/tb_vmem.sv`, `sim/soc/frame_top.sv`, `snap_top.sv` (address widths), `tb_frame.cpp` (the OV_SOFT counters gone); `tools/spill_check.sh`,
`tools/gpu_mutations.txt`, `tools/macros.sh`, `tools/pool_table.sh`; `docs/macros.md`, `docs/chuchu.md` (section 8 marked superseded).
