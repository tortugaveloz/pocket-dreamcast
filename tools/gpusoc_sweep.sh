#!/bin/bash
# gpusoc_sweep.sh <tag> <maxjobs> <seed>... : the release fit (tools/nightly.env: macros, QSF_LINES, router options of tools/pocket_batch.sh, the CPU as the mapped
#   netlist $CPU_VQM of tools/cpu_vqm.sh) of many seeds, at most <maxjobs> at once of this script's own, and fewer when the machine is full:
#   the machine's cap is MACHINE_FITS_MAX (default 8, the user's rule of 2026-12-16; was 10) distinct Quartus fits (work areas counted by the cwd of the quartus_* processes, not the processes), a launch also waits
#   for free memory (MEM_MIN_GB, default 7 of "available") and disk (DISK_MIN_GB, default 45 free on $DC_SCRATCH).
#   Per seed it appends a line to $OUT/summary.tsv:  seed ALM M10K DSP regs | setup hold pulse of the four corners (slow85 slow0 fast85 fast0) | worst of the 16 analyses | CLOSED / no
#   A seed that closes keeps its output_files (rbf, sof, reports), logs and qsf in $KEEP/<tag>_s<seed>; every seed keeps sta.log, fit.summary, the reports' summaries in $OUT/seeds/s<seed>;
#   the work area is deleted (closing seeds: after the copy). A file $OUT/CLOSED_<seed> marks a closing seed (watch for it).
#   Environment: CPU_VQM (required), DC_SCRATCH (work areas, default /tmp/pocket-dreamcast/gpusoc_fit), OUT (default $DC_SCRATCH/out_<tag>), KEEP (default /tmp/pocket-dreamcast/gpusoc_keep).
#   A file $OUT/STOP stops launching new seeds.
cd "$(dirname "$0")/.." || exit 1
T=$(pwd)
. tools/env.sh
set -a; . ${FIT_ENV:-tools/nightly.env}; set +a      # FIT_ENV=<file>: another fit's macros / qsf lines (tools/fps100.env)
tag=$1; maxj=$2; shift 2
export DC_SCRATCH=${DC_SCRATCH:-/tmp/pocket-dreamcast/gpusoc_fit}
OUT=${OUT:-$DC_SCRATCH/out_$tag}; KEEP=${KEEP:-/tmp/pocket-dreamcast/gpusoc_keep}
MEM_MIN_GB=${MEM_MIN_GB:-7}; DISK_MIN_GB=${DISK_MIN_GB:-45}
[ -s "$CPU_VQM" ] || { echo "CPU_VQM missing"; exit 2; }
mkdir -p $OUT/seeds $KEEP $DC_SCRATCH
q=$DC_SCRATCH/router.qsf
printf 'set_global_assignment -name ROUTER_TIMING_OPTIMIZATION_LEVEL MAXIMUM\nset_global_assignment -name ROUTER_EFFORT_MULTIPLIER 3.0\n' > $q
[ -n "$QSF_LINES" ] && printf '%s\n' "$QSF_LINES" >> $q
echo "sweep $tag: macros: $MACROS; qsf: $(tr '\n' ';' < $q)" > $OUT/config.txt

machine_fits() {   # distinct work areas of running quartus_map/fit/sta/asm on the machine
  for p in $(pgrep -f '(^|/)quartus_(map|fit|sta|asm|cdb)( |$)' 2>/dev/null); do readlink /proc/$p/cwd 2>/dev/null; done | grep -v '(deleted)' | sort -u | wc -l
}
my_jobs() { pgrep -f "pocket_build.sh [0-9]+ $tag\$" | wc -l; }

finish() {   # finish <seed>
  local k=$1 d=$DC_SCRATCH/pocket_${tag}_s$1/project s=$OUT/seeds/s$1
  mkdir -p $s
  cp $d/sta.log $d/fit.log $d/syn.log $s/ 2>/dev/null
  cp $d/output_files/dreamcast.fit.summary $d/output_files/dreamcast.map.summary $d/output_files/dreamcast.sta.summary $s/ 2>/dev/null
  python3 - "$d" "$k" "$tag" >> $OUT/summary.tsv <<'EOF'
import sys, re
d, k, tag = sys.argv[1:4]
def rd(p):
    try: return open(p, errors='replace').read()
    except Exception: return ''
fit = rd(d + '/output_files/dreamcast.fit.summary'); sta = rd(d + '/sta.log')
def f(label):
    m = re.search(re.escape(label) + r'\s*:\s*([\d,]+)', fit); return m.group(1).replace(',', '') if m else '?'
alm = f('Logic utilization (in ALMs)'); regs = f('Total registers'); dsp = f('Total DSP Blocks')
m = re.search(r'Total RAM Blocks\s*:\s*([\d,]+)', fit); m10 = m.group(1).replace(',', '') if m else '?'
blocks = {}
order = ['slow85', 'slow0', 'fast85', 'fast0']
cur = -1
for line in sta.splitlines():
    if 'Info: Analyzing' in line: cur += 1; continue
    mm = re.search(r'Worst-case (setup|hold|recovery|removal|minimum pulse width) slack is (-?[\d.]+)', line)
    if mm and 0 <= cur < 4: blocks.setdefault(order[cur], {})[mm.group(1)] = float(mm.group(2))
# (the 'Worst-case' lines may precede the next 'Analyzing' line: they belong to the corner analysed just before)
allv = [v for b in blocks.values() for v in b.values()]
worst = min(allv) if allv else None
def g(c, k2): return blocks.get(c, {}).get(k2, float('nan'))
cols = ' '.join('%s:%+.3f/%+.3f/%+.3f' % (c, g(c, 'setup'), g(c, 'hold'), g(c, 'minimum pulse width')) for c in order)
ok = worst is not None and worst >= 0 and len(blocks) == 4
print('\t'.join([k, alm, m10, dsp, regs, cols, 'worst %s' % ('none' if worst is None else '%+.3f' % worst), 'CLOSED' if ok else 'no']))
EOF
  if [ -n "$KEEP_PATHS" ] && ! tail -1 $OUT/summary.tsv | grep -q CLOSED; then      # KEEP_PATHS=1: the worst setup paths of a seed that did not close (slow 85 C and 0 C, one per endpoint) -> $s/paths_85.txt, paths_0.txt
    ( cd $d && cat > keep_paths.tcl <<TCL
project_open dreamcast
create_timing_netlist -model slow
read_sdc
update_timing_netlist
report_timing -setup -npaths 60 -nworst 1 -detail summary -file $s/paths_85.txt
set_operating_conditions -model slow -temperature 0 -voltage 1100
update_timing_netlist
report_timing -setup -npaths 60 -nworst 1 -detail summary -file $s/paths_0.txt
delete_timing_netlist
TCL
      $QUARTUS_BIN/quartus_sta -t keep_paths.tcl > $s/paths.log 2>&1 )
  fi
  if tail -1 $OUT/summary.tsv | grep -q CLOSED; then
    mkdir -p $KEEP/${tag}_s$k; cp -r $d/output_files $d/sta.log $d/fit.log $d/syn.log $d/dreamcast.qsf $d/dreamcast.sdc $KEEP/${tag}_s$k/ 2>/dev/null
    touch $OUT/CLOSED_$k
  fi
  rm -rf $DC_SCRATCH/pocket_${tag}_s$k
}

for k in "$@"; do
  while :; do
    [ -e $OUT/STOP ] && break 2
    mj=$(my_jobs); mf=$(machine_fits)
    avail=$(free -g | awk '/^Mem:/{print $7}'); disk=$(df -BG --output=avail $DC_SCRATCH | tail -1 | tr -dc 0-9)
    if [ $mj -lt $maxj ] && [ $mf -lt ${MACHINE_FITS_MAX:-8} ] && [ $avail -ge $MEM_MIN_GB ] && [ $disk -ge $DISK_MIN_GB ]; then break; fi
    sleep 60
  done
  echo "$(date +%H:%M) launch s$k (mine $mj, machine $mf, avail ${avail}G, disk ${disk}G)" >> $OUT/log.txt
  ( EXTRA_QSF=$q CPU_VQM=$CPU_VQM MACROS="$MACROS" tools/pocket_build.sh $k $tag > $DC_SCRATCH/${tag}_s$k.log 2>&1
    finish $k ) &
  sleep 90     # the next seed's check sees this one's processes
done
wait
echo "$(date +%H:%M) sweep done" >> $OUT/log.txt
