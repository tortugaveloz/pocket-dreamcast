# The memory card, the flash and their saves (branch `vmu`, 2026-12-08)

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

## Area: the blocker (measured 2026-12-08)

The design is at the device's limit: `origin/main` (c2b0bcc) fitted with the nightly configuration (`tools/nightly.env`, CPU netlist cached) takes
**18,228-18,256 ALMs** (seeds 2001-2004; 18,272 for the recorded seed 841) and the Fitter fails above roughly 1,848 LABs, i.e. about 18,300 ALMs
for this design (every failure says "requires 1855-1874 LABs, device has 1848"). With the changes of this branch:

| build | synthesis (ALUTs / registers) | fits, 8 seeds each | result |
|---|---|---|---|
| origin/main | 27,552 / 23,803 | 18,228-18,256 ALMs (4 seeds) | fits; timing: -0.64, -0.31, -0.10 ns and one incomplete (only seed 841 is recorded clean) |
| card + flash save + read port (first version) | 27,810 / 24,054 | 18,411-18,527 (seeds 2001-2008) | **8 of 8 fail** (1,865-1,874 LABs) |
| the same, slimmed (read port without the second copy of the word and address, the location echoed with 10 bits) | 27,756 / 23,972 | not fitted | |
| `VMU_OFF`: flash save only, no card | 27,681 / 23,940 | 18,320-18,419 (seeds 2011-2018) | **8 of 8 fail** (1,855-1,861 LABs) |

Where the +204 ALUTs of the full build go (per-entity synthesis, `tools/area_map.sh`-style, nightly configuration): the card +174 (`dc_maple` 326 -> about 470), the loader's read port
+55 before the slimming, `core_top` +34 (the 32-bit read-data mux between the command space and the loader: one LUT a bit), `dc_bmux` +142 with `dc_sdram` -111
(the Maple master and the loader's read master now have a variable "main RAM / aux" bit: a net +31), the rest noise of +-30.
Variants measured and not worth keeping: the card without its format sweep (the blank image would then have to be a file on the SD card) saves 9 ALUTs only.

What would make room (synthesis ALUTs of the cut, nightly configuration; none is taken because each changes what a game shows or how fast it runs, and
the project's rule is that the user decides): `ISP_NOSORT` (no translucent / punch-through layers) -239; `RSCALE` -31; `TP16` -26. The earlier rounds
(docs/area.md, docs/audio-cuts.md) already took every cut that changes nothing a game shows. The flash save alone needs about 130 ALUTs of that (about 85 ALMs),
the card another 75-100.

To build with the card (the default) or without it: `MACROS="... VMU_OFF"` (tools/pocket_build.sh). No kit was made: no fit of this branch
fits the device, so nothing was installed or copied anywhere.
