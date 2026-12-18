#!/bin/bash
# EQ=1 ./run.sh: with dc_g1_ref.sv (the file before the area rework) in lock-step, every output compared in every clock. FAD=1 ./run.sh ... : with the macro CDDA_FAD (REQ_STAT gives the FAD; the bench checks it). run.sh [seeds="1 2 3"] [test=all] : CD-DA on dc_g1 (macro CDDA) with the CD's part of the output mixer (aica_cdmix) against the model of tb_cdda.cpp.
#   tests: once repeat forever pause stop read levels slow rand (all by default). Exit code 0 = every run passed.
cd "$(dirname "$0")" && . ../../tools/env.sh
verilator --cc --exe --build -j 8 -O2 -Wno-fatal -Wno-WIDTH -Wno-lint -Wno-style -DCDDA $([ -n "$FAD" ] && echo '-DCDDA_FAD -CFLAGS -DFADCHK') --top-module cd_top cd_top.sv ../../rtl/soc/dc_g1.sv ../../rtl/aica/aica_cdmix.sv $([ -n "$EQ" ] && echo '-DEQREF dc_g1_ref.sv -CFLAGS -DEQREF') tb_cdda.cpp --Mdir build$FAD$EQ > build.log 2>&1 || { echo "build failed"; tail -30 build.log; exit 1; }
rc=0; for s in ${1:-1 2 3}; do ./build$FAD$EQ/Vcd_top $s ${2:-all} | tail -14; [ ${PIPESTATUS[0]} = 0 ] || rc=1; done; exit $rc
