# faman.py BASETAG TAG ... : per-family mean relative difference (%) against the base, pairing instance+seed; last line: all, with standard error
import sys, re, collections, math
def load(t):
    d = {}
    for l in open('res/%s.txt' % t):
        p = l.split()
        if len(p) == 3: d[(p[0], p[1])] = float(p[2])
    return d
def fam(n):
    m = re.match(r'tb_\d+_([a-z]+)', n)
    if m: return 'tb_' + m.group(1)
    return n.split('_')[0]
tags = sys.argv[1:]; D = [load(t) for t in tags]; base = D[0]
keys = sorted(set.intersection(*[set(d) for d in D]))
fams = sorted(set(fam(k[0]) for k in keys))
print('%-10s %4s' % ('family', 'n') + ''.join('%16s' % t[-15:] for t in tags[1:]))
for f in fams + ['ALL']:
    ks = [k for k in keys if f == 'ALL' or fam(k[0]) == f]
    row = '%-10s %4d' % (f, len(ks))
    for d in D[1:]:
        v = [100.0 * (d[k] / base[k] - 1) for k in ks]; m = sum(v) / len(v)
        if f == 'ALL':
            se = math.sqrt(sum((x - m) ** 2 for x in v) / max(1, len(v) - 1) / len(v)); row += '  %+7.3f+-%.3f ' % (m, se)
        else: row += '%+15.3f%%' % m
    print(row)
