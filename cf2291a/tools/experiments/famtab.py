# famtab.py : official per-test points of every submission, by generator family (tests t and t+13 are the same family)
import pickle
rows = pickle.load(open('official_rows.pkl','rb'))
cols = [[float(x[3]) for x in r] for r in rows[:3]]
v5 = [x[3] for x in pickle.load(open('official_v5.pkl','rb'))]
v6 = [float(x) for x in open('v6_official.txt').read().split()]
allc = cols + [v5, v6]; names = ['v1','v2','v4','v5','v6']
print('fam tests   ' + ' '.join('%8s' % n for n in names) + '   v1->v2  v2->v4  v4->v6  (%, mean of the family)')
for f in range(13):
    ts = [f] + ([f + 13] if f + 13 < 25 else [])
    for t in ts: print('F%-2d  t%-2d   ' % (f + 1, t + 1) + ' '.join('%8.3f' % c[t] for c in allc))
    g = lambda a, b: 100 * sum(allc[b][t] / allc[a][t] - 1 for t in ts) / len(ts)
    print('              %s %+7.2f %+7.2f %+7.2f' % (' ' * 44, g(0, 1), g(1, 2), g(2, 4)))
