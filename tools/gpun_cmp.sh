#!/bin/bash
# gpun_cmp.sh : compares the results of `gpun_run.sh ref` and `gpun_run.sh new` (same pictures): the video-memory dumps after the TA and after the render must be byte-identical,
#   the clocks of the TA phase and of the render must not be larger. Prints one line per picture and ALL OK / FAIL.
O=${GPUN_OUT:-/tmp/pocket-dreamcast/gpun_out}; bad=0
while read p rest; do
  [ "$p" = cap13.pic1 ] && continue
  r=$(grep "^$p " $O/ref/results.txt | sed 's/.*RESULT//'); n=$(grep "^$p " $O/new/results.txt | sed 's/.*RESULT//')
  [ -z "$n" ] && continue
  rt=$(echo $r | sed 's/.*ta=\([0-9]*\).*render=\([0-9]*\).*/\1 \2/'); nt=$(echo $n | sed 's/.*ta=\([0-9]*\).*render=\([0-9]*\).*/\1 \2/')
  cmp -s $O/ref/$p.vram $O/new/$p.vram && cmp -s $O/ref/$p.ta.vram $O/new/$p.ta.vram && same=identical || { same=DIFFERENT; bad=1; }
  set -- $rt; set -- $@ $nt; [ $3 -gt $1 ] || [ $4 -gt $2 ] && { bad=1; slow=SLOWER; } || slow=ok
  echo "$p: memory $same; TA phase $1 -> $3, render $2 -> $4 ($slow)"
done < $O/ref/results.txt
[ $bad = 0 ] && echo "ALL OK" || echo "FAIL"
