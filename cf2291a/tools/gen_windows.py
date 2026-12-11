#!/usr/bin/env python3
"""genwin.py N seed frac width M bfac > file : random matrices, a share `frac` of the agents gets a position window of
total width about `width` around its place in a hidden random order, M precedence pairs consistent with that order,
budget = bfac * cost of the hidden order."""
import sys, numpy as np
N = int(sys.argv[1]); seed = int(sys.argv[2]); frac = float(sys.argv[3]); width = int(sys.argv[4]); M = int(sys.argv[5]); bfac = float(sys.argv[6])
rng = np.random.default_rng(seed * 7919 + N)
omax = int(rng.choice([200, 2000, 20000, 50000])); pmax = int(rng.choice([10, 100, 1000, 10000]))
O = rng.integers(0, omax + 1, N); pin = rng.integers(1, pmax + 1, N); pout = rng.integers(1, pmax + 1, N)
L0 = int(rng.integers(1, 200001))
Q = np.round(rng.uniform(0, 100, N), 3)
S = np.round(rng.uniform(0, 100, (N, N)), 3); R = np.round(rng.uniform(0, 1, (N, N)), 3)
np.fill_diagonal(S, 0); np.fill_diagonal(R, 0)
h = rng.permutation(N); posh = np.empty(N, dtype=int); posh[h] = np.arange(N)
edges = set(); tries = 0
while len(edges) < M and tries < 50 * M + 100:
    tries += 1; a = int(rng.integers(0, N - 1)); b = int(rng.integers(a + 1, N)); edges.add((int(h[a]), int(h[b])))
edges = list(edges)
l = np.ones(N, dtype=int); r = np.full(N, N, dtype=int)
for i in range(N):
    if rng.random() < frac:
        p = posh[i] + 1
        l[i] = max(1, p - int(rng.integers(0, width + 1))); r[i] = min(N, p + int(rng.integers(0, width + 1)))
T = L0; cost = 0
for k in range(N):
    x = int(h[k]); cost += int(pin[x]) * T + int(pout[x]) * int(O[x]); T += int(O[x])
B = max(1, min(10**15, int(cost * bfac) + 1))
out = ["%d %d %d" % (N, L0, B)]
for i in range(N): out.append("%.3f %d %d %d" % (Q[i], O[i], pin[i], pout[i]))
for Mx in (S, R):
    f = np.char.mod('%.3f', Mx)
    for i in range(N): out.append(' '.join(f[i]))
out.append(str(len(edges)))
for u, v in edges: out.append("%d %d" % (u + 1, v + 1))
for i in range(N): out.append("%d %d" % (l[i], r[i]))
sys.stdout.write('\n'.join(out) + '\n')
