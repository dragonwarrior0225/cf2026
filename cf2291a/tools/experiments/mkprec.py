# mkprec.py IN OUT M SEED : same instance with the precedence pairs replaced by M random pairs of a random hidden order (M=0: none)
import sys, random
src, dst, M, seed = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
t = open(src).read().split(); N = int(t[0])
head = 3 + 4 * N + 2 * N * N
m0 = int(t[head]); tail = t[head + 1 + 2 * m0:]
assert len(tail) == 2 * N, (len(tail), N)
rnd = random.Random(seed); order = list(range(1, N + 1)); rnd.shuffle(order)
pairs = set()
while len(pairs) < M:
    a, b = sorted(rnd.sample(range(N), 2)); pairs.add((order[a], order[b]))
out = [' '.join(t[:3])]
for i in range(N): out.append(' '.join(t[3 + 4 * i: 7 + 4 * i]))
p = 3 + 4 * N
for k in range(2 * N): out.append(' '.join(t[p + k * N: p + (k + 1) * N]))
out.append(str(M)); out += ['%d %d' % e for e in sorted(pairs)]
for i in range(N): out.append(' '.join(tail[2 * i: 2 * i + 2]))
open(dst, 'w').write('\n'.join(out) + '\n')
