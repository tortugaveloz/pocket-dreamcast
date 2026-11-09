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
  the PowerVR2's own format, the background plane, is converted at the start of a render.
* Kept in the first version: opaque, punch-through and translucent lists, autosort and pre-sort, modifier volumes (cheap
  shadow, two-volume polygons), all texture formats but bump, VQ, twiddled/stride/palette, mipmaps, bilinear filtering,
  perspective-correct Gouraud colour, offset colour, table and vertex fog, all blend modes, the YUV converter.
  **Deferred** (rare in games; each one the user's decision, section 3): bump mapping, trilinear filtering (bilinear on the
  nearest mip level until then), anisotropic filtering, the secondary accumulation buffer, the frame-buffer scaler
  (super-sampling, flicker filter), the 16 x 16 tile mode.
* **Built and measured** (gpu-area.md, round 2): the ISP (setup, 4 pixels a clock, depth test, autosort, tag buffers):
  2,705 ALMs, 2 DSP, 29 M10K; the TSP back end (bilinear filter, shading instruction, offset, fog, alpha test, blending,
  colour buffers, write-back packing): 712 ALMs, 20 DSP, 14 M10K; **`gpu_top`** (both, with the registers, palette RAM,
  interim command input, tile sequencer, write-back to video memory and sync generator, section 11): **3,665 ALMs, 23 DSP,
  54 M10K, closes 100 MHz on both seeds** (commit `a37a01b`, the checkpoint for the combined CPU + GPU fit).
* Round 3: the texel addressing (1,019 ALMs, 2 DSP) and decoding (152 ALMs, 3 DSP) of the TSP front end are built and
  close 100 MHz standalone; not yet in `gpu_top` (section 5c).
* **Area (section 8): the complete GPU is estimated at 8,700-10,900 ALMs, 34-40 DSP, 89-109 M10K. With the CPU's current
  5,500-6,500 and the rest of the console, about 20,300-25,500 ALMs against a practical ceiling of about 18,000: it does not
  fit yet** (2,300-6,500 too many); section 8.3 lists where the rest can come from. DSP blocks and block RAM fit.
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
| Punch-through list | common (foliage, fences, text) | kept; the ISP asks the TSP for the alpha (section 5.6) |
| Translucent autosort | the default of the Kamui library and of KallistiOS; most games | kept (measured) |
| Translucent pre-sort | some games | kept: one pass, fragments in submission order (cheaper than autosort) |
| Modifier volumes, cheap shadow | many (character shadows) | kept: two bits a pixel, estimate 150-250 ALMs |
| Two-volume polygons (second parameter set) | few | kept with modifier volumes (the TSP reads the second set) |
| Texture formats 1555/565/4444, twiddled, stride, mipmaps | every game | kept |
| VQ textures | very common in Sega's own games | kept (codebook cache) |
| 4/8-bit palette textures | common | kept; bilinear on palette textures at half rate |
| YUV422 textures, YUV converter | FMV (Sofdec) in many games | kept |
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

### 4.5 The TSP at one pixel a clock

Per pixel: tag -> parameter (a small cache by tag: neighbouring pixels share their polygon), plane evaluation of U/W, V/W,
1/W and 8 colour channels (incremental, the pixels come in tile order), one reciprocal (table + one Newton step, 2 DSP),
U and V (2 DSP), texture address (wrap/clamp/flip, mip level, twiddle = bit interleave, VQ index and codebook, palette),
a four-bank texture cache (the 2 x 2 texels of a bilinear sample from four banks by the parity of u and v: a twiddled 2 x 2
block is one 8-byte word), texel decode, bilinear filter, shading instruction, fog, blending into the tile colour buffer. The back end from the filter on is built (section 5b: 748 ALMs, 20 DSP, 13 M10K); the
front end (parameter cache to texel decode) is estimated at 1,800-2,800 ALMs, 8-12 DSP, 25-35 M10K. Its rate depends on the
texture cache: a miss fetches a 32-byte line (8 words of the 32-bit PSRAM pair: about 15 clocks at the measured burst efficiency).

## 5. The ISP as built (`rtl/gpu/isp_tile.sv`)

### 5.1 Interface

A command stream (`in_valid/in_ready`, in order): `TILE` (tile column and row, background depth), `PASS` (opaque, or a
translucent layer; first layer of the tile), `TRI` (one record), `END` (the pass is complete). At the end of a pass,
`done_*` pulses with the set the pass was written to and, for a translucent pass, whether another layer exists. The TSP then
reads that set (`tsp_set`, `tsp_addr`: L pixels a read, one clock of latency: tag and hit per pixel) and gives it back with
`tsp_release`. The ISP works on the other set meanwhile; a `PASS` waits for its set to be free.

### 5.2 Per-tile setup

Sequenced on the registers that took the command (P0), one triangle at a time: c0 the three comparisons of x and of y,
c1 the covered pixel range, c2 the clamp to the tile, then five sums of two products, one a clock, on two 21 x 22 multipliers
(2 DSP blocks): the three edges, then the depth plane's low and high halves (dzx, dzy split at bit 17). The record for the
walker (RO) is built in place; the next triangle's products start when the walker has taken it, so a triangle-tile pair
costs at least about 9 clocks (the first version's five-stage pipeline: about 5; it cost 280 ALMs, 1,100 registers and 4 DSP
blocks more). The box: (covered pixel columns `(min + 7) >> 4 .. (max - 8) >> 4`, pixel centres at
16 i + 8 sixteenths), clamped to the tile and aligned to L; the edge coefficients (a = y_a - y_b, b = x_b - x_a); the
differences from the box's first sample to the vertices. Then four sums of two products (three edges, depth), one a clock
with the bias (top-left rule) and z0 as a third addend. An edge value is saturated to +-2^33 (beyond that it has one
sign over the whole tile); the depth is kept **modulo 2^35**, here and in the lanes: the depth of a covered pixel is within
[0, 2^32], so modular arithmetic gives it exactly, and the lanes need 35 bits instead of 42. Empty pairs (box outside the
tile) are dropped at c2.

### 5.3 Rasteriser

A walker visits the box's segments of L pixels, one a clock, left to right on even rows of the box and right to left on
odd ones (no row-start values to keep), adding the steps to the edge and depth values. S1 computes per lane the three edge
signs and the depth (`seg + i * step`), clamped to [0, 2^32); S2 counts the depth's leading zeros, and the buffers' read
address is taken at its end; S3 makes the float (exponent `ze - lz`, 23 bits of mantissa) while the buffers' words arrive,
checks their stamps and picks the background depth for stale entries; S4 compares and writes. A segment whose buffer word is
still to be written by one of the two segments ahead of it waits (only at the start of a triangle that overlaps the previous
one's last segments).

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

### 5.6 Not yet built in the ISP

* **Punch-through**: the pass's fragments that pass the depth test go to the TSP for the alpha test, which answers with a
  mask; the ISP then writes depth and tag of the passing ones. Estimate +100-200 ALMs (a fragment FIFO, the answer path).
* **Modifier volumes**: a 2-bit counter per pixel in the tag word (spare bits), toggled by each volume triangle in front of
  the opaque depth; include/exclude at the volume's last polygon. Estimate +150-250 ALMs.
* **Pre-sort translucency**: one pass, a fragment stream (pixel, tag) to the TSP in submission order. Estimate +50-100 ALMs.
* The **object-list walker** (region array, OPB chains, records) that feeds the command stream: estimate 300-400 ALMs.

### 5.7 Precision

The model (`sim/gpu/tb_isp.cpp`) is checked against ideal arithmetic: a jittered mesh of triangles sharing edges covers every
pixel exactly once (top-left rule); over 2,000 random triangles the stored 1/w is within 1.2e-7 of the triangle's largest 1/w
of the exact plane through the rounded vertices. A triangle whose 1/w changes by more than twice its largest value per pixel
(a sliver of an almost edge-on plane, under half a pixel thick across the gradient) gets its slope clamped: its few pixels
take a wrong depth (1.2 % of the random triangles of that test, far fewer in real scenes, where such slivers are rare).

## 5c. The TSP front end, first part (`rtl/gpu/tsp_texel.sv`, round 3)

`tsp_texel` turns the integer texel coordinates of a bilinear quad's top-left texel into the four texels' video-memory
addresses, a quad a clock, in five stages: the inputs registered; wrap, clamp (TSP word bits 16/15) or flip (18/17) in each
direction; the index (twiddled: Morton order with v in the even bits inside the smaller side's square blocks, the blocks one
after the other; non-twiddled: row-major with the width or TEXT_CONTROL's stride); its two parts added; the byte address from
the texture control word's base and a mip-level offset given by the caller (16-bit texels 2 bytes, 8-bit palette 1, 4-bit
palette half a byte with the low nibble first; VQ: the index byte of the 2 x 2 block at base + 2048, with the texel's place
in the block for the code-book read that follows). `tsp_texdec` turns one texel into ARGB8888 in three stages (1555, 565,
4444 with the bits repeated; YUV422 from the texel and its pair; palette entries in PAL_RAM_CTRL's format; bump maps opaque
white until they are built). Both are checked against models written from these definitions (`sim/gpu/tb_tex.cpp`,
`make tex`: 5 x 100,000 random cases each). Not built yet: the texel cache between them (reading video memory, the VQ code
book and the palette RAM), the parameter fetch, the attribute planes and 1/w, the mip level.

## 5b. The TSP back end as built (`rtl/gpu/tsp_shade.sv`)

One pixel a clock: four texels (ARGB8888, already decoded) and the bilinear fractions, base and offset colours, the fog
factor, the polygon's instruction and blend modes. 13 stages, each multiplication alone in its stage: filter along u, along
v; the texture/shading instruction (decal, modulate, decal alpha, modulate alpha; texture off: the base colour; ignore
texture alpha; use alpha); the offset colour (saturating); fog (`col + (fog - col) * f`); the alpha test; the blend factors
(zero, one, other colour, inverse, source alpha, inverse, destination alpha, inverse) and the saturated sum into one of the two
32 x 32 colour buffers (one being shaded while the write-back reads the other). The write-back port reads a buffer a pixel a
clock and packs it: 0555 (K bit), 565, 4444, 1555 (alpha threshold), 888, 0888, 8888, with a 4 x 4 ordered dither for the
16-bit formats. Arithmetic: `lerp(a, b, f) = a + (((b - a) f + 128) >> 8)`; an alpha or factor of 255 is exactly 1
(`f + f[7]`). The PowerVR2's own rounding is not documented; this is the specification of this design (the model in
`sim/gpu/tb_tsp.cpp`). The colour buffer is read 5 stages before it is written; a pixel still in those stages holds the
input back. Products that share a factor (filter, fog) are made two at a time in one multiplication, because Quartus gives
every inferred multiplication its own DSP block: 20 DSP blocks (27 without). The control fields each stage needs (base
and offset colours, modes, the pixel's address for the colour buffer's read and write) travel in delay lines in block RAM
(`gpu_delay`: a 16-entry circular buffer read N - 1 entries behind the write; the pipeline never stops, so it is exactly N
registers): 200 registers fewer, one more M10K, 15 ALMs fewer.

## 6. Memory map (video memory, 8 MiB)

The PowerVR2's view is kept: the 64-bit area (`0x0400_0000`, linear for textures and the TA's output) and the 32-bit area
(`0x0500_0000`, two 4 MiB banks side by side) are one 8 MiB array; a 32-bit-area address maps to the 64-bit area by
`a64 = ((a32 & 0x3FFFFC) << 1) | ((a32 >> 20) & 4) | (a32 & 3)` (the two banks interleave by 32-bit word in the 64-bit area).
That is a fixed permutation of address bits in the memory controller.

Where it lives on the Pocket (proposal):

| Contents | Size | Device |
|---|---|---|
| Video memory (textures, frame buffers, TA records and lists) | 8 MiB | PSRAM pair (cram0 + cram1 as one 32-bit memory, synchronous bursts) |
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
| ISP (setup, L = 4, autosort, buffers) | 2,705 | 2 | 29 | **measured**, closes 100 MHz |
| TSP back end (filter, instruction, offset, fog, alpha test, blend, colour buffers, packing) | 712 | 20 | 14 | **measured**, closes 100 MHz |
| `gpu_top`: the two above with registers, palette, interim command input, sequencer, write-back, SPG | 3,665 | 23 | 54 | **measured**, closes 100 MHz |
| ISP additions: punch-through, modifier volumes, pre-sort | 300-550 | 0 | 0-2 | estimate |
| Object-list walker, record fetch | 300-400 | 0 | 2 | estimate |
| TA (FIFO, parser, conversions, per-triangle setup, binning) | 1,000-1,700 | 2-3 | 6-10 | estimate |
| TSP front end (parameter cache, attributes, 1/w, texture address, cache, texel decode) | 1,800-2,800 | 8-12 | 25-35 | estimate |
| SPG and frame-buffer read-out | 300-450 | 0 | 2-4 | estimate |
| Registers, palette RAM, fog table | 300-450 | 0 | 5-6 | estimate |
| YUV converter | 150-250 | 1-2 | 1 | estimate |
| Write-back address generator, video-memory ports and arbitration | 400-550 | 0 | 2 | estimate |

### 8.2 Against the device

GPU total (gpu-area.md): 7,500-9,900 ALMs, 34-40 DSP, 89-109 M10K, of which 3,665 ALMs, 23 DSP and 54 M10K are measured
(`gpu_top`). The chip-level estimate: CPU 5,500 (FIPR/FTRV serial on the FMA unit) to 6,490 (parallel dot unit), intermediate fits,
AICA (ARM7 1,500-2,000, 64 channels 1,000-1,500, DSP 800-1,000), Holly's system side (bus, DMA, interrupts, GD-ROM, Maple)
1,000-1,500, memory controllers (SDRAM + synchronous PSRAM: MIRLO64 measured +389 ALMs for the synchronous PSRAM controller
over the asynchronous one) 800-1,100, APF bridge and video output about 1,000. MIRLO64 shows the practical ceiling: a full
design at 17,900-18,200 ALMs (97-98 %) closes timing on few seeds, and at 1,850 LABs the fitter fails by LAB count before the
ALM count. With the GPU estimate above the console comes to 19,100-24,500 ALMs (gpu-area.md, "Total").

### 8.3 Where the area can come from after the first version

Measured or estimated savings, in order of least harm (none is applied in the first version):

0. Done in round 2: the ISP's setup sequenced and narrowed (-280 ALMs, -4 DSP), the TSP back end's control in delay lines
   and its packed lerps (-36 ALMs). Next: the candidates' compares a stage earlier in the ISP (about -150), the interim
   command decoder's 384-bit buffer goes when the TA arrives (about -100).
1. ISP at L = 2 (the triangle setup's rate dominates small triangles anyway; large triangles and many translucent layers slow
   down). Saving: 897 ALMs (measured).
2. TSP: palette and YUV bilinear at half rate, fog table only (no per-pixel fog), offset colour without its own
   interpolator (flat per polygon). 300-500 ALMs.
3. TA's per-triangle setup as a microcoded sequence on the TSP's or TA's single multiplier (no dedicated datapath). 200-400.
4. Modifier volumes cut (shadows disappear). 150-250.
5. Autosort cut (pre-sort only: translucency drawn in submission order; wrong in games that rely on autosort). Saving
   669 ALMs and 16 M10K (measured).
6. Outside the GPU: the AICA's DSP (reverb effects), the CPU's FPU double precision (already fp32), the MMU (not built).

## 9. Verification

`sim/gpu/tb_isp.cpp` (Verilator): a C++ model of the ISP's arithmetic (setup, edges, depth plane, float conversion, compare
modes, autosort order) is the specification; the testbench sends random tiles (random triangles of 1 to 1000 pixels across
the tile edges, random compare modes and depth-write disable, 0-60 opaque and 0-30 translucent triangles a tile), acts as a
TSP that takes each pass after a random delay (so the ISP must wait for the tag sets), and compares every pixel's tag and hit
of every pass and the "more layers" flag. The model itself is checked against exact arithmetic (5.7).

```
cd sim/gpu && make isp L=4 AUTOSORT=1 && ./build_isp_L4_A1/Visp_tile +seed=1 +tiles=60
```

Result: 30 seeds x 5 configurations (L = 2, 4, 8 with autosort; L = 4, 8 without), 60 tiles each: all pass; long runs
(1,100 tiles, and `+sparse=511`: one tile in 511 has triangles, so stale buffer entries meet a wrapped stamp) pass.
Triangles sometimes share a constant depth, so the equal-depth cases of the compare modes and of the autosort order occur.

`sim/gpu/tb_tsp.cpp`: the TSP back end against its model: 2,048 opaque writes, then 20,000 random pixels (all instructions,
blend factors, fog, offset, alpha test, a third of them on 8 pixels so that layers of one pixel follow each other closely),
then both colour buffers read back in all seven packing formats with and without dither: 5 seeds pass.

Deliberate bugs (mutations) the tests must catch, checked by hand: the hazard window shortened (ISP and TSP), a compare
mode's equality, the autosort key order, the "more layers" rule, the top-left bias, a slot freed early, the leading-zero
count, the stamp wrap without its sweep (depth and tag), a blend factor, the alpha test's equality, the colour buffer read a
stage late, the multiplication's 255 = 1 correction: all caught. (Wrapping a stamp earlier than 511 is not a bug: it only
sweeps more often.)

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
* Not looked at: emulator sources (flycast, reicast, redream) and any Sega SDK document.
* MIRLO64 (same author): `docs/rdp.md`, `docs/psram.md`, `docs/mips.md` for the Pocket's measured memory figures and area
  ceiling. No code taken.

## 11. `gpu_top` (`rtl/gpu/gpu_top.sv`)

The GPU as one block for the combined CPU + GPU design: plain synchronous ports on the 100 MHz clock.

| Port | Signals | Protocol |
|---|---|---|
| Registers (Holly PVR area `0x005F8000-0x005F9FFF`) | `reg_we, reg_re, reg_addr[10:0]` (byte offset 12:2), `reg_wdata[31:0]`, `reg_rdata[31:0]` | 32-bit; the read data one clock after `reg_re`. `0x000-0x7FF` read back what was written (ID `0x17FD11DB` and REVISION `0x11` constant, SYNC_STATUS live: line 9:0, H-blank 12, V-blank 13 in this version); `0x1000-0x1FFF` the palette RAM. The offsets follow KallistiOS's `pvr_regs.h`. |
| TA FIFO area (`0x10000000-`) | `ta_valid, ta_ready, ta_area[1:0], ta_data[63:0], ta_last` | 64-bit beats of a store-queue / DMA burst, `ta_last` on the last. Until the TA is built, a burst on area 3 is one ISP command in the interim format of the file's header (6 beats at most); bursts on the other areas are taken and dropped. |
| Video memory, read | `vm_rd_req, vm_rd_addr[22:3], vm_rd_burst; vm_rd_ready; vm_rd_valid, vm_rd_data[63:0], vm_rd_last` | as `sh4_top`'s read channel (docs/cpu.md 3.6), 8-byte aligned in the 8 MiB 64-bit view. Unused until the object-list walker and the TSP front end exist. |
| Video memory, write | `vm_wr_req, vm_wr_addr[22:3], vm_wr_data[63:0], vm_wr_be[7:0], vm_wr_burst, vm_wr_last; vm_wr_ready` | as `sh4_top`'s write channel: one beat per `vm_wr_ready`, bursts of four beats (32 bytes), in order. |
| Interrupts | `irq_render_done, irq_list_end[4:0], irq_vblank_in, irq_vblank_out, irq_hblank` | one-clock pulses; the list ends are zero until the TA exists. |
| Video | `vid_ce, vid_hs, vid_vs, vid_de, vid_rgb[23:0]` | a pixel every four clocks (25 MHz); line and frame lengths from SPG_LOAD (800 x 525 when zero), blanking from SPG_HBLANK / SPG_VBLANK; the picture is the border colour until the frame-buffer read-out is built. |

Inside, besides the ISP and the TSP back end: the register RAM (512 words) and the palette RAM, the interim command decoder,
a tile sequencer (it reads each finished pass's tags, L pixels a read, and offers them to the TSP back end one a clock,
**shaded flat until the TSP front end is built**: the colour is the tag's low 24 bits, opaque, or alpha 0x80 blended
source-alpha over the tile for a translucent layer; pixels without a tag in the opaque pass take ISP_BACKGND_T's low 24 bits),
the write-back (each finished tile packed by FB_W_CTRL into 64-bit beats, a 16-beat queue in block RAM, bursts of four to
FB_W_SOF1 with FB_W_LINESTRIDE; the 888-packed format is written as 0888 until the write-back handles 3-byte pixels), and the
sync generator. `sim/gpu/tb_gpu.cpp` runs it end to end against the models (random tiles of opaque and translucent triangles,
every pack mode, dither, random stalls of the video memory): 20 seeds pass.
