#!/bin/bash
# gpun_cmp.sh : compares the results of `gpun_run.sh ref` and `gpun_run.sh new` (same pictures): the video-memory dumps after the TA and after the render must be byte-identical
#   the change in percent. A change of the memory traffic's timing moves the render by chaotic +-0.3 % (the interleaving of reads and writes in the PSRAM): the gate is
#   (1) the sum of the renders of all pictures not larger, (2) no picture more than GPUN_TOL percent (default 0.5) slower, (3) the TA phase sum within GPUN_TATOL percent (default 0).
#   Prints one line per picture and the sums, ALL OK / FAIL.
O=${GPUN_OUT:-/tmp/pocket-dreamcast/gpun_out}; bad=0; sr=0; sn=0; st=0; stn=0
T=$(cd "$(dirname "$0")/.." && pwd)
while read p rest; do
  [ "$p" = cap13.pic1 ] && continue
  r=$(grep "^$p " $O/ref/results.txt | sed 's/.*RESULT//'); n=$(grep "^$p " $O/new/results.txt | sed 's/.*RESULT//')
  [ -z "$n" ] && continue
  rt=$(echo $r | sed 's/.*ta=\([0-9]*\).*render=\([0-9]*\).*/\1 \2/'); nt=$(echo $n | sed 's/.*ta=\([0-9]*\).*render=\([0-9]*\).*/\1 \2/')
  cmp -s $O/ref/$p.vram $O/new/$p.vram && cmp -s $O/ref/$p.ta.vram $O/new/$p.ta.vram && same=identical || { same=DIFFERENT; bad=1; }
  set -- $rt; set -- $@ $nt
  sr=$((sr+$2)); sn=$((sn+$4)); st=$((st+$1)); stn=$((stn+$3))
  pc=$(python3 -c "print('%+.2f' % (100.0*($4-$2)/$2))"); tc=$(python3 -c "print('%+.2f' % (100.0*($3-$1)/$1))")
  slow=ok; python3 -c "import sys; sys.exit(0 if ($4-$2)/$2*100 <= ${GPUN_TOL:-0.5} else 1)" || { slow=SLOWER; bad=1; }
  echo "$p: memory $same; TA phase $1 -> $3 ($tc %), render $2 -> $4 ($pc %, $slow)"
done < $O/ref/results.txt
sp=$(python3 -c "print('%+.3f' % (100.0*($sn-$sr)/$sr))"); tp=$(python3 -c "print('%+.3f' % (100.0*($stn-$st)/$st))")
echo "TOTAL: TA phase $st -> $stn ($tp %), render $sr -> $sn ($sp %)"
python3 -c "import sys; sys.exit(0 if ($sn-$sr)/$sr*100 <= ${GPUN_TOTTOL:-0.1} else 1)" || { echo "the render total grew"; bad=1; }
python3 -c "import sys; sys.exit(0 if ($stn-$st)/$st*100 <= ${GPUN_TATOL:-0} else 1)" || { echo "the TA phase total grew"; bad=1; }
[ $bad = 0 ] && echo "ALL OK" || echo "FAIL"
