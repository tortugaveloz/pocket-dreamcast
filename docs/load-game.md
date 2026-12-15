# Load Game: change game from the core's own menu

> **The Dreamcast core does not offer it (2026-12-12).** Its Game slot is back to `0x12`: on the real Pocket the entry does not always change game (the full reload
> sometimes leaves the previous game, or the console, in a state that does not boot). Games are picked in openFPGA's Run list, as before. The VMU core keeps `0x193`
> (docs/vmucore.md 4.6). What follows is the record of the change and of its measurements.

The Game slot (`data.json` id 63) is the instance JSON that names a game's files (boot ROM, flash, the disc's tracks, the track table, the memory card).
Before, it was picked once, in openFPGA's Run list, and changing games meant quitting the core. With the slot's parameters changed from `0x12` to `0x193`,
the Pocket's in-core menu (Select + Down) gets a **Load Game** entry that lists the same game JSONs (`/Assets/dreamcast/tortuga.Dreamcast/*.json`).
Picking one restarts the console and boots that game.

## The change

| | before | now |
|---|---|---|
| name | `Game` | `Game` (the Pocket's menu prefixes `Load ` to the name of a reloadable slot, so the entry reads "Load Game") |
| parameters | `0x12` = bit 1 core-specific, bit 4 instance JSON | `0x193` = bit 0 user-reloadable, bit 1 core-specific, bit 4 instance JSON, bit 7 restart, bit 8 full reload of the core |

No bitstream change: it is `data.json` only (and `vmucore/tools/check_vmu_pkg.py`, which looked the slot up by its old name and now looks it up by id).

## Status

Tested on the real Pocket by the author: it works. The entry appears in the in-core menu and picking another game JSON changes game.
No RTL change is needed: the full-core-reload bit (`0x193`) is what makes the Pocket restart the core.

## Why those bits

* **Bit 0 (user-reloadable)** is what makes a slot appear in the in-core menu (measured on earlier builds, 2026-12-08).
* **An instance JSON must be core-specific and sits in the first slot** (APF documentation): the slot keeps id 63 and its place first in `data.json`.
* **The core has no reset of its own for a reload.** `run_l` in `rtl/soc/dc_pocket.sv`, which releases the whole console from reset, is cleared only by power-on
  and by a manual reset that `core_top.sv` ties off on purpose. So if the Pocket only reloads the slots into the running core, the CPU keeps running the old game.
  Measured 2026-12-08: with `0x53` and `0x93` (bit 6 / bit 7: reset / restart) the entry shows but picking a game **changes nothing**.
* **Bit 8 (full reload)** makes the Pocket reconfigure the FPGA, so every flop and RAM starts as at power-on and no state of the previous game survives.

## Going back

To restore the previous behaviour (pick the game once from openFPGA's Run list, no in-core entry), set the slot's `parameters` back to `0x12`.

## Memory card

The Memory card is shared and named from the game's JSON: each game's `.vmu` lives in `Saves/dreamcast/common/`.
A full reload restarts the core, so whatever is in the card of the first game only survives if the Pocket writes the nonvolatile slots back when the core is unloaded.
That save-on-unload behaviour with a reload has **not been verified yet**. To check: change a card in the first game, use Load Game, then compare the first game's `.vmu`
in `Saves/dreamcast/common/` with its previous md5. If it is unchanged, save from the game's own menu before using Load Game.
