# Controllers on Maple ports B, C, D (macro `PADS`)

Question: what do players 2-4 cost in ALMs, and what else does the Pocket need? Today only port A has a unit; ports B-D answer 0xFFFFFFFF ("no response", docs/periph.md).
Branch `ports` (from `night-final` 992a8ad), 2026-12-11. Nothing pushed.

## What is built

`PADS=2|3|4` (a value is required; default: macro not given = port A alone, the netlist is the one of before) puts a standard controller on ports B (C, D):

* `rtl/soc/dc_maple.sv` (parameter `PADS`, new inputs `px_dat[191:0]`, `px_conn[2:0]`): a frame whose descriptor port is 1 / 2 / 3 and whose recipient is **0x60 / 0xA0 / 0xE0**
  (port in 7:6, bit 5 = main unit) is answered like port A's controller: device info (command 1: the same 112 bytes from the same ROM words, the answer's sender is
  the recipient as it came), condition (command 9, function 0x01000000: `{lt, rt, ~buttons}` and `{j2y, j2x, jy, jx}` of that port's inputs), acknowledge (3, 4), -2 / -3 for a wrong
  function / command. The sender byte has **no bit 0** (port A's answers 0x21 because its first slot holds the card): the sub-peripheral mask of B-D is 0x00. Any other recipient on
  those ports (0x61 = a sub-unit, the card's 0x41 / 0x01, port A's 0x20, a port that does not match the recipient's port bits) gets "no response"; the VMU card stays on port A.
  A port beyond `PADS`, or whose controller is not plugged in (`px_conn` = 0), gets "no response" as before. The extra logic is one 3:1 mux of the 64-bit condition and the address
  compare; the decode of the answer is shared (`ctl = present || xpres`).
* `rtl/soc/dc_padport.sv` (new): one controller of the Pocket for B-D: the clk_74a -> clk synchroniser of `contN_key/_joy/_trig`, `dc_padmap` (the same Stick / D-pad settings as player 1:
  `set_stk`, `set_dpd`), the same button mapping as player 1 (Pocket B = DC A, Pocket A = DC B, ... `core_top.sv`), one register stage, and `conn` = the APF controller type (key 31:28) is not 0.
* `pocket/target/core_top.sv`: `ifdef PADS` instantiates `dc_padport` for cont2 .. cont(PADS) and passes `px_dat` / `px_conn` to `dc_pocket` -> `dc_sys` -> `dc_maple`; without the macro the new inputs are tied to 0
  (and disappear in synthesis). Port A's chain is untouched.
* `rtl/soc/dc_sys.sv`, `rtl/soc/dc_pocket.sv`: the two new ports. `tools/macros.sh`, `docs/macros.md`, `docs/periph.md`: the macro.
* **Not built:** `VMU_OFF` with `PADS` (`dc_maple_ctl.sv` has port A alone; the macros do not combine). FORCE240 and the card stay on port A.

Choice tried: **one `dc_padmap` per port** (this build). The alternative, one muxed `dc_padmap` fed through a 3:1 mux of the raw (synchronised) key / stick / trigger words by the port of the frame being answered, was
**not built**; estimate from the numbers below: the mux of the 68 used input bits is about 68 ALUTs, the same as one `dc_padmap` (68), so it saves about 70 ALUTs at PADS=4 and nothing at PADS=2. The synchroniser
registers (136 per port) are the same in both, and they are the larger part.

## Verification (simulation)

* `sim/soc/tb_maple.cpp` (`make maple`, and `make maple2 maple3 maple4`: `-GPADS=n -DPADN=n`): a new section "ports B-D" probes, for each of B, C, D with distinct values per controller (buttons `0x100 p + 0x0A`, triggers / sticks `0x10 p + k`):
  DEVICE_REQUEST (answer code 5, recipient = the host's sender 0x40 / 0x80 / 0xC0, sender 0x60 / 0xA0 / 0xE0, 28 words, function, function data 0xFE060F00, area, name, power), GET_CONDITION (function word,
  `{lt,rt,~btn}`, `{j2y,j2x,jy,jx}`), a wrong function (-2), an unknown command (-3), acknowledge, a sub-unit (recipient 0x61 etc.), the card's address on that port, port A's address on that port, port B's address on port A:
  all "no response"; a pass with every controller unplugged (`px_conn` = 0): all "no response"; the ports >= PADS: "no response"; port A's condition and card still intact afterwards; a controller whose inputs change between frames.
  The ChuChu scan / probe lists of the earlier tests expect an answer from the ports below PADS and silence from the others.
  Result: seeds 1-4 PASS on PADS = 1, 2, 3, 4 (default build: the same 0 failures as before). A mutation (port C reading B's inputs) is caught.
* `sim/pad/tb_padport.cpp` + `padport_top.sv`: `dc_padport` against port A's chain exactly as `core_top.sv` writes it, 300,000 random inputs (types, sticks, triggers, settings): identical words, `conn` follows the type. PASS.
* `tools/maple_mutate.sh`: 15 of 15 mutations of `dc_maple.sv` still caught. `tools/sys_smoke.sh` seeds 1-3 (default) PASS; seeds 1-2 with `+define+PADS=4` PASS (the whole console builds and runs with the macro);
  `tools/regress.sh quick`: REGRESSION PASS (the CPU is untouched).
* Not verified: a real game or the BIOS with more than one controller (the BIOS boot simulation needs the owner's boot ROM; not run here), the Pocket.

## Area

Map level (`tools/area_map.sh`, synthesis only of the whole Pocket build as released, `DC_SCRATCH=/tmp/pocket-dreamcast-ports`; the default build = `PADS` not given):

| | combinational ALUTs | registers (entity tree) | registers ("Total registers" of the map summary) |
|---|---|---|---|
| default (PADS = 1) | 27,426 | 23,482 | 24,013 |
| PADS = 2 | 27,531 (**+105**) | 23,661 (+179) | 24,258 (+245) |
| PADS = 4 | 27,711 (**+285**) | 24,015 (+533) | 24,744 (+731) |

Per added controller (`dc_padport`, same in every instance): **87 ALUTs** (68 of them `dc_padmap`, 19 the button / trigger wires) and **177 registers** (136 of the clk_74a -> clk synchroniser: 2 stages of the 68 key / stick / trigger bits that
are used; 41 the mapped word). `dc_maple` itself grows by 1 (PADS = 2) / 8 (PADS = 4) ALUTs at map level (the mux has been absorbed into `dc_bmux`, whose attributed ALUTs move by +33 / +48; the sum is what counts). The map totals have a
noise of about +-20 ALUTs in unrelated entities (the same RTL gives the same numbers; a changed neighbour moves the FPU's by a few), so the deltas are 105 = 87 + about 20 and 285 = 3 x 87 + about 25.
The map summary's "Total registers" is 66 higher per port than the entity tree's (what the extra registers are was not looked at).

An ALM is two registers and two ALUTs at best: the controller is register-heavy (177 registers, 87 ALUTs), so **expect about 90-110 ALMs per controller** after the fit (about 90 if the synchroniser pairs pack two to an ALM, the ALUT side being 44):
PADS = 2 about +100 ALMs, PADS = 4 about +300 ALMs. The core fits at 18,211 of 18,480 ALMs (269 free): PADS = 2 is within the free ALMs on paper, PADS = 4 is **not** without freeing about 40 ALMs elsewhere,
and neither leaves the placer room (docs/area.md: timing closure is a seed lottery at 99 %).

FIT_RESULTS_PLACEHOLDER

### Ways to make a controller cheaper (not built; estimates)

* One synchroniser stage instead of two for the stick / trigger bytes: -64 regs per port; the words change at most every ~0.9 ms and are only read when a frame is answered, so a torn word is a one-frame glitch, but a single stage can go metastable (the bridge domain is asynchronous): not recommended for the buttons.
* No output register stage (`dat`): -41 regs per port, the mapping logic comes into the Maple answer path (`dc_maple` -> `dc_bmux` write data) which is a known worst path: check timing.
* A smaller mapping for B-D (the D-pad keys and the left stick only, no Stick / D-pad settings): -60 ALUTs per port, but players 2-4 would not follow the settings.
* The muxed single `dc_padmap` above: -70 ALUTs at PADS = 4.

## What else the Pocket side needs for players 2-4

* **`input.json`**: nothing mandatory. `controllers` has one entry (`type: default`), the names of the eight remappable buttons (A, B, X, Y, L, R, D, Start) are the same list for every player: the APF applies
  one mapping per core, not per player, and the framework fills `cont1..4_key/_joy/_trig` itself (`io_pad_controller.v` already exposes all four; `apf_top.v` passes them to `core_top`).
  The MIRLO64 core (four N64 players on the same bus) ships the same single `default` entry. The strings in `input.json` are only the names of the remap menu; what the buttons do is `dc_padport` / `core_top.sv`.
  Not exposed to the player: the Dreamcast's C, Z, and the second d-pad / stick have keys (L2 = Z, R2 = C, select = D, as player 1) but are not in the remap menu today either.
* **`core.json`**: nothing mandatory (`dock.supported: true` is already set; the dock is where players 2-4 come from; `analog_output` is about video). No field declares a player count.
* **How the dock maps pads**: from the APF controller bus (docs of the MIRLO64 core and its padtest tool): `cont2..4_key` carry docked pads; bits 31:28 are KEY_TYPE (0 = nothing connected, 2 = a pad without analog, 3 = with analog; the Pocket's own controls are
  player 1; the APF text in the repository says [31:29], the working player-1 code in `dc_padmap` uses [31:28], this build follows the code). `dc_padport` takes type 0 as "not plugged in" (no Maple answer: the game sees an empty port and can detect hot plug), any other type as a controller. The order in which the dock numbers its USB / wireless pads (and whether
  player 1 is the Pocket or the first docked pad when docked) is the framework's: **not verified on hardware here**.
* **`interact.json`**: the Stick and D-pad settings are shared by all players (`set_stk`, `set_dpd` feed every `dc_padport`). A per-player setting would need more interact entries and more settings registers.
* **Analogue Pocket without the dock**: cont2-4 are type 0: the build with `PADS` behaves as now (ports B-D silent), only the area is spent.
* **BIOS and games**: the BIOS's Maple scan (docs/vmu.md, BIOS boot simulation) asks every port's main unit for its device info (0x20, 0x60, 0xA0, 0xE0), then polls **port A's** condition only; a controller found on B would be
  listed by the BIOS's controller screens but not polled until a game asks. ChuChu Rocket!'s list is `[cmd 9 to 0x20] [5 NOPs] [cmd 1 to 0x01] [cmd 1 to 0x60, 0xA0, 0xE0]` (seen in a snapshot of the game on this RTL, docs/vmu.md); what a game does with a controller on B-D afterwards (a condition poll with the host's sender 0x40 / 0x80 / 0xC0 and the recipient 0x20 | port << 6, as KallistiOS does)
  is what the bench sends, not something seen in a running game.
  A game that expects a VMU on player 2 gets "no card" (only A has one; adding one is a second 128 KiB image in the aux space, a data slot and the card's logic again (about +190 ALUTs, docs/vmu.md), so it is not part of this measurement).
* **Pocket UI**: nothing in the core's menu says how many players there are; a build with `PADS=4` needs the release notes to say that the dock's pads 2-4 are players 2-4.
* **Risks**: the area (above); timing: `dc_padport` outputs are registers, `px_dat` into the answer mux is a new input to the Maple write data (`dc_bmux`, a path that was critical in earlier fits); the 66 unexplained registers per port in the map summary; the type-0 test relies on the dock sending type 0 for an empty
  slot (the same assumption as the MIRLO64 core); no hardware test.
