import re, sys
# vqm_fix.py <vqm> [mif dir = cpu_mif]: the leading unconnected entries of the atoms' bus concatenations removed (Quartus 25.1 Lite reads them as used bits of the
# port: the MLAB cells' address and data, the DSP blocks' operands), the RAM contents' files pointed to cpu_mif/
p=sys.argv[1]; md=sys.argv[2] if len(sys.argv) > 2 else 'cpu_mif'; s=open(p).read()
n=len(re.findall(r'_unconnected_wire_\d+', s))
s=re.sub(r'\{(\s*\w+_unconnected_wire_\d+\s*,)+\s*', '{', s)
s=s.replace('init_file = "db/', 'init_file = "' + md + '/')
open(p,'w').write(s)
print("unconnected entries", n, "->", len(re.findall(r'_unconnected_wire_\d+', s)))
