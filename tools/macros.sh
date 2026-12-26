# macros.sh : the macros the core still has (docs/macros.md). Source it and call  check_macros "<list>"  : fails (and says which) for a name that is
#   not one of them, so that a macro that was removed is never taken silently. A name may carry a value (NAME=1).
KEPT_MACROS="DIV8 SH4_EARLY IC_ACLS DQ_PRE FPU_HZQ FPC_SEL DC_CONF FPU_FWD_MLAB FPU_FWD FPU_FWD_Q1 FPST_E FDIV_ND D64K BR_STATS WF16 BTB BTB_IB IC_PF IC_PFD IC_EF FSCHG_SPEC FQ16 PF_NEXT FPUOV_DOT VMU_OFF PADS PADS_SHARE PADS_PULL PADS_A TRIG_BIN SDR_SB DIV4 PREF FPUOV FPUSHARE FPUSHARE_FLOAT FPUSHARE_FTRC TC_BLK VGA480 RGB480I CDDA TA_SPILL TA_STREAM TA_BINOV TA_NOMIPK TA_EMDLY TA_DIVR4 TA_INTCV TA_MVSKIP ISP_HOLD ISP_NOREJ TC_NL NO_AUDIO DBG_OVERLAY NO_CUTS CPU_VQM"
check_macros() {
  local m n have_div4=0 have_div8=0
  for m in $1; do
    case "$m" in
      DIV4|DIV4=1) have_div4=1 ;;
      DIV8) have_div8=1 ;;
      DIV8=*) echo "DIV8 takes no value" >&2; return 1 ;;
    esac
    n=${m%%=*}
    case " $KEPT_MACROS " in *" $n "*) ;; *) echo "macros: $n is not a macro of the core (any more): see docs/macros.md" >&2; return 1;; esac
  done
  if [ "$have_div8" = 1 ] && [ "$have_div4" != 1 ]; then
    echo "DIV8 requires DIV4" >&2
    return 1
  fi
}
