# Peripherals around the CPU: Maple, the SH-4's on-chip blocks, GD-ROM

Everything here sits behind `dc_sys`'s **peripheral bus**: 32-bit registers, zero wait (a one-clock strobe `p_sel`, the read word
in that clock; a block with a RAM behind it answers a clock later and `dc_sys` takes the word a clock after the strobe).
`dc_top` sends the accesses it does not decode to `ext_*`; `dc_sys` routes them (docs/mem.md 3). Sources are public only
(no emulator code, no Sega documents): where a source is missing the block says so.

## 1. Maple (`rtl/soc/dc_maple.sv`)

Holly's Maple host: registers at `0x005F6C00-0x005F6CFF`, a DMA engine that walks the command list in main RAM, and one device,
a standard controller on port A. Sources: Marcus Comstedt's Maple page (<http://mc.pp.se/dc/maplebus.html>: descriptor, frame
header, codes, device info, address bits) and KallistiOS `kernel/arch/dreamcast/{include/dc/maple.h, include/dc/maple/controller.h,
hardware/maple/{maple_queue,maple_irq,maple_init_shutdown,maple_utils,controller}.c}` (registers and values software writes,
the words of a descriptor, the raw condition and its polarity, the DMA end event). Checked against those files on 2026-11-13.

| Register | Offset | Built |
|---|---|---|
| DMA address | 0x04 | read/write, 32-byte aligned physical address of the first descriptor |
| trigger select | 0x10 | bit 0 stored; only the software trigger exists (starting by V-blank is not built) |
| enable | 0x14 | bit 0 |
| state | 0x18 | write 1 (with the bus enabled) starts, write 0 stops; bit 0 reads 1 while the DMA runs |
| speed / timeout | 0x80 | stored |
| DMA protection | 0x8C | stored (the range is not enforced) |

Not built: 0x84, 0x88, 0xE8 (not in the sources read), the light gun, the V-blank trigger, any timing of the wire (an answer
is written as soon as the host side has read the frame), CRC, ports B-D (unless the build has the macro `PADS`, docs/ports.md: then ports B, C, D each have a controller, no sub-unit) and sub-peripherals other than port A's memory card (a frame to them gets
0xFFFFFFFF, "no response"). The DMA end is ISTNRM bit 12 (`ASIC_EVT_MAPLE_DMA` 0x000C); bit 13 (error) is never raised.

**Descriptor** (little-endian words): word 0 = parameter words (7:0), port (17:16), pattern (10:8: 0 = a frame; any other
value is a lone word, nothing sent, and the next descriptor is the next word: NOP 7 (games put five of them between frames: ChuChu Rocket!), the light gun's 2 and 3,
reset 4; the list goes on unless bit 31 is set, as in the reference emulator; before 2026-12-11 a pattern with bit 9 set ended the list, so the frames after a NOP were
never sent and a game's memory card probe never reached the card), last (31); word 1 = result address; word 2 = frame header (command 7:0,
recipient 15:8, sender 23:16, parameter words 31:24); then the parameter words. The answer (recipient = the request's sender,
sender = the unit's address): header word `{words, sender, recipient, code}` then data.

**The controller** (`di_byte` is the device info of a standard controller as KallistiOS parses it): command 1 -> code 5 and 28
words: function `0x01000000` (as the little-endian word software reads), function data `0xFE060F00` (buttons B A Start and the
d-pad, X Y, the two triggers and the first stick: the capability bits of `controller.h`), area 0xFF, connector direction 0, the
name "Dreamcast Controller", the licence string, power 0x01AE / 0x01F4; command 9 with function `0x01000000` -> code 8, three
words: the function, then the raw condition `{ltrig, rtrig, buttons}` (buttons **active low**: KallistiOS inverts them) and
`{joy2y, joy2x, joyy, joyx}` (centre 0x80, no inversion by the driver); commands 3 and 4 -> acknowledge (7); another function ->
-2; another command -> -3. The inputs (`pad_*`) are the Pocket's controller mapped to the console's bits (APF stage).
The product name and licence text are the strings real controllers report (public in KallistiOS-era documentation of the
device info); the area code 0xFF and the power values are from memory of the same documents, **not checked** against a source
file in this session.

### Verification

`tests/soc/smoke.S` part G on `dc_sys`: three descriptors (device info, condition with known buttons / triggers / sticks, a frame
to an empty port), the DMA end seen in ISTNRM bit 12 and the state bit down, every answer word compared; seeds 1-8. `SYS=1 tools/soc_mutate.sh`:
10 mutations of `dc_maple.sv` (`maple_*` in `tools/sys_mutations.txt`): 10 caught. Not verified: a real BIOS or game driver
(the sources give the order of the words, not a Holly reference), the registers 0x84/0x88/0xE8.

### 1.2 The memory card (VMU) in the controller's first slot (2026-11-30)

Port A's controller now carries a memory card in its first slot: unit address 0x01 (Comstedt: bits 7-6 port, bit 5 the main unit, bits 4-0 the
sub-units, bit 0 = slot 1). The controller answers every frame with the sender 0x21 (the main unit with bit 0: a unit in slot 1), which is how a
host learns the card is there (the reference emulator does the same).

* **What the card reports** (command 1, code 5): functions 0x0E000000 (storage, screen, clock: an official card; KallistiOS takes a card as
  official when function data word 0 is 0x403F7E7E), function data 0x403F7E7E / 0x00100500 / 0x00410F00 (clock / screen / storage: one partition,
  512-byte blocks, writes in 4 phases, reads in 1), area 0xFF, connector 0, "Visual Memory", the licence string, standby 0x007C, max 0x0082.
* **Commands** (words as the CPU reads them, little endian): 3, 4, 13 (KallistiOS's sync after a block write), 14 (set condition: alarm) ->
  acknowledge (7). 10 memory information: storage -> code 8, the function and the 24 bytes at 0x40 of the root block (block 255) (that is how
  the reference emulator answers a formatted card); screen -> 48 x 32 dots, one colour (0x02101F2F). 11 block read: storage -> code 8,
  the function, the location word, the 512 bytes; clock -> 2001-01-01 00:00:00 (the console clock's default, `aica_reg`), as
  {year 16, month, day} {hour, minute, second, 0}. 12 block write: storage -> 32 words at block x 512 + phase x 128, then 7; screen and
  clock writes are acknowledged and dropped. Another command -> -3 (0xFD), another function -> -2 (0xFE).
  The location word: partition 7:0, phase 15:8, block number high byte 23:16, low byte 31:24 (KallistiOS builds it this way; Comstedt gives the
  same bytes as a big-endian word); only the low byte is used (256 blocks).
* **Storage**: the card's 128 KiB are in the SDRAM's aux space at 0x220000 (after the flash image), reached through the Maple master of `dc_bmux`
  (`m_rd_aux` / `m_wr_aux`). Every transfer is one 32-bit word (a write puts it in both halves of the beat and enables its own lanes): a
  block read reads each of the block's 128 words and writes it as answer word 3 on, a block write reads each parameter word from main RAM and
  writes it into the card. The answers' constant words (both device infos, the screen and clock words, the empty card's root block and FAT
  words) are a 128 x 32 ROM in one memory block. Area (standalone fit, `tools/fit.sh`): 549 ALMs, 421 registers, 1 M10K, against 465 ALMs
  for the controller alone; a first version that moved 64-bit beats and kept the device infos as logic took 812.
* **Format**: before the first command to the card after a reset is answered, the root block's first beat is read; without the format mark
  (its first word, 0x55555555) the system blocks of an empty card are written: blocks 241-255 (1,920 words; directory 241-253 zero, the FAT with every block
  free but the directory's chain 253 -> 241 and blocks 254 / 255, the root with the mark, colours, a date and the layout). The user blocks
  are not touched. A card loaded from the Pocket's save is therefore kept as it is. `tools/vmu_blank.py` writes the same image as a file;
  its blocks 241-255 are byte-identical to the empty card of the reference emulator.
* **The Pocket**: data slot "Memory card" (id 21, `data.json`, nonvolatile, extension `vmu`, address 0x00220000, 128 KiB, a file named after the Game slot's;
  docs/vmu.md): the Pocket loads the card's save into the aux space before the core starts, and reads it back through the bridge when the core is quit
  (`dc_loader`'s read port, docs/apf.md; the size goes into the data table, `core_top`).

Verification: `sim/soc/tb_maple.cpp` (`make maple`; `build_maple/Vdc_maple <empty-card.bin> [+seed=N]`): `dc_maple` alone on a memory model with
random ready and latency: the controller's info and condition (sender 0x21), the card's info, memory information on a card of noise (the core
formats it: blocks 241-255 equal the reference, exactly 1,920 words written, user block 5 untouched), a block read, an absent sub-unit, unknown
command / function, the clock, a screen write; block writes of two blocks (four phases, one block with the phases out of order), the sync, the
blocks read back; then the same on a card loaded already formatted (no write before the first block write). Seeds 1-10 pass.
`tools/maple_mutate.sh` (`tools/maple_mutations.txt`): 10 mutations of the card's rules, 10 caught. `tests/soc/smoke.S` part G asks the card
for its memory information through `dc_sys` (the format and the read go through `dc_bmux` and the SDRAM controller's model): passes (sys_smoke).
Not verified yet: a game on the Pocket, the save file's name and its read-back on quit.

## 2. The SH-4's on-chip blocks (`rtl/soc/dc_onchip.sv`)

`sh4_top` has no TMU, INTC, SCIF, BSC, DMAC, CPG, RTC or UBC. `sh4_mem` now sends the accesses to `0xFF800000-0xFFFFFFFF`
out as uncached bus accesses (physical `0x1F800000-0x1FFFFFFF`, area 7), and `dc_onchip` answers them. The cache-block
registers at `0xFF00xxxx` (CCR, QACR) stay in `sh4_mem`. **This is a change of the CPU** (`rtl/sh4_mem.sv`, `e_onchip`): the
CPU regression (`tools/regress.sh quick`) was run after it, and the new path is exercised by `tb_soc` part H and
`tb_onchip`; a store to an on-chip register is a normal posted store (write buffer), a load an uncached word read.

Sources: Renesas SH7750 Group Hardware Manual (public), the sections on the TMU, INTC and SCIF.

| Block | Address | Built |
|---|---|---|
| TMU | `0xFFD80000` | TOCR, TSTR, TCOR0-2, TCNT0-2, TCR0-2: down counters, prescalers Pphi/4, /16, /64, /256, /1024 (Pphi = 50 MHz) and the RTC's clock approximated by /8192 of this clock; reload at underflow, UNF (bit 8) set, cleared by writing 0; UNIE (bit 5); interrupts TUNI0/1/2 (INTEVT 0x400/0x420/0x440) at the level in IPRA. **Not built**: channel 2's input capture (TCPR2 reads 0), external clock, the exact relation of the prescaler's phase to starting a channel |
| INTC | `0xFFD00000` | ICR, IPRA, IPRB, IPRC stored; only IPRA's TMU fields act. Holly's IRL interrupts and the TMU's compete in `dc_top` by level (the higher wins; the registered output) |
| SCIF | `0xFFE80000` | FSR reads TDFE and TEND set; the byte written to FTDR comes out on `tx_*` (a debug port); every other register keeps its value; nothing is received |
| BSC, DMAC, CPG, RTC, SCI, UBC | their blocks | registers that keep what is written (bytes, words, longwords) and read it back; **no function** (no DMA, no refresh, no clock change, the RTC does not count) |

The SH-4's DMAC (channel 2 into the tile accelerator, the way KallistiOS's `pvr_dma` is not: that uses Holly's own PVR DMA at
0x005F6800) and Holly's PVR / G2 / system-bus DMA engines are **not built**; their registers read as zero and ignore writes
(Holly's 0x005F6800 range goes to `ext_*`, which drops it).

### Verification

`sim/mem/tb_onchip.cpp` (`make onchip`): the block against a model written from the manual's description, random accesses (reads
as `dc_sys` does them, a strobe and the word a clock later), directed all-channels-underflow-together phases for the priority
rule; every interrupt output and register read compared every clock, 3 seeds of 300,000 clocks. 10 mutations
(`onchip_*` in `tools/mem_mutations.txt`), 10 caught. `tests/soc/smoke.S` part H runs TMU channel 0 to underflow through the
CPU's own loads and stores on `dc_sys`.

## 3. GD-ROM and the G1 bus (`rtl/soc/dc_g1.sv`, `dc_hstore.sv`)

**Sources.** The registers, bits and DMA sequence are KallistiOS's (`g1ata.c`, `g1ata.h`, `asic.h`: public, read 2026-11-13). The drive's side of
the protocol is not in any document that was found, so the owner allowed (2026-11-13) reading `zeldin/iceGDROM`, an open FPGA replacement for the drive
(GPL-3.0), **as a reference for behaviour**: `dc_g1.sv` is written from the facts below, not from that code, and what that firmware does is what an
emulated drive does, not necessarily what a real one does (unchecked against hardware).

**What is built**
* The ATA-style block `0x005F7018` (alternate status / device control), `0x5F7080` data (16-bit), `0x5F7084` error / features, `0x5F7088` interrupt
  reason / sector count, `0x5F708C` sector number, `0x5F7090/94` byte count, `0x5F7098` drive select, `0x5F709C` status (a read clears the interrupt) / command.
  The unit's status byte is in the sector-number register (disc type | 2; 6 with no disc).
* Commands: `0xA0` PACKET (interrupt reason 1, status 0x58, six words in, status 0xD0 while it decodes), `0xEF` SET FEATURES (transfer mode 3 accepted),
  everything else aborted (error 0x04, status 0x51). A command's end: interrupt reason 3, status 0x50 (0x51 with an error), INTRQ (= ISTEXT bit 0 while
  nIEN is clear). A data-in phase: interrupt reason 2, byte count, status 0x58, INTRQ; after the last word of the chunk status 0xD0 and the next chunk.
* Packet opcodes: `0x00`, `0x70` (accepted, nothing), `0x71` (six bytes `BA 06 0D CA 6A 1F`), `0x11` REQ_MODE (address 18 length 8 -> "Rev 5.07"; address 0 length 10 -> zeros),
  `0x12` SET_MODE (10 bytes taken and dropped), `0x13` REQ_ERROR (10 zero bytes), `0x14` GET_TOC (408 bytes from the disc's information block, selector 0 or 1),
  `0x15` REQ_SES (six bytes: status nibble, 0, the session's 4-byte entry), `0x20`/`0x21` CD_PLAY/CD_SEEK (acknowledged: no audio), `0x30` CD_READ
  (FAD or MSF start, 16-bit count; data select bit 4 = 2352 raw bytes, else 2048 of user data at offset 16 of the raw sector (24 with bit 6 on an XA disc)),
  `0x40` CD_SCD (zeros of the asked length; the sub-code is not modelled). `0x10` REQ_STAT is not implemented there either: the status is the sector-number register.
* CD_READ over **PIO** (a chunk of at most 512 bytes at a time) and over **DMA** (`0x5F7404` address, `0x5F7408` length, `0x5F740C` direction, `0x5F7414` enable,
  `0x5F7418` start / busy; the sectors go to the main RAM a beat at a time; the end raises ISTNRM bit 14, then the drive's INTRQ). `0x5F74EC` (the bus
  protection's check) reads 3 "passed"; the other registers of Holly's G1/G2/PVR-DMA ranges (`dc_hstore`: 16 pages of 256 bytes) keep what is written.
* The disc comes from the system (docs/remaining.md 4): an information block (TOCs, type, sessions) and a ring of 1,024 raw sectors in the SDRAM's aux space,
  filled on request through `disc_req` / `disc_done` by whoever has the file (the APF bridge; the testbench in simulation).

**Not built / not known**: audio (CD_PLAY, sub-code), `IDENTIFY PACKET DEVICE`, `DEVICE RESET`, `EXECUTE DEVICE DIAGNOSTIC`, any timing of the drive (a seek, a spin-up),
error injection, form-2 / mode-2 sector formats other than the two listed, the exact reset signature a real drive shows, 8-bit and 32-bit accesses to the data register.

**Verification**: `tests/soc/smoke.S` part I on `dc_sys` with a synthetic disc (sector byte = f * 131 + i * 7, TOC bytes patterned, sums of 16-bit words computed in C++
by the testbench): the unit's status, TEST UNIT READY, REQ_MODE, REQ_SES, both TOCs, two sectors by PIO, two by DMA, the DMA end in ISTNRM bit 14.
`SYS=1 tools/soc_mutate.sh` with the 10 `g1_*` mutations of `tools/sys_mutations.txt`.

## 4. DMA: PVR DMA, the SH-4 DMAC's channel 2, and the G2 DMA to the sound RAM (`rtl/soc/dc_dma.sv`)

**Sources** (public, read 2026-11-13): KallistiOS `hardware/pvr/pvr_dma.c`, `hardware/dmac.c`, `include/arch/dmac.h` (the DMAC's registers, CHCR / DMAOR fields and
the values written), `hardware/g2dma.c`, `hardware/spu.c`, `include/dc/g2bus.h`, `include/dc/fifo.h` (Holly's G2 DMA registers and the sequence that starts them). The
DMAC's bit meanings beyond those KallistiOS names (and everything about AE / NMIF / the other channels) are the SH7750 manual's and are **not** modelled.

**PVR DMA.** DMAC channel 2: `SAR2 0xFFA00020` the source (physical, 32-byte aligned), `DMATCR2 0xFFA00028` the count of 32-byte units, `CHCR2 0xFFA0002C`
(bit 0 DE, bit 1 TE, bit 2 IE; KallistiOS writes SM 1 << 12 | RS 2 << 8 | TM 1 << 7 | TS 4 << 4 | IE | DE), `DMAOR 0xFFA00040` (DME bit 0; the BIOS sets
0x8201). Holly: `0x005F6800` the destination in the system bus (`0x10000000` TA polygon FIFO, `0x10800000` YUV, `0x11000000` / `0x13000000` texture memory,
`0x04000000` / `0x05000000` video memory), `0x005F6804` the length in bytes, `0x005F6808` start (a 1) / busy (reads 1 while it runs). The engine reads the
source 32 bytes at a time from main RAM (a burst through `dc_bmux`) and writes each unit as a 4-beat burst through `dc_top`'s write queue (a second source of the
queue, behind the CPU's own writes), so every area the CPU can write the DMA can write, with the same decode and views. It starts when the start is written and
CHCR2.DE and DMAOR.DME are set. At the end: `DMATCR2` = 0, `SAR2` advanced, `CHCR2.TE` = 1 (software clears it by writing CHCR2), ISTNRM bit 19, and with
CHCR2.IE the DMAC's interrupt (INTEVT 0x680 at the level of IPRC[11:8]: `dc_onchip` takes `dmte2`). A write of CHCR2 with DE = 0 stops a transfer.

**G2 DMA, channel 0 (the sound RAM).** Registers `0x005F7800 + 4 n`: G2 address (`0x00800000` + the sound RAM offset, 32-byte aligned), SH-4 address, size (bit 31:
clear the enable at the end), direction (0 = SH-4 to G2; **1 is not built**), trigger select, enable, start, suspend. KallistiOS writes them in that order with
trigger select 5 (hardware trigger | suspend enabled), enable 1, start 1. The engine reads main RAM in 32-byte bursts and writes 8 words to the sound block's main-CPU
port (a second master of that port in `dc_top`; the CPU's accesses go first), for registers or the sound RAM as the address says. The end is ISTNRM bit 15. The other
three channels (the BBA, the two external ones) keep their registers in the store and do nothing; the suspend, protection and timeout registers have no effect.
The G2 FIFO status `0x005F688C` (which KallistiOS polls before PIO writes to the sound RAM) reads 0 (empty: the sound block accepts a word as soon as it comes).

**Not built**: the DMAC's channels 0, 1 and 3 and the other request sources (SCI, SCIF, TMU2), the DMAC's byte / word / long units and cycle-stealing, an address
error (AE), the DDT interface to other devices than the PVR; the transfer is always the 32-byte burst.

**Verification**: `tests/soc/smoke.S` part J (dc_sys): 64 bytes of a pattern from main RAM to video memory by PVR DMA (the DMAC set up as KallistiOS does, ISTNRM bit 19,
TE, DMATCR2 = 0, the data read back through the 64-bit view) and to the sound RAM by G2 DMA (ISTNRM bit 15, the enable fallen, the data read back through the CPU's
sound-RAM window); `SYS=1 tools/soc_mutate.sh` with the `dma_*` mutations of `tools/sys_mutations.txt` (9 of 9 caught; a tenth, `w_last` on the 4th beat, is not observable through the destinations the PVR DMA reaches, which count their own beats, and is left out). Not verified: a DMA into the TA FIFO (the render of a command
list by DMA equal to the same list by store queue; the destination decode is the CPU's, but that path has not been run), the DMAC interrupt.
