# sban.py LOGTAG BASE TAG... : budget-bound sets, differences against the base by budget tightness and by constraint kind
import re, math, collections, sys
log = sys.argv[1]
def load(t):
    d = {}
    for l in open('res/%s_%s.txt' % (log, t)):
        p = l.split()
        if len(p) == 3: d.setdefault(p[0], []).append(float(p[2]))
    return {k: sum(v) / len(v) for k, v in d.items()}
tags = sys.argv[3:]
base = load(sys.argv[2]); D = {t: load(t) for t in tags}
def grp(n):
    m = re.match(r't(\d+)_', n)
    if m: return ['eps %.1f%%' % (int(m.group(1)) / 10.0), 'constr' if re.search(r'C_|typc|rcc|geoc|rand|gain|risk|cost', n) else 'free']
    m = re.match(r'tb_\d+_([a-z]+)\d+e(\d+)', n)
    return ['old tb e%s' % m.group(2), 'free' if m.group(1) == 'free' else 'constr']
G = collections.defaultdict(list)
keys = [k for k in base if all(k in D[t] for t in tags)]
for k in keys:
    for g in grp(k): G[g].append(k)
    G['ALL'].append(k)
print('zeros: base', sum(1 for k in keys if base[k] == 0), {t: sum(1 for k in keys if D[t][k] == 0) for t in tags})
print('%-12s %4s' % ('group', 'n') + ''.join('%18s' % t for t in tags))
for g in sorted(G):
    ks = [k for k in G[g] if base[k] > 0 and all(D[t][k] > 0 for t in tags)]
    row = '%-12s %4d' % (g, len(ks))
    for t in tags:
        v = [100 * (D[t][k] / base[k] - 1) for k in ks]; m = sum(v) / len(v); se = math.sqrt(sum((x - m) ** 2 for x in v) / max(1, len(v) - 1) / len(v))
        row += '   %+7.3f +-%.3f' % (m, se)
    print(row)
