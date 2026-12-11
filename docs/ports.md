# Controllers on Maple ports B, C, D (macros `PADS`, `PADS_SHARE`, `PADS_PULL`, `PADS_A`, `TRIG_BIN`)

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

Choice 1 (macro `PADS` alone): **one `dc_padport` (synchroniser + `dc_padmap` + registers) per port**. Choice 2 (second round, 2026-12-11, asked for by the user to save area):
**`PADS_SHARE`, one `dc_padshare` for all of them**, see the next section. Both were built and measured.

### The shared synchroniser (`PADS_SHARE`), `PADS_A`, `TRIG_BIN`

* `rtl/soc/dc_padshare.sv`. In the clk_74a domain (where `cont?_key/_joy/_trig`, `stk74` and `dpd74` already live) a counter rotates over the controllers, each held 16 clocks (0.22 us); the selected
  controller goes through **one** `dc_padmap` and the Pocket's button mapping, and the *mapped* word `{port 2, plugged-in 1, buttons 12, lt, rt, jx 8, jy 8}` (33 bits with `TRIG_BIN`, 47 without) is registered:
  **one bus, one crossing** to 100 MHz (two flip-flops). In the clk domain a third register keeps the previous sample; **when the sample and the previous one are identical (value and port number) it is
  written into its port's register** (45 / 31 bits per port: only the used bits are stored; the constants of the Maple word - upper button bits, the second stick - are added on the way out).
  A bit that is caught one clock late while the bus changes (another port's word coming, or a new value) makes a sample that differs from the next, so a word mixed between ports or torn between two values is
  never stored (the bench below attacks this). Latency: a change of a controller reaches its register within one rotation (4 x 16 clk_74a clocks = 0.86 us) plus about 4 clocks of 100 MHz (measured worst 0.73 us at 4 slots);
  players read once a frame (16 ms), nothing notices. The padmap's settings are used in the clk_74a domain directly, so the settings' synchroniser is not needed by these controllers.
* `PADS_A` (needs `PADS_SHARE`): **controller 1 (port A) goes through the same scheme** (4 slots) and its chain in `core_top.sv` (2-stage synchroniser of key / joy / trig, `dc_padmap`, registered mapping)
  is not used any more, so Quartus removes it. Port A's behaviour is the same except for the latency above and `TRIG_BIN` if given. Without `PADS_A` port A is untouched (`dc_pocket`'s `pad_*` come
  from the old chain through `pa_*` wires: the same netlist).
* `TRIG_BIN` (needs `PADS_SHARE`): the triggers are **one bit each** (the 8-bit trigger's top bit `trig[7]` / `trig[15]`, or L1 / R1 `key[8]` / `key[9]`) and the Maple condition gets 0x00 / 0xFF. **What is lost:** the analog trigger pressure
  of a USB pad in the dock (a half-pressed trigger below 0x80 reads as not pressed, above as fully pressed); on the Pocket's own buttons nothing (they are digital). Games that use the trigger as an analog value (racing games' throttle / brake on
  L / R) lose the intermediate values on the controllers it applies to (2-4, and 1 with `PADS_A`; without `PADS_A` player 1 keeps its 8 bits).
* Not built with the per-port choice: `TRIG_BIN` needs `PADS_SHARE`; `PADS_A` needs `PADS_SHARE`.
* Default build (no macro): `pa_*` wires carry the old signals, `px_*` are tied to 0; map result identical to before (27,426 ALUTs / 23,482 registers, the same as the run of the first commit).

## Verification (simulation)

* `sim/soc/tb_maple.cpp` (`make maple`, and `make maple2 maple3 maple4`: `-GPADS=n -DPADN=n`): a new section "ports B-D" probes, for each of B, C, D with distinct values per controller (buttons `0x100 p + 0x0A`, triggers / sticks `0x10 p + k`):
  DEVICE_REQUEST (answer code 5, recipient = the host's sender 0x40 / 0x80 / 0xC0, sender 0x60 / 0xA0 / 0xE0, 28 words, function, function data 0xFE060F00, area, name, power), GET_CONDITION (function word,
  `{lt,rt,~btn}`, `{j2y,j2x,jy,jx}`), a wrong function (-2), an unknown command (-3), acknowledge, a sub-unit (recipient 0x61 etc.), the card's address on that port, port A's address on that port, port B's address on port A:
  all "no response"; a pass with every controller unplugged (`px_conn` = 0): all "no response"; the ports >= PADS: "no response"; port A's condition and card still intact afterwards; a controller whose inputs change between frames.
  The ChuChu scan / probe lists of the earlier tests expect an answer from the ports below PADS and silence from the others.
  Result: seeds 1-4 PASS on PADS = 1, 2, 3, 4 (default build: the same 0 failures as before). A mutation (port C reading B's inputs) is caught.
* `sim/pad/tb_padshare.cpp` + `padshare_top.sv` (`tools/padshare_check.sh` builds and runs everything of this page except the console): `dc_padshare` with **two unrelated clocks** (clk_74a 13.468 ns, clk 10 ns, the phase drifting),
  four random controllers (types 0-4, sticks near the dead zone, triggers, buttons) whose inputs change every 2.1-6 us and settings that change now and then, and the crossing **attacked**: every clk a random set of the
  bus's bits is caught one clock late (never twice running; build macro `PADSHARE_SKEW`). Checks at every clk edge, per controller: (1) the word in its register is the word of one of the values that controller's inputs
  had during the last 3 us (no word mixed between ports, none torn within a port); (2) after 3 us without a change the register is the word of the current inputs. Configurations PORTS/FIRST/TRIG_BIN
  = 4/1/0, 4/1/1, 4/0/1, 3/1/0, 2/1/1: PASS, 0.3-1.2 million comparisons each; **longest latency 0.73 us** with 4 slots (`PADS_A`), 0.52 us with 3 (PADS=4 without A), 0.30 us with 2, 0.06 us with 1. The same bench with the repeat check removed fails (172,000 mixed words).
* `sim/pad/tb_padport.cpp` + `padport_top.sv`: `dc_padport` against port A's chain exactly as `core_top.sv` writes it, 300,000 random inputs (types, sticks, triggers, settings): identical words, `conn` follows the type. PASS.
* `tools/maple_mutate.sh`: 15 of 15 mutations of `dc_maple.sv` still caught. `tools/sys_smoke.sh` seeds 1-3 (default) PASS; seeds 1-2 with `+define+PADS=4` PASS (the whole console builds and runs with the macro);
  `tools/regress.sh quick`: REGRESSION PASS (the CPU is untouched).
* Not verified: a real game or the BIOS with more than one controller (the BIOS boot simulation needs the owner's boot ROM; not run here), the Pocket.

## Area

### Map level (`tools/area_map.sh`: synthesis only of the whole Pocket build, the CPU as plain RTL; the default = no macro; 2026-12-11)

| configuration | combinational ALUTs | registers, entity tree | registers, map summary | the controller block alone (entity: ALUTs / registers) |
|---|---|---|---|---|
| default (PADS not given; run twice: identical) | 27,426 | 23,482 | 24,013 | - |
| `PADS=2` (dc_padport) | 27,531 (+105) | 23,661 (+179) | 24,258 (+245) | 87 / 177 |
| `PADS=4` (3 x dc_padport) | 27,711 (+285) | 24,015 (+533) | 24,744 (+731) | 3 x (87 / 177) |
| `PADS=2 PADS_SHARE` | 27,621 (+195) | 23,722 (+240) | 24,451 (+438) | 178 / 238 |
| `PADS=2 PADS_SHARE TRIG_BIN` | 27,591 (+165) | 23,653 (+171) | 24,340 (+327) | 140 / 168 |
| `PADS=4 PADS_SHARE` | 27,611 (+185) | 23,811 (+329) | 24,540 (+527) | 184 / 328 |
| `PADS=4 PADS_SHARE TRIG_BIN` | 27,595 (+169) | 23,715 (+233) | 24,402 (+389) | 146 / 230 |
| `PADS=4 PADS_SHARE TRIG_BIN PADS_A` | 27,508 (+82) | 23,580 (+98) | 24,253 (+240) | 147 / 260 (and port A's chain, about 68 ALUTs / 156 registers, is gone) |
| *the base merged with the later `night-final` (86d064a): default* | 27,446 | 23,488 | 24,019 | - |
| *same base:* `PADS=4 PADS_SHARE TRIG_BIN PADS_A` | 27,529 (+83) | 23,586 (+98) | - | 147 / 260 |
| *same base:* `PADS=4 PADS_SHARE PADS_PULL TRIG_BIN` | 27,587 (+141) | 23,572 (+84) | 24,259 (+240) | 122 / 78 (+ the mux / stall in `dc_maple`) |
| ***same base:* `PADS=4 PADS_SHARE PADS_PULL TRIG_BIN PADS_A`** | **27,471 (+25)** | **23,407 (-81)** | **24,080 (+61)** | 122 / 78 (and port A's chain is gone) |

The whole-design totals have a noise of about +-25 ALUTs (a changed neighbour moves unrelated entities, e.g. the FPU's FMA by -19); the last column is the entity's own number and is reliable. Reading:
* The shared scheme pays from three controllers on: at PADS = 2 it is **more** than a `dc_padport` (178 against 87 ALUTs: the rotation, the 3-input mux and the repeat check are a fixed cost); at PADS = 4 it is 184 against 261 ALUTs and 328 against 531 registers.
* `TRIG_BIN` takes 38 ALUTs and 70-98 registers off the shared block (the triggers, the 16-bit trigger words crossing and stored: 16 -> 2 bits).
* `PADS_A` is the biggest single saving once the shared block exists: the shared block's marginal cost for port A is a slot register (31 registers) and no logic, and port A's own synchroniser + `dc_padmap` + mapping registers go away.
* The map summary's "Total registers" is higher than the entity tree's in every configuration (by 531 in the default, 66-198 more with the macros); not looked into.

### Ask instead of store (`PADS_PULL`, 2026-12-11, third round; needs `PADS`, `PADS_SHARE`)

`rtl/soc/dc_padpull.sv` replaces `dc_padshare`: **nothing is stored per controller**. The words already sit in the APF's registers (`cont?_key/_joy/_trig`, clk_74a); `dc_maple` asks for the one it needs when a frame starts.
* `dc_maple` (parameters `PULL`, `PULL_FIRST`; ports `pl_start`, `pl_port`, `pl_valid`, `pl_dat`, `pl_conn`): when it reads a frame's descriptor (not a lone NOP word) for a port that is pulled (B..PADS-1; with `PADS_A` also A) it pulses `pl_start` with the port;
  the answer is **decided at M_EVAL only once `pl_valid` is up** (the state waits; the condition words and the plugged-in bit of ports B-D come from the word; port A's own presence is as before). In the bench the wait never costs a clock:
  the frame's other reads take longer than the request (the clock counts of `make maplepull4` and `make maple4` are the same, 51,113).
* `dc_padpull` is a **toggle handshake** (not a sampling of a moving bus): the request toggle is synchronised into clk_74a by two flip-flops; the clk_74a side reads the port (a clk register that has not moved since before the toggle), muxes the controller's key / stick / trigger,
  maps it through the one `dc_padmap` and the buttons, registers the word and toggles its acknowledge; two flip-flops bring the acknowledge into clk and **only then** is the (by now still) word copied into the clk domain and `valid` raised.
  A request while another is in flight waits for the acknowledge (the port register never moves while the clk_74a side may read it); `valid` falls at the start of a request and rises only for the word of the latest request: a stale acknowledge cannot validate a newer request.
  Latency (bench, with late bits): request -> valid at most **190 ns**; the Maple answer is decided about 30+ clocks after the request anyway.
* Registers in clk_74a: 2 sync + 1 edge + the word (31 with `TRIG_BIN`) + the toggle; in clk: the 2 + 1 acknowledge flip-flops, the pending / issue flags, the port, the copy of the word (31): **78 registers and 122 ALUTs (57 of them `dc_padmap`)** in all, against 260 / 147 of `dc_padshare`.
* Limits: with `PADS_A` the `FORCE240` hack (it ORs Start / L into port A's `pad_*` before `dc_maple`) does not reach port A; the second stick is fixed at 0x80 for pulled ports (the Pocket has none; `dc_padshare` is the same).

Verification: `sim/pad/tb_padpull.cpp` (`tools/padshare_check.sh`): two unrelated clocks, random controllers that change their inputs every 20-420 ns, requests from back to back (10 ns) to 800 ns apart, a random set of the request toggle, acknowledge toggle and returned word's bits
caught one clock late at every clock (never two in a row): 10,642 requests, 316,000 words checked, 0 failures (valid low the clock after a start; the word is that of the last request's port and of some value the inputs had since the request; every request answered within 400 ns). **Mutations that must fail, and do:**
valid raised at the request instead of the acknowledge (46,913 failures), a new request that does not wait for the acknowledge (4,164), an acknowledge that validates with a newer request pending (13,377).
`make maplepull2|3|4|4a` (`sim/soc/maple_pull_top.sv`: `dc_maple` with `PULL` and the real `dc_padpull`, the bench's words as the mapped inputs, an independent 3:4 clk_74a): the whole Maple bench of ports B-D (and A for 4a) passes on seeds 1-4 with the same clock counts as the stored version.

### Whole-system fits, the release flow (`tools/nightly.env`: `OPTIMIZATION_TECHNIQUE AREA`, router options; CPU as the netlist with `FPUSHARE FPUOV` like the night's rounds; `tools/pocket_batch.sh`)

| seed | default (PADS not given) | `PADS=4 PADS_SHARE TRIG_BIN PADS_A` | difference |
|---|---|---|---|
| 31 | 18,089 ALMs (98 %), worst setup slack -0.308 | 18,199 ALMs (98 %), -0.597 | **+110 ALMs** |
| 32 | 18,032 ALMs (98 %), -0.237 | 18,222 ALMs (99 %), -0.121 | **+190 ALMs** |

So **PADS=4 with both reductions and port A in the shared scheme (`PADS_SHARE`, stored words) costs about +150 ALMs (+110 .. +190 over two seeds; the fitter's own spread between seeds is about +-50) and it fits the device** (about 18,200 of 18,480, 99 %, 280 ALMs free). Timing: none of the four fits closes
(worst setup slack -0.12 to -0.60 ns; the default build's own seeds 31 / 32 do not close either, the night's seeds were lucky: 25001 closed at 18,103 ALMs); the macro does not move the picture in a way two seeds can resolve: the worse of the two seeds in slack is the one with the
lower area penalty, i.e. it is the seed lottery of docs/area.md. Where the negative paths are was not looked at (the report in `/tmp/dc-profcpu-fit-pa4f/pocket_pa4f_s31/project/sta.log` only summarises). **A bitstream with PADS=4 must be seed-searched like the release before it goes on a card**; none was installed.
**Third round (`PADS_PULL`), base = `night-final` 86d064a merged into `ports`** (same flow, same CPU netlist: the CPU's RTL is unchanged by the merge):

| seed | default | `PADS=4 PADS_SHARE PADS_PULL TRIG_BIN PADS_A` | difference |
|---|---|---|---|
| 31 | 18,155 ALMs (98 %), worst setup slack -0.474 | 18,037 ALMs (98 %), -1.078 | **-118 ALMs** |
| 32 | 18,129 ALMs (98 %), -0.351 | 18,034 ALMs (98 %), -0.233 | **-95 ALMs** |

**Four players with `PADS_PULL` + `PADS_A` + `TRIG_BIN` take about 100 ALMs LESS than the default build** (18,035 against 18,130): the controller block (122 ALUTs, 78 registers) is smaller than the chain it replaces for port A
(synchroniser of key / stick / trigger, `dc_padmap`, mapping registers). Timing: none of the four fits closes (-0.23 to -1.08 ns), the default's two do not either; as before this is the seed lottery and a PADS=4 bitstream needs a seed search before it is installed
(the PULL logic is not on the worst paths as far as the slack numbers go: the best of the four is the PULL build at -0.233, the worst at -1.078; the paths were not read).
The earlier build of this round, shared synchroniser + `PADS_A` + `TRIG_BIN` (`dc_padshare`), was +110 / +190 ALMs on the previous base.

The other configurations were not fitted in this flow (max two fits at a time, RAM): from the map-level table, `PADS=4` with three `dc_padport` is about +100 ALUTs / +200 registers worse than the shared + `TRIG_BIN` + `PADS_A` one, which is about +100 ALMs more.

Fits of a first attempt in a flow **without** the night's CPU macros and netlist (the project's plain `pocket_build.sh`, and `prof_fit.sh` with no CPU macros) fail already without any macro: "Fitter requires 1853 LABs, the device has 1848" (default build, seeds 31 / 32); in that flow PADS = 2 with `dc_padport`
needs 1862 LABs, PADS = 4 with all reductions 1863 .. 1870: +10 .. +17 LABs (+100 .. +170 ALMs) over its own default, which agrees with the table. Those are not release numbers and are only kept for the difference.

An ALM estimate from the entity numbers, to relate map and fit: per `dc_padport` 87 ALUTs and 177 registers (about 90-110 ALMs, the synchroniser registers pack two to an ALM); the shared block with port A (147 ALUTs, 260 registers) less port A's old chain (68 ALUTs, 156 registers) is about +60 ALMs on paper
and +150 in the fit: the fitter's packing of the registers (many are alone in an ALM) and the seed's spread explain the rest.

### Ways to make a controller cheaper (not built; estimates)

* One synchroniser stage instead of two for the stick / trigger bytes: -64 regs per port; the words change at most every ~0.9 ms and are only read when a frame is answered, so a torn word is a one-frame glitch, but a single stage can go metastable (the bridge domain is asynchronous): not recommended for the buttons.
* No output register stage (`dat`): -41 regs per port, the mapping logic comes into the Maple answer path (`dc_maple` -> `dc_bmux` write data) which is a known worst path: check timing.
* A smaller mapping for B-D (the D-pad keys and the left stick only, no Stick / D-pad settings): -60 ALUTs per port, but players 2-4 would not follow the settings.
* (superseded by `PADS_SHARE`: the muxed single `dc_padmap`.)
* **Pull instead of store** (BUILT in the third round, `PADS_PULL`; the estimate here was -170 registers, the measured fit is -100 to -250 ALMs against `PADS_SHARE`): the controllers' words already sit in registers of the APF (`cont?_key/_joy/_trig`); `dc_padshare` stores a mapped copy per port (31 bits x 4 = 124 registers) and a 3-sample crossing (99 registers).
  If `dc_maple` told the clk_74a side which port it is answering (2 bits, crossing once), the mux + padmap + bus register there would deliver the one word needed, with the crossing's two registers, and nothing would be stored per port:
  about -170 registers (about -60 to -80 ALMs) for the price of a wait of a few clocks in `dc_maple` before it reads the condition (the frame has been read from main RAM by then, 30+ clocks) and a handshake or a stable-sample check; the
  plugged-in bits (4) still need their own synchronisers. It would bring PADS = 4 close to the area of the default build.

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
* **Risks** (with `PADS_PULL`: the area is about -100 ALMs against the default, so it is no longer a risk; with `PADS_SHARE` alone it is +150): the area (about +150 ALMs, 280 ALMs left; timing closure a seed lottery with or without the macro); `PADS_SHARE`'s clock crossing is a 33-bit bus sampled twice (not a handshake): safe against torn words in the bench's model
  (a bit caught one clock late), not proven against metastability beyond the usual two flip-flops; the analog trigger of USB pads is lost with `TRIG_BIN` (documented above); timing: `dc_padport` outputs are registers, `px_dat` into the answer mux is a new input to the Maple write data (`dc_bmux`, a path that was critical in earlier fits); the 66 unexplained registers per port in the map summary; the type-0 test relies on the dock sending type 0 for an empty
  slot (the same assumption as the MIRLO64 core); no hardware test.

## PADS_PULL: extra risks and what was not checked

* A frame to a pulled port waits in `M_EVAL` for `pl_valid`; if the clk_74a side stopped (the APF clock is always running) the Maple DMA would hang. In the bench the answer always arrives before the frame needs it.
* The handshake is proven in the bench's model (flip-flops that resolve a clock late, never twice running), by the three mutations above, and by construction (a toggle protocol: data is read only after its acknowledge has crossed, and does not move until the next request).
  It is not proven for metastability beyond the 2-flip-flop synchronisers (the same standard as the existing `synch_3`); the timing analyser does not time clk <-> clk_74a paths (`core_constraints.sdc` declares the clocks asynchronous).
* `FORCE240` and `PADS_PULL` + `PADS_A`: port A's buttons come from the APF side; the hack's Start / L is not added. `sim/soc/tb_soc.cpp` with `-CFLAGS -DPULLSYS` stands in for `dc_padpull` in the whole-console smoke test (port A's condition goes through the stand-in: PASS).
* Not tested on the Pocket.
