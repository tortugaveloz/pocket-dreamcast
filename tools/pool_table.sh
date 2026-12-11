#!/bin/bash
# pool_table.sh <frame bench> <capture prefix>...: per capture (tb_snap +cap=) the triangles the TA parsed, the records it stored, the triangles it dropped at the pool's end, the bytes the
# records and the object lists' grown blocks take against the pool, with PASSES pictures run one after the other (the graceful overflow's level adapts: PASSES=4; the last is printed)
#   sim/soc: make frame FB=build_frame FRAMEDEF="-GISP_L=1 -GMODVOL=0 -GYUV=2";  tools/pool_table.sh sim/soc/build_frame/Vframe_top ~/dc-capture/chuchu/chu2_cap88.pic1 ...
b=$1; shift
echo "capture tri records killed rec_bytes ol_bytes pool_bytes margin_bytes ov_lvl"
for f in "$@"; do
  o=$(PASSES=${PASSES:-4} $b $f +mode=1)
  tri=$(echo "$o" | grep "CNT triangles" | tail -1 | awk '{print $3}'); rec=$(echo "$o" | grep "CNT triangles" | tail -1 | awk '{print $5}'); kil=$(echo "$o" | grep "CNT triangles" | tail -1 | awk '{print $7}'); lv=$(echo "$o" | grep "CNT triangles" | tail -1 | awk '{print $NF}')
  isb=$(echo "$o" | grep "CNT regs" | head -1 | awk '{print $11}'); opi=$(echo "$o" | grep "CNT regs" | head -1 | awk '{print $7}')
  nopb=$(echo "$o" | grep "TA pointers" | tail -1 | awk '{print $7}'); itp=$(echo "$o" | grep "TA pointers" | tail -1 | awk '{print $9}')
  python3 -I - "$f" $tri $rec $kil $isb $opi $nopb $itp $lv <<'PY'
import sys
f,tri,rec,kil,isb,opi,nopb,itp,lv=sys.argv[1:]
isb,opi,nopb,itp=[int(x,16) for x in (isb,opi,nopb,itp)]
pool=opi-((isb+127)&~127); recb=itp-((isb+127)&~127) if itp>=isb else itp-((isb+127)&~127); olb=opi-nopb
print(f.split('/')[-1], tri, rec, kil, recb, olb, pool, pool-recb-olb, lv)
PY
done
