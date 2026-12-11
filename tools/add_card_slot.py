#!/usr/bin/env python3
"""add_card_slot.py <folder or .json files> [--out <dir>] : name the memory card in instance JSONs made before the cards were shared.

Adds {"id": 21, "filename": "<json name>.vmu"} to the data_slots of each Dreamcast instance JSON that has no slot 21 (the others are left as they are), so that the Pocket
keeps the game's card in Saves/dreamcast/common/<json name>.vmu, the same file for the Dreamcast core and the VMU core (both cores' data.json need "parameters": "0x20" for
their "Memory card" slot; with the line missing, or with 0x24 / 0x26, each core keeps its own copy in a folder of its own).  Without --out the files are rewritten in place;
with it the copies go to <dir>, keeping the sub-folder.  A JSON with a non-empty data_path gets the card under that path (the Pocket adds data_path to every file name): the
tools write data_path "" for the games of a region, which is the case to use."""
import json, os, sys

def main():
    a = sys.argv[1:]; out = None
    if '--out' in a: i = a.index('--out'); out = a[i + 1]; del a[i:i + 2]
    if not a: print(__doc__); sys.exit(1)
    files, roots = [], []
    for p in a:
        if os.path.isdir(p):
            for d, _, fs in os.walk(p):
                for f in sorted(fs):
                    if f.lower().endswith('.json'): files.append((os.path.join(d, f), p))
        else: files.append((p, os.path.dirname(p) or '.'))
    n = 0
    for f, root in files:
        try: d = json.load(open(f, encoding='utf-8'))
        except Exception as e: print('skipped %s: %s' % (f, e)); continue
        inst = d.get('instance')
        if not inst or 'data_slots' not in inst: print('skipped %s: not an instance JSON' % f); continue
        if any(s.get('id') == 21 for s in inst['data_slots']): print('has the card already: %s' % f); continue
        inst['data_slots'].append({"id": 21, "filename": os.path.splitext(os.path.basename(f))[0] + '.vmu'})
        dst = f
        if out: dst = os.path.join(out, os.path.relpath(f, root)); os.makedirs(os.path.dirname(dst), exist_ok=True)
        with open(dst, 'w', encoding='utf-8') as o: json.dump(d, o, indent=4, ensure_ascii=False)
        n += 1
    print('%d JSON files: card slot added' % n)

if __name__ == '__main__': main()
