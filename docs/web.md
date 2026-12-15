# The CHD page (`web/`)

A static page (no server, no build) that turns a Dreamcast `.chd` into what the core loads: the disc's tracks as Redump has them (a `.bin` a track and a `<game>.cue`) for a disc of up to 15 tracks, or joined into one `.bin` for each area (single / high density) for a disc with more (the core's file table holds 15 files), a 4 KB track table (`<game>.tbl`) and the game's `.json`. It runs entirely in the
browser: the file is read in place (`File.slice`), decoded a hunk at a time and written to the folder the user picks on the SD card (File System Access API,
Chromium browsers) or offered as downloads. Nothing is uploaded; the only code it loads is in `web/` (`vendor/` holds fflate and fzstd, MIT).

| File | What it does |
|---|---|
| `chd.js` | CHD v5 reader: header, compressed map (Huffman + RLE), metadata (CHT2 / CHTR / CHGD track lists), the CD codecs cdlz / cdzl / cdfl / cdzs |
| `lzma.js`, `flac.js`, `ecc.js` | the LZMA and FLAC decoders and the sector EDC / ECC regeneration those codecs need |
| `disc.js` | tracks, layout (SD area from LBA 0, HD area from 45000), IP.BIN fields, the instance JSON, the area files and the track table: a port of `tools/make_disc_image.py` and `tools/make_disc_json.py` |
| `vms.js` | a VMU game (`.vms`) for the VMU core: its instance JSON and paths, a port of `tools/make_vms_json.py` (skips files over 64 KiB and data files) |
| `app.js`, `index.html` | the page |
| `tests/verify_chd.mjs` | `node web/tests/verify_chd.mjs game.chd`: every hunk against its CRC-16, then the layout |

How it was checked (2026-12-08): every hunk of a 5-track CD-style CHD (Last Blade 2, CHT2: cdlz, cdzl and cdfl hunks) and a 37-track GD-style CHD (Bangai-O, CHGD) passes
its CRC-16; the layout agrees with the absolute addresses in the sector headers of every data track; the JSON the page writes is byte-for-byte the one `make_disc_json.py`
writes for the same disc (with and without `--region-bios`, on a Redump-shaped 3-track disc); the track files decoded in Chromium and in node have the same SHA-256.

The track table is a data slot (id 20, bridge address 0x05000000) the Pocket loads into the core's track table, so the JSON carries no memory writes (a Pocket hangs on more than 16) and a disc can have up to 99 tracks (Bangai-O has 37); the earlier format, a file a track with the table as memory writes, is `make_disc_json.py --per-track` (10 tracks, about 3 with audio). The audio tracks are written in Red Book's order (a CHD holds audio big-endian; docs/cdda.md 8). CHD v5 only (chdman 0.15 and later); parent CHDs and non-raw tracks are refused. Publishing: GitHub Pages serves `web/` as it is (`.github/workflows/pages.yml`, on every push to `main` that touches it): https://tortugaveloz.github.io/pocket-dreamcast/ . The release also carries `pocket-dreamcast-chd-converter.html`, the whole page in one file (`web/build.sh`: esbuild bundles the modules and inlines them), which opens from disk in Chrome or Edge, offline. Pages needs the repository to be public.

## Beyond 15 tracks with the disc's own files (not built)

The Pocket's instance JSON names at most 32 data slots, so a disc of 37 tracks (Bangai-O) cannot have one file a track through data slots: the core would have to open the files by path itself, with the target command 0x0192 ("Open new file into data slot", a 256-byte path plus flags in a struct the Pocket reads from the core's bridge address space) into one deferload slot, as the cue-reader cores do. It needs, in the bitstream: the path table (a data slot loaded into the SDRAM aux space, 99 entries of 264 bytes), a bridge read port on that memory (the VMU branch has one), a file-index search for 99 entries and the open sequence in `dc_discfeed` before a read that crosses into another track. Until then, joined area files are the way for those discs.

## VMU games (`.vms`)

Dropping one or several `.vms` files (instead of a `.chd`) shows a list of the games and writes, for each, the VMU core's Game-slot JSON and the game itself, the same files `tools/make_vms_json.py` writes:
`Assets/dreamcast/tortuga.DreamcastVMU/VMU/<name>.json` and `Assets/dreamcast/common/VMU/<name>.vms` (the JSON names the card `<name>.vmu`, slot 21, and the game, slot 23). "Save to the SD card" writes them
in place (File System Access API); "Download a .zip" gives `vmu-games.zip` with the same folders, to unpack in the root of the card. Files over 64 KiB and data files (the first 16 bytes printable) are skipped with the reason.
Checked: `tests/test_vms.mjs`, and the page's drop / list / zip flow with a stubbed DOM (no browser was at hand); the folder writing is the same code path as the CHD's (`pickDreamcast`).
