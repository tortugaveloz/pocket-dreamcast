# The core's settings words (interact.json ids 225 Stick and 226 D-pad)

The Pocket writes a setting to the core as a word of the bridge at 0x10000100 (Stick) and 0x10000104 (D-pad), once at start and when the user changes it. With `bridge_endian_little`
set (core_top, needed for the data slots) the framework swaps the bytes of each word: **a value 1 arrives as 0x01000000**. The core used to read bits [1:0], which are always 0 in that
case, so the settings never took effect (always mode 0 for both: the Stick from the D-pad keys, the D-pad "none") whatever the menu and the declared default said.
`rtl/soc/dc_wordval.sv` takes the value from bits [25:24] (the swapped word) and, when those are 0, from [1:0] (a word without the swap); 0 is 0 either way
(`sim/wordval/tb_wordval.sv`: 0x00000000 -> 0, 0x00000001 / 0x01000000 -> 1, 0x00000002 / 0x02000000 -> 2, 0x00000003 / 0x03000000 -> 3, PASS).

What the values mean (rtl/soc/dc_padmap.sv): Stick: 0 the D-pad keys (full deflection), 1 the left stick, 2 the right stick, 3 none (at rest). D-pad: 0 none, 1 the D-pad keys,
2 the left stick, 3 the right stick (past 64 of 127 from the centre). The defaults of interact.json are Stick 1 (L stick) and D-pad 1 (D-pad): with the fix they apply at start
(the Pocket's own controls have no stick, so a pad without analog gives the D-pad keys as the stick as well). **Behaviour change:** before the fix the core ran with Stick 0 and D-pad 0; the
D-pad in games that read the digital D-pad (Marvel vs. Capcom, Bangai-O) and the stick in the analog ones must be checked on the Pocket.
