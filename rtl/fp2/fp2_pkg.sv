// latencies of the 200 MHz FPU units
package fp2_pkg;
  localparam int FMA_CD  = 14;
  localparam int FMA_LAT = 25;
  localparam int MISC_LAT = 11;
  localparam bit FP_SHARE = 1'b1;     // FLOAT and FTRC run on the FMA unit (fp2_fma in_fl / in_ft: the 100 MHz unit's FPUSHARE); 0: the separate unit fp2_misc
endpackage
