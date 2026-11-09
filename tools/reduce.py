#!/usr/bin/env python3
"""reduce.py <t.S> [variant s|d]  : greedily delete lines of a random test while qemu and the RTL still disagree."""
import sys, os, subprocess, tempfile, shutil
home = os.environ['HOME']
env = dict(os.environ); T = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sh = ['bash', '-c', '. %s/tools/env.sh; "$@"' % T, 'x']
src = open(sys.argv[1]).read().split('\n'); var = sys.argv[2] if len(sys.argv) > 2 else 'd'
w = tempfile.mkdtemp(dir=os.environ.get('WORK', '/tmp'))
shutil.copy(T + '/tests/asm/epilogue.inc', w)
def mismatch(lines):
    open(w + '/t.S', 'w').write('\n'.join(lines))
    r = subprocess.run(['bash', '-c', f'''. {T}/tools/env.sh; cd {w}
$SH4-gcc -x assembler-with-cpp -DQEMU -c t.S -o q.o -m4 -I. 2>/dev/null && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static q.o -o q.elf &&
$SH4-gcc -x assembler-with-cpp -c t.S -o r.o -m4 -I. 2>/dev/null && $SH4-ld -Ttext=0x400000 -Tdata=0x500000 -e _start -static r.o -o r.elf && $SH4-objcopy -O binary r.elf r.bin || exit 9
dbuf=$($SH4-nm r.elf | awk '/ dbuf$/{{print $1}}'); dend=$($SH4-nm r.elf | awk '/ dbuf_end$/{{print $1}}'); len=$(( 0x$dend - 0x$dbuf ))
python3 {T}/tools/sh4_iss.py r.elf q.dump $dbuf $(printf '%x' $len) 2>/dev/null || exit 8
{T}/sim/build_{var}/Vsh4_core r.bin +dump=r.dump +dumpbase=$dbuf +dumplen=$(printf '%x' $len) +maxcyc=100000 $TBOPT > r.log || exit 7
cmp -s q.dump r.dump && exit 0 || exit 1'''], capture_output=True)
    return r.returncode in (1, 7)
assert mismatch(src), "does not mismatch"
a = next(i for i, l in enumerate(src) if l.startswith('Linit:')) + 1
changed = True
while changed:
    changed = False
    i = a
    while i < len(src):
        l = src[i]
        if l.strip() == '' or l.endswith(':') or l.startswith('#') or l.strip().startswith('.') or l.startswith('E') or l.startswith('S'):
            i += 1; continue
        trial = src[:i] + src[i+1:]
        if mismatch(trial):
            src = trial; changed = True
        else:
            i += 1
open(sys.argv[1] + '.min', 'w').write('\n'.join(src))
print('\n'.join(src[src.index('Linit:'):src.index('Linit:')+40]))
