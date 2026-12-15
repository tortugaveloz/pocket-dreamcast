#!/usr/bin/env python3
"""gpu_ta_abl.py : writes /tmp/pocket-dreamcast/abl_ta_<name>/ (a copy of rtl/gpu with one function of gpu_ta taken out: functionally WRONG, for area attribution only; fit them with
tools/gpu_abl.sh-style runs: GPU_SRC=<dir> tools/gpu_fit.sh 1 abl_ta_<name>)."""
import os, re, shutil, glob
T = __import__('os').path.dirname(__import__('os').path.dirname(__import__('os').path.abspath(__file__))); O = '/tmp/pocket-dreamcast'
src = open(T + '/rtl/gpu/gpu_ta.sv').read()
def sub(a, b, s):
    assert a in s, a[:60]
    return s.replace(a, b, 1)
def re_sub(pat, rep, s):
    r, n = re.subn(pat, rep, s, count=1, flags=re.S); assert n == 1, pat[:50]; return r
abl = {}
abl['shift'] = sub("shw = {{56{fix5 && v1[55]}}, shx} >> (fix5 ? sh5 : nc5);", "shw = {{56{fix5 && v1[55]}}, shx};", src)
abl['emit'] = re_sub(r"case \(c\[1\]\.fx\)\n            4'd0: eb <= .*?default: eb <= \{28'b0, offon \? cdel : 36'd0\};\n        endcase", "eb <= {qd[3:0], qc[19:0], qb[19:0], qa[19:0]};", src)
abl['kunit'] = sub("if (kf9) kreg <= (kl20 && kl21) ? ks2 : kl10 ? ks1 : ks0;", "kreg <= 12'sd0;", src)
abl['sat'] = re_sub(r"always_comb begin\n        if \(fx_wrap\) begin\n.*?if \(!fx_dz7\) fixv\[35:27\] = '0;\n        end\n    end", "always_comb fixv = r7[35:0];", src)
abl['box'] = re_sub(r"kill_box <= bempty \|\|.*?\|\| lim_kill;", "kill_box <= lim_kill;", src)
abl['div'] = sub("3'(PO_DIV):  begin sr_we <= 1'b1; sr_wd <= {-ed, 1'b0, dq}; end", "3'(PO_DIV):  begin sr_we <= 1'b1; sr_wd <= '0; end", src)
abl['norm'] = sub("v1 <= acc; nc5 <= lsc(acc);", "v1 <= acc; nc5 <= 6'd0;", src)
abl['strip'] = sub("bad_tri <= vbad[rs0] || vbad[rs1] || vbad[rs2];", "bad_tri <= 1'b0;", src)
for k, v in abl.items():
    d = '%s/abl_ta_%s' % (O, k); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    for f in glob.glob(T + '/rtl/gpu/*.sv'): shutil.copy(f, d)
    open(d + '/gpu_ta.sv', 'w').write(v)
print(' '.join(abl))
