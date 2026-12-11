#!/bin/bash
# test_vms_json.sh : make_vms_json.py and make_disc_json.py --vmu-game (python only).
T=$(cd "$(dirname "$0")/.." && pwd); W=${VMU_SCRATCH:-/tmp/vms_json}; rm -rf $W; mkdir -p $W/in; fail=0
chk() { if eval "$2"; then echo "PASS  $1"; else echo "FAIL  $1"; fail=1; fi; }
python3 - $W/in <<'PY'
import os, sys, random
w = sys.argv[1]; random.seed(3)
def mk(n, size, first=None):
    b = bytearray(random.randrange(256) for _ in range(size))
    if first: b[:len(first)] = first
    open(os.path.join(w, n), 'wb').write(b)
mk('Good Game.vms', 4096, b'\x21\x05\x00')
mk('Big.vms', 70000, b'\x21\x05\x00')
mk('Save.vms', 2048, b'My save data   X')
mk('Café ñ.vms', 1024, b'\x21\x01\x00')
mk('a:b.vms', 600, b'\x21\x01\x00')
open(os.path.join(w, 'notes.txt'), 'w').write('x')
PY
python3 $T/tools/make_vms_json.py $W/in --root $W/Assets/dreamcast > $W/out.txt
chk "three games written (the big one, the data file and the text file skipped)" "[ \$(ls $W/Assets/dreamcast/tortuga.DreamcastVMU/VMU/*.json | wc -l) = 3 ]"
chk "the big file and the save are reported" "grep -q 'Big.vms: 70000' $W/out.txt && grep -q 'Save.vms: starts with 16 printable' $W/out.txt"
chk "JSON: card id 21 named after the game (shared, common folder), game id 23 in VMU/, data_path empty" "python3 -c \"
import json; d=json.load(open('$W/Assets/dreamcast/tortuga.DreamcastVMU/VMU/Good Game.json'))['instance']
assert d['magic']=='APF_VER_1' and d['data_path']=='' and d['data_slots']==[{'id':21,'filename':'Good Game.vmu'},{'id':23,'filename':'VMU/Good Game.vms'}] and d['memory_writes']==[]\""
chk "the game is copied to common/VMU" "cmp '$W/in/Good Game.vms' '$W/Assets/dreamcast/common/VMU/Good Game.vms'"
chk "a character FAT cannot hold becomes _" "[ -f '$W/Assets/dreamcast/common/VMU/a_b.vms' ] && [ -f '$W/Assets/dreamcast/tortuga.DreamcastVMU/VMU/a_b.json' ]"
chk "a non-ASCII name is kept (the Pocket's file system holds it)" "[ -f \"$W/Assets/dreamcast/tortuga.DreamcastVMU/VMU/Café ñ.json\" ]"
# make_disc_json.py --vmu-game on a tiny disc: one data track
python3 - $W <<'PY'
import os, sys
w = sys.argv[1]
open(os.path.join(w, 'disc.bin'), 'wb').write(bytes(2352 * 300))
open(os.path.join(w, 'disc.cue'), 'w').write('FILE "disc.bin" BINARY\n  TRACK 01 MODE1/2352\n    INDEX 01 00:00:00\n')
PY
python3 $T/tools/make_disc_json.py $W/disc.cue $W/disc.json --vmu-game "$W/in/Good Game.vms" > $W/disc.out 2>&1
chk "make_disc_json.py --vmu-game: slot 23 named, file copied into the game's folder" "python3 -c \"
import json; d=json.load(open('$W/disc.json'))['instance']
s={x['id']:x['filename'] for x in d['data_slots']}
assert s[23]=='Good Game.vms' and 2 in s and s[21]=='disc.vmu', s\" && cmp '$W/in/Good Game.vms' '$W/disc/Good Game.vms'"
python3 $T/tools/make_disc_json.py $W/disc.cue $W/disc2.json > /dev/null 2>&1
chk "without the option the JSON has no slot 23 but names the card (slot 21)" "python3 -c \"
import json; d=json.load(open('$W/disc2.json'))['instance']; assert all(x['id']!=23 for x in d['data_slots']) and {x['id']:x['filename'] for x in d['data_slots']}[21]=='disc.vmu'\""
# add_card_slot.py on a JSON made without the card line
mkdir -p $W/old; cat > "$W/old/Some Game (USA).json" <<'J'
{"instance": {"magic": "APF_VER_1", "data_path": "", "data_slots": [{"id": 0, "filename": "dc_boot_usa.bin"}], "memory_writes": []}}
J
python3 $T/tools/add_card_slot.py $W/old --out $W/new > $W/add.out
python3 $T/tools/add_card_slot.py $W/new > $W/add2.out
chk "add_card_slot.py: adds id 21 named after the JSON, once (idempotent), original untouched" "python3 -c \"
import json; d=json.load(open('$W/new/Some Game (USA).json'))['instance']['data_slots']
assert d==[{'id':0,'filename':'dc_boot_usa.bin'},{'id':21,'filename':'Some Game (USA).vmu'}], d
assert len(json.load(open('$W/old/Some Game (USA).json'))['instance']['data_slots'])==1\" && grep -q 'has the card already' $W/add2.out"
exit $fail
