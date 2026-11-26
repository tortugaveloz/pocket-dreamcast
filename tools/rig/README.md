# Test rig scripts kept here so they are not lost

The rig itself lives outside the repository (`~/projects/pocket-rig`: `pocketlib.py`, `pocket-to-pc`, `pocket-run`, `dc-run`, the
reference captures in `refs/`). `dc-start` is the one that takes a Pocket (off, at the main menu, or running something) to the
Dreamcast core running, with the Pi's controller daemon restarted first (after a Pocket power cycle the old handshake is dead and
every `procon` call blocks), the frames and the HDMI audio recorded. Copy it next to `pocketlib.py` to use it.

    ./dc-start --alert --frames 14 --audio 130 --out /tmp/ds1

Facts learnt on the way: the Console list does not wrap (Up x30 reaches 32X, Dreamcast is index 9); `procon tap <btn> 0.3` holds the button
for the game to see it; the capture card's audio (`hw:2,0`) needs sudo; the N64 core gives RMS 2500-4000 there, so silence from the
Dreamcast core is real.
