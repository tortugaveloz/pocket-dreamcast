#!/bin/bash
# area_ring_fits.sh <D|A|C|B> <seed>... : full-audio fits of the "release + DMA ring only, TC_BLK kept" kit with the area diet of docs/prof-area.md section 10.
#   Common: AUDIO=1 (the release's sound block), CPU macros NODIV4 NOPREF NOFPUOV, no SDR_SB, VMEM_OLD (dc_vmem as before), the DMA ring on (NODMARING not given).
#   D  RING_LEAN + TCB_SHWD                       (the ring's own output register is the port register, no `od` / `dbuf` / `rsrc` / `wu`; the texel cache's block buffer uses the data RAM's write register): TC_BLK exactly as the release (8 blocks)
#   A  D + TCB_N=6                                (six blocks in TC_BLK's buffer: SF3 render 14.6 -> 15.5 ms)
#   B  D + TCB4                                   (four blocks: 17.5 ms: SF3 loses the under-16.7 ms render; fallback)
#   C  A with the FPU as an area netlist          (CPU_FPU_AREA=1: about -12 LABs more, FPU paths close less often)
#   At most 4 seeds a configuration at a time (pocket_batch.sh's limit). The CPU netlist of the coordinator's `ra` fits is reused (same CPU RTL); C needs its own (built by tools/cpu_vqm.sh,
#   /tmp/dc-area-vqm-fa/sh4_cpu.vqm, or rebuilt: leave VQM_REUSE out and give CPU_FPU_AREA=1).
cd "$(dirname "$0")/.." || exit 1
cfg=$1; shift
VQM=${VQM_D:-/tmp/dc-profcpu-fit-ra/vqm/sh4_cpu.vqm}
case $cfg in
  D) M="VMEM_OLD RING_LEAN TCB_SHWD" ;;
  A) M="VMEM_OLD RING_LEAN TCB_SHWD TCB_N=6" ;;
  B) M="VMEM_OLD RING_LEAN TCB_SHWD TCB4" ;;
  C) M="VMEM_OLD RING_LEAN TCB_SHWD TCB_N=6"; VQM=${VQM_C:-/tmp/dc-area-vqm-fa/sh4_cpu.vqm} ;;
  *) echo "configuration D, A, B or C"; exit 2 ;;
esac
AUDIO=1 MACROS_ADD="$M" VQM_REUSE=$VQM DC_SCRATCH=${DC_SCRATCH:-/tmp/dc-area-ring-$cfg} tools/prof_fit.sh ring$cfg "NODIV4 NOPREF NOFPUOV" "$@"
