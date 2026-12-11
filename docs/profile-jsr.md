# Where the time goes in Jet Set Radio's attract mode (branch `prof`, 2026-12-09)

Goal set by the owner: Jet Set Radio (Europe), the title screen with PRESS START BUTTON and the camera flying over the city, at **20 pictures a second**
(the Pocket shows **9.2** at a 60 Hz output; Sonic Adventure about 6-11), on the one 100 MHz clock (no faster CPU clock), with the audio allowed out while
the speed is worked on. This file is phase 1, the profile: a way to measure the picture rate in simulation, the cycle accounting of one picture, what
bounds the rate, and a prioritised list of what could be done on the CPU side and on the GPU side. Everything is labelled **measured** (the RTL simulation
of the whole console, section 1; or the Pocket), **derived** (arithmetic on measured numbers) or **estimated**.

## 0. The answers

* **The simulation reproduces the Pocket.** The five Flycast snapshots of the flyover (guest seconds 55, 65, 75, 85, 95) replayed on the RTL of the release
  configuration give **9.50 pictures a second** (16 pictures; per snapshot 9.46 / 10.90 / 8.56 / 8.56 / 9.99) against the Pocket's **9.2** (+3 %).
  One command: `tools/jsr_bench.sh` (section 1.3).
* **A picture of 105 ms (6.3 V-blanks of 16.68 ms) is three serial phases** (measured: means of the 10 pictures of the five snapshots, and snapshot 9 in detail): the CPU **builds** the
  picture, 7.8 M clocks on average (8.5 M in snapshot 9) for 3.7 M instructions (CPI **2.4**); it then sends the object lists to the TA with the PVR DMA and **spins** in a wait loop
  (`0x8c227a30-0x8c227a80`) while the TA digests them, 1.8 M clocks (the DMA feeds the TA at **one 64-bit beat in 16 clocks, 0.5 byte a clock**, because `dc_dma` reads main RAM one beat
  at a time; the TA itself is busy about 1 M of it); and then it waits for the next V-blank, 1.0 M clocks (a picture takes a whole number of V-blanks). The render (26-52 ms) runs behind the
  build of the next picture and is **not** what limits the rate.
* **What bounds the rate** is the CPU's build phase (73 % of the picture), then the DMA -> TA tail (17-19 %), then the V-blank grid (9 %); the wait loop that covers
  the last two is 21-23 % of all clocks (0.70 M clocks while the TA is busy, 1.46 M while neither the TA nor the render is). The GPU's render is 26-52 ms a picture, under the
  picture time in every snapshot: it never holds the CPU up. A faster path to the TA wins back part of the tail (below), the V-blank grid rounds whatever is left.
* **Why CPI is 2.2 (whole picture) / 2.4 (build phase only)**, measured by the issue slot (section 3): an instruction issues in 49 % of the clocks (1.07
  issue slots an instruction: some take two micro-operations), and the rest are FPU hazards 20 % (the dependent latency of the FMA 8 %, FTRV / FIPR serial
  on the FMA unit 6 %, the rest), an empty instruction buffer 13 % (I-cache fills are only 3 %: the rest is fetch starvation after taken branches),
  operand-cache misses 8 % (43.8 K line fills a picture, 31 clocks each) and load-use 7 %. FP instructions are 34 % of what the game executes (22 % are
  `fmov` loads and stores of the vertex copy loops); Sonic Adventure is FP-heavier (CPI 3.5).
* **20 pictures a second is 3 V-blanks, 50 ms**: the CPU + TA time (LISTINIT to the last list end) may be 4.8 M clocks, against 9.6 M now (10.6 M in the heavy scenes). The build alone
  executes 3.7 M instructions; a single-issue core issues 1.07 slots an instruction, so a CPU that **never stalls** needs 3.97 M, the lists' tail at least 0.4 M more: 4.4 M of the 4.8 M, i.e.
  CPI 1.1 with every stall gone. 20 a second is out of reach of any stall-removing work on this CPU: it needs a dual-issue CPU (the SH-4's own pairing, **estimated** -20 to -25 % of the
  issue slots, for which the device has no room) **and** every stall removed, or 30 % fewer instructions. The steps in reach: **10 a second** (6 V-blanks: the 7-V-blank scenes, about
  -10 %), **12** (5 V-blanks: -16 % on the mean, -24 % on the heavy scenes) and perhaps **15** (4 V-blanks: -32 % / -39 %). Section 5 lists what each step is made of; the sum of the
  estimates (-1.8 to -2.7 M clocks) reaches about **11 - 12 a second**.
* **The audio is not what slows Jet Set Radio**: with the sound CPU held in reset and no channel running, the same snapshots give 9.69 pictures a second
  (+2 %), the build phase -0.9 % (section 2). `NO_AUDIO=1` (no channels, DSP, mixer, resampler) frees **650 ALMs** and boots JSR, Sonic and the BIOS;
  `NO_AUDIO=2` (also no ARM7, 1,097 ALMs in all) does **not** boot JSR (its sound driver waits for the ARM7's answer in sound RAM).
* **The biggest single finding is not on the CPU: `dc_dma` (PVR DMA channel 2)**. See 4.2 and 5.1: (measured experiment `DMA_BURST`: the lists' tail 1.80 -> 1.36 M clocks (-0.44 M, -25 %), 4 of the 10 pictures of the five snapshots drop one V-blank (7 -> 6), **9.37 -> 9.99 pictures a second (+6.6 %)** at +192 flip-flops and the identical TA beat stream).

## 1. The benchmark in simulation

### 1.1 Method

`tools/flycast_snap.sh` / `tools/flycast_snap.patch` (the Flycast of `~/dc-capture/fcp`, interpreter, the real boot ROM and flash image of
`~/dc-capture/xdg/data/flycast`; the EU disc ran without a region BIOS) plays Jet Set Radio (Europe) from the BIOS with no key pressed, and at the first
`TA_LIST_INIT` after chosen guest times writes `snapN/` (CPU, 16 MB RAM with the dirty cache lines merged, 8 MB video memory, 2 MB sound RAM, Holly's /
PowerVR's / the CPU's registers). Snapshots 5 s apart from guest second 30 to 200 are in `~/dc-capture/gfly/jsr1/snap0..34`: the title screen is shown
from about 54 s and the camera flies over the city until about 140 s (then the demo changes and Flycast's own rate halves). The flyover snapshots used:
`snap5 snap7 snap9 snap11 snap13` = guest 55, 65, 75, 85, 95 s. `tools/snap_stub.py` makes the boot code of one snapshot, `sim/soc` `make snap` the bench
(`tb_snap.cpp`, Verilator `--timing`, the whole console: SH-4 with caches, TA, GPU, sound block, SDRAM controller with its chip model, video memory as the
timed PSRAM models), configured as the Pocket release (since 2026-12-10 that is the build with no macro, docs/macros.md; the reports below name the macros it had then: `ICACHE_DM32 ICACHE_HASH DCACHE_EF DCACHE32 NOPF BHT1 GPU_TAF
VID_XSHN=4 SPG_ADAPT RSCALE TC_BLK TP16`, the cuts `ISP_L1 GPU_NOMODVOL GPU_NOYUV GPU_NO888P GPU_NORCACHE AICA_NOFILT AICA_NONOISE AUD_HOLD AICA_NOLFO`,
`CABLE_RGB`; `TC_BLK` is a macro of docs/macros.md, off by default). A picture is the interval between two STARTRENDER events; with `SPG_ADAPT` JSR is on the console's own frame (V-blank every 16.68 ms).

Three things the first runs taught (each cost a long look):

1. **The disc must be there** (`+disc=<flat image of tools/make_disc_image.py>`). Without it the drive reports "no disc", JSR's file layer sees that, closes
   every handle (a sweep of its 4,096-entry handle table for each open file: 6.6 M instructions in the first 30 M clocks) and never reaches a picture. This is
   the cost of a game that polls the drive in its main loop; Sonic does not.
2. **`SKIP_ADST=1` for the stub** (`tools/snap_stub.py`): Flycast keeps the G2 DMA start register (0x5F7818) at 1 after the transfer has ended; writing it
   in the stub started the transfer again and raised ISTNRM bit 15, an end interrupt the game did not expect.
3. **What is not restored does not matter here**: the sound CPU's registers and the AICA's register file start from reset in the simulation (the stub
   releases the sound CPU at its reset vector). Flycast with the same restart (`FCT_ARMRESET`, `tools/flycast_noaudio.patch`: AICA registers cleared and
   the ARM7 reset at guest 75 s) keeps JSR's cadence (100 ms before and after), and held in reset for good the simulation's rate changes by +2 %.

Reproduce: `tools/jsr_bench.sh` makes nothing of the above; the files it needs (stubs `t<N>.rom/.flash`, the disc image) are made once:

```
. tools/env.sh; J=~/dc-capture/jsr; mkdir -p $J
python3 -I tools/make_disc_image.py "$HOME/dc-games-chd/Jet Set Radio (Europe) (En,Fr,De,Es)/Jet Set Radio (Europe) (En,Fr,De,Es).cue" $J/jsr.dcimg
for n in 5 7 9 11 13; do SKIP_ADST=1 python3 -I tools/snap_stub.py ~/dc-capture/gfly/jsr1/snap$n $J/t$n ~/dc-capture/xdg/data/flycast/dc_boot.bin ~/dc-capture/xdg/data/flycast/dc_nvmem.bin; done
```

(They exist in `~/dc-capture/jsr/`.) To make new snapshots: `~/dc-capture/gfly/` has the scripts used (`jsr_snap.sh` of this session, in the scratchpad: the
Flycast command line is in `tools/flycast_snap.sh` with `GP_DUMP_T` = the guest milliseconds).

### 1.2 What the simulation prints

`tb_snap` prints, per picture (at each STARTRENDER), `PIC` (the CPU's clocks by cause), `ISSPIC` (the issue slot), `RESTPIC`, `FPUPIC` / `XOPPIC`, `TAPIC`
(the TA's states), `PIC2` (new: the CPU's memory side: I-cache fills, line fills and uncached reads with the clocks they are outstanding, bus writes, store-queue
bursts), and the events `LISTINIT`, `LISTEND n`, `STARTRENDER`, `RENDERDONE`, `VBI` (new `LISTINIT`). `+idle=8c227a,8c227b` marks 256-byte blocks of the game's
wait loops (the clocks in them go to `wait-render` / `wait-TA` / `wait-other` by what the GPU is doing); `+prof=<file>` writes the clocks by 32-byte block of the
retiring PC by cause (`tools/jsr_hot.py`, 4.1); `+pctrace=<file> +pctracen=N` the first N retired game PCs. `tools/jsr_report.py` turns the
logs into the picture rate, `tools/jsr_acct.py` into the accounting of section 3.

### 1.3 The command

```
tools/jsr_bench.sh            # about 15 minutes on an idle machine: builds sim/soc/build_jsr_base, runs the 5 snapshots in parallel for 50 M clocks
SNAPS="5 9 13" CYCLES=30000000 DEFS="+define+TC_BLK" TAG=tcb tools/jsr_bench.sh      # a change under test (a macro of docs/macros.md); logs in /tmp/jsr_tcb
```

prints one line: `JSR attract: 9.50 pictures/s (16 pictures, 105 ms each on average; ...; CPU build phase 95.1 ms + wait 9.7 ms ...)`. **For an A/B compare the build
phase** (the continuous figure) as well: the picture rate is quantised in V-blanks (5, 6 or 7 of them: 12.0, 10.0, 8.6 a second), a change that does not move a
picture over a step does not show in it. Sixteen pictures vary by about +-0.3 a second between runs of a different seed of the game's own timing; the build phase
by about 1 ms.

### 1.4 Calibration against the Pocket (measured)

| | pictures / s | picture |
|---|---|---|
| Pocket, 60 Hz output (the owner's measure) | **9.2** | |
| RTL simulation, 5 snapshots, 16 pictures | **9.50** | 105 ms = 6.3 V-blanks; 7 / 6 / 7 / 7 / 6 V-blanks in the first picture of each snapshot |
| per snapshot (guest 55 / 65 / 75 / 85 / 95 s) | 9.46 / 10.90 / 8.56 / 8.56 / 9.99 | render 40 / 27 / 30 / 33 / 52 ms |
| the same, sound CPU held in reset (no ARM, no channel) | 9.70 | build phase 94.3 ms (-0.8 ms) |
| Flycast (CPU of one cycle an instruction, same game): the same scene | 10-12 | 83-100 ms (not CPU-limited like the Pocket) |

The two are within 3 %; the snapshots at 75 and 85 s sit at 7 V-blanks, which on the Pocket would show as the 8.6 a second moments of the 9.2 average.

## 2. NO_AUDIO: the sound taken out in layers

Macro `NO_AUDIO` (pocket build: `NO_AUDIO=1` in the environment of `tools/pocket_build.sh`; simulation: `+define+NO_AUDIO=1`). The sound is put back by building without it.
(Level 2 of the measurements below, without the ARM7, was a macro `NO_AUDIO_ARM` that is no longer in the code.)

| level | what is not built | area (synthesis of the release configuration, `MAP_ONLY`, area technique) | boots |
|---|---|---|---|
| 0 (release) | | 18,286 ALMs, 27,428 ALUTs, 24,288 registers, 59 DSP | |
| **1** | the 64 channels (`aica_chan`: the AICA_STUBCH stub: every voice reads as ended, the current address a sample counter, the output 0), the DSP and mixer (already out in the release), `dc_resamp` and the 48 kHz stream (silence). **Kept**: sound RAM (in the SDRAM), `aica_reg` with its timers and interrupts, the ARM7 and its handshake | **17,636** (-650 ALMs, -1,061 ALUTs, -568 registers, -1 DSP) | **BIOS** (RTL simulation, 250 M clocks: every counter equal to level 0: audio samples 110,249, 33,749,956 pixel enables, 5,012,562 video memory reads, 2,205,541 writes, last pc `8c09ed16`, the same visits of `8c09b900`); **JSR** to the title flyover (Flycast `FCT_STUBCH=7`); **Sonic Adventure** to the title (same) |
| **2** | also `arm7_core`: it never asks for the bus (no fetches of the sound RAM either) | **17,189** (-1,097 ALMs, -1,890 ALUTs, -830 registers) | **BIOS**: not run in the RTL (the bench cannot name a design this small: Verilator inlines the modules `tb_bios.cpp` reaches); in Flycast the BIOS boots (both games pass it). **Sonic**: title. **JSR does not boot**: "NOW LOADING" for ever, the main CPU in the sound driver's loop at `0x8c28cc44` that polls a flag in sound RAM (`0xa0812400` region) for the ARM7's answer, with the G2 DMA suspended and resumed around each poll |

Flycast switches for these tests (`tools/flycast_noaudio.patch`, on top of `tools/flycast_trace.patch`): `FCT_STUBCH=7` (channels read as ended, no key-on, CA a counter),
`FCT_NOARM=1` (the sound CPU never runs), `FCT_ARMRESET=<guest ms>` (registers cleared and the sound CPU restarted at that time), `FCT_NOAICA=1` (nothing).
A level-2 stub that answers JSR's handshake would have to implement the SEGA sound driver's mailbox (what the ARM7 program writes where): not tried; **level 1 is the
level to use**, and its 650 ALMs are the ones to spend (they come back with the sound: the performance work that needs them must find its area elsewhere, section 5).

**Does the audio slow the game?** The simulation with the sound CPU held in reset from the start (stubs `n<N>.rom`: `SND_RUN=0`, no ARM7 fetches, no channel running) over the
same five snapshots: **9.70 pictures a second, build phase 94.3 ms** against 9.50 and 95.1 ms: -0.8 ms, -0.9 % of the CPU's time. The sound RAM's requests
(DBG_PROF's `sound_ram_req`, section 6) show the cost on the Pocket's own memory.

The BIOS run was repeated on the final tree (probe, `DMA_BURST` ports, default configuration): 250 M clocks, every counter equal to the first run (110,249 samples, 33,749,956 pixel enables,
5,012,562 video-memory reads, 2,205,541 writes, last pc `8c09ed16`).

## 3. Cycle accounting of one picture (measured, RTL simulation, 16 pictures of the five snapshots, mean)

One picture = 10.53 M clocks (105.3 ms; 6.31 V-blanks of 1.668 M clocks). `tools/jsr_acct.py` over the logs of `tools/jsr_bench.sh`.

### 3.1 The CPU

Every clock is charged to the first cause that applies (`PIC` line); the **issue-slot view** (`ISSPIC`) says why the next instruction did not issue.

| cause | clocks a picture | share | issue-slot view: why no instruction issued |
|---|---|---|---|
| instructions retiring | 4.787 M | 45.5 % | **issued** 5.123 M (48.7 %): 4.787 M instructions in 5.123 M issue slots (some take two micro-operations) |
| FPU | 1.547 M | 14.7 % | **FP hazards 2.161 M (20.5 %)** (the order the clock is charged to differs) |
| operand side (replay: a data miss) | 0.929 M | 8.8 % | **cache-miss replay 0.861 M (8.2 %)**, **load-use 0.740 M (7.0 %)** |
| front end | 0.404 M | 3.8 % | **instruction buffer empty 1.378 M (13.1 %)** (+ after a redirect 0.011 M) |
| other pipeline (load-use 0.205, issued-not-retired 2.108, no hazard 0.273, SR / delay slot / misc 0.034) | 2.619 M | 24.9 % | redirect (a branch) 0.130 M (1.2 %), misc 0.101 M, delay slot 0.019 M, control registers 0.005 M |
| TA backpressure (a store-queue beat waits for the TA) | 0.133 M | 1.3 % | |
| store waits | 0.111 M | 1.1 % | |
| frame-wait loops (JSR spins in `0x8c227a30-0x8c227a80`, not marked in this table) | counted in "retiring" and "other" | 21-23 % of all clocks (4.1) | |

**CPI = 10.53 / 4.787 = 2.20.** Per instruction: issue 1.07 + FP 0.45 + empty buffer 0.29 + replay 0.18 + load-use 0.15 + redirect 0.03 + other 0.04. 4.787 M
instructions per picture include the spin loop's 1.8 M (at 0.6 an instruction a clock) in the pictures that have one of 2.6 M clocks: the **build phase alone**
executes 3.7 M instructions at CPI 2.4.

Details of the stalls:

| | clocks a picture | |
|---|---|---|
| FPU, "operand not ready" (the FMA's dependent latency) | 0.828 M | 8 % |
| FPU, behind an exclusive op: FTRV 0.400 M, FIPR 0.169 M, FSCA 0.031 M, others 0.024 M (FDIV / FSQRT 0: they run in the background) | 0.624 M | 6 % |
| FPU, write calendar / other | 0.035 M | |
| I-cache fills | 10,108 a picture, 30 clocks outstanding each (0.305 M) | the 32 KiB direct-mapped I-cache (`ICACHE_DM32`) |
| operand-cache line fills | 43,827 a picture, 30.9 clocks each (1.355 M outstanding, 12.9 % of the time; 0.93 M of it stalls) | `DCACHE32`, `DCACHE_EF` |
| uncached reads | 327 a picture, 10.7 clocks each (3.5 K) | |
| core stores 571.8 K (bus writes 367 K: 153 K store-queue burst beats = 38 K bursts), operand load misses 54.2 K | | write-through, 2-clock store |
| TLB / UTLB | none: the core has no MMU, the game runs in P1 / P2 (0 clocks) | |
| branches | redirect bubbles 0.130 M (1.2 %); BHT1 | |

Instruction mix (Flycast's trace of one picture, 4.18 M instructions, **measured**): FP 34 % (`fmov` loads / stores 21.9 %, fadd / fsub / fmul 5.3 %, FTRV / FIPR / FMAC 2.8 %, float / ftrc / fldi /
fneg ... 3.9 %), conditional branches 6.2 %, rts / jsr / jmp 1.9 %, bra / bsr 0.7 %, the rest (integer ALU and memory) 57 %. The profile is **flat**: after the wait loop
no 256-byte region has more than 5.4 % of the clocks; 19 regions hold half of the rest and 89 four fifths (4.1).

### 3.2 The TA, the render, the V-blank (measured)

| | clocks a picture | |
|---|---|---|
| TA data per picture | 121,528 beats = 0.97 MB (30 K 32-byte parameters) | sent by the PVR DMA (store-queue busy 0 in the spin windows): the lists after the build |
| TA busy (states other than IN) | 1.05 M: PWAIT 0.261, TWAIT 0.393, EWAIT 0.097, BIN 0.154, EMIT 0.052, PROG 0.030, GO 0.023, CLOSE 0.020, TRI 0.017 | TWAIT / PWAIT / EWAIT: the TA waiting for video-memory writes (0.75 M) |
| TA not drained | 0.903 M | |
| the CPU waits for the TA (beat not accepted) | 0.133 M (1.3 %) | |
| render (STARTRENDER -> render done) | 3.60 M = 36.0 ms: ISP 1.45, TSP front end 1.49, TSP 0.29 (26 / 27 / 30 / 33 / 52 ms in the five snapshots) | overlaps the next build; never the limit here |
| V-blank wait (last list end -> next STARTRENDER) | 0.97 M (9.7 ms) | the V-blank grid |

### 3.3 The shape of one picture (snapshot 9, the 7-V-blank one; clock in millions, window of 0.5 M clocks of `+every=500000`)

```
 10.96  STARTRENDER of the previous picture (at the V-blank)                                  render of it runs 11.5 - 14.0 (ISP / TSP, 100 % busy)
 11.09  LISTINIT                                                                              CPU: build phase, IPC 0.40: 8.5 M clocks, 3.7 M instructions
 19.59  list end 4 (translucent) ... the CPU has sent the lists and spins in 0x8c227a30..80    spin: 87 % of the clocks in the wait loop, IPC 0.6
 19.6-21.0  the TA busy 70-90 % (PWAIT, TWAIT, EWAIT: video-memory writes), the CPU's TA beat stalls 133 K + 229 K clocks (backpressure)
 21.0-22.0  the TA starved: IN 95 %, the DMA feeds one beat in 16 clocks (31 K and 32 K beats in 0.5 M clocks each)   list ends 1, 2, 8 at 20.5, 21.1, 21.6
 21.68  list end 16 (punch-through): the last
 22.63  V-blank: STARTRENDER of this picture (0.95 M clocks after the last list end)
```

**The build phase is 73 % of the picture, the lists' DMA -> TA phase 17 %, the V-blank wait 9 %.**

## 4. What bounds the picture rate

### 4.1 The wait loop is 21-23 % of the clocks, and it is not the CPU's

`+prof` over snapshots 9 and 12 (90 M clocks) by 256-byte block of main RAM (`tools/jsr_hot.py`; clocks of the retiring PC by cause):

| code | share of all clocks | executing | FPU | operand miss | front end | other | what it is |
|---|---|---|---|---|---|---|---|
| `8c227a00` | **20.9 %** | 68 | 0 | 0 | 0 | 28 | **the wait loop**: `while (flag at 0x8c32f470 != 0 && V-blank count <= limit) call the idle hook (0x8c225b50: `rts; nop`)`, and the loop of `0x8c227a2e` that waits for each list's end |
| `8c237500` | 5.4 % | 64 | 0 | 7 | 0 | 21 | the vertex copy: `pref`, `fmov @r4+,fr` x 6, `fmov fr,@-r14` into the store queue (the 8-way unrolled body of `0x8c2375a0`) |
| `8c235000` | 4.7 % | 28 | **43** | 10 | 0 | 19 | FP code |
| `8c24ca00` | 3.4 % | 38 | 26 | 4 | 0 | 32 | |
| `8c225b00` | 3.0 % | 25 | 0 | 0 | 22 | 44 | the idle hook and its caller: `rts` / `jsr` per spin turn |
| `8c237600` | 2.7 % | 27 | **51** | 4 | 0 | 18 | the vertex transform: `ftrv xmtrx,fv4`, `fdiv fr6,fr7`, `fmul` x 4, `fmov fr,@-r2` into the store queue, `ocbi`, `pref` |
| `8c295e00` | 2.5 % | 38 | 29 | 12 | 2 | 19 | |
| `8c233a00` | 2.0 % | 43 | 10 | 16 | 0 | 26 | |
| `8c258100` | 2.0 % | 24 | 49 | 10 | 0 | 17 | |
| `8c296000` / `8c296f00` / `8c24cb00` / `8c257f00` / ... | 1.2-1.9 % each | | 24-49 | | | | |

The profile is flat: 19 blocks of 256 bytes (excluding the wait loop) hold half of the rest, 89 hold four fifths. There is no hot loop to micro-optimise away: the
CPU work is about 3.7 M instructions spread over a big program, dominated by FP code (`fmov`, `ftrv`, `fdiv`, `fmul`) in which the FPU's stalls are 25-50 % of the clocks.

The wait loop's clocks go (`+idle=8c227a,8c227b`, snapshots 9 and 12, six pictures): **wait while the TA is busy 0.70 M (7.4 %), wait while neither the TA nor the render is busy 1.46 M
(15.5 %), wait while the render is busy 0.001 M**. The loop waits for the TA's work on the lists the DMA sends, and then for the V-blank; it never waits for the render.

### 4.2 The PVR DMA feeds the TA at 0.4 - 0.5 bytes a clock

`dc_dma` reads main RAM **one 64-bit beat at a time** (`mrd_burst[4] = 1'b0` in `dc_sys`; `D_RD` -> `D_RDW` -> `D_WR` -> `D_NEXT` for each beat; a comment says the 256-bit buffer
"is not worth the speed") and writes it to the TA as a beat of a burst. Measured in the windows of the spin: **31 K and 32 K beats in 0.5 M clocks = one beat in 16 clocks**,
while the TA sits in `IN` (waiting for input) 95 % of those windows. The lists of a picture (0.97 MB: the build writes them into main RAM, then the DMA sends them) go out after the
build, so this is on the critical path. Experiment `DMA_BURST` (new macro of `dc_dma`: the PVR DMA reads its 32-byte unit as one 4-beat burst into a four-beat buffer; the G2 DMA
unchanged; +192 flip-flops): the first two pictures of each of the five snapshots (10 pictures, same windows, `tools/jsr_bench.sh` with `DEFS=+define+DMA_BURST`): **the lists' tail (first to last list end) 1.80 M -> 1.36 M clocks
(-0.44 M, -25 %)**, build + tail 9.63 M -> 9.19 M, the picture period 10.68 M -> 10.01 M = **9.37 -> 9.99 pictures a second (+6.6 %)**: snapshots 5, 9 and 11 have a picture each that drops from 7 to 6 V-blanks
(per snapshot, V-blanks of the two pictures: 5: 7, 6 -> 6, 6; 7: 6, 5 -> 6, 5; 9: 7, 7 -> 7, 6; 11: 7, 7 -> 6, 6; 13: 6, 6 -> 6, 6). Functionally: the TA receives the **identical stream of 134,940 beats** (area, last, data;
`+talog`) over the first full picture of snapshot 9. Only a quarter of the tail goes: the other three quarters are the TA's own work (TWAIT / PWAIT / EWAIT on video-memory writes), the five list-end interrupts the
game waits for one after the other, and the CPU's cost of serving them; the burst alone does not pull a 7-V-blank picture over the next step in every scene (the 6th V-blank of snapshot 9 is missed by 0.2 M clocks).

### 4.3 What the V-blank grid does

A picture takes a whole number of V-blanks (16.68 ms): the build + lists end at some point and the game waits for the next V-blank before it writes STARTRENDER. Mean wait 0.97 M clocks
(9.7 ms, 9 % of a picture); it is a pure rounding, **not** a cost that a faster path could remove: it moves with the speed. What counts is how many V-blank steps the CPU + TA phase
fits in: CPU + TA time of 9.6 M on average (7.8 M of build + 1.8 M of tail; 10.6 M in the heavy scenes) -> 7 V-blanks in two of five snapshots, 6 in two, 5 in the lightest.

### 4.4 Why CPI is 2.2 and what the floor is

The core is single-issue: 1.07 issue slots an instruction (micro-operations of `fmov` with SZ = 1, `mac`, ... ) is the floor of the build phase's 3.7 M instructions: **3.97 M
clocks** with every stall gone. The stalls on top are 5.5 M clocks of the 10.53 M (50 %): FP hazards 2.16 M, instruction-buffer starvation 1.38 M, data-miss replay 0.86 M,
load-use 0.74 M, redirects 0.13 M (they overlap in time, so the sum is the picture only through the issue-slot view of 3.1). Sonic's 3.5 is the same accounting with more FP (35 % of
its instructions are FP-class and take 70 % of its cycles: docs/cpu-perf.md).

### 4.5 What 20 pictures a second would need

CPU + TA time = LISTINIT to the last list end (build 7.8 M + tail 1.8 M = 9.6 M on average over the 10 pictures; 10.6 M in the heavy scenes); the picture also has 0.2 M of V-blank slack.

| rate | V-blanks a picture | clocks a picture | CPU + TA time allowed | cut against the mean 9.6 M | against the heavy scenes 10.6 M |
|---|---|---|---|---|---|
| 8.6 / s | 7 | 11.68 M | 11.5 M | (the 75 s and 85 s scenes today) | |
| 10 / s | 6 | 10.01 M | 9.8 M | 0 % (reached by the 7 -> 6 scenes) | -8 % |
| **12 / s** | 5 | 8.34 M | 8.1 M | **-16 %** | **-24 %** |
| 15 / s | 4 | 6.67 M | 6.5 M | **-32 %** | -39 % |
| **20 / s** | 3 | 5.00 M | **4.8 M** | **-50 %**: the build's issue-slot floor is 3.97 M, the tail 0.4 M: CPI 1.1 with every stall gone | -55 % |

20 a second therefore needs a dual-issue CPU or 30 % fewer instructions (the game's code, not ours), **in addition to** removing nearly all stalls and the DMA tail; the render (26-52 ms) would
also have to stay under 50 ms in every scene (the 95 s snapshot is at 52 ms: ISP at two pixels a clock). 10 and 12 a second are the realistic steps, 15 a stretch.

## 5. Prioritised opportunities

Clocks are per picture (mean 10.53 M; the build phase 8.5 M), **measured** where it says so and **estimated** otherwise (an estimate is the share of a measured stall that a
change of that kind has removed in earlier work: docs/cpu-perf.md, docs/perf-all.md, docs/gpu-perf.md). "ALMs" are estimates; the device is at 99 % (18,272 of 18,480 in the
release fit): any change that needs area has to find it (the release's cuts, `NO_AUDIO` frees 650 but the sound returns). The steps of 4.5: **12 a second needs -1.5 M clocks of CPU + TA time on average (-2.5 M in the heavy
scenes, 10.6 M now)**, 15 a second -3.1 M (-4.1 M), 20 a second -4.8 M (-5.8 M).

### 5.1 GPU / SoC side (the lists' path: DMA -> TA -> video memory; 17 % of a picture, 1.8 M clocks, 0.44 M of it removed by G1)

| # | change | clocks saved | ALMs | risk |
|---|---|---|---|---|
| G1 | **PVR DMA burst reads** (`DMA_BURST`: 32 bytes as one burst; overlapping the next read with the writes of the previous four beats would win more) | **measured -0.44 M** (-4 % of a picture; +6.6 % pictures / s) | +100 (192 flip-flops) | low: one master of `dc_bmux` (the burst read exists for the CPU); the TA's input path unchanged; regress: `tb_soc` / `tb_frame` TA streams, the BIOS |
| G2 | **the TA's waits for video-memory writes** (TWAIT 0.39 M, PWAIT 0.26 M, EWAIT 0.10 M in a picture: after G1 the TA is the limit of the tail): longer record queue, the long write of `gpu_ta` (`docs/perf-all.md` 6) already in; list-entry write combining | est. 0.2 - 0.35 M | +50 - 150 | medium (`gpu_ta` micro-program) |
| G3 | **the last list's tail**: the game waits for each of the 5 list-end interrupts in turn; an earlier list-end interrupt (raised when the last word is *accepted* by the TA, before the binning drains) | est. 0.1 - 0.2 M | +10 | medium: the game may read lists it expects complete |
| G4 | **ISP at two pixels a clock** (`CUT_ISPL1=0`, +665 ALMs, does not fit without cuts): render 26 - 52 ms -> 21 - 42 ms | 0 now (the render is hidden behind the build); **needed at 4 V-blanks and under** for the 95 s scene (52 ms) | +665 | high (fit) |
| G5 | the V-blank grid: nothing to take (9.7 ms of rounding that moves with the speed) | 0 | | |

### 5.2 CPU side (the build phase: 73 % of a picture, 3.7 M instructions, CPI 2.4)

| # | change | clocks saved | ALMs | risk |
|---|---|---|---|---|
| C1 | **front end: the instruction buffer is empty 1.38 M clocks (13 %)**; I-cache fills explain 0.31 M, the rest is fetch starvation after taken branches (about 5.5 % of the instructions are taken branches). Fetch two instructions a clock into the buffer, a next-line prefetch, a target buffer for taken branches (the BHT1 predicts the direction only) | est. 0.5 - 0.7 M | +150 - 300 | medium: the I-cache read was the worst path in 3 of 6 seeds (`ICACHE_DM16`) |
| C2 | **FPU**: 2.16 M (20 %). (a) the dot-product unit (`FIPR_SER = 0`): FTRV 0.40 M + FIPR 0.17 M of exclusive-busy stalls; (b) a shorter dependent latency of the FMA (the 0.83 M "operand not ready" are mostly chains `ftrv` -> `fdiv` -> `fmul`); (c) `fmov` loads / stores (22 % of the instructions) not holding the FPU for 3 clocks | est. (a) 0.3 - 0.4 M, (b) 0.2 - 0.3 M, (c) 0.1 - 0.2 M | (a) +900, (b) 0 - 100, (c) +50 | (a) known: -3 % on Sonic; (b) the FMA is a timing-critical block; (c) medium |
| C3 | **operand side**: replay 0.86 M + load-use 0.74 M. 43.8 K line fills of 31 clocks: a next-line prefetch (`NOPF` is on in the release: +106 ALMs and timing), critical-word-first is in (`DCACHE_EF`); an open-page policy for the SDRAM's sequential accesses; a one-clock shorter load-use | est. 0.3 - 0.5 M | +100 - 250 | medium: the operand cache's tag banks were a failing path |
| C4 | **dual issue** (the SH-4 pairs an integer / branch with a load / store / FP instruction): issue slots 5.12 M -> about 3.9 M | est. 1.0 - 1.3 M | +1,500 - 3,000 | very high: no room in the device, the issue stage is the timing's worst class |
| C5 | fewer instructions: none to take (the code is the game's; the profile is flat) | | | |

### 5.3 The order, and what each step makes of the picture

1. **G1** (measured above, cheap, low risk), then **G2 / G3**: the lists' tail 1.8 - 2.0 M -> about 1.0 M.
2. **C1** and **C3** (front end, operand side): -0.8 to -1.2 M together, 300 - 500 ALMs; **C2 (b), (c)** for another -0.3 to -0.5 M. The CPU agent's list in this order.
3. Together **about -1.8 to -2.7 M clocks** (-19 to -28 % of the CPU + TA time of 9.6 M; the sum of G1 0.44, G2 / G3 0.3 - 0.55, C1 0.5 - 0.7, C3 0.3 - 0.5, C2 (b) (c) 0.3 - 0.5): the 7-V-blank scenes
   drop to 6 and the 6-V-blank ones towards 5: **about 11 - 12 pictures a second** over the attract (10 is reached by G1 and a little more). That is the target to give the next two agents: **12, not 20**.
4. 15 a second needs the CPU + TA time at 6.5 M clocks (-32 %) as well: C2 (a) and ISP L2 / area for it: not without removing something else from the device.
5. 20 a second: C4 (dual issue) **plus** all of the above, or 30 % fewer instructions: not reachable at 100 MHz with this device; the user should know before the next agents start.

## 6. The hardware probe `DBG_OVERLAY=2` (what the Pocket can read)

`DBG_OVERLAY=2` in the environment of `tools/pocket_build.sh` (macro `DBG_OVERLAY` of `dc_top`, `core_top` draws it; it was `DBG_PROF` before 2026-12-10) puts 128 squares of 8 x 8 pixels at the top left of the picture, four
rows of 32, white = 1, most significant bit first: **16 fields of 8 bits**, each over a window of 2^27 clocks (1.342 s), the last window's figures shown. The probe needs the
CPU's retirement counts: build the CPU netlist with `CPU_PCOUT=1 tools/cpu_vqm.sh` (`tools/prof_fit.sh` does it with `DBG_OVERLAY` set; `dc_pocket` observes the CPU with the overlay). Cost: about 60 registers
and 150 ALUTs (the counters are 17 bits, sampled every 256 clocks). `tools/profread.py <capture>...` decodes 1280 x 720 captures (a square is 24 x 24 pixels at x = 160 + 24 c,
y = 24 r in the 240p core; `PROF_PX=12 PROF_PY=12` for a 480p one) and prints the fields as rates, fractions and CPI; give it several captures a second apart and it averages the
distinct windows (the window number is field 0).

| field | name | unit |
|---|---|---|
| 0 | window number | wraps at 256 |
| 1 | V-blanks | count (80.4 a window at 59.94 Hz) |
| 2 | renders ended | count: **pictures / 1.342 s** |
| 3 | renders started | count |
| 4 | render busy | x/256 of the clocks |
| 5 | TA unable to take a word | x/256 |
| 6 | TA words taken | x 64 K beats (512 KB) |
| 7 | CPU instruction fills outstanding | x/256 |
| 8 | CPU operand line fills outstanding | x/256 |
| 9 | CPU uncached reads outstanding | x/256 |
| 10 | instructions retired | x/256 of one a clock (IPC; CPI = 256 / field) |
| 11 | CPU bus write beats | x/256 of the clocks |
| 12 | video-memory read outstanding | x/256 |
| 13 | video-memory write queue full | x/256 |
| 14 | sound-RAM requests | x/256 (the sound's use of the SDRAM: compare a kit with and without `NO_AUDIO`) |
| 15 | instructions retired in the 256-byte block `PROF_WAIT` (default `0x0C227A00`: JSR's wait loop) | x/256 of one a clock |

What to expect from the simulation (the same probe built into `snap_top` with `+define+DBG_PROF +define+PROF_WBITS=21`, a 2.1 M-clock window, snapshot 9): in the build windows IPC 0.35-0.41,
operand line fills outstanding 15-16 %, instruction fills 3-4 %, bus write beats 4-6 %, video-memory read 7 % and **sound-RAM requests 33 %** (the ARM7's polling of its RAM with the sound CPU
kept: the number to compare between a kit with and without sound); in the window of the spin before the first STARTRENDER IPC 0.57 and the wait-loop field 0x75 = 0.46.

### 6.1 The fits, and what the coordinator does on the Pocket

Whole-system fits of the release configuration (`tools/nightly.env`: the CPU as the netlist of `tools/cpu_vqm.sh` with `CPU_PCOUT=1`, the rest with the area technique, router effort as
`tools/pocket_batch.sh`) + `NO_AUDIO=1` + `DBG_OVERLAY=2` (10 minutes a fit on this machine), seeds picked at random (a configuration gets 4 seeds):

| tree | seed | ALMs | worst of the 16 analyses |
|---|---|---|---|
| probe v1 (no wait-loop field) | 5501 | 17,948 (97 %) | **-0.050 ns** |
| | 5502 | 17,547 (95 %) | -0.349 |
| | 5503, 5504 | stopped in synthesis (the probe changed) | |
| probe v2 (the committed one) | 5601 | 18,013 (97 %) | -0.314 |
| | 5602 | 17,964 (97 %) | -0.363 |
| | 5603 | 18,014 (97 %) | -0.383 |
| | 5604 | 18,018 (98 %) | -0.427 |

**No seed closed timing, so there is no kit** (the rule: only timing-clean bitstreams go on the SD card; 5501's -0.050 ns must not be installed), and the campaign's fit budget (8) is spent. The
design is at 97-98 % with the probe's counters and the netlist's observation ports; the release itself closed with one seed in a sweep (seed 841). What can be done: (a) 4 more seeds of the
v1 probe (the nearest, -0.050) or of a lighter probe (fields 1-5, 10 and 15 only) when the budget allows; (b) keep the probe in simulation (it is verified there) and measure the
Pocket's rate the way it was measured before (`tools/fps_from_capture.py --thr 1.0` on a 32 s capture of the 60 Hz output, the title with PRESS START left alone), which is what the owner's 9.2
is. **When a kit exists**: `tools/pocket_kit.sh <build dir> ~/pocket-bitstreams/dreamcast-prof-<tag>`, install it as the other kits (backup the SD, the pair rule), boot Jet Set Radio (the kit has no
sound: `NO_AUDIO=1` boots it), leave the title alone, and take a 1280 x 720 capture every 1.5 s for 20 s; `python3 tools/profread.py shots/*.png` prints the fields
(`renders ended / 1.342 s` is the picture rate; field 15 / field 10 is the share of the retired instructions that are the wait loop; field 14 is the sound RAM's use, 0.33 in simulation with the sound
CPU kept).

## 7. What was added (commits of branch `prof`)

* `rtl/aica/aica_top.sv`, `rtl/soc/dc_sys.sv`'s `NO_AUDIO` (the resampler, in `pocket/target/core_top.sv`), `tools/pocket_build.sh` (`NO_AUDIO=1`, `DBG_OVERLAY=2`).
* `rtl/soc/dc_top.sv`, `rtl/soc/dc_pocket.sv`, `pocket/target/core_top.sv`, `tools/profread.py`: the hardware probe (the `dbg_s` bus is 128 bits).
* `sim/soc/tb_snap.cpp` (+ `Makefile` `SNAPCF`): `LISTINIT` event, `PIC2` line, `+idle=`, `+pctrace=`, a dense `+prof=` (the map made it 10 times slower), the probe's value in
  `DBG_PROF_TB` builds. `tools/snap_stub.py` `SKIP_ADST=1`.
* `tools/jsr_bench.sh`, `tools/jsr_report.py`, `tools/jsr_acct.py`: the benchmark. `tools/flycast_noaudio.patch`: Flycast's `FCT_NOARM`, `FCT_ARMRESET` (and the earlier `FCT_STUBCH`, `FCT_NOAICA`).
* `rtl/soc/dc_dma.sv`, `rtl/soc/dc_sys.sv`: the `DMA_BURST` experiment (macro, off by default).
