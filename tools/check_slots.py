#!/usr/bin/env python3
"""check_slots.py : the places of the two nonvolatile data slots in data.json against the numbers in pocket/target/core_top.sv
(SLOT_FLASH_SAVE, SLOT_VMU: the data table is indexed by a slot's place in the file), their ids against the loader's window (address) and
the ids' uniqueness. Exit 0 = consistent."""
import json, re, sys, os
T = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
d = json.load(open(os.path.join(T, 'pocket/pkg/Cores/tortuga.Dreamcast/data.json')))['data']['data_slots']
src = open(os.path.join(T, 'pocket/target/core_top.sv')).read()
m = dict(re.findall(r"(SLOT_\w+)\s*=\s*5'd(\d+)", src))
ok = True
names = [s['name'] for s in d]
ids = [s['id'] for s in d]
if len(set(ids)) != len(ids): print('duplicate ids'); ok = False
if len(d) > 32: print('more than 32 slots: the data table has 32 entries'); ok = False
for key, name, addr in (('SLOT_FLASH_SAVE', 'Flash save', 0x200000), ('SLOT_VMU', 'Memory card', 0x220000)):
    place = names.index(name)
    s = d[place]
    good = int(m[key]) == place and s.get('nonvolatile') and int(s['address'], 0) == addr and int(s['size_maximum'], 0) == 0x20000 and (int(s['parameters'], 0) & 4)
    print('%-12s place %2d (core_top %s) id %2d address %s  %s' % (name, place, m[key], s['id'], s['address'], 'ok' if good else 'MISMATCH'))
    ok = ok and bool(good)
sys.exit(0 if ok else 1)
