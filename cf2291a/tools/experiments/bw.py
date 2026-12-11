# bw.py INSTANCE REF_ORDER ORDER : how far the order is from the reference (cheapest) order
import sys, numpy as np
t = open(sys.argv[1]).read().split(); N = int(t[0])
ref = [int(x) - 1 for x in open(sys.argv[2]).read().split()]; p = [int(x) - 1 for x in open(sys.argv[3]).read().split()]
rk = np.empty(N, int); rk[ref] = np.arange(N)
r = rk[p]                       # reference ranks along the order
disp = np.abs(r - np.arange(N))
# inversion span of every agent: how far (in rank) the farthest agent that stands on the wrong side of it is
span = np.zeros(N, int)
mx = np.maximum.accumulate(r); mn = np.minimum.accumulate(r[::-1])[::-1]
span = np.maximum(mx - r, r - mn)
holes = max(len(set(p[:k]) - set(ref[:k])) for k in range(1, N))
print('%-22s disp mean %.1f p90 %d max %d | inversion span mean %.1f p90 %d max %d | most holes %d' % (sys.argv[3].split('/')[-1], disp.mean(), np.percentile(disp, 90), disp.max(), span.mean(), np.percentile(span, 90), span.max(), holes))
