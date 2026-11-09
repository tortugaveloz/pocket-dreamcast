#!/bin/bash
# sta_paths.sh <fitdir> [npaths] : worst setup paths of a finished fit (slow 85C model) -> <fitdir>/paths.txt
. "$(dirname "$0")/env.sh"
d=$1; n=${2:-5}
cat > $d/paths.tcl <<TCL
project_open p
create_timing_netlist -model slow
read_sdc
update_timing_netlist
report_timing -setup -npaths $n -detail full_path -file paths.txt
delete_timing_netlist
TCL
( cd $d && $QUARTUS_BIN/quartus_sta -t paths.tcl > sta_paths.log 2>&1 )
grep -E "^; (Slack|From Node|To Node|Data Delay)" $d/paths.txt | head -${3:-40}
