#!/bin/bash
# sta_to.sh <fitdir> <to-pattern> [from-pattern] : worst setup path to the endpoints matching the pattern, compact (slow 85C)
. "$(dirname "$0")/env.sh"
d=$1; to=$2; from=${3:-}
cat > $d/to.tcl <<TCL
project_open p
create_timing_netlist -model slow
read_sdc
update_timing_netlist
if {"$from" eq ""} {
  report_timing -setup -npaths 1 -detail full_path -to [get_keepers {$to}] -file to.txt
} else {
  report_timing -setup -npaths 1 -detail full_path -to [get_keepers {$to}] -from [get_keepers {$from}] -file to.txt
}
delete_timing_netlist
TCL
( cd $d && $QUARTUS_BIN/quartus_sta -t to.tcl > sta_to.log 2>&1 )
python3 - $d/to.txt <<'PY'
import sys
inpath = False
for l in open(sys.argv[1], errors='replace'):
    if l.startswith('; Slack') and 'VIOLATED' in l or l.startswith('; From Node') or l.startswith('; To Node') or l.startswith('; Data Delay'):
        print(l.rstrip()); continue
    if 'Data Arrival Path' in l: inpath = True; continue
    if 'Data Required Path' in l: break
    if not inpath: continue
    f = [x.strip() for x in l.strip().strip(';').split(';')]
    if len(f) >= 7 and f[3] in ('CELL', 'uTco', 'uTsu', 'IC') and f[1] not in ('0.000',) :
        if f[3] == 'IC' and float(f[1]) < 0.3: continue
        print("   %6s %-5s fo%-3s %s" % (f[1], f[3], f[4], f[6][:80]))
PY
