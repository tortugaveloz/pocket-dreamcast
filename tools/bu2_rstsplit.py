#!/usr/bin/env python3
"""bu2_rstsplit.py <file.sv> <N> [signal, default rst] : gives a module N private copies of its reset input (a register vector `<sig>v`, dont_merge, preserve, reset in the declaration)
   and spreads the uses of <sig> in the module body over them in source order (a register copy of the reset has a fan-out of about 1/N of the uses; the reset reaches every
   register one clock later, all of them alike).  Uses behind a '.' (port connections) and in comments are left alone.  Idempotent: a file that already has the vector is refused."""
import re, sys
f = sys.argv[1]; n = int(sys.argv[2]); sig = sys.argv[3] if len(sys.argv) > 3 else 'rst'
t = open(f).read()
if (sig + 'v') in t and 'bu2_rstsplit' in t: sys.exit('already split: ' + f)
m = re.search(r'^\);\s*$', t, re.M)
head, body = t[:m.end()], t[m.end():]
lines = body.split('\n'); uses = 0
pat = re.compile(r'(?<![\w.$])' + sig + r'(?![\w])')
for i, l in enumerate(lines):
    code = l.split('//')[0]
    uses += len(pat.findall(code))
chunk = max(1, -(-uses // n)); k = [0]
def sub(l):
    if l.strip().startswith('//'): return l
    c, _, cm = l.partition('//')
    def r(mm):
        i = min(k[0] // chunk, n - 1); k[0] += 1
        return '%sv[%d]' % (sig, i)
    return pat.sub(r, c) + (('//' + cm) if _ else '')
lines = [sub(l) for l in lines]
decl = "\n  (* dont_merge, preserve *) logic [%d:0] %sv = {%d{1'b1}}; always_ff @(posedge clk) %sv <= {%d{%s}};      // bu2_rstsplit.py: %d private copies of the reset for the uses of this module (fan-out)" % (n - 1, sig, n, sig, n, sig, n)
open(f, 'w').write(head + decl + '\n'.join(lines))
print('%s: %d uses over %d copies' % (f, uses, n))
