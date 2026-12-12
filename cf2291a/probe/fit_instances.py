#!/usr/bin/env python3
"""Build local instances that have the statistics the probes reported (needs numpy).

    python3 fit_instances.py CODES.json OUTDIR [--seeds K] [--only 3,7,12]
    python3 fit_instances.py --codes-of INSTANCE...          (the codes of local instances, as CODES.json on stdout)

CODES.json is {name: {field: code}}: results_decoded.json written by `probe.py show`, or the output of --codes-of.
For every name, K instances OUTDIR/<name>_s<k>.txt are written whose own codes (instance_stats.py) are as close to
the wanted ones as the model below gets; the fields that differ by more than one step are listed.  Fields of probes
that were not submitted are filled in the plainest way (uniform values, random hidden order).

Model
  agents      O and pin between 0 / 1 and the reported maximum: a power of a uniform number that gives the reported
              mean / max, joined by a normal copula for corr(O, pin); the reported share of O = 0; pout uniform up to
              the bound that gives the reported fixed part of the cost.  Of several draws the one is kept whose
              cheapest order / B comes out nearest to the report.
  budget      B from the reported place between the cheapest and the dearest order.
  hidden order  the constraints are built around it.  It is the cheapest order plus noise: as much noise as the
              budget allows, and no more than the reported agreement of the constraints with the cheapest order.
  precedence  M pairs (a before b) of the hidden order: a share of them between any two places, the rest with b at
              most `span` places after a; either a or b is the end drawn first; optionally one path through random places
              comes first.  These are searched to give the
              reported share of ordered pairs, longest chain, mean width after precedence and share of pairs with a
              fixed order (the last two together with the windows).
  windows     the reported share of agents gets a window around its place in the hidden order; the reported share
              of those is a single place, the other widths are uniform with the reported mean.
  S, R        every entry is a function of a normal number made of a row part, a column part (both may follow the
              cheapest order) and a pair part; the pair parts of (i,j) and (j,i) and of S and R are correlated.
              The function is the distribution of the values: through the reported points (S at 50, 90, 99 % and
              the mean of the best per row; R at 1 and 10 %) and the reported mean and share of zeros."""
import functools
import json
import math
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import instance_stats  # noqa: E402

O_CAP, P_CAP, L_CAP, B_CAP = 50000, 10000, 200000, 10 ** 15
SLACK = 0.92                # the hidden order costs this share of the way to the budget when the budget is tight
DRAWS = 24                  # agent sets tried


# ------------------------------------------------------------------------------------------------ codes -> values
def oct_range(c):
    """integers v with instance_stats.poct(v) == c"""
    e = c // 2
    half = -((-(3 << e)) // 2)                           # ceil(1.5 * 2^e)
    return ((1 << e), max(1 << e, half - 1)) if c % 2 == 0 else (half, (2 << e) - 1)


def round_pick(lo, hi, cap):
    """a plausible value in lo..hi: the limit of the statement if it is inside, else the largest round number"""
    if lo <= cap <= hi:
        return cap
    hi = min(hi, cap)
    if lo > hi:
        return hi
    best = None
    for k in range(8):
        for m in (1, 2, 3, 5):
            v = m * 10 ** k
            if lo <= v <= hi:
                best = v
    return best if best is not None else int(round(math.sqrt(lo * hi)))


def cor_of(c, top=15, dead=0.08):
    """a correlation shown in top + 1 steps; the two middle codes both mean none"""
    x = max(-0.98, min(0.98, 2.0 * c / top - 1.0))
    return 0.0 if abs(x) < dead else x


def normal_scores(v):
    """ranks of v as standard normal numbers"""
    n = len(v)
    r = np.empty(n)
    r[np.argsort(v, kind='stable')] = (np.arange(n) + 0.5) / n
    return np.sqrt(2.0) * erfinv(2 * r - 1)


def erfinv(y):
    """inverse error function (Winitzki's formula and two Newton steps)"""
    a = 0.147
    y = np.clip(y, -0.999999, 0.999999)
    ln = np.log(1 - y * y)
    t = 2 / (math.pi * a) + ln / 2
    x = np.sign(y) * np.sqrt(np.sqrt(t * t - ln / a) - t)
    erf = np.vectorize(math.erf)
    for _ in range(2):
        x = x - (erf(x) - y) / (2 / math.sqrt(math.pi) * np.exp(-x * x))
    return x


def uniform_scores(v):
    n = v.size
    r = np.empty(n)
    r[np.argsort(v, axis=None, kind='stable')] = (np.arange(n) + 0.5) / n
    return r


# ------------------------------------------------------------------------------------------------ agents and budget
def smith_order(O, pin):
    Ol, Pl = [int(x) for x in O], [int(x) for x in pin]
    return sorted(range(len(Ol)), key=functools.cmp_to_key(
        lambda x, y: (Ol[x] * Pl[y] > Ol[y] * Pl[x]) - (Ol[x] * Pl[y] < Ol[y] * Pl[x]) or x - y))


def order_part(order, O, pin):
    """sum over pairs (i before j) of O_i * pin_j"""
    tok = 0
    c = 0
    for x in order:
        c += int(pin[x]) * tok
        tok += int(O[x])
    return c


def draw_agents(f, N, rng):
    lo, hi = oct_range(f.get('omax', 31))
    omax = round_pick(lo - 1, hi - 1, O_CAP)
    lo, hi = oct_range(f.get('pmax', 26))
    pmax = round_pick(lo, hi, P_CAP)
    rho = max(-0.98, min(0.98, f.get('opcorr', 30) / 30.0 - 1.0))
    z1 = rng.standard_normal(N)
    z2 = rho * z1 + math.sqrt(1 - rho * rho) * rng.standard_normal(N)
    u1 = uniform_scores(z1)
    u2 = uniform_scores(z2)

    def shaped(u, code, vmax, vmin):
        # mean / max is shown in 8 steps and a uniform choice lies on the border of two of them
        x = min(0.95, max(0.05, (code + rng.uniform(-0.5, 0.5)) / 7.0))
        k = 1.0 if code in (3, 4) and rng.random() < 0.6 else 1.0 / x - 1.0
        v = np.clip(np.floor(vmin + (vmax - vmin + 1) * u ** k), vmin, vmax).astype(np.int64)
        v[int(np.argmax(u))] = vmax
        return v
    O = shaped(u1, f.get('omr', 4), omax, 0)
    pin = shaped(u2, f.get('pmr', 4), pmax, 1)
    oz = f.get('ozero', 0)
    if oz == 0:
        O[O == 0] = 1 if omax >= 1 else 0
    else:
        need = max(1, int(round((0.0, 0.02, 0.12, 0.4)[oz] * N))) - int((O == 0).sum())
        if need > 0:
            cand = rng.permutation(np.nonzero((O > 0) & (O < O.max()))[0])[:need]
            O[cand] = 0
    return O, pin


def budget(f, O, pin, rng):
    """-> L0, pout, B, cc (the part of the cost no order changes), m0, m1 (the rest for the cheapest / dearest order)"""
    N = len(O)
    sm = smith_order(O, pin)
    m0 = order_part(sm, O, pin)
    m1 = order_part(sm[::-1], O, pin)
    const = min(0.97, f.get('const', 0) / 31.0)
    tau_c = f.get('tau', 110)
    csm_c = f.get('csm')
    if tau_c == 127 or m1 == m0:
        part = float(m0) if not csm_c else max(float(m0), m0 * (1 - const) / max(1e-3, csm_c / 60.0 - const))
    elif tau_c == 126 and csm_c:                         # very loose: cheapest order / B says more
        part = max(m0 + 1.31 * (m1 - m0), m0 * (1 - const) / max(1e-3, csm_c / 60.0 - const))
    else:
        tau = ((tau_c if tau_c else 0.35) / 110.0) ** 2
        part = m0 + tau * (m1 - m0)
    want_cc = const * part / (1 - const)                 # cc = const * B and B = cc + part
    e = f.get('l0', 16)
    l_lo, l_hi = 1 << e, min(L_CAP, (2 << e) - 1)
    sO, sP = int(O.sum()), int(pin.sum())
    L0 = min(L_CAP, int(round(math.sqrt(l_lo * max(l_lo, l_hi)))))
    if not L0 * sP + sO <= want_cc <= L0 * sP + P_CAP * sO:          # move L0 inside its octave
        L0 = int(min(l_hi, max(l_lo, round((want_cc - sO * (1 + P_CAP) / 2.0) / max(1, sP)))))
    want_out = min(max(want_cc, L0 * sP + sO), L0 * sP + P_CAP * sO) - L0 * sP
    u = rng.random(N)
    lo_p, hi_p = 1.0, float(P_CAP)
    for _ in range(40):
        mid = 0.5 * (lo_p + hi_p)
        if int((np.clip(np.floor(1 + u * mid), 1, P_CAP).astype(np.int64) * O).sum()) < want_out:
            lo_p = mid
        else:
            hi_p = mid
    pout = np.clip(np.floor(1 + u * hi_p), 1, P_CAP).astype(np.int64)
    cc = int((pout * O).sum()) + L0 * sP
    B = int(min(B_CAP, max(1, math.ceil(cc + part))))
    return L0, pout, B, cc, m0, m1, sm


def gen_agents(f, N, rng):
    best = None
    for _ in range(DRAWS):
        O, pin = draw_agents(f, N, rng)
        L0, pout, B, cc, m0, m1, sm = budget(f, O, pin, rng)
        b = float(B)
        got = {'csm': instance_stats.pz(float(cc + m0) / b, 60), 'const': instance_stats.pz(float(cc) / b, 31),
               'omr': instance_stats.pz(float(O.sum()) / (N * float(O.max())), 7) if O.max() else 0,
               'pmr': instance_stats.pz(float(pin.sum()) / (N * float(pin.max())), 7)}
        err = sum(w * abs(got[k] - f[k]) for k, w in (('csm', 1.0), ('const', 2.0), ('omr', 1.5), ('pmr', 1.5)) if k in f)
        if best is None or err < best[0]:
            best = (err, O, pin, L0, pout, B, cc, m0, m1, sm)
    return best[1:]


# ------------------------------------------------------------------------------------------------ constraints
def closure(N, edges_pos):
    """edges between places a < b -> (bit sets of the places after a that a reaches, longest chain)"""
    succ = [[] for _ in range(N)]
    for a, b in edges_pos:
        succ[a].append(b)
    reach = [0] * N
    depth = [1] * N
    for a in range(N - 1, -1, -1):
        r = 0
        d = 1
        for b in succ[a]:
            r |= reach[b] | (1 << b)
            if depth[b] + 1 > d:
                d = depth[b] + 1
        reach[a] = r
        depth[a] = d
    return reach, max(depth) if N else 1


def gen_edges(N, M, span, far, rng, side='out', chain=0):
    """side 'out': the earlier end of a pair is any place and the later end is drawn after it;
    side 'in': the later end is any place and the earlier end is drawn before it (longer chains near the start);
    chain: that many random places are first linked into one path"""
    M = min(M, N * (N - 1) // 2)
    edges = set()
    if chain > 1:
        path = sorted(rng.choice(N, size=min(N, chain), replace=False).tolist())
        edges.update(zip(path[:-1], path[1:]))
    tries = 0
    while len(edges) < M and tries < 60 * M + 200:
        tries += 1
        if side == 'out':
            a = int(rng.integers(0, N - 1))
            b = int(rng.integers(a + 1, N)) if rng.random() < far else a + 1 + int(rng.integers(0, span))
        else:
            b = int(rng.integers(1, N))
            a = int(rng.integers(0, b)) if rng.random() < far else b - 1 - int(rng.integers(0, span))
        if 0 <= a < b < N:
            edges.add((a, b))
    g = 1
    while len(edges) < M:                                # the span is too short for M different pairs
        for a in range(N - g):
            if len(edges) >= M:
                break
            edges.add((a, a + g))
        g += 1
    return sorted(edges)


def reach_matrix(N, reach):
    nb = (N + 7) // 8
    buf = b''.join(r.to_bytes(nb, 'little') for r in reach)
    return np.unpackbits(np.frombuffer(buf, dtype=np.uint8).reshape(N, nb), axis=1, bitorder='little')[:, :N].astype(bool)


def window_codes(N, e, arr, lw, rw):
    """codes of the mean width after precedence and of the share of pairs with a fixed order (as instance_stats), by place"""
    lo = np.maximum(lw, arr.sum(0) + 1).tolist()
    hi = np.minimum(rw, N - arr.sum(1)).tolist()
    for a, b in e:                                       # sorted by the earlier place
        if lo[b] < lo[a] + 1:
            lo[b] = lo[a] + 1
    for a, b in reversed(e):
        if hi[a] > hi[b] - 1:
            hi[a] = hi[b] - 1
    loa, hia = np.array(lo), np.array(hi)
    fixed = (hia[:, None] < loa[None, :]) | (hia[None, :] < loa[:, None]) | arr | arr.T
    np.fill_diagonal(fixed, False)
    tw = float(np.maximum(1, hia - loa + 1).sum())
    return (instance_stats.pz2(math.log(tw / N) * 1.4426950408889634, 7.0, 63),
            instance_stats.pz((fixed.sum() // 2) / (0.5 * N * (N - 1)), 63))


def fit_edges(f, N, rng, lw, rw):
    """the pair model (side, span, share of far pairs) whose ordered share, longest chain, mean width after precedence
    and share of pairs with a fixed order are nearest to the report"""
    c = f.get('m', 0)
    M = min(5000, 5 * c + 2) if c else 0
    if M == 0 or N < 2:
        return [], [0] * N, {'span': 0, 'far': 0}
    if abs(M - N) <= 4:
        M = N                                            # the tests have M = N, 3N, 5N or 5000
    want_d, want_h, want_t, want_o = f.get('dens'), f.get('height'), f.get('twid'), f.get('ord')
    n1 = N - 1
    seed = int(rng.integers(1 << 30))
    spans = sorted({s for s in (1, 2, 3, 4, 6, 8, 12, 16, 24, 32, 48, 64, 96, 128, 192, 256, 384) if s < N} | {max(1, N // 8), max(1, N // 10), N - 1})
    best = None
    chains = [0]
    if want_h is not None and M <= 1.3 * N:
        L0 = 1 + int(round((want_h / 60.0) ** 2 * n1))
        chains += sorted({max(2, int(round(L0 * k))) for k in (0.6, 0.8, 1.0)})
    for side, far, span, chain in [(a, b, c, d) for a in ('in', 'out') for b in (0.0, 0.05, 0.2, 0.5, 1.0)
                                   for c in (spans if b < 1.0 else [N - 1]) for d in chains]:
        if True:
            if True:
                e = gen_edges(N, M, span, far, np.random.default_rng(seed), side, chain)
                reach, L = closure(N, e)
                arr = reach_matrix(N, reach)
                d = instance_stats.pz(math.sqrt(arr.sum() / (0.5 * N * n1)), 63)
                h = instance_stats.pz(math.sqrt((L - 1) / n1), 60)
                err = (abs(d - want_d) if want_d is not None else 0) + 0.5 * (abs(h - want_h) if want_h is not None else 0)
                if want_t is not None or want_o is not None:
                    t, o = window_codes(N, e, arr, lw, rw)
                    err += (abs(t - want_t) if want_t is not None else 0) + (abs(o - want_o) if want_o is not None else 0)
                if best is None or err < best[0]:
                    best = (err, e, reach, {'side': side, 'span': span, 'far': far, 'chain': chain, 'edge_err': err})
    return best[1], best[2], best[3]


def gen_windows(f, N, rng):
    """windows around the places of the hidden order -> l, r by place (1-based), places that have one"""
    l = np.ones(N, dtype=np.int64)
    r = np.full(N, N, dtype=np.int64)
    nw = min(N, int(round(f.get('wfrac', 0) / 31.0 * N)))
    if nw == 0 or N < 2:
        return l, r, np.zeros(0, dtype=np.int64)
    c = f.get('wwid', 63)
    wid = min(N - 1.0, max(1.0, 2.0 ** (c / 7.0)))
    who = rng.permutation(N)[:nw]
    pinned = rng.random(nw) < f.get('wpin', 0) / 7.0
    if wid < 1.3:
        pinned[:] = True
    u1, u2 = rng.random(nw), rng.random(nw)
    scale = 1.0
    lo = hi = None
    for _ in range(12):
        rest = max(2.0, (wid * scale - pinned.mean()) / max(1e-9, 1 - pinned.mean()))      # mean width of the others
        w = np.where(pinned, 1, np.maximum(2, np.round(2 + u1 * (2 * rest - 4)))).astype(np.int64)
        w = np.minimum(w, N - 1)
        lo = np.maximum(1, who + 1 - np.floor(u2 * w).astype(np.int64))
        hi = np.minimum(N, lo + w - 1)
        lo = np.maximum(1, hi - w + 1)
        got = float((hi - lo + 1).mean())
        if abs(math.log(got / wid)) < 0.02 or pinned.all():
            break
        scale *= wid / got
    l[who] = lo
    r[who] = hi
    return l, r, who


def hidden_order(f, N, O, pin, sm, limit, reach, lw, rw, who, rng):
    """the cheapest order plus noise: within the budget, and as close to the cheapest order as the constraints are reported to be"""
    rank = np.empty(N)
    rank[sm] = np.arange(N) / max(1, N - 1)
    noise = rng.standard_normal(N)
    info = {}

    def order(sig, sign=1.0):
        return [int(x) for x in np.argsort(sign * rank + sig * noise, kind='stable')] if sig < 50 else [int(x) for x in np.argsort(noise, kind='stable')]

    def search(fun, target, sign):
        """largest noise with fun(order) >= target (fun falls as the noise grows)"""
        lo_s, hi_s = 0.0, 6.0
        if fun(order(hi_s, sign)) >= target:
            return 99.0
        for _ in range(24):
            mid = 0.5 * (lo_s + hi_s)
            if fun(order(mid, sign)) >= target:
                lo_s = mid
            else:
                hi_s = mid
        return lo_s
    sig, sign = 99.0, 1.0
    cp = sum(bin(r).count('1') for r in reach)
    if cp and 'esm' in f and abs(f['esm'] - 30) >= 3:
        want = f['esm'] / 60.0
        sign = 1.0 if want > 0.5 else -1.0
        idx = [(a, b) for a in range(N) for b in range(a + 1, N) if reach[a] >> b & 1]
        ia = np.array([p[0] for p in idx])
        ib = np.array([p[1] for p in idx])

        def conc(h):
            hr = rank[np.array(h)]
            v = float((hr[ia] < hr[ib]).mean())
            return v if sign > 0 else 1 - v
        sig = search(conc, want if sign > 0 else 1 - want, sign)
        info['agree'] = 'pairs'
    elif len(who) >= 8 and 'wck' in f and cor_of(f['wck']) != 0.0:
        want = cor_of(f['wck'])
        sign = 1.0 if want > 0 else -1.0
        mid_w = (lw[who] + rw[who]).astype(float)

        def corr(h):
            hr = rank[np.array(h)][who]
            v = float(np.corrcoef(mid_w, hr)[0, 1]) if hr.std() > 0 and mid_w.std() > 0 else 0.0
            return v * sign
        sig = search(corr, abs(want), sign)
        info['agree'] = 'windows'
    h = order(sig, sign)
    if order_part(h, O, pin) > limit:                    # the budget wants an order nearer to the cheapest one
        m0 = order_part(sm, O, pin)
        target = m0 + SLACK * (limit - m0)
        s2 = search(lambda hh: -order_part(hh, O, pin), -target, 1.0)
        h = order(min(s2, sig) if sign > 0 else s2, 1.0)
        if order_part(h, O, pin) > limit:
            h = list(sm)
        info['budget_binds'] = True
    return h, info


# ------------------------------------------------------------------------------------------------ matrices
def knots_s(f, N):
    """distribution of S: places p in 0 .. 1 and the values there"""
    z = min(0.999, (f.get('szero', 0) / 7.0) ** 2) if f.get('szero', 0) else 0.0
    mean = 100.0 * f.get('smean', 32) / 63.0
    top = 100.0 * f['stop'] / 60.0 if 'stop' in f else None
    if 'sq50' not in f:
        return None
    pts = [(0.5, 100.0 * f['sq50'] / 31.0), (0.9, 100.0 * f['sq90'] / 63.0), (0.99, 100.0 * f['sq99'] / 63.0)]
    pts = [(p, v) for p, v in pts if p > z + 0.02]
    p_top = 1.0 - 0.6 / max(2, N - 1)
    last = pts[-1][1] if pts else 0.0
    if top is None:
        top = min(100.0, last + (last - (pts[-2][1] if len(pts) > 1 else 0.0)) * 0.5)
    pts += [(p_top, max(top, last)), (1.0, min(100.0, max(top, last) + 0.3 * max(0.0, top - last)))]
    p = [q for q, _ in pts]
    v = list(np.maximum.accumulate([x for _, x in pts]))
    # the lowest value v0 at place z: the mean decides
    upper = sum(0.5 * (v[i] + v[i + 1]) * (p[i + 1] - p[i]) for i in range(len(p) - 1))
    w = p[0] - z
    v0 = min(v[0], max(0.0, 2 * (mean - upper) / w - v[0])) if w > 0 else 0.0
    straight = (([0.0, z] if z > 0 else []) + [z + 1e-9] + p, ([0.0, 0.0] if z > 0 else []) + [v0] + v)
    if 'szero' in f or w <= 0 or len(p) < 4 or 'ssd' not in f:
        return straight
    # The share of zeros is not known.  Between the known points the curve may bend (value ~ place ** k) and, with a
    # median of 0, the zeros may go on to a place e; the mean and the spread decide.
    want_sd = 50.0 * f['ssd'] / 31.0
    grid = np.linspace(0.0, 1.0, 4001)

    def bent(pa, va, pb, vb, k):
        xs = [i / 10.0 for i in range(10)]
        return [pa + (pb - pa) * x for x in xs], [va + (vb - va) * x ** k for x in xs]

    def cost(kn, extra):
        q = np.interp(grid, kn[0], kn[1])
        return abs(q.mean() - mean) / 1.6 + abs(q.std() - want_sd) / 1.6 + extra
    best = (cost(straight, 0.0), straight)
    lows = [(bent(0.0, a * v[0], p[0], v[0], 1.0), 0.0) for a in (0.0, 0.25, 0.5, 0.75, 1.0)] + \
           [(bent(0.0, 0.0, p[0], v[0], k), 0.1) for k in (1.5, 2.0, 3.0, 5.0)]
    for k2 in (1.0, 1.5, 2.0, 3.0, 5.0, 8.0):
        up = bent(p[0], v[0], p[1], v[1], k2)           # above the second point the lines stay straight: the best
        tail = (up[0] + p[1:], up[1] + v[1:])            # pairs of an order come from there
        if v[0] <= 0.0:                                  # zeros up to e, then the bend to the second point
            cands = []
            for e in np.arange(p[0], p[1] - 0.01, 0.01):
                b = bent(float(e), 0.0, p[1], v[1], k2)
                cands.append((([0.0] + b[0] + p[1:], [0.0] + b[1] + v[1:]), 0.0))
        else:
            cands = [((lo[0] + tail[0], lo[1] + tail[1]), ex) for lo, ex in lows]
        for kn, ex in cands:
            c = cost(kn, ex + (0.1 if k2 > 1.0 else 0.0))
            if c < best[0] - 1e-9:
                best = (c, kn)
    return best[1]


def knots_r(f):
    z = min(0.999, (f.get('rzero', 0) / 7.0) ** 2) if f.get('rzero', 0) else 0.0
    mean = f.get('rmean', 30) / 60.0
    if 'rq10' not in f:
        return None
    q01 = f.get('rq01', 0) / 60.0
    q10 = max(q01, f['rq10'] / 63.0)
    p = [0.0, 0.01, 0.10]
    v = [max(0.0, q01 - min(q01, (q10 - q01) * 0.11)), q01, q10]
    if z > 0:
        p = [0.0, z] + [x for x in p[1:] if x > z + 0.005]
        v = [0.0, 0.0] + v[len(v) - (len(p) - 2):]
    low = sum(0.5 * (v[i] + v[i + 1]) * (p[i + 1] - p[i]) for i in range(len(p) - 1))
    w = 1.0 - p[-1]
    vmax = 2 * (mean - low) / w - v[-1]                  # straight line from the last point to (1, vmax)
    if vmax <= 1.0:
        return p + [1.0], v + [max(v[-1], vmax)]
    # it reaches 1 before the end: at place pk
    pk = p[-1] + 2 * (w - (mean - low)) / max(1e-9, 1.0 - v[-1])
    pk = min(1.0, max(p[-1] + 1e-6, pk))
    return p + [pk, 1.0], v + [1.0, 1.0]


def gen_matrices(f, N, rank, rng):
    off = ~np.eye(N, dtype=bool)
    zr = normal_scores(rank)

    def pair_draw():
        a = rng.standard_normal((N, N))
        b = rng.standard_normal((N, N))
        return (a + a.T) / math.sqrt(2.0), (b - b.T) / math.sqrt(2.0)

    def pair_mix(d, rho):
        return math.sqrt((1 + rho) / 2) * d[0] + math.sqrt((1 - rho) / 2) * d[1]

    def pair_part(rho):
        return pair_mix(pair_draw(), rho)

    def effects(row_c, col_c, rk_row, rk_col):
        nat = 1.0 / max(1, N - 1)                        # a matrix without effects still shows this much
        row = math.sqrt(max(0.0, (row_c / 15.0) ** 2 - nat))
        col = math.sqrt(max(0.0, (col_c / 15.0) ** 2 - nat))
        s = row * row + col * col
        if s > 0.97:
            row *= math.sqrt(0.97 / s); col *= math.sqrt(0.97 / s); s = 0.97
        ra = cor_of(rk_row) if row > 0.1 else 0.0
        rb = cor_of(rk_col) if col > 0.1 else 0.0
        ga, gb = rng.standard_normal(N), rng.standard_normal(N)
        A = ra * zr + math.sqrt(1 - ra * ra) * (ga - ga.mean()) / ga.std()
        Bv = rb * zr + math.sqrt(1 - rb * rb) * (gb - gb.mean()) / gb.std()
        return row, col, s, A, Bv, ra * rb
    rs, rr, rsr = cor_of(f.get('ssym', 7)), cor_of(f.get('rsym', 7)), cor_of(f.get('sr', 7))
    row, col, s, A, Bv, cab = effects(f.get('srow', 0), f.get('scol', 0), f.get('srk', 7), f.get('sck', 7))
    rs_pair = max(-0.98, min(0.98, (rs - 2 * row * col * cab) / (1 - s)))
    ds = pair_draw()
    zs = pair_mix(ds, rs_pair)
    lat_s = row * A[:, None] + col * Bv[None, :] + math.sqrt(1 - s) * zs
    ks = knots_s(f, N)
    if ks and abs(rs) >= 0.3:
        # A skewed distribution of the values weakens the correlation of S_ij with S_ji: correct the latent one
        # until the values themselves show the reported correlation (the solver switches on it at 0.55).
        for _ in range(8):
            u = np.zeros((N, N))
            u[off] = np.clip(np.interp(uniform_scores(lat_s[off]), ks[0], ks[1]), 0, 100.0)
            c = float(np.corrcoef(u[off], u.T[off])[0, 1])
            if abs(c - rs) < 0.004:
                break
            rs_pair = max(-0.98, min(0.98, rs_pair + 1.1 * (rs - c)))
            zs = pair_mix(ds, rs_pair)
            lat_s = row * A[:, None] + col * Bv[None, :] + math.sqrt(1 - s) * zs
    row2, col2, s2, A2, B2, cab2 = effects(f.get('rrow', 0), f.get('rcol', 0), f.get('rrk', 7), f.get('rck', 7))
    rr_pair = max(-0.98, min(0.98, (rr - 2 * row2 * col2 * cab2) / (1 - s2)))
    rw = max(-0.98, min(0.98, (rr_pair - rsr * rsr * rs_pair) / (1 - rsr * rsr))) if abs(rsr) < 0.97 else rr_pair
    zr2 = rsr * zs + math.sqrt(max(0.0, 1 - rsr * rsr)) * pair_part(rw)
    lat_r = row2 * A2[:, None] + col2 * B2[None, :] + math.sqrt(1 - s2) * zr2

    def by_knots(lat, kn, top, integer):
        u = uniform_scores(lat[off])
        v = np.zeros((N, N))
        v[off] = np.clip(np.interp(u, kn[0], kn[1]), 0, top)
        return np.round(v, 0 if integer else 3)

    def by_moments(lat, mean, sd, zero_share, top, integer, want_stop):
        """no points of the distribution known: uniform or normal, whichever fits the mean of the best per row"""
        u = np.zeros((N, N))
        u[off] = uniform_scores(lat[off])
        zmask = rng.random((N, N)) < zero_share if zero_share > 0 else None
        best = None
        for shape in ('uniform', 'normal'):
            if shape == 'uniform':
                base = (2 * u - 1) * math.sqrt(3.0)
                d0 = min(sd, min(mean, top - mean) / math.sqrt(3.0)) if zero_share == 0 else sd      # stay inside 0 .. top
            else:
                base, d0 = lat, sd
            m, d = mean, d0
            for _ in range(6):
                v = np.clip(m + d * base, 0, top)
                if zmask is not None:
                    v = np.where(zmask, 0.0, v)
                v = np.round(v, 0 if integer else 3)
                m1, d1 = v[off].mean(), v[off].std()
                m += mean - m1
                if d1 > 0 and (shape == 'normal' or zmask is not None):
                    d *= min(3.0, max(0.33, sd / d1))
            np.fill_diagonal(v, 0)
            if want_stop is None:
                return v
            err = abs(instance_stats.pz(v.max(1).sum() / (top * N), 60) - want_stop)
            if best is None or err < best[0]:
                best = (err, v)
        return best[1]
    kr = knots_r(f)
    integer = bool(f.get('sint', 0))
    S = by_knots(lat_s, ks, 100.0, integer) if ks else by_moments(
        lat_s, 100.0 * f.get('smean', 32) / 63.0, 50.0 * f.get('ssd', 18) / 31.0,
        (f.get('szero', 0) / 7.0) ** 2, 100.0, integer, f.get('stop'))
    R = by_knots(lat_r, kr, 1.0, False) if kr else by_moments(
        lat_r, f.get('rmean', 30) / 60.0, 0.5 * f.get('rsd', 9) / 15.0, (f.get('rzero', 0) / 7.0) ** 2, 1.0, False, None)
    np.fill_diagonal(S, 0)
    np.fill_diagonal(R, 0)
    return S, R


# ------------------------------------------------------------------------------------------------ one instance
def generate(f, seed):
    rng = np.random.default_rng(seed)
    N = f['n'] + 1
    O, pin, L0, pout, B, cc, m0, m1, sm = gen_agents(f, N, rng)
    qm = 100.0 * f.get('qmean', 30) / 60.0
    Q = np.round(np.clip(rng.uniform(0, 2 * qm, N) if qm <= 50 else rng.uniform(2 * qm - 100, 100, N), 0, 100), 3)
    lw, rw, who = gen_windows(f, N, rng)
    epos, reach, einfo = fit_edges(f, N, rng, lw, rw)
    h, info = hidden_order(f, N, O, pin, sm, B - cc, reach, lw, rw, who, rng)
    hidden_cost = cc + order_part(h, O, pin)
    if hidden_cost > B:
        B = hidden_cost
    rank = np.empty(N)
    rank[sm] = np.arange(N)
    S, R = gen_matrices(f, N, rank, rng)
    edges = [(h[a], h[b]) for a, b in epos]
    lo = np.empty(N, dtype=np.int64)
    hi = np.empty(N, dtype=np.int64)
    for k in range(N):
        lo[h[k]] = lw[k]
        hi[h[k]] = rw[k]
    out = ['%d %d %d' % (N, L0, B)]
    for i in range(N):
        out.append('%.3f %d %d %d' % (Q[i], O[i], pin[i], pout[i]))
    Sf = np.char.mod('%.3f', S)
    Rf = np.char.mod('%.3f', R)
    for i in range(N):
        out.append(' '.join(Sf[i]))
    for i in range(N):
        out.append(' '.join(Rf[i]))
    out.append(str(len(edges)))
    for k in rng.permutation(len(edges)):
        out.append('%d %d' % (edges[k][0] + 1, edges[k][1] + 1))
    for i in range(N):
        out.append('%d %d' % (lo[i], hi[i]))
    info.update(einfo)
    info['hidden_cost_over_B'] = round(hidden_cost / B, 3)
    return '\n'.join(out) + '\n', info


SEARCH_FIELDS = ('cst', 'cbest', 'flags', 'ge', 'ee', 'chk')       # reported about the search, not about the input


def compare(want, got, tol=1):
    """fields of the input whose codes differ by more than tol -> 'name want/got'"""
    return ['%s %d/%d' % (k, want[k], got[k]) for k in sorted(want)
            if k not in SEARCH_FIELDS and k in got and abs(want[k] - got[k]) > tol]


def main():
    a = sys.argv[1:]
    if a[:1] == ['--codes-of']:
        json.dump({os.path.splitext(os.path.basename(p))[0]: instance_stats.stats(p) for p in a[1:]}, sys.stdout, indent=1, sort_keys=True)
        return
    if len(a) < 2:
        sys.exit(__doc__)
    codes = json.load(open(a[0]))
    outdir = a[1]
    seeds = int(a[a.index('--seeds') + 1]) if '--seeds' in a else 1
    only = set(a[a.index('--only') + 1].split(',')) if '--only' in a else None
    drop = set(a[a.index('--without') + 1].split(',')) if '--without' in a else set()     # (tests) pretend these fields were not reported
    os.makedirs(outdir, exist_ok=True)
    for name in sorted(codes, key=lambda s: (len(s), s)):
        if only and name not in only:
            continue
        f = {k: v for k, v in codes[name].items() if k not in drop}
        if 'n' not in f:
            print('%s: no N, skipped' % name)
            continue
        for k in range(1, seeds + 1):
            txt, info = generate(f, 7919 * k + sum(map(ord, name)) * 104729)
            tag = '%s_s%d' % (name if not name.isdigit() else 't%02d' % int(name), k)
            path = os.path.join(outdir, tag + '.txt')
            open(path, 'w').write(txt)
            diff = compare(codes[name], instance_stats.stats(path))
            print('%s: N=%d %s; off by more than one step in %d field(s)%s' % (tag, f['n'] + 1, json.dumps(info, sort_keys=True), len(diff), ': ' + ', '.join(diff) if diff else ''))
            sys.stdout.flush()


if __name__ == '__main__':
    main()
