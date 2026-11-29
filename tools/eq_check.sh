#!/bin/bash
# eq_check.sh [rev] [cycles] [seeds] : lockstep random equivalence of the working-tree sh4_dcache, sh4_icache and sh4_mul
#   against the same modules at git revision <rev> (default HEAD), sim/eq. Exit code 0 = no qualified output differed.
#   RTL_DIR=<dir> takes the modules under test from another directory.
#   EQ_DEFS='-DEQ_IWAYS=1 -DEQ_ISETB=8' checks the instruction cache in its direct-mapped 8 KiB configuration against a direct-mapped revision.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
R=${RTL_DIR:-$T/rtl}
rev=${1:-HEAD}; n=${2:-2000000}; seeds=${3:-"1 2 3"}
W=${WORK:-${SCRATCH:-/tmp}/eq_$(echo $T | md5sum | cut -c1-8)}
rm -rf $W; mkdir -p $W
git -C $T show $rev:rtl/sh4_mem.sv | sed 's/\bsh4_dcache\b/ref_dcache/; s/\bsh4_icache\b/ref_icache/; s/\bsh4_sdp\b/ref_sdp/g' > $W/ref_mem.sv
git -C $T show $rev:rtl/sh4_mul.sv | sed 's/\bsh4_mul\b/ref_mul/' > $W/ref_mul.sv
$HOME/local/usr/bin/verilator -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --x-initial 0 --cc --exe --build -O2 -CFLAGS -O2 \
  ${EQ_DEFS:-} --top-module eq_top --Mdir $W/obj $T/rtl/sh4_pkg.sv $R/sh4_mem.sv $R/sh4_mul.sv $W/ref_mem.sv $W/ref_mul.sv \
  $T/sim/eq/eq_top.sv $T/sim/eq/tb_eq.cpp > $W/build.log 2>&1 || { tail -20 $W/build.log; echo "eq build failed"; exit 1; }
rc=0
for s in $seeds; do echo "seed $s:"; $W/obj/Veq_top $n $s || rc=1; done
exit $rc
