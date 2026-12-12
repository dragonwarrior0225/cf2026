#!/usr/bin/env python3
"""Independent reference for the probe statistics: instance_stats.py INSTANCE... -> one JSON line per instance {field: code}."""
import json
import math
import sys
import numpy as np


def pz2(x, mul, top):
    v = int(x * mul + 0.5)
    return 0 if v < 0 else top if v > top else v


def pz(x, top):
    return pz2(x, float(top), top)


def poct(v):
    e = 0
    while (v >> (e + 1)) > 0:
        e += 1
    return 2 * e + (1 if 2 * v >= (3 << e) else 0)


def pcor(cov, va, vb, top):
    return pz((cov / math.sqrt(va * vb) + 1.0) * 0.5, top) if va > 0 and vb > 0 else top // 2


def milli(tok):
    if '.' in tok:
        a, b = tok.split('.')
        return int(a) * 1000 + int((b + '000')[:3])
    return int(tok) * 1000


def stats(path):
    tk = open(path).read().split()
    p = 0
    N, L0, B = int(tk[0]), int(tk[1]), int(tk[2]); p = 3
    Q = []; O = []; PI = []; PO = []
    for i in range(N):
        Q.append(milli(tk[p])); O.append(int(tk[p + 1])); PI.append(int(tk[p + 2])); PO.append(int(tk[p + 3])); p += 4
    S = np.array([milli(x) for x in tk[p:p + N * N]], dtype=np.int64).reshape(N, N); p += N * N
    R = np.array([milli(x) for x in tk[p:p + N * N]], dtype=np.int64).reshape(N, N); p += N * N
    M = int(tk[p]); p += 1
    edges = [(int(tk[p + 2 * i]) - 1, int(tk[p + 2 * i + 1]) - 1) for i in range(M)]; p += 2 * M
    lo0 = [int(tk[p + 2 * i]) for i in range(N)]; hi0 = [int(tk[p + 2 * i + 1]) for i in range(N)]
    f = {}
    n1 = N - 1 if N > 1 else 1
    n2 = float(N) * n1
    f['n'] = N - 1; f['m'] = M // 5; f['chk'] = (N - 1) & 3
    succ = [[] for _ in range(N)]; indeg = [0] * N
    for u, v in edges:
        succ[u].append(v); indeg[v] += 1
    topo = [i for i in range(N) if indeg[i] == 0]
    for u in topo:
        for v in succ[u]:
            indeg[v] -= 1
            if indeg[v] == 0:
                topo.append(v)
    assert len(topo) == N
    reach = [0] * N
    for u in reversed(topo):
        r = 0
        for v in succ[u]:
            r |= reach[v] | (1 << v)
        reach[u] = r
    anc = [0] * N
    for u in range(N):
        r = reach[u]
        while r:
            b = r & -r; anc[b.bit_length() - 1] |= 1 << u; r ^= b
    cp = sum(bin(r).count('1') for r in reach)
    f['dens'] = pz(math.sqrt(cp / (0.5 * n2)), 63)
    dp = [1] * N
    for u in topo:
        for v in succ[u]:
            dp[v] = max(dp[v], dp[u] + 1)
    L = max(dp)
    f['height'] = pz(math.sqrt((L - 1) / n1), 60)
    lo = [max(lo0[i], bin(anc[i]).count('1') + 1) for i in range(N)]
    hi = [min(hi0[i], N - bin(reach[i]).count('1')) for i in range(N)]
    for u in topo:
        for v in succ[u]:
            lo[v] = max(lo[v], lo[u] + 1)
    for u in reversed(topo):
        for v in succ[u]:
            hi[u] = min(hi[u], hi[v] - 1)
    nw = sum(1 for i in range(N) if lo0[i] > 1 or hi0[i] < N)
    sw = sum(hi0[i] - lo0[i] + 1 for i in range(N) if lo0[i] > 1 or hi0[i] < N)
    tw = sum(hi[i] - lo[i] + 1 for i in range(N))
    f['wfrac'] = pz(nw / float(N), 31)
    f['wwid'] = pz2(math.log(float(sw) / float(nw)) * 1.4426950408889634, 7.0, 63) if nw else 0
    f['twid'] = pz2(math.log(float(tw) / float(N)) * 1.4426950408889634, 7.0, 63)
    f['wpin'] = pz(float(sum(1 for i in range(N) if lo0[i] == hi0[i] and (lo0[i] > 1 or hi0[i] < N))) / float(nw), 7) if nw else 0
    loa = np.array(lo); hia = np.array(hi)
    fixed = (hia[:, None] < loa[None, :]) | (hia[None, :] < loa[:, None])
    for u in range(N):
        r = reach[u]
        while r:
            b = r & -r; v = b.bit_length() - 1; fixed[u, v] = True; fixed[v, u] = True; r ^= b
    np.fill_diagonal(fixed, False)
    f['ord'] = pz((fixed.sum() // 2) / (0.5 * n2), 63)
    import functools
    order = sorted(range(N), key=functools.cmp_to_key(lambda x, y: (O[x] * PI[y] > O[y] * PI[x]) - (O[x] * PI[y] < O[y] * PI[x]) or x - y))
    csm = crev = 0
    tok = L0
    for x in order:
        csm += PI[x] * tok; tok += O[x]
    tok = L0
    for x in reversed(order):
        crev += PI[x] * tok; tok += O[x]
    cc = sum(PO[i] * O[i] for i in range(N))
    csm += cc; crev += cc; cc += L0 * sum(PI)
    b = float(B)
    d = float(crev - csm)
    f['tau'] = pz2(math.sqrt((b - float(csm)) / d if b > float(csm) else 0.0), 110.0, 126) if d > 0 else 127
    rk = [0] * N
    for i, x in enumerate(order):
        rk[x] = i

    def rankcor(v, use=None):
        idx = [i for i in range(N) if use is None or use[i]]
        n = float(len(idx))
        if n < 2:
            return 7
        sx = sy = sxx = syy = sxy = 0.0
        for i in idx:
            x = float(v[i]); y = float(rk[i])
            sx += x; sy += y; sxx += x * x; syy += y * y; sxy += x * y
        sx /= n; sy /= n
        return pcor(sxy / n - sx * sy, sxx / n - sx * sx, syy / n - sy * sy, 15)
    f['wck'] = rankcor([lo0[i] + hi0[i] for i in range(N)], [lo0[i] > 1 or hi0[i] < N for i in range(N)])
    rka = np.array(rk)
    reachm = np.zeros((N, N), dtype=bool)
    for u in range(N):
        r = reach[u]
        while r:
            b_ = r & -r; reachm[u, b_.bit_length() - 1] = True; r ^= b_
    f['esm'] = pz(float(int((reachm & (rka[:, None] < rka[None, :])).sum())) / float(cp), 60) if cp else 30
    f['const'] = pz(float(cc) / b, 31)
    f['csm'] = pz(float(csm) / b, 60)
    omax = max(O); pmax = max(PI); sO = sum(O); sP = sum(PI)
    f['omax'] = poct(omax + 1)
    f['omr'] = pz(float(sO) / (float(N) * float(omax)), 7) if omax else 0
    f['pmax'] = poct(pmax)
    f['pmr'] = pz(float(sP) / (float(N) * float(pmax)), 7)
    f['l0'] = poct(L0) >> 1
    nz = sum(1 for x in O if x == 0)
    f['ozero'] = 0 if not nz else 1 if 20 * nz < N else 2 if 4 * nz < N else 3
    mO = float(sO) / N; mP = float(sP) / N
    f['opcorr'] = pcor(float(sum(O[i] * PI[i] for i in range(N))) / N - mO * mP, float(sum(x * x for x in O)) / N - mO * mO,
                       float(sum(x * x for x in PI)) / N - mP * mP, 60)
    off = ~np.eye(N, dtype=bool)
    s1 = int(S[off].sum()); s2 = int((S[off] ** 2).sum()); sx = int((S * S.T)[off].sum())
    r1 = int(R[off].sum()); r2 = int((R[off] ** 2).sum()); rx = int((R * R.T)[off].sum()); sr = int((S * R)[off].sum())
    ms = float(s1) / n2; vs = max(0.0, float(s2) / n2 - ms * ms)
    mr = float(r1) / n2; vr = max(0.0, float(r2) / n2 - mr * mr)
    S0 = np.where(off, S, 0); R0 = np.where(off, R, 0)

    def eff(v, m, var):
        a = 0.0
        for x in v:
            dd = float(x) / n1; a += dd * dd
        a = a / N - m * m
        return pz(math.sqrt(a / var), 15) if var > 0 and a > 0 else 0
    f['smean'] = pz(ms / 100000.0, 63)
    f['ssd'] = pz(math.sqrt(vs) / 50000.0, 31)
    f['ssym'] = pcor(float(sx) / n2 - ms * ms, vs, vs, 15)
    f['rsd'] = pz(math.sqrt(vr) / 500.0, 15)
    f['sr'] = pcor(float(sr) / n2 - ms * mr, vs, vr, 15)
    f['rmean'] = pz(mr / 1000.0, 60)
    f['rsym'] = pcor(float(rx) / n2 - mr * mr, vr, vr, 15)
    f['srow'] = eff(S0.sum(1), ms, vs); f['scol'] = eff(S0.sum(0), ms, vs)
    f['rrow'] = eff(R0.sum(1), mr, vr); f['rcol'] = eff(R0.sum(0), mr, vr)
    f['szero'] = pz(math.sqrt(float(int((S[off] == 0).sum())) / n2), 7)
    f['rzero'] = pz(math.sqrt(float(int((R[off] == 0).sum())) / n2), 7)
    f['sint'] = int(bool((S % 1000 == 0).all()))
    f['stop'] = pz(float(int(S0.max(1).sum())) / (100000.0 * float(N)), 60)
    f['qmean'] = pz(float(sum(Q)) / (100000.0 * float(N)), 60)

    def quant(M_, top, p_):
        cum = np.cumsum(np.bincount(M_[off], minlength=top + 1).astype(np.float64))
        v = int(np.searchsorted(cum, p_ * n2, side='left'))
        return min(v, top)
    f['sq50'] = pz(float(quant(S, 100000, 0.5)) / 100000.0, 31)
    f['sq90'] = pz(float(quant(S, 100000, 0.9)) / 100000.0, 63)
    f['sq99'] = pz(float(quant(S, 100000, 0.99)) / 100000.0, 63)
    f['rq10'] = pz(float(quant(R, 1000, 0.1)) / 1000.0, 63)
    f['rq01'] = pz(float(quant(R, 1000, 0.01)) / 1000.0, 60)
    f['srk'] = rankcor(S0.sum(1)); f['sck'] = rankcor(S0.sum(0))
    f['rrk'] = rankcor(R0.sum(1)); f['rck'] = rankcor(R0.sum(0))
    return f


if __name__ == '__main__':
    for path in sys.argv[1:]:
        print(json.dumps(stats(path), sort_keys=True))
