# mkcost.py IN OUT : same instance with S = R = 0 (only the token cost depends on the order)
import sys
t = open(sys.argv[1]).read().split()
N = int(t[0]); p = 3 + 4 * N
out = [' '.join(t[0:3])]
for i in range(N): out.append(' '.join(t[3 + 4 * i: 7 + 4 * i]))
z = ' '.join(['0'] * N)
for i in range(2 * N): out.append(z)
p += 2 * N * N
M = int(t[p]); out.append(str(M)); p += 1
for i in range(M): out.append(t[p] + ' ' + t[p + 1]); p += 2
for i in range(N): out.append(t[p] + ' ' + t[p + 1]); p += 2
open(sys.argv[2], 'w').write('\n'.join(out) + '\n')
