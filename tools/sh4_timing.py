#!/usr/bin/env python3
"""Rough cycle model of the real SH-4 (200 MHz, dual issue) from Tables 8.2 and 8.3 of the programming manual,
for the loop kernels of tests/bench.  An ESTIMATE: it follows the issue-group pairing rules, the instruction latencies and
issue rates and a one-cycle bubble for a taken BT/BF without delay slot; it ignores cache misses, bus timing and
the exceptions listed in the notes of Table 8.3 except the 'LS-group result used by a store' shortcut.
Instruction tuple: (name, group, srcs, dsts, latency, issue_cycles, kind)   kind: None | 'cbr' (BT/BF) | 'dbr' (delayed)"""
import sys
PAIR = {('MT','MT'),('MT','EX'),('MT','BR'),('MT','LS'),('MT','FE'),('EX','MT'),('EX','BR'),('EX','LS'),('EX','FE'),
        ('BR','MT'),('BR','EX'),('BR','LS'),('BR','FE'),('LS','MT'),('LS','EX'),('LS','BR'),('LS','FE'),('FE','MT'),('FE','EX'),('FE','BR'),('FE','LS')}
def run(body, iters=60):
    ready = {}                     # register -> cycle its value is available
    t = 0; issued_this = 0; last = None   # last: (group, dsts) of the first instruction of the current issue pair
    cyc = 0; first_cycle_of_iter = []
    pend_bubble = 0
    for it in range(iters):
        first_cycle_of_iter.append(cyc)
        i = 0
        while i < len(body):
            ins = body[i]
            name, grp, srcs, dsts, lat, rate, kind = ins
            start = cyc
            # try to pair with the previous instruction (issued in this very cycle)?
            can_pair = False
            if last is not None and last['cycle'] == cyc and (last['grp'], grp) in PAIR and not last['slot_taken']:
                if not any(s in last['dsts'] for s in srcs) and not any(d in last['dsts'] for d in dsts):
                    # operands must be ready
                    if all(ready.get(s, 0) <= cyc for s in srcs): can_pair = True
            if not can_pair:
                # new issue cycle: wait for operands
                c = max(cyc + (1 if last is not None and last['cycle'] == cyc else 0), pend_bubble)
                for s in srcs: c = max(c, ready.get(s, 0))
                cyc = c
                last = {'cycle': cyc, 'grp': grp, 'dsts': list(dsts), 'slot_taken': False}
            else:
                last['slot_taken'] = True
            for d in dsts: ready[d] = cyc + lat
            if rate > 1:                       # CO instruction occupying the issue slot for several cycles
                cyc += rate - 1; last['slot_taken'] = True
            if kind == 'cbr':
                pend_bubble = cyc + 2          # next fetch two cycles after: one bubble
            i += 1
    n = len(first_cycle_of_iter)
    return (first_cycle_of_iter[-1] - first_cycle_of_iter[10]) / (n - 1 - 10)
KERN = {
 'memcpy (2 words/iter)': [('mov.l @r4+,r0','LS',['r4'],['r4','r0'],2,1,None) , ('mov.l @r4+,r1','LS',['r4'],['r4','r1'],2,1,None),
                           ('mov.l r0,@r5','LS',['r0','r5'],[],1,1,None), ('mov.l r1,@(4,r5)','LS',['r1','r5'],[],1,1,None),
                           ('dt r6','EX',['r6'],['r6','T'],1,1,None), ('bf/s','BR',['T'],[],1,1,'dbr'), ('add #8,r5','EX',['r5'],['r5'],1,1,None)],
 'memcpy1 (1 word/iter)': [('mov.l @r4+,r0','LS',['r4'],['r4','r0'],2,1,None), ('mov.l r0,@r5','LS',['r0','r5'],[],1,1,None),
                           ('add #4,r5','EX',['r5'],['r5'],1,1,None), ('dt r6','EX',['r6'],['r6','T'],1,1,None), ('bf','BR',['T'],[],1,1,'cbr')],
 'sumload (2 words/iter)': [('mov.l @r4+,r0','LS',['r4'],['r4','r0'],2,1,None), ('mov.l @r4+,r1','LS',['r4'],['r4','r1'],2,1,None),
                            ('add r0,r3','EX',['r0','r3'],['r3'],1,1,None), ('add r1,r3','EX',['r1','r3'],['r3'],1,1,None),
                            ('dt r6','EX',['r6'],['r6','T'],1,1,None), ('bf','BR',['T'],[],1,1,'cbr')],
 'mulloop': [('mov.l @r4+,r0','LS',['r4'],['r4','r0'],2,1,None), ('mov.l @r7+,r1','LS',['r7'],['r7','r1'],2,1,None),
             ('mul.l r0,r1','CO',['r0','r1'],['MACL'],4,2,None), ('sts macl,r2','CO',['MACL'],['r2'],3,1,None),
             ('add r2,r3','EX',['r2','r3'],['r3'],1,1,None), ('dt r6','EX',['r6'],['r6','T'],1,1,None), ('bf','BR',['T'],[],1,1,'cbr')],
}
for k, b in KERN.items(): print('%-26s %5.1f cycles/iteration at 200 MHz  (%d instructions)' % (k, run(b), len(b)))
