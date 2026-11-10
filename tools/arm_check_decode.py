#!/usr/bin/env python3
"""arm_check_decode.py [words]: the instruction classes of rtl/aica/arm7_core.sv (module arm7_dec) against the binutils
disassembler, over random and structured instruction words (condition 1111 left out: it never runs).

The disassembler knows every version of the architecture; this CPU is version 3. The differences this script accepts,
each for its reason:
  - what later versions added (halfword and signed loads, long multiplies, BX, CLZ, the saturating adds, the banked
    MRS / MSR forms..) and the coprocessor instructions (no coprocessor): undefined instruction trap here;
  - MRS / MSR / SWP words with other bits in the fields the instruction has as zeros or ones: the disassembler prints
    them all the same, here they trap;
  - the other words of the PSR space (a compare without its S bit): the disassembler prints the compare, here they trap;
  - a data processing word with a shift by register and bit 7 set, which is not a multiply or a swap ("a one in this
    bit will cause the instruction to be a multiply or undefined instruction", the ARM7 data sheet): the disassembler
    of version 3 prints the data processing, here they trap;
  - MOV / MVN with a number in the Rn field, which the instruction does not use: the disassembler calls it undefined,
    the CPU runs it.
Anything else is a defect: exit code 1.
"""
import os
import random
import re
import struct
import subprocess
import sys

T = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
W = os.environ.get('WORK') or os.path.join(os.environ.get('DC_SCRATCH', '/tmp/pocket-dreamcast'), 'armdec')
C = '(eq|ne|cs|cc|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|hs|lo|al)?'
CLASSES = [
    ('MUL', r'^(mul|mla)s?' + C + '$'),
    ('SWP', r'^swpb?' + C + '$'),
    ('MRS', r'^mrs' + C + '$'),
    ('MSR', r'^msr' + C + '$'),
    ('DP', r'^(and|eor|sub|rsb|add|adc|sbc|rsc|orr|bic|mov|mvn|lsl|lsr|asr|ror|rrx)s?' + C + '$'),
    ('DP', r'^(tst|teq|cmp|cmn)p?' + C + '$'),
    ('DP', r'^nop' + C + '$'),
    ('LS', r'^(ldr|str)b?t?' + C + '$'),
    ('LM', r'^(ldm|stm)(ia|ib|da|db)?' + C + '$'),
    ('LM', r'^(push|pop)' + C + '$'),
    ('B', r'^bl?' + C + '$'),
    ('SWI', r'^(swi|svc)' + C + '$'),
]


def classify(mn):
    for c, rx in CLASSES:
        if re.match(rx, mn):
            return c
    return 'UND'


def words(n, rnd):
    out = []
    for _ in range(n):
        k = rnd.randrange(8)
        w = rnd.getrandbits(32)
        if k == 1:                                              # the multiply / swap / later-version space
            w = w & ~0x0E0000F0 | 0x90 | rnd.randrange(4) << 5
        elif k == 2:                                            # the PSR space
            w = w & ~0x0D900000 | 0x01000000
            if rnd.random() < 0.5:
                w = w & ~0x000F0FF0 | rnd.choice([0x000F0000, 0x0000F000, 0x0009F000, 0x0008F000, 0x000FF000])
        elif k == 3:
            w = w & 0xF1FFFFFF | rnd.choice([0x06000010, 0x0C000000, 0x0E000000])
        if w >> 28 == 15:
            w ^= 0x10000000
        out.append(w)
    return out


def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 200000
    os.makedirs(W, exist_ok=True)
    ws = words(n, random.Random(1))
    with open(os.path.join(W, 'w.bin'), 'wb') as f:
        f.write(b''.join(struct.pack('<I', w) for w in ws))
    dis = subprocess.run(['arm-none-eabi-objdump', '-b', 'binary', '-m', 'armv3', '-D', os.path.join(W, 'w.bin')],
                         capture_output=True, text=True, check=True).stdout
    ref = []
    for line in dis.split('\n'):
        m = re.match(r'^\s*[0-9a-f]+:\s+([0-9a-f]{8})\s+(\S*)', line)
        if m:
            ref.append((int(m.group(1), 16), m.group(2)))
    assert [w for w, _ in ref] == ws, 'the disassembly does not list the words'
    rtl = subprocess.run([os.environ.get('ARMDEC', os.path.join(T, 'sim/aica/build_armdec/Varm7_dec'))], input='\n'.join('%08x' % w for w in ws),
                         capture_output=True, text=True, check=True).stdout.split('\n')
    bad = 0
    accepted = {}
    seen = {}
    for (w, mn), line in zip(ref, rtl):
        f = line.split()
        mine = f[1]
        if len(f) > 2:
            print('%08x: more than one class' % w)
            bad += 1
        exp = classify(mn)
        seen[mine] = seen.get(mine, 0) + 1
        if exp == mine:
            continue
        dp = (w >> 26 & 3) == 0 and not (w >> 25 & 1 == 0 and w >> 4 & 9 == 9)
        if mine == 'UND' and exp in ('MRS', 'MSR', 'SWP'):
            key = '%s with other bits in its fixed fields -> trap' % exp
        elif mine == 'UND' and exp == 'DP' and dp and (w >> 23 & 3) == 2 and not w >> 20 & 1:
            key = 'a compare without S that is neither MRS nor MSR (printed as the compare) -> trap'
        elif mine == 'UND' and exp == 'DP' and (w >> 25 & 7) == 0 and w >> 4 & 9 == 9:
            key = 'a shift by register with bit 7 set (printed as the data processing) -> trap'
        elif mine == 'DP' and exp == 'UND' and dp and (w >> 21 & 13) == 13 and w >> 16 & 15:
            key = 'MOV / MVN with a number in the unused Rn field (the disassembler wants zeros) -> runs, the field is not looked at'
        else:
            key = None
        if key:
            accepted[key] = accepted.get(key, 0) + 1
        else:
            bad += 1
            if bad <= 30:
                print('%08x: the RTL says %s, the disassembler %s (%s)' % (w, mine, exp, mn or 'undefined'))
    print('%d words: ' % len(ws) + ', '.join('%s %d' % kv for kv in sorted(seen.items())))
    for k, v in sorted(accepted.items()):
        print('accepted: %s (%d)' % (k, v))
    print('ARM DECODE ' + ('PASS' if bad == 0 else 'FAIL (%d)' % bad))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
