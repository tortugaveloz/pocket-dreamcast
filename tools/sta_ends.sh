#!/bin/bash
# sta_ends.sh <fitdir> [n] : worst path per endpoint (slow 85C), grouped by endpoint name -> <fitdir>/ends.txt, prints the groups
. "$(dirname "$0")/env.sh"
d=$1; n=${2:-1500}
cat > $d/ends.tcl <<TCL
project_open p
create_timing_netlist -model slow
read_sdc
update_timing_netlist
report_timing -setup -npaths $n -nworst 1 -detail summary -file ends.txt
delete_timing_netlist
TCL
( cd $d && $QUARTUS_BIN/quartus_sta -t ends.tcl > sta_ends.log 2>&1 )
python3 - $d/ends.txt <<'PY'
import re, sys, collections
g = collections.OrderedDict()
for l in open(sys.argv[1], errors='replace'):
    m = re.match(r'^;\s*(-?\d+\.\d+)\s*;\s*(\S+)\s*;\s*(\S+)\s*;', l)
    if not m: continue
    sl, fr, to = float(m.group(1)), m.group(2), m.group(3)
    k = re.sub(r'\[\d+\]', '[]', to); k = re.sub(r'\d+', 'N', k)
    kf = re.sub(r'\[\d+\]', '[]', fr); kf = re.sub(r'\d+', 'N', kf)
    if k not in g: g[k] = [sl, 0, kf]
    g[k][1] += 1
for k, (sl, c, kf) in sorted(g.items(), key=lambda x: x[1][0])[:40]:
    print("%7.3f %4d  %-45s <- %s" % (sl, c, k, kf))
PY
