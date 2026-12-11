#!/bin/bash
# alu_eq.sh [rev] : random equivalence of the working tree's sh4_alu against the same module at git revision <rev> (default HEAD), sim/alu/tb_alu.sv.
#   res_shd / res_oth of the revision (ungated) are compared under the result selects the new module takes as inputs. Exit code 0 = no output differed.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
rev=${1:-HEAD}
W=${WORK:-${SCRATCH:-/tmp}/alu_eq_$(echo $T | md5sum | cut -c1-8)}
rm -rf $W; mkdir -p $W
git -C $T show $rev:rtl/sh4_alu.sv | sed -e 's/\bsh4_alu\b/ref_alu/' -e 's/\bsh4_mt\b/ref_mt/' > $W/ref_alu.sv
verilator --binary -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --Mdir $W/obj --top-module tb_alu $T/rtl/sh4_pkg.sv $W/ref_alu.sv $T/rtl/sh4_alu.sv $T/sim/alu/tb_alu.sv > $W/build.log 2>&1 || { tail -20 $W/build.log; echo "alu_eq build failed"; exit 1; }
$W/obj/Vtb_alu | tee $W/run.log | tail -12
grep -q "^PASS" $W/run.log
