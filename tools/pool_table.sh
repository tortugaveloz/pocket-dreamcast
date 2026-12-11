#!/bin/bash
# pool_table.sh <frame bench> <capture prefix>...: per capture (tb_snap +cap=) the triangles the TA parsed, the records it stored, the triangles it dropped at the pool's end, the bytes the
# records and the object lists' grown blocks take against the pool, with PASSES pictures run one after the other (the graceful overflow's level adapts: PASSES=4; the last is printed)
#   sim/soc: make frame FB=build_frame FRAMEDEF="-GISP_L=1 -GMODVOL=0 -GYUV=2";  tools/pool_table.sh sim/soc/build_frame/Vframe_top ~/dc-capture/chuchu/chu2_cap88.pic1 ...
b=$1; shift
echo "capture triangles records dropped record_bytes object_list_bytes pool_bytes margin_bytes ov_lvl"
for f in "$@"; do
  PASSES=${PASSES:-4} $b $f +mode=1 | python3 -I -c '
import sys,re
t=sys.stdin.read(); f=sys.argv[1]
def last(p): return re.findall(p,t)[-1]
tri,rec,kil=map(int,last(r"CNT triangles (\d+) records (\d+) limit_killed (\d+)"))
lv=re.findall(r"ov_lvl_now (\d+)",t); lv=lv[-1] if lv else "-"
nopb,itp=[int(x,16) for x in last(r"TA_NEXT_OPB ([0-9a-f]+) TA_ITP_CURRENT ([0-9a-f]+)")]
opi=int(re.findall(r"NEXT_OPB_INIT ([0-9a-f]+)",t)[0],16); isb=int(re.findall(r"ISP_BASE ([0-9a-f]+)",t)[0],16)
base=(isb+127)&~127; pool=opi-base; recb=itp-base; olb=opi-nopb
print(f.split("/")[-1],tri,rec,kil,recb,olb,pool,pool-recb-olb,lv)' $f
done
