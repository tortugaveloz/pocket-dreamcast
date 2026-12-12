# The GPU: PowerVR2 (CLX2, inside Holly) on the Pocket

Design document for the Dreamcast's graphics processor on the Analogue Pocket's Cyclone V (5CEBA4F23C8: 18,480 ALMs, 66 DSP
blocks, about 308 M10K). Decisions taken by the user: **the GPU runs at 100 MHz, its original clock, on the single 100 MHz
system clock** shared with the SH-4; a complete, working version is the goal, **with area a first-class goal** (round 2:
"optimiza la GPU"), and the GPU is to be fitted together with the CPU (`gpu_top`, section 11). Measured area per block: [gpu-area.md](gpu-area.md). Sources and what was read: section 10.

Everything below is labelled either **measured** (RTL simulated, or a Quartus fit of this repository) or **estimated** (a
reasoned figure that has not been built). Estimates are given with a range.

## 1. Summary

* The architecture is kept: a **tile accelerator** (TA) bins the polygons that the SH-4 sends into per-tile lists in video
  memory; a **renderer** walks the tiles of 32 x 32 pixels, resolves visibility in an on-chip depth buffer (ISP: image
  synthesis processor), then textures and shades only the visible pixels (TSP: texture and shading processor), blends
  translucent layers in an on-chip tile buffer and writes each finished tile to the frame buffer once. This is the right
  shape for the Pocket: **there is no depth-buffer traffic and no read-modify-write of the frame buffer in external memory**,
  which is what a 16-bit SDRAM cannot afford.
* Rates at 100 MHz: the TSP shades **1 pixel a clock** (the original's rate, 100 Mpixel/s with bilinear filtering), the ISP
  tests **L = 4 pixels a clock** (the original: 32). Section 4.4 shows why 4 (or 8) is enough when the CPU is a 100 MHz
  single-issue SH-4.
* The TA writes a **private triangle format** into video memory (the plane equations are set up once per triangle in the
  TA, not once per tile in the ISP). Software never reads the TA's output in practice; the one structure the CPU writes in
  the PowerVR2's own format, the background plane, is read at the start of a render (its colour and blend: 5e.4).
* Kept in the first version: opaque, punch-through and translucent lists, autosort and pre-sort, modifier volumes (cheap
  shadow, two-volume polygons), all texture formats but bump, VQ, twiddled/stride/palette, mipmaps, bilinear filtering,
  perspective-correct Gouraud colour, offset colour, table and vertex fog, all blend modes, the YUV converter.
  **Deferred** (rare in games; each one the user's decision, section 3): bump mapping, trilinear filtering (bilinear on the
  nearest mip level until then), anisotropic filtering, the secondary accumulation buffer, the frame-buffer scaler
  (super-sampling, flicker filter), the 16 x 16 tile mode.
* **Built and measured** (gpu-area.md, round 4): **`gpu_top`** (section 11) = the object-list walker (STARTRENDER, region
  array, object lists; section 5e), the ISP (setup, 4 pixels a clock, depth test,
  autosort, tag sets that now also carry each fragment's 1/w), the **TSP front end** (parameter cache, perspective-correct
  barycentrics, U/V and Gouraud colours, per-pixel mip level, texel addressing, a 4 KB 2-way texel cache with a VQ
  code-book cache and a four-port palette, four texel decoders; sections 5c, 5d), the TSP back end (filter, shading
  instruction, offset, fog, alpha test, blending, colour buffers, packing), registers, tile sequencer, write-back and sync
  generator: **7,255 ALMs, 44 DSP, 120 M10K, closes 100 MHz on both seeds**. Commit `231ec50`, the checkpoint for the
  combined CPU + GPU fit. There is no TA yet: the object lists and records are written by the testbench (or interim ISP
  commands come through the TA port); the tag is the address of the triangle's TSP record.
* **Area (section 8): the complete GPU is estimated at 9,500-11,100 ALMs, 47-51 DSP, 130-138 M10K. With the CPU's current
  5,500-6,500 and the rest of the console, about 21,100-25,700 ALMs against a practical ceiling of about 18,000: it does not
  fit yet** (3,100-7,700 too many); section 8.3 lists where the rest can come from. DSP blocks are tight (54-64 of 66),
  block RAM fits.
* **Bandwidth (section 7):** a typical 640 x 480 scene at 60 frames/s needs about 280 MB/s of video-memory traffic (estimate:
  texture reads are the largest and least certain term). The Pocket can give that only with both PSRAMs in synchronous burst
  mode at 100 MHz (unverified: their speed grade is unknown) or with the frame buffers moved to the SDRAM.

## 2. What the PowerVR2 does

The CLX2 (NEC/VideoLogic, PowerVR Series 2) sits inside Holly, Sega's system ASIC, beside the system bus, the DMA engines,
the interrupt controller, the GD-ROM interface and the Maple bus. It has 8 MiB of 64-bit SDRAM at 100 MHz as video memory
(800 MB/s), shared by textures, frame buffers and the TA's lists.

### 2.1 The TA (tile accelerator)

* **Input**: 32-byte (and 64-byte) parameter blocks written by the CPU to the TA FIFO (`0x1000_0000`), with store queues or
  channel-2 DMA. Parameter types: control (end of list, user tile clip, object list set), global (polygon / modifier-volume /
  sprite headers: the ISP/TSP instruction word, the TSP instruction word, the texture control word, face colours), vertex
  (18 vertex types: packed or float colour, intensity, 16- or 32-bit UV, two-volume variants, sprites, modifier-volume
  triangles).
* **Lists**: five list types sent one after the other per frame: opaque, opaque modifier volume, translucent, translucent
  modifier volume, punch-through. `TA_LIST_INIT` starts a frame; an end-of-list parameter closes the open list and raises its
  interrupt.
* **Output**, in video memory: the **ISP/TSP parameters** (per strip: header words, then per vertex x, y, 1/w as floats, U, V,
  base and offset colour; from `TA_ISP_BASE`), and the **object lists**: for every 32 x 32 tile and list type, a chain of
  object pointer blocks (OPB, 8/16/32 words, from `TA_OL_BASE`, overflow blocks from `TA_NEXT_OPB`) whose entries point to a
  triangle strip (with a mask of which of its up to 6 triangles touch the tile), a triangle array or a quad array.
* It converts colours (float to 8-bit, intensity times face colour), computes each triangle's bounding box in tiles and
  appends the pointer to every tile it touches.

### 2.2 The renderer (ISP and TSP), per tile

`STARTRENDER` walks the **region array** (written by the CPU; per tile: control word with "clear depth", "pre-sort", "skip
write-back" flags, and pointers to the tile's opaque, opaque-MV, translucent, translucent-MV and punch-through lists).

* **ISP** (hidden-surface removal): for each polygon of a list, the plane equations of its edges and of 1/w are evaluated over
  the tile (the CLX2 has a 32-element array: a tile row a clock); each pixel keeps the depth (1/w as float32) and the **tag**
  (a pointer to the parameters) of the front-most opaque polygon. Depth compare modes: never, less, equal, less-or-equal,
  greater, not-equal, greater-or-equal, always (greater 1/w is nearer); depth write can be disabled; culling: none, small
  (area under `FPU_CULL_VAL`), clockwise, counter-clockwise.
* **Opaque** list first; **punch-through** next (alpha-tested: the ISP needs the TSP's texture alpha to decide each pixel,
  then the pixel behaves as opaque); **modifier volumes** (closed triangle meshes: each pixel counts whether it is inside;
  polygons marked "two-volume" then use their second parameter set, or "cheap shadow" scales their colour by
  `FPU_SHAD_SCALE`); **translucent** last, either **auto-sorted** per pixel (back-to-front, one layer per pass over the
  list) or **pre-sorted** (in submission order).
* **TSP** (deferred shading): for every visible pixel (and every translucent layer) it interpolates U/W, V/W, 1/W and the
  colours, divides for perspective, addresses the texture (twiddled = Morton order, stride, VQ = 8-bit index of a 2 x 2 block
  in a 256-entry codebook, 4/8-bit palette in the 1024-entry palette RAM, formats ARGB1555 / RGB565 / ARGB4444 / YUV422 /
  bump), filters (point, bilinear, trilinear, "super-sample"), applies the texture/shading instruction (decal, modulate, decal
  alpha, modulate alpha) and the offset (specular) colour, fog (table fog from a 128-entry table indexed by 1/w, vertex fog,
  per-pixel), colour clamp, alpha test, and blends into the **tile accumulation buffer** (32 x 32 x 32 bits on chip) with
  source/destination factors (zero, one, other colour, inverse, source alpha, inverse, destination alpha, inverse) and an
  optional secondary accumulation buffer.
* **Write-back**: the finished tile is packed (0555 / 565 / 4444 / 1555 / 888 / 0888 / 8888, optional dither), clipped
  (`FB_X_CLIP`, `FB_Y_CLIP`), optionally scaled (horizontal 1/2 for super-sampling, vertical filter) and written to
  `FB_W_SOF1/2` with `FB_W_LINESTRIDE`.

### 2.3 Video (SPG and output)

The sync pulse generator makes VGA (31 kHz), NTSC and PAL (interlaced or not) timings; the frame buffer is read from
`FB_R_SOF1/2` in 0555 / 565 / 888 / 0888 / 8888 (`FB_R_CTRL`), with line doubling, border colour and vertical/horizontal
interrupts (`SPG_VBLANK_INT`, `SPG_HBLANK_INT`).

### 2.4 Other pieces of Holly's graphics side

Palette RAM (1024 x 32 bits), fog table (128 x 16 bits), the YUV converter (`TA_YUV_TEX_*`: YUV420 macroblocks written to
the TA FIFO become YUV422 texture data: FMV), the TA's direct texture path (`0x1100_0000`), the interrupts of render
end, list end, V/H blank.

## 3. What games need, what is deferred

| Feature | Use in games | Decision |
|---|---|---|
| TA with all vertex types, strips, sprites, user clip | every game (Kamui, KallistiOS, Windows CE all go through it) | kept |
| Opaque, translucent lists | every game | kept |
| Punch-through list | common (foliage, fences, text) | **built** (2026-11-10): layers nearest first, the TSP's alpha test answers the ISP (section 5.6) |
| Translucent autosort | the default of the Kamui library and of KallistiOS; most games | kept (measured) |
| Translucent pre-sort | some games | **built** (2026-11-10) on the autosort's layers, in the list's order (section 5.5b); a pre-sorted polygon's depth write is not built |
| Several passes over a tile (region entry bits 30 and 28) | few (multi-pass rendering); KallistiOS writes a leading entry with bit 28 in every frame | **built** (2026-11-10): depth kept, no write-back (section 5.5c); no volumes in a pass that keeps the depth |
| Modifier volumes, cheap shadow | many (character shadows) | **built** (2026-11-10) for the opaque list, intensity mode (section 5.7); not on punch-through or translucent polygons yet |
| Two-volume polygons (second parameter set) | few | not built (the record has no second set; FPU_SHAD_SCALE bit 8 clear means no shadow) |
| Texture formats 1555/565/4444, twiddled, stride, mipmaps | every game | kept |
| VQ textures | very common in Sega's own games | kept (codebook cache) |
| 4/8-bit palette textures | common | kept; bilinear on palette textures at half rate |
| YUV422 textures, YUV converter | FMV (Sofdec) in many games | **built** (the converter 2026-11-10, section 5h; YUV420 input only) |
| Bump map format | very few | **deferred** (texel reads as opaque white until then) |
| Bilinear filter | most games | kept |
| Trilinear filter | some | **deferred**: bilinear on the nearest mip level until then (the original's trilinear is half rate, two passes; a second pass through the same filter, estimate +200-300 ALMs) |
| Anisotropic / super-sample filter | rare | **deferred** (bilinear) |
| Gouraud shading | every game | kept, perspective-correct as on the console (8 colour channels multiplied by w: about +200 ALMs and 2-4 DSP, in the TSP front end's estimate) |
| Offset (specular) colour, colour clamp | common | kept |
| Table fog, vertex fog, per-pixel fog | common | kept |
| Blend modes (8 x 8 factors) | every game | kept |
| Secondary accumulation buffer | rare (multi-pass effects) | **deferred** (4 M10K and its selects, about 100 ALMs) |
| Frame-buffer scaler (horizontal 1/2, flicker filter) | super-sampled games, some PAL/NTSC output paths | **deferred** (the Pocket's own scaler shows the picture; a super-sampled game shows a picture twice as wide until then) |
| 16 x 16 tile mode, region array type 2 variants | rare | **deferred**: read as type 1 |
| Write-back formats and dither | every game | kept |
| Interlaced output, 240p modes | NTSC/PAL games | kept in the SPG (the Pocket weaves with the 'last field' flag, see MIRLO64) |

## 4. Mapping onto the FPGA at 100 MHz

### 4.1 The pipeline

```
 SH-4 store queues / DMA ──> TA FIFO ──> TA ──(records, object lists)──> video memory
                                                                            │
   region array walker ──> object-list fetch ──> ISP (L pixels/clk, depth+tag buffers)
                                                    │ tags of a pass (two sets)
                                                    v
                    TSP (1 pixel/clk): param cache, attribute setup, interpolation, 1/w, texture
                    address, texture cache, texel decode, filter, shade, fog, blend ──> tile colour buffer (x2)
                                                                                          │
                                                                write-back ──> frame buffer ──> SPG / video out
```

The ISP works on pass k+1 while the TSP shades pass k (two tag sets, measured); the TSP works on tile n+1 while the
write-back drains tile n (two colour buffers). The TA builds frame n+1 while the renderer draws frame n, as on the console.

### 4.2 Rates against the original

| | Original (CLX2, 100 MHz) | This design, 100 MHz |
|---|---|---|
| ISP depth test | 32 pixels/clk (3.2 Gpixel/s), a whole tile row whatever the polygon covers | L = 4 pixels/clk over the polygon's box in the tile (measured cycles in 5.5) |
| TSP | 1 pixel/clk bilinear, 100 Mpixel/s; trilinear 1/2 | 1 pixel/clk bilinear (target), slower on texture-cache misses |
| Tile buffer | on chip | on chip (M10K) |
| Frame-buffer write | once per pixel per frame | the same |
| Triangle setup | TA + ISP hardware | TA, sequential: about 40 clocks a triangle (estimate) |
| Video memory | 64-bit SDRAM, 800 MB/s | two 16-bit PSRAMs (and the SDRAM), 250-400 MB/s (section 7) |

The source of polygons is the SH-4. Here it is a single-issue 100 MHz core, 2-3x slower per instruction than the original
(docs/area.md), so the transform-and-lighting loops of a game send fewer vertices per second than on the console; the
renderer does not need the original's triangle rate to keep up with this CPU. It needs the original's **pixel** rate,
because the number of pixels a frame does not shrink with the CPU.

### 4.3 The TA and the private triangle format

The TA does per triangle what the ISP would otherwise do per triangle and per tile: it converts x, y to fixed point (1/16
pixel, 20 bits signed: +-32768 pixels), orders the vertices so that the triangle's edge functions are positive inside,
culls (by orientation and by `FPU_CULL_VAL`), decides the top-left rule (which edges own the pixels exactly on them) and
sets up the depth plane in block fixed point: the exponent of the largest 1/w, vertex 0's depth as a 24.8 fixed-point number
on that exponent, and the change per pixel in x and y (34 bits signed). That needs one division (1/determinant: a table and
one Newton step) and about 10 multiplications a triangle: one time-shared 27 x 27 multiplier at about 40 clocks a triangle
(estimate), which is faster than this SH-4 can send triangles.

Record written per triangle: 40 bytes (ISP part: vertices 6 x 20 bits, bias 3, depth exponent 8, z0 32, slopes 2 x 34, tag
pointer; TSP part: a pointer to the strip's vertex attributes and the polygon's TSP words). The TSP attributes stay per
vertex, as the PowerVR2 stores them (strips share them). The object lists keep the PowerVR2's OPB structure (pointers to
records instead of to strips: a strip's triangles are separate records, so there is no triangle mask).

The ISP's per-tile setup is then only 8 multiplications (the three edges and the depth at the tile's first sample): two
34 x 22 multipliers (6 DSP blocks), a triangle every 4-6 clocks (measured, section 5).

### 4.4 Why four pixels a clock in the ISP

Measured in simulation (`tb_isp`, random triangles of a given size, cycles of the ISP per triangle-tile pair including the
setup, the tile and pass changes):

| triangle (pixels covered in the tile) | L = 2 | L = 4 | L = 8 |
|---|---|---|---|
| 1.3 | 6.8 | 6.2 | 5.9 |
| 4 | 11.0 | 8.3 | 7.0 |
| 13 | 25.7 | 16.3 | 11.6 |
| 42 | 71.9 | 40.5 | 24.7 |
| 129 | 197 | 103 | 57 |
| 257 | 331 | 169 | 88 |

(clocks per pair, first version of the RTL; the version that closes timing differs by under 10 %: `+size=` of
`sim/gpu/tb_isp.cpp`, seed 5, 60 tiles.) A small triangle costs 6-8 clocks whatever L is (the
setup's rate); a large one about 1.3 / (0.65 L) clocks a covered pixel (the triangle covers about half of its box). For a
typical frame (section 7: 13,000 opaque triangle-tile pairs of 20-40 pixels, plus 7,000 translucent pairs re-rasterised for
each autosort layer) the ISP at L = 4 needs about 0.5-0.8 million clocks, a third to a half of a 60 Hz frame (1.67 million
clocks), working in parallel with the TSP, whose 1 pixel a clock needs 0.3 million clocks for the opaque pixels of a 640 x
480 frame plus the translucent layers. L = 4 keeps the ISP below the TSP for a depth complexity up to about 2; L = 8 for up to
about 4. Measured (gpu-area.md): L = 2 is 2,088 ALMs, L = 4 2,985, L = 8 5,031 and 75 MHz in its first version. **L = 4 is
the choice**; L = 2 is the first place to save 900 ALMs if the frame rate allows it.
**2026-11-13: L = 2 is now the default** (`gpu_top`, `isp_tile`, `dc_top`'s `ISP_L`): 880 ALMs less in `dc_top` (docs/soc.md 6.20). The typical frame above then needs about 1.0-1.6 million ISP clocks of the 1.67 million of a 60 Hz frame; heavy scenes (depth complexity above about 1) run the ISP-bound frames at 30 Hz.

### 4.5 The TSP at one pixel a clock

Per pixel: tag -> parameter (a small cache by tag: neighbouring pixels share their polygon), plane evaluation of U/W, V/W,
1/W and 8 colour channels (incremental, the pixels come in tile order), one reciprocal (table + one Newton step, 2 DSP),
U and V (2 DSP), texture address (wrap/clamp/flip, mip level, twiddle = bit interleave, VQ index and codebook, palette),
a four-bank texture cache (the 2 x 2 texels of a bilinear sample from four banks by the parity of u and v: a twiddled 2 x 2
block is one 8-byte word), texel decode, bilinear filter, shading instruction, fog, blending into the tile colour buffer.
As built (round 4, sections 5c, 5d, 5b): the per-pixel 1/w comes from the ISP with the tag, so the TSP evaluates only two
planes (perspective-correct barycentrics) instead of 1/w and 10 attribute planes; the texel cache holds whole 64-bit words
in two true-dual-port copies (four reads a clock for every texture layout) rather than four banks by texel parity. Front
end 3,019 ALMs, 21 DSP, 62 M10K inside `gpu_top`; back end 522 ALMs, 20 DSP, 14 M10K. Its rate depends on the texture
cache: a missing 32-byte line costs the memory's latency (four beats) and about 10 clocks of replay.

## 5. The ISP as built (`rtl/gpu/isp_tile.sv`)

### 5.1 Interface

A command stream (`in_valid/in_ready`, in order): `TILE` (tile column and row, background depth), `PASS` (opaque, a
punch-through layer or a translucent layer; first layer of the tile), `TRI` (one record), `END` (the pass is complete).
At the end of a pass, `done_*` pulses with the set the pass was written to, its kind and, for a layer pass, whether
another layer exists. After a punch-through pass, `cm_valid/cm_pix` name the pixels that passed the alpha test (5.6). The TSP then
reads that set (`tsp_set`, `tsp_addr`: L pixels a read, one clock of latency: tag and hit per pixel) and gives it back with
`tsp_release`. The ISP works on the other set meanwhile; a `PASS` waits for its set to be free.

### 5.2 Per-tile setup

Sequenced on the registers that took the command (P0), one triangle at a time: c0 the three comparisons of x and of y,
c1 the covered pixel range, c2 the clamp to the tile, then five sums of two products, one a clock, on two 21 x 22 multipliers
(2 DSP blocks): the three edges, then the depth plane's low and high halves (dzx, dzy split at bit 17). The values for the
walker (RO: the edge and depth values at the box's first sample) are built in place; P0 keeps the triangle until the walker has taken
them, and the walker's steps (the differences of P0's vertices), depth plane, tag and box are loaded from P0 at that edge (docs/isp-copies.md:
no second copy of them in RO). The next triangle comes into P0 then, so a triangle-tile pair costs at least about 13 clocks (9 when RO
held a copy of everything; the first version's five-stage pipeline: about 5; it cost 280 ALMs, 1,100 registers and 4 DSP
blocks more). The box: (covered pixel columns `(min + 7) >> 4 .. (max - 8) >> 4`, pixel centres at
16 i + 8 sixteenths), clamped to the tile and aligned to L; the edge coefficients (a = y_a - y_b, b = x_b - x_a); the
differences from the box's first sample to the vertices. Then four sums of two products (three edges, depth), one a clock
with the bias (top-left rule) and z0 as a third addend. An edge value is saturated to +-2^30 (beyond that it has one
sign over the whole tile); the depth is kept **modulo 2^35**, here and in the lanes: the depth of a covered pixel is within
[0, 2^32], so modular arithmetic gives it exactly, and the lanes need 35 bits instead of 42. Empty pairs (box outside the
tile) are dropped at c2.

### 5.3 Rasteriser

A walker visits the box's segments of L pixels, one a clock, left to right on even rows of the box and right to left on
odd ones (no row-start values to keep), adding the steps to the edge and depth values. S1 computes per lane the three edge
signs and the depth (`seg + i * step`), clamped to [0, 2^32), and the buffers' read address is taken at its end; S2 counts
the depth's leading zeros while the RAMs read; S3 makes the float (exponent `ze - lz`, 23 bits of mantissa) with the
buffers' words in the RAMs' own output registers, checks their stamps and picks the background depth for stale entries;
S4 compares and writes. A segment whose buffer word is still to be written by one of the three segments ahead of it waits
(only at the start of a triangle that overlaps the previous one's last segments). The depth and candidate buffers are read
through the block RAM's output register since 2026-11-10 (`gpu_sdpram` with `OREG = 1`): the address is taken a stage
earlier and the word arrives in the same stage as before, so nothing else moves; the wait covers three segments instead
of two.

### 5.4 Buffers

One bank per lane, 1024 / L words: depth `{stamp 9, z 31}`, two tag sets `{stamp 9, tag 24}`, and with autosort two
candidate sets `{stamp 9, z 31, tag 24}`. **Clearing costs nothing**: the depth stamp is the tile's number, the tag and
candidate stamps the pass's number on that set; an entry with another stamp reads as cleared (background depth, no tag).
When a stamp counter reaches 511 the buffers concerned are swept once (1024 / L clocks every 511 tiles or passes).

### 5.5 Translucent autosort

Layers are drawn back to front. Key of a fragment: (1/w, tag), increasing. Pass k keeps, per pixel, the smallest key greater
than the key chosen in pass k-1 among the fragments that pass the depth test against the opaque depth (the polygon's own
compare mode). The candidate set of pass k-1 is read as "previous" while the other set is written. A fragment that loses, or
that displaces an earlier candidate, proves that another layer exists: `done_more` says whether pass k+1 is needed, so no
empty pass is run. Equal depths are ordered by tag (the original's order for equal depths is not documented; this is
deterministic).

### 5.5b Pre-sorted translucency (built 2026-11-10)

A tile whose translucent list is pre-sorted (the region entry's bit 29 with six-word entries, ISP_FEED_CFG `0x098` bit 0
with five-word ones) is drawn with the same layer passes, **the key being the tag alone**: pass k keeps, per pixel, the
smallest tag above the one chosen in pass k-1 among the fragments that pass the depth test. A tag is the address of the
triangle's record, and the tile accelerator writes the records in the order the triangles arrive, so the layers come
out in submission order, whatever their depths. The ISP's key compare is in three parts, of which the last is now the
whole tag (19 + 12 bits of depth, 24 of tag): pre-sort takes that part's result alone, one more input of the LUT that
joins the three. Cost: nothing that six fits can show (the mean of six seeds of `dc_top` is 14,664 ALMs before and
after; section 8.1).

* **Not the original's cost**: the CLX2 draws a pre-sorted list in one pass; here it takes one walk of the list per
  layer, as the autosort does (a tile with n fragments on its deepest pixel is walked n times).
* **Not built**: the depth write of a pre-sorted translucent polygon (on the console a pre-sorted polygon that writes
  its depth hides the later ones behind it; here translucent fragments are tested against the opaque depth only, as in
  the autosort). It needs the layer's depth written back between two walks, which the punch-through path does for the
  pixels that pass the alpha test (5.6).
* **Lists not written by the tile accelerator**: a list whose entries are not in the order of their records' addresses
  is drawn in the addresses' order. And an entry that is twice in a tile's translucent list is one layer (layers are
  told apart by depth and tag, or by the tag alone when pre-sorted): its record is drawn once, where the console would
  blend it twice. The tile accelerator enters a triangle in a tile's list once.
* Not confirmed against the console: which of the two bits rules with each region array type.

Tests: `tb_isp` draws one tile in three pre-sorted, with tags in an order that is neither the list's nor the depths';
`tb_gpu`'s walker renders (lists by the testbench and by the TA) set the entry's bit and the register's at random, and
the expected image takes the layers in the list's order. Mutations: 13 (`ps_*` in `tools/gpu_mutations.txt`: the ISP's
key, the walker's two sources of the bit, the register and its wire), all caught.

A hole the new scenes found in the testbench, not in the design: with the tile accelerator's lists, `tb_gpu`'s region
array pointed at the opaque modifier-volume list even when the stream had not sent that list, whose blocks then hold no
end marks but whatever the memory had (one seed in forty walked that as a list and shaded nine pixels as shadow). The
pointer of a list the stream did not send now says empty. **This tile accelerator writes a list's end marks when the
list ends, so a list that is not sent must not be pointed at** (the console's libraries send an empty list for every
list they have enabled, which fits; not confirmed against the console). A second one: the mutation that makes
the walker take a punch-through list with five-word entries (`ow_pt_type1`) was caught only by what the memory happened
to hold where the next entry's control word points when read as an address; that room (below `0x1000`) now holds a list
of one triangle in front of the whole screen, and the mutation is caught by construction.

### 5.5c Several passes over a tile: the region entry's bits 30 and 28 (built 2026-11-10)

A region array may hold several entries for one tile (the console's libraries call it multi-pass rendering): all but
the last with bit 28 (the tile is not written to the frame buffer), all but the first with bit 30 (the depth buffer is
not cleared), so that, for instance, a pass's opaque polygons are drawn over the translucent ones of the pass before.
KallistiOS sets bit 28 alone, in a leading entry of empty lists.

* **Bit 30, depth kept**: the walker's TILE command says so and the ISP does not step its tile stamp (5.4): the depths
  written in the tile before are still valid, and the pixels never written still compare against the background's
  depth. The pass stamps are per pass as always, so the entry's opaque pass knows its own pixels, and the tile
  sequencer offers the TSP those alone, as in a layer pass: no background, and the colour buffer keeps what the passes
  before left wherever the entry draws nothing.
* **Bit 28, no write-back**: the tile's last pass ends without a write-back and without changing colour buffers, so
  the next entry draws into the same one. An entry without bit 30 after it starts over: its opaque pass writes every
  pixel. (KallistiOS's leading entry costs a tile of background pixels and nothing else.)
* Nothing checks that two entries name the same tile: the depths and the colours an entry finds are those the entry
  before left, whatever its tile.

Cost: nothing that six fits can show in the total (the mean of six seeds of `dc_top` is 14,664 ALMs before and 14,663
after, 16,232 and 16,266 registers); in seed 1 the GPU is 27 ALMs larger (the tile sequencer +32, the walker +3, the
TA +1, the ISP -9). `dc_top` closes on five seeds of six (docs/soc.md 6.17).

Limits:

* **Bit 28 means nothing in the last entry**: the render ends with the last tile's write-back.
* **The opaque modifier-volume list of an entry with bit 30 is not walked**: the volumes' buffer shares the tile stamp
  with the depth buffer, so it would start with the shadows of the pass before. Its own stamp is a counter, its wrap
  and its sweep: not spent on a case no game is known to have.
* **Translucent polygons write no depth** (5.5b), so a later pass's opaque polygon behind a translucent one of an
  earlier pass is drawn over it.
* Not confirmed against the console: that the opaque pass of an entry with bit 30 leaves the pixels it does not cover
  alone (the other reading, the background drawn again, would make the bit useless for its purpose).

Tests: `tb_gpu`'s walker renders of the testbench's own lists set both bits at random (one entry in four each), and
half of the entries after one that is not written back are a second pass over the same tile, depth kept; the expected
image keeps the depth buffer and the colour buffer the way the bits say. The regression's 160 runs pass (80 of them
walker renders with the bits: 810 tiles with the depth kept, 526 not written back). Mutations: 15 (`rf_*` in
`tools/gpu_mutations.txt`: the walker's two bits, the last entry's exception and the volume list, the ISP's stamp, the
sequencer's queue, write-back, buffer change and background), all caught. A sixteenth, the two bits kept in a layer
pass that has more layers, changes nothing (they are read in a tile's opaque pass and in its last one) and is not in
the list.

### 5.6 Punch-through (built 2026-11-10)

The punch-through list is drawn after the opaque list and before the translucent one, in layers, **the nearest first**:
the same machinery as the autosort with the order turned round, plus the alpha test's answer.

* A punch-through pass (`in_pt`) keeps, per pixel, the **largest** key (1/w, tag) below the key chosen in the pass before
  (no limit in the first pass) among the fragments that pass the depth test (the polygon's own compare mode). It writes
  candidates and tags only, like a translucent layer; the two key compares are the autosort's with an equality term
  beside them ("above" is "neither below nor equal": no second comparator).
* The TSP shades the layer's pixels with the alpha test on (`in_at`: written when the alpha, after texture and shading,
  is at least PT_ALPHA_REF, `0x11C`), blending with the polygon's own factors as in the opaque pass. `tsp_shade` reports
  every pixel that leaves its last stage (`ao_valid`, `ao_pix`, `ao_pass`).
* A pixel that **passed** comes back to the ISP as `cm_valid/cm_pix`. It enters the ISP's stage 2 (the rasteriser is idle
  then: the walker waits), reads its candidate, writes the candidate's depth into the depth buffer and withdraws the
  candidate (stamp 0, never valid): the pixel then has no limit and no candidate in the tile's later punch-through
  passes, and the layers behind it fail the depth test in the translucent passes. A pixel that **failed** keeps its
  candidate, which is the next pass's limit: the next pass finds the layer behind it.
* Another pass is walked when the ISP reported another layer (`done_more`) **and** a pixel failed (`gpu_top`'s
  `pt_fail`); without the second condition the result would be the same, with a pass that finds no candidate.
* The sequencer starts a punch-through pass on an empty TSP (the alpha test applies to that pass's pixels alone) and
  ends it on one; then it tells the walker (`pt_done`, `pt_more`). The ISP holds a command back while an answer is in
  its stages, so the next pass sees every answer.

Cost in time: a layer is one walk of the tile's punch-through list and up to 1,024 pixels through the TSP, as for a
translucent layer, plus the TSP's latency (about 30 clocks) before the next pass can start.

**Different from the original, deliberately:** a punch-through polygon's depth-write disable is ignored (a pixel that
passes always writes its depth: the layer scheme needs it); equal depths are ordered by tag, the larger tag first (as for
the autosort, the original's order is not documented). **Not the original's cost:** the CLX2 resolves punch-through in
passes of its own; how many it needs for a scene is not published, so the pace of punch-through-heavy scenes against
the console is unknown.

Tests: `tb_isp` drives punch-through passes with a hash of (tag, pixel) as the alpha test and sends the answers back
with random gaps (100 seeds x 60 tiles, up to 5 passes a tile); `tb_gpu +walker=1` (type-2 region arrays) and `+ta=1`
(the tile accelerator's list 4) render punch-through polygons end to end against the model: 100 seeds each, 1,574
punch-through passes, 315,040 pixels shaded, 71,473 failed the alpha test, 5,423 pixels written in a second or later
pass. 28 mutations (`tools/gpu_mutations.txt`), all caught. One of them, `gt_pt_drain_ao` (the pass ending one clock
early, which loses the failure of the pass's very last pixel when no other pixel failed), is caught by no random scene:
it needs the one-pixel passes of the testbench's second render (section 9, "Two renders in a row").

### 5.6b Not yet built in the ISP

* The depth write of pre-sorted translucent polygons (5.5b).
* In a tile whose depth is kept (the region entry's bit 30): its modifier volumes, and the depth of the translucent
  polygons of the passes before (5.5c).

### 5.7 Modifier volumes (built 2026-11-10; opaque pass, intensity shadow)

A modifier volume is a closed mesh of triangles sent in a list of its own (list 1, after the opaque list). A pixel of the
opaque pass that lies inside a volume, of a polygon that asked for it, is drawn darker: the "cheap shadow". The chain:

* **The stream** (TA, 5f): a volume's triangles are 64-byte vertex parameters (three corners) after a global parameter
  whose ISP word carries the volume instruction in bits 31:29: 0 for a face, 1 for the last triangle of an inclusion
  volume, 2 of an exclusion volume (the low two bits are used; 3 is taken as an exclusion). A polygon of another list
  takes the shadow when bit 7 of its parameter control word is set: the TA copies it to bit 50 of the TSP record's
  beat 8.
* **The lists**: a face goes into the tiles it lies in, like any triangle. The last triangle goes into **every tile of
  the volume's box** (the box of the volume's triangles that were entered): with its triangle where it lies, and
  as a **void entry** elsewhere, and in all of them when the triangle itself was dropped (no area, outside the clip,
  a limit). A void entry is the object list's word with bit 16 set and the instruction in 18:17 (bits 31:30 = 00, no
  block). So every tile that holds a face of a volume also holds the volume's end, in the stream's order.
* **The walker** (5e): in the opaque pass, when the opaque list ends and the tile's opaque modifier-volume list
  (the region array's second pointer) is not empty, it walks that list in the same pass: triangles are marked `cmd_mv`
  (the record's compare field is the volume instruction), void entries become a TRI with `cmd_void` and the instruction.
  A tile whose opaque list is empty has no pass of volumes (nothing to shade but the background, which takes no shadow).
* **The ISP**: a volume's face is rasterised like any triangle and compared with the pixel's opaque depth, always with
  "greater or equal" (in front of the pixel, or at it); where it passes, the pixel's **parity** bit flips. It writes
  neither depth nor tag. When a volume's last triangle (or void entry) has gone through the pipeline, the parity is folded
  into the pixel's **shadow** bit -- inclusion: `shadow |= parity`; exclusion: `shadow &= ~parity` -- and cleared. Parity
  and shadow are one more buffer (256 words of {tile stamp, 4 parity, 4 shadow}); the fold is a sweep of its 256 words
  (about 260 clocks a volume, and only when one of its faces flipped a pixel), which also copies the shadow bits to a
  buffer per tag set ({pass stamp, 4 shadow}), read by the TSP with the tags (`tsp_shd`). The pass stamp makes the
  shadow of an opaque pass invisible to the punch-through and translucent passes that reuse the set.
* **The registers**: FPU_SHAD_SCALE (`0x074`): bit 8 enables the intensity shadow, bits 7:0 are the scale. With bit 8
  clear no pixel is shaded as shadow (the original then picks the second parameter set of a two-volume polygon:
  not built).
* **The TSP**: `tsp_front` hands the pixel's shadow bit on when the polygon's record asks for it and the pixel is not the
  background's; `tsp_shade` then multiplies the base and the offset colour's R, G and B (not the alphas) by the scale
  before the texture instruction: `c * (scale + scale[7]) >> 8`, so 255 leaves the colour as it is. Six 8 x 9 products
  at stage 2, two to a DSP block (5b).

**Not confirmed against the console** (no public description at this level; the model in `sim/gpu` is this design's
specification):

* the void entry is a private format (the object lists are private anyway, 4.3); what the CLX2's TA does with a
  volume's last triangle that misses a tile is not documented, only that volumes work per tile;
* the shadow flag taken as the control word's bit 7, and the depth rule "in front of or at the pixel";
* the arithmetic of the scale (`scale + scale[7]`, truncation), and that it applies to the offset colour too;
* an exclusion volume clears the shadow of the volumes before it in the list, an inclusion adds to it: the order is the
  stream's.

**Not built**: shadow on punch-through and translucent polygons (the translucent modifier-volume list is not walked, and
no volume pass is made after those lists), two-volume polygons (the second parameter set), volumes over the background
alone.

Tests. `tb_isp +vols=N`: up to N volumes a tile, of up to 8 triangles, void ends, volumes without an end, inclusion and
exclusion, against the model's parity and shadow per pixel. `tb_ta`: volumes in list 1 with triangles dropped at every
stage, the void entries compared with the model's lists word for word. `tb_front` and `tb_tsp`: the flag and the scale
at random. `tb_gpu +walker=1` (the testbench writes the lists, void entries included; in half the tiles without a
volume the empty pointer's address is a list with a volume over the whole tile, which must not be walked) and `+ta=1`
(the TA writes them; the expected image comes from the stream's volumes replayed on every tile, not from the lists, so
a void entry in the wrong tile or a missing one shows): 40 seeds of each, in both builds of the walker mode and with the
interim mode beside them, 160 runs pass. TA mode had 779 volumes (1,864 faces, 402 void entries) in the rendered tiles
and 11,643 pixels shaded as shadow of 32,315 inside a volume, in 16 of the 40 scenes; walker mode 1,792 volumes, 3,958
faces, 580 void entries, 12,556 of 38,450, in 27 scenes. Mutations (`tools/gpu_mutations.txt`): 31 in the ISP (with the
buffers' sweeps) and 57 in the TA, the walker, `gpu_top`, the front end and the back end, all caught. Two things the
first run of them found in the tests, not in the design: `tb_ta` never set the shadow bit, and a walker that followed
an empty modifier-volume pointer read random memory and was seldom noticed (hence the decoy list above).

Time: a volume's face costs what a triangle costs in the ISP (9-17 clocks a tile for small ones) plus its record's read;
a volume that changed a pixel's parity costs about 260 clocks more for the fold. A tile with three such volumes spends
about 800 clocks on the folds, against 1,024 for the opaque pass's pixels through the TSP.

### 5.8 Precision

The model (`sim/gpu/tb_isp.cpp`) is checked against ideal arithmetic: a jittered mesh of triangles sharing edges covers every
pixel exactly once (top-left rule); over 2,000 random triangles the stored 1/w is within 1.2e-7 of the triangle's largest 1/w
of the exact plane through the rounded vertices. A triangle whose 1/w changes by more than twice its largest value per pixel
(a sliver of an almost edge-on plane, under half a pixel thick across the gradient) gets its slope clamped: its few pixels
take a wrong depth (1.2 % of the random triangles of that test, far fewer in real scenes, where such slivers are rare).

## 5c. The TSP front end, texels (`rtl/gpu/tsp_texel.sv`, `rtl/gpu/tsp_tcache.sv`, rounds 3-4)

**Addressing** (`tsp_texel`): the integer texel coordinates of a bilinear quad's top-left texel -> the four texels'
video-memory addresses, a quad a clock, five stages: the inputs registered; wrap, clamp (TSP word bits 16/15) or flip
(18/17) in each direction; the index; the rows' addresses; the byte addresses. Sizes are log2, 1 to 1024 texels (mip
levels below 8 x 8 included). The index is a sum **F(u) + G(v)** of a part that depends on the column only and one that
depends on the row only: twiddled (Morton order, v in the even bits, inside square blocks of the smaller side, the blocks
one after the other along the longer side) the Morton bits of u with the blocks along u, and the Morton bits of v with the
blocks along v, which have no bit in common; row-major u and v times the width or TEXT_CONTROL's stride. The four texels
therefore need two F and two G (no index adders), and the addresses are (base + G(v_j)) + F(u_i): two adds for the rows,
four for the texels (round 4: 757 ALMs, was 1,019 with four full computations). Byte address: 16-bit texels 2 bytes,
8-bit palette 1, 4-bit palette half a byte (low nibble first), VQ the index byte of the 2 x 2 block at base + 2048, the
code word at base + 8 * index + 2 * (the texel's place in the block).

**Decoding** (`tsp_texdec`, one texel a clock, three stages): 1555, 565, 4444 with the bits repeated; YUV422 from the
texel and its pair (the even texel carries U in its low byte, the odd one V; Y in the high byte; R = Y + 1.402 V',
G = Y - 0.344 U' - 0.714 V', B = Y + 1.772 U' in 1/256 steps -- layout and coefficients **unconfirmed**); palette entries
in PAL_RAM_CTRL's format; bump maps opaque white (deferred). The YUV products: parameter `YUV` = 0 in DSP blocks (3 a
decoder), 1 as shifts and adds (bit-exact, the choice in `gpu_top`), 2 none.

**Texel cache** (`tsp_tcache`): four texel addresses a clock in, four ARGB8888 texels a clock out, in order, with the
pixel's other data (payload) alongside. Quads wait in a FIFO in block RAM (64 entries; `in_ready` is a credit: the
producer may push SLACK more after it falls). The lookup pipeline never stops: a quad that cannot complete is squashed with
every younger quad and the FIFO's read pointer goes back to it (replay).

* K1 the main tags (4 KB, **2-way**, 64 sets of 32-byte lines; per set a round-robin bit and two tags); K2 hit or miss, data
  read (two copies of the data in true-dual-port RAM: four reads a clock); K3 the texel's 32-bit pair, its index byte or
  nibble, or the VQ code-book entry's address (base + index, in 8-byte units); K4 the palette (two copies, true dual
  port: four reads a clock; the register port shares the A ports, so a register access in the same clock squashes a
  palette quad) and the code book read; K5 code-book hit or miss and the decoders' inputs (commit); K8 out.
* Two ways because a quad may need two lines of one set (a row-major texture whose rows wrap): with one way one line would
  evict the other forever. **Contract**: a quad's four texels lie in at most two distinct lines of any set; a quad that
  needed three never completes (the fill engine evicts one line for another forever: the render hangs).
* The set of a line is `line[5:0] ^ line[6]` (bit 6 folded into bit 0; the tag is still address bits 22:11). With the
  plain `line[5:0]` (as built until 2026-11-10) a row-major 16-bit texture 1024 texels wide (rows of 2048 bytes: the size
  of a way) whose base is 8, 16 or 24 bytes into a line broke the contract in the quad that wraps in u: the row's last
  line, the next row's first and its last are lines l, l + 64 and l + 128 (and a fourth with the wrap in v). That was
  the hang of `tb_gpu +ta=1` seeds 30 and 182 (and seed 35 of branch `gpu`). Folded, l and l + 64 are never in one set.
  `sim/gpu/tcache_sets.cpp` (`make sets`, no RTL, 40 s on 32 threads) checks the contract exhaustively: twiddled
  layouts at 16, 8 and 4 bits a texel and VQ index bytes, every size 1..1024 squared at every base offset 0..4095,
  row-major with rows of the width and of every stride 32..1024, every neighbouring pair of columns and rows with the
  wrap: at most 2 lines of a set with the fold; 322,560 quads over two (up to 4 lines) without it, all of them 1024 wide
  and row-major. `tb_tcache` drives those quads (the plain index hangs it: mutation `tc_set_fold`).
* Code book (VQ): 256 entries of 8 bytes indexed by the entry's address (so one code book's 256 entries never collide);
  the entry's four texels in four banks by place, which a quad's four texels read at distinct places or at the same
  address. A miss reads one 8-byte entry.
* Fill engine: reads the missing lines (bursts of four beats) or entries (single beats) through the video-memory read
  channel, **only for the oldest quad not yet committed** (a fill for a younger one could evict a line of an older quad
  still in K3-K5 whose own miss would then never be served: a livelock the test found), so the oldest always progresses;
  the replacement way is not the one another texel of the quad hits on. `inval` sweeps the tags (256 clocks) at a render's
  start.
* Throughput: one quad a clock on hits (measured, `tb_tcache`); a missing line costs the memory's latency plus about 10
  clocks of replay.

## 5d. The TSP front end, parameters and interpolation (`rtl/gpu/tsp_front.sv`, round 4)

Per pixel the tile sequencer gives the tag, the fragment's 1/w (the ISP now keeps it in the tag sets: 31 bits more per
pixel, 8 M10K) and the pixel's place. **The tag is the address of the triangle's parameter record in 32-byte units**; the
record (written by the TA, private format, 12 beats = 96 bytes, three bursts) holds the TSP instruction and texture words,
two planes, the U/V and colour data of the three vertices (`tsp_front.sv`'s header has the layout).

* **Parameter cache**: 8 records, tags in registers (fully associative), each beat of the record in its own small RAM read
  at the pipeline stage that needs it (no wide pipeline registers; 21 M10K). A miss holds the input while the record is
  read (three bursts); the victim is a slot no pixel in flight uses.
* **Perspective-correct barycentrics** from the ISP's 1/w (no 1/w plane in the TSP): two planes P_k = lambda_k W_k (the
  screen-space barycentric of vertex k times its 1/w, k = 1, 2) as 27-bit coefficients with a per-triangle exponent sP,
  evaluated at dx = X - Xr, dy = Y - Yr (the triangle's reference pixel) modulo 2^27 (exact for covered pixels, as the
  ISP's depth); r = 1/mantissa of 1/w from a 512-entry table with linear interpolation (Q1.18, about 18 bits); then
  b_k = (S_k r) >> (e - sP - 129) in Q0.20 clamped to [0, 1] (the shift in two stages, by 8 then by 1, for timing).
* **U, V** = U0 + ((b1 dU1 + b2 dU2) >> 20) in 1/256 texel of level 0 (25-bit vertex data: +-32768 texels; the TA moves
  U0 into [0, 2 size) for wrap and flip). **Colours** (base and offset, 8 channels) perspective-correct from the same
  weights at 8 bits: c = clamp(c0 + ((d1 c1 + d2 c2 + 128) >> 8)), each channel one multiplication
  {d2 + 256, 0, d1 + 256} x {c1, 0, c2} whose middle field is d1' c1 + d2' c2 (8 DSP blocks for 8 channels).
* **Mip level** per pixel: for a planar triangle the texel step per pixel is a triangle constant times w^2, so
  level = clamp((K + 2 log2(w) + Dadjust + 8) >> 4, 0, log2 size) with K from the TA (the smallest over the three vertices of log2 of the
  texel step at the vertex less 2 log2 w there, in 1/16: docs/sa2-ground.md; the first version took vertex 0's, which is 3 to 10 levels too coarse over the visible part of a big
  triangle with a corner far off the picture; `front_model.h`'s own builder, used by the TSP tests, still takes the centroid's), log2 w from the float (the mantissa's log taken as linear) and the TSP word's mipmap
  D-adjust as log2(D/4). Bilinear on that level (trilinear deferred). The PowerVR2's own LOD computation is not
  documented; this is this design's.
* **Mip level offsets** (level of side 2^k, T(k) = (4^k - 1) / 3 texels before it, the smallest level first): 16-bit
  6 + 2 T(k) bytes, 8-bit 3 + T(k), 4-bit 3 + (T(k) + 1) / 2, VQ index bytes 0 for 1 x 1, else 1 + T(k - 1).
  **Unconfirmed** (from memory of public descriptions; one function in `tsp_front.sv` to change).
* **Fog** (TSP word 23:22; the colour is blended in `tsp_shade`, `col + (fog - col) * f`, alpha untouched):
  * mode 1, vertex fog: the factor is the offset colour's alpha, the colour FOG_COL_VERT (0x0B4);
  * mode 0, table fog (built 2026-11-10), the colour FOG_COL_RAM (0x0B0): `s = 1/w * FOG_DENSITY` (0x0B8: mantissa
    15:8 with 0x80 = 1.0, times two to the signed exponent 7:0), clamped to [1, 256); the entry of FOG_TABLE (0x200-0x3FC,
    128 x 16 bits) is `{floor(log2 s) (3 bits), the next 4 bits of s}`, and the 8 bits of s after those go from the
    entry's high byte to its low byte (which software sets to the next entry's value):
    `f = hi + floor((lo - hi) * frac / 256)`. Below 1 (or a density of zero): entry 0's high byte; from 256 up: entry
    127 with frac 255. `gpu_top` normalises the density when it is written (leading one at bit 7, the exponent less the
    shift); the front end multiplies it by the top 13 bits of 1/w's mantissa (stage 3; `frac` is then low by at
    most two of its 256 steps against the full mantissa), reads the table (a block RAM, stage 4) and
    interpolates (one 9 x 8 multiplication, stages 6-8); a delay line carries the factor to stage 15;
  * mode 2: no fog; mode 3 (the table's value as the pixel's alpha): **not built**, no fog;
  * the colour clamp (TSP word bit 21, FOG_CLAMP_MAX/MIN): **not built**.
  The table's layout and the density's format follow the public register descriptions (KallistiOS `pvr_fog.c` sets
  both; from memory, to be checked against it); the rounding of the interpolation and what happens outside [1, 256)
  are this design's and **unconfirmed**.
  Tests: the testbenches draw the density (any mantissa, one seed in sixteen zero; exponents that put the scene's 1/w
  below, inside and above the table), the table and both colours at random, and the TSP words have every fog mode.
  `tb_front`, 100 seeds x 20,000 pixels: 1,416,064 table look-ups by the model (808,631 below the table, 309,423 in it,
  298,010 above); `tb_gpu`, 100 seeds in each of its four modes (`gput` with `+ta=1` and `+walker=1`, `gpu` alone and
  with `+walker=1`): 2,486,209 look-ups, 806,936 of them inside the table; `tb_tsp`, 100 seeds, picks the fog colour
  at random per pixel. All pass. 31 mutations (the product's bits, the exponent, the clamps, the table's bytes, the
  interpolation's sign and rounding, the delay, the mode decode, the colour select, the registers' addresses and the
  density's normalisation): all caught.
  Punch-through's alpha test: section 5.6.
* Background pixels (opaque pass, no tag) take the background plane's base colour (all 32 bits) and its use-alpha bit
  and blend factors, which the walker read at STARTRENDER (5e.4): no texture, no offset colour, no fog.
* Pipeline: 15 stages to the texel cache, which writes them into its FIFO; out of it one pixel a clock to `tsp_shade`.
  A translucent layer starts only on an empty TSP (the sequencer waits), so `tsp_shade` never holds a pixel back.
* The C++ model (`sim/gpu/front_model.h`) is the specification, including a TA-side builder of the record from a float
  triangle. `make front`: `tb_front` (random triangles, every texture format, VQ, palettes, mipmaps, stride, clamp/flip,
  point/bilinear; pixels in runs; random memory latency): 6 seeds x 20,000 pixels pass.

## 5e. The object-list walker (`rtl/gpu/gpu_olw.sv`, round 4)

A write to STARTRENDER (`0x014`) walks the region array at REGION_BASE (`0x02C`) and drives the ISP with the same
commands the interim decoder produces (which still works while the walker is idle):

* **Region array** (PowerVR2 format, written by the CPU; KallistiOS `pvr_buffers.c`): per tile a control word -- tile x
  7:2, y 13:8, no write-back 28, pre-sort 29, depth kept 30, last 31 -- then the list pointers opaque, opaque modifier
  volume, translucent, translucent modifier volume and (type 2, FPU_PARAM_CFG `0x07C` bit 21) punch-through; bit 31 set
  means empty, 23:2 the list's word address. Read as four single beats from the entry's 8-byte-aligned start. **Not
  honoured**: the translucent modifier-volume list (not walked). Bits 30 and 28 (several passes over a tile) are section
  5.5c. Pre-sort (bit 29, or ISP_FEED_CFG's bit 0 with five-word entries) goes to the ISP with each translucent pass
  (5.5b).
* Per tile: TILE (background depth from ISP_BACKGND_D), the opaque pass (always: the background needs it; when the
  opaque list is not empty, the opaque modifier-volume list is walked after it in the same pass, 5.7), then, if the
  punch-through list is not empty (type 2 only), one walk of it per layer: after each END the walker waits for
  `gpu_top`'s `pt_done` (the layer shaded, its answers in the ISP) and walks again when `pt_more` is set (5.6); then, if the
  translucent list is not empty, one walk of it per autosort layer: the walker waits for the ISP's end of the layer and
  walks again while the ISP says more layers exist. A translucent END is marked "last" and `gpu_top` clears that flag when
  the ISP reports more layers (so the write-back starts after the last layer).
* **Object lists** (private, written by the TA): 32-bit entries read in 32-byte blocks from any word: `[31:30]` 00 a
  triangle whose 128-byte block is at `[15:0] * 128` (with bit 16 set: no triangle, the end of a modifier volume whose
  instruction is in 18:17, section 5.7), 10 a link to the word address `[22:2]`, 11 the end. The block holds
  the ISP record (32 bytes: the interim command's fields from x0 to dzy in its order, then the compare mode and the
  depth-write disable) and the TSP record 32 bytes on, so the tag is `[15:0] * 4 + 1`. The record's four beats go
  straight into the command buffer (no second copy).
* Rate: a triangle costs one burst read (the memory's latency, about 10-20 clocks) and is not prefetched: slower than the
  ISP's 9-17 clocks a triangle-tile pair for small triangles. Measured in `tb_gpu` (30 tiles, untextured, 3 seeds): the
  render takes 1-2 % more clocks than with interim commands, because the TSP's 1,024 pixels a pass dominate; scenes with
  many small triangles will feel it more. Prefetching the next
  record during the ISP's setup is the obvious next step; translucent records are read again for every layer (an
  on-chip copy per tile would remove that, section 7).
* `tb_gpu +walker=1`: the testbench writes ISP records, object lists (blocks of 64 bytes, random links, a random first
  word) and a region array of type 1 or 2, then writes STARTRENDER: 24 seeds and a 60-tile run pass with the same
  expected frames as the interim mode. With type 2, two tiles in three have a punch-through list (5.6). With a clip
  rectangle (one seed in three), the first two tiles are the ones holding its corners: until 2026-11-10 the clip's
  edges were inside a rendered tile only by luck (7 or 8 seeds in 100), and the mutation of the right edge passed or not
  with the scenes; now the four edges have a mutation each.

### 5e.4 The background plane

The one structure of the PowerVR2's own format that software writes for the renderer: the polygon every pixel without
an opaque triangle shows. KallistiOS (`pvr_scene.c`, `pvr_misc.c`) writes it after the scene's last vertex, through the
32-bit view at TA_ITP_CURRENT, and points ISP_BACKGND_T at it:

| Word | Content |
|---|---|
| 0 | ISP/TSP instruction word (`0x90800000`): textured 25, offset colour 24, gouraud 23, 16-bit UV 22 |
| 1 | TSP instruction word (`0x20800440`): source factor 31:29, destination factor 28:26, use alpha 20 |
| 2 | texture control word |
| 3... | vertices of 3 + skip words: x, y, z, then (textured) u and v -- one word when 16-bit UV, else two --, the base colour (ARGB), (offset) the offset colour |

ISP_BACKGND_T (`0x08C`): skip 26:24, the plane's word address relative to PARAM_BASE 23:3, the first of its three
vertices 2:0 (bits 27, shadow, and 28, cache bypass, are ignored). ISP_BACKGND_D (`0x088`) is the plane's depth for every
pixel: the vertices' x, y and z are not used by the console either.

At STARTRENDER, before the region array, the walker reads three words in the 32-bit view, a single beat each (about 40
clocks a frame): word 0 (textured, 16-bit UV: they say where the colour is), word 1 (the blend) and the **third
vertex's base colour**, at word 3 + (first + 2) x (3 + skip) + 3 (+ 1 or 2 when textured). The plane is drawn **flat
with that colour** -- what a flat-shaded plane shows, and every plane KallistiOS writes (three vertices of one colour).
**Not built**: a gouraud plane's gradient, a textured plane, its offset colour and fog; they would need the plane's
parameters set up like a triangle's (the TA's set-up, about 600 ALMs if it cannot be shared) for something no game is
known to need. PARAM_BASE (`0x020`) is a new register: bits 22:20, the megabyte; the sum with the tag's address wraps in
the 8 MiB.

**PARAM_BASE and the object lists.** On the console the object lists' addresses are relative to PARAM_BASE too; here the
TA writes absolute word addresses and the walker reads them as such (the lists are private, section 4.3), which is the
same thing while a scene is rendered with PARAM_BASE in the megabyte TA_ISP_BASE had when the TA built it -- what
KallistiOS does (both are the buffer's start, megabyte 0 or 4); a program that builds its own lists without the TA, or
moves a scene, would not work (**unconfirmed** how the console's TA forms the address it stores). The background's tag
is the one address software computes relative to PARAM_BASE, so it alone uses the register.

With `INTERIM` = 1 and no STARTRENDER yet (the tile-centric simulations: interim commands have no plane),
ISP_BACKGND_T's low 24 bits are the colour, opaque, as before.

`tb_gpu +walker=1` and `+ta=1` write a plane the way software does -- instruction words at random (textured, 16-bit UV,
blend, use alpha) or KallistiOS's, a random skip and first vertex, PARAM_BASE in any megabyte with the tag wrapping --
and expect its colour and blend on every background pixel. Sixteen mutations (`bg_*` in `tools/gpu_mutations.txt`).

## 5f. The tile accelerator (`rtl/gpu/gpu_ta.sv`, `rtl/gpu/gpu_ta_pkg.sv`, round 5)

The TA takes the PowerVR2's parameter stream on the TA port's polygon area (`ta_area` 0), 32 bytes a parameter (four
64-bit beats; `ta_last` is not looked at), and writes this design's private records and object lists to video memory.
Specification: `sim/gpu/ta_model.h` (integer arithmetic, exactly the RTL's); `sim/gpu/ta_check.cpp` holds that
specification against ideal arithmetic in doubles.

**Parameters understood** (formats from KallistiOS `pvr.h` / `pvr_header.h`, section 10):

* Control word (word 0): parameter type 31:29 (0 end of list, 1 user clip, 2 object-list set, 4 polygon or modifier
  volume, 5 sprite, 7 vertex), end of strip 28, list type 26:24 (0 opaque, 1 opaque modifier volume, 2 translucent,
  3 translucent modifier volume, 4 punch-through), user clip 17:16 (2 inside, 3 outside), shadow 7 (5.7),
  two-volume 6, colour type 5:4 (0 packed, 1 float, 2 intensity, 3 intensity with the previous face colour), texture 3,
  offset 2, Gouraud 1, 16-bit UV 0.
* Global parameters: polygon (ISP word: depth compare, culling, depth write disable; TSP and texture words; intensity
  face colours as floats, in the 64-byte form when there is an offset colour), modifier volume (ISP word only), sprite
  (packed base and offset colours).
* Vertex parameters: packed colour, float colour (32 bytes untextured, 64 textured), intensity, each with and without
  texture and with float or 16-bit UV; the sprite's 64-byte vertex (four corners, three UV pairs); the modifier volume's
  64-byte triangle.
* A list opens with the first global parameter after TA_LIST_INIT, TA_LIST_CONT or an end of list, by that parameter's
  list type (later ones' list bits are ignored; types 5-7 open nothing and their vertices are dropped), and closes with
  end of list: `irq_list_end[l]` when its last word is in the write queue. User-clip parameters set the rectangle (in
  tiles); object-list-set parameters and types 3 and 6 are swallowed.
* Two-volume parameters are parsed for their length only: the second volume's words are ignored (the renderer has no
  second volume).

**Registers** (byte offsets; all read back): TA_OL_BASE `0x124`, TA_ISP_BASE `0x128`, TA_OL_LIMIT `0x12C`, TA_ISP_LIMIT
`0x130`, TA_NEXT_OPB `0x134` (read only: the next free block for a grown list), TA_ITP_CURRENT `0x138` (read only: the
next free record's address), TA_GLOB_TILE_CLIP `0x13C` (last tile x 5:0, y 19:16), TA_ALLOC_CTRL `0x140` (block size of
the five lists in bits 1:0, 5:4, 9:8, 13:12, 17:16: 0 none, 1/2/3 = 8/16/32 words; bit 20: lists grow downwards),
TA_LIST_INIT `0x144` (bit 31 starts a frame's lists), TA_LIST_CONT `0x160` (bit 31: more lists for the same frame),
TA_NEXT_OPB_INIT `0x164`. The port is not ready in the clock of a LIST_INIT / LIST_CONT pulse.

**What it writes**

* Object pointer blocks where the PowerVR2 puts them: from TA_OL_BASE, list after list (only those with a block size),
  tile after tile (row major, up to the tile clip), so a region array built by software for the PowerVR2 points at them
  unchanged. Entries are 32 bits, in the format the walker reads (section 5e): `00` + the record's number (its address
  / 128) for a triangle, `10` + address for a link to the next block, `0xC0000000` for the end. A block's last word is
  the link: when a tile's block is full the next one is taken at TA_NEXT_OPB (upwards, or downwards with bit 20), unless
  it would pass TA_OL_LIMIT: then the triangle is dropped from that tile. The end word is written to every tile of the
  list when the list closes (a sweep of about 4 clocks a tile), not when it opens, so each tile costs one write per
  triangle and one at the end.
* One record per triangle that survives, 128 bytes, at TA_ISP_BASE rounded up to 128 (records count up; none is written
  past TA_ISP_LIMIT, and the triangle is dropped): the ISP record (32 bytes, section 4.3: vertices 6 x 20 bits, bias,
  depth exponent, z0 32 bits, slopes 2 x 34, compare mode, depth write disable) then the TSP record (12 beats, section
  5d). Modifier-volume triangles write the ISP part only. A strip's triangles are separate records (no triangle mask);
  a sprite is two triangles sharing the plane of its first three corners.
* A triangle is dropped when its determinant is zero, when it is culled by orientation, when its bounding box holds no
  pixel centre, or when no tile is left after the tile clip and the user clip (inside: the box is cut to the rectangle;
  outside: tiles inside the rectangle are skipped). The bounding box is of pixel centres, so a small triangle goes to
  one tile.

**Fixed point** (all in `ta_model.h`; IEEE single in, denormals taken as zero, no infinities or NaN handled specially:
they saturate)

| Quantity | Width | Notes |
|---|---|---|
| x, y | 20 bits signed, 1/16 pixel | rounded half up, saturated (+-32768 pixels) |
| 1/w per vertex | 26 bits on the triangle's largest exponent (8 bits) | negative or zero 1/w is zero |
| determinant | 41 bits, exact | |
| 1 / determinant | 26-bit mantissa (serial divider, 26 iterations) and an exponent | |
| depth z0, slopes | 32 bits; 34 bits signed, saturated | the ISP's format |
| TSP planes A, B / C | 27 bits signed saturated / 27 bits modulo | section 5d |
| U, V | 25 bits (texel 1/256 at the texture's size), wrapped to the period unless clamped; saturated when clamped | |
| colours | 8 bits a channel | packed: as sent. Float: round(256 f) held to 0..255 (unconfirmed). Intensity: round(256 i) held to 0..256, colour = (face x i + 128) >> 8, alpha not scaled |
| LOD constant | 1/16 level, from 16 log2 of the texel gradients (4-bit linear mantissa) | within 4/16 level of ideal |
| datapath | 36-bit scratch words, one 27 x 27 multiply of two differences, 56-bit accumulator | |

**Datapath** (`gpu_ta.sv`). A scratch RAM of 128 words x 36 bits holds the three vertices' fields, the polygon's and
the triangle's intermediate values (four read copies in block RAM: operands a, b, c, d). One operation a clock enters a
nine-stage pipeline: read; the differences a - b and c - d (floats are aligned by their exponent here); the 27 x 27
product (2 DSP blocks); a 56-bit accumulator (load, add, subtract); normalisation or the shift to the result's fixed
point; rounding; saturation or wrap; the write. A result can be read nine clocks after its operation was issued
(`TA_DEP`). The one division (1 / determinant) is serial, 26 clocks, beside the pipeline. A micro-program ROM (146
operations of 64 bits, `gpu_ta_pkg.sv`, generated by `tools/gen_ta_ucode.py`, which schedules each operation as early
as its operands allow and checks the dependences) holds a program per vertex format and one for the triangle; flags
skip the texture, offset and Gouraud parts. Since 2026-11-10 the ROM is a block RAM (256 x 64 bits, 2 M10K; its read
register is the micro-word register, so the timing of the program is unchanged), and the normaliser (left shift by the
count of redundant sign bits) and the shift to the fixed point (arithmetic right shift) are **one** 57-bit shifter: an
operation uses one or the other (`post`), and the left shift is the right shift of the bit-reversed value. Both are
bit-exact and cost no clocks. The record's 16 beats come out of the same pipeline (a 16-entry queue in
block RAM, bursts of four); the tile state (pointer 21 bits, entries left 6) is a 1024-word block RAM. The static
registers' derived values (tiles in the clip, the clip window, the block size, the room for a new block) are
registered, so no register-to-RAM-address or compare path is longer than one adder.

**Throughput** (measured in simulation, video memory and input always ready, long strips of small triangles): **121
clocks a triangle untextured, 139 textured** Gouraud with packed colours, of which about 8 take the vertex in, 4 its
program, 54 (68 textured) the triangle's program, 18 the two waits for the pipeline to drain, 16 the record's beats and
5 a tile for the list entry. That is 0.72-0.83 million triangles a second, above what the SH-4 at this clock sends (a
store-queue burst per vertex and the game's own transform: a vertex every 150-300 clocks at best). The 50-100 clocks
asked for are not met; what would bring it down, none of it built (estimates):

| Change | Clocks a triangle | ALMs |
|---|---|---|
| Radix-4 divider (13 iterations) | -13 | +40 |
| Start the record's beats when stages 1-5 are empty, not all nine | -3 | +10 |
| The record's beats as the tail of the triangle's program (no second drain) | -9 | +20 |
| Take the next vertex in while the record and the list entries are written | -10 to -20 | +60 (a second input buffer) |
| Forwarding from the last two stages (dependence 7 clocks instead of 9) | -8 | +80 |
| A second multiplier lane (two operations a clock) | -25 | +350, +2 DSP |

A list's opening costs a clock a tile (the tile RAM's start pointers) and its closing about 4 clocks a tile (the end
words): 300 tiles, five lists, about 7,500 clocks a frame.

**Unconfirmed** (each isolated in one function of `ta_model.h` and one place of the RTL):

* Culling senses (`culled()`): mode 2 drops triangles whose determinant, as submitted and corrected for the strip's
  parity, is negative; mode 3 the others. Mode 1 ("small", FPU_CULL_VAL) culls nothing: it only spares work on
  triangles that seldom cover a pixel centre.
* Float colour rounding (`col8()`), intensity (`int9()`, `inten()`): above.
* Lists growing downwards (TA_ALLOC_CTRL bit 20): a new block is taken at TA_NEXT_OPB - size, and the limit is a lower
  bound. No software seen uses it.
* The sprite: the fourth corner's depth and texture coordinates from the plane of the first three (the parallelogram),
  two triangles (0, 1, 2) and (0, 2, 3) with one depth plane.
* The LOD constant is taken at vertex 0 and the triangle's exponent (exact when the depths are equal; elsewhere the
  per-pixel term of section 5d corrects it).
* TA_ISP_LIMIT and TA_OL_LIMIT stop the writes silently; the real chip also raises error interrupts (not built: no
  port for them yet).
* Vertices before any accepted global parameter are dropped; a global parameter naming list 5-7 is ignored; LIST_INIT
  and LIST_CONT forget an open list and a sprite's vertex format.
* The records are this design's (128 bytes a triangle), not the PowerVR2's strips: software that reads the TA's output
  back, or renders parameters it wrote itself to video memory without the TA, is not served.
* Not built: the second volume of two-volume parameters, the object-list-set parameter. The port's YUV area is the
  converter's (5h); the direct-texture area is not `gpu_top`'s (`dc_top` writes those straight to video memory), and
  beats on it are accepted and dropped as before.

## 5g. The sync generator and the frame-buffer read-out (`rtl/gpu/gpu_spg.sv`, `gpu_fbread.sv`, `gpu_video.sv`, round 6)

`gpu_video` is the two together: what `gpu_top` instantiates and the unit of the block test and of the stand-alone fit.

### 5g.1 Registers

Offsets and field positions: KallistiOS `pvr_regs.h` and the values its `video.c` writes for every mode (BSD); field
meanings beyond what those values show are from memory of public register descriptions (Marcus Comstedt's pages, the
dcemulation wiki) and are listed in 5g.6 where unconfirmed.

| Offset | Register | Fields used | Stored only (read back) |
|---|---|---|---|
| `0x040` | VO_BORDER_COL | 23:0 RGB | 24 chroma |
| `0x044` | FB_R_CTRL | 0 enable, 1 line double, 3:2 depth (0 0555, 1 565, 2 888 packed, 3 0888), 6:4 concat, 23 pixel clock (1: 27 MHz, 0: 13.5 MHz) | 15:8 chroma threshold, 21:16 strip size, 22 strip buffer enable |
| `0x048` | FB_W_CTRL | 2:0 pack mode, 3 dither, 15:8 K value, 23:16 alpha threshold | |
| `0x04C` | FB_W_LINESTRIDE | 8:0, in 8-byte units | |
| `0x050`, `0x054` | FB_R_SOF1, FB_R_SOF2 | 22:2 | |
| `0x05C` | FB_R_SIZE | 9:0 x (32-bit words a line, less one), 19:10 y (lines, less one), 29:20 modulus (words) | |
| `0x060`, `0x064` | FB_W_SOF1, FB_W_SOF2 | 22:0 | |
| `0x068` | FB_X_CLIP | 10:0 min, 26:16 max | |
| `0x06C` | FB_Y_CLIP | 9:0 min, 25:16 max | |
| `0x0C8` | SPG_HBLANK_INT | 9:0 line compare value, 13:12 mode, 25:16 the pixel of the interrupt | |
| `0x0CC` | SPG_VBLANK_INT | 9:0 V-blank in line, 25:16 V-blank out line | |
| `0x0D0` | SPG_CONTROL | 4 interlace | 0-2 sync polarities, 3 lock, 5 force field 2, 6 NTSC, 7 PAL, 8 sync direction, 9 csync on H |
| `0x0D4` | SPG_HBLANK | 9:0 start, 25:16 end | |
| `0x0D8` | SPG_LOAD | 9:0 hcount (pixels a line, less one), 25:16 vcount (lines a frame, less one) | |
| `0x0DC` | SPG_VBLANK | 9:0 start, 25:16 end | |
| `0x0E0` | SPG_WIDTH | 6:0 hsync width, 11:8 vsync width (lines) | 21:12 broad pulse width, 31:22 equalising pulse width |
| `0x0E8` | VO_CONTROL | 3 blank video, 7:4 field mode, 8 pixel double; 0 hsync and 1 vsync polarity only with parameter `POL = 1` | 2 blank polarity, 21:16 pixel clock delay |
| `0x0EC` | VO_STARTX | 9:0 | |
| `0x0F0` | VO_STARTY | 9:0 field 1, 25:16 field 2 | |
| `0x0F4` | SCALER_CTL | 17 interlace and 18 field select: together they send the render to FB_W_SOF2 | 15:0 vertical scale, 16 horizontal scale (the scaler is not built) |
| `0x10C` | SPG_STATUS (read only) | 9:0 vertical counter, 10 field, 11 blank, 12 H-blank, 13 V-blank, 14 hsync, 15 vsync | |

Reset values of the counters' registers (from memory, unconfirmed; software writes them all): SPG_LOAD `0x01060359`,
SPG_HBLANK `0x007E0345`, SPG_VBLANK and SPG_VBLANK_INT `0x00150104`, SPG_HBLANK_INT `0x031D0000`, SPG_WIDTH's widths
`0x3F` / 3, VO_CONTROL blank video and pixel double set, VO_STARTX `0x9D`, VO_STARTY `0x00150015`. The register RAM that
serves the reads still returns 0 for a register that was never written. FB_X_CLIP and FB_Y_CLIP are 0 after reset: a
render writes only pixel (0, 0) until software sets them (KallistiOS does, before the first render).

### 5g.2 The pixel enable

One 100 MHz clock; the pixel clock is the enable `vid_ce`. An accumulator adds 27 every clock and ticks when it passes
100 (it then loses 100): exactly 27 ticks every 100 clocks, so the long-run rate is exactly 27 MHz for a 100 MHz clock;
13.5 MHz is every other tick. Ticks are 3 or 4 clocks apart (27 MHz) or 7 or 8 (13.5 MHz), and no tick is ever more
than one clock (10 ns) away from its ideal time: a jitter of under 10 ns peak to peak on a 37 ns or 74 ns period, with
a pattern that repeats every 100 clocks (1 us). Every output (`vid_hs, vid_vs, vid_de, vid_field, vid_il, vid_rgb`)
changes only in the clock of `vid_ce`; the three interrupts are one-clock pulses in that same clock. A scan line is
exactly SPG_LOAD.hcount + 1 enables and a frame exactly (hcount + 1)(vcount + 1) enables (interlaced: two fields,
(hcount + 1)(vcount + 1) / 2 each on average).

A write to one of these registers acts on the next pixel. The test writes them in the clock after a `vid_ce` (two
clocks at least before the next one, which the registered compares need); a write at another time may show for one
pixel a compare of the old value.

### 5g.3 Counters, syncs, interrupts

* `hc` counts 0 .. hcount. `vc` counts 0 .. vcount and steps at the end of a line and, with interlace, also after pixel
  hcount >> 1: **when interlaced, `vc`, SPG_VBLANK, SPG_HBLANK_INT's line and SPG_STATUS count half
  lines** (SPG_VBLANK_INT's two lines are field lines: docs/sa2-tear.md) (KallistiOS writes the same 524 for 480p and 480i, and 624 for PAL: 525 / 625 half lines a field). With an odd
  number of half lines every other field starts in the middle of a line, which is what makes the fields interleave.
  The field number toggles at `vc`'s wrap (always 0 without interlace). `lc` counts whole lines from the field's start.
* H-blank is set when `hc` == SPG_HBLANK.start and cleared at .end; V-blank the same with `vc` (set wins when both are
  equal). `vid_de` = neither.
* `vid_hs` while `hc` <= hsync width; `vid_vs` while `vc` < vsync width in lines (twice as many half lines when
  interlaced). Active high (`POL = 0`, `gpu_top`'s setting) or inverted by VO_CONTROL bits 0 / 1 = 0 (`POL = 1`).
  No composite sync, no equalising or broad pulses: the Pocket's video output and its dock take separate syncs.
* `irq_vblank_in` / `irq_vblank_out`: at the first pixel of the line `vc` == SPG_VBLANK_INT's values (when interlaced, of the field's line: `vc` == twice the value).
  `irq_hblank`: at pixel `hc` == SPG_HBLANK_INT[25:16] of -- mode 0 -- the line `vc` == [9:0]; mode 1: every [9:0]
  lines (a down-counter reloaded at the field's start); mode 2: every line; mode 3: never.

### 5g.4 The read-out

* The window: the picture's first line is the line `lc` == VO_STARTY (the field's half; whole lines; at least 1), its
  first pixel `hc` == VO_STARTX. FB_R_SIZE.y + 1 lines (each twice with line double) of FB_R_SIZE.x + 1 words: two
  pixels a word in 0555 / 565, one in 0888, four in three words in 888 packed (bytes B, G, R upwards). 16-bit pixels
  are widened with FB_R_CTRL's concat bits below each colour (two of them below 565's green). Pixel double shows each
  pixel for two enables. A line ends with its last pixel or with the scan line, the picture with its last line or with
  the field. Outside the window the border colour; while blanked (H or V, or VO_CONTROL bit 3) black.
* The frame: the first line is at FB_R_SOF1 or FB_R_SOF2 (field mode 0: by the SPG's field; 1: the other one; 2: always
  SOF1; 3: always SOF2), the next one FB_R_SIZE.x + modulus words after it (modulus 1: the lines touch; an interlaced
  frame stored as one picture has modulus = one line + 1 and SOF2 = SOF1 + one line, as KallistiOS sets it).
  **Addresses are of the 32-bit view of video memory, like the write-back's** (section 6).
* The fetch: at the end of the line before the picture's first, the fetcher starts and reads the whole picture ahead, a
  line at a time, in bursts of four 64-bit beats on `gpu_top`'s read channel, into a FIFO of 256 beats (2 M10K, 68
  bits a beat with the marks "first / last word valid", "line's last beat", "picture's last beat"); it asks for a burst
  whenever four more beats fit. Beats of a burst beyond the line's end are dropped (a line of N words costs
  ceil((N / 2 + 1) / 4) bursts at most). The FIFO's head is unpacked through two stages (32-bit word, pixel), three
  clocks a pixel at most, which is the shortest distance of two enables.
* A line the scan line cut leaves words in the FIFO: they are dropped (two clocks a word) before the next line's window.
* `underflow` (sticky, a simulation probe in `gpu_top`): a picture pixel was not there in time (the border colour is
  shown instead), or the dropping was not done when the next line ended. It never happens in the tests but with a
  memory made too slow on purpose.

### 5g.5 Bandwidth and the shared read channel

The read-out needs the bytes it shows: 640 x 480 at 60 Hz is 36.9 MB/s in 16 bits (4.6 M beats/s, 1.15 M bursts/s),
55.3 MB/s in 888, 73.7 MB/s in 0888; 480i and 240p are half. Measured in the block test with a memory of 0-20 clocks
of latency and a 50 % ready (as `tb_gpu`'s; the real controller's figures will replace this): the channel is busy for
the read-out 16.1 % of the time for VGA 565, 32.3 % for 0888, 24.5 % for 888, 8.0 % for NTSC 480i 565, 6.7 % for PAL
576i-timed 480i 565 -- about 14 clocks a burst.

In `gpu_top` the read channel has three users. The read-out asks with priority (`vm_urgent`) only while its FIFO holds
fewer than 64 beats (a quarter; parameter `URG`); otherwise it takes the channel only when neither the TSP front end
nor the object-list walker asks. A full FIFO is 2048 bytes: 1.6 lines of 640 x 16 bits, 0.8 of 0888. With priority
below 64 beats the picture survives a wait of 64 beats' display time = 256 pixels of 16 bits (9.5 us at 27 MHz) or 128
of 0888 (4.7 us) with the channel busy for others, i.e. one burst of another user (at most 4 beats and its latency)
plus its own; a memory slower than about 40 clocks a burst (80 for 16 bits) cannot feed 640-wide 0888 at 27 MHz at all (the read-out then takes
every burst and `underflow` reports it).

### 5g.6 Unconfirmed, and deliberately different

* **32-bit view.** As on the console, FB_R_SOF and FB_W_SOF are addresses of the 32-bit view of video memory (section
  6), so software that draws into the frame buffer through the 32-bit area (`0xA5000000`; KallistiOS's `vid_`
  functions, boot logos, 2D homebrew) and the read-out agree. A render to a texture (FB_W_SOF bit 24, which is how
  KallistiOS asks for it: the address is then one of the 64-bit view) is written in the 64-bit view; the read-out is
  always the 32-bit view. Unconfirmed: that bit 24 means exactly this on the console.
* Half lines when interlaced (5g.3): deduced from the values KallistiOS writes, not from a description.
* Exact pixel positions relative to the registers: where H-blank, hsync and the window start against `hc` (this design:
  at equality, hsync from `hc` = 0) is unconfirmed to the pixel; a picture can be off by a pixel or two horizontally
  against the console. VO_STARTY against `lc` likewise (a line).
* Which field is "field 1" on the wire, and that field mode values other than 0-3 behave as 0.
* SPG_HBLANK_INT modes (0 line compare, 1 every N lines, 2 every line) and the position field in 25:16: from memory.
* SPG_STATUS's bit layout: from memory.
* SCALER_CTL bits 17 and 18 selecting FB_W_SOF2 for the render: from memory.
* FB_W_CTRL's K value as the whole top byte of 0888 and its bit 15 as the K bit of 0555: from memory.
* FB_X_CLIP / FB_Y_CLIP: both limits included (KallistiOS writes width - 1 and height - 1).
* The reset values (5g.1).

### 5g.7 Not built

The frame-buffer scaler and the flicker filter (SCALER_CTL's scale fields are stored), the strip buffer, the light-gun
latches, composite sync and the equalising / broad pulses, VO_CONTROL's pixel-clock delay and blank polarity, chroma
key of the border.

## 5h. The YUV converter (`rtl/gpu/gpu_yuv.sv`, built 2026-11-10)

Full-motion video on the console is decoded by the SH-4 to YUV420 macroblocks, which the program writes to the TA
FIFO's second area (`0x10800000`, store queues or DMA, as polygons go to the first); the converter turns them into a
YUV422 texture in video memory, which a polygon of texture format 3 then shows (5c).

| Register | Fields |
|---|---|
| `0x148` TA_YUV_TEX_BASE | 22:3 where the texture starts (64-bit view) |
| `0x14C` TA_YUV_TEX_CTRL | 5:0 macroblocks a row - 1, 13:8 rows of macroblocks - 1, 16: every macroblock a 16 x 16 texture of its own, one after the other, instead of one texture of them all; 24: the input is YUV422 (**not built**: read as 0) |
| `0x150` TA_YUV_TEX_CNT | 12:0 macroblocks converted (read only) |

A macroblock is 16 x 16 pixels in 384 bytes, 48 beats of the port: U (8 x 8, a row a beat), V, then Y in four 8 x 8
blocks (top left, top right, bottom left, bottom right). The U and V rows wait in two 8-word RAMs. A beat of Y is eight
pixels of one row; with four U and four V of the row pair's chroma row it makes sixteen bytes of texture (U Y V Y for
every two pixels), two words written to video memory as single beats. **The beat of Y stays on the port until its two
words are written**: the converter keeps the word it is writing and nothing else of the beat, and the port's sender
(`dc_top`'s bus FIFO) holds it anyway. The address is one running word pointer and one adder: plus one after a word,
plus a row less the two words done after a beat, back to the block pair's first row (kept) for the right-hand block,
and after the macroblock to the word after its last one (the next texture, or the next row of macroblocks) or to the
macroblock's own address plus 32 bytes (kept too). TA_YUV_TEX_BASE's low three bits are ignored and nothing asks for
more alignment than that.

* **The write channel**: the converter writes on the tile accelerator's side of it (11), single beats in the 64-bit
  view, and only starts a beat of Y when the tile accelerator has nothing left to write. Both take their input from the
  one port, so while the beat of Y waits there the tile accelerator gets nothing new: the two never write together.
* **Start**: a write to either register starts over at the first macroblock (a beat that follows the write at once
  waits for it). After the last macroblock the converter raises its interrupt (Holly's normal interrupt 6) and starts
  over by itself at TA_YUV_TEX_BASE: a program sets the registers once and sends a frame after another.
* **TA_YUV_TEX_CNT** counts up to the frame's macroblocks and keeps that value until the next frame's first beat.
* Rate: a beat of Y takes five clocks and two single writes; a 320 x 240 frame (300 macroblocks: 14,400 beats in,
  19,200 words out) is about half a millisecond of the converter's own time, the rest being the memory's.

Cost, in `dc_top` (means of six seeds, docs/soc.md 6.18): 14,663 -> 14,877 ALMs (+214), 16,266 -> 16,471 registers,
4 M10K (the two RAMs of chroma rows: 8 x 64 bits each, two blocks for the width). `gpu_yuv` itself is 158 ALMs; the
write channel's third source is about 45 more, which the fit counts in `dc_vram_arb` (213 -> 259 in seed 1: the data
and address multiplexer merges with the arbiter's). `dc_top` closes on three seeds of six, and none of the three
failing paths is the converter's.

Unconfirmed against the console: that the converter starts over by itself after the last macroblock; what
TA_YUV_TEX_CNT reads between two frames; whether a write to TA_YUV_TEX_CTRL alone starts over. Not built: YUV422
input (bit 24), which no library the sources name uses.

Tests: `tb_gpu` sends one to three frames to the converter in every run, among the polygons, the interim commands and
the renders: macroblock counts of 1 to 40, both texture layouts, any base address, a frame after another with and
without register writes, frames cut short by the next one's registers in the middle of a macroblock. The model
(`YuvModel` in `tb_gpu.cpp`) writes the expected bytes; the interrupts, TA_YUV_TEX_CNT and the register's read-back are
compared at the end. The regression's 160 runs pass (331 frames, 2,132 macroblocks, 242 interrupts: the frames cut
short give none). Mutations: 23 (`yuv_*` in `tools/gpu_mutations.txt`; 17 in the converter: the chroma row and its
half, the word, the steps of row, block and macroblock in both layouts, the wrap at the end, the count, the start over
and the beat right behind it, the wait for the tile accelerator, the interrupt; 6 in `gpu_top`: the view, the byte
enables, the start over on TA_YUV_TEX_CTRL, the register's fields, the count's read-back), all caught. A twenty-fourth
found two terms of the write multiplexer that did nothing (the converter writes only while the tile accelerator is
idle, when that one's burst flag is 0 and its last flag 1): they were taken out.

## 5b. The TSP back end as built (`rtl/gpu/tsp_shade.sv`)

One pixel a clock: four texels (ARGB8888, already decoded) and the bilinear fractions, base and offset colours, the fog
factor, the polygon's instruction and blend modes. 13 stages, each multiplication alone in its stage: filter along u, along
v; the texture/shading instruction (decal, modulate, decal alpha, modulate alpha; texture off: the base colour; ignore
texture alpha; use alpha), with the base and offset colours darkened first where the pixel is in a modifier volume's
shadow (5.7); the offset colour (saturating); fog (`col + (fog - col) * f`); the alpha test; the blend factors
(zero, one, other colour, inverse, source alpha, inverse, destination alpha, inverse) and the saturated sum into one of the two
32 x 32 colour buffers (one being shaded while the write-back reads the other). The write-back port reads a buffer a pixel a
clock and packs it: 0555 (K bit), 565, 4444, 1555 (alpha threshold), 888, 0888, 8888, with a 4 x 4 ordered dither for the
16-bit formats. Arithmetic: `lerp(a, b, f) = a + (((b - a) f + 128) >> 8)`; an alpha or factor of 255 is exactly 1
(`f + f[7]`). The PowerVR2's own rounding is not documented; this is the specification of this design (the model in
`sim/gpu/tb_tsp.cpp`). The colour buffer is read 5 stages before it is written; a pixel still in those stages holds the
input back. Products that share a factor (filter, fog) are made two at a time in one multiplication, because Quartus gives
every inferred multiplication its own DSP block: 20 DSP blocks (27 without), and 3 more for the shadow's six products
(base and offset of a channel in one multiplication: `{base, 8'b0, offset} * factor`, each product below 2^16). The control fields each stage needs (base
and offset colours, modes, the pixel's address for the colour buffer's read and write) travel in delay lines in block RAM
(`gpu_delay`: a 16-entry circular buffer read N - 1 entries behind the write; the pipeline never stops, so it is exactly N
registers): 200 registers fewer, one more M10K, 15 ALMs fewer.

## 6. Memory map (video memory, 8 MiB)

The PowerVR2's two views are kept: the 64-bit area (`0x0400_0000`) and the 32-bit area (`0x0500_0000`, two 4 MiB banks
side by side) are one 8 MiB array; a 32-bit-area address maps to the 64-bit area by
`a64 = ((a32 & 0x3FFFFC) << 1) | ((a32 >> 20) & 4) | (a32 & 3)` (the two banks interleave by 32-bit word in the 64-bit area).

Who uses which, as on the console: **textures** are read in the 64-bit view; everything else the GPU touches -- the
region array, the object lists and the parameter records (the TA's output: TA_OL_BASE, TA_ISP_BASE, REGION_BASE,
PARAM_BASE and a tag are addresses of the 32-bit view), the frame buffers (FB_W_SOF, FB_R_SOF) -- is in the **32-bit
view**, which is where software puts and reads them (`0xA5000000`; KallistiOS lays its buffers out in 32-bit-view
addresses, a set in each bank, and starts the textures after their image in the 64-bit view). A render to a texture
(FB_W_SOF bit 24) is written in the 64-bit view.

`gpu_top` does not permute addresses: every request on its two memory channels carries the view its address is in
(`vm_rd_v32`, `vm_wr_v32`), and a beat is always 8 bytes that follow each other *in that view* -- in the 32-bit view two
consecutive words of one bank. The permutation is the memory controller's: with one bank in each PSRAM a beat of the
32-bit view is four 16-bit words of one device and a beat of the 64-bit view two words of each, read at the same time, so
the 64-bit view moves twice the bytes a clock (as on the console, where each bank is a 32-bit bus).

Where it lives on the Pocket (proposal):

| Contents | Size | Device |
|---|---|---|
| Video memory (textures, frame buffers, TA records and lists) | 8 MiB | PSRAM pair (a bank in each of cram0 and cram1, synchronous bursts) |
| Main RAM | 16 MiB | SDRAM |
| AICA sound RAM | 2 MiB | SDRAM |
| GD-ROM image cache, BIOS, flash | rest | SDRAM / streamed from the SD through the APF bridge |

Alternative if the PSRAMs cannot run at 100 MHz: the PSRAMs at 62.5-66 MHz (proven by MIRLO64) for textures and TA data,
the frame buffers (write-back and scan-out, about 1.2 MB a frame) in the SDRAM.

## 7. Bandwidth per frame (640 x 480, 60 frames/s)

A typical scene (estimate, to be replaced by traces of real games): 8,000 triangles submitted (6,000 opaque, 1,500
translucent, 500 punch-through), 10,000 vertices, 1.6 tiles per triangle (13,000 triangle-tile pairs), three autosort layers
on average where translucency is (7,000 more pair visits), every pixel textured once (opaque) plus half a layer of
translucency (460,000 shaded pixels), 16-bit frame buffer.

| Traffic | Bytes a frame | MB/s at 60 Hz | Note |
|---|---|---|---|
| TA writes: records (40 B x 8,000), vertex attributes (16 B x 10,000), polygon words | 0.50 M | 30 | |
| TA writes: object-list entries (4 B a pair) | 0.05 M | 3 | |
| ISP reads: lists + records, opaque | 0.57 M | 34 | 44 B a pair |
| ISP reads: translucent records again for each layer | 0.31 M | 18 | 0 with an on-chip record cache per tile (2 M10K for 64 records) |
| TSP reads: parameters of the visible polygons | 0.69 M | 41 | less with a parameter cache |
| TSP reads: texels | 1.4 M | 83 | **the least certain**: 3 B a pixel assumed (16-bit texels, 4-8 KB cache); VQ is 4x less |
| Tile write-back | 0.61 M | 37 | 1.2 M at 32 bits |
| Video scan-out | 0.61 M | 37 | |
| **Total** | **4.7 M** | **283** | |

What the Pocket gives (MIRLO64's measurements on this board, `docs/psram.md` and `docs/rdp.md` of that repository):

* **SDRAM** (AS4C32M16, 16 bits): one 32-bit word a 62.5 MHz clock with a 125 MHz PHY, 250 MB/s peak, about a fifth of the
  clocks lost to row changes with real traffic (RDP measurement). At 100 MHz SDR here: 200 MB/s peak, about 160 usable,
  shared with the CPU's main RAM and the AICA.
* **PSRAM** (2 x AS1C8M16PL-70, CellularRAM 1.5, 16 bits each): synchronous bursts **work on the Pocket at 62.5 MHz** (32 bits
  a clock with both chips, 250 MB/s peak); efficiency by burst length 0.53 (8 words), 0.69 (16), 0.82 (32), 0.95 (128).
  At 100 MHz: 400 MB/s peak, about 280 at 16-32-word bursts -- **only if the chips are of the 108 or 133 MHz grade**, which the
  part number does not say (one part number for 48-133 MHz). Asynchronous mode: about 22 MB/s, useless here.

So: 283 MB/s fits the PSRAM pair at 100 MHz with little margin, or the PSRAMs at 66 MHz (175 MB/s usable) plus the frame
buffers in the SDRAM (74 MB/s of the SDRAM's spare ~100). Heavier scenes (more translucent layers, 32-bit frame buffers,
trilinear-heavy texturing) will lose frames where the console does not. **The first measurement to make on hardware is the
PSRAMs' maximum synchronous clock.**

## 8. Area

### 8.1 Per block

| Block | ALMs | DSP | M10K | Status |
|---|---|---|---|---|
| ISP (setup, L = 4, autosort, buffers, 1/w in the tag sets) | 2,849 (2,518 in `gpu_top`) | 2 | 36 | **measured**, closes 100 MHz |
| TSP front end (parameter cache, interpolation, mip level, texel addressing, texel cache, four decoders) | 3,319 (3,019 in `gpu_top`) | 21 | 62 | **measured**, closes 100 MHz |
| TSP back end (filter, instruction, offset, fog, alpha test, blend, colour buffers, packing) | 712 (522 in `gpu_top`) | 20 | 14 | **measured**, closes 100 MHz |
| Object-list walker (region array, object lists, ISP records) | 325 (406 with its wiring in `gpu_top`) | 0 | 0 | **measured**, closes 100 MHz |
| `gpu_top` before the TA: the above with registers, interim command input, sequencer, write-back, SPG | 7,255 | 44 | 120 | **measured**, closes 100 MHz |
| Punch-through (section 5.6): in `dc_top`, means of two seeds before and after | +100 (ISP +90, walker +23, sequencer the rest; `tsp_shade` +0) | 0 | 0 | **measured**, `dc_top` closes on four seeds of six (docs/soc.md 6.12) |
| Modifier volumes (section 5.7; built 2026-11-10): in `dc_top`, means of six seeds before and after | +185 (seed 1: ISP +76, TA +51, `gpu_top`'s own +49, walker +27; `tsp_shade` -9) | 3 (`tsp_shade`) | 3 (ISP: parity and two shadow buffers) | **measured**, `dc_top` closes on four seeds of six (docs/soc.md 6.15) |
| Pre-sorted translucency (section 5.5b; built 2026-11-10): in `dc_top`, means of six seeds before and after | +0 (14,664 and 14,664; seed 1: ISP -19, walker -7, within the seeds' spread) | 0 | 0 | **measured**, `dc_top` closes on four seeds of six |
| Several passes over a tile (section 5.5c; built 2026-11-10): in `dc_top`, means of six seeds before and after | -1 (14,664 and 14,663; seed 1: `gpu_top`'s own +32, walker +3, ISP -9) | 0 | 0 | **measured**, `dc_top` closes on five seeds of six (docs/soc.md 6.17) |
| TA (parser, conversions, per-triangle setup of the ISP and TSP records, binning; section 5f) | 2,131 (1,908 in `gpu_top`) | 2 | 9 | **measured**, closes 100 MHz (+0.44 ns) |
| `gpu_top` with the TA (round 5) | 8,952 | 46 | 129 | **measured**, closes 100 MHz on one seed of two (+0.064 ns) |
| Table fog (section 5d's fog; built 2026-11-10): in `dc_top`, seed 1 before and after | +79 (`tsp_front` +60, `gpu_top`'s registers and density normaliser +12) | 2 | 2 (the table, a delay line) | **measured**, `dc_top` closes on two seeds of six, no failing path in the fog (docs/soc.md 6.13) |
| SPG and frame-buffer read-out (`gpu_video`, section 5g; scaler and flicker filter not built) | 451 (331 in `gpu_top`: read-out 227, SPG 103) | 0 | 2 | **measured**, closes 100 MHz (+2.45 ns) |
| `gpu_top` with the read-out and the complete write formats (round 6) | 9,363 | 46 | 131 | **measured**, closes 100 MHz on one seed of two (+0.319 ns) |
| YUV converter (section 5h; built 2026-11-10; YUV420 input): in `dc_top`, means of six seeds before and after | +214 (`gpu_yuv` 158, the write channel's third source about 45) | 0 | 4 | **measured**, `dc_top` closes on three seeds of six (docs/soc.md 6.18) |
| Video-memory ports and arbitration | 150-300 | 0 | 0 | estimate |

### 8.2 Against the device

GPU total (gpu-area.md): 10,100-11,000 ALMs, 47-49 DSP, 133-137 M10K, of which 9,363 ALMs, 46 DSP and 131 M10K are measured
(`gpu_top` with the read-out, round 6; the range itself was not recomputed in round 6). The chip-level estimate: CPU 5,500 (FIPR/FTRV serial on the FMA unit) to 6,490 (parallel dot unit), intermediate fits,
AICA (ARM7 1,500-2,000, 64 channels 1,000-1,500, DSP 800-1,000), Holly's system side (bus, DMA, interrupts, GD-ROM, Maple)
1,000-1,500, memory controllers (SDRAM + synchronous PSRAM: MIRLO64 measured +389 ALMs for the synchronous PSRAM controller
over the asynchronous one) 800-1,100, APF bridge and video output about 1,000. MIRLO64 shows the practical ceiling: a full
design at 17,900-18,200 ALMs (97-98 %) closes timing on few seeds, and at 1,850 LABs the fitter fails by LAB count before the
ALM count. With the GPU estimate above the console comes to 21,100-25,700 ALMs (gpu-area.md, "Total").

### 8.3 Where the area can come from after the first version

Measured or estimated savings, in order of least harm (none is applied in the first version):

0. Done in round 2: the ISP's setup sequenced and narrowed (-280 ALMs, -4 DSP), the TSP back end's control in delay lines
   and its packed lerps (-36 ALMs). Round 4: the texel addressing's shared twiddle (-262). Next: the candidates' compares a
   stage earlier in the ISP (about -150), the interim command decoder's 384-bit buffer goes when the TA arrives (about
   -100), YUV converted once per pixel after the filter instead of in four decoders (about -280, gpu-area.md).
0b. DSP blocks, if the console runs short: offset colour flat per polygon (-4 DSP, about -40 ALMs; specular highlights
   lose their Gouraud gradient), Gouraud colours without perspective correction (no saving: they would still need
   weights), YUV in DSP blocks (the opposite trade: -267 ALMs, +12 DSP).
1. ISP at L = 2 (the triangle setup's rate dominates small triangles anyway; large triangles and many translucent layers slow
   down). Saving: 897 ALMs (measured).
2. TSP: palette and YUV bilinear at half rate, fog table only (no per-pixel fog), offset colour without its own
   interpolator (flat per polygon). 300-500 ALMs.
3. TA's per-triangle setup as a microcoded sequence on the TSP's or TA's single multiplier (no dedicated datapath). 200-400.
4. Modifier volumes cut (shadows disappear). 150-250.
5. Autosort cut (pre-sort only: translucency drawn in submission order; wrong in games that rely on autosort). Saving
   669 ALMs and 16 M10K (measured) less what a one-pass pre-sort then costs (the pre-sort built in 5.5b uses the
   autosort's layers and goes with them: 50-100 ALMs for a fragment stream to the TSP, estimate).
6. Outside the GPU: the AICA's DSP (reverb effects), the CPU's FPU double precision (already fp32), the MMU (not built).

## 9. Verification

`sim/gpu/tb_isp.cpp` (Verilator): a C++ model of the ISP's arithmetic (setup, edges, depth plane, float conversion, compare
modes, autosort order) is the specification; the testbench sends random tiles (random triangles of 1 to 1000 pixels across
the tile edges, random compare modes and depth-write disable, 0-60 opaque and 0-30 translucent triangles a tile), acts as a
TSP that takes each pass after a random delay (so the ISP must wait for the tag sets), and compares every pixel's tag and hit
of every pass and the "more layers" flag. The model itself is checked against exact arithmetic (5.8).

```
cd sim/gpu && make isp L=4 AUTOSORT=1 && ./build_isp_L4_A1/Visp_tile +seed=1 +tiles=60
```

Result: 30 seeds x 5 configurations (L = 2, 4, 8 with autosort; L = 4, 8 without), 60 tiles each: all pass; long runs
(1,100 tiles, and `+sparse=511`: one tile in 511 has triangles, so stale buffer entries meet a wrapped stamp) pass.
Triangles sometimes share a constant depth, so the equal-depth cases of the compare modes and of the autosort order occur.

`+chase=1` (2026-11-10) sends half of the triangles as a pair: one with a flat bottom edge, then one whose box starts on
that edge's row, in one of the three segments the first one's walk ends with. The second triangle's first segment is then
to a buffer word the first one has still to write, which is the rasteriser's wait (5.3); random scenes almost never
produce it (dropping any of the wait's three terms went unnoticed by 60-tile random runs and is caught by `+chase=1`).
30 seeds x 5 configurations pass.

`sim/gpu/tb_tsp.cpp`: the TSP back end against its model: 2,048 opaque writes, then 20,000 random pixels (all instructions,
blend factors, fog, offset, alpha test, a third of them on 8 pixels so that layers of one pixel follow each other closely),
then both colour buffers read back in all seven packing formats with and without dither: 5 seeds pass.

`sim/gpu/tb_tex.cpp` (`make tex`), `tb_tcache.cpp` (`make tcache`), `tb_front.cpp` (`make front`): the texel addressing
and decoding, the texel cache (random textures and quads, pairs of lines of one set, VQ, palettes with register accesses
in between, random memory latency; 6 seeds x 20,000 quads; one quad a clock once warm), the front end (6 seeds x 20,000
pixels) against `front_model.h`. `tb_gpu.cpp` (`make gpu`) runs `gpu_top` end to end: the testbench plays the TA (each
triangle's ISP command and TSP record from one float triangle with random u, v, colours, TSP and texture words; textures
in video memory), the expected frame from the ISP model's tags and 1/w through the front-end and back-end models: 24
seeds and a 60-tile run pass. Two renders in a row (the caches' invalidation) came later: the end of this section.

Round 4's mutations are scripted: `tools/gpu_mutate.sh` with `tools/gpu_mutations.txt` (texel cache 11, texel blocks 5,
front end 12, ISP 1, `gpu_top` 5): all caught but two in `gpu_top` -- dropping the wait for an empty TSP before a
translucent layer (the hazard needs a texel-cache miss on the previous layer's last pixel when the next layer starts
with the same pixel; the testbench never produced it, and the simulation's check that `tsp_shade` never holds a pixel
back would report it) and the caches' invalidation at a render's start (one render per test). Both are caught since
the testbench renders twice (the end of this section).

Three mutants were
equivalent and replaced (a square block's "along" rule, a shift whose difference is truncated away). Earlier rounds'
deliberate bugs, checked by hand: the hazard window shortened (ISP and TSP), a compare
mode's equality, the autosort key order, the "more layers" rule, the top-left bias, a slot freed early, the leading-zero
count, the stamp wrap without its sweep (depth and tag), a blend factor, the alpha test's equality, the colour buffer read a
stage late, the multiplication's 255 = 1 correction: all caught. (Wrapping a stamp earlier than 511 is not a bug: it only
sweeps more often.)

Round 6: `sim/gpu/tb_video.cpp` (`make video`, and `make video POL=0`) runs `gpu_video` against `video_model.h` on every
clock: random register sets (counts, blanking, sync widths, interlace, both pixel clocks, the four depths, line and pixel
doubling, modulus, the field modes, border, blanking bits) and random memory contents with a random latency (0-20) and
`ready` at 50 %, register writes in mid-frame, then seven directed modes with the console's usual settings (VGA in 565,
0888 and 888, 320 x 240 doubled, NTSC 480i and 240p, PAL) and a slow-memory case that must raise `underflow`: 300-1,500
configurations on several seeds, both `POL` settings, pass. `tb_gpu.cpp` now checks `gpu_top`'s video outputs (pixel
enable, syncs, blanking, RGB, the three interrupts) against the same model on every clock while rendering (a small video
mode reading static memory competes for the read channel), renders in all seven packing formats including 888 packed, with
a random K value, a random clip rectangle and either FB_W_SOF, and after the render points FB_R_SOF1 at the rendered frame
and compares what comes out of the video port with the expected picture: 40 seeds each of `+ta=1`, `+walker=1` and the
interim input pass, except seed 35 of `+ta=1`, which never finishes its render: the texel cache alternates between two
lines of one set (reads of 0x4cdce0 and 0x4ccce0) for ever. That is not the read-out's: it happens with the read-out
held off, and the tree before round 6 (`16794e5`) hangs the same way on seeds 30 and 182 of 240. **Fixed on
2026-11-10** (`30e3bc6`, section 5c: the set index is folded with address bit 11, so a quad never needs three lines of
one set; `sim/gpu/tcache_sets.cpp` checks that exhaustively, `make sets`). With the fix, seeds 1 to 240 pass in all three
modes (720 runs); `tools/soc_check.sh full` in the combined tree runs that sweep with a time limit on each run.

One flaw of the test itself was found by the sweep after the merge with round 6 (4 of 240 walker seeds and 3 of 240
interim seeds failed with a black picture and no byte different in memory): the testbench shortened the frame
(SPG_LOAD) for the read-out check while the line counter was already past the new last line; the counter compares
with equality, so it ran on to its 10-bit wrap and the read-out never started inside the test's window. The C++ model
did the same, so this is the registers' behaviour, not a difference; `tb_gpu` now waits for the counter to be inside
the new frame before it rewrites the registers (`380847a`).

The whole mutation list on the merged tree (2026-11-10): 165 of 167 caught; the two not caught are `gt_pass_drain` and
`gt_inval` (section 11.1: no test renders twice over the same record addresses).

With punch-through (later the same day; the list has the background plane's 16, punch-through's 28 and the clip
rectangle's four edges, 231 in all): **228 of 231 caught**. Not caught: the same two, and `gt_pt_drain_ao` (5.6). The
first run of this list did not catch `gt_wb_clip_xmax` either, which it had caught before: the scenes had changed and
no seed of its test had the clip's right edge inside a rendered tile any more. The testbench now renders the tiles
with the clip's corners (5e.3) and the list was run again whole.

With table fog (the same day; 31 more, 262 in all): the 31 new ones are caught, and the whole list was run again
because the testbench's scenes changed with the fog's random registers: **259 of 262 caught**. Not caught: the same three (`gt_pass_drain`, `gt_inval`, `gt_pt_drain_ao`).

With the ISP's buffers read through the RAMs' output registers (2026-11-10): seven mutations added (each of the wait's
three terms, the depth and candidate read address taken a stage late, a RAM left without its output register: 269 in the
list); the ISP's 23 were run again, all caught. `pt_commit_addr` now removes the punch-through pixel from the read
address itself.

Round 6's mutations (`tools/gpu_mutations.txt`, 50: sync generator 16, read-out 23, `gpu_top`'s arbiter 3 and write-back
8): all 50 caught.

**Two renders in a row** (2026-11-10). `tb_gpu +walker=1` without `+ta=1` renders a second time once the first frame
has compared equal. The texture memory is rewritten with other random bytes; the records start again up to twelve
blocks below the first render's last one, so that new records lie at addresses the first render used and old ones
stay above them; half as many tiles, the same registers. The second render also has what a random scene almost never
has:

* in half its tiles every translucent and punch-through triangle covers **one pixel** (on the tile's last row half
  the time, so that the pixel's answer from the alpha test comes after the tile has been swept), with two to six
  punch-through layers on it, which are entered in the translucent list as well (a layer whose record and texels the
  front end already has, right behind one it must fetch);
* one memory read in 32 takes 1,100 to 1,600 clocks. The read-out is off meanwhile (it would underflow, and does not
  matter here).

`ONERENDER=1` in the environment turns the second render off; `NO1PIX`, `NODUP` and `NOSLOW` turn off its parts. The
160 runs of the regression list have 80 second renders: 1,200 tiles, 592 with one-pixel layers, 76 one-pixel
punch-through passes that failed with a layer behind, 7,780 slow reads; all pass. Walker seeds 1 to 240 as
`tools/soc_check.sh full` runs them: all pass.

What it reaches, over walker seeds 1 to 40:

| Mutation | What it breaks | Seeds that fail | With `ONERENDER=1` |
|---|---|---|---|
| `gt_inval` | no invalidation at a render's start | 18 | none |
| `gt_pass_drain` | no wait for an empty TSP before a translucent layer or a punch-through pass | 24 | 22 |
| `gt_pass_drain_tr` (new) | the same, translucent layers only | 8 | none |
| `gt_pass_drain_pt` (new) | the same, punch-through passes only | 22 | 22 |
| `gt_pt_drain_ao` | the punch-through pass ends without the last pixel's answer | 5 | none |
| `fr_inval_sv` (new) | the front end's slots stay valid over a render's start | 13 | none |
| `tc_inval_top` (new) | the texel cache is not swept at a render's start | 10 | none |

So the three mutations that no test caught (`gt_pass_drain`, `gt_inval`, `gt_pt_drain_ao`) are caught. Of
`gt_pass_drain`, the punch-through half was within reach before: the walker's scenes with punch-through show it in
one render, but the mutation's test still ran the interim commands, which have no punch-through (it runs the walker
now). The translucent half needs the second render. `gt_pass_drain_tr`
is caught by `tsp_shade`'s simulation check that no pixel needed holding back, which stops the run without printing
FAIL: its test command looks at the exit status. Not added: the front end's `if (inval) hit1 <= 1'b0;`, which nothing
in `gpu_top` reaches (a render starts on an idle front end, so no pixel waits in its first stage during the sweep).

**Mutations that no longer applied.** Checking the list for this found eleven mutations whose old text was no longer
in the RTL: the region entries' flags and the YUV converter had rewritten the lines they named (`mv_ow_once`,
`mv_ow_empty`, `mv_ow_never`, `mv_ow_phase`, `olw_more_mask`, `gt_pt_hit`, `gt_ta_owner`, `gt_ta_release`,
`vw_fb_view`, `vw_fb_to_texture`, `vw_ta_view`). `gpu_mutate.sh` printed "pattern not found" for each and left it out
of its count, so **a run of the list after those two changes said nothing about these eleven, and its "caught N of M"
did not show it**. Their patterns are repaired and all eleven are caught. Two things keep it from happening again:
`tools/mut_patterns.py` checks that every mutation of the three lists (`mutations.txt`, `gpu_mutations.txt`,
`soc_mutations.txt`) applies, with unique names, and `tools/soc_check.sh` runs it; and the mutate scripts count the
mutations that did not apply or did not build, print them in their last line and exit non-zero.

The list has 412 mutations. The 131 whose test renders with the walker were run again with the second render:
all 131 caught (122 in the first run, which still had eight of the stale patterns and `gt_pass_drain_tr`'s first test
command; those nine in a second run).

## 10. Sources

Clean room. Read for behaviour and register/format names only; no code or tables copied.

* KallistiOS `kernel/arch/dreamcast/include/dc/pvr.h` (BSD licence): list order, OPB sizes (8/16/32 words), texture format
  bits (VQ, twiddled, stride, 1555/565/4444/YUV422/bump/pal4/pal8), modifier-volume modes, autosort on by default.
* Sega Retro, "Sega Dreamcast/Technical specifications": the CLX2's 32-element ISP array, 32 x 32 tiles, the tile buffer,
  TSP texture cache, VQ.
* multimedia.cx, "VQ case study: textures": 256-entry codebook of 2 x 2 blocks, 8 bytes an entry.
* Marcus Comstedt's Dreamcast pages and the dcemulation wiki: general knowledge of Holly's registers and the TA (from
  memory; to be re-read against them before the TA and TSP are written).
* Public descriptions of tile-based deferred rendering (PowerVR's own papers and patents on the ISP's per-tile hidden
  surface removal): the architecture of section 2.
* KallistiOS `kernel/arch/dreamcast/include/dc/pvr/pvr_regs.h` (BSD): the register offsets used by `gpu_top` (round 2).
* KallistiOS `kernel/arch/dreamcast/include/dc/pvr/pvr_header.h` (BSD, round 3): the bit fields of the polygon header's
  TSP instruction word (V size 2:0, U size 5:3, shading instruction 7:6, mipmap bias 11:8, super-sample 12, filter 14:13,
  clamp V/U 15/16, flip V/U 17/18, ignore texture alpha 19, use alpha 20, fog clamp 21, fog 23:22, accumulation-buffer
  selects 24/25, blend destination 28:26 and source 31:29), of the texture control word (address in 8-byte units 20:0 (24:0
  in the header's struct), stride 25, non-twiddled 26, pixel format 29:27, VQ 30, mipmap 31; the palette selector in 26:21
  for 4-bit and 26:25 for 8-bit textures, from `pvr.h`), and of the parameter control and ISP/TSP words (list type 26:24,
  strip end 28, colour format 5:4, texture 3, offset 2, Gouraud 1, 16-bit UV 0; depth compare 31:29, culling 28:27, depth
  write disable 26). `tsp_texel` and `tsp_texdec` follow them.
* Twiddled order (v in the even bits) and the YUV422 byte layout are taken from general descriptions and KallistiOS's texture
  conversion conventions; the YUV422 layout (U in the even texel's low byte, V in the odd one's) and the conversion's
  coefficients are to be checked on real hardware or against the CPU-side converters games ship.
* Round 4 (TSP front end): the record, plane, reciprocal, LOD and colour arithmetic are this design's own (no PowerVR2
  document describes its internals). The mipmap D-adjust field (TSP word 11:8) taken as a factor D/4 on the texel step,
  and the mip levels stored smallest first after a few bytes of padding (6 bytes for 16-bit textures, 3 for 8-bit and
  4-bit, 1 index byte for VQ) are from memory of public descriptions (KallistiOS's texture conventions and the dcemulation
  wiki) and **unconfirmed**. Vertex fog's factor as the offset colour's alpha: KallistiOS `pvr.h` (fog modes) and general
  descriptions; unconfirmed in detail.
* Round 4 (object-list walker): KallistiOS `kernel/arch/dreamcast/hardware/pvr/pvr_buffers.c` (BSD): the region array's
  control word (tile x << 2, y << 8, pre-sort << 29, last tile bit 31, a leading dummy tile with bit 28), six words a
  tile, an empty list as `0x80000000`; `pvr_regs.h`: ISP_START `0x014` (written `0xFFFFFFFF`), ISP_VERTBUF_ADDR `0x020`,
  ISP_TILEMAT_ADDR `0x02C`, FPU_PARAM_CFG `0x07C` (written `0x0027df77`: bit 21 taken as region type 2 -- the bit's
  meaning is from memory, unconfirmed). Bits 30 (depth kept) and 28 (no write-back): their meaning is from general
  descriptions of the region array, and what an entry with bit 30 does with the pixels it does not cover is this
  design's reading (5.5c).
* Round 5 (tile accelerator): KallistiOS `pvr.h`, `pvr_header.h`, `pvr_regs.h` (BSD): the parameter control word, the
  polygon, sprite and modifier-volume headers, the vertex layouts (`pvr_vertex_t` and its packed-colour, float-colour,
  intensity, 16-bit UV, sprite and modifier-volume variants: 32 or 64 bytes), end of list, user clip, the TA registers'
  offsets and TA_ALLOC_CTRL's fields; `pvr_buffers.c`: where software expects each list's object pointer blocks (list
  after list from TA_OL_BASE, tile after tile) and TA_NEXT_OPB_INIT after them. The arithmetic, the records and the
  micro-programmed datapath are this design's own. The points listed as unconfirmed in section 5f are from memory of
  public descriptions (Marcus Comstedt's pages, the dcemulation wiki) or plain guesses, and are marked as such.
* Round 6 (sync generator, read-out): KallistiOS `kernel/arch/dreamcast/hardware/video.c` and `pvr_regs.h` (BSD): the
  register offsets and what each video mode writes -- the mode table (VGA 640 x 480: 524 lines, 857 clocks, picture at
  x 172, y 40; NTSC interlaced: 524 / 857, x 164, y 18; PAL interlaced: 624 / 863, x 174, y 45), FB_R_CTRL (depth in
  3:2, bit 23 for VGA, bit 1 line double), FB_R_SIZE (words - 1, lines - 1 << 10, modulus << 20; interlaced: modulus one
  line + 1, half the lines, SOF2 one line after SOF1), SPG_CONTROL (`0x100`, `0x10` interlace, `0x40` NTSC, `0x80` PAL),
  VO_CONTROL (bit 8 pixel double, bit 3 blank), VO_STARTY with a field each. The pixel-enable scheme, the fetcher and
  the counters' structure are this design's own. Marcus Comstedt's register page could not be fetched this round (404):
  everything section 5g.6 lists is from memory.
* Not looked at: emulator sources (flycast, reicast, redream) and any Sega SDK document.
* MIRLO64 (same author): `docs/rdp.md`, `docs/psram.md`, `docs/mips.md` for the Pocket's measured memory figures and area
  ceiling. No code taken.

## 11. `gpu_top` (`rtl/gpu/gpu_top.sv`)

The GPU as one block for the combined CPU + GPU design: plain synchronous ports on the 100 MHz clock.

| Port | Signals | Protocol |
|---|---|---|
| Registers (Holly PVR area `0x005F8000-0x005F9FFF`) | `reg_we, reg_re, reg_addr[10:0]` (byte offset 12:2), `reg_wdata[31:0]`, `reg_rdata[31:0]` | 32-bit; the read data one clock after `reg_re`. `0x000-0x7FF` read back what was written (ID `0x17FD11DB` and REVISION `0x11` constant, SYNC_STATUS live: line 9:0, H-blank 12, V-blank 13 in this version); `0x1000-0x1FFF` the palette RAM (now inside the TSP front end; a register access to it while a palette texture is being looked up replays that quad). Used by the hardware: STARTRENDER (0x014, a write starts the object-list walker), REGION_BASE (0x02C), FPU_PARAM_CFG
(0x07C, bit 21: region array type 2), FB_W_CTRL, FB_W_LINESTRIDE, FB_W_SOF1, ISP_BACKGND_D, ISP_BACKGND_T and PARAM_BASE (the background plane, 5e.4), FPU_SHAD_SCALE (0x074: the modifier volumes' shadow, 5.7), ISP_FEED_CFG (0x098, bit 0: pre-sorted translucency with five-word region entries, 5.5b), FOG_COL_RAM, FOG_COL_VERT, FOG_DENSITY and FOG_TABLE (0x200-0x3FC, also kept in a RAM of the front end), TEXT_CONTROL (stride), PAL_RAM_CTRL, PT_ALPHA_REF, the SPG registers, BORDER_COLOR. The interim shading registers 0x7F8/0x7FC of round 2 are gone. The offsets follow KallistiOS's `pvr_regs.h`. |
| TA FIFO area (`0x10000000-`) | `ta_valid, ta_ready, ta_area[1:0], ta_data[63:0], ta_last` | 64-bit beats of a store-queue / DMA burst, `ta_last` on the last. Round 5: area 0 (polygon) goes to the tile accelerator, 32 bytes a parameter, whatever `ta_last` says (section 5f); area 1 is the YUV converter's (section 5h: a beat is taken when its texture words are written, and must stay on the port until then); area 2 is accepted and dropped; area 3 is dropped too unless the simulation parameter `INTERIM` is 1, when a burst on it is one ISP command in the interim format of the file's header (6 beats at most); bursts on the other areas are taken and dropped. `ta_ready` is low while the object-list walker renders (round 4). |
| Video memory, read | `vm_rd_req, vm_rd_addr[22:3], vm_rd_burst, vm_rd_v32; vm_rd_ready; vm_rd_valid, vm_rd_data[63:0], vm_rd_last` | as `sh4_top`'s read channel (docs/cpu.md 3.6), 8-byte aligned in the 8 MiB, in the view `vm_rd_v32` says (1 = the 32-bit view: everything but texture reads; section 6); one request at a time, `vm_rd_last` on its last beat. Shared (round 4) by the object-list walker (region entries as single beats, list blocks and ISP records as bursts) and the TSP front end (first): parameter records (bursts of four beats, 32-byte aligned), texel lines (bursts, 32-byte aligned) and VQ code-book entries (single beats). |
| Video memory, write | `vm_wr_req, vm_wr_addr[22:3], vm_wr_data[63:0], vm_wr_be[7:0], vm_wr_burst, vm_wr_last, vm_wr_v32; vm_wr_ready` | as `sh4_top`'s write channel: one beat per `vm_wr_ready`, bursts of four beats (32 bytes), in order; `vm_wr_v32` = the address is in the 32-bit view (the TA's output, the frame buffer unless FB_W_SOF has bit 24). |
| Interrupts | `irq_render_done, irq_list_end[4:0], irq_yuv, irq_vblank_in, irq_vblank_out, irq_hblank` | one-clock pulses; `irq_yuv` when the YUV converter has written a frame's last macroblock (section 5h); round 5: `irq_list_end[l]` when the TA has closed list l (0 opaque, 1 opaque modifier volume, 2 translucent, 3 translucent modifier volume, 4 punch-through). |
| Video | `vid_ce, vid_hs, vid_vs, vid_de, vid_rgb[23:0], vid_field, vid_il` | round 6 (section 5g): `vid_ce` is the pixel enable, 27 or 13.5 in 100 clocks (FB_R_CTRL bit 23), 3-4 or 7-8 clocks apart; every video output changes only with it. Syncs active high, `vid_de` = not blanked, `vid_field` the field shown (0 when not interlaced), `vid_il` SPG_CONTROL's interlace bit. The picture is the frame buffer inside the VO_STARTX / VO_STARTY window, the border colour around it, black while blanked. |

Parameters: `L` (ISP pixels a clock, 4), `AUTOSORT` (1), `YUV` (round 4: the texel decoders' YUV conversion, 1 logic, 0 DSP
blocks), `INTERIM` (round 5, new, default 0: 1 keeps the interim ISP commands on area 3, for the tile-centric simulations
only). The tag of an interim TRI command is the address of the triangle's TSP record in 32-byte units (section 5d): the
testbench (and later the TA) writes the record to video memory.

Inside, besides the ISP and the TSP back end: the register RAM (512 words), the interim command decoder, a tile sequencer
(it reads each finished pass's tags and 1/w, L pixels a read, and offers them to the TSP front end one a clock; pixels
without a tag in the opaque pass are the background plane's, 5e.4; a translucent or punch-through layer starts only once
the TSP is empty, a punch-through layer also ends on an empty TSP and its alpha answers go back to the ISP (5.6),
and a render's first pass starts on an idle front end, which then forgets the previous render's parameters and texels),
the TSP front end (`tsp_front`, sections 5c and 5d, with the palette RAM),
the write-back (each finished tile packed by FB_W_CTRL into 64-bit beats, a 16-beat queue in block RAM, bursts of four to
FB_W_SOF1 or FB_W_SOF2 with FB_W_LINESTRIDE, inside FB_X_CLIP / FB_Y_CLIP), and the
sync generator with the frame-buffer read-out (`gpu_video`, section 5g). `sim/gpu/tb_gpu.cpp` runs it end to end against the models (random tiles of opaque and translucent
triangles with their TSP records and textures, every pack mode, dither, random latency and stalls of the video memory): 24
seeds pass.

**Round 6 changes to this interface** (sync generator, read-out, write formats):

* Ports added: `vid_field`, `vid_il` (outputs). None removed or resized. `vid_ce` is no longer one clock in four: it
  follows FB_R_CTRL bit 23 (section 5g.2), and after reset it is 13.5 MHz with the console's NTSC line and frame lengths
  (858 x 263) instead of 800 x 525; the "zero means VGA" defaults of the interim sync generator are gone.
* The read channel has a third user, the read-out: bursts of four beats at any 8-byte address of the frame buffer,
  first in line when its FIFO is under a quarter, last otherwise (section 5g.5). The memory side sees nothing new.
* `irq_vblank_in`, `irq_vblank_out`, `irq_hblank` follow SPG_VBLANK_INT and SPG_HBLANK_INT (with its modes); they come
  in the clock of a `vid_ce`.
* SPG_STATUS (`0x10C`) has the layout of section 5g.1 (the interim one had no field, blank and sync bits).
* Registers newly used: VO_BORDER_COL's use is unchanged; FB_R_CTRL, FB_R_SOF1/2, FB_R_SIZE, SPG_CONTROL, SPG_WIDTH,
  VO_CONTROL, VO_STARTX, VO_STARTY; on the write side FB_W_SOF2, FB_X_CLIP, FB_Y_CLIP, SCALER_CTL bits 17 / 18.
* **FB_X_CLIP and FB_Y_CLIP now gate the write-back** (byte enables): they are 0 after reset, so software (or a test)
  must write them before a render shows more than pixel (0, 0).
* The write-back writes 888 packed as three bytes a pixel (it was written as 0888): 96 bytes a tile row, 12 beats, the
  row's last burst reaching into the next tile's bytes with their byte enables as the clip says (the same bytes are
  written again by that tile). The top byte of 0888 is FB_W_CTRL's K value (it was all ones or zeros by bit 15).
* The write channel's beats of the write-back now carry byte enables (they were always `0xFF`).
* Files added: `rtl/gpu/gpu_spg.sv`, `rtl/gpu/gpu_fbread.sv`, `rtl/gpu/gpu_video.sv`.

**Round 5 changes to this interface** (for whoever instantiates `gpu_top`):

* No port added, removed or resized. New parameter `INTERIM` (default 0; the chip is built with 0).
* The TA port's area 0 is now consumed by the tile accelerator: `ta_ready` for area 0 is the TA's (low while it works
  on a parameter: 120-140 clocks after a vertex that completes a triangle, plus the list sweeps). `ta_ready` depends
  on `ta_area` combinationally (one multiplexer), as it already depended on nothing else of the port.
* New registers: TA_OL_BASE `0x124`, TA_ISP_BASE `0x128`, TA_OL_LIMIT `0x12C`, TA_ISP_LIMIT `0x130`, TA_NEXT_OPB `0x134`
  and TA_ITP_CURRENT `0x138` (read only), TA_GLOB_TILE_CLIP `0x13C`, TA_ALLOC_CTRL `0x140`, TA_LIST_INIT `0x144`,
  TA_LIST_CONT `0x160`, TA_NEXT_OPB_INIT `0x164`.
* The video memory write channel now also carries the TA's writes: single beats with four byte enables (an object-list
  word) and bursts of four full beats (a record's quarter), besides the write-back's bursts. The owner changes only
  between bursts.
* `irq_list_end[4:0]` now pulses.
* Private formats: unchanged (object-list entries, ISP record, TSP record: sections 5e, 4.3, 5d). The record number in
  a list entry is the record's address / 128; the walker and `isp_tile`, `tsp_front` were not touched.
* Files added: `rtl/gpu/gpu_ta.sv`, `rtl/gpu/gpu_ta_pkg.sv` (generated; the package must be compiled first).

### 11.1 2026-11-10: timing and area inside `dc_top` (branch `gpu-opt`)

**What changed at `gpu_top`'s boundary: nothing in the ports, nothing in the record or list formats in video memory, no
latency of any block.** Two things differ in how `gpu_top` builds its blocks:

- **the parameter `YUV` now defaults to 3** (was 1): the texel decoders take the YUV products from two 256-word tables in
  block RAM (2 M10K a decoder standalone) instead of shift-and-add logic. Same results bit for
  bit (the tables hold the model's products); `YUV = 1` (logic) and `YUV = 0` (DSP blocks) remain.
- **`tsp_shade` is built with `HOLD = 0`**: the back end's same-pixel hold (a pixel waits while the same pixel of the tile
  is still in the blend stages) is never needed behind `gpu_top`'s sequencer, which hands a layer over only once the TSP
  is empty and never repeats a pixel within a layer. The block's default stays `HOLD = 1`, which is what its own testbench runs; `HOLD = 0` is checked only end to end,
  by `tb_gpu`.

The numbers are in docs/gpu-area.md ("2026-11-10") for the blocks alone and docs/soc.md 6.9 for the combined design. The
changes, by block (every one bit-exact against the block's model; mutations in `tools/gpu_mutations.txt`):

| Block | Change | Why |
|---|---|---|
| `isp_tile` | The depth and autosort compares start at the buffers' registered outputs; the 32-bit key compares are made in three parts and joined a stage later; the tag read-out registers both sets' words straight from the RAM and picks the set behind | The buffer's read data crossed a set select before the compare (candidate RAM -> `s4_gtp`); the tag select sat between the RAM and its output register |
| `isp_tile` (2026-11-10) | The depth and candidate buffers are read through the block RAM's output register (`gpu_sdpram` `OREG = 1`), the address taken a stage earlier (5.3); the wait at a triangle's start covers three segments | RAM (2.9 ns from the clock to the word) -> stamp check -> three-part compare -> `s4_bet`, `s4_dok` failed in two seeds of six with the table fog; with the change `dc_top` closes on six of six (docs/soc.md 6.14) and `isp_tile` is 62 ALMs smaller |
| `tsp_shade` | `HOLD` parameter; the colour buffer's two sets registered straight from the RAM, the set picked behind (same latency: the register existed) | RAM -> select -> blend was the back end's longest path in `dc_top` |
| `tsp_texel` | The twiddle controls and the row multiply's operands come from registers a stage early; the fold (clamp, repeat, mirror) works on masks registered with the coordinate (`um0`, `vm0` = 2 * size - 1) instead of the size decoded in the stage; the mip offset's register is kept out of shift-register inference | `vsz0 -> w1` was the GPU's worst path; the mip offset had been merged into the shared delay-line RAM on the far side of the device |
| `tsp_texdec` | YUV products from tables (`YUV = 3`) | area: 220 -> 160 ALMs a decoder (standalone) |
| `tsp_tcache` | What is left to fill after the line (or code book entry) being read is worked out while the request waits (`mnx`, `cnx`, `mset`) instead of on the last beat | `fkc -> busy` compared four 20-bit addresses and then chose the next texel, in one clock |
| `tsp_front` | The mip level is made a stage earlier (stage 7, from a small second parameter RAM written with the constants folded in) and the bilinear half texel goes inside the U, V sum of stage 8, so stage 9 is a shift and a saturate; the colours are registered before the texel cache; one delay line less | level -> shift -> half texel subtract -> saturate was a chain in one clock |
| `tsp_front` (with the tile accelerator in the design) | The parameter look-up compares the tag being offered and keeps hit and slot as registers (set by the fill's end, cleared by a sweep); the level's sum is registered, its buffer and the logarithm read a clock sooner, with a copy of the sum's K (record word 4) in a small buffer of its own (+1 M10K) | `tag1` -> eight tag compares -> `in_ready` / fetch state, and level buffer -> sum -> clamp -> half-texel decode, were the front end's tightest paths in `dc_top` with the tile accelerator (+0.09..+0.12 ns) |

The U, V sum now follows the model's unwrapped subtraction also at the ends of the 26-bit range (`wrapped()` in
tsp_front.sv); `sim/gpu/tb_front.cpp` has `+edge=N` (default 8: one triangle in N with coordinates at the ends of the
range) to reach it.

Not changed, and seen while testing (a second render came later, section 9, and catches both): the mutations
`gt_pass_drain` and `gt_inval` (`gpu_top`) are not caught by
`tb_gpu`, before or after these changes. No test renders twice with changed records at the same addresses, so the valid
bits of the front end's parameter slots after a sweep (`sv[i] &&` in the look-up) are not exercised either. `tb_front`
did not notice a level sum taking K a stage late (its K rarely changes between neighbouring pixels); `tb_gpu +ta=1`
seeds 10-12 do, and the mutation `fr_k_stage` runs those.

**Area round of 2026-11-10 (after the tile accelerator; ports, formats and results unchanged, all bit-exact):**

- `gpu_ta`: the micro-program is a block RAM (2 M10K more in `gpu_top`; its output register is the micro-word
  register, so no clock is added) and the normaliser and the fix shifter are one shifter (section 5f).
- `gpu_top`'s tile sequencer: the two-entry queue of tag words read from the ISP (2 x 232 bits at L = 4, part of it
  inferred as a RAM) is one register. The second word waits at the ISP's read port: `tsp_addr` repeats the last address
  read until the next read, the port's two-stage pipeline then holds that word (`tw_pend`), and the set is not released
  while a word waits there. At most two words are out at a time, as before, so the render rate does not change
  (measured: within 0.1 % over seeds 1..20 in the three modes of `tb_gpu`). `isp_tile` is untouched: it only needs its
  tag RAM of the set being read not written, which was already the rule until `tsp_release`.
- `tb_gpu`'s read-out check after the render compared a picture that the sync generator armed while the testbench was
  still rewriting the read-out's registers (the model takes FB_R_SOF at the line event, the read-out when its last
  burst has ended, and no memory is served during those writes). It showed on walker seed 6 when the render's length
  moved by 183 clocks; the RTL of before fails the old check the same way with a delay inserted at that point. The
  check now starts with the first picture armed after the writes; it still requires two complete pictures.

