#!/bin/bash
# final_fits.sh : the configurations of docs/area.md, three seeds each, one batch after the other (the RTL must not change meanwhile).
#   core only, no FPU / with FPU  (quartus/core.sdc);  core + caches, no FPU / with FPU  (quartus/top.sdc);  top with the speed flow.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
cd $T
SDC=$T/quartus/core.sdc tools/fit_batch.sh F sh4_core "FPU=0" nofpu 3
SDC=$T/quartus/core.sdc tools/fit_batch.sh F sh4_core "FPU=1" fpu 3
SDC=$T/quartus/top.sdc  MODES=area tools/fit_batch.sh T sh4_top "" t5 3
SDC=$T/quartus/top.sdc  tools/fit_batch.sh T sh4_top "FPU=0" nofpu 3
SDC=$T/quartus/top.sdc  MODES=speed tools/fit_batch.sh T sh4_top "" t5 3
