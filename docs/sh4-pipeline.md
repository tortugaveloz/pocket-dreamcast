# Experimental SH-4 pipeline

This is a build-time option for performance and timing experiments. The default release and nightly CPU keep their existing configuration. Rebuild the CPU netlist whenever the feature flags change.

## Scalar profile

The front end predecodes the returning instruction, holds its tag through redirects and decodes the register hazards in parallel with the opcode. The instruction stream buffer and the split tag/data paths let a cache hit feed decode earlier. A missing load still has to replay before a younger operation can commit an irreversible result.

The floating-point paths forward register loads and short arithmetic results, permit scalar work around independent vector operations, and interlock FPSCR and FPUL updates. FDIV and FSQRT use the optional larger digits described under `DIV8`. FIPR and FTRV still share the FMA unit in the Pocket configuration. All of these changes use the console clock.

Build the core and cache simulations in a fresh checkout, with the usual SH-4 toolchain installed. Keep `XDEF` fixed within a build directory. Use `-B` when switching profiles.

```sh
. tools/nightly.env
. tools/macros.sh
cpu="$CPU_MACROS FPU_FWD_MLAB FPST_E SH4_EARLY BTB DIV8 SH4_PIPE"
check_macros "$cpu" || exit 1
defs="$(printf '+define+%s ' $cpu)"
make -C sim -B build_sb/Vsh4_core build_x/Vsh4_top XDEF="$defs"
SIM="$PWD/sim/build_x/Vsh4_top" tools/run_sys.sh tests/asm/fp_fwd_mlab.S tests/asm/forwarding/*.S
MAXDEF="$defs" tools/max_check.sh full
```

The switches must be used together. `tools/macros.sh` rejects partial combinations. Use the same `CPU_MACROS="$cpu"` with `tools/cpu_vqm.sh` if synthesizing an experimental CPU netlist. The full design still requires a Pocket fit and setup and hold checks across all corners for that netlist and console configuration.
