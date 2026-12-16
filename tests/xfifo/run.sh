#!/bin/bash
# run.sh [ck2_ps...] : the random test of the dc_cpu2x crossing (tb_xf.sv) at several CPU clock periods (default 6667 6000 5000 8123 10000); needs the toolchain of tools/env.sh
cd "$(dirname "$0")" || exit 1
. ../../tools/env.sh
mkdir -p build
for ck in ${@:-6667 6000 5000 8123 10000}; do
  d=build/ck$ck
  [ -x $d/Vtb_xf ] || verilator --binary --timing -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT -Wno-lint -Wno-style -GCK2_PS=$ck --top-module tb_xf -Mdir $d tb_xf.sv ../../rtl/soc/dc_xfifo.sv ../../rtl/soc/dc_cpu2x.sv > $d.log 2>&1 || { tail -20 $d.log; exit 1; }
  $d/Vtb_xf | grep -v "^- " | tail -${TAILN:-6}
done
