# Dreamcast on the Pocket: hardware results and how they were measured

Notes kept in the repository so the progress is not lost with a scratch directory. Dates are 2026.

## Kits tried (Sonic Adventure, USA Rev A)

| kit | what it is | result on the Pocket |
|---|---|---|
| hq7 | null sound block | boots |
| hx6 | null sound block + extra vertical blanking (XSH=3) | Dreamcast logo, Sonic's "Memory card not ready" alert, then black |
| xt48 | real AICA (with the cuts in `audio-cuts.md`) + XSH | BIOS "Set Date/Time" screen (clock 0 -> see below) |
| xv62 | same, clock starts at 2001-01-01 | date screen again (the Pocket's 2026 calendar was loaded into the clock) |
| xc94 (clean, +0.113 ns) | same, Pocket calendar not loaded (`core_top`: `rtc_set` held low, commit e22a7d4) | 2026-11-26: no date screen; logo (rotated 90 degrees, torn), "PRESENTED BY SEGA" (grey), alert, SEGA logo, black for more than 2 minutes; Start has no effect |

The bitstream of xc94 is kept in `~/pocket-bitstreams/dreamcast-xc94-from-sd/` (a copy of the SD's `Cores/tortuga.Dreamcast`).

## BIOS "Set Date/Time" rule (measured with a reference emulator)

The BIOS accepts the clock only if the date stored in the flash (system block at 0x1c042, seconds since 1950 in two
16-bit halves) <= clock < stored + (about 30 days .. 1 year); a stored 0 is "unset". The Pocket's flash image stores
2001-01-01 (1609459200 = 0x5FEE6600), so the clock must start at that date and the Pocket's calendar must not be loaded.

## Sonic's movie start stall

The CPU is about twice as slow as the original's; Sonic's per-frame routine from V-blank-in outlasts the blanking and its
frame sync (wait for line 0) never runs. Extra blanking lines (`gpu_spg` XSH: `SPG_LOAD.vcount >> XSH`, default 3 in the Pocket
build) fix it in the reference emulator with a CPU twice as slow. Frame: 589 lines, 53 Hz.

## Sound block in simulation

`sim/aica` `make drv` runs `aica_top` (with the Pocket cuts) on Sonic's sound driver from a sound RAM image taken when the
main CPU releases the sound CPU's reset; the main CPU's traffic can be replayed (`REPLAY`, a log of `dt kind offset data`
lines: `A` bytes written to sound RAM, `R` register writes). The counters the main CPU polls (0x13a18 / 0x13a38) advance like
the emulator's and the movie's audio level matches within 5-10 %. What is not proven: the I2S output and resampler on hardware.

## Sound probe (2026-11-26): kit `~/pocket-bitstreams/dreamcast-aud-s114` (macro DBG_AUD, clean +0.110 ns)

Eight flags that stay set, drawn as squares at the top left of the picture (the leftmost square is bit 7): sample valid, a non-zero
sample, the sound CPU's reset released, 256 sound CPU fetches, its FIQ, a write by it, a write by the main CPU into the sound RAM,
a channel read the sound RAM. On the Pocket, after the SEGA screen: bits 0, 2, 3, 4, 5, 6 set; **bit 7 (no channel ever read the RAM) and
bit 1 (no sample that is not 0) clear**. The sound CPU runs and gets its fast interrupts, the main CPU writes the sound RAM, but no channel
ever plays. The capture card's audio (hw:2,0, N64 reads RMS 2500-4000 there) is digital silence for the whole run.
The BIOS bench (`sim/soc` `make bios`, `AUDLOG=1`) agrees up to 120 M cycles: the BIOS clears the registers (~500 k accesses), releases the
sound CPU at 30.78 M cycles, 1.1 M fetches by 120 M, no channel reads yet.

## Why Sonic stopped after the SEGA logo (found 2026-11-27)

The probe builds (macro `DBG_AUDPC`, `AICA_NULL`) showed, from about 80 s after Run: an FPU error (FPSCR cause E, DN = 0) in a `FADD` of Sonic's vertex code
(`0x8ceb1762`, right after an `FTRV`), the exception handler then hit a second exception with SR.BL = 1 (the core resets: EXPEVT 0x020, vector 0xA0000000) and the BIOS's
reset path hung at 0xA000011c with Holly's interrupts frozen. The operands: A = 0x42e81648 (the same as in Flycast), B = 0x00000100, a denormal; in Flycast B is
0x44002000 (512.5, a float bias), from the 8 bytes `[0x44002000, 0x100]` at 0x8cee8090 (RAM snoop: the RAM held exactly those). The cause: `FMOV @Rm,DRn` with SZ = 1
put the word at the higher address in the even register (`sh4_decode.sv`); little-endian it must be the lower one. Fixed in the decoder (loads and stores), test `tests/asm/fmovd1.S`.

## Result with the fix (2026-11-27): sound and the main menu

Kit `dreamcast-fmovfix-s602` (real AICA, +0.005 ns): with `dc-start --alert --audio 230` the capture card hears the game (silence for about 89 s, then the opening's music,
RMS 100 .. 10,000, never heard before), the SEGA logo and the "Memory card not ready" alert pass, the opening movie shows black (the YUV converter is a stub,
`audio-cuts.md`), then the title screen "Sonic Adventure / PressStartButton" and, after Start, **the main menu (Adventure, Trial, Options, Internet)**
(probe kit `dreamcast-an9-s703`, `AICA_NULL`, same CPU). Without `--alert` the game waits at the alert for a button (the poll loop at 0x8c642058 is that wait, not a hang).
Tearing lines show on some frames (the 589-line frames against the Pocket's scaler, still open). Next: Adventure / a software VMU.

## Black and silent after Adventure (2026-11-27, real AICA)

Probe kits `dreamcast-rp1-s810` .. `rp3-s1005` (macro `DBG_AUDPC`, real AICA): after Start and A on "Adventure" the V-blank / H-blank events keep coming at the frame rate
(counts +320 every 6 s) but the writes to SB_ISTNRM stop (2330, frozen), ISTNRM shows V-blank in/out and H-blank pending, IRL level 6, no AICA or drive line, and the PC samples
sit in the game's context-save / restore code (0x8c65e980-0x8c65eb84) and at 0x8c00f504 = VBR + 0x104, the general exception vector (the game's VBR is 0x8c00f400). So the CPU
takes a general exception again and again (the handler returns with RTE to the instruction that faults), not an interrupt storm. Flycast (reios BIOS, keys through xdotool): Sonic
programs the level-6 mask 0x2807EC and level 4 0x07F000, the video mode does not change. The exception's code, SPC and TEA are the next thing to read (probe `rp4`: last general
exception, TEA, EXPEVT in turn; seeds 1101-1209 and 1201-1206 did not close timing with that overlay).

## Open items

- After the SEGA logo the picture stays black. Candidates: the movie plays with no picture because the YUV conversion is a stub
  (writes nothing: `audio-cuts.md`), or the game is stalled. Sound is not yet heard by anyone.
- Logo rotated 90 degrees and torn lines on the first screens (suspect 589-line frames against the Pocket's scaler).

## Test rig (outside the repository: `~/projects/pocket-rig`)

`pocket-to-pc` (Pocket off, SD to the PC, mounted at `/mnt/pocket`), copy the core, `dc-run` (SD back, power on, openFPGA
Console list; the list keeps the last platform highlighted, so go to Dreamcast by hand: it sits three rows below Channel F),
A to open, A to run; pad presses go through `ssh 192.168.1.67 procon tap <button> [seconds]` (hold 0.3 s for the game to see
them). HDMI capture at `/dev/shm/pocket_hdmi/latest.jpg` lags about 5 s.
