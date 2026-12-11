#!/usr/bin/env python3
"""Make the file that is submitted from the development file.

usage: strip_local.py solution_dev.cpp solution.cpp

Removes the development-only code (#ifdef LOCAL ... [#else ...] #endif; the #else part is kept), writes the
indentation with tabs, drops the comments and the empty lines inside the code (the description at the top
stays) and some spaces between symbols, which keeps the file below the 64 KB source limit of Codeforces.  The result is valid C and C++ at the same time: copy it to
solution.c as well."""
import re
import sys

out = []
state = []                    # stack: ['local', keeping the #else part?] for LOCAL blocks, ['other'] for the rest
for line in open(sys.argv[1]):
    t = line.strip()
    if t.startswith('#ifdef LOCAL'):
        state.append(['local', False])
        continue
    if t.startswith('#if'):
        state.append(['other'])
    elif t.startswith('#else') and state and state[-1][0] == 'local':
        state[-1][1] = True
        continue
    elif t.startswith('#endif'):
        top = state.pop()
        if top[0] == 'local':
            continue
    if any(s[0] == 'local' and not s[1] for s in state):
        continue
    out.append(line)
assert not state
txt = ''.join(out)
# development switch that is constant in the submitted file
for a, b in ((' && !(noExact & 1)', ''), (' && !(noExact & 2)', ''), ('#define noExact 0\n', '')):
    assert txt.count(a) == 1, a
    txt = txt.replace(a, b)
assert 'noExact' not in txt and 'LOCAL' not in txt
res = []
for l in txt.split('\n'):
    n = len(l) - len(l.lstrip(' '))
    l = '\t' * (n // 4) + ' ' * (n % 4) + l[n:]
    if '"' not in l and "'" not in l:
        l = re.sub(r'(\S) {3,}(/\*)', r'\1  \2', l)
    res.append(l)
txt = '\n'.join(res)
# the comments inside the code go too (they are all in the development file); the description at the top stays
m = re.match(r'\s*/\*.*?\*/', txt, re.S)
head, body = txt[:m.end()], txt[m.end():]
assert '"/*' not in body and "'/*" not in body
body = re.sub(r'[ \t]*/\*.*?\*/', '', body, flags=re.S)
body = re.sub(r'[ \t]+\n', '\n', body)
body = re.sub(r'\n{2,}', '\n', body)
# shorter still: no spaces after 'if' / 'for' / 'while' / 'switch', in ') {' and around assignments, comparisons, '&&'
# and '||' (only in lines without string or character literals).  Only white space
# between tokens goes, so the compiled code is the same (checked by comparing the assembly)
def tight(l):
    if '"' in l or "'" in l:
        return l
    l = re.sub(r'\b(if|for|while|switch) \(', r'\1(', l)
    for a in (' = ', ', ', ') {', ' && ', ' || ', ' += ', ' -= ', ' *= ', ' /= ', ' |= ', ' &= ', ' == ', ' != ', ' <= ', ' >= ', ' < ', ' > '):
        l = l.replace(a, a.strip(' ') if a != ') {' else '){')
    # Drop spaces around multiplication only between operands, so '/' and '*' cannot meet.
    l = re.sub(r'(?<=[\w)\]]) \* (?=[\w(])', '*', l)
    # Between operands these binary operators cannot join another operator.
    l = re.sub(r'(?<=[\w)\]]) ([+-]) (?=[\w(])', r'\1', l)
    l = l.replace('; ', ';')
    return l
body = '\n'.join(tight(l) for l in body.split('\n'))
txt = head + body
# For longer algorithms, keep brace-only lines with the preceding statement.
# Preprocessor directives and continued macro lines are kept verbatim.
if len(txt.encode()) + txt.count('\n') >= 65536 or len(txt.encode()) >= 64000:
    lines = []
    for line in txt.split('\n'):
        close = line.strip()
        if (lines and close in ('}', '};') and lines[-1].strip()
                and not lines[-1].lstrip().startswith('#') and not lines[-1].endswith(chr(92))):
            lines[-1] += close
        else:
            lines.append(line)
    txt = '\n'.join(lines)
# If necessary, compact indentation in the submission copy. The development
# source keeps the original layout, comments, and debugging branches.
if len(txt.encode()) + txt.count('\n') >= 65536 or len(txt.encode()) >= 64000:
    txt = re.sub(r'^\t{2,}', '\t', txt, flags=re.M)
# Check the judge limit even if line endings become CR LF.
assert len(txt.encode()) + txt.count('\n') < 65536, 'too long with CR LF: %d bytes' % (len(txt.encode()) + txt.count('\n'))
assert len(txt.encode()) < 64000, 'too long for Codeforces: %d bytes' % len(txt.encode())
open(sys.argv[2], 'w').write(txt)
