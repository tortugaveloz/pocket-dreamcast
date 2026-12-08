# The CHD page (`web/`)

A static page (no server, no build) that turns a Dreamcast `.chd` into what the core loads: one `.bin` a track and the game's `.json`. It runs entirely in the
browser: the file is read in place (`File.slice`), decoded a hunk at a time and written to the folder the user picks on the SD card (File System Access API,
Chromium browsers) or offered as downloads. Nothing is uploaded; the only code it loads is in `web/` (`vendor/` holds fflate and fzstd, MIT).

| File | What it does |
|---|---|
| `chd.js` | CHD v5 reader: header, compressed map (Huffman + RLE), metadata (CHT2 / CHTR / CHGD track lists), the CD codecs cdlz / cdzl / cdfl / cdzs |
| `lzma.js`, `flac.js`, `ecc.js` | the LZMA and FLAC decoders and the sector EDC / ECC regeneration those codecs need |
| `disc.js` | tracks, layout (SD area from LBA 0, HD area from 45000), IP.BIN fields, the instance JSON and the track files: a port of `tools/make_disc_image.py` and `tools/make_disc_json.py` |
| `app.js`, `index.html` | the page |
| `tests/verify_chd.mjs` | `node web/tests/verify_chd.mjs game.chd`: every hunk against its CRC-16, then the layout |

How it was checked (2026-12-08): every hunk of a 5-track CD-style CHD (Last Blade 2, CHT2: cdlz, cdzl and cdfl hunks) and a 37-track GD-style CHD (Bangai-O, CHGD) passes
its CRC-16; the layout agrees with the absolute addresses in the sector headers of every data track; the JSON the page writes is byte-for-byte the one `make_disc_json.py`
writes for the same disc (with and without `--region-bios`, on a Redump-shaped 3-track disc); the track files decoded in Chromium and in node have the same SHA-256.

Limits: the core's JSON holds 10 tracks and 16 memory writes (a Pocket hangs on 17), which is about three tracks: a disc with many audio tracks is refused with that message
(the files cannot be loaded yet). CHD v5 only (chdman 0.15 and later); parent CHDs and non-raw tracks are refused. Publishing: `.github/workflows/pages.yml` deploys `web/`
to GitHub Pages (Settings > Pages > Source: GitHub Actions).
