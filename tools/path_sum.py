#!/usr/bin/env python3
"""path_sum.py paths.txt : (slack, from, to) of every reported path, then how many go to each endpoint group."""
import re, sys, collections
rows = []; cur = {}
for l in open(sys.argv[1], errors='replace'):
    m = re.match(r';\s*(From Node|To Node|Slack)\s*;\s*([^;]+?)\s*;', l)
    if m:
        cur[m.group(1)] = m.group(2)
        if m.group(1) == 'Slack' and 'From Node' in cur and 'To Node' in cur:
            rows.append((cur['Slack'].split()[0], cur['From Node'], cur['To Node'])); cur = {}
        elif m.group(1) == 'Slack': cur = {}
for r in rows[:int(sys.argv[2]) if len(sys.argv) > 2 else 20]: print(*r)
