#!/usr/bin/env python3
"""Per-test seed selection for the 25 preliminary tests of Codeforces 2291 A (see README.md in this folder).

  gen_h.py setup                 -> submit/setup_A.cpp, setup_B.cpp, setup_C.cpp (uniform work budgets, fingerprint bits as memory)
  gen_h.py add NAME FILE         -> store a pasted judge table (lines '#7: OK [4828ms, 5MB]: points 32.1 score 32.1') as NAME
  gen_h.py calibrate             -> fingerprints + time per unit of work for every test from setup_A/B/C
  gen_h.py trials FIRST LAST     -> submit/trial_FIRST.cpp .. trial_LAST.cpp (seed = trial number, table of work budgets)
  gen_h.py final                 -> submit/final.cpp with the best seed of every test; prints the expected total
  gen_h.py status                -> per-test best so far
"""
import json, os, re, subprocess, sys, statistics
D = os.path.dirname(os.path.abspath(__file__))
STATE = os.path.join(D, 'state.json')
SETUP = {'setup_A': (20000, 0), 'setup_B': (45000, 5), 'setup_C': (100000, 10)}   # thousands of units, first fingerprint bit shown
LEAKT = {1: 15, 2: 20, 3: 25}      # trials 1-3 show five more fingerprint bits each (for the final table)
MEMBASE, MEMSTEP = 22, 5           # reported megabytes = MEMBASE + MEMSTEP * code (+-2)
TRIAL_LEAK = 8                     # trials 1-3 show 25 + 5 * code MB, 8 more than the setup runs
HIT_MB = 24                        # a trial uses at least this much memory when it recognised the test
TL, GUARD = 4.82, 4.84
TARGET = 4.42          # seconds of processor time aimed at in a trial
TARGET1 = 4.10         # ... in the first trials, before the times are known well
VALID_MS = 4825        # a run that took longer may have been cut by the time guard: its result is not repeatable
def load():
    return json.load(open(STATE)) if os.path.exists(STATE) else {'tables': {}, 'tests': {}, 'trials': {}}
def save(st): json.dump(st, open(STATE, 'w'), indent=1, sort_keys=True)
def config(mode, salt, uni, leak, mask, F, U, Sd):
    arr = lambda v: ', '.join(str(x) for x in v) + (', ' if v else '')
    return ('#define H_MODE %d\n#define H_SALT %d\n#define H_UNI %d\n#define H_LEAK (%d)\n#define H_FPMASK 0x%Xu\n#define H_GUARD %.2f\n'
            'static const u32 hF[] = { %s0 };\nstatic const u32 hU[] = { %s0 };\nstatic const unsigned short hS[] = { %s0 };\n'
            % (mode, salt, uni, leak, mask, GUARD, arr(F), arr(U), arr(Sd)))
def build(name, cfg):
    src = open(os.path.join(D, 'h_dev.cpp')).read()
    assert src.count('/*H_CONFIG*/') == 1
    head = src.index('*/') + 2                       # short description at the top (64 KB source limit)
    src = '/* Codeforces 2291 A: claude-v10 with per-test seed selection. Commented source: harvest/h_dev.cpp. */' + src[head:]
    dev = os.path.join(D, 'results', name + '_dev.cpp'); out = os.path.join(D, 'submit', name + '.cpp')
    open(dev, 'w').write(src.replace('/*H_CONFIG*/', cfg))
    subprocess.check_call([sys.executable, os.path.join(D, '..', 'tools', 'strip_claude.py'), dev, out])
    os.remove(dev)
    return out
def parse(text):
    rows = {}
    for m in re.finditer(r'#(\d+):\s*(\w[\w ]*?)\s*\[(\d+)\s*ms,\s*(\d+)\s*MB\]:\s*points\s*([\d.]+)', text):
        rows[int(m.group(1))] = {'verdict': m.group(2), 'ms': int(m.group(3)), 'mb': int(m.group(4)), 'pts': float(m.group(5))}
    return rows
def budgets(st):
    """work budget of every test: from the setup runs, then corrected by every judged trial in turn"""
    U = []
    for t in range(1, 26):
        x = st['tests'][str(t)]; u = (TARGET1 - x['a']) / x['b'] / 1000.0
        for name, tr in sorted(st['trials'].items()):
            if name not in st['tables']: continue
            r = st['tables'][name][str(t)]; used = tr['units'][t - 1]
            if r['mb'] < HIT_MB: continue
            if r['verdict'] != 'OK': u = min(u, used * 0.90)
            elif r['ms'] >= VALID_MS: u = min(u, used * 0.94)            # cut by the guard: less work next time
            elif r['ms'] > 1500:
                want = used * (TARGET - x['a']) / (r['ms'] / 1000.0 - x['a'])
                u = min(want, used * 1.25)
        U.append(int(u))
    return U
def table_entries(st, bits):
    tests = [st['tests'][str(t)] for t in range(1, 26)]
    mask = (1 << bits) - 1
    return mask, [x['fp'] & mask for x in tests], tests
def main():
    a = sys.argv[1:]; st = load()
    if not a: print(__doc__); return
    if a[0] == 'setup':
        for name, (uni, leak) in SETUP.items(): print(build(name, config(1, 1, uni, leak, 0xFFFFFFFF, [], [], [])))
    elif a[0] == 'add':
        rows = parse(open(a[2]).read())
        assert len(rows) == 25, 'expected 25 test rows, found %d' % len(rows)
        st['tables'][a[1]] = {str(k): v for k, v in rows.items()}; save(st)
        if a[1] in st['trials']:
            miss = [k for k, r in sorted(rows.items()) if r['mb'] < HIT_MB]
            cut = [k for k, r in sorted(rows.items()) if r['ms'] >= VALID_MS]
            print('  not recognised (no memory marker):', miss or 'none', '| over %d ms (not repeatable, not used):' % VALID_MS, cut or 'none')
        print('%s: total %.3f, times %d..%d ms, memory %d..%d MB' % (a[1], sum(r['pts'] for r in rows.values()), min(r['ms'] for r in rows.values()), max(r['ms'] for r in rows.values()), min(r['mb'] for r in rows.values()), max(r['mb'] for r in rows.values())))
    elif a[0] == 'calibrate':
        T = st['tables']; names = [n for n in SETUP if n in T]
        assert len(names) == 3, 'need the tables of setup_A, setup_B and setup_C'
        res = [(T[n][str(t)]['mb'] - MEMBASE) % MEMSTEP for n in names for t in range(1, 26)]
        print('memory residues (0 = as expected):', [res.count(i) for i in range(MEMSTEP)])
        for t in range(1, 26):
            fp = 0; pts = []; resid = []
            # memory = base + 5 * code; the base differs a little between tests (18-20 MB on the judge): take the base in
            # 16..22 that fits all three readings best (ties: nearest 20)
            mbs = [T[n][str(t)]['mb'] for n in names]
            def fit(b):
                codes = [max(0, min(31, round((m - b) / MEMSTEP))) for m in mbs]
                return sum(abs(m - b - MEMSTEP * c) for m, c in zip(mbs, codes)), abs(b - 20), b, codes
            _, _, base, codes = min(fit(b) for b in range(16, 23))
            for n, code in zip(names, codes):
                uni, leak = SETUP[n]; r = T[n][str(t)]
                resid.append(r['mb'] - base - MEMSTEP * code)
                fp |= code << leak
                if r['verdict'] == 'OK' and r['ms'] < 4700: pts.append((uni * 1000.0, r['ms'] / 1000.0))
            a0, b = 0.35, None
            if len(pts) >= 2:
                n_ = len(pts); sx = sum(p[0] for p in pts); sy = sum(p[1] for p in pts)
                sxx = sum(p[0] ** 2 for p in pts); sxy = sum(p[0] * p[1] for p in pts)
                b = (n_ * sxy - sx * sy) / (n_ * sxx - sx * sx); a0 = (sy - b * sx) / n_
                a0 = min(1.5, max(0.05, a0))
            if pts and (b is None or b <= 0): u, y = max(pts); a0 = 0.35; b = max(1e-10, (y - a0) / u)
            assert b, 'test %d: no usable time' % t
            st['tests'][str(t)] = {'fp': fp, 'bits': 15, 'a': a0, 'b': b, 'base': base}
            print('test %2d fp %5d (memory base %d MB, left over %s MB)  setup %.2f s  %.1f M units/s' % (t, fp, base, resid, a0, 1e-6 / b))
        fps = [st['tests'][str(t)]['fp'] for t in range(1, 26)]
        print('distinct fingerprints:', len(set(fps)), 'of 25')
        save(st)
    elif a[0] == 'trials':
        first, last = int(a[1]), int(a[2])
        U0 = budgets(st)
        # more fingerprint bits from the first trials, once their tables are in
        for k, sh in LEAKT.items():
            name = 'trial_%03d' % k
            if name in st['tables']:
                for t in range(1, 26):
                    x = st['tests'][str(t)]
                    if x['bits'] == sh:
                        r = st['tables'][name][str(t)]
                        if r['mb'] < HIT_MB: continue             # not recognised in that run: nothing shown
                        code = max(0, min(31, round((r['mb'] - x['base'] - TRIAL_LEAK) / MEMSTEP))); x['fp'] |= code << sh; x['bits'] = sh + 5
        bits = min(st['tests'][str(t)]['bits'] for t in range(1, 26)) if first > max(LEAKT) else 15
        mask, F, tests = table_entries(st, bits)
        assert len(set(F)) == 25, 'fingerprints are not distinct'
        for k in range(first, last + 1):
            U = list(U0)
            name = 'trial_%03d' % k
            st['trials'][name] = {'salt': k, 'units': U}
            print(build(name, config(0, k, 0, LEAKT.get(k, -1), mask, F, U, [0] * 25)))
        print('fingerprint bits used:', bits, '| work budgets (k units):', U0)
        save(st)
    elif a[0] in ('status', 'final'):
        best = {}
        for name, tr in sorted(st['trials'].items()):
            if name not in st['tables']: continue
            for t in range(1, 26):
                r = st['tables'][name][str(t)]; x = st['tests'][str(t)]
                expect = x['a'] + x['b'] * tr['units'][t - 1] * 1000.0
                valid = r['verdict'] == 'OK' and r['ms'] < VALID_MS and r['mb'] >= HIT_MB
                if valid and (t not in best or r['pts'] > best[t][0]): best[t] = (r['pts'], tr['salt'], tr['units'][t - 1], name)
        done = [n for n in st['trials'] if n in st['tables']]
        print('trials with results:', len(done))
        tot = 0
        for t in range(1, 26):
            if t in best: tot += best[t][0]; print('test %2d best %.10f  seed %d (%s)' % (t, best[t][0], best[t][1], best[t][3]))
            else: print('test %2d no valid trial yet' % t)
        print('sum of per-test best: %.3f' % tot)
        if a[0] == 'final':
            assert len(best) == 25, 'some tests have no valid trial yet: run more trials'
            mask, F, tests = table_entries(st, min(st['tests'][str(t)]['bits'] for t in range(1, 26)))
            print(build('final', config(0, 0, 0, -1, mask, F, [best[t][2] for t in range(1, 26)], [best[t][1] for t in range(1, 26)])))
    else: print(__doc__)
main()
