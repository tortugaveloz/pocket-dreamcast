#!/bin/bash
# bu2_regress.sh [seeds per step, default 12] [first seed, default 1] : lock-step random tests against the ISS (tools/bu2_cmp.py) for the test steps 3..22 and several bus latencies, in parallel; prints one line per step
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
n=${1:-12}; s0=${2:-1}; SIM=${SIM:-$T/sim/bu2/b_core/Vbu2_core}
run() { st=$1; lat=$2; python3 $T/tools/bu2_cmp.py $SIM $st $s0 $((s0+n-1)) 2000 $lat 2>&1 | tail -1 | sed "s/^/step $st $lat: /"; }
for st in 3 5 7 8 10 12 14 15 16 17 18 19 20 21 22 23 25; do
  case $((st % 3)) in 0) lat="+rlat=0 +wlat=0";; 1) lat="+rlat=6 +wlat=5";; *) lat="+rlat=15 +wlat=9";; esac
  run $st "$lat" &
  while [ $(jobs -r | wc -l) -ge 8 ]; do sleep 1; done
  run $st "+rlat=2 +wlat=1" &                       # (a second set: low latencies found a livelock of the uncached token)
  while [ $(jobs -r | wc -l) -ge 8 ]; do sleep 1; done
done; wait
