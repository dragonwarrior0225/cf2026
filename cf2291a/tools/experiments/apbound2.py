# apbound2.py INSTANCE ORDER_FILE : F of the order, plain bound (assignment + cheapest cost), cost-aware assignment bound
import sys, numpy as np
from scipy.optimize import linear_sum_assignment
def read(fn):
    t = open(fn).read().split(); p = 0
    N = int(t[0]); L0 = int(t[1]); B = int(t[2]); p = 3
    A = np.array(t[p:p + 4 * N], dtype=float).reshape(N, 4); p += 4 * N
    S = np.array(t[p:p + N * N], dtype=float).reshape(N, N); p += N * N
    R = np.array(t[p:p + N * N], dtype=float).reshape(N, N); p += N * N
    M = int(t[p]); p += 1 + 2 * M
    return N, L0, B, A[:, 0], A[:, 1], A[:, 2], A[:, 3], S, R, M
def cost_of(order, L0, O, pin, pout):
    T = L0; c = 0.0
    for x in order: c += pin[x] * T + pout[x] * O[x]; T += O[x]
    return c
N, L0, B, Q, O, pin, pout, S, R, M = read(sys.argv[1])
pi = np.array(open(sys.argv[2]).read().split(), dtype=int) - 1
G = S[pi[:-1], pi[1:]].sum(); E = R[pi[:-1], pi[1:]].sum(); C = cost_of(pi, L0, O, pin, pout)
F = np.log(Q.sum() + G) - C / B - 0.002 * E
sm = np.lexsort((np.arange(N), O / pin))           # cheapest order when nothing else matters
Cs = cost_of(sm, L0, O, pin, pout)
lam = 1.0 / (Q.sum() + G)
W = lam * S - 0.002 * R
def ap(Wm):
    n = N + 1; Mx = np.zeros((n, n)); Mx[:N, :N] = Wm; np.fill_diagonal(Mx, -1e9)
    r, c = linear_sum_assignment(-Mx); return Mx[r, c].sum(), c
const = np.log(Q.sum() + G) - G * lam
v0, _ = ap(W)
ub0 = const + v0 - Cs / B
# unavoidable extra cost of the neighbours x -> y: every agent between them in the cheap order is on the wrong side of one of them
o = sm; Oo = O[o]; Po = pin[o]
I = np.abs(np.outer(Oo, Po) - np.outer(Po, Oo))    # I[c][a]: cost of having c and a in the wrong order
pen = np.zeros((N, N))
idx = np.arange(N)
for a in range(N):
    Mn = np.minimum(I[:, a][:, None], I)           # [c][b]
    cs = np.cumsum(Mn, axis=0)
    row = np.zeros(N)
    b = idx[a + 2:]                                 # b > a + 1: c in (a, b)
    row[a + 2:] = cs[b - 1, b] - cs[a, b]
    b = idx[:max(a - 1, 0)]                         # b < a - 1: c in (b, a)
    if len(b): row[:a - 1] = cs[a - 1, b] - cs[b, b]
    row[:a] += I[a, :a]                             # the pair itself stands in the wrong order
    pen[a] = row
P = np.zeros((N, N)); P[np.ix_(o, o)] = pen
v1, col = ap(W - P / (2.0 * B))
ub1 = const + v1 - Cs / B
pts = lambda f: 100.0 * np.exp(f) / (Q.sum() + 100.0 * (N - 1))
used = P[pi[:-1], pi[1:]].sum() / (2.0 * B)
print("%s N=%d M=%d: F=%.5f (%.3f pts) cost/B %.4f cheapest %.4f | plain bound +%.2f%% | cost-aware bound +%.2f%% | penalty of the order %.4f vs real extra cost %.4f" % (
    sys.argv[1].split('/')[-1], N, M, F, pts(F), C / B, Cs / B, 100 * (ub0 - F), 100 * (ub1 - F), used, (C - Cs) / B))
