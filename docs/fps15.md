# fps15: Jet Set Radio at 15 pictures a second, the bounds and the integer / front-end side (branch `fps15-bounds`, 2026-12-16)

Order (the user, 2026-12-16): 15 pictures a second on the JSR attract with the 100 MHz CPU. A picture takes 4 V-blanks of 16.68 ms (66.7 ms) when the **span** (LISTINIT to the last list end,
CPU build + TA tail) is below about **6.5 M clocks** (5 V-blanks: 8.2 M, 6: 9.9 M). Start: lean CPU + TA levers (`fps100-ta` 7db87887), spans of the three snapshots 5 / 9 / 13
(the pictures after the snapshot's own: 8.20 .. 8.92 / 8.53 / 7.54 .. 7.67 M clocks). This file: **section 1 the bounds** (this agent), **section 2 the integer / front-end side** (this agent), section 3 the FPU
(the agent of `fps15-fpu`: see that branch's docs). Everything is **measured** (whole-console RTL simulation, `tools/jsr_bench.sh`) or **model** (per-clock trace of the RTL, `tools/f15_model.py`).

## 0. Tools made for this (all macros default off, the shipping netlist unchanged)

| tool | what |
|---|---|
| `tb_snap +ctrace=<f> +ctfrom= +ctto=` | one 16-byte record per clock: pc in the issue register, pc committed in MEM, the issue stage's state (issue, ib0 valid, replay, FP serialisation, x_busy, SR block, FP / load-use / store-path / control-register / MAC hazards, delay slot, redirect pending, queue state, I-cache busy, retire, commit, TA stall ...) |
| `tools/f15_span.py <log>...` | per picture: CPU + TA span, build (LISTINIT to the first list end), V-blanks |
| `tools/f15_model.py <log> <ctrace> <snapdir> <picture>` | the what-if model (section 1.2): reasons of every stall clock, removal of any set of them, dual-issue pairing by the SH-4's rules on the issue slots |
| `sim/decode/tb_dump2.sv` | the RTL decoder's view of all 65536 opcodes (group, registers read / written, FP fields) for the pairing model |
| `WI_FPUFAST` (`sh4_core`, `sh4_fpu`, `tb_core`, `tb_snap`: `+gotick= +fticks=`) | **the ideal FPU, in the RTL**: the real FPU on a clock that the testbench ticks N times per core clock (the first tick with the core's edge), every latency inside the FPU is then below one core clock; one-shot inputs gated to one tick, the FPR write of a load at the last tick, FCMP's T held to the core's edge. Verified bit for bit: `tools/diff_fp.sh` (mixes v p q f, 100 seeds) and `tools/run_fp.sh` against qemu |
| `WI_DIW=n` / `WI_ICSB=n`, `WI_ICW=n`, `WI_ICH` | the operand cache of 2^(n+5) bytes (direct mapped) / the instruction cache of 2^(n+5) bytes, `WI_ICW` ways, hashed index with `WI_ICH` |
| `WI_BIGD` / `WI_BIGI` / `WI_TAFREE` | the existing what-ifs of fps100 (512 KiB caches, the video memory free for the TA) |
