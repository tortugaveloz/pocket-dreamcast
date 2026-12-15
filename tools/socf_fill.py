#!/usr/bin/env python3
"""socf_fill.py <n ALM> : module socf_fill, filler logic for tools/socf_fit.sh (docs/soc200.md section 9): <n> registers, each fed by a 6-input LUT of other registers of the same
stage group (a fixed pseudo-random wiring), in rings of 256 bits with a few cross links, observed through one XOR so that nothing is removed; it takes room in the device the way the rest of the SoC does."""
import sys, random
n = int(sys.argv[1]); random.seed(12345)
W = 256; rings = max(1, n // W)
o = ['module socf_fill (input logic clk, clk100, input logic [11:0] seed_i, output logic o);']
o.append(f'  logic [{W-1}:0] r [{rings}];')
o.append('  logic [%d:0] x;' % (rings - 1))
o.append('  always_ff @(posedge clk100) begin')
for k in range(rings):
    for b in range(W):
        src = [(k, (b + 1) % W)]
        for _ in range(5):
            kk = k if random.random() < 0.9 else random.randrange(rings)
            src.append((kk, random.randrange(W)))
        r_ = lambda i: f'r[{src[i][0]}][{src[i][1]}]'
        t = f'{r_(0)} ^ {r_(1)} ^ ({r_(2)} & {r_(3)}) ^ ({r_(4)} | {r_(5)})'
        if b == 0: t += ' ^ seed_i[%d]' % (k % 12)
        o.append(f'    r[{k}][{b}] <= {t};')
    o.append(f'    x[{k}] <= ^r[{k}];')
o.append('    o <= ^x;')
o.append('  end')
o.append('endmodule')
print('\n'.join(o))
