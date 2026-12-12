# Sonic Adventure 2 (Europe): the road of City Escape had no texture (2026-12-12, branch `sa2-ground`)

Report: on the snowboard of City Escape's opening section the ground does not have its textures (asphalt, tram rails, painted lines): large flat grey areas with
square blocks of colour, the yellow lines without grain. **Cause found: the mip level of big triangles.** The tile accelerator gives each triangle one constant `K`
(the texel step at the triangle's *vertex 0*, scaled by that vertex's 1/w) and the TSP front end takes the level of a pixel as `K + 2 log2 w`. That is exact at the vertex
and only there: the real step is `w^2` times a function that is linear in the picture's x and y. The road is a handful of huge triangles, each with a corner a metre
from the camera and far outside the picture (x = -29,000 .. 14,000, y = 2,300, 1/w = 1) and the visible part, a sliver towards the horizon, at w = 10 .. 80:
the level came out **3 to 10 levels too coarse** (the lowest mip levels of a 256 x 256 texture are 4 x 4, 2 x 2 and 1 x 1 texels: flat colour, blocks). Flycast, with the
exact per-pixel step (OpenGL's), draws level 0 (the texture magnified) there. The texture formats, the mip offsets, the VQ decoding, the 8 MiB limit and `TA_SPILL` are all
fine; the half-size drawing of the 240p build is not the cause (full-size and half-size pictures are equally wrong).

## Evidence

Images in `~/night-captures/sa2-ground/` (not in the repository):

* `1-flycast-vs-before-vs-after-full.png`: Flycast's 640 x 480 picture, ours before and ours after (VGA480 bench; the three are not the same instant: Flycast's frame is
  a few frames away, the run is not deterministic), `2-after-240p-vs-flycast.png` the release build's 320 x 240 after the fix (each pixel twice) against Flycast,
  `before-240p-x2.png`, `after-240p-x2.png`, `before-full-size.png`, `after-full-size.png`, `ref-flycast-snowboard.png`.
* `3-city-escape-rails-before-after-240p.png`: the picture of `~/dc-capture/sa2/c31.pic1` (the tram-rail street), 240p build, before and after: flat blocks against asphalt, rails and
  grating.

How it was captured: Flycast (patched interpreter of `tools/flycast_snap.patch`, EU BIOS and flash of the user's zips) played to City Escape with the keyboard (title, memory card,
New file, 1P PLAY, HERO), `GP_DUMP_T` snapshots every 5 s of console time, snap54 (guest 510 s, the snowboard on the street with the two yellow lines); `tools/snap_stub.py` and `sim/soc`
`make snap` (`tb_snap +cap=`, 14 M clocks to the first picture) made `pic1.{ta,regs,vram}`, and `sim/soc` `make frame` rendered it with the release parameters
(`-GISP_L=1 -GMODVOL=0 -GYUV=2 +define+TA_SPILL`; `+define+VGA480` for the full-size picture). The attract mode's demo (guest 85 s) draws other triangles for the same street (vertex
0 inside the picture) and its picture is correct before the fix; that is why it was missed.

The ground triangles of `snap54` (`tools/ta_hit.py cap/g54.pic1 320 440`): TSP word `200c24ed`, texture word `c8050800` = RGB565, VQ, mipmapped, 256 x 256, U/V wrap, bilinear
(filter 1), flip V, shading instruction 3, "ignore texture alpha"; vertices (x, y, 1/w, u, v): (-29,260, 2,321, 1, 2.0, -13.90), (14,120, 2,149, 1, 0.541, -13.89), (69.5, 272.9, 0.0084, 2.0, -14.94).
Level at the pixels of the column x = 320 (exact = log2 of the largest of the four texel steps, from the perspective-correct interpolation; `K0` = this design before, `min` = after):

| y | w | exact | before (vertex 0) | after (smallest of 3) |
|---|---|---|---|---|
| 440 | 10.6 | -2.96 | +3.87 | -3.03 |
| 400 | 13.5 | -2.26 | +4.57 | -2.33 |
| 350 | 20.6 | -1.04 | +5.80 | -1.10 |
| 300 | 43.9 | +1.12 | +7.97 | +1.08 |
| 280 | 79.8 | +2.82 | +9.70 | +2.80 |

(Levels below 0 are clamped to level 0, the largest; levels above 8 to the 1 x 1 texel.) `tools/ta_lodstat.py <capture>` does this for every textured, mipmapped triangle of a
picture (6 x 6 sample points in the visible part of each) and prints the share of the visible area by (model level - exact level); `MODE=v0` is the tree before, `MODE=vmin` after:

| picture | area off by 1 level or more, before | after |
|---|---|---|
| `snap54` (street, snowboard) | 37.5 % (17 % at +6) | 19.3 % (all on the fine side: -1, -2) |
| `c31` (tram rails) | 35.7 % (29 % at +5, +6) | 9.5 % (fine side) |
| `snap53` (the start of the level) | 48.1 % | 15.9 % (fine side) |
| demo frame of the attract mode | 11.0 % | 7.2 % |
| JSR `cap13` | 6.7 % | 0.2 % |

## The fix

`gpu_ta.sv` / `tools/gen_ta_ucode.py` (the microprogram of a triangle) / `sim/gpu/ta_model.h`: the level constant is computed at **all three vertices** and the **smallest** is kept.
The derivative of (u, v) at vertex i is `sum_k S_k' (U_k - U_i)` with `S_k'` the gradient of `S_k = lambda_k W_k` (the record's A, B of vertices 1 and 2): at vertex 0 that is the existing
`A1 dU1 + A2 dU2`; at vertex i it is the same less `Q' dU_i`, `Q'` the gradient of 1/w in the scale of A and B (the TA already has it for the depth plane: `NX * RR`, one more operation with
the fixed-point shift 48 instead of 41; also `NY * RR`). The accumulator gets that by one extra operation for vertex 1 (`- QX (U1 - U0)`) and one for vertex 2 (`+ QX (U1 - U2)`): the
microprogram's level part grows from 8 to 16 operations plus the two for QX, QY (194 -> 214 micro-operations in the ROM, 64 bits). `lm0 .. lm2` are the running maxima of the four logs
(the `lane` of the LOG operation says which vertex), `kbase0 .. 2` the three vertices' `16 (sp + e_i - 135) + m_i + 3` (the exponents and mantissas of the three 1/w, captured with the
block exponent; vertices 1 and 2 are the roles after the determinant's exchange: `sw`), `ks0 .. 2` the sums (KFIN) and `kreg` the smallest, a clock later (`kf8`), over the vertices with
1/w > 0 (a sprite's second triangle, whose fourth corner has no depth of its own, keeps vertex 0's). The record, the TSP front end and the registers are unchanged.

Why the smallest: the step is `w^2 L(x, y)` with `L` linear in the picture's x and y, so a constant from a vertex is exact only near that vertex; where `L` keeps its sign over the triangle its
value anywhere inside lies between the vertices' values, and the smallest is the closest from below to the visible part when the far vertices are off the picture (a triangle that reaches the horizon);
the others tried (`ta_lodstat.py`: the largest, the median, the mean, the centroid's, the vertex nearest the visible part's centre) are worse or no better, and the visible part's centre (`vis`: 4.8 %)
needs a second division in the TA. The error that is left is on the fine side (a sharper texture than the exact level, up to 2 levels in a few polygons), never a blur.

## Checks (all in simulation)

* `sim/gpu` `make ta tan tasp`: `tb_ta` seeds 1-6 and 11-14, **PASS** in the three builds (the model `ta_model.h` has the same three constants); mutations that make it FAIL (4 of 4): the smallest of two
  vertices only, vertices 1 and 2 not exchanged with `sw`, the lane of vertex 2's log into vertex 1's register, the sprite's second triangle not keeping vertex 0's. The first version failed on the
  sprites' second triangle (stale exponents of the first), which is how that rule was found.
* `make gputn`: `tb_gpu +ta=1 +walker=1` seeds 1-8 PASS, `+ta=1` seeds 1-3 PASS.
* Captured pictures on the frame bench with the release parameters, before and after (pixels of 76,800 that differ, render clocks, TA clocks of the bench):

| capture | pixels differing | render | TA |
|---|---|---|---|
| ChuChu `cap93.pic1` | 0 | 3,839,685 -> 3,841,527 | 933,720 -> 980,428 |
| ChuChu `chu3_cap13.pic1` | 0 | 5,403,873 -> 5,403,437 | 1,169,612 -> 1,227,756 |
| JSR `cap13.pic1` | 1,539 (2 %) | 5,519,141 -> 5,527,079 | 1,291,148 -> 1,321,070 |
| SA2 `snap54` | 31,335 | 2,441,115 -> 2,516,357 | 1,251,725 -> 1,298,345 |
| SA2 `c31` | 33,861 | 3,016,491 -> 3,103,993 | 1,310,567 -> 1,363,445 |

  The JSR pixels are the large triangles whose level was too coarse too (`ta_lodstat.py`: 6.7 % of its area, 0.2 % after). The render grows 3 % in the street pictures (finer levels read more texels:
  the cost of the right level; the road at level 0 against a 1 x 1 texel), the TA's clocks 2-5 % (the 8 extra operations of a textured triangle).
* Cost, synthesis only (`tools/area_map.sh`, the build as released, no fit; tree of `origin/main` against this one): **ALMs needed (estimate) 18,533 -> 18,643 (+110)**, ALUTs 27,378 -> 27,581 (+203),
  registers 23,358 -> 23,484 (+126), DSP 59 -> 59, block memory bits unchanged; all of it in `gpu_ta` (own ALUTs 2,805 -> 3,039, registers 1,758 -> 1,884; `tsp_front`, `dc_g1` and the others move by
  1 to 9 ALUTs, which is synthesis noise: they have no change). The design is at 98 %: a fit with this change needs new seeds, and the timing of the new paths (the three sums and the smallest of them
  are registered in two steps for that reason; the TA's other paths are untouched) is not known before a fit.
* Not run: `tools/regress.sh` (the CPU is untouched), any Quartus fit.

## If the area has to be less

The three-vertex constants cost 110 ALMs because the three running maxima, the three bases and the sums are parallel. A serial version (one `lm`, one base, a running minimum; the level
operations done once a vertex: 3 passes of 2, 3, 3 operations a component instead of 16 in all) would cost about a third of that (an estimate, not built) and 16 more microprogram slots on a textured triangle
(about 5 % more TA clocks). Exact per-pixel levels (the derivative `w (T - du Q')` at each pixel) need the record to carry six more constants and 4 DSP blocks and 5 more stages in `tsp_front`: not
proposed. An optional second change, not made: the 240p build halves the vertices' x and y, so every level is one higher than the full-size picture's (the Pocket takes every other pixel of a 640 x 480
picture); subtracting 16 from `K` when `rs_x` and `rs_y` would give the full-size level (sharper, as the original's 480-line output taken by half), but that is a look choice, not this bug.

## Timing of the level constant (fit-next-c2)

The first version chose the smallest of the three constants in one clock after KFIN: the vertex-valid tests, two 14-bit compares in a row and the clamp to 12 bits (`gpu_ta` `e1r` -> `kreg`,
12.0 ns of data delay, -2.3 .. -3.8 ns in every fit of that version). Now KFIN clamps each vertex's constant to 12 bits and gives an unusable vertex 2047 (the clamp keeps the order, so the
smallest of the clamped is the clamp of the smallest), the valid flags are registers (`kvr0..2`, set from the same registers as `kbase`), the three compares of the registered constants are one
clock (`kl10`, `kl20`, `kl21`) and the choice the next (`kreg`). `kreg` is now valid one clock later; the record's beat 8, its only reader, is far enough behind (`tb_ta` passes with an extra stage too).
The values of K are the same: `ta_model.h` is unchanged and `tb_ta` (seeds 1-6, 11-14, ready / valid 70/80, 100/100, 100/30, 30/100, in the three builds) passes; a change of the choice (vertex 1 left out)
makes it fail.
