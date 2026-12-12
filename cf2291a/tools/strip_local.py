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
# Remove indentation and arithmetic spacing between operands only if needed.
# Leave literals and preprocessor lines intact.
if len(txt.encode()) + txt.count('\n') >= 65536 or len(txt.encode()) >= 64000:
    lines = []
    for line in txt.split('\n'):
        if not line.lstrip().startswith('#') and '"' not in line and "'" not in line:
            line = re.sub(r'(?<=[\w)\]]) ([/%]) (?=[\w(])', r'\1', line.lstrip())
        lines.append(line)
    txt = '\n'.join(lines)
# Fold adjacent statements in the submission copy if further space is needed.
# A semicolon or brace already separates tokens. Keep preprocessor and literal
# lines, including all continued macro bodies, on their own lines.
if len(txt.encode()) + txt.count('\n') >= 65536 or len(txt.encode()) >= 64000:
    lines = []
    ordinary = False
    continued = False
    for line in txt.split('\n'):
        safe = bool(line) and not continued and not line.lstrip().startswith('#') and '"' not in line and "'" not in line
        continued = line.endswith(chr(92))
        if safe:
            for token in ('?', ':', '>>', '<<'):
                line = line.replace(' ' + token + ' ', token)
            line = line.replace('{ ', '{').replace(' }', '}')
        if ordinary and safe and lines[-1].endswith((';', '{', '}')) and len(lines[-1]) + len(line) <= 180:
            lines[-1] += line
        else:
            lines.append(line)
        ordinary = safe and not continued
    txt = '\n'.join(lines)
# Use short spellings only if the generated copy still exceeds the upload
# limit. Match complete tokens after the includes and keep literals untouched.
header, marker, code = txt.partition('\ntypedef long long ll;')
tokens = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\b[A-Za-z_]\w*\b')
shorten = (('double', 'db_'), ('static', 'ZS'), ('return', 'ZR'), ('int', 'ZI'),
           ('prefO', 'ZO'), ('prefP', 'ZP'), ('perm', 'ZQ'))
# Further aliases are used only when the original release spellings exceed the size limit.
extra = (
    'continue', 'unsigned', 'float', 'setState', 'bestPerm', 'sizeof', 'elapsed',
    'curCost', 'incoming', 'const', 'edgeLoss', 'hasPrec', 'limitLoss', 'while',
    'haveDual', 'copyOrder', 'threshold', 'hasWin', 'inline',
)
shorten += tuple((word, f'Z{i:02d}') for i, word in enumerate(extra))
# Optional aliases for the cyclic exchange search. Macro expansion keeps the
# compiler input identical to the corresponding development identifiers.
cycle_words = (
    'pStart sStart bestOutW best pos scale u32 ewf memcpy trial start noteBest rnd32 '
    'invBe blockedThreshold objective bestInW depth getBit refineFragments gBestTot '
    'required stampCur fragmentLen nCandP nCandS arcValue fullEval slack choices '
    'collect hiDepth sAdj candPW candSW charge gOfThr gainEdge pAdj reach right '
    'tmpBuf width validExchange lpAg bestF fsAg loDepth refineWindow searchWindow '
    'windowLambda slL '
).split()
cycle_aliases = 'HA HB HC HD HE HF HG HH HI HJ HK HL HM HN HO HP HQ HR HS HT HU HV HW HX HY HZ Ha Hb Hc Hd He Hf Hg Hh Hi Hj Hk Hl Hm Hn Ho Hp Hq Hr Hs Ht Hu Hv Hw Hx Hy Hz'.split()
shorten += tuple(zip(cycle_words, cycle_aliases))
# Additional token aliases for edge centering, in the packed submission only.
center_words = (
    'void', 'size_t', 'costMode', 'outgoing', 'incomingBias', 'remaining',
    'samples', 'cutPos', 'mask', 'haveBest', 'outgoingBias', 'chosen', 'break',
    'readInt', 'else', 'centeredRanks', 'applyExchange', 'reverse', 'previous',
    'inPos', 'joinEpoch', 'inversionBudget', 'likelihood', 'improved', 'inBuf',
    'placed', 'offset', 'tryExchange', 'weakestEdge', 'costDescent',
)
shorten += tuple((word, f"J{i:02d}") for i, word in enumerate(center_words))
for original, alias in shorten:
    if len(txt.encode()) + txt.count('\n') < 65536 and len(txt.encode()) < 64000:
        break
    assert marker and alias not in tokens.findall(txt)
    code = tokens.sub(lambda m: alias if m[0] == original else m[0], code)
    header += '\n#define ' + alias + ' ' + original
    txt = header + marker + code
# If the added search exceeds the limit, shorten three existing aliases.
# Only match complete tokens, preserving string and character literals.
if len(txt.encode()) + txt.count('\n') >= 65536 or len(txt.encode()) >= 64000:
    compact = {'ZI': 'Z', 'db_': 'X', 'ZS': 'Y'}
    assert not set(compact.values()).intersection(tokens.findall(txt))
    txt = tokens.sub(lambda m: compact.get(m[0], m[0]), txt)
# Last resort: rename the program's own identifiers to the shortest free names, most frequent first. Aliases of our
# own identifiers are expanded first, so their #define lines go too. The mapping is one-to-one over the whole file and
# skips keywords, library names and every identifier that comes from a header, so the compiled code does not change
# (check: the .text section of the object file is identical before and after).
if len(txt.encode()) + txt.count('\n') >= 65536 or len(txt.encode()) >= 64000:
    keywords = set("""auto break case char const continue default do double else enum extern float for goto if inline int long
        register restrict return short signed sizeof static struct switch typedef union unsigned void volatile while bool true false
        and or not xor bitand bitor compl and_eq or_eq xor_eq not_eq asm new delete this class public private protected
        template typename namespace using operator friend virtual explicit mutable try catch throw nullptr constexpr
        decltype noexcept alignas alignof char16_t char32_t thread_local static_assert export concept requires module import
        co_await co_yield co_return final override define include ifdef ifndef endif elif undef pragma defined line error""".split())
    external = set("""stdio stdlib string math time emmintrin h main malloc calloc realloc free qsort abs exit abort atoi atof atoll
        getenv memset memcpy memmove sprintf fprintf printf fwrite fread stdin stdout stderr log exp sqrt fabs pow fmin fmax
        log1p clock clock_t CLOCKS_PER_SEC size_t NULL always_inline""".split())
    def foreign(w):
        return w in keywords or w in external or w.startswith('_')
    lines = txt.split('\n')
    alias = {}
    keep = []
    for l in lines:
        m = re.match(r'#define (\w+) (\w+)$', l)
        if m and not foreign(m[2]):
            alias[m[1]] = m[2]
        else:
            keep.append(l)
    txt = '\n'.join(keep)
    txt = tokens.sub(lambda m: alias.get(m[0], m[0]), txt)
    head, body = txt.split('\n', 1)              # the comment line at the top stays
    counts = {}
    for t in tokens.findall(body):
        if t[0] not in '"\'' and not foreign(t):
            counts[t] = counts.get(t, 0) + 1
    used = set(tokens.findall(body))
    def names():
        first = 'abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ'
        for c in first:
            yield c
        for c in first:
            for d in first + '0123456789':
                yield c + d
        for c in first:
            for d in first + '0123456789':
                for e in first + '0123456789':
                    yield c + d + e
    gen = names()
    rename = {}
    for w in sorted(counts, key=lambda w: (-counts[w], w)):
        n = next(gen)
        while foreign(n) or (n in used and n not in counts):
            n = next(gen)
        rename[w] = n
    txt = head + '\n' + tokens.sub(lambda m: rename.get(m[0], m[0]), body)
# Check the judge limit even if line endings become CR LF.
assert len(txt.encode()) + txt.count('\n') < 65536, 'too long with CR LF: %d bytes' % (len(txt.encode()) + txt.count('\n'))
assert len(txt.encode()) < 64000, 'too long for Codeforces: %d bytes' % len(txt.encode())
open(sys.argv[2], 'w').write(txt)
