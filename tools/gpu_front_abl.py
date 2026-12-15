#!/usr/bin/env python3
"""gpu_front_abl.py : /tmp/pocket-dreamcast/abl_front_<name>/ : a copy of rtl/gpu with one function of tsp_front (or the ISP / glue: prefix isp_ / top_) taken out (functionally WRONG: area attribution only)."""
import os, re, shutil, glob
T = __import__('os').path.dirname(__import__('os').path.dirname(__import__('os').path.abspath(__file__))); O = '/tmp/pocket-dreamcast'
def sub(a, b, s):
    assert a in s, a[:70]
    return s.replace(a, b, 1)
fr = open(T + '/rtl/gpu/tsp_front.sv').read(); isp = open(T + '/rtl/gpu/isp_tile.sv').read(); top = open(T + '/rtl/gpu/gpu_top.sv').read()
abl = {}   # name -> (file, text)
abl['front_mip'] = ('tsp_front.sv', sub("lvl8 <= lvl;", "lvl8 <= 4'd0;", fr))
abl['front_col'] = ('tsp_front.sv', sub("cp[j] <= ca[j] * cb_;", "cp[j] <= {ca[j][26:0], cb_};", fr))
abl['front_fog'] = ('tsp_front.sv', sub("fg_t8 <= fg_h7 + fg_m7[15:8];", "fg_t8 <= 8'd0;", fr))
abl['isp_skip'] = ('isp_tile.sv', sub("parameter bit SKIP     = 1'b1,", "parameter bit SKIP     = 1'b0,", isp))
abl['isp_autosort'] = ('gpu_top.sv', sub(".AUTOSORT(AUTOSORT), .MODVOL(MODVOL), .HOLD(HOLD_ON)", ".AUTOSORT(1'b0), .MODVOL(MODVOL), .HOLD(HOLD_ON)", top))
abl['top_wb'] = ('gpu_top.sv', sub("assign wb_pix   = wbr_n[9:0];", "assign wb_pix   = '0;", top))
abl['top_cb'] = ('gpu_top.sv', sub("if (w_rec_we) begin cb[w_rec_k][63:48] <= w_rec_d[15:0]; cb[3'(w_rec_k) + 3'd1][47:0] <= w_rec_d[63:16]; end", "if (w_rec_we) begin cb[0] <= w_rec_d; end", top))
for k, (fn, txt) in abl.items():
    d = '%s/abl_%s' % (O, k); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    for f in glob.glob(T + '/rtl/gpu/*.sv'): shutil.copy(f, d)
    open(d + '/' + fn, 'w').write(txt)
print(' '.join(abl))
