# The memory card, the flash and their saves (branch `vmu`, 2026-12-08 / 09)

**Status.** Both are implemented and verified in simulation. The whole Pocket build with both does not fit the device (see Area below): it is `VMU_OFF`, the
build with the flash save only, that fits at the same density as `origin/main`. Build options: default = card + flash save; `MACROS="... VMU_OFF"` = flash save
only (the kit script then drops the Memory card slot: `VMU_OFF=1 tools/pocket_kit.sh <build> <kit>`).

What persists on the Pocket, where the bytes live, how the Pocket gets them back, and what was measured. The card itself (commands,
format, area) is in docs/periph.md 1.2; the loader's read port is in docs/apf.md and rtl/mem/dc_loader.sv.

## What is saved

| What | Where it lives while the core runs | Data slot (data.json) | File on the SD card |
|---|---|---|---|
| the console's flash (settings, language, the flash chip's user blocks), 128 KiB | SDRAM aux space 0x200000 (the image the CPU reads and the chip model writes: dc_sys, docs/mem.md 3) | "Flash save", id 22, nonvolatile, address 0x00200000 | `/Saves/dreamcast/tortuga.Dreamcast/<Game slot file name>.fls` |
| the memory card (VMU, port A slot 1), 128 KiB | SDRAM aux space 0x220000 (dc_maple) | "Memory card", id 21, nonvolatile, address 0x00220000 | `/Saves/dreamcast/tortuga.Dreamcast/<Game slot file name>.vmu` |

`<Game slot file name>` is the instance JSON picked in the Game slot (for example `Sonic Adventure (USA).json` gives `Sonic Adventure (USA).vmu`): APF names
a nonvolatile slot's file from slot 0's with the slot's first extension (parameters bit 2) in the core's own folder (bit 1). So the card and the
flash settings are per game. Both slots are optional: with no file the card starts empty (the loader fills the slot with 0xFF, parameters bit 5, and the
core formats it at the first command: an empty, valid card for the BIOS and for games) and the flash is the factory image of the Flash slot
(`/Assets/dreamcast/common/dc_flash.bin`, as before: it is loaded first; a "Flash save" file, when there is one, is loaded over it at the same
address because the slots load in the order of data.json). The first time the core is quit (menu Quit, power off, sleep: the Pocket
writes nonvolatile slots on every core shutdown) the two files are created.

Slot ids: tracks keep 2..16, Boot ROM 0, Flash 1, Game 63, id 20 is the disc's track table (240p branch); the card is 21, the flash save 22 (the order in data.json matters: Flash save sits right after
Flash so that it loads over it; the Memory card is the last).

## How the Pocket gets the bytes back

* The data table (Pocket's BRAM, indexed by a slot's place in data.json, size at entry place * 2 + 1): the host writes the size of a file it loaded; a slot
  with no file has size 0 and would not be written back. `core_top` writes 0x20000 for both slots once the slots are loaded (`SLOT_FLASH_SAVE` = 3,
  `SLOT_VMU` = 20 (after the Track table, id 20); `tools/check_slots.py` compares these with data.json).
* On shutdown the Pocket reads each nonvolatile slot with bridge reads from the slot's address (bridge address 0x00200000 and 0x00220000, 32-bit words).
  The bridge gives the core until the next read strobe to drive `bridge_rd_data`. `dc_loader` therefore reads, at each rising `bridge_rd` in its
  window, the word at that address from the SDRAM (its read port is client 3 of `dc_bmux`: the loader) and holds the word on `bridge_rd_data`. The address
  crosses to the system clock with a toggle, the 64-bit beat is read, the half is selected, and a toggle brings it back.
* Cost in area: the read port is about 100 registers and a few dozen ALMs (see the fit table below). The flash needed no new hardware: the
  chip model (dc_sys: program, sector and chip erase, identity, the factory sector protected) already kept every write in the aux image.

## Verification

* `sim/mem` `make loader; build_loader/Vdc_loader <seed> [gap]` (tb_loader.cpp): the write path as before plus 5,700 random bridge reads of the flash and card
  windows (and of the main RAM window) against the array the beats went to, SDRAM model answering 4..39 clocks after a random ready. A strobe finds the
  word of the previous address on `bridge_rd_data`; the last word is read after a pause. Passes for a gap between strobes of 40 clk_74a or more (540 ns);
  with 30 or fewer the answer is late (as it must be): **the read-back is right if the Pocket's strobes are 540 ns or more apart**. The bridge's documented rate
  is "a few MB/s" (one word per about 1 us); this is not measured on the Pocket.
* `tools/sys_smoke.sh` (tests/soc/smoke.S on dc_sys, with the chip model): parts F (flash program/erase/read) and G (the card's memory information through
  dc_maple, dc_bmux and the SDRAM controller) and, new, a read-back of 2 x 128 KiB through the loader's read port after the program, compared with
  the chip's contents (flash and card, written by the program and the core's format).
* `sim/soc` `make maple` (tb_maple.cpp, `tools/vmu_blank.py` image): the card against a model written from the reference emulator's and KallistiOS's answers (device info,
  memory information, block read / write in four phases, formatted empty card equal to the reference's blocks 241-255, clock, screen, errors): seeds 1-10 pass;
  `tools/maple_mutate.sh`: 10 of 10 mutations caught.
* sim/maple_eq (the area-equivalence bench of the controller-only host) was retired: the host now has a second unit and answers as 0x21.
* BIOS boot simulation (`sim/soc` `make bios`, `MAPLE_LOG=1 TMUSKIP=60 FLASH=<dc_flash.bin>`, the owner's boot ROM): the BIOS reaches its Maple scan at cycle 93.9 M and
  asks every port's main unit for its device info (0x20, 0x60, 0xA0, 0xE0) and then polls port A's condition; it does not ask unit 0x01 in the first
  100 M clocks (the memory card screens come later), so the BIOS's own probe of the card is **not** exercised in simulation.
* `tools/regress.sh quick`: REGRESSION PASS (the CPU is untouched; run for completeness). `tools/sys_smoke.sh` seeds 1-4: PASS with the read-back.

## Not verified (needs the Pocket)

* The save files' names and folder (APF docs, not tested), that the Pocket flushes both slots, that the order of loading puts the flash save over the factory flash,
  the data-table index rule, the read-back's timing on the bridge, a game's save screen, the BIOS memory-card screen.

## Area (measured 2026-12-08, redesign of the same day)

The design is at the device's limit. `origin/main` (c2b0bcc), nightly configuration (`tools/nightly.env`, CPU netlist cached): synthesis 27,552 ALUTs / 23,803
registers; fits of **18,228-18,256 ALMs** (seeds 2001-2004: three fit but none closes timing, -0.64 / -0.31 / -0.10 ns; the fourth needs 1,849 LABs of 1,848;
only the recorded seed 841, 18,272 ALMs, is clean). A fit fails when it needs more than 1,848 LABs, which for this design is about 18,28x ALMs
(`ALMs unavailable due to LAB input limits`: about 290 ALMs of the 18,480 are lost to packing at this density).

Synthesis ALUTs of the branch (whole Pocket build, `/tmp` map-only runs, per entity in `area_*.txt`; +-30 of chaos between runs that change nothing in an entity
(`dc_onchip` went 361 -> 393 with no change in it) makes a single number a guess, so the differences below are of the totals):

| build | ALUTs | registers | vs main |
|---|---|---|---|
| origin/main | 27,552 | 23,803 | |
| first version of this branch (card + flash save, `dc_maple` as of 2026-11-30) | 27,810 | 24,054 | +258 |
| + loader read port without the second copies, bridge_rd_data folded into core_bridge_cmd, one card counter, bmux halves, Maple's two stored registers dropped | 27,740 | 23,839 | +188 |
| `VMU_OFF`: flash save only (controller-only host `dc_maple_ctl.sv` = main's), the same other changes | 27,575 | 23,777 | +23 |
| + the flash chip's program and erase share one beat register (`dc_sys`) | 27,546 | 23,764 | -6 |
| + DAR2 and the G2 trigger select of `dc_dma` accepted and not kept: **flash save only, final** | 27,489 | 23,723 | **-63** |
| the same with the card (`VMU_OFF` off): **card + flash save, final** | 27,693 | 23,785 | **+141** |

`dc_maple` alone (standalone `quartus_map`, area): card host 555 ALUTs / 262 registers, controller-only host 349 / 206 (the ctl host without the two registers
that were dropped: main's is 326 in the whole build). What the card's parts cost inside the 555: the format sweep of an empty card 59, block read 25, memory
information 19, the screen and clock answers 12, block write 4; the rest (about 436) is the host with its counters. A card is **+190 ALUTs of the +213**
(flash path +23).

What changed in the redesign:

* One 15-bit counter `ca` is the card's word for the format sweep, memory information, block read and block write (was: a base + word adder, a block-write counter,
  an 11-bit format counter and two address multiplexers), the result address is the write counter (no `recv`, no adder), consecutive descriptor words
  are read with an incrementer: 57 registers fewer in `dc_maple`.
* `dc_loader`: the read port holds only the 32-bit word (the address is the bridge's own bus: it keeps its value until the next access, and the answer is due before
  that), no toggle back: 121 registers -> 39.
* The loader's window is selected inside `core_bridge_cmd`'s output multiplexer (a 3:1 mux per bit still fits one ALUT): no 32-bit mux in `core_top` (was +34).
* `dc_bmux` (`DUP`): the high half of a write beat is the low half's for the masters that send one word in both halves (flash writes, Maple's card, the loader).
* `MAPLE_SPEED` (0x80) and the DMA protection (0x8C) of Maple were registers that only stored what was written (64 flip-flops and their byte-merge logic, -27 ALUTs): the host
  now accepts the writes and reads 0. The BIOS and KallistiOS only write them (the BIOS boot simulation wrote them four times in 33 M clocks and read them never).
* Registers that only stored what was written and were never used (in the whole build, not only in Maple): `MAPLE_SPEED` / the DMA protection (64 flip-flops),
  `DAR2` of the DMAC and the G2 trigger select (40): the writes are accepted, a read gives 0. Only the boot code and KallistiOS write them.
* The flash chip model (`dc_sys`) kept two 14-bit beat registers (erase, program) and a 14-bit end register: one register and a 2-bit sector kind now
  (a program never runs during an erase: the chip takes no write while it is busy).
* The card host as a separate file: `VMU_OFF` instantiates `dc_maple_ctl.sv` (main's host) so that a build without the card pays nothing for it.

Fits (nightly configuration, 8 at a time):

| build | seeds | ALMs | LABs needed (1,848 available) | clean |
|---|---|---|---|---|
| first version, card + flash save | 2001-2008 | 18,411-18,527 | 1,865-1,874 | 0 |
| the same with `OPTIMIZATION_MODE AGGRESSIVE AREA` (4 seeds; main with it: 18,298 / 18,319, 1,851 and 1,856 LABs) | 2021-2024 | 18,373-18,450 | 1,851-1,867 | 0 |
| card + flash save after the redesign (round 1) | 2101-2108 | 18,368-18,452 | 1,858-1,867 | 0 |
| fitter options on the same: `ALM_REGISTER_PACKING_EFFORT HIGH`, `FITTER_AGGRESSIVE_ROUTABILITY_OPTIMIZATION NEVER`, `PHYSICAL_SYNTHESIS_MAP_LOGIC_TO_MEMORY_FOR_AREA ON` | 2111-2112 each | 18,439-18,477 | not better | 0 |
| flash save only (`VMU_OFF`), before dropping Maple's two registers | 2201-2208 | 18,279-18,376 | 1,850-1,860 | 0 |

## On the cleaned tree (branch `night-vmu`, 2026-12-11)

The 21 commits above were ported onto the macro-cleaned tree (`night`, a20133d: ChuChu TA fix, FPUSHARE, RGB480I, CDDA). `VMU_OFF` is one of the kept macros
(docs/macros.md, `tools/macros.sh`): no macro = the card and the flash save (data slots 21 "Memory card", the last one, and 22 "Flash save", right after "Flash");
`MACROS="VMU_OFF"` = the flash save only (`VMU_OFF=1 tools/pocket_kit.sh ...` drops the Memory card slot from the kit's data.json). The ids 2..16 (disc tracks),
20 (track table) and 63 (Game) are untouched; the place of the Memory card in data.json is 20 (`SLOT_VMU`), the Flash save's 3 (`tools/check_slots.py`).
`tools/sys_smoke.sh` part G (the card's device info, sender 0x21) fails in a `VMU_OFF` build, as it must (exit 62).

Synthesis (`tools/area_prof.sh`, map only, the nightly configuration; the totals of the whole Pocket build):

| build | ALUTs | registers |
|---|---|---|
| `night` a20133d | 27,279 | 23,498 |
| + card + flash save (default of this branch) | 27,403 (+124) | 23,480 (-18) |
| `VMU_OFF`: flash save only | 27,161 (-118) | 23,419 (-79) |

## ChuChu Rocket! "No VMU found" (2026-12-11, branch `vmu-debug`)

Cause: the Maple host ended the command list at any descriptor word with bit 9 set. ChuChu's list (seen in the reference emulator and in a snapshot of the game
on this RTL) is `[cmd 9 to 0x20] [5 words 0x00000700 (pattern 7, NOP)] [cmd 1 to 0x01] [cmd 1 to port B, C, D (last)]`: the host stopped at the first NOP, so
the card (and ports B-D) never got the device request and the game found no memory card. Fix in `dc_maple.sv` and `dc_maple_ctl.sv`: a descriptor with pattern
(10:8) other than 0 is one word, nothing is sent, the next descriptor is the next word, and the list ends only at bit 31. Verified: `make maple` seeds 1-10 (new
"game probe" part: lone words between frames, a list ending in a lone word, noisy and blank 0xFF card); the same bench fails 12 checks on the old RTL; the ChuChu
snapshot (`tb_snap` `MAPLE_LOG=1` now prints each request, its answer's header word and the descriptors of each list) answers `cmd 1 to 0x01` with `0x1c010005`.

## The memory card's save in the shared common folder (2026-12-11)

The "Memory card" slot (id 21) has parameters 0x24 (bit 1, "core specific", off): its `.vmu` goes to `Saves/dreamcast/common/<game>.vmu`, shared with the core `tortuga.DreamcastVMU`
(branch `vmucore`), instead of `Saves/dreamcast/tortuga.Dreamcast/`. The existing `.vmu` files were copied to `Saves/dreamcast/common/`. The flash save (id 22, 0x6) stays per core.
A kit built from an older commit carries 0x26 in its data.json: `sed -i 's/"parameters": "0x26"/"parameters": "0x24"/'` on the Memory card entry before installing (the fit scripts take pocket/pkg from the commit they were started on).
