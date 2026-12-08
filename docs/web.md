# The CHD page (`web/`)

A static page (no server, no build) that turns a Dreamcast `.chd` into what the core loads: the disc's tracks as Redump has them (a `.bin` a track and a `<game>.cue`) for a disc of up to 15 tracks, or joined into one `.bin` for each area (single / high density) for a disc with more (the core's file table holds 15 files), a 4 KB track table (`<game>.tbl`) and the game's `.json`. It runs entirely in the
browser: the file is read in place (`File.slice`), decoded a hunk at a time and written to the folder the user picks on the SD card (File System Access API,
Chromium browsers) or offered as downloads. Nothing is uploaded; the only code it loads is in `web/` (`vendor/` holds fflate and fzstd, MIT).

| File | What it does |
|---|---|
| `chd.js` | CHD v5 reader: header, compressed map (Huffman + RLE), metadata (CHT2 / CHTR / CHGD track lists), the CD codecs cdlz / cdzl / cdfl / cdzs |
| `lzma.js`, `flac.js`, `ecc.js` | the LZMA and FLAC decoders and the sector EDC / ECC regeneration those codecs need |
| `disc.js` | tracks, layout (SD area from LBA 0, HD area from 45000), IP.BIN fields, the instance JSON, the area files and the track table: a port of `tools/make_disc_image.py` and `tools/make_disc_json.py` |
| `app.js`, `index.html` | the page |
| `tests/verify_chd.mjs` | `node web/tests/verify_chd.mjs game.chd`: every hunk against its CRC-16, then the layout |

How it was checked (2026-12-08): every hunk of a 5-track CD-style CHD (Last Blade 2, CHT2: cdlz, cdzl and cdfl hunks) and a 37-track GD-style CHD (Bangai-O, CHGD) passes
its CRC-16; the layout agrees with the absolute addresses in the sector headers of every data track; the JSON the page writes is byte-for-byte the one `make_disc_json.py`
writes for the same disc (with and without `--region-bios`, on a Redump-shaped 3-track disc); the track files decoded in Chromium and in node have the same SHA-256.

The track table is a data slot (id 20, bridge address 0x05000000) the Pocket loads into the core's track table, so the JSON carries no memory writes (a Pocket hangs on more than 16) and a disc can have up to 99 tracks (Bangai-O has 37); the earlier format, a file a track with the table as memory writes, is `make_disc_json.py --per-track` (10 tracks, about 3 with audio). CHD v5 only (chdman 0.15 and later); parent CHDs and non-raw tracks are refused. Publishing: the release carries `pocket-dreamcast-chd-converter.html`, the whole page in one file (`web/build.sh`: esbuild bundles the modules and inlines them) that opens from disk in Chrome or Edge, offline.
GitHub Pages does not take this repository while it is private (the API answers 422, "your current plan does not support GitHub Pages for this repository"): once it is public, enable Pages (Settings > Pages > Source: GitHub Actions) and run `.github/workflows/pages.yml` by hand; the page is then https://tortugaveloz.github.io/pocket-dreamcast/.

The area files of Bangai-O's single-density area written by the page in Chromium are byte-identical (SHA-256) to tracks 1 + 2 of the node export; the JSON and the track table are byte-identical to what `make_disc_json.py` writes for the same disc.

## Beyond 15 tracks with the disc's own files (not built)

The Pocket's instance JSON names at most 32 data slots, so a disc of 37 tracks (Bangai-O) cannot have one file a track through data slots: the core would have to open the files by path itself, with the target command 0x0192 ("Open new file into data slot", a 256-byte path plus flags in a struct the Pocket reads from the core's bridge address space) into one deferload slot, as the cue-reader cores do. It needs, in the bitstream: the path table (a data slot loaded into the SDRAM aux space, 99 entries of 264 bytes), a bridge read port on that memory (the VMU branch has one), a file-index search for 99 entries and the open sequence in `dc_discfeed` before a read that crosses into another track. Until then, joined area files are the way for those discs.
