#!/bin/bash
# cpu_vqm.sh <out.vqm> : the CPU (sh4_top as the Pocket build has it: FPU 1, FIPR_SER 1, OBS 0, the macros of $CPU_MACROS) synthesized on its
#   own with the balanced technique, written as a mapped netlist (VQM) whose module is `sh4_cpu` (big_endian and nmi_bl_en tied to 0, the
#   observation outputs left out). tools/pocket_build.sh with CPU_VQM=<out.vqm> builds the console around it: the rest of the design may then
#   be synthesized with another technique (the Lite edition ignores an optimization technique given to one instance; a netlist keeps its
#   mapping). Work area $DC_SCRATCH/cpuvqm.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
out=$1
W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/cpuvqm
rm -rf $W; mkdir -p $W; cp $T/rtl/sh4_*.sv $W/; cd $W
# CPU_FPU_AREA=1: the FPU first, on its own with the area technique (a netlist, sh4_fpu_v), then the CPU around it (balanced)
fpu_macro=""
if [ -n "$CPU_FPU_AREA" ]; then
  F=$W/fpu; mkdir -p $F; cp $T/rtl/sh4_fp_pkg.sv $T/rtl/sh4_pkg.sv $T/rtl/sh4_fpu*.sv $F/; cd $F
  cat > sh4_fpu_v.sv <<'EOF2'
module sh4_fpu_v (
  input  logic clk, rst, flush, go, input logic [4:0] g_fop, g_fn, g_fm, input logic [1:0] g_fvn, g_fvm, input logic [31:0] g_pc, input logic kill,
  input  logic [1:0] g_cls, g_kind, g_fmaop, input logic g_ftrc, g_x, g_sf, g_sm, g_ov, output logic pser_o, input logic kill_rp,
  input  logic [2:0] i_cls, input logic i_rn, i_rm, i_r0, i_wn, i_ru, i_wu, input logic [2:0] i_ws, input logic i_ov, input logic [1:0] i_vx, i_fvn, i_fvm, input logic [4:0] i_fn, i_fm, input logic i_iss,
  output logic hz, input logic [19:0] i_ri, output logic [31:0] st_data, input logic ld_v, input logic [4:0] ld_fn, input logic [31:0] ld_data,
  input  logic fpul_wr, fpscr_wr, input logic [31:0] cw_data, output logic [31:0] fpul_o, fpscr_o,
  output logic busy, tpend, t_we, t_val, ser_needed, exc_v, output logic [31:0] exc_pc, input logic exc_ack);
  sh4_fpu #(.FIPR_SER(1'b1)) u (.clk, .rst, .flush, .go, .g_fop, .g_fn, .g_fm, .g_fvn, .g_fvm, .g_pc, .kill, .g_cls, .g_kind, .g_fmaop, .g_ftrc,
    .g_x, .g_sf, .g_sm, .g_ov, .pser_o, .kill_rp, .i_cls, .i_rn, .i_rm, .i_r0, .i_wn, .i_ru, .i_wu, .i_ws, .i_ov, .i_vx, .i_fvn, .i_fvm, .i_fn, .i_fm, .i_iss, .hz, .dbg_hz(), .i_ri,
    .st_data, .ld_v, .ld_fn, .ld_data, .fpul_wr, .fpscr_wr, .cw_data, .fpul_o, .fpscr_o, .busy, .tpend, .t_we, .t_val, .ser_needed,
    .exc_v, .exc_pc, .exc_ack, .dbg_f(), .dbg_xf());
endmodule
EOF2
  printf 'create_clock -name clk -period 10.0 [get_ports clk]\n' > p.sdc
  {
    echo 'set_global_assignment -name FAMILY "Cyclone V"'; echo 'set_global_assignment -name DEVICE 5CEBA4F23C8'
    echo 'set_global_assignment -name TOP_LEVEL_ENTITY sh4_fpu_v'; echo 'set_global_assignment -name PROJECT_OUTPUT_DIRECTORY out'
    echo 'set_global_assignment -name SDC_FILE p.sdc'; echo 'set_global_assignment -name OPTIMIZATION_MODE "BALANCED"'
    echo 'set_global_assignment -name OPTIMIZATION_TECHNIQUE AREA'; echo 'set_global_assignment -name ALLOW_ANY_RAM_SIZE_FOR_RECOGNITION ON'
    for f in sh4_pkg.sv sh4_fp_pkg.sv; do echo "set_global_assignment -name SYSTEMVERILOG_FILE $f"; done
    for f in *.sv; do case $f in *pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE $f" ;; esac; done
    python3 $T/tools/vpins.py sh4_fpu_v .
  } > p.qsf
  echo 'PROJECT_REVISION = "p"' > p.qpf
  $QUARTUS_BIN/quartus_map p > syn.log 2>&1 || { grep "Error (" syn.log | head -5; exit 1; }
  $QUARTUS_BIN/quartus_cdb p --vqm=$W/sh4_fpu_v.vqm > vqm.log 2>&1 || { grep "Error" vqm.log | head -5; exit 1; }
  python3 $T/tools/vqm_fix.py $W/sh4_fpu_v.vqm fpu_mif
  mkdir -p $W/fpu_mif; cp db/*.mif $W/fpu_mif/ 2>/dev/null
  cd $W; rm -f sh4_fpu.sv sh4_fpu_*.sv; fpu_macro="FPU_VQM=1"
fi
cat > sh4_cpu.sv <<'EOF'
module sh4_cpu (
  input  logic        clk, rst_n, man_rst_n, oc_inv,
  input  logic        irq_req, input logic [3:0] irq_lvl, input logic [11:0] irq_code, input logic nmi_req,
  output logic        irq_ack, irq_ack_nmi, sleeping,
  output logic        rd_req, output logic [28:0] rd_addr, rd_addr_d, rd_addr_i, output logic rd_burst_d, rd_burst_i, rd_pick_d, rd_burst,
  input  logic        rd_ready, rd_valid, input logic [63:0] rd_data, input logic rd_last,
  output logic        wr_req, output logic [28:0] wr_addr, output logic [63:0] wr_data, output logic [7:0] wr_be, output logic wr_burst, wr_last,
  input  logic        wr_ready);
  sh4_top #(.FPU(1'b1), .FIPR_SER(1'b1), .OBS(1'b0)) u_cpu (
    .clk, .rst_n, .man_rst_n, .big_endian(1'b0), .oc_inv, .irq_req, .irq_lvl, .irq_code, .nmi_req, .nmi_bl_en(1'b0), .irq_ack, .irq_ack_nmi, .sleeping,
    .rd_req, .rd_addr, .rd_addr_d, .rd_addr_i, .rd_burst_d, .rd_burst_i, .rd_pick_d, .rd_burst, .rd_ready, .rd_valid, .rd_data, .rd_last,
    .wr_req, .wr_addr, .wr_data, .wr_be, .wr_burst, .wr_last, .wr_ready, .ret_n(), .dbg_pc(), .dbg_st(), .trc_v(), .trc_pc());
endmodule
EOF
# CPU_PCOUT=1: the netlist also gives the retiring instruction's pc (ret_n, dbg_pc: OBS on, the other observation outputs left out), for a profile
if [ -n "$CPU_PCOUT" ]; then
  sed -i -e 's/  input  logic        wr_ready);/  input  logic        wr_ready, output logic [1:0] ret_n, output logic [31:0] dbg_pc);/' -e "s/\.OBS(1'b0)/.OBS(1'b1)/" -e 's/\.ret_n(), \.dbg_pc()/.ret_n, .dbg_pc/' sh4_cpu.sv
fi
printf 'create_clock -name clk -period 10.0 [get_ports clk]\n' > p.sdc
{
  echo 'set_global_assignment -name FAMILY "Cyclone V"'
  echo 'set_global_assignment -name DEVICE 5CEBA4F23C8'
  echo 'set_global_assignment -name TOP_LEVEL_ENTITY sh4_cpu'
  echo 'set_global_assignment -name PROJECT_OUTPUT_DIRECTORY out'
  echo 'set_global_assignment -name SDC_FILE p.sdc'
  echo 'set_global_assignment -name OPTIMIZATION_MODE "BALANCED"'
  echo 'set_global_assignment -name ALLOW_ANY_RAM_SIZE_FOR_RECOGNITION ON'
  echo 'set_global_assignment -name SYNTH_PROTECT_SDC_CONSTRAINT ON'
  for f in sh4_*pkg.sv; do echo "set_global_assignment -name SYSTEMVERILOG_FILE $f"; done
  [ -n "$fpu_macro" ] && echo "set_global_assignment -name VQM_FILE sh4_fpu_v.vqm"
  for f in *.sv; do case $f in *pkg.sv) ;; *) echo "set_global_assignment -name SYSTEMVERILOG_FILE $f" ;; esac; done
  python3 $T/tools/vpins.py sh4_cpu .
  for m in ${CPU_MACROS:-ICACHE_DM32 ICACHE_HASH DCACHE_EF DCACHE32 NOPF=1} $fpu_macro; do echo "set_global_assignment -name VERILOG_MACRO \"$m\""; done
} > p.qsf
echo 'PROJECT_REVISION = "p"' > p.qpf
$QUARTUS_BIN/quartus_map p > syn.log 2>&1 || { grep "Error (" syn.log | head -5; exit 1; }
# (the netlist of the synthesis: a fit of the CPU alone would add its own route-throughs and duplicates; vqm_fix makes its MLAB and DSP cells readable)
[ -n "$CPU_VQM_POSTFIT" ] && { $QUARTUS_BIN/quartus_fit p > fit.log 2>&1 || { grep "Error (" fit.log | head -5; exit 1; }; }
$QUARTUS_BIN/quartus_cdb p --vqm=$out > vqm.log 2>&1 || { grep "Error" vqm.log | head -5; exit 1; }
# the atoms' unconnected high bits taken out of their buses (read back as used bits); the RAMs' contents (the FSCA table) next to the netlist in cpu_mif/
python3 $T/tools/vqm_fix.py $out
mkdir -p $(dirname $out)/cpu_mif; cp db/*.mif $(dirname $out)/cpu_mif/ 2>/dev/null; cp fpu_mif/*.mif $(dirname $out)/cpu_mif/ 2>/dev/null
sed -i 's#init_file = "fpu_mif/#init_file = "cpu_mif/#' $out
grep -h "Estimate of Logic utilization\|Total registers" syn.log | head -2
ls -la $out
