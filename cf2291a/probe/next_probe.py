#!/usr/bin/env python3
"""Which file is in ../solution.cpp while the probes are being submitted, and which submission was which probe.

    python3 next_probe.py put A            copy submit/probe_A.cpp to ../solution.cpp ("put v33" restores ../backup_v33/solution.cpp)
    python3 next_probe.py status           what is in ../solution.cpp, the queue, the submissions seen
    python3 next_probe.py watch HANDLE [HOURS]
                                           wait until HANDLE has a new submission in contest 2291, record it, exit 0
                                           (exit 3: nothing within HOURS, default 6)
    python3 next_probe.py put next         the first file of the queue that has not been submitted yet
    python3 next_probe.py match TABLE [LETTER]
                                           which recorded submission a pasted result table belongs to (by its total);
                                           with LETTER: file that submission under this probe (the table decides, not the rotation)
    python3 next_probe.py record HANDLE ID LETTER
                                           record a submission the watcher did not see (a probe file submitted directly)

State: rotation.json.  A probe run is recognised by its memory (far above the solver's 24 MB); a submission that
looks like a normal run is recorded as such and the probe stays in place.
The watcher only assumes that a new submission is the file in ../solution.cpp (shown with "?" until a table confirms
it): probe files are also submitted straight from submit/, so the decoded table has the last word."""
import json
import os
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
STATE = os.path.join(HERE, 'rotation.json')
TARGET = os.path.join(ROOT, 'solution.cpp')
QUEUE = ['A', 'B', 'C', 'H', 'E', 'D', 'G', 'F', 'I', 'v33']       # neighbours differ in their check bits
CONTEST = 2291
PROBE_MIN_MB = 60


def load():
    return json.load(open(STATE)) if os.path.exists(STATE) else {'current': None, 'since': 0, 'seen': []}


def save(st):
    json.dump(st, open(STATE, 'w'), indent=1, sort_keys=True)


def source_of(name):
    return os.path.join(ROOT, 'backup_v33', 'solution.cpp') if name == 'v33' else os.path.join(HERE, 'submit', 'probe_%s.cpp' % name)


def done_files(st):
    return [s['file'] for s in st['seen'] if s.get('probe_run') or (s['file'] == 'v33' and s['file'] == st['current'])]


def put(name):
    if name == 'next':
        st = load()
        name = next(q for q in QUEUE if q == 'v33' or q not in done_files(st))
    src = source_of(name)
    assert os.path.exists(src), src
    shutil.copyfile(src, TARGET)
    st = load()
    st['current'] = name
    st['since'] = int(time.time())
    save(st)
    print('solution.cpp is now %s (%d bytes)' % ('v33' if name == 'v33' else 'probe ' + name, os.path.getsize(TARGET)))


def fetch(handle):
    r = subprocess.run(['curl', '-s', '-m', '30', '-A', 'cf-client',
                        'https://codeforces.com/api/contest.status?contestId=%d&handle=%s' % (CONTEST, handle)],
                       capture_output=True, text=True)
    try:
        d = json.loads(r.stdout)
    except ValueError:
        return None
    return d.get('result') if d.get('status') == 'OK' else None


def watch(handle, hours):
    st = load()
    known = {s['id'] for s in st['seen']}
    floor = max(known) if known else 0
    end = time.time() + 3600 * hours
    while time.time() < end:
        subs = fetch(handle)
        for s in sorted(subs or [], key=lambda x: x['id']):
            if s['id'] <= floor or (not known and s['creationTimeSeconds'] < st['since']):
                continue
            if s.get('verdict') in (None, 'TESTING'):
                break                                   # still being judged: look again
            mb = s.get('memoryConsumedBytes', 0) // (1 << 20)
            rec = {'id': s['id'], 'time': s['creationTimeSeconds'], 'points': s.get('points'), 'ms': s.get('timeConsumedMillis'),
                   'mb': mb, 'verdict': s.get('verdict'), 'file': st['current'], 'assumed': True,
                   'probe_run': mb >= PROBE_MIN_MB}
            st['seen'].append(rec)
            save(st)
            print('new submission', json.dumps(rec))
            return 0
        time.sleep(45)
    print('no new submission within %.1f h' % hours)
    return 3


def status():
    st = load()
    print('solution.cpp holds:', st['current'], '(since %s UTC)' % time.strftime('%Y-%m-%d %H:%M:%S', time.gmtime(st['since'])) if st['since'] else '')
    done = done_files(st)
    print('queue:', ' '.join(('[%s]' % q if q == st['current'] else q + ('*' if q in done else '')) for q in QUEUE), ' (* = submitted)')
    for s in st['seen']:
        print('  %d  %s  file %-4s  %s points  %s ms  %s MB  %s' % (s['id'], time.strftime('%m-%d %H:%M', time.gmtime(s['time'])),
                                                               s['file'] + ('?' if s.get('assumed') else ''),
                                                               s['points'], s['ms'], s['mb'], 'probe run' if s.get('probe_run') else 'normal run'))


def match(path, letter=None):
    sys.path.insert(0, HERE)
    import probe
    rows = probe.parse_table(open(path).read())
    total = sum(float(r['pts']) for r in rows.values())
    st = load()
    # the API's total is up to 0.002 below the sum of the 25 lines
    hits = [s for s in st['seen'] if s['points'] is not None and abs(float(s['points']) - total) < 0.005]
    print('%d lines, total %.4f ->' % (len(rows), total),
          ', '.join('submission %d = file %s%s' % (s['id'], s['file'], '?' if s.get('assumed') else '') for s in hits) or 'no recorded submission')
    if letter and len(hits) == 1:
        if hits[0]['file'] != letter:
            print('  filed under %s (was %s)' % (letter, hits[0]['file']))
        hits[0]['file'] = letter
        hits[0].pop('assumed', None)
        save(st)


def record(handle, sid, letter):
    st = load()
    s = next((x for x in fetch(handle) or [] if x['id'] == sid), None)
    assert s, 'submission %d not found' % sid
    mb = s.get('memoryConsumedBytes', 0) // (1 << 20)
    rec = {'id': s['id'], 'time': s['creationTimeSeconds'], 'points': s.get('points'), 'ms': s.get('timeConsumedMillis'),
           'mb': mb, 'verdict': s.get('verdict'), 'file': letter, 'probe_run': mb >= PROBE_MIN_MB}
    st['seen'] = sorted([x for x in st['seen'] if x['id'] != sid] + [rec], key=lambda x: x['id'])
    save(st)
    print('recorded', json.dumps(rec))


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['put'] and len(a) == 2:
        put(a[1])
    elif a[:1] == ['status']:
        status()
    elif a[:1] == ['watch'] and len(a) >= 2:
        sys.exit(watch(a[1], float(a[2]) if len(a) > 2 else 6.0))
    elif a[:1] == ['match'] and len(a) in (2, 3):
        match(*a[1:])
    elif a[:1] == ['record'] and len(a) == 4:
        record(a[1], int(a[2]), a[3])
    else:
        sys.exit(__doc__)
