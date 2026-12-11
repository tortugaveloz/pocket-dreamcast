#!/bin/bash
# padshare_check.sh : the checks of the controllers on ports B-D that need no Quartus (docs/ports.md): tb_padport (dc_padport against port A's chain), tb_padshare (dc_padshare with two
#   unrelated clocks, random controllers, the crossing attacked with late bits; configurations PORTS FIRST TRIG_BIN) and the Maple bench with controllers on B-D (make maple2 maple3 maple4).
#   Exit 0 = all pass.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/padshare_$(echo $T | md5sum | cut -c1-8); mkdir -p $W; rc=0
V="verilator --cc --exe --build -O2 -Wno-fatal -Wno-WIDTH -Wno-MULTIDRIVEN"
$V --top-module padport_top --Mdir $W/pp $T/rtl/soc/dc_padmap.sv $T/rtl/soc/dc_padport.sv $T/sim/pad/padport_top.sv $T/sim/pad/tb_padport.cpp > $W/pp.log 2>&1 && $W/pp/Vpadport_top | tail -1 || { echo "padport build failed"; rc=1; }
for cfg in "4 1 0" "4 1 1" "4 0 1" "3 1 0" "2 1 1"; do
  set -- $cfg
  $V -CFLAGS "-DPORTS=$1 -DFIRST=$2" +define+PADSHARE_SKEW -GPORTS=$1 -GFIRST=$2 -GTRIG_BIN=$3 --top-module padshare_top --Mdir $W/ps$1$2$3 \
     $T/rtl/soc/dc_padmap.sv $T/rtl/soc/dc_padshare.sv $T/sim/pad/padshare_top.sv $T/sim/pad/tb_padshare.cpp > $W/ps$1$2$3.log 2>&1 || { echo "padshare $cfg build failed"; rc=1; continue; }
  o=$($W/ps$1$2$3/Vpadshare_top | tail -1); echo "PORTS=$1 FIRST=$2 TRIG_BIN=$3: $o"; echo "$o" | grep -q PASS || rc=1
done
for tb in 0 1; do
  $V +define+PADPULL_SKEW -GTRIG_BIN=$tb --top-module padpull_top --Mdir $W/pl$tb $T/rtl/soc/dc_padmap.sv $T/rtl/soc/dc_padpull.sv $T/sim/pad/padpull_top.sv $T/sim/pad/tb_padpull.cpp > $W/pl$tb.log 2>&1 || { echo "padpull build failed"; rc=1; continue; }
  o=$($W/pl$tb/Vpadpull_top | tail -1); echo "padpull TRIG_BIN=$tb: $o"; echo "$o" | grep -q PASS || rc=1
done
python3 $T/tools/vmu_blank.py $W/blank.vmu
( cd $T/sim/soc && make -s maple maple2 maple3 maple4 maplepull2 maplepull3 maplepull4 maplepull4a > $W/maple.log 2>&1 ) || { echo "maple build failed"; rc=1; }
for n in "" 2 3 4; do for s in 1 2 3; do o=$($T/sim/soc/build_maple$n/Vdc_maple $W/blank.vmu +seed=$s | tail -1); echo "maple$n seed $s: $o"; echo "$o" | grep -q PASS || rc=1; done; done
for n in 2 3 4 4a; do for s in 1 2 3; do o=$($T/sim/soc/build_maplepull$n/Vmaple_pull_top $W/blank.vmu +seed=$s | tail -1); echo "maplepull$n seed $s: $o"; echo "$o" | grep -q PASS || rc=1; done; done
[ $rc = 0 ] && echo "PADSHARE CHECK PASS" || echo "PADSHARE CHECK FAIL"; exit $rc
