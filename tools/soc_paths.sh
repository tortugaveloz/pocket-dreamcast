#!/bin/bash
# soc_paths.sh <fitdir> [n=300] : worst setup paths of a dc_top fit (slow 85 C and 0 C models, one per endpoint), each
#   classified by where it starts and ends: cpu (sh4_top), gpu (gpu_top), glue (dc_top's own logic, dc_sb, dc_vram_arb),
#   port. Prints the counts per class and the worst paths that touch the glue or cross between the blocks.
. "$(dirname "$0")/env.sh"
d=$1; n=${2:-300}
cat > $d/socp.tcl <<TCL
project_open p
create_timing_netlist -model slow
read_sdc
update_timing_netlist
report_timing -setup -npaths $n -nworst 1 -detail summary -file socp_85.txt
set_operating_conditions -model slow -temperature 0 -voltage 1100
update_timing_netlist
report_timing -setup -npaths $n -nworst 1 -detail summary -file socp_0.txt
delete_timing_netlist
TCL
( cd $d && $QUARTUS_BIN/quartus_sta -t socp.tcl > socp.log 2>&1 )
python3 - $d <<'PY'
import re, sys, collections
d = sys.argv[1]
def cls(n):
    if 'u_cpu' in n: return 'cpu'
    if 'u_gpu' in n: return 'gpu'
    if '|' in n or n.startswith(('wq', 'rs', 'out_', 'u_sb', 'u_arb', 'rsync', 'rst', 'wph', 'lo_w', 'mrst', 'nmi')): return 'glue'
    return 'port'
for f in ('socp_85.txt', 'socp_0.txt'):
    rows = []
    for l in open(f'{d}/{f}', errors='replace'):
        m = re.match(r'^;\s*(-?\d+\.\d+)\s*;\s*(\S+)\s*;\s*(\S+)\s*;', l)
        if m: rows.append((float(m.group(1)), m.group(2), m.group(3)))
    if not rows: print(f, 'no paths'); continue
    c = collections.Counter((cls(a), cls(b)) for s, a, b in rows)
    print(f"== {f}: {len(rows)} endpoints, worst {rows[0][0]:+.3f}, {rows[-1][0]:+.3f} at the {len(rows)}th; classes (from->to): " +
          ', '.join(f'{a}->{b} {k}' for (a, b), k in c.most_common()))
    for s, a, b in rows[:6]: print(f"   {s:+.3f}  {a}  ->  {b}")
    x = [(s, a, b) for s, a, b in rows if cls(a) != cls(b) or 'glue' in (cls(a), cls(b))]
    print(f"   paths through the glue or across blocks: {len(x)}; worst:")
    for s, a, b in x[:6]: print(f"   {s:+.3f}  {a}  ->  {b}")
PY
