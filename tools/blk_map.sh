#!/bin/bash
# blk_map.sh <top> [PARAM=val ...] : synthesis alone (quartus_map, the area technique as the whole-system fit) of one module of rtl/ with its ports as virtual pins: the combinational ALUTs and registers,
#   in a minute or two. Macros: MACROS="A=1 B" (default: tools/nightly.env's whole-system macros), parameters of the top by the arguments. Work area $DC_SCRATCH/blk_<top>_<tag> (TAG=...).
#   For a change that moves logic only: the ALUT count of the top is the figure (docs/gpu-area.md: the design is ALUT bound).
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
top=$1; shift
set -a; . $T/tools/nightly.env; set +a
W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/blk_${top}_${TAG:-x}
rm -rf $W; mkdir -p $W/rtl; cp $T/rtl/*.sv $T/rtl/*/*.sv $W/rtl/ 2>/dev/null
[ -n "$OVERRIDE" ] && cp $OVERRIDE $W/rtl/      # OVERRIDE="file.sv ...": replacement versions of rtl files (an experiment)
cd $W
{
  echo 'set_global_assignment -name FAMILY "Cyclone V"'; echo 'set_global_assignment -name DEVICE 5CEBA4F23C8'
  echo "set_global_assignment -name TOP_LEVEL_ENTITY $top"; echo 'set_global_assignment -name OPTIMIZATION_MODE "BALANCED"'
  echo 'set_global_assignment -name OPTIMIZATION_TECHNIQUE AREA'; echo 'set_global_assignment -name ALLOW_ANY_RAM_SIZE_FOR_RECOGNITION ON'
  for f in rtl/*pkg.sv; do echo "set_global_assignment -name SYSTEMVERILOG_FILE $f"; done
  for f in rtl/*.sv; do case $f in *pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE $f" ;; esac; done
  python3 $T/tools/vpins.py $top rtl
  for m in $MACROS $MACROS_ADD; do case " $MACROS_DROP " in *" $m "*) continue;; esac; echo "set_global_assignment -name VERILOG_MACRO \"$m\""; done
  [ "${CUT_RCACHE:-0}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "GPU_NORCACHE=1"'
  [ "${CUT_ISPL1:-1}" = 1 ] && echo 'set_global_assignment -name VERILOG_MACRO "ISP_L1=1"'
  for p in "$@"; do echo "set_parameter -name ${p%%=*} ${p#*=}"; done
  [ -n "$AUDIO_CUTS" ] && for m in AICA_NOFILT AICA_NONOISE AUD_HOLD AICA_NOLFO GPU_NOYUV GPU_NO888P GPU_NOMODVOL; do echo "set_global_assignment -name VERILOG_MACRO \"$m=1\""; done
} > p.qsf
echo 'PROJECT_REVISION = "p"' > p.qpf
$QUARTUS_BIN/quartus_map p > syn.log 2>&1 || { grep "Error (" syn.log | head -5; exit 1; }
grep -E "Combinational ALUT usage for logic|Dedicated logic registers" p.map.rpt | head -2; grep -E "Total registers|Total block memory" p.map.summary
