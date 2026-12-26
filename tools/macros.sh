# macros.sh : the macros the core still has (docs/macros.md). Source it and call  check_macros "<list>"  : fails (and says which) for a name that is
#   not one of them, so that a macro that was removed is never taken silently. A name may carry a value (NAME=1).
KEPT_MACROS="SH4_COMPACT SH4_PIPE SH4_PAIR DIV8 SH4_EARLY IC_ACLS DQ_PRE FPU_HZQ FPC_SEL DC_CONF FPU_FWD_MLAB FPU_FWD FPU_FWD_Q1 FPST_E FDIV_ND D64K BR_STATS WF16 BTB BTB_IB IC_PF IC_PFD IC_EF FSCHG_SPEC FQ16 PF_NEXT FPUOV_DOT VMU_OFF PADS PADS_SHARE PADS_PULL PADS_A TRIG_BIN SDR_SB DIV4 PREF FPUOV FPUSHARE FPUSHARE_FLOAT FPUSHARE_FTRC TC_BLK VGA480 RGB480I CDDA TA_SPILL TA_STREAM TA_BINOV TA_NOMIPK TA_EMDLY TA_DIVR4 TA_INTCV TA_MVSKIP ISP_HOLD ISP_NOREJ TC_NL NO_AUDIO DBG_OVERLAY NO_CUTS CPU_VQM"
# Check the CPU profile before mapping or simulating the core.
# Check both CPU-only netlist builds and combined CPU/console lists.
check_sh4_profile() {
  local m required seen=" " pipe=0 pair=0 compact=0 incompatible=""
  required="FPUSHARE FPUOV PREF DIV4 IC_EF FSCHG_SPEC FDIV_ND DC_CONF FPC_SEL FPU_HZQ DQ_PRE IC_ACLS FPU_FWD_MLAB FPST_E SH4_EARLY"
  for m in $1; do
    case "$m" in
      SH4_COMPACT) compact=1 ;;
      SH4_COMPACT=*) echo "SH4_COMPACT takes no value" >&2; return 1 ;;
      SH4_PIPE) pipe=1 ;;
      SH4_PAIR) pair=1 ;;
      SH4_PIPE=*|SH4_PAIR=*) echo "SH4_PIPE and SH4_PAIR take no values" >&2; return 1 ;;
      FPU_FWD*|BTB*|IC_PF*|FQ16*|WF16*|PF_NEXT*|BR_STATS*|FPUOV_DOT*|FPUSHARE_*|SDR_SB*)
        case "$m" in FPU_FWD_MLAB|BTB) ;; *) incompatible="$incompatible $m" ;; esac ;;
    esac
    seen="$seen$m "
  done
  if [ "$compact" = 1 ]; then
    if [ "$pair" = 0 ]; then echo "SH4_COMPACT requires SH4_PAIR" >&2; return 1; fi
    for m in BTB DIV8 D64K; do
      case "$seen" in *" $m "*|*" $m="*) echo "SH4_COMPACT excludes $m" >&2; return 1 ;; esac
    done
  elif [ "$pair" = 1 ]; then
    required="$required D64K"
    case "$seen" in *" BTB "*|*" DIV8 "*) required="$required BTB DIV8" ;; esac
  else
    required="$required BTB DIV8 D64K"
  fi
  if [ "$pipe" = 0 ]; then
    if [ "$pair" = 1 ]; then echo "SH4_PAIR requires SH4_PIPE" >&2; return 1; fi
    return 0
  fi
  if [ -n "$incompatible" ]; then echo "Unsupported with SH4_PIPE$incompatible" >&2; return 1; fi
  for m in $required; do
    case "$seen" in *" $m "*) ;; *) echo "SH4_PIPE requires $m" >&2; return 1 ;; esac
  done
}

check_macros() {
  check_sh4_profile "$1" || return 1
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
