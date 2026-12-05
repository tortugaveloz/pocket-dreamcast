#!/bin/bash
# blk_vqm.sh <block> <out.vqm> : one block synthesized on its own as a mapped netlist (VQM), for tools/pocket_build.sh BLK_VQM="<out.vqm> ...":
#   the block keeps the mapping of its own synthesis (BLK_TECH: BALANCED (default) or AREA) while the rest of the design uses another technique
#   (the Lite edition ignores a technique given to one instance). Blocks (the wrapper module, its macro in the RTL, its files):
#     tcache  tsp_tcache_v  TC_VQM  (tsp_tcache PW 114, YUV 2, SLACK 20: the Pocket build's)
#   RAM contents beside the netlist in <block>_mif/. Work area $DC_SCRATCH/blkvqm_<block>.
. "$(dirname "$0")/env.sh"
T=$(cd "$(dirname "$0")/.." && pwd)
blk=$1; out=$2
W=${DC_SCRATCH:-/tmp/pocket-dreamcast}/blkvqm_$blk
rm -rf $W; mkdir -p $W; cd $W
case $blk in
tcache)
  top=tsp_tcache_v; files="gpu_tdpram.sv gpu_sdpram.sv tsp_texel.sv tsp_tcache.sv"
  for f in $files; do cp $T/rtl/gpu/$f .; done
  cat > $top.sv <<'EOV'
module tsp_tcache_v (
  input  logic clk, rst, inval, in_valid, output logic in_ready, input logic [91:0] in_addr_p, input logic [3:0] in_nib_p, input logic [7:0] in_sub_p,
  input  logic [2:0] in_fmt, input logic in_vq, input logic [19:0] in_cbase, input logic [5:0] in_palsel, input logic in_none, input logic [113:0] in_pay,
  input  logic [1:0] pal_fmt, input logic pal_we, pal_re, input logic [9:0] pal_a, input logic [31:0] pal_wd, output logic [31:0] pal_q,
  output logic vm_req, output logic [22:3] vm_addr, output logic vm_burst, input logic vm_ready, vm_valid, input logic [63:0] vm_data, input logic vm_last,
  output logic out_valid, output logic [127:0] out_argb_p, output logic [113:0] out_pay, output logic idle);
  logic [22:0] a [4]; logic n [4]; logic [1:0] s [4]; logic [31:0] o [4];
  always_comb for (int i = 0; i < 4; i++) begin a[i] = in_addr_p[23*i +: 23]; n[i] = in_nib_p[i]; s[i] = in_sub_p[2*i +: 2]; out_argb_p[32*i +: 32] = o[i]; end
  tsp_tcache #(.PW(114), .YUV(2), .SLACK(20)) u (.clk, .rst, .inval, .in_valid, .in_ready, .in_addr(a), .in_nib(n), .in_sub(s), .in_fmt, .in_vq,
    .in_cbase, .in_palsel, .in_none, .in_pay, .pal_fmt, .pal_we, .pal_re, .pal_a, .pal_wd, .pal_q, .vm_req, .vm_addr, .vm_burst, .vm_ready, .vm_valid,
    .vm_data, .vm_last, .out_valid, .out_argb(o), .out_pay, .idle);
endmodule
EOV
  ;;
*) echo "unknown block $blk"; exit 1 ;;
esac
printf 'create_clock -name clk -period 10.0 [get_ports clk]\n' > p.sdc
{
  echo 'set_global_assignment -name FAMILY "Cyclone V"'; echo 'set_global_assignment -name DEVICE 5CEBA4F23C8'
  echo "set_global_assignment -name TOP_LEVEL_ENTITY $top"; echo 'set_global_assignment -name PROJECT_OUTPUT_DIRECTORY out'
  echo 'set_global_assignment -name SDC_FILE p.sdc'; echo 'set_global_assignment -name OPTIMIZATION_MODE "BALANCED"'
  echo "set_global_assignment -name OPTIMIZATION_TECHNIQUE ${BLK_TECH:-BALANCED}"; echo 'set_global_assignment -name ALLOW_ANY_RAM_SIZE_FOR_RECOGNITION ON'
  echo 'set_global_assignment -name SYNTH_PROTECT_SDC_CONSTRAINT ON'
  for f in *.sv; do echo "set_global_assignment -name SYSTEMVERILOG_FILE $f"; done
  python3 $T/tools/vpins.py $top .
} > p.qsf
echo 'PROJECT_REVISION = "p"' > p.qpf
$QUARTUS_BIN/quartus_map p > syn.log 2>&1 || { grep "Error (" syn.log | head -5; exit 1; }
$QUARTUS_BIN/quartus_cdb p --vqm=$out > vqm.log 2>&1 || { grep "Error" vqm.log | head -5; exit 1; }
python3 $T/tools/vqm_fix.py $out ${blk}_mif
mkdir -p $(dirname $out)/${blk}_mif; cp db/*.mif $(dirname $out)/${blk}_mif/ 2>/dev/null
grep -h "Estimate of Logic utilization\|Total registers" syn.log | head -2
ls -la $out
