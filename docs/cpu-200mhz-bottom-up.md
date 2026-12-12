# The CPU from scratch at 200 MHz, bottom-up (branch cpu200-bu, 2026-12-12)

Method: every stage written on its own, fitted alone with registers around it (`tools/bu_fit.sh`: Cyclone V 5CEBA4F23C8 -8, Quartus Standard 25.1,
HIGH PERFORMANCE EFFORT, 5.0 ns, worst setup slack over all corners of `sta`, 2 seeds), then added to the pipeline and fitted again.
`tools/bu_wrap.py` makes the register harness, `tools/cpu_paths.sh` groups the worst paths. Sources: `rtl/bu/`, harnesses `study/`, tests `sim/bu/`.
A slack of -0.1 at 5.0 ns means 5.1 ns (196 MHz). The slow-85C and slow-0C models differ by up to 0.13 ns; the worst of both is reported.

## Results per stage (5.0 ns, slack seed 1 / seed 2)

| step | module | slack at 5.0 | ALM / M10K / DSP | note |
|---|---|---|---|---|
| 1 | `bu_if`: PC, next-PC mux, I-cache 8 KiB (tag + data M10K, address register + output register, tag compare, window register) | +0.05 / +0.03 | 188 / 9 / 0 | at 4.0 ns: -0.88 / -1.15, M10K min period 4.17 ns is the floor |
| 1 | same, 32 KiB (35 M10K) | -0.67 / -0.60 | 187 / 35 / 0 | the M10K address fan-out |
| 1 | `bu_ifq`: + 2-window FIFO with credits (no stall reaches the PC), miss / fill FSM, halfword register `dq`, split incrementer (low part + registered high part+1) | -0.10 / -0.12 (8 KiB), -0.05 / +0.15 (32 KiB) | 300 / 8 / 0, 306 / 34 / 0 | latency redirect -> `dq` valid = 4 clocks (C0 C1 C2 C3) |
| 2 | existing `sh4_decode` between registers | -1.92 / -2.29 | 694 / 0 / 0 | 7.2 ns; two more register stages + the fitter's retiming: -1.48 / -1.53 (6.5 ns) |
| 2 | `bu_rr`: scoreboard, hazard of the next candidate a clock ahead, 3 read ports (MLAB + live value table), bypass 3 sources, operand registers | +0.24 / -0.01 | 543 / 0 / 0 (with 400 harness flops) | closes |
| 3 | old `sh4_alu` + compare unit as the X stage | -2.24 / -2.87 | 477 / 0 / 0 | op decode inside the ALU, shifter, T select |
| 3 | `bu_x`: hand-structured X (one-hot controls prepared at RR, operand preparation inside the carry chain, groups AND-OR) | -0.11 / +0.14 | 255 / 0 / 0 | equal to `sh4_alu` on 400,000 random vectors (`sim/bu/tb_x.sv`) |
| 3 | `bu_dc`: operand cache read path (X adder -> M10K address, 16 KiB) | -0.45 / -0.40 | 172 / 18 / 0 | needs the address registered: one more clock of load latency |
| 3 | `sh4n_core` integer pipeline, first version (core1) | -2.77 / -2.91 | 2190 / 9 / 3 | ~7.8 ns: operand arrangement in RR, shifter, bypass-select cone, decoder |
| 3 | core2: operand selects prepared in D2, two-stage shifter, both bypass candidates in parallel | -3.18 / -3.09 | 2225 / 9 / 3 | no gain (noise is +-0.3): the worst classes moved: `d_pa` -> register file MLAB -> live-value-table select (32:1 mux of the index, not prepared a clock ahead) -> bypass -> operand select -> `xa` -2.5; `stall_q` & `d1_last` (flat decode of the opcode) -> D1 / `dq` enables -3.1; decoder -2.1 |
| 4 | existing `sh4_fpu_fma` (7 stages) | -4.17 / -4.43 | 968 / 1 / 1 | ~9.4 ns |
| 4 | `sh4_fpu_divsqrt` | -1.94 / -2.43 | 295 / 0 / 0 | |
| 4 | `sh4_fpu_dot` (FIPR / FTRV) | -3.43 / -3.50 | 1368 / 2 / 4 | |
| 4 | `sh4_fpu_misc` (FLOAT / FTRC) | -0.33 / -0.45 | 307 / 0 / 0 | the only FPU unit near 5 ns |
| 4 | `sh4_mul` (4 stages, 3 DSP blocks) | -1.94 / -1.33 | 226 / 0 / 3 | the 64-bit product + addend sum and the saturation, ~6.3-6.9 ns; DSP floor 4.55 ns |

## The integer pipeline that was built (`rtl/bu/sh4n_core.sv`)

C0 C1 C2 C3 (fetch, `bu_ifq`) - D1 (halfword, sequence step) - decode (existing `sh4_decode`) - D2 - RR (hazards, register read, bypass, operand selects) - X (ALU, AGU, branch)
- M1 (memory request, T/M/Q/control registers/multiplier start) - M2 (load data, register write port 1) - M3 (register write port 0). Eleven stages, rigid, one micro-op per clock.
Only registers reach the enables: `stall_q` is formed a clock ahead from registered fields (candidate = held micro-op or the next one, scoreboard of the next clock); a redirect
is a register that clears valid bits only (data registers are not touched); loads are not replayed (the data port here is ideal).

Cycle costs measured on the RTL (`tools/bench.sh`, ideal data memory, +rlat=6 instruction side):

| | existing core, 100 MHz | this core, 200 MHz |
|---|---|---|
| dependent ALU instruction | 0 bubbles | 1 bubble |
| load to use | 1 bubble | 3 bubbles (write at the end of M2, read the clock after) |
| CMP then BT/BF, any T reader after a T writer | 0-1 | 1 |
| taken branch, no prediction (resolved in X, redirect fires after the delay slot) | 3-4 | about 9 |
| memcpy / memcpy1 / sumload / mulloop / calls / macl loops, cycles per iteration | 8 / 7 / 7 / 14 / 15 / 9 | 19 / 17 / 18 / 29 / 35 / 19 |
| time per iteration (cycles x clock) | 80 / 70 / 70 / 140 / 150 / 90 ns | 95 / 85 / 90 / 145 / 175 / 95 ns at 5 ns |

Without branch prediction the 200 MHz pipeline is slower than the existing core on these loops (0.8-0.97 x). The bubbles of the taken branch dominate: with static
prediction from D1 (about 5 bubbles) and a next-fetch predictor (about 0-1) the loops would take about 14 and 11 cycles (estimates, not built).

## Verification

* `sim/bu/tb_ifq.cpp`: the fetch front end against a memory model with random redirects, consumer stalls and fill latencies (stream = pc, pc+2, ... from every redirect target).
* `sim/bu/tb_x.sv`: `bu_x` against the repo's `sh4_alu`, 400,000 random vectors, all single-clock operations and the T flags.
* `tools/run_rand.sh` (random programs against `sh4_iss.py`), `SIM=sim/bu/b_n/Vsh4n_core` (`sim/bu/build_n.sh`, testbench `sim/bu/tb_n.cpp`): seeds 1-140 with 30 blocks, and 2001-2060 with `+rlat=20`:
  all match (ALU, shifts, SHAD/SHLD, DIV1, MUL/MAC.L/MAC.W, all load/store modes, TAS, AND.B ..., BSR/JSR/RTS/BRAF, delay slots, GBR, MACH/MACL, PR).
  qemu crashes on this machine; the ISS is the reference (as in the repo).
* `tools/run_sys.sh` integer tests of `tests/asm`: addv1 div1_a div1_ds mac1-5 min1113 pcrel1 prs1 rotr_t rotr_t2 shad_haz smoke1 wrongpath1 pass.
  `fmovd1` (FPU) and `sys1` (system registers) fail: not built.
* `tools/bu_cmp.py`: per-instruction register comparison against the ISS (used to find the post-increment bug).
* Not built: exceptions, interrupts, SR writes other than T/M/Q/S, the FPU, the MMU, P4 registers and store queues, the real data cache with replay, the branch predictor, FSCA etc.
  `tools/regress.sh quick` was NOT run against the new core (it needs the cache, FPU and exception behaviour); the `NEWCPU` swap exists only as the separate testbench.

## Where the wall is

1. The decoder (existing `sh4_decode`, 7.2 ns, 6.5 ns retimed): needs a hand-structured two-stage decode (pattern match to class one-hot, then OR planes) or three register stages.
2. FPU: the FMA stage logic is 9.4 ns deep as built; at 5 ns it needs about twice the stages, so its latency in nanoseconds does not improve (about 70-90 ns, plus the
   register overhead). FP-class waits are 41-48 % of the cycles of Sonic Adventure code (docs/cpu-perf.md): they stay.
3. Memory: the D-cache address path (adder -> M10K address fan-out) needs a register (load-to-use 4 bubbles); the I-cache closes at 5 ns up to 32 KiB with 4 clocks of latency.
4. The control (stall, flush, bypass selects) closes at 5 ns once everything it reads is a register and the cones are 3 LUT levels (`bu_rr`, `bu_ifq`, `bu_x`).
