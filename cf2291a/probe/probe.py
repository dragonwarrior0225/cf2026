#!/usr/bin/env python3
"""Probe submissions for Codeforces 2291 A: what do the 25 preliminary tests look like?

    python3 probe.py build                 write submit/probe_A.cpp ... probe_G.cpp
    python3 probe.py add A table.txt       store the judge's result table of probe A (25 lines "#1: OK [..ms, ..MB]: points ..")
    python3 probe.py show                  everything decoded so far, one line per test
    python3 probe.py mock A DIR OUT        (local check) run build/probe_A on DIR/*.txt and write a table like the judge's

A probe file is the solver with a short search (1.2 s) plus probe_code.c: it prints an order near the best one whose
points, read as an integer of ten decimals, end in 25 chosen bits, and it uses 3 * (code + 4) MB more memory.
Probe A carries a checksum in the memory, so it also shows how much memory each test uses without the extra block."""
import json
import os
import re
import subprocess
import sys
from decimal import Decimal

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
STATE = os.environ.get('PROBE_STATE') or os.path.join(HERE, 'results.json')     # PROBE_STATE: another file (local checks)
PBITS = 25
MEM_STEP = 3
MEM_OFF = 4                   # the block is MEM_STEP * (code + MEM_OFF) MB
MEM_FAIL = 63
MEM_TOP = 60                  # largest code of a quantity shown as memory
BASE_TOL = 6                  # MB: how far the memory of one test without the block may be from the median of all tests

# name: (index in pfv[], meaning of code c)
FIELDS = {
    'n':      (0,  lambda c: 'N=%d' % (c + 1)),
    'm':      (1,  lambda c: 'M=%d..%d' % (5 * c, 5 * c + 4)),
    'dens':   (2,  lambda c: 'ordered by precedence %.1f%% of pairs' % (100 * (c / 63) ** 2)),
    'wfrac':  (3,  lambda c: 'agents with a window %.0f%%' % (100 * c / 31)),
    'wwid':   (4,  lambda c: 'their mean width %.1f places' % 2 ** (c / 7)),
    'twid':   (5,  lambda c: 'mean width after precedence %.1f places' % 2 ** (c / 7)),
    'ord':    (6,  lambda c: 'pairs with a fixed order %.1f%%' % (100 * c / 63)),
    'height': (7,  lambda c: 'longest chain %.1f%% of N' % (100 * (c / 60) ** 2)),
    'tau':    (8,  lambda c: 'budget at %s of the way from the cheapest to the dearest order' % ('no spread' if c == 127 else '>=131%' if c == 126 else '%.2f%%' % (100 * (c / 110) ** 2))),
    'cst':    (9,  lambda c: 'start cost / B %s' % ('>=1.25' if c == 63 else '%.2f' % (c / 50))),
    'cbest':  (10, lambda c: 'cost / B of the order found %.3f' % (1 - (c / 31) ** 2)),
    'const':  (11, lambda c: 'fixed part of the cost / B %.2f' % (c / 31)),
    'csm':    (12, lambda c: 'cheapest order / B %.3f' % (c / 60)),
    'smean':  (13, lambda c: 'S mean %.1f' % (100 * c / 63)),
    'ssd':    (14, lambda c: 'S sd %.1f' % (50 * c / 31)),
    'ssym':   (15, lambda c: 'corr(S_ij,S_ji) %+.2f' % (c / 7.5 - 1)),
    'rsd':    (16, lambda c: 'R sd %.3f' % (0.5 * c / 15)),
    'sr':     (17, lambda c: 'corr(S,R) %+.2f' % (c / 7.5 - 1)),
    'rmean':  (18, lambda c: 'R mean %.3f' % (c / 60)),
    'flags':  (19, lambda c: 'flags ' + (','.join(n for i, n in enumerate(('reciprocal', 'reducedChains', 'blockSwaps', 'exactPolish', 'beamBuilt', 'beamBetter', 'centred')) if c >> i & 1) or 'none')),
    'ge':     (20, lambda c: 'G per pair %.1f' % (100 * c / 63)),
    'ee':     (21, lambda c: 'E per pair %.3f' % (c / 63)),
    'rsym':   (22, lambda c: 'corr(R_ij,R_ji) %+.2f' % (c / 7.5 - 1)),
    'qmean':  (23, lambda c: 'Q mean %.1f' % (100 * c / 60)),
    'omax':   (24, lambda c: 'max O %d..%d' % (max(0, int(2 ** (c // 2) * (1.5 if c & 1 else 1) + 0.999) - 1), int(2 ** (c // 2) * (2 if c & 1 else 1.5) + 0.999) - 2)),
    'omr':    (25, lambda c: 'mean O / max O %.2f' % (c / 7)),
    'pmax':   (26, lambda c: 'max pin %d..%d' % (int(2 ** (c // 2) * (1.5 if c & 1 else 1) + 0.999), int(2 ** (c // 2) * (2 if c & 1 else 1.5) + 0.999) - 1)),
    'pmr':    (27, lambda c: 'mean pin / max pin %.2f' % (c / 7)),
    'l0':     (28, lambda c: 'L0 %d..%d' % (2 ** c, 2 ** (c + 1) - 1)),
    'ozero':  (29, lambda c: 'agents with O=0: ' + ('none', '<5%', '5-25%', '>=25%')[c]),
    'opcorr': (30, lambda c: 'corr(O,pin) %+.2f' % (c / 30 - 1)),
    'srow':   (31, lambda c: 'S row effect %.2f' % (c / 15)),
    'scol':   (32, lambda c: 'S column effect %.2f' % (c / 15)),
    'rrow':   (33, lambda c: 'R row effect %.2f' % (c / 15)),
    'rcol':   (34, lambda c: 'R column effect %.2f' % (c / 15)),
    'szero':  (35, lambda c: 'S zeros %.1f%%' % (100 * (c / 7) ** 2)),
    'rzero':  (36, lambda c: 'R zeros %.1f%%' % (100 * (c / 7) ** 2)),
    'sint':   (37, lambda c: 'S integers only' if c else 'S has decimals'),
    'stop':   (38, lambda c: 'mean of the best S per row %.1f' % (100 * c / 60)),
    'chk':    (39, lambda c: 'check %d' % c),
    'sq50':   (40, lambda c: 'S median %.0f' % (100 * c / 31)),
    'sq90':   (41, lambda c: 'S at 90%% %.1f' % (100 * c / 63)),
    'sq99':   (42, lambda c: 'S at 99%% %.1f' % (100 * c / 63)),
    'rq10':   (43, lambda c: 'R at 10%% %.3f' % (c / 63)),
    'rq01':   (44, lambda c: 'R at 1%% %.3f' % (c / 60)),
    'srk':    (45, lambda c: 'corr(S row, cheap order) %+.2f' % (c / 7.5 - 1)),
    'sck':    (46, lambda c: 'corr(S column, cheap order) %+.2f' % (c / 7.5 - 1)),
    'rrk':    (47, lambda c: 'corr(R row, cheap order) %+.2f' % (c / 7.5 - 1)),
    'rck':    (48, lambda c: 'corr(R column, cheap order) %+.2f' % (c / 7.5 - 1)),
    'wck':    (49, lambda c: 'corr(window middle, cheap order) %+.2f' % (c / 7.5 - 1)),
    'wpin':   (50, lambda c: 'windows of one place %.0f%%' % (100 * c / 7)),
    'esm':    (51, lambda c: 'ordered pairs that agree with the cheap order %.0f%%' % (100 * c / 60)),
}
# probe: (fields in the points, most significant first, with their bits; field shown as memory, None = checksum)
PROBES = {
    'A': ([('n', 9), ('m', 10), ('dens', 6)], None),
    'B': ([('chk', 2), ('wfrac', 5), ('wwid', 6), ('twid', 6), ('ord', 6)], 'height'),
    'C': ([('chk', 2), ('tau', 7), ('cst', 6), ('cbest', 5), ('const', 5)], 'csm'),
    'D': ([('chk', 2), ('smean', 6), ('ssd', 5), ('ssym', 4), ('rsd', 4), ('sr', 4)], 'rmean'),
    'E': ([('chk', 2), ('flags', 7), ('ge', 6), ('ee', 6), ('rsym', 4)], 'qmean'),
    'F': ([('chk', 2), ('omax', 5), ('omr', 3), ('pmax', 5), ('pmr', 3), ('l0', 5), ('ozero', 2)], 'opcorr'),
    'G': ([('chk', 2), ('srow', 4), ('scol', 4), ('rrow', 4), ('rcol', 4), ('szero', 3), ('rzero', 3), ('sint', 1)], 'stop'),
    'H': ([('chk', 2), ('sq50', 5), ('sq90', 6), ('sq99', 6), ('rq10', 6)], 'rq01'),
    'I': ([('chk', 2), ('srk', 4), ('sck', 4), ('rrk', 4), ('rck', 4), ('wck', 4), ('wpin', 3)], 'esm'),
}
for _k, (_f, _m) in PROBES.items():
    assert sum(b for _, b in _f) == PBITS, _k


def checksum(p):
    return ((p * 2654435761 & 0xFFFFFFFF) >> 7) % 63


# ---------------------------------------------------------------------------------------------------------- build
def patched_source(letter):
    src = open(os.path.join(ROOT, 'tools', 'solution_dev.cpp')).read()
    code = open(os.path.join(HERE, 'probe_code.c')).read()
    fields, mem = PROBES[letter]
    tab = ', '.join('%d, %d' % (FIELDS[n][0], b) for n, b in fields)
    code = code.replace('/*PROBE_TABLE*/', 'static const unsigned char pTab[] = {%s, 255};       /* probe %s */' % (tab, letter))
    code = code.replace('PROBE_MEM_EXPR', '(int)((want * 2654435761u >> 7) % 63)' if mem is None else 'pfv[%d]' % FIELDS[mem][0])
    code = code.replace('PROBE_ID_EXPR', str(ord(letter) - ord('A')))
    assert 'PROBE_' not in code

    def rep(a, b):
        nonlocal src
        assert src.count(a) == 1, (a[:70], src.count(a))
        src = src.replace(a, b)
    rep('    double tl = TIME_LIMIT, scale, tNow;\n', '    double tl = PTL, scale, tNow;\n')
    rep('            bsOn = N >= minNB && ordShare >= bsOrdThr;\n',
        '            bsOn = N >= minNB && ordShare >= bsOrdThr;\n            pBsOn = bsOn; bsOn = 0;         /* probe: the same memory on every test */\n')
    rep('        if (curCost >= c1) setState(start);\n    }\n', '        if (curCost >= c1) setState(start);\n    }\n    pCst = curCost;\n')
    rep('                if (beamBuild(bo, elapsed() + bmT) && bmF > curF) { setState(bo); noteBest(); }\n',
        '                if (beamBuild(bo, elapsed() + bmT)) { pBeam = 1; if (bmF > curF) { pBeam = 2; setState(bo); noteBest(); } }\n')
    rep('    if (haveBest && verify(bestPerm)) printOrder(bestPerm);\n    else if (haveSafe) printOrder(safe);\n    else printOrder(haveBest ? bestPerm : start);\n',
        '    probeFinish(haveBest && verify(bestPerm) ? bestPerm : haveSafe ? safe : haveBest ? bestPerm : start);\n')
    rep('int main(void) {\n', code + 'int main(void) {\n')
    return src


TOKENS = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\b[A-Za-z_]\w*\b')


def free_math_names(txt):
    """The packer may call one of our global variables j0, j1, jn, y0, y1 or yn: those are functions of <math.h>
    (fine for a local variable, an error for a global one).  Give such identifiers another free name of two characters."""
    used = set(TOKENS.findall(txt))
    free = (a + b for a in 'qQxXzZ' for b in 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789' if a + b not in used)
    ren = {n: next(free) for n in ('j0', 'j1', 'jn', 'y0', 'y1', 'yn') if n in used}
    return TOKENS.sub(lambda m: ren.get(m[0], m[0]), txt)


def build():
    os.makedirs(os.path.join(HERE, 'build'), exist_ok=True)
    os.makedirs(os.path.join(HERE, 'submit'), exist_ok=True)
    for letter in sorted(PROBES):
        dev = os.path.join(HERE, 'build', 'probe_%s_dev.cpp' % letter)
        out = os.path.join(HERE, 'submit', 'probe_%s.cpp' % letter)
        open(dev, 'w').write(patched_source(letter))
        subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'strip_local.py'), dev, out], check=True)
        txt = free_math_names(open(out).read())
        open(out, 'w').write(txt)
        print('probe %s: %s, %d bytes' % (letter, os.path.relpath(out, HERE), os.path.getsize(out)))


# ---------------------------------------------------------------------------------------------------------- decode
LINE = re.compile(r'#?\s*(\d+)\s*:?\s*(\w[\w ]*?)\s*\[\s*(\d+)\s*ms\s*,\s*(\d+)\s*MB\s*\]\s*:?\s*points\s+([0-9.]+)')


def parse_table(text):
    rows = {}
    for m in LINE.finditer(text):
        rows[int(m[1])] = {'verdict': m[2].strip(), 'ms': int(m[3]), 'mb': int(m[4]), 'pts': m[5]}
    return rows


def payload(pts):
    return int(Decimal(pts) * 10 ** 10) & ((1 << PBITS) - 1)


def split(letter, p):
    out = {}
    fields, _ = PROBES[letter]
    sh = PBITS
    for name, bits in fields:
        sh -= bits
        out[name] = p >> sh & ((1 << bits) - 1)
    return out


def load():
    return json.load(open(STATE)) if os.path.exists(STATE) else {'tables': {}}


def median(v):
    v = sorted(v)
    return v[len(v) // 2]


def decode_all(st, verbose=True):
    """-> {test: {field: code}}, notes"""
    res, notes, base = {}, [], {}
    tabs = st['tables']
    if 'A' in tabs:
        rows = tabs['A']
        b = {t: r['mb'] - MEM_STEP * (checksum(payload(r['pts'])) + MEM_OFF) for t, r in rows.items() if r['verdict'] == 'OK'}
        if b:
            med = median(b.values())
            for t, r in sorted(rows.items(), key=lambda x: int(x[0])):
                if t not in b:
                    notes.append('A test %s: verdict %s' % (t, r['verdict']))
                elif abs(b[t] - med) <= BASE_TOL:
                    base[t] = b[t]
                    res.setdefault(t, {}).update(split('A', payload(r['pts'])))
                elif abs(r['mb'] - MEM_STEP * (MEM_FAIL + MEM_OFF) - med) <= BASE_TOL:
                    notes.append('A test %s: the probe found no order (memory %d MB), no data' % (t, r['mb']))
                else:
                    notes.append('A test %s: checksum mismatch (memory %d MB, expected %d), ignored' % (t, r['mb'], med + MEM_STEP * (checksum(payload(r['pts'])) + MEM_OFF)))
            notes.append('A: memory without the block %s MB (median %d); %d of %d tests verified by checksum'
                         % (sorted(set(base.values())), med, len(base), len(rows)))
    med = median(base.values()) if base else None
    for letter in sorted(tabs):
        if letter == 'A':
            continue
        if med is None:
            notes.append('%s: add probe A first (it gives the memory base and N)' % letter)
            continue
        _, mem = PROBES[letter]
        for t, r in sorted(tabs[letter].items(), key=lambda x: int(x[0])):
            if r['verdict'] != 'OK':
                notes.append('%s test %s: verdict %s' % (letter, t, r['verdict']))
                continue
            x = (r['mb'] - base.get(t, med)) / MEM_STEP - MEM_OFF
            code = int(round(x))
            if abs(x - code) > 0.34 and t in base and code <= MEM_TOP + 1:
                notes.append('%s test %s: memory %d MB is between two codes (%s may be one step off)' % (letter, t, r['mb'], mem))
            if t not in base:
                notes.append('%s test %s: skipped (probe A gave nothing for this test)' % (letter, t))
                continue
            if code > MEM_TOP + 1:
                notes.append('%s test %s: the probe found no order, no data' % (letter, t))
                continue
            f = split(letter, payload(r['pts']))
            want = res[t]['n']
            if f['chk'] != ((want + ord(letter) - ord('A')) & 3):
                notes.append('%s test %s: check bits %d, expected %d - ignored (is this the table of probe %s?)'
                             % (letter, t, f['chk'], (want + ord(letter) - ord('A')) & 3, letter))
                continue
            del f['chk']
            f[mem] = min(MEM_TOP, max(0, code))
            res.setdefault(t, {}).update(f)
    return res, notes


def show():
    st = load()
    res, notes = decode_all(st)
    for t in sorted(res, key=int):
        print('test %2s: ' % t + '; '.join(FIELDS[k][1](v) for k, v in sorted(res[t].items(), key=lambda kv: FIELDS[kv[0]][0])))
    for n in notes:
        print('note:', n)
    json.dump({t: res[t] for t in sorted(res, key=int)}, open(os.path.splitext(STATE)[0] + '_decoded.json', 'w'), indent=1, sort_keys=True)


def add(letter, path):
    assert letter in PROBES, letter
    rows = parse_table(open(path).read())
    assert rows, 'no result lines found in ' + path
    st = load()
    st['tables'][letter] = {str(t): r for t, r in rows.items()}
    json.dump(st, open(STATE, 'w'), indent=1, sort_keys=True)
    print('probe %s: %d lines stored' % (letter, len(rows)))
    show()


# ---------------------------------------------------------------------------------------------------------- local check
def mock(letter, idir, out, scorer=None):
    """Run the submitted file of one probe on local instances the way the judge would and write its table."""
    scorer = scorer or os.environ.get('SCORER') or os.path.join(HERE, 'build', 'scorer')
    exe = os.path.join(HERE, 'build', 'probe_%s' % letter)
    subprocess.run(['g++', '-O2', '-std=c++23', '-o', exe, os.path.join(HERE, 'submit', 'probe_%s.cpp' % letter)], check=True)
    if not os.path.exists(scorer):
        subprocess.run(['g++', '-O2', '-o', scorer, os.path.join(ROOT, 'tools', 'scorer.cpp')], check=True)
    files = sorted(f for f in os.listdir(idir) if f.endswith('.txt'))
    par = int(os.environ.get('PAR', '8'))
    lines = [None] * len(files)

    def one(i):
        f = os.path.join(idir, files[i])
        o = '%s.%d.out' % (exe, i)
        r = subprocess.run(['/usr/bin/time', '-f', '%U %S %M', exe], stdin=open(f), stdout=open(o, 'w'), stderr=subprocess.PIPE, text=True)
        u, s, kb = r.stderr.split()[-3:]
        sc = subprocess.run([scorer, f, o], capture_output=True, text=True).stdout.split()[0]
        os.remove(o)
        pts = '%.10f' % float(sc) if '.' in sc else sc
        lines[i] = '#%d: OK [%dms, %dMB]: points %s score %s' % (i + 1, round(1000 * (float(u) + float(s))), round(int(kb) / 1024), pts.rstrip('0').rstrip('.'), pts)
    from concurrent.futures import ThreadPoolExecutor
    with ThreadPoolExecutor(par) as ex:
        list(ex.map(one, range(len(files))))
    open(out, 'w').write('\n'.join(lines) + '\n')
    print('wrote', out, 'for', len(files), 'instances')


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['build']:
        build()
    elif a[:1] == ['add'] and len(a) == 3:
        add(a[1].upper(), a[2])
    elif a[:1] == ['show']:
        show()
    elif a[:1] == ['mock'] and len(a) >= 4:
        mock(a[1].upper(), a[2], a[3], *a[4:5])
    else:
        sys.exit(__doc__)
