#!/usr/bin/env python3
"""dc-run : the card (mounted or not) back to the Pocket, power on, openFPGA -> Console -> Dreamcast -> Run (the list opens on the
entry used last: this core after the first run). Prints the frames' paths: /tmp/dc_run_N.jpg every 10 s for a minute."""
import os, subprocess, sys, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pocketlib as P
P.lock()
if P.is_mounted():
    subprocess.run(["sudo", "-n", "umount", P.MOUNT]); P.log("unmounted")
P.sdwire("target")
im = P.grab()
if P.is_off(im) or not P.is_main_menu(im):
    P.log("power on"); P.pad("tap home")
P.wait_for(P.is_main_menu, 90, "the main menu")
time.sleep(2)
c = P.cursor(P.grab())
P.pad(*((["tap down"] * (2 - c) if c < 2 else ["tap up"] * (c - 2)) + ["tap a"]))
def cats(f): return P.bg(f) == "light" and P.cursor(f) is not None
P.wait_for(cats, 400, "openFPGA's categories (they take ~200 s)")
time.sleep(2)
c = P.cursor(P.grab())
P.pad(*((["tap down"] * (5 - c) if c < 5 else ["tap up"] * (c - 5)) + ["tap a"]))     # Console is row 5 (pocket-run's CONSOLE_ROW)
time.sleep(8); P.settle(); P.grab().save("/tmp/dc_console.jpg")

# the Console list opens on the entry used last: look for Dreamcast (a few rows above or below) and run it
def dc_highlighted(f):
    return P.diff(f, P.ref("dc_list.jpg"), (600, 0, 1560, 140)) < 8 if os.path.exists(os.path.join(P.REFS, "dc_list.jpg")) else None
P.log("at the Console list: /tmp/dc_console.jpg")
