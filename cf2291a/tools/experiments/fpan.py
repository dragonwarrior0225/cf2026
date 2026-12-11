import sys, re, collections, math
f = sys.argv[1]
d = collections.defaultdict(dict)
for ln in open(f):
    p = ln.split()
    if len(p) < 3: continue
    try: d[p[0].split('__')[-1]][p[1]] = float(p[2])
    except: pass
fam = collections.defaultdict(list)
for k, v in d.items():
    if all(x in v for x in ('1', '2', '4', '9')) and v['1'] > 0:
        m = re.match(r'(.*?)_(\d+)(_\d+)?$', k)
        name = re.sub(r'_\d+$', '', k)
        name = re.sub(r'_\d+$', '', name)
        fam[name].append((k, v))
print("%-14s %2s %8s %8s %8s %8s  %s" % ("family", "n", "pts(v6)", "v1->v2", "v2->v4", "v4->v6", "per-instance v1->v2 / v2->v4"))
rows = []
for name, lst in fam.items():
    g12 = [100 * (v['2'] / v['1'] - 1) for k, v in lst]
    g24 = [100 * (v['4'] / v['2'] - 1) for k, v in lst]
    g49 = [100 * (v['9'] / v['4'] - 1) for k, v in lst]
    pts = sum(v['9'] for k, v in lst) / len(lst)
    rows.append((sum(g12) / len(g12), name, len(lst), pts, sum(g24) / len(g24), sum(g49) / len(g49), ' '.join('%.1f/%.1f' % (a, b) for a, b in zip(g12, g24))))
for r in sorted(rows, reverse=True):
    print("%-14s %2d %8.2f %+8.2f %+8.2f %+8.2f  %s" % (r[1], r[2], r[3], r[0], r[4], r[5], r[6][:120]))
