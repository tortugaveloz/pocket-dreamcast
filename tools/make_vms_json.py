#!/usr/bin/env python3
"""make_vms_json.py <folder of .vms> [--root <dir>] [--force] : the instance JSONs that let the VMU core (tortuga.DreamcastVMU) pick a stand-alone VMU game.

For every game file `<name>.vms` of the folder it writes
    <root>/tortuga.DreamcastVMU/VMU/<name>.json     the Game slot's file (the core's file browser shows the VMU folder next to the Dreamcast games' JSONs)
    <root>/common/VMU/<name>.vms                    a copy of the game, where the JSON's data_path points
and nothing else: the VMU firmware comes from the core's own data.json (/Assets/dreamcast/common/vmu_bios.bin), no disc is named.  <root> is the `Assets/dreamcast` folder of the
SD card (default ./Assets/dreamcast).  Choosing `VMU/<name>.json` in the core's Game slot loads `<name>.vms` into the VMU game slot (id 23); the card is
`/Saves/dreamcast/common/<name>.vmu`: if it does not exist the core creates it with this game on it, if it exists the core loads it as it is (a Dreamcast game's card of the
same name, for example).  The same JSON works with the Dreamcast core (it ignores the slot) but names no disc, so use it with the VMU core.

Files that cannot work are skipped with a message (--force writes them anyway): larger than 64 KiB (the core's staging RAM), or whose first 16 bytes are printable ASCII (a data
file / save, whose VMS header is at offset 0, not a game: a game starts with code, its header is at 0x200).
Names: the JSON and the card are named after the file; characters a FAT file name cannot hold are replaced by '_'."""
import json, os, re, shutil, sys

def main():
    a = sys.argv[1:]
    if not a or a[0].startswith('-'): raise SystemExit(__doc__)
    force = '--force' in a
    if force: a.remove('--force')
    root = 'Assets/dreamcast'
    if '--root' in a: i = a.index('--root'); root = a[i + 1]; del a[i:i + 2]
    src = a[0]
    jd = os.path.join(root, 'tortuga.DreamcastVMU', 'VMU'); cd = os.path.join(root, 'common', 'VMU')
    n = 0
    for f in sorted(os.listdir(src)):
        if os.path.splitext(f)[1].lower() != '.vms': continue
        path = os.path.join(src, f); d = open(path, 'rb').read()
        stem = re.sub(r'[\\/:*?"<>|]', '_', os.path.splitext(f)[0])
        if len(d) == 0: print('skipped %s: empty' % f); continue
        if len(d) > 0x10000 and not force: print('skipped %s: %d bytes, the core installs games up to 64 KiB' % (f, len(d))); continue
        if len(d) >= 16 and all(32 <= c < 127 for c in d[:16]) and not force: print('skipped %s: starts with 16 printable characters: a data file, not a game (--force to write it anyway)' % f); continue
        os.makedirs(jd, exist_ok=True); os.makedirs(cd, exist_ok=True)
        shutil.copyfile(path, os.path.join(cd, stem + '.vms'))
        inst = {"instance": {"magic": "APF_VER_1", "data_path": "", "data_slots": [{"id": 21, "filename": stem + '.vmu'}, {"id": 23, "filename": 'VMU/' + stem + '.vms'}], "memory_writes": []}}
        with open(os.path.join(jd, stem + '.json'), 'w') as o: json.dump(inst, o, indent=4)
        n += 1
    print('%d games: copy %s to /Assets/dreamcast/tortuga.DreamcastVMU/VMU/ and %s to /Assets/dreamcast/common/VMU/' % (n, jd, cd))

if __name__ == '__main__': main()
