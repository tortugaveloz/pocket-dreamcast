#!/bin/bash
# bisect.sh <seed> <mix> <btop> : smallest prefix K of the random program that differs between the reference core and the wrapper
T=$(cd "$(dirname "$0")/.." && pwd); . $T/tools/env.sh
W=/tmp/pocket-dreamcast/fptools/bis; mkdir -p $W; cd $W
cp $T/tests/asm/epilogue.inc .
python3 $T/tools/gen_fp.py $1 full.S 60 $2
BT=$3; MIXV=$2; L0=$(grep -n '^Lcode:' full.S | cut -d: -f1); L1=$(grep -n 'mov.l fpbase2,r8' full.S | cut -d: -f1)
case $MIXV in p|pf) REF=$T/sim/build_s1l/Vsh4_core;; *) REF=$T/sim/build_s1/Vsh4_core;; esac
run() { # K
  head -n $((L0+$1)) full.S > k.S; tail -n +$L1 full.S >> k.S
  $SH4-gcc -x assembler-with-cpp -c k.S -o k.o -m4 -I. && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static k.o -o k.elf && $SH4-objcopy -O binary k.elf k.bin || return 2
  dbuf=$($SH4-nm k.elf | awk '/ dbuf$/{print $1}'); dend=$($SH4-nm k.elf | awk '/ dbuf_end$/{print $1}'); len=$(( 0x$dend - 0x$dbuf ))
  $REF k.bin +dump=ref.dump +dumpbase=$dbuf +dumplen=$(printf '%x' $len) +maxcyc=200000 > /dev/null
  $T/sim/bu2/$BT/Vsh4_top k.bin +dump=new.dump +dumpbase=$dbuf +dumplen=$(printf '%x' $len) +maxcyc=200000 +bgap=2 > /dev/null
  python3 $T/tools/cmp_fp.py ref.dump new.dump $dbuf $dend > diff.txt
}
N=$((L1-L0-1)); echo "program has $N lines"
for ((k=1; k<=N; k++)); do run $k; if [ $? = 1 ]; then echo "first difference with K=$k"; sed -n "$((L0+k))p" full.S; sed -n "$((L0+k-3)),$((L0+k))p" full.S; cat diff.txt; exit; fi; done; echo "no difference"
