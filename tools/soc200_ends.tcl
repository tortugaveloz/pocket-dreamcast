# soc200_ends.tcl : run in a finished whole-SoC fit's project directory (quartus_sta -t): for the slow 85 C and slow 0 C models the worst setup path of 400 endpoints (summary) and
#   the 5 worst full paths of each of the 100 MHz and 200 MHz domains; per clock pair the worst setup / hold (like soc200_sta.tcl). Files ends_<model>.txt, full_<model>.txt, pairs.txt.
project_open dreamcast
set c100 {ic|u_pll|pll_sys|general[0].gpll~PLL_OUTPUT_COUNTER|divclk}
set c200 {ic|u_pll|pll_sys|general[3].gpll~PLL_OUTPUT_COUNTER|divclk}
set pf [open pairs.txt w]
foreach {m t nm} {slow 85 slow85 slow 0 slow0} {
  create_timing_netlist -model $m
  read_sdc
  set_operating_conditions -model $m -temp $t -voltage 1100
  update_timing_netlist
  report_timing -setup -npaths 400 -nworst 1 -detail summary -file ends_$nm.txt
  report_timing -setup -to_clock $c200 -npaths 5 -nworst 1 -detail full_path -file full200_$nm.txt
  report_timing -setup -to_clock $c100 -npaths 3 -nworst 1 -detail full_path -file full100_$nm.txt
  foreach {pn fr to} [list "200->200" $c200 $c200 "200->100" $c200 $c100 "100->200" $c100 $c200 "100->100" $c100 $c100] {
    set s "n/a"; set h "n/a"
    foreach_in_collection p [get_timing_paths -setup -npaths 1 -from_clock $fr -to_clock $to] { set s [get_path_info $p -slack] }
    foreach_in_collection p [get_timing_paths -hold -npaths 1 -from_clock $fr -to_clock $to] { set h [get_path_info $p -slack] }
    puts $pf "$nm $pn setup $s hold $h"
  }
  delete_timing_netlist
}
close $pf
