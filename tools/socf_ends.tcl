# socf_ends.tcl : run in a finished tools/socf_fit.sh project (quartus_sta -t): per model (slow 85 C / slow 0 C) the 400 worst endpoints, the 5 worst full paths of clk2, per clock pair setup / hold.
project_open p
set pf [open pairs.txt w]
foreach {m t nm} {slow 85 slow85 slow 0 slow0} {
  create_timing_netlist -model $m
  read_sdc
  set_operating_conditions -model $m -temp $t -voltage 1100
  update_timing_netlist
  report_timing -setup -npaths 400 -nworst 1 -detail summary -file ends_$nm.txt
  report_timing -setup -to_clock clk2 -npaths 5 -nworst 1 -detail full_path -file full_$nm.txt
  if {$nm == "slow0"} { report_timing -setup -to_clock clk2 -npaths 150 -nworst 1 -detail full_path -file full150_$nm.txt }
  foreach {pn fr to} {"200->200" clk2 clk2 "200->100" clk2 clk "100->200" clk clk2 "100->100" clk clk} {
    set s "n/a"; set h "n/a"
    foreach_in_collection p [get_timing_paths -setup -npaths 1 -from_clock $fr -to_clock $to] { set s [get_path_info $p -slack] }
    foreach_in_collection p [get_timing_paths -hold -npaths 1 -from_clock $fr -to_clock $to] { set h [get_path_info $p -slack] }
    puts $pf "$nm $pn setup $s hold $h"
  }
  delete_timing_netlist
}
close $pf
