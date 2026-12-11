# anrel.py TAGS(comma) VA VB : release-vs-release, runs of all tags averaged per instance, per family + overall
import collections, math, sys
tags, va, vb = sys.argv[1].split(','), sys.argv[2], sys.argv[3]
d = collections.defaultdict(lambda: collections.defaultdict(list))
for t in tags:
    for l in open('hist/res_%s.txt' % t):
        p = l.split()
        if len(p) == 3: d[p[0].split('__', 1)[1]][p[1]].append(float(p[2]))
def fam(b):
    s = b.split('_')
    if s[0] == 'w': return 'w%s' % s[1]
    if s[0] == 'tb': return 'tb_' + ''.join(c for c in s[2] if c.isalpha())[:4]
    return s[0]
def stat(x):
    n = len(x); m = sum(x) / n; se = math.sqrt(sum((a - m) ** 2 for a in x) / max(1, n - 1) / n); return m, se, n
grp = collections.defaultdict(list); zero = [0, 0]; tot = [0.0, 0.0]
for b, v in d.items():
    if not v[va] or not v[vb]: continue
    a = sum(v[va]) / len(v[va]); c = sum(v[vb]) / len(v[vb])
    zero[0] += a <= 0; zero[1] += c <= 0; tot[0] += a; tot[1] += c
    if a > 0 and c > 0:
        r = 100 * (c / a - 1); grp[fam(b)].append(r); grp['ALL'].append(r)
        grp['ALL win' if b.startswith('w_') else 'ALL std'].append(r)
for f in sorted(grp, key=lambda s: (s.startswith('ALL'), s)):
    m, se, n = stat(grp[f]); x = grp[f]
    print('%-10s n=%3d  %+.3f +- %.3f %%   better %d worse %d' % (f, n, m, se, sum(a > 1e-9 for a in x), sum(a < -1e-9 for a in x)))
print('zero scores: v%s %d, v%s %d; sum of points v%s %.3f v%s %.3f' % (va, zero[0], vb, zero[1], va, tot[0], vb, tot[1]))
