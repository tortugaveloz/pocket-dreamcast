#!/bin/bash
# gpu_abltab.sh : one line per ablation fit (study/gpu-new/abl_*): ALM / M10K / DSP / registers and the difference to base_he seed 1
T=$(cd "$(dirname "$0")/.." && pwd); b=$(awk '{print $5}' $T/study/gpu-new/base_he_b0/s1.txt | tr -d ,)
printf "%-18s %7s %6s %5s %4s %7s\n" tag ALM dALM M10K DSP REG
for d in $T/study/gpu-new/abl_*; do f=$d/s1.txt; [ -f $f ] || continue
  a=$(awk '{print $5}' $f | tr -d ,); printf "%-18s %7s %+6d %5s %4s %7s\n" $(basename $d | sed s/abl_//) $a $((a-b)) $(awk '{print $7,$9,$11}' $f); done
