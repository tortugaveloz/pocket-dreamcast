#!/usr/bin/env python3
"""check_vmu_pkg.py : the VMU core's package against its top level and against the Dreamcast core's:
  * SLOT_VMU in pocket/target/core_top.sv (the data table is indexed by a slot's place in data.json) is the place of the "Memory card" slot;
  * the bridge windows of vmu_sys.sv (card 0x00220000 + 128 KiB, VMU BIOS 0x00300000 + 64 KiB) are the addresses of those slots in data.json;
  * every data slot id that the Dreamcast core's data.json (and so the instance JSONs tools/make_disc_json.py writes) can name is declared here too, so that such a JSON is valid
    for this core as it is: the ids not used by this core are deferload (never loaded) and the card slot has the Dreamcast core's id (21), extension (.vmu) and size;
  * ids are unique, at most 32 slots, names at most 15 characters.
Exit 0 = consistent."""
import json, os, re, sys
T = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
mine = json.load(open(os.path.join(T, 'vmucore/pkg/Cores/tortuga.DreamcastVMU/data.json')))['data']['data_slots']
main = json.load(open(os.path.join(T, 'pocket/pkg/Cores/tortuga.Dreamcast/data.json')))['data']['data_slots']
src = open(os.path.join(T, 'vmucore/pocket/target/core_top.sv')).read()
sysv = open(os.path.join(T, 'vmucore/rtl/vmu_sys.sv')).read()
ok = True
def bad(m):
    global ok; ok = False; print('MISMATCH:', m)
ids = [s['id'] for s in mine]
if len(set(ids)) != len(ids): bad('duplicate ids')
if len(mine) > 32: bad('more than 32 slots')
for s in mine:
    if len(s['name']) > 15: bad('name too long: ' + s['name'])
names = [s['name'] for s in mine]
place = names.index('Memory card')
m = re.search(r"SLOT_VMU\s*=\s*5'd(\d+)", src)
if int(m.group(1)) != place: bad('SLOT_VMU %s but the Memory card is slot %d' % (m.group(1), place))
card = mine[place]
if not (card.get('nonvolatile') and int(card['address'], 0) == 0x220000 and int(card['size_maximum'], 0) == 0x20000 and card['extensions'][0] == 'vmu' and int(card['parameters'], 0) == 0x20):
    bad('the Memory card slot')
if 'bridge_addr[31:17] == 15\'h0011' not in sysv: bad('the card window of vmu_sys.sv is not 0x00220000 + 128 KiB')
bios = [s for s in mine if s['name'] == 'VMU BIOS'][0]
if int(bios['address'], 0) != 0x300000 or 'bridge_addr[31:16] == 16\'h0030' not in sysv: bad('the VMU BIOS window')
if "dataslot_requestwrite_id == 16'd%d" % bios['id'] not in src: bad('the BIOS slot id in core_top.sv')
game = [s for s in mine if s['id'] == 23]
if not game or int(game[0]['address'], 0) != 0x240000 or int(game[0]['size_maximum'], 0) != 0x10000 or game[0]['extensions'] != ['vms'] or game[0].get('deferload'):
    bad('the VMU game slot (id 23: .vms, 0x00240000, at most 64 KiB, loaded)')
if "bridge_addr[31:16] == 16'h0024" not in sysv: bad('the VMU game window of vmu_sys.sv')
d23 = [s for s in main if s['id'] == 23]
if not d23 or not d23[0].get('deferload'): bad('the Dreamcast core must declare id 23 as deferload (a JSON of make_disc_json.py --vmu-game names it)')
by_id = {s['id']: s for s in mine}
for s in main:
    t = by_id.get(s['id'])
    if t is None: bad('the Dreamcast core declares id %d (%s), this core does not' % (s['id'], s['name'])); continue
    if s['id'] == 21:
        for k in ('nonvolatile', 'extensions', 'size_maximum', 'address'):
            if s.get(k) != t.get(k): bad('Memory card: %s differs (%r / %r)' % (k, s.get(k), t.get(k)))
        if int(s['parameters'], 0) != int(t['parameters'], 0): bad('Memory card: parameters %s here, %s in the Dreamcast core: both must be 0x20 (bits 1 and 2 clear, the instance JSON names the file) for the cores to share Saves/dreamcast/common/<game>.vmu' % (t['parameters'], s['parameters']))
        else: print('Memory card: parameters %s in both cores (shared card, Saves/dreamcast/common/<name in the JSON>.vmu)' % t['parameters'])
    elif s['name'] != 'Game' and s['id'] != 23 and not t.get('deferload'): bad('id %d (%s) is loaded by this core but unused' % (s['id'], s['name']))
print('slots: %d, Memory card is place %d, VMU BIOS id %d at %s' % (len(mine), place, bios['id'], bios['address']))
print('check_vmu_pkg: ' + ('OK' if ok else 'FAILED'))
sys.exit(0 if ok else 1)
