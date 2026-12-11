#!/bin/bash
# vmu_boot_script.sh : the key presses that take the real VMU firmware (user's file) from a cold start through the "set the clock" wizard (year, month, day, hour, minute: A each;
# then Yes with Right and A) to the main menu, MODE to the game icon, A to start the game: prints the iss_run options.  Times are seconds of VMU time.
args=""
for i in 0 1 2 3 4; do args="$args --press $((6+i*2)):10:0.15"; done
args="$args --press 16:08:0.15 --press 18:10:0.15 --press 22:40:0.15 --press 24:10:0.15"
echo "$args"
