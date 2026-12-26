# Experimental SH-4 pipeline

The normal release and nightly settings are unchanged. The CPU, its caches and the console still share one clock. All four profiles use serial FIPR and FTRV on the shared FMA.

## Build and test

Run this in Bash from the repository root with the toolchain described in `tools/env.sh`. Choose `compact`, `balanced`, `paired` or `scalar`. Always rebuild with `-B` after changing options, including before `max_check.sh`, because Make does not track compiler flags.

```bash
. tools/env.sh
. tools/nightly.env
. tools/macros.sh
profile=compact
common="FPU_FWD_MLAB FPST_E SH4_EARLY"
case "$profile" in
  compact) cpu="${CPU_MACROS/ D64K/} $common SH4_PIPE SH4_PAIR SH4_COMPACT" ;;
  balanced) cpu="$CPU_MACROS $common SH4_PIPE SH4_PAIR" ;;
  paired)  cpu="$CPU_MACROS $common BTB DIV8 SH4_PIPE SH4_PAIR" ;;
  scalar)  cpu="$CPU_MACROS $common BTB DIV8 SH4_PIPE" ;;
  *) exit 2 ;;
esac
check_macros "$cpu" || exit 1
defs="$(printf '+define+%s ' $cpu)"
make -C sim -B build_sb/Vsh4_core build_x/Vsh4_top XDEF="$defs"
export WORK="$(mktemp -d)"
SIM="$PWD/sim/build_x/Vsh4_top" tools/run_sys.sh tests/asm/pair_*.S tests/asm/pipeline/btb_rewrite.S tests/asm/fp_fwd_mlab.S tests/asm/forwarding/*.S
sim/build_x/Vsh4_top "$WORK/pair_irq/t.bin" +cache +bgap=4 +ilat=3 +dwait=20 +irq=1800,5,2a0 +pair_stats
case "$profile" in paired|scalar) make -C sim/fpu check-div8 ;; esac
MAXDEF="$defs" tools/max_check.sh full
```

Each profile requires the options listed above. `tools/macros.sh` checks for missing options and incompatible combinations. To map an experimental CPU, pass `CPU_MACROS="$cpu"` to `tools/cpu_vqm.sh`. Regenerate the VQM and check the complete board at every timing corner before using it on a Pocket. The release placement seed was chosen for a different CPU.

## Compact paired issue

`SH4_COMPACT` keeps the same in-order pairing rules, forwarding and 32 KiB two-way instruction cache. It uses a 32 KiB direct-mapped data cache, omits the branch target buffer and uses `DIV4` for division and square root. FADD and FSUB go through the normal FMA path. The scheduler and arithmetic unit both disable the short add path. The short multiply path is still available.

The compact build requires both `SH4_PIPE` and `SH4_PAIR`. Omit `D64K`, `BTB` and `DIV8`. The standalone simulator uses three fetch tag bits with the BTB disabled, matching `sh4_top`. For an area-oriented CPU netlist use `CPU_TECH=AREA CPU_MACROS="$cpu" tools/cpu_vqm.sh "$PWD/sh4_cpu.vqm"`. Fitting in logic alone does not guarantee 100 MHz timing.

## Balanced paired issue

Use `SH4_PIPE SH4_PAIR` with `D64K` and the shared options above. Omit `BTB` and `DIV8` together. This keeps the 64 KiB data cache and short FADD and FSUB paths from the paired profile. It uses the same three-bit fetch tags and `DIV4` unit as the compact profile. The standalone simulator selects the same fetch settings as the cache wrapper.

To map this configuration, run `CPU_MODE=BALANCED CPU_MACROS="$cpu" tools/cpu_vqm.sh "$PWD/sh4_cpu.vqm"`. `CPU_MODE` controls Quartus mapping and does not select a CPU profile.

## Scalar pipeline

The front end predecodes the returning instruction and keeps its tag through redirects. Decode resolves register dependencies in parallel with the opcode. A single instruction lookup can be outstanding. A streaming hit can accept the following lookup on the same edge. The cache can replace a discarded lookup on a redirect. The standalone testbench waits for that stale result before accepting a replacement.

The FPU forwards register loads and short arithmetic results, overlaps eligible scalar work with independent vector operations and interlocks FPSCR and FPUL updates. A missing load still has to replay before a younger operation can commit an irreversible result. See [the FPU notes](fpu.md) for forwarding and division.

## Paired issue

A second instruction can be an immediate MOV, immediate ADD or register MOV. The head must be an eligible compare, load, store or floating-point instruction. The queue must contain both halfwords. Pairing checks instruction boundaries, physical registers, shared read ports and outstanding data dependencies.

Both instructions issue in order. A stalled head holds the pair. A replay or exception cancels speculative writes. When a younger trap reaches the memory stage during a replay, the older instruction retries first. A successful pair commits both results together. The younger instruction uses the available port-zero adder and write port. An indexed single-word FMOV can use port B for the R0 index. A head needing write port zero, a conflicting load, an ineligible delay slot or a pending change of FP mode prevents pairing.

`ret_n` counts committed instructions. Two means the head at `trc_pc` and its successor at `trc_pc + 2` both retired. The verbose trace emits both addresses on that clock. The snapshot client's compact `+rtrace` format still emits one record per retiring clock with the count in the high byte. The default trace window ends at the simulation cycle limit. For `+pair_stats`, `dual` counts attempted pairs, `retired` counts committed pairs and `replay` counts pairs that missed in memory.

## Directed cases

* `pipeline/btb_rewrite.S` replaces a taken BRA in P2 with a BT to another target. The old slot must not run. In the pipelined profiles the BTB ignores P2 and P4 fetches and stays invalid with instruction caching disabled. An instruction-cache invalidate blocks prediction on the first cycle of the sweep. The sweep advances on the final micro-op of each instruction reaching EX so a stalled, previously fetched branch cannot repopulate a cleared entry. Cacheable code changes still require software to invalidate the instruction cache.
* `pair_deps.S` checks forwarded operands, load destinations, store data, bank selection, delay slots and indexed floating-point moves.
* `pair_fault.S` verifies the value observed by a synchronous exception handler, the saved instruction address and the result after resuming.
* `pair_irq.S` checks loop counts and memory writes across an interrupt, a bank switch and exception return. The direct invocation above also exercises burst gaps and random stalls.
* `pair_replay.S` makes a cache miss coincide with a younger trap. Its handler checks the replayed load, integer update and saved return PC.
