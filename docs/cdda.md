# CD-DA: the audio tracks of the disc (branch `cdda`, macro `CDDA`)

ChuChu Rocket! has no music on the Pocket: its music is Red Book audio on the disc (tracks 2 and 4-18 of the dump are raw 2352-byte audio sectors, 44.1 kHz 16-bit stereo, 75 sectors a second,
176,400 bytes a second). The drive (`rtl/soc/dc_g1.sv`) used to acknowledge CD_PLAY and CD_SEEK and do nothing, and answered REQ_STAT with an error. With the macro **`CDDA`** the drive plays.
Without the macro the RTL is the one it was (the equivalence bench `sim/g1_eq` against the tree before: 8 seeds of 400 commands, identical in every clock).

## 1. What the game sends (ChuChu Rocket!, traced in Flycast)

A Flycast build with a log of the packets (`FCT_GDLOG=1`: `core/hw/gdrom/gdromv3.cpp`, and of the CD inputs' levels, `core/hw/aica/sgc_if.cpp`; the scripts `gnov.sh`, 130 s of the
title menu) shows these commands and nothing else that has to do with audio (149 packets in the run):

| packet | what | how the game uses it |
|---|---|---|
| `20 01 aa aa aa 00 rr 00 ee ee ee 00` CD_PLAY, parameter type 1 | play from FAD `a` to the FAD `e` (the one after the last sector); `r` = repeats (low nibble): 0 once, 1-14 that many more times, **15 for ever** | the jingle at the start: `07b313`-`07b489` (374 sectors), repeats 0; the tracks: `056a56`-`05894e` (16,120 sectors), repeats **15**, `05fe0c`-`06058e`, `0589e4`-`05bdd2`: always repeats 15. A track that was playing is started again after every data read (below) |
| `20 07 ..` CD_PLAY, parameter type 7 | resume a paused play | after a pause, with the same range |
| `21 04 ..` CD_SEEK, parameter type 4 | pause | **before every new play and before data reads while the music plays**; then REQ_STAT until the status is PAUSE |
| `10 00 00 00 0a ..` REQ_STAT, 10 bytes | status of the drive | **polled all the time** (three times a second while playing, after each pause and play): byte 0 = status (3 PLAY, 1 PAUSE), byte 1 = disc format and repeats left, byte 2 = control / ADR, 3 = track, 4 = index, 5-7 = FAD. The game starts the next piece when the status is no longer PLAY (the jingle ends: PAUSE) |
| `40 01 00 00 0e ..` CD_SCD, format 1, 14 bytes | sub-code Q | once, at the start (byte 1 = audio status 0x11 playing, 0x12 paused, 0x13 ended, 0x15 none) |
| `30 24 ..` CD_READ | data, by DMA | **the game reads data while the music plays** (files of the level, 1-70 sectors at a time): the real unit has one laser, so a CD_READ ends the audio (Flycast: `cdda.status = NoInfo`) and the game plays again afterwards; the log shows the pattern `30 ... 21 04, 10, 20 01 ..` |
| AICA registers 0x2040 / 0x2044 | the CD inputs of the output mixer | written at every play: level 15, pans 0x0f (first input) and 0x1f (second); the master volume as the game's driver has it |

The CD's levels and pans are applied by the AICA's output mixer (`aica_mix`, docs/aica.md 6) when the effects DSP is built; **the Pocket build has no effects DSP and no output mixer** (`AICA_FX = 0`,
docs/audio-cuts.md cut 1: "the CD's two inputs, which the Pocket ties to 0 anyway"), so the CD part of the mixer is built again here, for four terms (section 3).

Not used by this game, and not built: CD_PLAY parameter type 2 (minutes / seconds / frames) and 3 (tracks); CD_SEEK type 2; CD_SCAN; the track number and the Q channel's time in REQ_STAT / CD_SCD
(the FAD is optional, section 5). Flycast with the track and the FAD of REQ_STAT zeroed (`FCT_STAT0=1`) gives the same command sequence in the same 130 s: the game does not look at them.

## 2. The drive's side (`dc_g1`)

State: `a_st` (0 nothing: CD_SCD 0x15, 1 playing 0x11, 2 paused 0x12, 3 ended 0x13), `a_start` / `a_end` (20 bits), `a_rep` (4), and the position in the registers of a data read, which cannot be
running at the same time (a CD_READ ends the audio before it starts): `fad` is the sector being played, `sbeat` / `a_odd` the sample in it (a sector is 294 beats of two stereo samples).

* **CD_PLAY type 1**: range, repeats, `fad = start`, `a_st = 1`, the drive's status (the sector-number register's low nibble) = 3. **Type 7** with `a_st = 2`: `a_st = 1`, status 3.
* **CD_SEEK**: status 1 (PAUSE), 2 for type 3 (stop: `a_st = 0`); a playing drive becomes paused (type 4 does only that); **type 1** sets the position (and the start of the range) and, if audio is
  playing or paused, asks for the chunk of the new place, so that a play (type 7) after it is heard at once.
* **CD_READ** ends the audio (`a_st = 0`, status 3 -> 1) and **waits** until the audio's last sample read and last chunk request are over (`G_FIN`: the packet is in, `a_hold`), so that the two never use the
  backing-store port or the supply's single request at the same time.
* **The end**: when `fad` reaches `a_end` (equality: the sector at `a_end` is not played, as Flycast's `>=`): repeats left 0 -> `a_st = 3`, status 1; else (15 stays 15) back to `a_start`
  with the chunk of the start asked for again (the loop has a gap of the supply's latency, as the unit's seek does).
* **REQ_STAT** (opcode 0x10, new: it was an error): ten bytes; **CD_SCD** byte 1 = the audio status.

**The supply.** Sectors reach the ring through the supply that was there (`disc_req` with a FAD and a count, `disc_done`; `dc_discfeed` unchanged: audio tracks are files like the others, found by the
track table). The play asks for chunks of **32 sectors aligned to 32 FADs**, one chunk ahead of the one being played: at the first sample of a chunk the request for the next is sent (`a_pend`,
`disc_cnt = 32`); the first sample of a chunk is not taken until its request has been answered (the output is silent for that tick: an underrun waits, it never plays old ring data); the first chunk of a
range is the aligned one that holds its start (up to 31 sectors before it are read and not used). 176.4 KB/s in chunks of 75 KB: one supply command every 0.43 s, with at least 0.43 s to answer.
A play that follows a CD_PLAY while a request is out waits for it (one request at a time).

**The samples.** The sound block's sample clock (`aica_top` `tick`, 44.1 kHz, exported as `cd_tick`) is delayed by 7 clocks and takes one stereo sample: a read of the beat (8 bytes = two samples) from the ring
at `RING + (fad & 1023) * 2352 + 8 * sbeat` through the backing-store port that `dc_g1` already has (`br_go`; `a_free` keeps the port away from a GET_TOC / REQ_SES in progress; and a TOC read waits
for the sample's read: `G_FILL` checks `a_busy`), then `cd_go`: the beat (`cd_q` = `br_q`, 64 bits), which half (`cd_odd`) and whether it is a sample at all (`cd_val`; without it the mixer clears its sums, once, when the
audio stops). The drive does not wait for anything after that but the mixer's `busy`.

## 3. The mixer's CD inputs (`rtl/aica/aica_cdmix.sv`, `aica_top` FX = 0 only)

The words 0x2040 and 0x2044 (EFSDL bits 11-8, EFPAN bits 4-0) are captured from the register bus. Four terms (a CD channel to a side), one at a time: the value shifted right (arithmetic) by
`min(15, 15 - level + attenuation)`, attenuation = the pan's four bits on the side the pan's bit 4 names (bit 4 clear attenuates the left side, set the right one; MONO: none), nothing if the level is 0 or the
attenuation 15 -- the rules of `aica_mix` (docs/aica.md 6.4; a value shifted out whole gives -1 or 0), written as a 16-bit register shifted one place a clock and one 17-bit adder, the two sums
changing places at every addition. `fx_l` / `fx_r` are what the channel engine starts its sums of the next sample from (`accl <= fx_l` in its first clock after the tick); they change only between
tick + 8 and tick + 200, **after** the engine has taken them: the sample is taken 7 clocks after the tick and is the next tick's. (The engine's step is one sample long by design: if it ever overran its
period the sums could be taken in the middle of a change: one sample of noise.)

Open (not mine): with ChuChu's registers (first input 0x0f, second 0x1f) and the rules above (Flycast's `VolumePan` has the same ones) the first input of the CD goes to the **right** output and the second to the left:
if the music is heard with its channels swapped, the swap is one line in `aica_cdmix` (`t[0]` against `pn[4]`).

## 4. Area (the cost, honestly)

The chip is at 99 % of its LABs; this feature does not fit in 40 ALMs. Measured by synthesis (`tools/area_prof.sh`, the release recipe with `AUDIO=1`, `VMEM_OLD RING_LEAN`, the CPU netlist of the
ring recipe), and by `quartus_map` of the two entities alone:

| | combinational ALUTs | registers | M10K | DSP |
|---|---|---|---|---|
| the release recipe (`AUDIO=1`, `MACROS_DROP="TC_BLK"`, `MACROS_ADD="VMEM_OLD RING_LEAN"`, CPU netlist `/tmp/dc-ringdpad-timing-vqm/sh4_cpu.vqm`), no `CDDA` | 27,546 | 23,679 | 0 added | 0 added |
| with `CDDA` (whole-build synthesis, `tools/area_prof.sh`) | **27,833 (+287)** | 23,835 (+156) | +0 | +0 |
| with `CDDA` and `CDDA_FAD` | 27,841 (+295) | 23,835 | +0 | +0 |
| of which `dc_g1` | 935 -> 1,127 (**+192**) | 727 -> 805 (+78) | | |
| of which `aica_cdmix` (new) | **86** | 79 | | |

The fitter's ALMs are 0.57-0.66 of the synthesis ALUTs on this chip (docs/prof-area.md 1: the sound block +1,102 ALUTs = +630 ALMs; docs/audio-cuts.md: 0.66), so the feature is **about +170 to +195 ALMs**, no
M10K, no DSP block: **4-5 times the +40 that was asked for**. It cannot be made to fit inside +40: the state alone is 156 registers (the range 2 x 20, the position, the mixer's two 17-bit sums and 16-bit shift
register, the levels and pans 18, the requests' state), each at least half an ALM, and the 20-bit compare, increment and reload around them.
By `quartus_map` of `dc_g1` alone (683 ALMs without the macro, 839 with it; the numbers move by +-10 with the packing): the end / repeat logic and its 40 + 4 registers ~55, the request of the
next chunk ~30, REQ_STAT ~17, the opcode handling ~25, the sample read and the rest of the sequencer ~30. Cheaper variants that were measured (not built as options): no repeat (no `a_start`, no
reload, no `a_rep`: about -35 ALMs; ChuChu's music loops with repeat 15, so it would stop at the end of its range), the FAD in REQ_STAT out (`CDDA_FAD` off, which it is: -10 ALUTs); the end test as `>=` was
+18 ALMs more than `==`.

**What could pay for it** (whole-build synthesis, the same recipe, one macro of `tools/nightly.env` dropped; nothing is removed by this branch):

| dropped | ALUTs | what is lost |
|---|---|---|
| `TP16` | -87 (and -171 registers) | the 16-slot parameter cache (SF3's 725 records a picture miss in the 8-slot one: frame rate in heavy scenes) |
| `RSCALE` | -76 | the half-width / half-height rendering of the 240p build (games at 320 x 240 render at full size: slower) |
| `SPG_ADAPT` | -45 | the sync generator's adaptive mode |
| `GPU_TAF` | -40 | the tile accelerator's fast path |
| `ISP_NOSORT` (not measured here; docs/audio-cuts.md, the VMU note) | about -240 | the translucent and punch-through layers: no |

The four measured ones together are -248 ALUTs, about the cost of the feature, and every one of them costs frame rate or a video mode: the user's decision. The VMU needs 85-170 ALMs from the same pool.


## 5. Options and limits

* `CDDA_FAD`: REQ_STAT reports the FAD of the sector being played (else bytes 5-7 are 0): +10 ALMs by synthesis of `dc_g1` alone.
* Not kept: the track number of REQ_STAT / CD_SCD (0), the Q channel's time, the MSF form of CD_PLAY / CD_SEEK (parameter types 2 and 3 are ignored: the command ends well and nothing plays).
* The end of the range is an equality (`fad == a_end`, 20 bits): a range whose end is not after its start, an end FAD of 0 ("to the end of the disc" in Flycast) and a seek to a place after the end
  followed by a resume do not stop where Flycast's `>=` stops them: the play runs on (the supply goes on past the files; the chip's FAD is 20 bits) until a pause, a stop or a read. `>=` costs 18 ALMs more.
* The drive does not answer a CD_READ while a request of the audio is out (up to the supply's latency).
* The sound is as good as the supply: if a 75 KB command takes longer than 0.43 s the music stutters (silence while the chunk is awaited, never a wrong sample).

## 6. Verification

* `sim/cdda` (`run.sh [seeds] [test]`; `FAD=1` for `CDDA_FAD`): `dc_g1` (macro `CDDA`) with the supply, the backing store and the sound block's clock as models and `aica_cdmix` behind it, against the model of
  `tb_cdda.cpp` written from Flycast's drive (`gdromv3.cpp`) and `aica_mix`'s rules: **every sample that goes to the mixer** is compared with the disc's (sector, sample, which half of the beat), and the mixer's
  sums with the model's in every clock from 120 clocks after a sample on (they are steady when the engine takes them); REQ_STAT, CD_SCD and the sector-number register with the model's state after each command.
  Tests: `once` (a range of 30 sectors, its end, the status on the way), `repeat` (repeat 2: three passes), `forever` (repeat 15, loops counted, a pause and a stop), `pause` (pause / resume with no sample lost
  or repeated, a seek while paused to a place in the ring and to a far one), `stop` (a play over a play, a stop, a resume of nothing), `read` (GET_TOC and REQ_SES while playing, a CD_READ that ends the audio, a
  data window the audio has overwritten), `readslow` (a CD_READ while a chunk's request is out), `slow` (a supply that takes up to 0.4 s a chunk: silence while waiting, never a wrong sample), `tocstress` (60 GET_TOC
  while playing: the backing-store port is shared), `levels` (60 random changes of levels, pans, MONO and of other words of the register map during playback), `rand` (40 random commands at random times).
  Seeds 1 - 3 of `all`: PASS with and without `CDDA_FAD`; `rand` seeds 1-13: PASS.
* **Mutations** (`sim/cdda/mutate.sh`, one deliberate bug at a time in `dc_g1` / `aica_cdmix`, the named test has to fail): 20 of 21 caught (end one sector early, no wait for the chunk, pan side, shift clamp, mute, the mixer's sums swapped, a CD_READ that keeps the audio, a pause that keeps playing, repeat 15 counted down, wrong half of the beat, sector length, the ring window not cleared by a play, the status nibble, CD_SCD's code, no refetch after a seek, no wait for the first chunk, the repeat count in REQ_STAT, a CD_READ not waiting for a chunk request, the port not guarded against GET_TOC, the end's status). Not caught: a seek that does not set `a_first` (the chunk of the seek target arrives before the resume with the fast supply of the bench).
* `tools/cdda_sys.sh` (`tests/soc/cdda.S`, `sim/soc/tb_cdsys.cpp`, `make cdsys`): **the whole console** (`dc_sys`, the SDRAM controller and its chip model, the real sound block with its channel engine and the SH-4 running
  the program): MVOL, the CD inputs' levels and pans as the games set them, CD_PLAY of six sectors, REQ_STAT polled until the drive leaves PLAY; the testbench's disc is raw sectors, the output pairs
  (`aud_l`, `aud_r` every `aud_valid`) are the disc's samples, 3,528 of them in order and none before or after (`+lat=300000`, a supply of 3 ms a request, too). The first sample comes out 6 samples after the
  program starts.
* The drive without the macro is the drive that was: `sim/g1_eq` with the tree before this work as the reference copy, 8 seeds of 400 commands, identical in every clock (seed 6 of 300 commands differs
  between the tree as it was and `dc_g1_old.sv`, with or without this change). With the macro, the BIOS boot (`make bios FIPR_SER=1`, the recipe's whole-system macros `VMEM_OLD RING_LEAN NODIV4 NOPREF NOFPUOV` ..., 100 M clocks): the whole log **byte-identical** with and without `CDDA` (last pc `8c0db2a0`, 13,499,956 pixel enables, 9,211,540 with DE, 60 V-syncs, 44,099 audio samples, 951,860 sound-CPU fetches, 1,372,033 video-memory writes, 0 SDRAM chip errors: the numbers of docs/timing.md).
* The sound block's benches (`sim/aica`, `make top` and `make top_cut`, `tools/run_top.sh 1 6`): 6 of 6 equal both ways (nothing of the block changes without the macro); `tools/regress.sh quick`: PASS (CPU only; untouched).
* Not done: a Flycast snapshot of ChuChu in the whole-system bench (`tb_snap`): the snapshot carries the CPU's and the sound block's state but the drive's audio state would be "nothing playing", so
  the game would see a pause it did not ask for; the directed whole-console test above is the substitute. Nothing was run on the Pocket (the SD, the supply's real latency and the Pocket's stereo order are untested).


## 7. The fit

From the worktree of this branch (the release recipe plus the macro; the CPU netlist and its macros as before):

```
AUDIO=1 MACROS_DROP="TC_BLK" MACROS_ADD="VMEM_OLD RING_LEAN CDDA" VQM_REUSE=/tmp/dc-ringdpad-timing-vqm/sh4_cpu.vqm tools/prof_fit.sh <tag> "NODIV4 NOPREF NOFPUOV" <seeds>
```

`CDDA_FAD` in `MACROS_ADD` adds the FAD to REQ_STAT. Without `CDDA` the build is the one of the tree before (the whole of the change is under `ifdef CDDA`). To measure the area first: the same line with
`tools/area_prof.sh <tag>` in place of `tools/prof_fit.sh` (synthesis alone, 7 minutes).

**What the user decides**: (1) the ~+190 ALMs: which of the trades above (or others), or no CDDA; (2) the repeat count (35 ALMs, but the music would end); (3) the stereo order, once heard on the Pocket
(section 3); (4) whether the supply is fast enough on the SD (176 KB/s in 75 KB commands; a play that stutters needs a faster supply or a longer lead: the chunk is a constant, 32 sectors).


## 8. The byte order of the audio files (ChuChu Rocket! on the Pocket, 2026-12-11)

**Symptom** (kit f11-19023, built with `CDDA`): the music of ChuChu Rocket! plays as loud noise. **Cause: the audio track files were big-endian.** Red Book audio, and the Redump `.bin` files the
core is written for, hold each 16-bit sample with its low byte first (little-endian, left sample first). A CHD stores audio **big-endian**, and the `.bin` files that `chdman extractcd` writes from
a CHD keep that order: every sample's two bytes swapped, which is loud noise when played as little-endian. Measured on the files of `~/dc-games-chd` (all six discs, every audio track with sound in
it: Bangai-O, ChuChu Rocket!, The Last Blade 2): the mean difference between neighbouring samples of ChuChu's track 5 is 21,471 read as little-endian (the signal's mean magnitude is 16,118: white
noise) and 630 read as big-endian (music). The web page (`web/disc.js` `exportDisc`) wrote the CHD's frames as they are, so it made the same files.

The RTL is not at fault: `sim/soc/tb_cdsys.cpp` with `+disc=<file>` now supplies the ring the way the Pocket does (the loader port, one 32-bit word of the file a beat, the file's bytes in order in each
word -- `core_top` has `bridge_endian_little = 1` -- one word every 11 clocks, the answer after the last word) from a real file, and the whole console (SH-4 program, drive, sound block) puts out
exactly the samples of the file read as little-endian: 3,528 samples of ChuChu's track 5 (little-endian copy) and of a synthetic 1 kHz / 440 Hz sine, 0 differences; the data path of the
tracks' words is the one that boots the games. (Sector alignment was checked too: ChuChu's audio track files end in about 150 sectors of zeros, and the layout of `make_disc_image.py` puts the FADs the game plays, e.g. 354902-362830 for
track 4, exactly on file sectors 0-7927. The supply's pace on the real SD was not measured: a late chunk gives silence, never noise, section 2.)

**The fix is in the tools** (no RTL, no area): `tools/make_disc_json.py` looks at the samples of every audio track (`--audio-order auto`, the default; `le` leaves the files, `be` swaps them all) and
writes the big-endian tracks again with their bytes in order (into `<out dir>/<game>/`, or swapped while joining an area with `--merge` / more than 15 tracks); `web/disc.js` swaps the bytes of
audio frames on export. A disc that was set up with the old files needs its audio files made again (for a joined disc, the high-density area's `.bin`): run the tool again and copy the files it writes.

Not checked on hardware: the stereo order. With ChuChu's pans (first input 0x0f, second 0x1f; Flycast's `VolumePan` rules, which `aica_cdmix` follows) the first (left) CD sample goes to the right
output and the second to the left one. If the music is heard with its channels swapped once the byte order is right, the swap is the one line of section 3.
