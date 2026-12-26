# Experimental SH-4 pipeline

The normal release and nightly settings are unchanged. The CPU, its caches and the console still share one clock. Both experiments use serial FIPR and FTRV on the shared FMA.

## Build and test

Start at the repository root with the toolchain described in `tools/env.sh`. Set `pair=0` to test the scalar version alone. Use `-B` after changing options because the compiler flags are not Makefile dependencies.

```sh
. tools/env.sh
. tools/nightly.env
. tools/macros.sh
pair=1
cpu="$CPU_MACROS FPU_FWD_MLAB FPST_E SH4_EARLY BTB DIV8 SH4_PIPE"
if [ "$pair" = 1 ]; then cpu="$cpu SH4_PAIR"; fi
check_macros "$cpu" || exit 1
defs="$(printf '+define+%s ' $cpu)"
make -C sim -B build_sb/Vsh4_core build_x/Vsh4_top XDEF="$defs"
export WORK="$(mktemp -d)"
SIM="$PWD/sim/build_x/Vsh4_top" tools/run_sys.sh tests/asm/pair_*.S tests/asm/fp_fwd_mlab.S tests/asm/forwarding/*.S
sim/build_x/Vsh4_top "$WORK/pair_irq/t.bin" +cache +bgap=4 +ilat=3 +dwait=20 +irq=1800,5,2a0 +pair_stats
make -C sim/fpu check-div8
MAXDEF="$defs" tools/max_check.sh full
```

The profile requires the options listed above. `tools/macros.sh` checks for missing options and incompatible combinations. To map an experimental CPU, pass `CPU_MACROS="$cpu"` to `tools/cpu_vqm.sh`. Regenerate the VQM and check the complete board at every timing corner before using it on a Pocket. The release placement seed was chosen for a different CPU.

## Scalar pipeline

The front end predecodes the returning instruction and keeps its tag through redirects. Decode resolves register dependencies in parallel with the opcode. A single instruction lookup can be outstanding. A streaming hit can accept the following lookup on the same edge. The cache can replace a discarded lookup on a redirect. The standalone testbench waits for that stale result before accepting a replacement.

The FPU forwards register loads and short arithmetic results, overlaps eligible scalar work with independent vector operations and interlocks FPSCR and FPUL updates. A missing load still has to replay before a younger operation can commit an irreversible result. See [the FPU notes](fpu.md) for forwarding and division.

## Paired issue

A second instruction can be an immediate MOV, immediate ADD or register MOV. The head must be an eligible compare, load, store or floating-point instruction. The queue must contain both halfwords. Pairing checks instruction boundaries, physical registers, shared read ports and outstanding data dependencies.

Both instructions issue in order. A stalled head holds the pair. A replay or exception cancels speculative writes. When a younger trap reaches the memory stage during a replay, the older instruction retries first. A successful pair commits both results together. The younger instruction uses the available port-zero adder and write port. An indexed single-word FMOV can use port B for the R0 index. A head needing write port zero, a conflicting load, an ineligible delay slot or a pending change of FP mode prevents pairing.

`ret_n` counts committed instructions. Two means the head at `trc_pc` and its successor at `trc_pc + 2` both retired. The verbose trace emits both addresses on that clock. The snapshot client's compact `+rtrace` format still emits one record per retiring clock with the count in the high byte. The default trace window ends at the simulation cycle limit. For `+pair_stats`, `dual` counts attempted pairs, `retired` counts committed pairs and `replay` counts pairs that missed in memory.

## Directed cases

* `pair_deps.S` checks forwarded operands, load destinations, store data, bank selection, delay slots and indexed floating-point moves.
* `pair_fault.S` verifies the value observed by a synchronous exception handler, the saved instruction address and the result after resuming.
* `pair_irq.S` checks loop counts and memory writes across an interrupt, a bank switch and exception return. The direct invocation above also exercises burst gaps and random stalls.
* `pair_replay.S` makes a cache miss coincide with a younger trap. Its handler checks the replayed load, integer update and saved return PC.
