# Macros

The default build (no macro) is the Pocket core as released: 320 x 240 output over the RGB cable's 15 kHz modes, the sound block with its area cuts, the caches
(instruction cache 32 KiB direct mapped with the hashed index, operand cache 32 KiB direct mapped with early fill, no next-line prefetch), the one-bit BHT, the DMA ring with the second read in flight, the bit-serial FDIV.
Everything that was an option of that build is now the code; what is left is a short list of trade-offs we may want to revisit, each of them OFF unless the table says otherwise.

A macro is given as `+define+NAME` (Verilator) or `set_global_assignment -name VERILOG_MACRO "NAME"` (Quartus); `tools/pocket_build.sh` takes `MACROS="A B"` in the environment
and `tools/prof_fit.sh` / `tools/cpu_vqm.sh` the CPU's (`DIV4 PREF FPUOV FPUSHARE`) as an argument / `CPU_MACROS`. `tools/macros.sh` lists the macros and stops a build that is given
another name (a macro that was removed is an error, not a silent no-op).

No game is patched and no button is pressed for the player: the disc reaches the ring as it is, and the pad is what the Pocket's controller says. A game that
offers 240p only when buttons are held at its start behaves as on the console: on Street Fighter III 3rd Strike the player holds Start + L at the Capcom logo for the 240p mode.

## The macros that are left

| macro | what it switches | default (macro not given) | where | price / why we keep it |
|---|---|---|---|---|
| `VMU_OFF` | no memory card: the Maple host is the controller-only `dc_maple_ctl.sv` (the unit answers as 0x20), only the flash save slot's size is written into the data table; `VMU_OFF=1 tools/pocket_kit.sh ...` drops the Memory card slot from the kit's data.json | off: the card (VMU, port A slot 1, 128 KiB at SDRAM 0x220000) and the flash save are both built; data slots 21 Memory card (last) and 22 Flash save (right after Flash) | `dc_sys.sv`, `dc_maple.sv`, `dc_maple_ctl.sv`, `core_top.sv` | the card is about +190 ALUTs of the +213 of both (docs/vmu.md); see docs/vmu.md for the fits (the card does not fit at the density of this core; flash save alone does) |
| `PADS` | controllers on ports B, C, D as well as A: `PADS=2` (B), `PADS=3` (B, C), `PADS=4` (B, C, D). The Pocket's docked controllers 2-4 (`cont2..4_*`) are mapped as controller 1 is (`dc_padport`); a controller answers device info and condition as port A's (address 0x60 / 0xA0 / 0xE0, no sub-unit), a port whose controller is not plugged in (APF key type 0) or beyond `PADS` gives "no response" (value required; not with `VMU_OFF`: `dc_maple_ctl` has port A alone) | off: port A alone (the netlist is the same as before the macro) | `dc_maple.sv`, `dc_sys.sv`, `dc_pocket.sv`, `dc_padport.sv`, `core_top.sv` | map-level area and what the Pocket side needs: docs/ports.md |
| `PADS_SHARE` | with `PADS`: controllers 2-4 through one rotating clk_74a -> clk crossing, one `dc_padmap` and a register per port (`dc_padshare.sv`) instead of one `dc_padport` each | off: `dc_padport` per port | `dc_padshare.sv`, `core_top.sv` | PADS=4: 146-184 ALUTs / 230-328 registers instead of 261 / 531; docs/ports.md |
| `PADS_A` | with `PADS_SHARE`: controller 1 (port A) through the same block; its own synchroniser, `dc_padmap` and registers in `core_top.sv` go away | off: port A as before | `core_top.sv` | about -70 ALUTs / -150 registers; the whole PADS=4 build is +110 .. +190 ALMs over the default in the release flow (docs/ports.md) |
| `PADS_PULL` | with `PADS_SHARE`: `dc_padpull` instead of `dc_padshare`: the Maple host asks for the word of a frame's controller (toggle handshake clk <-> clk_74a) and nothing is stored per controller | off: `dc_padshare` | `dc_padpull.sv`, `dc_maple.sv`, `dc_sys.sv`, `dc_pocket.sv`, `core_top.sv` | 122 ALUTs / 78 registers instead of 147 / 260; with `PADS_A` the whole PADS=4 build is +25 ALUTs / -81 registers at map level; docs/ports.md |
| `TRIG_BIN` | with `PADS_SHARE`: one bit per trigger (top bit of the 8-bit trigger, or L1 / R1) on the controllers in the shared block: the Maple condition gets 0x00 / 0xFF | off: 8-bit triggers | `dc_padshare.sv` | -38 ALUTs, -70 .. -98 registers; loses the analog pressure of docked USB pads' triggers |
| `SDR_SB` | the SDRAM controller's stream buffers: after a line fill the next line is read into a buffer of its own | off: no buffers | `rtl/mem/dc_sdram.sv` | +167 ALMs, -1.1 ms of the JSR build phase; audio-safe, but a suspect of the 2026-12 hardware freeze (docs/prof-area.md) |
| `FPUSHARE` | the FPU's FLOAT (integer to float) and FTRC (float to integer) run on the FMA unit instead of `sh4_fpu_misc` (= `FPUSHARE_FLOAT` + `FPUSHARE_FTRC`; `FPUSHARE_FLOAT` alone: FLOAT only, FTRC stays in `sh4_fpu_misc`) | off: the 4-stage FLOAT / FTRC unit | `rtl/sh4_fpu_fma.sv`, `sh4_fpu_misc.sv`, `sh4_fpu.sv`, `sh4_core.sv`, `sh4_pkg.sv` | -359 ALUTs / -133 registers of `sh4_fpu` (-400 / -128 of `sh4_top`) at map level, results bit for bit the same; FLOAT and FTRC take 3 clocks more (7 stages, the FMA's write slot); docs/fpushare.md |
| `DIV4` | FDIV / FSQRT with the operands' classes registered when the operation is taken (the divider of the 2-bit-per-iteration build) | off: the bit-serial divider | `rtl/sh4_fpu_divsqrt.sv` | +135 ALMs, -1.8 ms of the JSR build phase |
| `PREF` | a game's `PREF @Rn` of a cacheable main-RAM line prefetches it into the operand cache | off | `rtl/sh4_mem.sv` | +103 ALMs, -1.5 ms |
| `FPUOV` | FP loads / FLDI pass a FIPR / FTRV in the FPU (the next vertex's loads overlap the vector operation) | off | `rtl/sh4_fpu.sv` | +15 ALMs, -0.7 ms |
| `TC_BLK` | the texture cache's block buffer: a miss reads the texture's 128-byte block (16 beats) into a buffer of eight blocks and the three other lines of it are served from there | off | `rtl/gpu/tsp_tcache.sv`, `tsp_front.sv`, `rtl/mem/dc_vmem.sv` | +132 ALMs; 0 for JSR, -25 % of the render time in a render-bound scene (SF3's arcade fight: 19.3 -> 14.6 ms) |
| `VGA480` | the VGA cable's output (31 kHz, 480p, 640 x 480 pictures) instead of the RGB cable's 15 kHz modes (480i and the games' 240p), with the pictures drawn at half size and the Pocket taking every other pixel. Use `VGA480=1 tools/pocket_kit.sh ...` for the 640 x 480 `video.json` | off: the 240p build | `dc_onchip.sv`, `gpu_top.sv`, `core_top.sv`, `dc_pll.v` | the RGB-cable 240p build is the release; this is the full-resolution one (the half-size drawing is -77 ALUTs, docs/prof-area.md) |
| `RGB480I` | the RGB cable's 15 kHz modes at FULL size (no half-size drawing, no `VID240` halving): 13.5 MHz video clock, 640 x 480 `video.json` (`RGB480I=1 tools/pocket_kit.sh`), the Pocket weaves the fields: during VS the blue bits 3:1 carry interlaced / odd / last (last on every field), one black DE line before each field, a progressive picture goes out as alternating fields; docs/night-2026-12-10.md | off: 320 x 240 | `core_top.sv`, `dc_pll.v`, `gpu_spg.sv`, `gpu_video.sv`, `gpu_top.sv` | the step-7 experiment of the night run (`VGA480` is the VGA cable's 480p) |
| `CDDA` | the drive plays CD-DA (CD_PLAY ranges, REQ_STAT answers) and the sound block's CD inputs are built (docs/cdda.md) | off: no CD audio | `dc_g1.sv`, `dc_top.sv`, `dc_sys.sv`, `aica_top.sv`, `aica_cdmix.sv` | +170 .. 195 ALMs (ChuChu's music is CD-DA) |
| `TA_SPILL` | the tile accelerator's overflow pool: when the game's parameter pool (`TA_ISP_BASE` .. `TA_ISP_LIMIT`, or the shared pool of docs/chuchu.md) is full, the records go to 4 MiB (per picture) of the video-memory PSRAMs outside the console's 8 MiB (addresses 0x800000 to 0xffffff) and the object lists point to them; the ISP and the TSP read them back through the same tag path | off: a full pool drops triangles (the graceful overflow of docs/chuchu.md section 8 is removed) | `gpu_ta.sv`, `gpu_olw.sv`, `tsp_front.sv`; the address bit 23 goes through `gpu_top`, `dc_vram_arb`, `dc_vmem` whatever the macro | docs/ta-spill.md: ChuChu's stage 8 and the stage 1 worst picture are exact (0 pixels of 76,800 differ from the no-limit picture) |
| `ISP_HOLD` | the ISP's command buffer (`gpu_top` `cb`) is the ISP's P0: `isp_tile` reads the triangle's vertices, bias, depth plane, tag from it until the walker has taken the triangle (no second copy of 231 + 28 flip-flops) and the object-list walker does not start the next record's read before (`p0_idle`); about -95 ALMs in `isp_tile` (synthesis) | off: P0 copies the command's fields at the accept and the walker reads the next record at once | `isp_tile.sv` (`HOLD`, `HOLDT`), `gpu_top.sv`, `gpu_olw.sv` | docs/isp-copies.md: pixels identical; render clocks +0.8 to +6.4% on the test pictures (the next record's read, 20-30 clocks, is no longer hidden behind the triangle's setup) |
| `NO_AUDIO` | the sound output taken out for performance work: no channels / DSP / mixer / resampler (a stub: every voice reads as ended), the sound CPU, its timers and the sound RAM stay | off: full sound | `rtl/aica/aica_top.sv`, `pocket/target/core_top.sv` | frees 650 ALMs; boots JSR, Sonic, the BIOS (docs/profile-jsr.md) |
| `DBG_OVERLAY=1` / `=2` | squares over the picture (a value is required): 1 the disc supply's state (the Pocket has no pad mapping then), 2 where the time goes (`tools/profread.py` decodes a capture of it, docs/profile-jsr.md 6) | off | `core_top.sv`, `dc_top.sv`, `dc_pocket.sv` | for the hardware; the overlay's area is the price. With the CPU as a netlist the overlays need its retiring pc: `CPU_PCOUT=1 tools/cpu_vqm.sh` (`tools/prof_fit.sh` does it when `DBG_OVERLAY` is set) |
| `NO_CUTS` | every area cut of the release off: the sound block with its low-pass filter, the pitch / amplitude LFOs, the noise voices and the interpolating 44.1 -> 48 kHz resampler (`aica_chan.sv`, `dc_resamp.sv`); the GPU with two ISP pixels a clock, modifier volumes, the YUV conversion in the texel decoders, the 888 packed read-out / write-back and the ISP record cache (`dc_sys.sv`, `gpu_top.sv`, `gpu_fbread.sv`, `gpu_olw.sv`) | off: the cuts (docs/audio-cuts.md) | | the full blocks do not fit the 5CEBA4F23C8 together (docs/audio-cuts.md, docs/area.md); the benches of the full blocks build with it (`sim/aica`, `sim/gpu`) |

## Build-flow macros (set by the tools, not by hand)

| macro | what | set by |
|---|---|---|
| `CPU_VQM` | the CPU is a mapped netlist (`sh4_cpu`, the module of `tools/cpu_vqm.sh`) instead of `sh4_top` | `tools/pocket_build.sh` with `CPU_VQM=<netlist>`, `tools/nightly.sh`, `tools/prof_fit.sh` |
| `VERILATOR`, `SYNTHESIS`, `ALTERA_RESERVED_QIS` | the tool's own; the first guards simulation checks (`$error` of the registered flags, the BRAM read-during-write), `SYNTHESIS` guards initial blocks and assertions | the tools |

## Test-bench macros (the simulators only)

| macro | what | where |
|---|---|---|
| `PF_ALL` | the tests' memory is not at 0x0C000000: the operand cache's early fill and prefetch machinery work at any address (`-DPF_ALL` of `sim/Makefile`'s `build_t`) | `rtl/sh4_mem.sv` |
| `EQ_IWAYS` / `EQ_ISETB` | the instruction cache's ways / index bits in `sim/eq/eq_top.sv` (`tools/eq_check.sh`, `EQ_DEFS`) | `sim/eq` |
| `MTRAFFIC` | a CPU-like main-RAM client beside the sound lane (`sim/aica/aica_sdr.sv`, `make top_sdr_mt`; with `-DSDR_SB` for the stream buffers) | `sim/aica` |

## What was removed (2026-12-10)

Made the code (the macro is gone, the shipped choice is the only code): `ICACHE_DM32 ICACHE_HASH DCACHE_EF DCACHE32 NOPF BHT1 GPU_TAF SPG_ADAPT TP16 VID_XSHN=4 VMEM_OLD RING_LEAN TCB_SHWD`
and the inverted ones `NODMARING NOBMUX2` (the ring and the second read in flight; `dc_dma_old.sv` is deleted), `VMEM_OLD`'s alternative (the clkp state of `dc_vmem`),
`NODIV4 NOPREF NOFPUOV` (now `DIV4 PREF FPUOV`, same code, the macro enables it).
The cuts `AICA_NOFILT AICA_NONOISE AICA_NOLFO AUD_HOLD GPU_NO888P GPU_NORCACHE ISP_L1 GPU_NOMODVOL GPU_NOYUV` are folded into `NO_CUTS` (inverted: the cuts are the default);
`RSCALE VID240 CABLE_RGB` into `VGA480` (inverted). `CUT_*` of `tools/pocket_build.sh` are gone with them.
Deleted (experiments, dead options and probes): `ICACHE_DM64 ICACHE_DM16 ICACHE16 BHT BHT_RAND FPU_OV2 OVW14 FPSTAT FSCHG_SPEC RP_LATE NOOC NOPIPE PF_NOVALID PF_DEBUG PF_DEBUG_JSR
OAA_TRACE REPLAY_OBS PRSP PRSK DBG_AUDPC DBG_AUD DBG_PC DBG_VID DBG_PERF DBG_BW DBG_PCAUD DBG_RBK DBG_FEED DBG_PROF (these two are now `DBG_OVERLAY=1|2`) EV_* DMA_BURST TA_DIV4 TA_TRACE
TC_LOG TP_LOG TRACE TP32 TCB4 TCB_N TC_VQM FPU_VQM CPU_PCOUT FPS_MARK NOCONCEAL GPU_NOSKIP ISP_L4 ISP_NOSORT VBL_NOX SPG_L0W SPG_L0M VID_FIFO_SMALL VID_TEST VID240_DOT
PROF_WAIT PROF_WBITS AICA_NULL AICA_STUBCH AICA_STUBCH_CA0 NO_AUDIO_ARM BRINGUP`, with `dc_bringup.sv`, `aica_null.sv`, the replay bench (`sim/tb_replay.cpp`, `tools/replay_*`),
`tools/blk_vqm.sh`, `tools/area_ring_fits.sh`, `tools/pc_audio.py`. The earlier reports (docs/prof-*.md, docs/timing.md ...) name them as they were then.

## The commands

* The complete-feature fit recorded in `tools/nightly.env` (seed 1455, `CDDA TA_SPILL PADS=4 PADS_SHARE PADS_PULL PADS_A TRIG_BIN`, CPU `FPUSHARE FPUOV`; closed 2026-12-12, docs/timing-cpu.md) is the one the nightly builds; the default build above (no macro) is the starting point it adds those to.
* The release fit (what `tools/nightly.sh` builds): `tools/prof_fit.sh <tag> "" <seed>...` (the CPU netlist, then `tools/pocket_batch.sh`; at most 4 seeds at once), or `tools/nightly.sh`.
* Synthesis alone, per entity: `tools/area_prof.sh <tag>` (`$DC_SCRATCH/area_<tag>.txt`).
* A build with a macro: `MACROS="TC_BLK" tools/prof_fit.sh <tag> "" <seed>...` (whole-system macros), `tools/prof_fit.sh <tag> "DIV4 PREF" <seed>...` (the CPU's).
* The simulators take the same names: `make -C sim/soc snap SNAPDEF="+define+TC_BLK"`, `DEFS="+define+SDR_SB" tools/jsr_bench.sh`.
