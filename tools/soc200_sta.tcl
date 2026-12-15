# soc200_sta.tcl : worst paths of a fitted CPU200BU build (run in the project directory: quartus_sta -t soc200_sta.tcl): per clock pair the worst setup and hold slack of the paths that
#   cross between the 100 MHz and the 200 MHz clock (the dc_cpu2x crossing: the x2o_* stages and the reads of the 100 MHz side), and the 30 worst setup paths of the 200 MHz domain.
project_open dreamcast
create_timing_netlist -model slow
read_sdc
update_timing_netlist
set c100 [get_clocks {ic|u_pll|pll_sys|general[0].gpll~PLL_OUTPUT_COUNTER|divclk}]
set c200 [get_clocks {ic|u_pll|pll_sys|general[3].gpll~PLL_OUTPUT_COUNTER|divclk}]
foreach cond [get_available_operating_conditions] {
  set_operating_conditions $cond
  update_timing_netlist
  puts "=== $cond"
  foreach {nm fr to} [list "200->100" $c200 $c100 "100->200" $c100 $c200 "200->200" $c200 $c200 "100->100" $c100 $c100] {
    set s [get_timing_paths -setup -npaths 1 -from_clock $fr -to_clock $to]
    set h [get_timing_paths -hold -npaths 1 -from_clock $fr -to_clock $to]
    set ss "n/a"; set hs "n/a"
    foreach_in_collection p $s { set ss [get_path_info $p -slack] }
    foreach_in_collection p $h { set hs [get_path_info $p -slack] }
    puts "PAIR $nm setup $ss hold $hs"
  }
}
set_operating_conditions [lindex [get_available_operating_conditions] 0]
update_timing_netlist
report_timing -setup -from_clock $c200 -to_clock $c100 -npaths 3 -detail full_path -file x_200_100.txt
report_timing -setup -from_clock $c100 -to_clock $c200 -npaths 3 -detail full_path -file x_100_200.txt
report_timing -hold -from_clock $c200 -to_clock $c100 -npaths 3 -detail full_path -file xh_200_100.txt
report_timing -setup -to_clock $c200 -npaths 60 -nworst 1 -detail summary -file p200.txt
report_timing -setup -to_clock $c100 -npaths 20 -nworst 1 -detail summary -file p100.txt
report_timing -setup -to_clock $c200 -npaths 5 -detail full_path -file f200.txt
