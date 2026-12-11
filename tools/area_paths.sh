#!/bin/bash
# area_paths.sh <fit project dir> [npaths=400] [model=slow] : the worst setup paths of a finished whole-system fit ($DC_SCRATCH/pocket_<tag>_s<seed>/project), one per endpoint, grouped by start -> end names
#   (registers' indices dropped) into <dir>/ends.txt; prints the groups with their worst slack and the number of endpoints. For the 0 C / fast corners pass model=slow0 / fast / fast0 ("slow" = slow 85 C).
. "$(dirname "$0")/env.sh"
d=$1; n=${2:-400}; m=${3:-slow}
case $m in slow) mm="-model slow";; slow0) mm="-model slow -temperature 0";; fast) mm="-model fast -temperature 85";; fast0) mm="-model fast -temperature 0";; esac
cat > $d/ends.tcl <<TCL
project_open dreamcast
create_timing_netlist $mm
read_sdc
update_timing_netlist
report_timing -setup -npaths $n -nworst 1 -detail summary -file ends_$m.txt
delete_timing_netlist
TCL
( cd $d && $QUARTUS_BIN/quartus_sta -t ends.tcl > sta_ends.log 2>&1 )
python3 - $d/ends_$m.txt <<'PY'
import re, sys, collections
g = collections.OrderedDict()
for l in open(sys.argv[1], errors='replace'):
    mt = re.match(r'^;\s*(-?\d+\.\d+)\s*;\s*(\S+)\s*;\s*(\S+)\s*;', l)
    if not mt: continue
    sl, fr, to = float(mt.group(1)), mt.group(2), mt.group(3)
    strip = lambda s: re.sub(r'\[\d+\]', '', re.sub(r'~\w+', '', s))
    k = (strip(fr), strip(to))
    if k not in g: g[k] = [sl, 0]
    g[k][1] += 1
for (fr, to), (sl, c) in sorted(g.items(), key=lambda x: x[1][0])[:40]:
    print("%7.3f %3d  %s -> %s" % (sl, c, fr[-70:], to[-70:]))
PY
