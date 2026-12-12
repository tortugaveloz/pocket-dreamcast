# The VMU core: the Dreamcast Visual Memory Unit of a game, on its own (2026-12-11)

A separate openFPGA core (`tortuga.DreamcastVMU`) that is only a VMU: the Sanyo LC86 CPU with its timers, the 48 x 32 LCD and its four icons, the eight keys, the piezo buzzer
and the 128 KiB flash, running the VMU's own firmware (the 64 KiB ROM, which the user supplies) and its mini-games. You pick a Dreamcast game in the core's Game slot with the **same
.json files the Dreamcast core uses**, and the core loads and saves that game's memory card, `<game>.vmu`. The Dreamcast core only gets one extra data slot in its `data.json` (id 23, `.vms`, deferred; the memory card slot 21 is shared, see 3.1) and its game JSON generators write the card line. Everything is in `vmucore/`
(RTL `vmucore/rtl`, benches `vmucore/sim`, tools `vmucore/tools`, test programs `vmucore/tests`, package `vmucore/pkg`, Quartus pieces `vmucore/pocket`).

## 1. Status

| | |
|---|---|
| CPU, timers, base timer, interrupts, port 3, XRAM, work RAM, flash program protocol | in RTL (`rtl/vmu_core.sv`, `vmu_dec.sv`), equal to the reference model (`sim/lc86_iss.h`) cycle by cycle |
| Real firmware, American v1.05 and Japanese v1.04 | boot in the model and in the RTL **in lockstep** (clock wizard, main menu, a game started from flash): 32 s of VMU time, 227,000 machine cycles, every register and RAM compared every cycle |
| Games | 127 `.vms` files (Dream Explorer collection): 118 start from flash on the real firmware, the LCD equals an independent emulator's at the end of 45 s for 105 of 127 (the rest are animated, see 7) |
| Video | 200 x 180 (the Pocket's 1600 x 1440 / 8), LCD at 4 x, icons, 3 colour schemes; frame equal to an independent rendering |
| Audio | the buzzer's square wave as 48 kHz samples |
| Card | `.vmu` loaded at start, formatted when empty, written back when the core is quit (the Dreamcast core's mechanism) |
| VMU game (`.vms`) named by a JSON | installed on a new card (blocks, directory, FAT: byte for byte what `tools/vmu_mkcard.py` writes), an existing card is loaded as it is: section 3.2 |
| Quartus | `tools/vmu_build.sh`: see 8 |
| **Not tested on a Pocket** | everything that needs the Pocket: see 9 |

## 2. The firmware file (the VMU's boot ROM)

The VMU has a 64 KiB mask ROM inside its LC86 chip with the firmware: the clock, the file manager, the game launcher, the Maple link. **It is not in this repository and is not
in the core**: the core reads it from the SD card, like the Dreamcast core reads the console's boot ROM.

* **What**: a raw dump of the ROM, exactly **65,536 bytes**. Two versions are known: American v1.05 (md5 `322054c6d7b7ea5fd0388eee7b636fb0`, CRC32 `0xC825003A`) and Japanese v1.04
  (md5 `1c75e99bdc6d88a855da1ce212c2b38a`, CRC32 `0x8E0F867A`). Both run on this core (same boot, same menu, same games; the VMU is region free).
* **Usual names**: `american_v1.05.bin` and `japanese_v1.04.bin` (as the collection the user has names them); other tools call them `vmu_bios.bin`, `bios.bin`, `vmu_rom.bin`.
* **Where**: copy it to the SD card as **`/Assets/dreamcast/common/vmu_bios.bin`** (rename it: the name is fixed in the core's `data.json`, slot "VMU BIOS", id 30). The Pocket asks for the file
  when it is not there.
* **How to get it**: the user supplies a dump of the ROM of a VMU he owns (the firmware is Sega's and is not distributed here, nor is a download pointed at). The repository has no
  firmware and none of it is derived from it.
* **Open or clean-room replacement**: there is none that runs on real LC86 hardware; searched (libElysianVMU, VeMUlator, DreamDash, the Dreamcast-side BIOS projects).
  libElysianVMU and VeMUlator avoid the ROM with *high-level emulation*: software that stands in for the firmware's entry points. That does not map to this design: the menu,
  the clock and the file manager are the firmware. This repository's own test firmware (`tests/vmu_test_rom.s`) is clean-room and exercises the hardware without Sega's code
  (it shows a counter and the keys on the LCD, beeps, programs a flash page and starts a program in flash); it is what the benches use when no real ROM is present.
* An unsupported ROM is simply run: the core does not check the file's identity (the size must not exceed 64 KiB).

## 3. SD card layout, game picker, saves

```
/Cores/tortuga.DreamcastVMU/            the core's package (kit)
/Platforms/dreamcast.json               (the Dreamcast core's, the same file)
/Assets/dreamcast/common/vmu_bios.bin   the firmware (section 2)
/Assets/dreamcast/tortuga.DreamcastVMU/ <game>.json  : copies of the Dreamcast core's  /Assets/dreamcast/tortuga.Dreamcast/*.json   (only the .json files)
/Saves/dreamcast/common/<game>.vmu                    the card of <game>, 128 KiB: THE SAME FILE for the Dreamcast core and this core (3.1)
```

**No JSON of its own.** The Game slot (`data.json` id 63, `parameters 0x12`) lists the `.json` files of the core's own asset folder: APF fixes an instance JSON to the core-specific
folder (docs: "bit 1 must be set"), so the folder is `tortuga.DreamcastVMU`'s, not `tortuga.Dreamcast`'s. The files themselves are used as they are: copy them (a plain
copy of `*.json`; their `data_path` and file names point into `/Assets/dreamcast/common/`, which both cores share). The JSON has to name the memory card (slot 21: 3.1): `tools/make_disc_json.py` and the converter of `web/` write that line now; `tools/add_card_slot.py <folder>` adds it to JSONs made before.

**Slots the Dreamcast JSONs name.** A JSON of `make_disc_json.py` names ids 0 (boot ROM), 1 (flash), 2..16 (disc tracks), 20 (track table) and, in kits with the card, may rely on 21 / 22.
APF's documentation does not say what happens to an id the core's `data.json` does not declare, so this core **declares all of them** (`tools/check_vmu_pkg.py` compares the two
`data.json` files) and marks the ones it does not use `deferload`: the Pocket does not load them (a 2 MiB boot ROM, a disc image) but only reports id and size; `required` is false. The ones
it uses:

| id | name | what |
|---|---|---|
| 63 | Game | the instance JSON (same as the Dreamcast core's) |
| 30 | VMU BIOS | `vmu_bios.bin`, common folder, 64 KiB at bridge address `0x00300000` (the ROM) |
| 21 | Memory card | nonvolatile, extension `vmu`, up to 128 KiB at `0x00220000` (the flash), parameters `0x20` (bits 1 and 2 clear, bit 5 = fill with `0xFF` if there is no file), **named by the instance JSON**: `{"id": 21, "filename": "<game>.vmu"}` |

**The card file is the Dreamcast core's card file**: a raw 128 KiB image, block *n* at `n * 512` (`tools/vmu_blank.py`), loaded in the bridge byte order the Dreamcast core uses.
**One card for both cores (measured on the Pocket, 2026-12-11).** The card of a game is `Saves/dreamcast/common/<game>.vmu`, read and written by the Dreamcast core and by this core alike. It takes two things,
both in the packages and in the JSON, nothing in the bitstreams:

* **`"parameters": "0x20"` for the "Memory card" slot (id 21) in BOTH cores' `data.json`** (the Dreamcast core's was `0x26`, this core's first `0x24`). `tools/check_vmu_pkg.py` fails if they differ.
* **the game's instance JSON names the card**: `{"id": 21, "filename": "<game>.vmu"}` among its `data_slots` (with `data_path` empty, as the tools write it for a region's games). Then the Pocket puts the
  file in `Saves/<platform>/common/` under that name, as it does for the arcade cores that name their `.sav` in the JSON (jotego's NVRAM slot: parameters `0x100`, `"filename": "pang.sav"`, file in
  `Saves/jtpang/common/pang.sav`).

How it was found (what did not work, so nobody tries again): with `0x24`/`0x26` the save is *cloned from slot 0*: bit 2 means "name and **path** of slot 0's file + this slot's extension", and slot 0 is the instance JSON,
which lives in the core's own folder (`Assets/dreamcast/tortuga.DreamcastVMU/VMU/Tetris.json`), so the card went to `Saves/dreamcast/tortuga.DreamcastVMU/VMU/Tetris.vmu` (the sub-folder included) and each core had a
folder of its own. With bits 1 and 2 clear and the name in the JSON, the card landed in `common/` (ChuChu: the original card, loaded and written back byte for byte; Crazy Taxi, which had none: created blank in
`common/`, none anywhere else). Bit 1 of `parameters` does not select the save's folder in this setup. Mirlo64 and Mirlo64 Enhanced share their saves differently (a normal ROM slot 0 in `common/`: the clone rule gives `common/`).
A JSON without the id 21 line, or a core with another value, falls back to a card of its own in the core's folder (copy it by hand to move it). A game whose JSON has a non-empty `data_path` (`make_disc_json.py` without
`--region`) gets its card under that path.

**A game with no card yet** (the Dreamcast core has not created one): the loader fills the slot with `0xFF` (parameter bit 5); `vmu_fmt` finds no format mark (the first word of block 255 is not
`0x55555555`) and writes the system blocks of an empty card (directory 241-253, FAT 254, root 255: the same bytes as the Dreamcast core's own format and `tools/vmu_blank.py`, checked by
`sim/tb_fmt.cpp`) before the CPU starts. The core writes the data table's size entry (`0x20000`) so that the file is written on quit even when none was loaded, and the Dreamcast core finds a
valid card afterwards. A card that has the mark is not touched. Reading back: the Pocket reads the slot through the bridge when the core is quit; `vmu_sys` answers a read of the window
with the flash word one clock after the address (the dual-port RAM's other port), well within APF's four clocks.

### 3.2 Choosing a VMU game by its `.vms` file

Two ways, both through the one mechanism the Pocket is known to handle (an instance JSON picked in the Game slot):

1. **A Dreamcast game's JSON that also names a VMU game.** `tools/make_disc_json.py ... --vmu-game Game.vms` adds `{"id": 23, "filename": "Game.vms"}` to the JSON it writes (and copies the file into the
   game's folder, which goes to `/Assets/dreamcast/common/<game>/`; a warning if it is over 64 KiB). Without the option nothing changes: the JSONs already made stay valid (tested). The Dreamcast core ignores
   id 23 (its `data.json` declares it `deferload`, so the Pocket never loads it; appended last, so no other slot's place moves: `tools/check_slots.py`). The converter in `web/` only gained the card line (id 21).
2. **A stand-alone VMU game.** `tools/make_vms_json.py <folder of .vms> --root <SD>/Assets/dreamcast` writes, for each game, `tortuga.DreamcastVMU/VMU/<name>.json`
   (`{"instance": {"magic": "APF_VER_1", "data_path": "", "data_slots": [{"id": 21, "filename": "<name>.vmu"}, {"id": 23, "filename": "VMU/<name>.vms"}], "memory_writes": []}}`) and copies the game to `common/VMU/<name>.vms`; its card is `Saves/dreamcast/common/<name>.vmu`. In the core's Game
   slot the user opens the folder `VMU` and picks the game. (The firmware is not named: it is the core's own required slot.) It skips what cannot work and says why: over 64 KiB, or a file whose first 16
   bytes are printable text (a data file, whose VMS header is at offset 0; a game starts with code and has its header at 0x200). Names are the file's (a character FAT cannot hold becomes `_`).

In both cases the **card is `Saves/dreamcast/common/<name in the JSON's id 21 line>.vmu`** (3.1) and the rules are: **the card does not exist** (the Pocket fills the slot with `0xFF`, no format mark at
block 255): the core installs the game on a new card; **the card exists** (it has the mark): it is loaded as it is and the `.vms` is ignored, whether the card has that game or not (a Dreamcast game's card named
like the game, a card that already holds the game, a card of a different game). A game named but a card that exists is therefore never modified; to replace a card's game delete the `.vmu`.

**Hardware.** The `.vms` arrives in data slot 23 (`VMU game`, extension `vms`, up to 64 KiB, bridge address `0x00240000`, loaded when the JSON names it). `vmu_sys` keeps it in a 64 KiB staging RAM (52 M10K) and
counts the words written. Because the Pocket's load order of the slots is not documented (the staging does not depend on it), the decision is taken once everything is loaded, in `vmu_fmt`: the root block has no
mark and the staging RAM has data, then it copies the blocks `0 .. n-1` (n = ceil(size / 512)) into the flash, writes directory entry 0 (type 0xCC, copy flag 0, first block 0, 12-character name, date, n, header offset 1),
the FAT chain 0 -> 1 -> ... -> n-1 -> 0xFFFA, and the rest of the system blocks as for an empty card. The name is the first 12 bytes of the VMS header (at 0x200 of the file) with every byte outside
`0x20..0x7E` replaced by a space (the core has the file's bytes, not its name); a file with no word at those offsets gets spaces. The date is the blank card's (1998-11-27 00:00:59: the core has no calendar).
`tools/vmu_mkcard.py` writes exactly the same bytes (its name and date rules were made equal to the hardware's) and `sim/tb_fmt.cpp` compares the two, all 131,072 bytes, for the user's games and for synthetic
files (1 byte, 100, 512, 513, 0x20B, 0x20C bytes, headers with bytes outside ASCII, 127 blocks + 5 bytes, 64 KiB): `tools/test_vms_install.sh`.

**Limits and odd files.** More than 64 KiB (128 blocks): the Pocket does not load the slot (`size_maximum`), so the card is formatted empty and the game is not installed (the tools refuse such files; the format
allows 200 blocks, the staging RAM 128). No valid header: the core does not read it (only the name comes from it); a file that is not a game still gets installed as one, so the tools skip files that look like
data files. A data file (type 0x33) is not installed as such (`vmu_mkcard.py --data` makes one on a card for tests). A name with characters outside ASCII is fine for the JSON and the card's file name (the file
system holds it); the directory name inside the card is ASCII (the sanitising above). If the staged game is damaged the BIOS' file manager lists it and refuses to start it, as it would on a real VMU.

**Why not a plain file selector for `.vms` (considered first).** A data slot with extension `vms` and the "user reloadable" bit appears in the core's menu and opens the browser in the platform's `common` folder (or the core's),
but (a) the card's file name is built from the file chosen in slot 0, the Game slot, and **loading another slot later does not rename it** (measured on a Pocket with MIRLO64's Transfer Pak slots, 2026-10-30: the save kept
the slot 0 name), so a game picked this way would share one card with whatever the Game slot holds; (b) the Game slot must hold an instance JSON (bit 4: "a JSON loaded into this slot is treated as an instance",
first slot only), so a `.vms` cannot be the Game slot's file; whether a non-JSON file in such a slot would be passed to the core as data (extensions `["json","vms"]`) is not documented and could not be tried here.
The JSON route needs one small file per game but uses only what is proven (the Game slot's picker, `data_path`, a data slot named by the JSON, the card named from the JSON). That subfolders of the Game slot's
folder are browsable (`VMU/`) is assumed (the Pocket's file browser lists folders); if not, `make_vms_json.py`'s output can be copied next to the Dreamcast JSONs (the JSON's own folder does not matter).

**Making a card to try the core without the Dreamcast core**: `tools/vmu_mkcard.py out.vmu --game Game.vms [--data File.vms ...]` builds a 128 KiB card (the game from block 0, type `0xCC`,
header offset 1; data files from block 199 down, type `0x33`) from `.vms` files. A `.vms` game file starts with the interrupt vectors and code (JMPF at 0, vectors at 3, 0xB ... 0x4B) and
has its VMS header (title, icon) at 0x200.

## 4. What the core is (the hardware it implements) and where each fact comes from

Sources used, and what each gave: **Marcus Comstedt's VMS pages** (mc.pp.se/dc/vms: instruction set, SFR list, flash file system); **libElysianVMU** by Falco Girgis (MIT; its code was read for the
behaviour the pages leave open: flash program state machine, timers, base timer, interrupt priorities, reset values, buzzer; none of it is copied); **the BIOS disassembly**
`gyrovorbis/vmu-bios-disassembly` (read only, to see how the real firmware uses the registers); **a C emulator by Dmitry Grinberg whose CPU core derives from MAME's lc8670.cpp**
(supplied by the user, run locally as an independent oracle, never copied: section 6); **Dmitry Grinberg's "VMU Hacking" page**
(dmitry.gr: every opcode byte is valid; `LDF` / `STF` are undocumented opcodes 0x50 / 0x51 and `STF` only works from ROM; flash is two 64 KiB pages, `FPR` (0x154) bit 0 selects the page for
`LDF`; the ROM/flash switch is `NOT1 EXT,0` followed by `JMPF` and takes effect when the `JMPF` executes; a game must start at block 0 and be contiguous, directory header offset 1; the stack is
bank 0, ascending, unchecked; the work RAM is reachable only through `VRMAD`/`VTRBF`; flash writes are 128-byte pages; the firmware's flash routines are a jump table at ROM 0xE000, the
unrestricted page write at 0xE024) - all of it agrees with what is implemented; the page says nothing about oscillators, timers or the LCD that was not already known; and the Sanyo
LC8670 manual's facts as the above repeat them.

### 4.1 Instruction set (`vmu_dec.sv`, `lc86_iss.h`; the decoder is compared with the model's tables for all 256 opcodes)

256 opcodes, 1-3 bytes, all defined. `d9` = 9-bit direct address (opcode bit 0 is bit 8; for the bit instructions bit 4), `@Ri` = R0..R3: the pointer is the RAM cell `{IRBK1,IRBK0,i}`
(PSW bits 4:3) of the current bank and the target is that byte, plus 0x100 for R2/R3 (SFR/XRAM half). Operations: `LD ST MOV XCH ADD ADDC SUB SUBC AND OR XOR INC DEC` (direct, immediate, indirect), `ROL
ROLC ROR RORC`, `MUL DIV` (7 cycles; `B:ACC:C = ACC:C * B`, `ACC:C = ACC:C / B`, remainder in B; a division by zero gives `ACC=C=0xFF`, `B=C`, OV set), `PUSH POP`,
`BR BRF BZ BNZ BE BNE DBNZ BP BPC BN`, `JMP JMPF CALL CALLF CALLR RET RETI` (`a12` forms are opcodes 0x08-0x0F / 0x18-0x1F and 0x28-0x2F / 0x38-0x3F), `SET1 CLR1 NOT1`, `LDC`, and
`LDF STF` (flash). Cycle counts (1, 2, 4, 7) are Comstedt's. `BE`/`BNE` set CY when the left operand is lower. Flag formulas follow the reference emulators.

### 4.2 Memories

* ROM space 64 KiB: the firmware, or, when `EXT` bit 0 is 1, the first 64 KiB of the flash (the game). `LDC` reads the same space (`TR + ACC`).
* RAM: 2 banks of 256 bytes (PSW bit 1), the stack is always bank 0 (`SP` starts at 0x7F, grows up). 512 bytes work RAM through `VRMAD2:VRMAD1` and `VTRBF` (0x166) with auto-increment (`VSEL` bit 4).
* SFRs 0x100-0x17F (`vmucore.md` 4.3), XRAM 0x180-0x1FF: three banks (`XBNK` 0, 1 = upper / lower half of the LCD, 2 = icons at 0x181-0x184), 12 of every 16 addresses exist.
* Flash 128 KiB = 256 blocks of 512 bytes; `LDF` reads it all (page = `FPR` bit 0), `STF` programs it (below). 202 of the device's 308 M10K blocks hold ROM + flash + the rest.

### 4.3 Registers and peripherals (as modelled; every register not listed stores what is written)

`ACC PSW B C TRL TRH SP PCON IE IP EXT OCR`, Timer 0 (`T0CON T0PRR T0L T0LR T0H T0HR`: prescaler of 256-T0PRR machine cycles, two 8-bit or one 16-bit counter with reload), Timer 1
(`T1CNT T1LC T1L/T1LR T1HC T1H/T1HR`, 8-bit pair or 16-bit, one tick a machine cycle; the pulse output on P1.7 = the buzzer), the base timer (`BTCR`, 14-bit counter on the 32.768 kHz quartz:
flag 1 every 0x4000 ticks = the half-second tick, flag 3 at the rate selected by `BTCR` bits 7, 5:4, `ISL` selects the quartz / cycle / T0 prescaler as clock), ports `P1 P3 P7`
(P3 = the keys, active low; P7.1 = battery good = 1, P7.0 = 5 V from a controller = 0: always standalone), `MCR VCCR XBNK` (LCD), `FPR` (flash), `VSEL VRMAD1 VRMAD2 VTRBF`, `I01CR I23CR ISL`
and the serial / Maple registers (`SCON0/1 SBUF0/1 SBR 0x160-0x162 VLREG`: plain registers; there is no link). Reset values: SP 0x7F, P1FCR 0xBF, P3INT 0xFD, ISL 0xC0, VSEL 0xFC, BTCR 0x41, P7 0x02
(the hardware manual's, as both reference emulators use); the rest 0.

Interrupts: sources T0L (vector 0x13), base timer (0x1B), T0H (0x23), T1 (0x2B), P3 (0x4B); a source is requested when its flag and its enable are both set (the firmware clears the flags); `IE`
bit 7 enables, `IP` sets high / low priority, a low handler can be preempted by a high one, a request is taken at an instruction boundary, entry pushes the PC (low byte first) and takes
2 machine cycles; `RETI` leaves the instruction after it uninterruptible, as does a write to `IE`, `IP` or `PCON`. `PCON` bit 0 HALT stops the CPU (peripherals run, an interrupt wakes it),
bit 1 HOLD stops everything (a key wakes it). `INT0`..`INT3` (external) have no source here.

**Flash program protocol** (the firmware's routine, observed in the disassembly and in both emulators): from ROM code (`EXT` bit 0 = 0) set `FPR` bit 1, then three `STF`s: 0xAA at 0x5555, 0x55 at
0x2AAA, 0xA0 at 0x5555 (address in `TRH:TRL`, data in ACC); clear `FPR` bit 1; the next 128 `STF`s write 128 consecutive bytes (the first address must be 128-aligned; `FPR` bit 0 is address
bit 16), after which the state returns to idle. Any other sequence resets the state. The model and the RTL store the byte as given (erase and AND-ing are not modelled: the real chip
erases the page as part of the program). `LDF` reads at once, so the firmware's wait loops (DQ7 / DQ6 polling) see the value immediately.

**EXT**: `EXT` bit 0 selects flash (1) or ROM (0) for instruction fetch and `LDC`. A write that changes it is followed by the next instruction being fetched from the old source when that
instruction is a `JMPF`, and the new source applies when that `JMPF` has executed: this is the `NOT1 EXT,0 / JMPF` sequence the firmware's entry points and the games' stubs use to move
between ROM and flash (tested: `sim/tb_sys.cpp`, `tests/selftest.s`, and the whole firmware).

### 4.4 Clocks and timing

The CPU runs a machine cycle every 12 or 6 (`OCR` bit 7) periods of the oscillator `OCR` selects: bits 5:4 = 00 the RC oscillator, 10 the 32.768 kHz quartz, 01 / 11 the 6 MHz ceramic one.
After reset: RC, /12. The firmware sets `OCR = 0xA3` (quartz / 6 = 5,461 machine cycles a second) in standalone mode; games usually run on that, many on the RC oscillator
(Shenmue, Soul Calibur and others set the RC with /6) and a few switch. **RC frequency**: the Sanyo data sheet / MAME / the oracle emulator use **600 kHz**, libElysianVMU **879,236 Hz** (it
says so; no measurement is cited). A game running on the RC oscillator runs 1.47 times faster with the second figure. The core defaults to 600 kHz and has an option "RC clock" (Core settings)
for the other. Compared with the oracle (RC = 600 kHz), Shenmue and Soul Calibur's LCD are identical at 45 s; with 879 kHz they were not (section 7).

`vmu_clk` derives the strobes from the Pocket's 74.25 MHz with two phase accumulators. At most 1 MHz (6 MHz / 6) that is at least 74 clocks per machine cycle; the sequencer needs at most about
45 (`o_overrun` flags a violation, never raised in any test). One machine cycle: the peripherals advance one step, then the CPU executes at once and waits `cycles - 1` strobes (the model
`mc()` in `lc86_iss.h`).


### 4.5 What the first hardware test showed (2026-12-11, kit `vmucore-s1`)

On a Pocket the core starts, shows the firmware's menu and runs; three things were wrong and one was learnt:

* **The "LCD colour" setting did nothing.** The framework swaps the bytes of every bridge word when the core sets `bridge_endian_little` (it must, for the files), so the value 1 the Pocket writes
  to `0x10000100` arrives as `0x01000000`; `core_bridge_cmd.v` swaps it back for its own registers (its `bridge_wr_data_in`), and the settings of `core_top.sv` read bits 1:0 of the raw word, always 0.
  `rtl/vmu_settings.sv` now takes the value from either end of the word (it is 0..2, so the two readings cannot be confused); `sim/tb_sys.cpp` writes the setting both ways and compares the frame
  with the independent rendering for the three palettes. **The Dreamcast core's own "Stick" / "D-pad" settings (`core_top.sv`: `stk74 <= bridge_wr_data[1:0]`) read the raw word too, so they probably never change
  either** (not tested).
* **The date wizard at every start.** The firmware's RAM is not kept and it asks for the date after every cold start. New: a clock preset. The Pocket sends its date and time once at start (host command
  `0x0090`: `rtc_date_bcd` 0xYYYYMMDD, `rtc_time_bcd` 0x00HHMMSS); `vmu_core` keeps them and, the first time the ROM is about to execute `LD 0x031` at `0x02AF` (the firmware's test of "date set": the same
  bytes and address in the American v1.05 and the Japanese v1.04 ROMs), writes into RAM bank 0 the values the wizard would have left: BCD date and time at `0x10-0x16`, binary year (16 bits), month, day,
  hour, minute, second at `0x17-0x1D`, half-second 0, leap-year flag, `DateSet = 0xFF` at `0x31`, year / 4 at `0x50-0x51`. The firmware then goes straight to its main menu and its own tick keeps the clock
  running (verified in the model and in lockstep with the RTL with both ROMs: `tools/vmu_regress.sh`; the clock reads 14:30:42 after 17 s from 14:30:25). The option "Clock" (Core settings: Pocket's clock /
  Ask at start) restores the wizard. The time is a few seconds behind the Pocket's (the firmware starts about 3 s after the Pocket sent it).
* **A saved card came back damaged ("System error 70", files missing).** The Pocket reads the card back through the bridge when the core is quit, one word per `bridge_rd`
  strobe, and takes the word *after* the strobe while the address has already moved on: answering from the address the bridge shows (a clock or two later) returned the NEXT word, so every Quit
  Core wrote the card shifted by one word (found by comparing the saved files with `tools/vmu_blank.py`: shifts of +1, +2, +3 after one, two, three runs; the load itself was exact, checked with an
  on-screen overlay of the flash words, kit `vmucore-dbg1/2`). The root block moved by one word and the firmware's file manager failed its checks (0x70 = all three). `vmu_sys` now latches
  the word at the rising `bridge_rd`, as the Dreamcast core's loader does (`rtl/mem/dc_loader.sv`, whose saves are valid on the Pocket); `tb_sys` reads the whole card back with that protocol.
* Select Core (openFPGA > Console > Dreamcast > Change Core): the cursor starts on the first core (Dreamcast): press Down to pick DreamcastVMU. Both cores show the new bird icon.

### 4.6 Load Game and the startup beep (branch `load-game-vmu`, 2026-12-11)

**Load Game.** The Game slot (`data.json` id 63) keeps the name "Game" (the Pocket puts "Load " in front of the name of a reloadable slot: the entry reads "Load Game") and its parameters are
`0x193` (bit 0, user-reloadable, and bits 7 and 8, restart and full reload, added to `0x12`), the value that works in the Dreamcast core (measured on a Pocket, 2026-12-11: the entry is in the in-core menu
and picking another JSON restarts the core and boots the other game). With a full reload the FPGA is configured again and everything starts as at power-on, so no RTL is needed for it. As a backup for the
parameters that do not reload the bitstream (`0x13`, `0x93`: variants in the kit), the core also starts over by itself when the Pocket loads the slots again: `vmu_sys` takes `slots_done` falling
(core_top: the first data slot requested; `reset_n` low also drops it) as "a load starts":

* `running` falls, so the CPU, the clock generator and the 8-bit core are held in reset (`cpu_rst_n`); the formatter (`vmu_fmt`) is reset too (a load while it was working);
* the staging count of the `.vms` (`gw`) returns to 0 (a game staged for the last card must not be installed on the next one);
* a sweep of 521 clocks writes zero to the three RAMs (`ram`, `xram`, `wram`: the LCD frame buffer included) and the 128-byte SFR file of `vmu_core` (`clr`), so nothing of the last game is left: the next start
  is the FPGA's power-on state;
* when `slots_done` rises again the card is checked / formatted / a game installed (once, `started`) and the CPU starts, the clock preset is written again.

Verified with the real American v1.05 firmware (`tools/vmu_regress.sh`, whole-system bench `sim/tb_game.cpp` with `RELOAD_AT=30 GAME2_VMS=.. GAME2_CARD=..`: the slots are written again at VMU second 30
while Tetris runs): (a) Tetris on a new card, then MineSweeper's card: the flash equals the card file, the program runs from flash and the **LCD at the end is identical to a fresh start of MineSweeper**
(it was not identical with `running` not dropped: the RAM and the CPU state of the first game survived); (b) Tetris installed on a new card, then a new card with no game: the flash equals a freshly formatted
card (with the staging count not reset, Tetris was installed on it: 901 words differ). `tb_vmu` (lockstep RTL against the model) and the other benches are unchanged (`clr` is 0 there).
With `0x193` none of this is needed and nothing of it is in the way (the first start after a reload is a normal power-on start).

**Startup beep.** The firmware beeps when it starts (measured with the model and the RTL: American v1.05 turns the buzzer's output on at machine cycle 1048 (t = 0.109 s of VMU time) and off at cycle 12000
(2.11 s); Japanese v1.04 at 1136 and 12081; one tone, Timer 1's pulse on P1.7; no other sound until a game plays one). The core has a setting **Startup beep** (Core settings, `interact.json` id 4, address
`0x1000010C`, Off / On, **default On**, it was Off before v0.2) read by `vmu_settings` like the others (either end of the bridge word). With Off, `vmu_sys` keeps the buzzer silent from the reset until the first tone has ended
(or for the first 4096 machine cycles if no tone starts, or for at most 24,576 cycles of a tone that never ends): `bp` counts machine cycles (`mc`) from the reset, so a key click, an alarm or a game's sound
after that are never touched, and with On nothing is gated (the behaviour is exactly the earlier one). It applies at the next start (a restart by Load Game counts: the window starts at every reset of the CPU).
Verified with both firmwares (`tools/vmu_regress.sh`, `tb_game` with `BEEP=0|1`, `BEEP_WIN=3`): in the first 3 s Off gives 0 non-zero audio samples of 9000, On gives about 6,000 (the first at 0.109 s);
`tb_sys` (the clean-room test firmware) still hears its key-A tone after the window with the setting Off (the sound that follows is not gated).

## 5. The RTL

```
core_top.sv (pins, bridge, data table, keys, settings, PLL for video)
  vmu_sys.sv    bridge windows (card 0x220000, ROM 0x300000), format check, CPU reset until the card is ready
    vmu_clk.sv    74.25 MHz -> machine-cycle strobe + quartz tick count
    vmu_core.sv   sequencer (fetch 3 bytes, operand, execute, write), SFR file, timers, base timer, interrupts, flash, memories
      vmu_dec.sv    decoder
    vmu_fmt.sv    empty-card formatter, installs a staged .vms on a card with no mark
    (staging RAM: 64 KiB, the .vms of data slot 23)
    vmu_audio.sv  buzzer -> 48 kHz samples (box-filtered)
  vmu_video.sv  XRAM (second read port, own clock) -> 200 x 180 picture
```
One clock (`clk_74a`: the bridge's own, so no crossing for the bridge, the card or the keys); the video has its PLL (6.1875 MHz, 330 x 312 clocks = 60.09 Hz) and the audio the framework's `audio.sv`.
The ROM (64 KiB) and the flash (128 KiB) are four byte lanes each of inferred M10K (the flash as true dual-port RAM: CPU on one port, loader / read-back on the other), written by the bridge as 32-bit words.
Input: D-pad = the VMU's D-pad, **A = A, B = B, Select = Mode, Start = Sleep** (`input.json` names them). Video: LCD 4 x, `MCR` bit 3 and `VCCR` bit 7 turn it on, the icons (file, game, clock, flash) under it;
colours Green / Grey / Amber (Core settings). Audio: `P1DDR.7`, `P1FCR.7`, `P1.7 = 0`, T1 8-bit and running make the buzzer: low while T1L is below `T1LC`.

Area (Quartus 25.1, `tools/vmu_build.sh`): see 8.

## 6. Verification

All benches are Verilator, `tools/vmu_regress.sh` runs them (the ones that need the user's firmware are skipped without it).

| bench | what | result |
|---|---|---|
| `sim/tb_dec.cpp` | decoder = the model's length / cycle tables, 256 opcodes | PASS |
| `sim/tb_vmu.cpp selftest` | hand-written program (`tests/selftest.s` + flash side): ALU, MUL / DIV incl. the 24-bit and zero cases, calls, indirect addressing through IRBK, VTRBF auto-increment, the flash program protocol incl. the refused 129th byte, ROM <-> flash switching; RTL and model compared **after every machine cycle** (every register, counters, flags, RAM, XRAM, work RAM, the generic SFR store; the flash at the end) | PASS |
| `sim/tb_vmu.cpp random` | random programs (blocks of random instructions with forward-only branches, interrupts, timers, keys, quartz ticks, HALT/HOLD, resets when stalled), same comparison; 60 seeds x 150,000 machine cycles, **all 256 opcodes executed** | PASS |
| `sim/tb_vmu.cpp bios` | the real firmware, American v1.05 and Japanese v1.04, through the clock wizard, to the menu, a game started from flash (32 s of VMU time = 227,429 / 224,438 machine cycles) | PASS, no difference |
| `sim/tb_fmt.cpp` | the formatter writes exactly `tools/vmu_blank.py`'s blocks (1,920 words) on an unformatted card and nothing on a formatted one | PASS |
| `tools/test_vms_install.sh` | with a `.vms` staged, an unformatted card becomes exactly `tools/vmu_mkcard.py`'s card (131,072 bytes), a card with the mark is not written at all: 10 synthetic files (edge sizes, non-ASCII headers) and 8 of the user's games | PASS, 18 files |
| `sim/tb_game.cpp` (whole system, **real firmware**, clocks 16 x) | the Pocket's sequence: firmware, card (0xFF words, no file), `.vms` through their windows, keys of the boot script: **new card + Tetris.vms**: game installed, the firmware starts it from flash, flash = `vmu_mkcard.py`'s card, LCD = the model's run of that card; **existing card (MineSweeper) + Tetris.vms staged**: card unchanged, MineSweeper runs, LCD = the model's | PASS |
| `tools/test_vms_json.sh` | `make_vms_json.py` (skips big files and data files, names, copies) and `make_disc_json.py --vmu-game` (slot 23 named, file copied, no change without the option) | PASS |
| `sim/tb_sys.cpp` | the whole core with the clean-room firmware: format, counter by base-timer interrupt, keys, buzzer, flash page programmed and read back through the bridge window, program run from flash, back to ROM, the video frame (36,000 pixels) = an independent C++ rendering | PASS |
| `tools/vmu_mutate.sh` | 27 deliberate bugs in the RTL (flag formulas, interrupt priority, IRBK, timer scale, STF count, EXT/JMPF, P3 polarity, VTRBF increment, ...) each must make a bench fail | see below |
| the local oracle | `testdata-local/oracle`: the user's C emulator's CPU core (derived from MAME's lc8670, BSD-3) built with a small driver of mine (the driver and the core are not committed): same firmware, same card, same key script (`tools/vmu_boot_script.sh`); the model's LCD equals its LCD at the main menu and for 105 of 127 games after 45 s | see 7 |

Mutations: **26 of 26 caught** (the two that survived the first run, the PSW parity bit and the port-3 polarity, got directed instructions in `tests/selftest.s` and are caught; two earlier ones
were caught by the added MUL / IRBK / VTRBF / page-length checks).

Games in lockstep (`tools/vmu_games_lockstep.sh`, American v1.05, 50 s of VMU time, keys pressed in the game, every register and RAM compared every machine cycle): **Tetris, SpaceInvaders, Sample,
MineSweeper, Shenmue, Soul Calibur, VirtuaCop, Snake: RTL = model, no difference** (up to 3.4 million machine cycles and 2.5 million instructions each: Shenmue and Soul Calibur run on the RC oscillator).

Why the model can be trusted: it was written from Comstedt's tables and libElysianVMU's behaviour, and then **confirmed by two independent implementations** it does not share code with: the real
firmware running on it behaves (it reaches its menu, sets the clock, lists and launches games), and the MAME-derived oracle shows the same screens. What the benches cannot show is the exact timing of
interrupts against instructions (a cycle or two): both emulators order those events differently from each other and from the chip.

## 7. Games

`tools/vmu_survey.sh bios dir 45`: each `.vms` is put on a card (`vmu_mkcard.py`), the firmware is run through the clock wizard (A x5 at 2 s steps, Right, A), MODE (game icon), A, and the LCD at 45 s is compared with the oracle's
(`tools/oracle_compare.sh`, `tools/frame_match.sh` for animated ones). 

| firmware | games started from flash | stay in the menu | LCD identical to the oracle's at 45 s |
|---|---|---|---|
| American v1.05 | 118 of 127 | 9 | 105 of 127 |
| Japanese v1.04 | 118 of 127 | 9 (the same 9) | 108 of 127 |

* **Start and run, LCD equal to the oracle's** (examples): Tetris (three files), Tiny Tetris, Mine Sweeper (two), Breakout, Mega Man VMU Battle, Metroid, Marvel vs Capcom 2, Power Stone 2 and Mini, Shenmue,
  Soul Calibur, Virtua Cop, Chao Adventure 2, Card Captor Sakura (five), Alien Fighter / Shooter, 3D FPS, 4 Wins, Adventure VMU, Basketball, and about 85 more.
* **Start, LCD different at the sampling instant** (22 files: Bounce, Chao Adventure, Kill Hyman 3, Pier Solar, PopNVM (3), Puzzle, RotoZoom, Sakura Wars, **Sample**, Snake, Soul Calibur Text Adventure,
  Space Invaders, Tera, VMU Boxing, VMU Football, Mini Pac-Man and Pacman, VMU Vision): animated or random, so the two emulators are in different phases; Space Invaders' frame is found in the oracle's
  sequence 1.7 s later (`tools/frame_match.sh`). **Sample** (the Booyaka animation demo) waits for a key on a title screen: in the oracle the A that starts the game is still down when the game
  looks at the keys, in the model it is not (the firmware starts the game a little later), and one more A press in the model runs the animation: a difference of timing of the key, not of behaviour.
  The games that run on the RC oscillator (Shenmue, Soul Calibur) were different until the RC frequency was set to the data sheet's 600 kHz (the oracle's): with libElysianVMU's 879 kHz they run 1.47 times faster.
* **Stay at the menu** (the firmware does not start them: 5-Pin Bowling, Kill 'em All (2 files), Sound3, Star Wars (2), Time Shooter (2), Until Death): the same in the oracle and with both ROMs; not investigated
  (the game files' headers, or something the firmware checks that `vmu_mkcard.py` does not write).
* Not tried: keys beyond the short scripts (no one plays a game here); sound (the buzzer's drive is checked, not listened to); the games of the disc image `VMU Juegos.gdi`.

## 8. Quartus

`tools/vmu_build.sh [seed] [tag]` stages `vmucore/` + the platform and bridge files of `pocket/` (unchanged) in `/tmp/vmu_build` and runs synthesis, fit, timing and bitstream. A fit starts only when `free -g`
shows 10 GB available and at most 4 `quartus_fit` run (the script checks). 

| build | ALMs | registers | M10K | DSP | worst setup / hold slack | note |
|---|---|---|---|---|---|---|
| `vmu_build.sh 1 final` (kit s1, **not installed anywhere**) | 2,358 of 18,480 (13 %) | 3,069 | 202 of 308 (66 %, 1.63 Mbit) | 1 (the 16 x 8 multiplier) | setup +2.417 ns (clk_74a), hold +0.119 ns; all 16 analyses clean | synthesis about 2 min, fit about 3 min, one seed |
| `vmu_build.sh 1 rdfix` (kits s2 to s4, the same bitstream, md5 of `vmu.rev` reversed `3918f15b`; **installed on the test Pocket**) | 2,702 of 18,480 (15 %) | 3,362 | 2,154,496 of 3,153,920 bits (68 %) | 2 | setup +7.562 ns, hold +0.120 ns; all 16 analyses clean | the 64 KiB `.vms` staging RAM, the clock preset and the settings added to the first build |

The memories dominate: ROM 64 KiB + flash 128 KiB (a few percent of the ALMs are the CPU and its peripherals). The design is 74.25 MHz on one clock: slack is large. `tools/vmu_kit.sh <build dir> <kit dir>` makes the kit from a build (package + `vmu.rev` + the timing summary and the install check).

## 9. What needs the Pocket, what is not done

* **Tried on a Pocket (2026-12-11, kits `vmucore-s1` to `s4`)**: the core loads and runs the firmware (200 x 180 picture, keys, File mode); the **LCD colour** setting works
  (the framework byte-swaps the setting word, fixed in `vmu_settings.sv`); the **date wizard is gone** (clock preset from the Pocket's RTC); the **card**: load exact, **read-out at Quit exact** (the saved card of
  ChuChu / Sonic is byte-identical to the original; before the fix every quit shifted it by one word: 4.5); File mode lists the saves of ChuChu and Sonic; a new card is formatted and a game installed (`.vms`:
  Tetris boots; its card is byte-identical to `tools/vmu_mkcard.py`'s); the **card is shared with the Dreamcast core** (3.1: ChuChu run with both cores on `Saves/dreamcast/common/` leaves it byte-identical, no card in
  either core's own folder). Core icon: the Mirlo bird (greyscale; the spiral on the platform page is the platform's logo).
* Not tried on a Pocket: the audio path (the Dreamcast core's `audio.sv`: no sound test), the sleep state of the Pocket (`sleep_supported` is false: the card is saved on quit only) and the firmware's own sleep
  (Start = Sleep), the RC clock option and the "Clock: ask at start" option, the games that need A+B or other keys beyond what Tetris showed, the nine `.vms` that stay at the menu even in the oracle (list in 7),
  `.vms` games of more than one block (Tetris is 7 blocks; the installer is tested up to 128 blocks in simulation only), the Dreamcast core's own Stick / D-pad settings (they read the raw bridge word like the LCD colour
  did: probably broken, not part of this work), `make_disc_json.py --vmu-game` with the Dreamcast core.
* Tried on a Pocket for the `.vms` mechanism (kit `vmucore-s2`, 2026-12-11): the Game slot's browser opens the `VMU/` folder, the game (id 23) is loaded from `common/VMU/`, a new card is created with the game (Tiny Tetris boots; the card the Pocket saved is byte-identical to `tools/vmu_mkcard.py`'s), the second start loads the card as it is. Not tried: the Dreamcast core with the new `deferload` id 23 and `0x20`, a Dreamcast game's JSON with `--vmu-game`.
* Not modelled: the Maple / serial link (a VMU in a controller; P7.0 is 0, so the firmware always runs standalone: no "plugged in" mode, no VMU-to-VMU copy), the external interrupts INT0-INT3, the
  T0 external-clock input, the LCD contrast / refresh-rate bits (the screen is always shown at full contrast), flash erase timing (a page write is instantaneous), the exact beeper frequency response.
* The sleep (HOLD) state is implemented (Start = Sleep, a key wakes) but not tried with the real firmware's sleep.
* Not done: sleep states of the Pocket (`sleep_supported` false: the card is saved on quit only), a VMU-shaped frame art, the high-level replacement firmware (see 2).
* Pace: the real VMU's machine cycle on the quartz is 5.46 kHz; the model's `mc()` ordering differs from the chip's by up to a cycle against the timers, which no test can see.

## 10. Licences and what is not in the repository

Not committed (all under `testdata-local/`, excluded from git): the firmware ROMs, the game files, the C emulator (cpu.c is BSD-3 from MAME, main.c is non-commercial with credit to dmitry.gr; neither is
copied, and the driver `oracle_run.c` is local), the gyrovorbis disassembly, libElysianVMU (MIT) which is only read. The repository has: the model and RTL written for this core, the assembler, the clean-room
test firmware and test programs, the tools.
