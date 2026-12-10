#!/bin/bash
# mutate.sh : deliberate bugs in dc_g1's CD-DA and in aica_cdmix; the bench has to notice each one (docs/cdda.md). One build at a time.
T=$(cd "$(dirname "$0")/../.." && pwd); . $T/tools/env.sh
W=${SCRATCH:-/tmp/pocket-dreamcast}/cdda_mut_$(echo $T | md5sum | cut -c1-8); rm -rf $W; mkdir -p $W
G=rtl/soc/dc_g1.sv; X=rtl/aica/aica_cdmix.sv
# name @@ file @@ old text @@ new text @@ test  (plain text)
MUT=(
"end_early@@$G@@fad[19:0] == a_end@@fad[19:0] + 20'd1 == a_end@@once"
"no_chunk_wait@@$G@@!(a_bnd && a_pend)@@1'b1@@slow"
"pan_side@@$X@@pn[4] == t[0]@@pn[4] != t[0]@@levels"
"no_clamp@@$X@@shs[4] ? 4'd15 : shs[3:0]@@shs[3:0]@@levels"
"no_mute@@$X@@lv == 4'd0 || att == 4'd15@@lv == 4'd0@@levels"
"mixer_sides@@$X@@al <= ar; ar <= al + (mt ? 17'sd0 : 17'(v));@@al <= al + (mt ? 17'sd0 : 17'(v)); ar <= ar;@@levels"
"read_keeps_audio@@$G@@a_st <= 2'd0; a_rs <= 1'b0; a_chk <= 1'b0; if (secnum@@a_rs <= 1'b0; a_chk <= 1'b0; if (secnum@@read"
"pause_keeps_playing@@$G@@if (a_st == 2'd1) a_st <= 2'd2;@@;@@pause"
"rep15_decrements@@$G@@if (a_rep != 4'd15) a_rep@@a_rep@@forever"
"wrong_half@@$G@@cd_odd <= a_odd;@@cd_odd <= !a_odd;@@once"
"sector_len@@$G@@sbeat == 9'd293@@sbeat == 9'd292@@once"
"no_win_inval_play@@$G@@a_chk <= 1'b0; win_n <= '0; secnum[3:0] <= 4'd3;@@a_chk <= 1'b0; secnum[3:0] <= 4'd3;@@read"
"status_nib@@$G@@a_rs <= 1'b1; a_first <= 1'b1; a_chk <= 1'b0; win_n <= '0; secnum[3:0] <= 4'd3;@@a_rs <= 1'b1; a_first <= 1'b1; a_chk <= 1'b0; win_n <= '0; secnum[3:0] <= 4'd2;@@once"
"scd_code@@$G@@8'h13 : 8'h15@@8'h14 : 8'h15@@once"
"seek_no_refetch@@$G@@if (a_st == 2'd1 || a_st == 2'd2) begin a_rs <= 1'b1; a_first <= 1'b1;@@if (a_st == 2'd1 || a_st == 2'd2) begin a_first <= 1'b1;@@pause"
"seek_no_first@@$G@@if (a_st == 2'd1 || a_st == 2'd2) begin a_rs <= 1'b1; a_first <= 1'b1;@@if (a_st == 2'd1 || a_st == 2'd2) begin a_rs <= 1'b1;@@pause"
"no_first_wait@@$G@@a_first <= 1'b1; a_chk <= 1'b0; win_n@@a_first <= 1'b0; a_chk <= 1'b0; win_n@@slow"
"stat_rep@@$G@@4'd1: stb = {dtype[7:4], a_rep};@@4'd1: stb = {dtype[7:4], 4'd0};@@forever"
"no_read_hold@@$G@@(o_30 && a_hold)@@(o_30 && 1'b0)@@readslow"
"no_port_guard@@$G@@G_FILL: if (!a_busy) begin@@G_FILL: if (1'b1) begin@@tocstress"
"no_end_state@@$G@@if (a_rep == 4'd0) begin a_st <= 2'd3; secnum[3:0] <= 4'd1; end@@if (a_rep == 4'd0) begin a_st <= 2'd3; end@@once"
)
rc=0
for mu in "${MUT[@]}"; do
  name=${mu%%@@*}; [ -n "$*" ] && case " $* " in *" $name "*) ;; *) continue;; esac; r=${mu#*@@}; file=${r%%@@*}; r=${r#*@@}; old=${r%%@@*}; r=${r#*@@}; new=${r%%@@*}; test=${r#*@@}
  d=$W/$name; mkdir -p $d/sim/cdda $d/rtl/soc $d/rtl/aica $d/tools; cp $T/sim/cdda/{cd_top.sv,tb_cdda.cpp,run.sh} $d/sim/cdda/; cp $T/rtl/soc/dc_g1.sv $d/rtl/soc/; cp $T/rtl/aica/aica_cdmix.sv $d/rtl/aica/; cp $T/tools/env.sh $d/tools/
  python3 - "$d/$file" "$old" "$new" <<'PY'
import sys
f,o,n=sys.argv[1:4]; t=open(f).read()
if o not in t: print("pattern not found:", o); sys.exit(0)
open(f,'w').write(t.replace(o,n,1))
PY
  if cmp -s $d/$file $T/$file; then echo "$name: the mutation did not change the file"; rc=1; continue; fi
  out=$(cd $d/sim/cdda && timeout 900 ./run.sh 1 $test 2>&1 | tail -3)
  if echo "$out" | grep -q "PASS (0"; then echo "$name: NOT CAUGHT ($test)"; rc=1; else echo "$name: caught ($test)"; fi
done
exit $rc
