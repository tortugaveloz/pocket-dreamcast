#!/usr/bin/env python3
"""make_disc_json.py <disc.cue> [<out.json>] [--writes f] [--info f] : the Pocket's instance JSON that loads a Redump GD-ROM dump as it is.

The dump's files are not changed: the JSON names them (data slot 2 + k for the cue's track k + 1, up to 10 tracks) and carries the disc's
layout as memory writes the Pocket makes when the instance is loaded (rtl/soc/dc_discfeed.sv, bridge addresses from 0x05000000, at most 16: a Pocket hung on 17):
  0x05000000 + 4i         word i of the information block (tools/make_disc_image.py's) where it differs from the core's default
                          (0xFFFFFFFF in the TOCs' track entries, words 0-98 and 128-226; 0 elsewhere): about 13 words for 3 tracks
  0x05000800 + 4k         the LBA of track k's file's first sector (not written for track 0 when it is 0: the table's reset value)
  0x05000FFC              {"DC", the number of tracks}
  The Pocket hands the words of memory_writes to the core with their bytes reversed (measured 2026-12-08 with the DBG_FEED overlay: "data":
  "0x44430003" arrived as 0x03004344), so the JSON carries each word byte-swapped; the addresses are not changed.

The BIOS: by default the console's boot ROM and flash are the common /Assets/dreamcast/common/dc_boot.bin and dc_flash.bin. --region-bios makes the JSON name the BIOS
of the disc's own region instead: the area symbols of its IP.BIN (offset 0x30: J, U, E) choose dc_boot_<jp|usa|eu>.bin and dc_flash_<jp|usa|eu>.bin (a disc of several regions:
the first of U, J, E whose file is in --common <the SD's /Assets/dreamcast/common, if given>, else U; with none of its regions' files there, whichever BIOS is), data_path is the common folder itself (the Pocket takes no relative
paths: a shared file has to be inside it) and the disc's files are named with their folder (<game>/<file>.bin). --bios <file> / --flash <file> name them by hand.

On the SD card:
  /Assets/dreamcast/tortuga.Dreamcast/<game>.json          this file (the core's Game slot lists the JSON files of that folder)
  /Assets/dreamcast/common/<game>/<the cue's .bin files>   the dump, as it is (data_path "<game>/": the folder's name is the cue's)
The cue itself is not needed on the card. --writes / --info write the memory writes (address, word pairs) and the information block for the bench
(sim/mem/tb_discfeed.cpp).
"""
import json, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from make_disc_image import parse_cue, layout, info_block, SEC

TKB = 0x05000000
bswap32 = lambda v: int.from_bytes(v.to_bytes(4, 'little'), 'big')      # (what the Pocket does to the data of a memory write)
MAXT = 10
MAXW = 16          # the APF documents 32 memory writes; a Pocket hung on 17 (measured 2026-12-07: 16 load)

def writes(tracks):
    """the memory writes: (bridge address, word)"""
    if len(tracks) > MAXT: raise SystemExit('%d tracks: the core takes %d' % (len(tracks), MAXT))
    info = struct.unpack('<1024I', info_block(tracks))
    dflt = lambda i: 0xFFFFFFFF if i < 99 or 128 <= i < 227 else 0
    w = [(TKB + 4 * i, info[i]) for i in range(264) if info[i] != dflt(i)]
    w += [(TKB + 0x800 + 4 * k, t['lba']) for k, t in enumerate(tracks) if k or t['lba']]      # (track 0's file starts at LBA 0, the table's reset value: no write)
    w.append((TKB + 0xFFC, 0x4443 << 16 | len(tracks)))
    if len(w) > MAXW: raise SystemExit('%d memory writes: the Pocket hangs on more than %d' % (len(w), MAXW))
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
    for k in ('--writes', '--info', '--bios', '--flash', '--common'):
        if k in args: i = args.index(k); opt[k] = args[i + 1]; del args[i:i + 2]
    region = '--region-bios' in args
    if region: args.remove('--region-bios')
    if not args: raise SystemExit(__doc__)
    cue = args[0]
    game = os.path.splitext(os.path.basename(cue))[0]
    out = args[1] if len(args) > 1 else game + '.json'
    tracks = layout(parse_cue(cue))
    w = writes(tracks)
    if region:
        areas = disc_areas(tracks)
        names = {'J': 'jp', 'U': 'usa', 'E': 'eu'}
        cand = [c for c in 'UJE' if c in areas] or ['U']
        def choose(stem):       # the disc's own region first (U, J, E among its areas), else whichever file of that kind the folder has (the BIOS may then refuse the disc), else the first candidate
            have = lambda c: '--common' in opt and os.path.exists(os.path.join(opt['--common'], '%s_%s.bin' % (stem, names[c])))
            return '%s_%s.bin' % (stem, names[next((c for c in cand if have(c)), next((c for c in 'UJE' if have(c)), cand[0]))])
        opt.setdefault('--bios', choose('dc_boot')); opt.setdefault('--flash', choose('dc_flash'))
        print('area symbols %r: BIOS %s, flash %s' % (areas, opt['--bios'], opt['--flash']))
    inst = {"instance": {
        "magic": "APF_VER_1",
        "data_path": "" if region else game + "/",
        "data_slots": [{"id": i, "filename": opt[k]} for i, k in ((0, '--bios'), (1, '--flash')) if k in opt]
                      + [{"id": 2 + k, "filename": (game + '/' if region else '') + os.path.basename(t['file'])} for k, t in enumerate(tracks)],
        "memory_writes": [{"address": "0x%08X" % a, "data": "0x%08X" % bswap32(v)} for a, v in w]}}
    with open(out, 'w') as f: json.dump(inst, f, indent=4)
    if '--writes' in opt:
        with open(opt['--writes'], 'wb') as f:
            for a, v in w: f.write(struct.pack('<II', a, v))
    if '--info' in opt:
        with open(opt['--info'], 'wb') as f: f.write(info_block(tracks))
    for t in tracks:
        print('track %d %s%s: file at LBA %d, INDEX 01 at FAD %d, %d sectors: slot %d' % (t['n'], t['mode'], ' HD' if t['hd'] else '', t['lba'], t['start'] + 150, t['sectors'], 2 + t['n'] - 1))
    print('%s: copy it to /Assets/dreamcast/tortuga.Dreamcast/, the .bin files to /Assets/dreamcast/common/%s/' % (out, game))

if __name__ == '__main__': main()
