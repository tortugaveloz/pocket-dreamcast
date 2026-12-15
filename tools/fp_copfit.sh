#!/bin/bash
# copfit.sh <top: fp2_cop> <tag> [n seeds] [first seed]
T=$(cd "$(dirname "$0")/.." && pwd)
D=/tmp/pocket-dreamcast/cop_src_$2; rm -rf $D; mkdir -p $D
cp $T/rtl/fp2/*.sv $T/rtl/fp2/*.svh $T/rtl/sh4_pkg.sv $T/rtl/sh4_fp_pkg.sv $T/rtl/sh4_fpu_trig.sv $T/rtl/sh4_fpu_trigrom.sv $D/
cd $T; BU2_FROM=$D BU2_BATCH=${BU2_BATCH:-4} bash tools/bu2_fits.sh $1 $2 ${3:-8} ${4:-1}
rm -rf $D
