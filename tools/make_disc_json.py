#!/usr/bin/env python3
"""make_disc_json.py <disc.cue> [<out.json>] [--region-bios [--common <dir>]] [--bios f] [--flash f] [--merge | --memory-writes] : the Pocket's instance JSON (and files) that load a Redump GD-ROM / CD dump.

A disc of up to 15 tracks is used AS IT IS (the Redump / cue-sheet layout, one .bin a track: nothing is copied or joined; the tool writes the JSON and the table). A disc with more tracks (Bangai-O has 37),
or --merge, gets its sectors joined, one .bin for each area (single density: tracks before `REM HIGH-DENSITY AREA`; high density: the rest), in the folder `<out dir>/<game>/`; the disc's layout is
a 4 KB table file `<game>/<game>.tbl` that the Pocket loads into the core's track table (data slot 20, bridge address 0x05000000, rtl/soc/dc_discfeed.sv):
  +0x000  the information block's words 0-511 (dc_g1: the TOCs of both areas, disc type, sessions): any number of tracks up to 99 (Bangai-O has 37)
  +0x800  the LBA of each file's first sector (file k: data slot 2 + k); the sectors of an area are contiguous, so a joined area is placed as its tracks were
  +0xFFC  {"DC", the number of files}: the mark (without it there is no disc)   (words are little-endian, as the Pocket hands a file's bytes to the core)
The instance JSON names the files (slots 2, 3) and the table (slot 20) and carries no memory writes (the Pocket hangs on more than 16 of them: the format of the first release, one file
a track with the table as memory writes, is still --memory-writes: at most 10 tracks and 16 writes).

The BIOS: by default the console's boot ROM and flash are the common /Assets/dreamcast/common/dc_boot.bin and dc_flash.bin. --region-bios makes the JSON name the BIOS
of the disc's own region instead: the area symbols of its IP.BIN (offset 0x30: J, U, E) choose dc_boot_<jp|usa|eu>.bin and dc_flash_<jp|usa|eu>.bin (a disc of several regions:
the first of U, J, E whose file is in --common <the SD's /Assets/dreamcast/common, if given>, else U; with none of its regions' files there, whichever BIOS is), data_path is the common folder itself (the Pocket takes no relative
paths: a shared file has to be inside it) and the disc's files are named with their folder (<game>/<file>.bin). --bios <file> / --flash <file> name them by hand.

On the SD card:
  /Assets/dreamcast/tortuga.Dreamcast/<game>.json          this file (the core's Game slot lists the JSON files of that folder)
  /Assets/dreamcast/common/<game>/                          the folder this tool wrote (the .bin files and <game>.tbl)
--writes / --info write the memory writes (address, word pairs) and the information block for the bench (sim/mem/tb_discfeed.cpp).
"""
import json, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_disc_image import parse_cue, layout, info_block, SEC

TKB = 0x05000000
bswap32 = lambda v: int.from_bytes(v.to_bytes(4, 'little'), 'big')      # (what the Pocket does to the data of a memory write)
MAXT = 10
TBL_SLOT = 20      # the track table's data slot (data.json: loaded at bridge address 0x05000000)
MAXF = 15          # the core's file table: data slots 2..16 (data.json), 16 entries in dc_discfeed
MAXW = 16          # the APF documents 32 memory writes; a Pocket hung on 17 (measured 2026-12-07: 16 load)

def writes(tracks, limit=None):
    """the memory writes: (bridge address, word)"""
    if len(tracks) > MAXT: raise SystemExit('%d tracks: the core takes %d' % (len(tracks), MAXT))
    info = struct.unpack('<1024I', info_block(tracks))
    dflt = lambda i: 0xFFFFFFFF if i < 99 or 128 <= i < 227 else 0
    w = [(TKB + 4 * i, info[i]) for i in range(264) if info[i] != dflt(i)]
    w += [(TKB + 0x800 + 4 * k, t['lba']) for k, t in enumerate(tracks) if k or t['lba']]      # (track 0's file starts at LBA 0, the table's reset value: no write)
    w.append((TKB + 0xFFC, 0x4443 << 16 | len(tracks)))
    if len(w) > (MAXW if limit is None else limit): raise SystemExit('%d memory writes: the Pocket hangs on more than %d' % (len(w), MAXW))
    return w

def disc_areas(tracks):
    """the area symbols of the disc's IP.BIN (offset 0x30, J / U / E): the first sector of a track whose user data starts with the signature"""
    for t in tracks:
        with open(t['file'], 'rb') as f: d = f.read(2352)
        i = d.find(b'SEGA SEGAKATANA ')
        if 0 <= i <= 16: return d[i + 0x30:i + 0x38].decode('ascii', 'replace').replace(' ', '')
    raise SystemExit('--region-bios: no track starts with an IP.BIN (SEGA SEGAKATANA)')

def main():
    args = [a for a in sys.argv[1:]]
    opt = {}
    mode = None
    for a, m in (('--memory-writes', 'writes'), ('--per-track', 'writes'), ('--merge', 'merge')):
        if a in args: args.remove(a); mode = m
    for k in ('--writes', '--info', '--bios', '--flash', '--common'):
        if k in args: i = args.index(k); opt[k] = args[i + 1]; del args[i:i + 2]
    region = '--region-bios' in args
    if region: args.remove('--region-bios')
    if not args: raise SystemExit(__doc__)
    cue = args[0]
    game = os.path.splitext(os.path.basename(cue))[0]
    out = args[1] if len(args) > 1 else game + '.json'
    tracks = layout(parse_cue(cue))
    if mode is None: mode = 'tracks' if len(tracks) <= MAXF else 'merge'       # the disc's own files while the core's file table holds them, else joined by area
    per_track = mode == 'writes'
    w = writes(tracks) if per_track else []
    if region:
        areas = disc_areas(tracks)
        names = {'J': 'jp', 'U': 'usa', 'E': 'eu'}
        cand = [c for c in 'UJE' if c in areas] or ['U']
        def choose(stem):       # the disc's own region first (U, J, E among its areas), else whichever file of that kind the folder has (the BIOS may then refuse the disc), else the first candidate
            have = lambda c: '--common' in opt and os.path.exists(os.path.join(opt['--common'], '%s_%s.bin' % (stem, names[c])))
            return '%s_%s.bin' % (stem, names[next((c for c in cand if have(c)), next((c for c in 'UJE' if have(c)), cand[0]))])
        opt.setdefault('--bios', choose('dc_boot')); opt.setdefault('--flash', choose('dc_flash'))
        print('area symbols %r: BIOS %s, flash %s' % (areas, opt['--bios'], opt['--flash']))
    pre = game + '/' if region else ''
    if per_track:
        files = [(os.path.basename(t['file']), 2 + k) for k, t in enumerate(tracks)]
        slots = [{"id": i, "filename": opt[k]} for i, k in ((0, '--bios'), (1, '--flash')) if k in opt] + [{"id": sid, "filename": pre + fn} for fn, sid in files]
        mem = [{"address": "0x%08X" % a, "data": "0x%08X" % bswap32(v)} for a, v in w]
    elif mode == 'tracks':
        bindir = os.path.join(os.path.dirname(os.path.abspath(out)), game); os.makedirs(bindir, exist_ok=True)
        slots = [{"id": i, "filename": opt[k]} for i, k in ((0, '--bios'), (1, '--flash')) if k in opt] + [{"id": 2 + k, "filename": pre + os.path.basename(t['file'])} for k, t in enumerate(tracks)]
        tbl = bytearray(info_block(tracks)[:0x800]) + bytearray(0x800)
        for k, t in enumerate(tracks): struct.pack_into('<I', tbl, 0x800 + 4 * k, t['lba'])
        struct.pack_into('<I', tbl, 0xFFC, 0x4443 << 16 | len(tracks))
        with open(os.path.join(bindir, game + '.tbl'), 'wb') as f: f.write(tbl)
        slots.append({"id": TBL_SLOT, "filename": pre + game + '.tbl'}); mem = []
    else:
        bindir = os.path.join(os.path.dirname(os.path.abspath(out)), game); os.makedirs(bindir, exist_ok=True)
        areas_t = [[t for t in tracks if t['hd'] == hd] for hd in (False, True)]
        areas_t = [a for a in areas_t if a]
        lbas, slots = [], [{"id": i, "filename": opt[k]} for i, k in ((0, '--bios'), (1, '--flash')) if k in opt]
        for n, area in enumerate(areas_t):
            name = game + ' (Area %d).bin' % (n + 1)
            with open(os.path.join(bindir, name), 'wb') as o:
                for t in area:
                    with open(t['file'], 'rb') as f:
                        while True:
                            blk = f.read(1 << 22)
                            if not blk: break
                            o.write(blk)
            lbas.append(area[0]['lba']); slots.append({"id": 2 + n, "filename": pre + name})
            print('area %d (%s): tracks %d-%d joined into %s, %d sectors from LBA %d' % (n + 1, 'high density' if area[0]['hd'] else 'single density', area[0]['n'], area[-1]['n'], name, sum(t['sectors'] for t in area), area[0]['lba']))
        tbl = bytearray(info_block(tracks)[:0x800]) + bytearray(0x800)
        for k, l in enumerate(lbas): struct.pack_into('<I', tbl, 0x800 + 4 * k, l)
        struct.pack_into('<I', tbl, 0xFFC, 0x4443 << 16 | len(lbas))
        with open(os.path.join(bindir, game + '.tbl'), 'wb') as f: f.write(tbl)
        slots.append({"id": TBL_SLOT, "filename": pre + game + '.tbl'}); mem = []
    inst = {"instance": {"magic": "APF_VER_1", "data_path": "" if region else game + "/", "data_slots": slots, "memory_writes": mem}}
    with open(out, 'w') as f: json.dump(inst, f, indent=4)
    if '--writes' in opt:
        with open(opt['--writes'], 'wb') as f:
            for a, v in writes(tracks, 999): f.write(struct.pack('<II', a, v))
    if '--info' in opt:
        with open(opt['--info'], 'wb') as f: f.write(info_block(tracks))
    for t in tracks:
        print('track %d %s%s: LBA %d, INDEX 01 at FAD %d, %d sectors' % (t['n'], t['mode'], ' HD' if t['hd'] else '', t['lba'], t['start'] + 150, t['sectors']))
    print('%s: copy it to /Assets/dreamcast/tortuga.Dreamcast/%s' % (out, '' if per_track else (', %s/%s.tbl next to the disc\'s own .bin files in /Assets/dreamcast/common/%s/ (the .bin files stay as they are)' % (game, game, game)) if mode == 'tracks' else ', and the folder %s/ (the joined .bin files and the .tbl) to /Assets/dreamcast/common/' % game))

if __name__ == '__main__': main()
