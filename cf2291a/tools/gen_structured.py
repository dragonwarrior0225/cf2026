#!/usr/bin/env python3
"""More guessed families (structure that couples gain, risk and cost).  usage: gen_structured.py N family seed > file   (a trailing C on the family adds constraints, e.g. cluC)
conf: gain is high where the cost order is violated; align: the opposite; lowrank: S = a_i * b_j; sparse: few high gains;
clu: teams (high gain inside, high risk across); chain: hidden line (S high for near ids); rcorr: risk follows gain;
pipe: roles in a pipeline with precedence by role; tier: few price tiers + types."""
import sys, numpy as np
def fmt3(a): return np.char.mod('%.3f', a)
def main():
    N = int(sys.argv[1]); fam = sys.argv[2]; seed = int(sys.argv[3])
    rng = np.random.default_rng(seed * 1000003 + N * 7919 + sum(map(ord, fam)) + 77)
    omax = int(rng.choice([2000, 20000, 50000])); pmax = int(rng.choice([100, 1000, 10000]))
    O = rng.integers(0, omax + 1, N); pin = rng.integers(1, pmax + 1, N); pout = rng.integers(1, pmax + 1, N)
    L0 = int(rng.integers(1, 200001)); Q = np.round(rng.uniform(0, 100, N), 3)
    S = rng.uniform(0, 100, (N, N)); R = rng.uniform(0, 1, (N, N))
    M = 0; free_frac = 1.0; width = max(3, N // 3); bfac = float(rng.choice([1.3, 2.0, 3.0]))
    h = rng.permutation(N); edges_extra = []
    cons = fam.endswith('C')
    if cons: fam = fam[:-1]; M = int(rng.choice([N, 3 * N])); free_frac = 0.7
    smith = O / pin; rk = np.argsort(np.argsort(smith)) / (N - 1.0)      # 0 = should go first
    if fam in ('conf', 'align'):
        d = rk[:, None] - rk[None, :]                 # > 0: i should stand after j
        sg = 1.0 if fam == 'conf' else -1.0
        S = np.clip(50 + sg * 45 * np.tanh(3 * d) + rng.normal(0, 12, (N, N)), 0, 100)
        R = rng.uniform(0, 0.5, (N, N))
    elif fam == 'lowrank':
        a = rng.uniform(0, 1, N); b = rng.uniform(0, 1, N)
        S = np.clip(100 * a[:, None] * b[None, :] + rng.normal(0, 5, (N, N)), 0, 100)
        c = rng.uniform(0, 1, N); d = rng.uniform(0, 1, N)
        R = np.clip(c[:, None] * d[None, :] + rng.normal(0, 0.05, (N, N)), 0, 1)
    elif fam == 'sparse':
        S = rng.uniform(0, 10, (N, N)); k = 4
        for i in range(N):
            js = rng.choice(N, size=k, replace=False); S[i, js] = rng.uniform(50, 100, k)
        R = rng.uniform(0, 1, (N, N))
    elif fam == 'clu':
        K = int(rng.choice([5, 10, 25])); t = rng.integers(0, K, N); same = t[:, None] == t[None, :]
        S = np.where(same, rng.uniform(60, 100, (N, N)), rng.uniform(0, 40, (N, N)))
        R = np.where(same, rng.uniform(0, 0.3, (N, N)), rng.uniform(0.4, 1.0, (N, N)))
        if rng.random() < 0.5:                        # the team also decides the size of the output
            O = np.clip((O * (0.3 + 1.4 * t / K)).astype(int), 0, 50000)
    elif fam == 'chain':
        idx = rng.permutation(N); d = np.abs(idx[:, None] - idx[None, :])
        S = np.clip(100 * np.exp(-d / 6.0) + rng.normal(0, 5, (N, N)), 0, 100)
        R = np.clip(d / N + rng.normal(0, 0.05, (N, N)), 0, 1)
    elif fam == 'rcorr':
        S = rng.uniform(0, 100, (N, N)); R = np.clip(S / 100 + rng.normal(0, 0.15, (N, N)), 0, 1)
    elif fam == 'pipe':
        K = 6; t = np.sort(rng.integers(0, K, N)); t = t[rng.permutation(N)]
        TS = np.full((K, K), 20.0)
        for a in range(K):
            TS[a, a] = 45
            if a + 1 < K: TS[a, a + 1] = 85
            if a > 0: TS[a, a - 1] = 30
        S = np.clip(TS[t][:, t] + rng.normal(0, 10, (N, N)), 0, 100)
        TR = rng.uniform(0.1, 0.8, (K, K)); R = np.clip(TR[t][:, t] + rng.normal(0, 0.08, (N, N)), 0, 1)
        O = np.clip((O * (0.2 + 0.3 * t)).astype(int), 0, 50000)
        h = np.argsort(t + rng.normal(0, 0.8, N))     # hidden order roughly follows the pipeline
    elif fam == 'tier':
        tiers = np.array([1, 10, 100, 1000]); tt = rng.integers(0, 4, N)
        pin = tiers[tt] * int(rng.choice([1, 3])); pout = pin * int(rng.choice([2, 4, 5]))
        O = np.clip(np.exp(rng.normal(6.5, 1.2, N)).astype(int), 0, 50000)
        K = 6; t = rng.integers(0, K, N); TS = rng.uniform(10, 90, (K, K)); TR = rng.uniform(0.1, 0.9, (K, K))
        S = np.clip(TS[t][:, t] + rng.normal(0, 8, (N, N)), 0, 100); R = np.clip(TR[t][:, t] + rng.normal(0, 0.08, (N, N)), 0, 1)
    S = np.round(S, 3); R = np.round(R, 3)
    np.fill_diagonal(S, 0); np.fill_diagonal(R, 0)
    posh = np.empty(N, dtype=int); posh[h] = np.arange(N)
    edges = set(); tries = 0
    while len(edges) < M and tries < 50 * M + 100:
        tries += 1; a = int(rng.integers(0, N - 1)); b = int(rng.integers(a + 1, N)); edges.add((int(h[a]), int(h[b])))
    edges = list(edges); rng.shuffle(edges)
    l = np.ones(N, dtype=int); r = np.full(N, N, dtype=int)
    for i in range(N):
        if rng.random() >= free_frac:
            p = posh[i] + 1; l[i] = max(1, p - int(rng.integers(0, width + 1))); r[i] = min(N, p + int(rng.integers(0, width + 1)))
    T = L0; cost = 0
    for k in range(N):
        x = int(h[k]); cost += int(pin[x]) * T + int(pout[x]) * int(O[x]); T += int(O[x])
    B = max(1, min(10**15, int(cost * bfac) + 1))
    out = [f"{N} {L0} {B}"]
    for i in range(N): out.append(f"{Q[i]:.3f} {int(O[i])} {int(pin[i])} {int(pout[i])}")
    Sf = fmt3(S); Rf = fmt3(R)
    for i in range(N): out.append(' '.join(Sf[i]))
    for i in range(N): out.append(' '.join(Rf[i]))
    out.append(str(len(edges)))
    for u, v in edges: out.append(f"{u + 1} {v + 1}")
    for i in range(N): out.append(f"{l[i]} {r[i]}")
    sys.stdout.write('\n'.join(out) + '\n')
    sys.stderr.write(f"fam={fam} N={N} M={len(edges)} free={free_frac} bfac={bfac} omax={omax} pmax={pmax}\n")
main()
