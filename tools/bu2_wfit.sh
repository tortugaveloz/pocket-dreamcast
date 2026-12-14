#!/bin/bash
# bu2_wfit.sh <tag> [n seeds, default 16] [first seed, default 1] : fits the WHOLE 200 MHz CPU (bu2_top = core + wrapper + fp2_cop coprocessor, FPU = COP2, OBS = 0; a stub bu2_fpw in the snapshot)
#   with tools/bu2_fits.sh (8 seeds at a time, ~5-6 minutes per 8).  SRCROOT=<dir with rtl/bu2 and rtl/fp2> fits another tree (an ablation copy) instead of this one.
#   Results: study/bu2/<tag>_b*/ ; summary line on stdout; tools/bu2_closed.sh <tag> counts the seeds that close in setup, hold and pulse width.
T=$(cd "$(dirname "$0")/.." && pwd); R=${SRCROOT:-$T}
D=${DC_SCRATCH:-/tmp/pocket-dreamcast}/w_src_$1; rm -rf $D; mkdir -p $D
cp $R/rtl/bu2/*.sv $D/; cp $R/rtl/fp2/*.sv $R/rtl/fp2/*.svh $D/; cp $T/rtl/sh4_pkg.sv $T/rtl/sh4_fp_pkg.sv $T/rtl/sh4_fpu_trigrom.sv $D/
cat > $D/bu2_fpw.sv <<'EOS'
module bu2_fpw #(parameter int FIPR_SER = 1, parameter bit FP2 = 1'b0) (
  input  logic clk, rst, input logic cw_v, input logic [15:0] cw_ir, input logic [31:0] cw_d, output logic cw_ready,
  input  logic sw_v, input logic [7:0] sw_info, output logic sw_have, output logic [31:0] sw_data, input logic sw_ack,
  input  logic fx_v, input logic [15:0] fx_ir, output logic fx_have, output logic [31:0] fx_data, output logic fpe_v);
  assign cw_ready = 1'b1; assign sw_have = 1'b1; assign sw_data = 32'd0; assign fx_have = 1'b0; assign fx_data = 32'd0; assign fpe_v = 1'b0;
endmodule
EOS
sed -i "s/parameter bit FPU = 1'b0/parameter bit FPU = 1'b1/; s/parameter bit FIPR_SER = 1'b0/parameter bit FIPR_SER = 1'b1/; s/parameter bit FP2 = 1'b0/parameter bit FP2 = 1'b1/; s/parameter bit COP2 = 1'b0/parameter bit COP2 = 1'b1/; s/parameter bit OBS = 1'b1/parameter bit OBS = 1'b0/" $D/bu2_top.sv
cd $T; BU2_FROM=$D bash tools/bu2_fits.sh bu2_top $1 ${2:-16} ${3:-1}
rm -rf $D
