#!/bin/bash
# cpu200_vqm.sh <out.vqm> : the 200 MHz CPU (bu2_top, rtl/bu2 + rtl/fp2: FPU 1, FIPR_SER 1, FP2 1, COP2 1, OBS 0, ORA 0 as the SoC's dc_cpu2x has it) synthesized on its own with the
#   speed technique of the CPU campaign (docs/cpu-200mhz-incremental.md: HIGH PERFORMANCE EFFORT, SPEED) and written as a mapped netlist (VQM) whose module is `bu2_cpu` (big_endian and nmi_bl_en tied
#   to 0, the observation outputs left out). tools/pocket_build.sh with CPU_VQM=<out.vqm> and the macro CPU200BU builds the console around it (docs/soc-cpu200.md): the rest of the design is
#   synthesized with the area technique. Work area $DC_SCRATCH/cpu200vqm.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
out=$1
W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/cpu200vqm${TAG}
rm -rf $W; mkdir -p $W; cp $T/rtl/bu2/*.sv $T/rtl/bu2/*.svh $T/rtl/fp2/*.sv $T/rtl/fp2/*.svh $T/rtl/sh4_pkg.sv $T/rtl/sh4_fp_pkg.sv $T/rtl/sh4_decode.sv $T/rtl/sh4_fpu_fma.sv $T/rtl/sh4_fpu_divsqrt.sv $T/rtl/sh4_fpu_misc.sv $T/rtl/sh4_fpu_dot.sv $T/rtl/sh4_fpu_trigrom.sv $T/rtl/sh4_fpu_trig.sv $T/rtl/sh4_fpu.sv $W/ 2>/dev/null; cd $W
cat > bu2_cpu.sv <<EOT
module bu2_cpu (
  input  logic        clk, rst_n, man_rst_n, oc_inv,
  input  logic        irq_req, input logic [3:0] irq_lvl, input logic [11:0] irq_code, input logic nmi_req,
  output logic        irq_ack, irq_ack_nmi, sleeping,
  output logic        rd_req, output logic [28:0] rd_addr, rd_addr_d, rd_addr_i, output logic rd_burst_d, rd_burst_i, rd_pick_d, rd_burst,
  input  logic        rd_ready, rd_valid, input logic [63:0] rd_data, input logic rd_last,
  output logic        wr_req, output logic [28:0] wr_addr, output logic [63:0] wr_data, output logic [7:0] wr_be, output logic wr_burst, wr_last,
  input  logic        wr_ready);
  bu2_top #(.FPU(1'b${CPU_FPU:-1}), .FIPR_SER(1'b1), .FP2(1'b${CPU_FP2:-1}), .COP2(1'b${CPU_COP2:-1}), .OBS(1'b0), .ORA(1'b0)) u_cpu (
    .clk, .rst_n, .man_rst_n, .big_endian(1'b0), .oc_inv, .irq_req, .irq_lvl, .irq_code, .nmi_req, .nmi_bl_en(1'b0), .irq_ack, .irq_ack_nmi, .sleeping,
    .rd_req, .rd_addr, .rd_addr_d, .rd_addr_i, .rd_burst_d, .rd_burst_i, .rd_pick_d, .rd_burst, .rd_ready, .rd_valid, .rd_data, .rd_last,
    .wr_req, .wr_addr, .wr_data, .wr_be, .wr_burst, .wr_last, .wr_ready, .ret_n(), .dbg_pc(), .dbg_st(), .trc_v(), .trc_pc());
endmodule
EOT
printf 'create_clock -name clk -period %s [get_ports clk]\n' ${CPU_NS:-5.0} > p.sdc
{
  echo 'set_global_assignment -name FAMILY "Cyclone V"'
  echo 'set_global_assignment -name DEVICE 5CEBA4F23C8'
  echo 'set_global_assignment -name TOP_LEVEL_ENTITY bu2_cpu'
  echo 'set_global_assignment -name PROJECT_OUTPUT_DIRECTORY out'
  echo 'set_global_assignment -name SDC_FILE p.sdc'
  echo "set_global_assignment -name OPTIMIZATION_MODE \"${OPTMODE:-HIGH PERFORMANCE EFFORT}\""
  echo "set_global_assignment -name OPTIMIZATION_TECHNIQUE ${TECH:-SPEED}"
  echo 'set_global_assignment -name ALLOW_ANY_RAM_SIZE_FOR_RECOGNITION ON'
  echo 'set_global_assignment -name AUTO_SHIFT_REGISTER_RECOGNITION OFF'
  echo 'set_global_assignment -name SYNTH_PROTECT_SDC_CONSTRAINT ON'
  for f in *pkg.sv; do echo "set_global_assignment -name SYSTEMVERILOG_FILE $f"; done
  for f in *.sv; do case $f in *pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE $f" ;; esac; done
  python3 $T/tools/vpins.py bu2_cpu .
} > p.qsf
[ -n "$VQM_QSF" ] && cat $VQM_QSF >> p.qsf     # VQM_QSF=<file of qsf lines>: synthesis options of an experiment (docs/soc200.md)
echo 'PROJECT_REVISION = "p"' > p.qpf
$QUARTUS_BIN/quartus_map p > syn.log 2>&1 || { grep "Error (" syn.log | head -5; exit 1; }
$QUARTUS_BIN/quartus_cdb p --vqm=$out > vqm.log 2>&1 || { grep "Error" vqm.log | head -5; exit 1; }
python3 $T/tools/vqm_fix.py $out
mkdir -p $(dirname $out)/cpu_mif; cp db/*.mif $(dirname $out)/cpu_mif/ 2>/dev/null
grep -h "Estimate of Logic utilization\|Total registers" syn.log | head -2
ls -la $out
