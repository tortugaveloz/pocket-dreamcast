#!/usr/bin/env python3
"""cmp_dump.py a.dump b.dump : show differing words (dump area = last 96 bytes: r0..r15, macl, mach, pr, t, gbr)."""
import sys, struct
a = open(sys.argv[1],'rb').read(); b = open(sys.argv[2],'rb').read()
names = [f"r{i}" for i in range(16)] + ["macl","mach","pr","t","gbr"]
n = min(len(a), len(b)) // 4
if len(a) != len(b): print("length", len(a), len(b))
base = len(a) - 96
cnt = 0
for i in range(n):
    x = struct.unpack_from('<I', a, 4*i)[0]; y = struct.unpack_from('<I', b, 4*i)[0]
    if x != y:
        off = 4*i
        nm = names[(off-base)//4] if base <= off < base+84 else f"mem+{off:#x}"
        print(f"{nm:10s} ref={x:08x} rtl={y:08x}")
        cnt += 1
        if cnt > 25: break
