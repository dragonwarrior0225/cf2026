# costof.py INSTANCE ORDER : exact token cost of the order
import sys
t = open(sys.argv[1]).read().split()
N = int(t[0]); L0 = int(t[1])
O = [int(t[3 + 4 * i + 1]) for i in range(N)]; pin = [int(t[3 + 4 * i + 2]) for i in range(N)]; pout = [int(t[3 + 4 * i + 3]) for i in range(N)]
p = [int(x) - 1 for x in open(sys.argv[2]).read().split()]
assert sorted(p) == list(range(N))
T = L0; c = 0
for x in p: c += pin[x] * T + pout[x] * O[x]; T += O[x]
print(c)
