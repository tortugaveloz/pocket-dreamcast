#!/bin/bash
# pocket_paths.sh <project dir> [n=12] : the worst setup paths (slow 85 C and 0 C models) and hold paths of a pocket_build.sh project
. "$(dirname "$0")/env.sh"
d=$1; n=${2:-12}
cat > $d/rp.tcl <<TCL
project_open dreamcast
create_timing_netlist -model slow
read_sdc
update_timing_netlist
report_timing -setup -npaths $n -detail summary -file setup85.txt
report_timing -hold -npaths 6 -detail summary -file hold85.txt
set_operating_conditions -model slow -temperature 0 -voltage 1100
update_timing_netlist
report_timing -setup -npaths $n -detail summary -file setup0.txt
report_timing -hold -npaths 6 -detail summary -file hold0.txt
delete_timing_netlist
TCL
( cd $d && $QUARTUS_BIN/quartus_sta -t rp.tcl > rp.log 2>&1 )
for f in setup85 setup0 hold85 hold0; do echo "== $f"; grep "^; *-\?[0-9]" $d/$f.txt | awk -F';' '{printf "%s %s -> %s  [%s -> %s]\n", $2,$3,$4,$5,$6}' | sed 's/ic|u_pll|//g; s/gpll~PLL_OUTPUT_COUNTER|divclk//g; s/core_top:ic|//g; s/dc_bringup:u_dc|//g' | cut -c1-230 | head -8; done
