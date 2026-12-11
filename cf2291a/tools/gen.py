#!/usr/bin/env python3
"""Instance generator for local testing (my own guess of plausible families; the real generator is unknown).
usage: gen.py N family seed > file
families: rand, cost, gain, risk, tight, free, mix; with structured matrices: rc (row / column effects), typ (agent
types), geo (latent positions), and rcc, typc, geoc (the same with light constraints)"""
import sys, numpy as np

def fmt3(a):
    return np.char.mod('%.3f', a)

def main():
    N = int(sys.argv[1]); fam = sys.argv[2]; seed = int(sys.argv[3])
    rng = np.random.default_rng(seed * 1000003 + N * 7919 + sum(map(ord, fam)))
    if fam == 'mix':
        fam = ['rand', 'cost', 'gain', 'risk', 'tight', 'free'][seed % 6]
    # ---- agents
    omax = int(rng.choice([200, 2000, 20000, 50000]))
    pmax = int(rng.choice([10, 100, 1000, 10000]))
    O = rng.integers(0, omax + 1, N)
    pin = rng.integers(1, pmax + 1, N)
    pout = rng.integers(1, pmax + 1, N)
    L0 = int(rng.integers(1, 200001))
    Q = np.round(rng.uniform(0, 100, N), 3)
    S = np.round(rng.uniform(0, 100, (N, N)), 3)
    R = np.round(rng.uniform(0, 1, (N, N)), 3)
    smith = O / pin
    # hidden feasible order
    h = rng.permutation(N)                # h[k] = agent at position k
    Mmax = min(5000, N * (N - 1) // 2)
    M = int(rng.choice([0, N // 2, N, 3 * N, 10 * N])); M = min(M, Mmax)
    free_frac = float(rng.choice([1.0, 0.7, 0.3, 0.0]))
    width = int(rng.choice([max(1, N // 50), max(2, N // 10), max(3, N // 3)]))
    bfac = float(rng.choice([1.0, 1.05, 1.3, 2.0]))
    local_edges = bool(rng.integers(0, 2))
    if fam == 'cost':
        # order close to the cheap (Smith) order, tight budget, bland gains/risks
        noise = rng.normal(0, 0.15, N) * N
        h = np.argsort(np.argsort(smith) + noise)
        S = np.round(rng.uniform(30, 70, (N, N)), 3); R = np.round(rng.uniform(0, 0.2, (N, N)), 3)
        bfac = float(rng.choice([1.0, 1.02, 1.1]))
    elif fam == 'exact':
        # the hidden order is the cheapest order of all and the budget is exactly its cost
        h = np.argsort(smith, kind='stable')
        bfac = 1.0
        M = int(rng.choice([0, N, 5 * N])); M = min(M, Mmax)
        free_frac = float(rng.choice([0.0, 0.5])); width = int(rng.choice([max(1, N // 20), max(2, N // 5)]))
    elif fam == 'gain':
        Q = np.round(rng.uniform(0, 20, N), 3)
        S = np.round(rng.uniform(0, 30, (N, N)), 3)
        k = max(1, N // 20)
        for i in range(N):
            js = rng.choice(N, size=min(N, k), replace=False)
            S[i, js] = np.round(rng.uniform(60, 100, len(js)), 3)
        R = np.round(rng.uniform(0, 0.1, (N, N)), 3)
        bfac = float(rng.choice([2.0, 5.0]))
    elif fam == 'risk':
        R = np.round(rng.uniform(0.5, 1.0, (N, N)), 3)
        k = max(1, N // 15)
        for i in range(N):
            js = rng.choice(N, size=min(N, k), replace=False)
            R[i, js] = np.round(rng.uniform(0, 0.3, len(js)), 3)
        S = np.round(rng.uniform(20, 80, (N, N)), 3)
        bfac = float(rng.choice([1.5, 3.0]))
    elif fam == 'tight':
        M = Mmax if N > 20 else min(Mmax, 3 * N)
        free_frac = 0.1; width = max(1, N // 25); local_edges = True
    elif fam == 'free':
        M = 0; free_frac = 1.0
    elif fam in ('rc', 'typ', 'geo', 'rcc', 'typc', 'geoc'):
        # structured matrices: row/column effects, agent types, latent positions; the "c" variants add light constraints
        if len(fam) > 3 or fam == 'rcc':
            M = int(rng.choice([N // 2, N, 3 * N])); free_frac = float(rng.choice([1.0, 0.7])); width = max(3, N // 3)
        else:
            M = 0; free_frac = 1.0
        bfac = float(rng.choice([1.3, 2.0, 5.0]))
        base = fam[:2] if fam.startswith('rc') else fam[:3]
        if base == 'rc':
            a_ = rng.uniform(0, 1, N); b_ = rng.uniform(0, 1, N); c_ = rng.uniform(0, 1, N); d_ = rng.uniform(0, 1, N)
            S = np.clip(40 * a_[:, None] + 40 * b_[None, :] + rng.uniform(0, 20, (N, N)), 0, 100)
            R = np.clip(0.4 * c_[:, None] + 0.4 * d_[None, :] + rng.uniform(0, 0.2, (N, N)), 0, 1)
        elif base == 'typ':
            K = int(rng.choice([4, 8, 16])); ty = rng.integers(0, K, N)
            TS = rng.uniform(10, 90, (K, K)); TR = rng.uniform(0.1, 0.9, (K, K))
            S = np.clip(TS[ty][:, ty] + rng.normal(0, 5, (N, N)), 0, 100)
            R = np.clip(TR[ty][:, ty] + rng.normal(0, 0.05, (N, N)), 0, 1)
        else:
            xy = rng.uniform(0, 1, (N, 2)); dd = np.sqrt(((xy[:, None, :] - xy[None, :, :]) ** 2).sum(-1))
            S = np.clip(100 * np.exp(-dd / 0.15) + rng.normal(0, 4, (N, N)), 0, 100)
            R = np.clip(dd / 1.2 + rng.normal(0, 0.05, (N, N)), 0, 1)
        S = np.round(S, 3); R = np.round(R, 3)
    elif fam == 'loose':
        # generous budget, light constraints: the neighbour terms decide
        bfac = float(rng.choice([3.0, 10.0, 30.0]))
        M = int(rng.choice([0, N // 2, 2 * N]))
        free_frac = float(rng.choice([1.0, 0.7, 0.4]))
        width = max(3, N // 3)
        local_edges = False
    np.fill_diagonal(S, 0); np.fill_diagonal(R, 0)
    posh = np.empty(N, dtype=int); posh[h] = np.arange(N)
    # precedence edges consistent with h
    edges = set()
    tries = 0
    while len(edges) < M and tries < 50 * M + 100:
        tries += 1
        a = int(rng.integers(0, N - 1))
        if local_edges:
            b = a + 1 + int(rng.integers(0, max(1, N // 8)))
            if b >= N: continue
        else:
            b = int(rng.integers(a + 1, N))
        edges.add((int(h[a]), int(h[b])))
    edges = list(edges); rng.shuffle(edges)
    # windows around hidden positions
    l = np.ones(N, dtype=int); r = np.full(N, N, dtype=int)
    for i in range(N):
        if rng.random() >= free_frac:
            p = posh[i] + 1
            l[i] = max(1, p - int(rng.integers(0, width + 1)))
            r[i] = min(N, p + int(rng.integers(0, width + 1)))
    # budget from the hidden order
    T = L0; cost = 0
    for k in range(N):
        x = int(h[k]); cost += int(pin[x]) * T + int(pout[x]) * int(O[x]); T += int(O[x])
    B = max(1, min(10**15, int(cost * bfac) + (0 if bfac == 1.0 else 1)))
    out = []
    out.append(f"{N} {L0} {B}")
    for i in range(N):
        out.append(f"{Q[i]:.3f} {int(O[i])} {int(pin[i])} {int(pout[i])}")
    Sf = fmt3(S); Rf = fmt3(R)
    for i in range(N): out.append(' '.join(Sf[i]))
    for i in range(N): out.append(' '.join(Rf[i]))
    out.append(str(len(edges)))
    for u, v in edges: out.append(f"{u + 1} {v + 1}")
    for i in range(N): out.append(f"{l[i]} {r[i]}")
    sys.stdout.write('\n'.join(out) + '\n')
    sys.stderr.write(f"fam={fam} N={N} M={len(edges)} free={free_frac} width={width} bfac={bfac} omax={omax} pmax={pmax}\n")

main()
