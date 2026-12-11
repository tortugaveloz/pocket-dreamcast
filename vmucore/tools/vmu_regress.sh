#!/bin/bash
# vmu_regress.sh [seeds=20] : every bench of the VMU core, one Verilator run at a time.  The runs with a firmware image need the user's file (testdata-local/vmuzip/ROMs, not in the repository)
# and are skipped without it.
. "$(dirname "$0")/../../tools/env.sh"
V=$(cd "$(dirname "$0")/.." && pwd); seeds=${1:-20}; W=${VMU_SCRATCH:-/tmp/vmu_reg}; mkdir -p $W; fail=0
run() { local n=$1; shift; if "$@" > $W/out.txt 2>&1; then echo "PASS  $n: $(tail -1 $W/out.txt)"; else echo "FAIL  $n"; tail -5 $W/out.txt; fail=1; fi; }
cd $V/sim && make dec core fmt sys game > $W/build.log 2>&1 || { tail $W/build.log; exit 1; }
python3 $V/tools/lc86asm.py $V/tests/selftest.s $W/selftest.bin > /dev/null
python3 $V/tools/lc86asm.py $V/tests/selftest_flash.s $W/selftest_flash.bin --size 0x20000 --fill 0xff > /dev/null
python3 $V/tools/lc86asm.py $V/tests/vmu_test_rom.s $W/test_rom.bin > /dev/null
python3 $V/tools/lc86asm.py $V/tests/vmu_test_game.s $W/test_game.bin --size 0x20000 --fill 0xff > /dev/null
python3 $V/tools/vmu_blank.py $W/blank.bin 2>/dev/null || python3 $V/../tools/vmu_blank.py $W/blank.bin
make -C $V/sim iss_run > /dev/null 2>&1
g++ -O1 -std=c++17 -Wno-unused-result -o $W/iss_selftest $V/sim/iss_selftest.cpp
run "model self-test (hand-written program, model only)" $W/iss_selftest $W/selftest.bin $W/selftest_flash.bin
run "decoder, 256 opcodes against the model's tables" build_dec/Vvmu_dec
run "card formatter against tools/vmu_blank.py" build_fmt/Vvmu_fmt $W/blank.bin
run "RTL = model, self-test program (lockstep, every cycle)" build_core/Vvmu_core selftest $W/selftest.bin $W/selftest_flash.bin
for s in $(seq 1 $seeds); do run "RTL = model, random program seed $s" build_core/Vvmu_core random $s 150000; done | grep -v "^PASS" ; echo "random programs: $seeds seeds, any line above is a failure"
run "whole system: format, counter, keys, buzzer, flash page, run from flash, video" build_sys/Vvmu_sim_top $W/test_rom.bin $W/test_game.bin
python3 $V/tools/check_vmu_pkg.py | tail -1
run "the card formatter installs a .vms as vmu_mkcard.py does (synthetic files and the collection)" bash -c "$V/tools/test_vms_install.sh | tee $W/inst.txt | grep -c PASS; ! grep -q FAIL $W/inst.txt"
run "make_vms_json.py and make_disc_json.py --vmu-game" bash -c "$V/../tools/test_vms_json.sh | tee $W/vj.txt | grep -c PASS; ! grep -q FAIL $W/vj.txt"
R=$V/../testdata-local/vmuzip/ROMs
if [ -f $R/american_v1.05.bin ]; then
  python3 $V/tools/vmu_mkcard.py $W/sample.vmu --game "$V/../testdata-local/VMU Juegos (Jugar-Cargar con Dream Explorer)/Sample.vms" > /dev/null
  G="$V/../testdata-local/VMU Juegos (Jugar-Cargar con Dream Explorer)"
  python3 $V/tools/vmu_mkcard.py $W/tetris.vmu --game "$G/Tetris.vms" > /dev/null; python3 $V/tools/vmu_mkcard.py $W/mine.vmu --game "$G/MineSweeper.vms" > /dev/null
  run "whole system, real firmware, NEW card + Tetris.vms named by a JSON: game installed, boots from flash, flash = vmu_mkcard.py's card" bash -c "build_game/Vvmu_sim_top $R/american_v1.05.bin '$G/Tetris.vms' - 32 $W/tetris.vmu $W/lcd1.txt | tee $W/g1.txt; grep -q 'installed by the core: 1' $W/g1.txt && grep -q 'runs from flash' $W/g1.txt && grep -q 'RESULT ok' $W/g1.txt"
  run "... the LCD equals the model's run of that card" bash -c "$V/sim/iss_run $R/american_v1.05.bin $W/tetris.vmu --seconds 32 \$($V/tools/vmu_boot_script.sh) --dump 32 | grep '^[#.]' | diff - $W/lcd1.txt > /dev/null && echo identical"
  run "whole system, real firmware, EXISTING card (MineSweeper) + Tetris.vms staged: card unchanged, its own game runs" bash -c "build_game/Vvmu_sim_top $R/american_v1.05.bin '$G/Tetris.vms' $W/mine.vmu 32 $W/mine.vmu $W/lcd2.txt | tee $W/g2.txt; grep -q 'installed by the core: 0' $W/g2.txt && grep -q 'runs from flash' $W/g2.txt && grep -q 'RESULT ok' $W/g2.txt"
  # the startup beep setting (Startup beep, interact.json id 4): off (default) = no non-zero audio sample in the firmware's beep window, on = the beep; both firmwares
  for b in american_v1.05 japanese_v1.04; do
    run "startup beep Off: silent during the firmware's beep ($b)" bash -c "BEEP=0 BEEP_WIN=3 build_game/Vvmu_sim_top $R/$b.bin - $W/mine.vmu 5 - - | tee $W/b0.txt; grep -q '0 non-zero (first at -1.000 s)' $W/b0.txt"
    run "startup beep On: the beep is heard, as before ($b)" bash -c "BEEP=1 BEEP_WIN=3 build_game/Vvmu_sim_top $R/$b.bin - $W/mine.vmu 5 - - | tee $W/b1.txt; n=\$(sed -n 's/.*samples, \([0-9]*\) non-zero (first.*/\1/p' $W/b1.txt); [ \"\$n\" -gt 3000 ]"
  done
  # Load Game: the slots loaded again while the core runs (slots_done falls and rises): the second game starts as at power-on
  python3 $V/../tools/vmu_blank.py $W/blank.bin > /dev/null
  python3 -c "b=open('$W/blank.bin','rb').read(); open('$W/blank_ff.bin','wb').write(b'\\xff'*(241*512)+b[241*512:])"
  run "reload: Tetris (new card) -> MineSweeper's card: its flash, its game running, the LCD equal to a fresh start of it" bash -c "build_game/Vvmu_sim_top $R/american_v1.05.bin - $W/mine.vmu 32 $W/mine.vmu $W/lcd_f.txt > /dev/null; RELOAD_AT=30 GAME2_VMS=- GAME2_CARD=$W/mine.vmu build_game/Vvmu_sim_top $R/american_v1.05.bin '$G/Tetris.vms' - 62 $W/mine.vmu $W/lcd_r.txt | tee $W/rl.txt; grep -q 'RESULT ok' $W/rl.txt && diff -q $W/lcd_f.txt $W/lcd_r.txt"
  run "reload: Tetris installed on a new card -> a new card with no game: nothing of the first game's staging is installed" bash -c "RELOAD_AT=30 GAME2_VMS=- GAME2_CARD=- build_game/Vvmu_sim_top $R/american_v1.05.bin '$G/Tetris.vms' - 62 $W/blank_ff.bin - | tee $W/rl2.txt; grep -q 'RESULT ok' $W/rl2.txt && grep -q 'installed by the core: 0' $W/rl2.txt"
  for b in american_v1.05 japanese_v1.04; do
    run "RTL = model with the real firmware $b and the clock preset (no date wizard: main menu at once, clock running)" bash -c "build_core/Vvmu_core bios $R/$b.bin $W/sample.vmu 20 --rtc 20261211 00143025 --press 11:40:0.2 --press 13:40:0.2 | tee $W/rtc.txt; $V/sim/iss_run $R/$b.bin $W/sample.vmu --seconds 20 --rtc 20261211 00143025 --clockram | tee $W/rtc2.txt; grep -q 'pc 0319' $W/rtc.txt && grep -q 'DateSet ff' $W/rtc2.txt && grep -q 'bin year 2026 month 12 day 11 14:30' $W/rtc2.txt"
    run "RTL = model with the real firmware $b (clock wizard, menu, a game from flash)" build_core/Vvmu_core bios $R/$b.bin $W/sample.vmu 32 $($V/tools/vmu_boot_script.sh); done
fi
exit $fail
