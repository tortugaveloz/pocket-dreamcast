#!/usr/bin/env python3
# mut_patterns.py : every mutation of the tree's lists must still apply to the RTL (its old text is in its file). A
# mutation whose pattern the RTL has left behind is not run by the mutate scripts, and says nothing about the design:
# eleven of the GPU's list were in that state on 2026-11-10, after two changes to the lines they named.
#   tools/mutations.txt (rtl/), tools/gpu_mutations.txt (rtl/gpu/), tools/soc_mutations.txt (rtl/soc/),
#   tools/arm_mutations.txt, tools/chan_mutations.txt, tools/reg_mutations.txt, tools/dsp_mutations.txt,
#   tools/mix_mutations.txt (rtl/aica/)
#   tools/top_mutations.txt (rtl/aica/)
# Exit code 0 = all of them apply.
import os
import sys

root = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
bad = 0
for lst, sub in (('mutations.txt', 'rtl'), ('gpu_mutations.txt', 'rtl/gpu'), ('soc_mutations.txt', 'rtl/soc'),
                 ('arm_mutations.txt', 'rtl/aica'), ('chan_mutations.txt', 'rtl/aica'),
                 ('reg_mutations.txt', 'rtl/aica'), ('dsp_mutations.txt', 'rtl/aica'),
                 ('mix_mutations.txt', 'rtl/aica'),
                 ('top_mutations.txt', 'rtl/aica'), ('mem_mutations.txt', 'rtl/mem'), ('sys_mutations.txt', 'rtl/soc')):
    path = os.path.join(root, 'tools', lst)
    if not os.path.exists(path):
        continue
    n = 0
    names = set()
    for line in open(path):
        line = line.rstrip('\n')
        if not line.strip() or line.startswith('#'):
            continue
        f = line.split(' @@ ')
        n += 1
        if len(f) < 4:
            print(f'{lst}: {f[0]}: not a mutation line'); bad += 1
            continue
        if f[0] in names:
            print(f'{lst}: {f[0]}: the name is there twice'); bad += 1
        names.add(f[0])
        src = os.path.join(root, sub, f[1])
        old = f[2].replace('\\n', '\n')
        if not os.path.exists(src):
            print(f'{lst}: {f[0]}: no file {f[1]}'); bad += 1
        elif old not in open(src).read():
            print(f'{lst}: {f[0]}: pattern not found in {f[1]}'); bad += 1
        elif old == f[3].replace('\\n', '\n'):
            print(f'{lst}: {f[0]}: the new text is the old one'); bad += 1
    print(f'{lst}: {n} mutations')
print('MUTATION PATTERNS ' + ('PASS' if bad == 0 else f'FAIL ({bad})'))
sys.exit(1 if bad else 0)
