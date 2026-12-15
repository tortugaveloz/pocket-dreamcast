#!/bin/bash
# run_irq.sh : the V-blank interrupts of gpu_spg with XSH = 4 against the picture's position (tb_irq.cpp, docs/sa2-tear.md): 480i and 240p, 0 and 3 frames with extra lines
cd "$(dirname "$0")" && . ../../tools/env.sh
verilator --cc --exe --build -j 8 -O2 -Wno-fatal -Wno-WIDTH -Wno-lint -Wno-style -GXSH=4 --top-module gpu_spg ../../rtl/gpu/gpu_spg.sv tb_irq.cpp --Mdir build_irq > build_irq.log 2>&1 || { echo "build failed"; exit 1; }
rc=0
for a in "0 1" "3 1" "7 1" "0 0" "3 0"; do echo "ext/mode $a: $(./build_irq/Vgpu_spg $a | tail -1)"; ./build_irq/Vgpu_spg $a | tail -1 | grep -q PASS || rc=1; done
exit $rc
