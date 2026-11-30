#!/bin/bash
# maple_mutate.sh : each mutation of tools/maple_mutations.txt applied to a copy of dc_maple.sv, the bench (sim/soc/tb_maple.cpp) built and run on
#   seeds 1-3 with an empty card made by tools/vmu_blank.py: every mutation must be caught (a failure). Exit 0 = all caught.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/maple_mut; rm -rf $W; mkdir -p $W
python3 $T/tools/vmu_blank.py $W/blank.vmu
miss=0; n=0
while IFS= read -r line; do
  case "$line" in \#*|"") continue ;; esac
  name=$(echo "$line" | awk -F' @@ ' '{print $1}'); old=$(echo "$line" | awk -F' @@ ' '{print $3}'); new=$(echo "$line" | awk -F' @@ ' '{print $4}')
  d=$W/$name; mkdir -p $d; cp $T/rtl/soc/dc_maple.sv $d/
  OLD="$old" NEW="$new" python3 -c "
import os,sys; p='$d/dc_maple.sv'; s=open(p).read(); o=os.environ['OLD']; n=os.environ['NEW']
if s.count(o)!=1: sys.exit('pattern found %d times' % s.count(o))
open(p,'w').write(s.replace(o,n))" || { echo "$name: PATTERN NOT FOUND"; miss=1; continue; }
  n=$((n+1))
  ( cd $d && $HOME/local/usr/bin/verilator -Wno-fatal -Wno-WIDTH -Wno-UNOPTFLAT --cc --exe --build -O2 --top-module dc_maple --Mdir b dc_maple.sv $T/sim/soc/tb_maple.cpp > build.log 2>&1 ) || { echo "$name: build failed (counts as caught)"; continue; }
  caught=0; for s in 1 2 3; do $d/b/Vdc_maple $W/blank.vmu +seed=$s > $d/run$s.log 2>&1 || { caught=1; break; }; done
  if [ $caught = 1 ]; then echo "$name: caught"; else echo "$name: NOT CAUGHT"; miss=1; fi
done < $T/tools/maple_mutations.txt
echo "maple mutations: $n run, $([ $miss = 0 ] && echo 'all caught' || echo 'some NOT caught')"
exit $miss
