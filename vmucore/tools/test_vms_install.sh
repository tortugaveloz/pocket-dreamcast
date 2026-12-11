#!/bin/bash
# test_vms_install.sh : the card formatter installs a .vms exactly as tools/vmu_mkcard.py does, for the real games of the user's collection (testdata-local, when present) and for
# synthetic files (a header with bytes outside ASCII, 1 byte, 100 bytes, 512, 513, 64 KiB).  One Verilator run at a time.
. "$(dirname "$0")/../../tools/env.sh"
V=$(cd "$(dirname "$0")/.." && pwd); W=${VMU_SCRATCH:-/tmp/vmu_inst}; mkdir -p $W; fail=0
make -C $V/sim fmt > $W/b.log 2>&1 || { tail $W/b.log; exit 1; }
python3 $V/../tools/vmu_blank.py $W/blank.bin
python3 - $W <<'PY'
import os, sys, random
w = sys.argv[1]; random.seed(7)
def mk(name, n, hdr=None):
    b = bytearray(random.randrange(256) for _ in range(n))
    if hdr is not None and n >= 0x20C: b[0x200:0x20C] = hdr
    open(os.path.join(w, name), 'wb').write(b)
mk('s_ascii.vms', 1024, b'My Game 1234')
mk('s_binary.vms', 2048, bytes([0, 1, 2, 0x7F, 0x80, 0xFF, 0x20, 0x41, 0x1F, 0x7E, 0xC3, 0xA9]))
mk('s_1byte.vms', 1); mk('s_100.vms', 100); mk('s_512.vms', 512); mk('s_513.vms', 513); mk('s_0x20b.vms', 0x20B); mk('s_0x20c.vms', 0x20C, b'abcdefghijkl')
mk('s_64k.vms', 65536, b'Big Game    '); mk('s_127b.vms', 127 * 512 + 5, b'Almost big  ')
PY
G="$V/../testdata-local/VMU Juegos (Jugar-Cargar con Dream Explorer)"
files=("$W"/s_*.vms)
[ -d "$G" ] && files+=("$G/Sample.vms" "$G/Tetris.vms" "$G/Shenmue.vms" "$G/SoulCalibur.vms" "$G/ChaoAdventure.vms" "$G"/Emucult*.vms "$G/NanwakaDensetsu.vms" "$G/PowerStone2.vms")
for f in "${files[@]}"; do
  [ -f "$f" ] || continue
  python3 $V/tools/vmu_mkcard.py $W/ref.vmu --game "$f" > /dev/null || { echo "mkcard failed: $f"; fail=1; continue; }
  if $V/sim/build_fmt/Vvmu_fmt $W/blank.bin "$f" $W/ref.vmu > $W/out.txt 2>&1; then echo "PASS  $(basename "$f"): $(grep 'game of' $W/out.txt | sed 's/ clocks.*//')"; else echo "FAIL  $(basename "$f")"; cat $W/out.txt | head; fail=1; fi
done
exit $fail
