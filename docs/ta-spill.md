# TA_SPILL: the tile accelerator's overflow pool (2026-12-11, branch `ta-spill`)

ChuChu Rocket's Puzzle 1P stage 8 "Lots of mice" needs 7,889 parameter records (128 bytes each) and 27,648 bytes of object-list blocks: 1,041,792 bytes
against the 855,168 of the game's pool (docs/chuchu.md): 22 % too much. The graceful overflow (`OV_SOFT`, chuchu.md section 8) drops the smallest triangles of
the last records and leaves 221 pixels wrong (by its own count). **With the macro `TA_SPILL`, when the game's pool is full the TA keeps writing its records
to memory the game cannot see, and the ISP and the TSP read them back through the same tag path: no triangle is dropped.**

## 1. Result

Frame bench (`tools/spill_check.sh`: the GPU alone on `dc_vram_arb` + `dc_vmem` + the two timed PSRAM models, release GPU parameters, `PASSES=4`), pixels of the
320 x 240 picture that differ from the picture with no limit at all (`tools/ta_nolimit.py`: records and lists in free video memory):

| picture | records | night-final (OV_SOFT) | TA_SPILL |
|---|---|---|---|
| stage 1, snapshot 88 (the worst: 6,491 records, 856,448 bytes with the lists' blocks) | 6,491 | 46 | **0** |
| stage 8, snapshot 25 (7,889 records, 1,041,792 bytes) | 7,889 (5,757 with OV_SOFT) | 1,568 | **0** |

(The chuchu2 notes count 29 and 221 differing pixels for the same pictures with another pixel measure; the same run read by `tools/spill_check.sh`'s measure gives 46 and
1,568. The first pass of a picture, before OV_SOFT's level has adapted, is far worse: stage 8 pass 1, 36,617 pixels.) Stage 8 with TA_SPILL: no triangle dropped on any pass
(`ov_lvl` stays 0), 7,889 records, 1,400 of them in the spill pool, the lists' blocks use 5.2 KB of their 32 KB reserve, the render of stage 1 snapshot 88 takes 3.96 M clocks instead of 3.93 M (it draws 123 more triangles).

## 2. Where the spill pool is, and why that is safe

The video memory of this core is **not in the SDRAM**: it is the two PSRAMs (`dc_vmem`, `rtl/mem/psram.sv`): 2 chips x 2 dies of 16 MiB side by side, one memory of 32-bit
words addressed by 23 bits (word bit 22 = the die). The console's 8 MiB is word index < 2^21 of die 0. `dc_vmem` fed the controller `{2'b00, 21-bit index}`; the rest
of the PSRAMs (24 MiB: die 0 above 8 MiB, the whole of die 1) was unused (only megabyte 0 of die 0 is touched: the controller's calibration words at 0x40; the
`psram` controller's `x_*` port is tied off). The SDRAM holds main RAM (banks 0 and 1), the aux space (bank 2) and the sound RAM (bank 3) and was not touched.

* The spill pool is **video-memory addresses 0x800000 .. 0x9fffff** (word index bit 21: die 0, 8 .. 10 MiB): `2 x 8,192` records of 128 bytes, two halves, one a picture in
  turn (the TA toggles at each `TA_LIST_INIT`; the render of the picture before reads the other half while the next picture's TA writes). 1 MiB for a picture.
  `SP_BITS` (a parameter of `gpu_ta`, 13) sets the size; 14 would be 2 MiB a picture (address bit 14 of the record index, `eblk`).
* Nothing the game can address reaches it: the CPU side of `dc_vram_arb` ties address bit 23 to 0, and the 64-bit view (textures, the converter) never uses it.
* Bandwidth: a spilled record is the same 16-beat write and 12 + 4-beat read as any other; the spill is only used in a picture that fills the game's pool. Pictures that
  fit never touch it (JSR snapshot 13, 40 M clocks: 10.58 pictures/s, 83.5 ms build phase, identical for night-final, TA_SPILL off and TA_SPILL on).

## 3. Design

* **Address.** `vm_*_addr` of `gpu_top`, `dc_vram_arb`, `dc_top`, `dc_sys`, `dc_pocket`, `dc_vmem` is `[23:3]` now (bit 23: the spill pool), whatever the macro: with the macro
  off the bit is a constant 0 from the source and Quartus removes it (whole-core `quartus_map` of macro off against night-final: identical, 27,446 ALUTs / 23,488 registers at the
  entity table, 18,748 ALMs and 1,660,012 block memory bits in the report). `dc_vmem`: `j_idx` / `p_idx` are 22 bits, `b_addr = {1'b0, p_idx}`.
* **The tag.** The record's address in 32-byte units is `{sp, blk[15:0], 2'b01}` (tag bit 18 = spill; the tag was 24 bits with bits 23:18 always 0, and the ISP's tag buffers keep
  the extra bit: their RAM is 59 bits wide instead of 58). Ordering by tag (pre-sorted translucency) is preserved: the spill records come after the game's, in the order written.
  `tsp_front`: the parameter cache's tags are 19 bits (`RW`); `gpu_olw`: the record cache's tag has the spill bit too (a game's pool may start anywhere, the spill's block
  numbers 0 .. 16383 may equal a game's).
* **The object list.** An entry is `{12'b0, sp, 3'b0, blk[15:0]}` (bit 19 = spill; the volume ends use bits 18:16 and are untouched, links and ends use bits 31:30).
* **The TA** (`gpu_ta.sv`). `lim_i` is the game's limit as before, except in the shared pool: there the game's pool is given up **256 blocks (32 KB) before the lowest block of the lists**
  (`next_opb`): the lists have to go on growing while the spill pool fills (every record adds entries), and `nb_ok` stops them at the last record of the game's pool. When
  `itp >= lim_i` (`reach`) a record goes to the spill pool: block `{par, spn[SP_BITS-1:0]}`, `spn` counts them (reset at `TA_LIST_INIT`), `itp` stays (it keeps
  being the lists' limit and `TA_ITP_CURRENT`). A triangle is dropped only when `reach` and the spill pool is full (`spn[SP_BITS]`); `hard_r` (the graceful overflow's trigger) and
  its zone (the last 256 / 512 / 1,024 records of the **spill** pool) follow that. The 32 KB reserve is more than the lists use (stage 8: 5.2 KB for 1,400 records); a picture
  whose lists need more than the reserve loses entries in the tiles that ask for a new block (`nb_ok`), as a full pool did.
* Non-shared layouts (the lists grow up, a gap between the areas): the spill starts at the game's `TA_ISP_LIMIT`.

## 4. Verification

* Frame bench (section 1): stage 1 snapshot 88 and stage 8 snapshot 25, 0 differing pixels. Macro off: video memory after the run and the whole log (clock counts) byte-identical to night-final.
* `sim/gpu` `make tasp SP=3` (a pool of 8 records a picture: the pool fills in a short picture), `SP=5`, `SP=13`: `tb_ta` against `ta_model.h` (the model has the spill pool, `TA_SPILL`):
  seeds 1 - 24 of each PASS, 8 .. 16 records in the spill pool and records dropped when it is full; `make ta` seeds 1 - 3 as before.
* `tools/gpu_mutations.txt`, 8 new mutations (`ta_spill_*`: the flag stuck, the entry's bit missing, the spill never used, never full, the parity, the counter, the reserve): 12 of 12 (with the 4 of the pool)
  caught (`MUTROOT=... tools/gpu_mutate.sh`).
* `tools/spill_check.sh` with `MUT`: the walker's `bsp` stuck at 0 (571 pixels), the front's tag without bit 18 (833), `dc_vmem`'s bit 21 dropped on the short and on the long write (571, 1,578) are
  caught on stage 1; the record cache's tag without the spill bit is **not** (the game's blocks 0x200 .. of this layout never share a cache tag with spill blocks 0 .. 150; the bit is for layouts that put the records low).
* `sim/mem` `tb_vmem`: a long write at 0x800400 and another at 0x000400 read back apart (a mutation of `dc_vmem`'s long write is caught); PASS.
* `tools/regress.sh quick`: PASS. JSR snapshot 13 (above). The CPU is untouched.

## 5. Area (whole Pocket core, `tools/area_map.sh`, synthesis only, no macro of docs/macros.md besides TA_SPILL)

| | ALMs (estimate) | ALUTs | registers | block memory bits |
|---|---|---|---|---|
| night-final | 18,748 | 27,446 (entity table) | 23,488 | 1,660,012 |
| macro off | 18,748 | 27,446 | 23,488 | 1,660,012 (identical) |
| `TA_SPILL` | 18,782 (+34) | 27,511 (+65) | 23,532 (+44) | 1,662,092 (+2,080) |

By entity: `gpu_ta` +43 ALUTs, `isp_tile` +6 (the extra tag bit), `tsp_front` +7, `gpu_top` +9, `dc_vram_arb` +3, `gpu_fbread` +5, `dc_onchip` +5 (placement noise of the map: the changes are
in the entities above). The block RAMs that grow: the TA's record FIFO 84 -> 85 bits and the ISP's tag buffer 58 -> 59 bits: the same number of M10K (3 and 12 at these widths); the fit
confirms.

## 6. Files

`rtl/gpu/gpu_ta.sv`, `gpu_olw.sv`, `tsp_front.sv`, `gpu_top.sv`, `rtl/soc/dc_vram_arb.sv`, `dc_top.sv`, `dc_sys.sv`, `dc_pocket.sv`, `rtl/mem/dc_vmem.sv`; `sim/gpu/ta_model.h`, `tb_ta.cpp`, `Makefile`
(`tasp`); `sim/mem/tb_vmem.sv`, `sim/soc/frame_top.sv`, `snap_top.sv` (address widths); `tools/spill_check.sh`, `tools/gpu_mutations.txt`, `tools/macros.sh`; `docs/macros.md`.
