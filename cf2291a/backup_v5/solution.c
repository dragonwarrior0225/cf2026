/*
 * Codeforces 2291 A - Multi-Agent Collaboration Routing (scored optimisation problem)
 * Common subset of C and C++ (gcc -O2 -std=c11 ... -lm, or g++ -O2 -std=c++17 and later).
 *
 * score = 100 * (Q+G)/U * exp(-Cost/B) * exp(-0.002 E), so we maximise F = ln(Q+G) - Cost/B - 0.002 E over the
 * orders that respect the precedence DAG, the position windows and Cost <= B.
 *   Cost = const + sum over pairs (i before j) of O_i * pin_j;   G, E = sums over neighbouring pairs only.
 *
 * 1. Preprocessing: transitive closure and reduction of the DAG, windows tightened with it.
 * 2. N <= 10: exhaustive search.  N <= 20: bitmask DP gives the cheapest order (budget safety).
 * 3. Two valid starts (earliest deadline first; cheapest-first greedy), driven down in cost by best-insertion
 *    descent.  If still over budget, the cost alone is minimised until the budget is met (exact
 *    re-arrangement of every 12 consecutive agents by DP over subsets, and annealing).
 * 4. Simulated annealing on F.  The basic move exchanges two adjacent blocks: three neighbour pairs are new
 *    and, with prefix sums of O and pin, the cost change is O(1).
 *    a) Guided step: a pair x->y is taken from lists of the most promising successors / predecessors of every
 *       agent (see 5).  Making y follow x fixes two cuts of an exchange; the promising third cuts are listed
 *       (near ones, those that create a second pair from the lists, and the weakest edge within 24 places,
 *       where a whole run of agents that fit together can move) plus the two swaps that create the pair, and
 *       one of the listed moves - or none - is drawn with Boltzmann weights.
 *    b) Only valid moves are listed: windows and precedence are checked exactly, as far as the moves reach.
 *    c) Chains, in the spirit of Lin-Kernighan: when nothing is drawn, the most promising listed exchange is
 *       carried out tentatively; its worst new pair has to be removed by the next exchange, and so on, up to
 *       12 exchanges.  The chain is kept as soon as its total gain passes the annealing threshold within the
 *       budget, otherwise undone.  Rows inside a chain use only the first entries of the lists.
 *    d) While the budget binds, the cost is priced higher than in F (the factor adapts to the share of moves
 *       the budget blocks).  The answer is the best order by F itself seen within the budget.
 *    e) Temperatures: a short probe run cools over a wide range and records how often guided steps are
 *       accepted; the main run cools only through the band where that share falls from 30 % to 1 % and ends
 *       with a short quench of the best order.
 * 5. Candidate lists.  Cost = cost of the cheapest order (ascending O/pin) + the sum of |O_a pin_b - O_b pin_a|
 *    over the pairs that stand against that order.  If y follows x directly, every agent between them in the
 *    cheapest order stands against it with x or with y: pen(x,y), a lower bound on the cost of that pair.
 *    The assignment problem on value - pen (Hungarian algorithm) gives dual values; the lists hold the 8
 *    pairs with the best reduced value per agent, plus the 4 best among the agents standing near.  When the
 *    matrices show row / column effects, the chains also judge pairs by their reduced value.
 * 6. When the neighbour terms dominate, a second start is tried: the assignment problem without the penalty,
 *    its cycles patched into one path and repaired; the annealing continues from it if it is competitive.
 * 7. All sums are exact integers (S, R, Q in thousandths, cost in 64 bits); the answer is re-checked against
 *    the original input before printing.
 * 8. Time: the judge counts processor time; under Windows, where clock() is real time, the processor time of
 *    the process is read (GetProcessTimes), and the real time is capped as well.
 *
 * The commented source is tools/solution_dev.cpp (comments are dropped here: 64 KB source limit).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int u32;
#define SZ 512
#define MAXM 5008
#define KG 8
#define KL 4
#define KC (KG + KL)
static int kG = KG, kL = KL;
#define TIME_LIMIT 4.82
#define WALL_EXTRA 1.18
static int N, M;
static ll L0, Bud, Qsum;
static int OO[SZ], PI[SZ], PO[SZ];
static u32 W[SZ * SZ];
static int lo[SZ], hi[SZ];
static int lo0[SZ], hi0[SZ];
static int eu[MAXM], ev[MAXM];
static int sStart[SZ + 1], sAdj[MAXM], pStart[SZ + 1], pAdj[MAXM];
static ull reach[SZ][8], ancs[SZ][8];
static ull canF[SZ][8];
static int topo[SZ];
static clock_t clk0;
#ifdef _WIN64
typedef struct { unsigned long lo, hi; } WinFt;
extern void *winProc(void) __asm__("GetCurrentProcess");
extern int winTimes(void *, WinFt *, WinFt *, WinFt *, WinFt *) __asm__("GetProcessTimes");
#endif
static double elapsed(void) {
	double w;
	w = (double)(clock() - clk0) / (double)CLOCKS_PER_SEC;
#ifdef _WIN64
	{
		WinFt a, b, k, u;
		if (winTimes(winProc(), &a, &b, &k, &u)) {
			double c = (((double)k.hi + (double)u.hi) * 4294967296.0 + (double)k.lo + (double)u.lo) * 1e-7;
			return c > w - WALL_EXTRA ? c : w - WALL_EXTRA;
		}
	}
#endif
	return w;
}
static ull rngS = 0x9E3779B97F4A7C15ULL;
static inline ull rng(void) {
	rngS ^= rngS >> 12; rngS ^= rngS << 25; rngS ^= rngS >> 27;
	return rngS * 0x2545F4914F6CDD1DULL;
}
static inline int rnd32(u32 r, int n) { return (int)(((ull)r * (ull)(u32)n) >> 32); }
static int popc(ull x) { int c = 0; while (x) { x &= x - 1; c++; } return c; }
static inline int getBit(const ull *b, int i) { return (int)((b[i >> 6] >> (i & 63)) & 1ULL); }
static inline void setBit(ull *b, int i) { b[i >> 6] |= 1ULL << (i & 63); }
static char *inBuf;
static size_t inLen, inPos;
static void readAll(void) {
	size_t cap = (size_t)1 << 22, n = 0;
	inBuf = (char *)malloc(cap + 1);
	for (;;) {
		size_t got = fread(inBuf + n, 1, cap - n, stdin);
		n += got;
		if (n < cap) break;
		cap <<= 1;
		inBuf = (char *)realloc(inBuf, cap + 1);
	}
	inBuf[n] = 0; inLen = n; inPos = 0;
}
static inline void skipWs(void) { while (inPos < inLen && (unsigned char)inBuf[inPos] <= ' ') inPos++; }
static ll readInt(void) {
	ll v = 0;
	skipWs();
	while (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') v = v * 10 + (inBuf[inPos++] - '0');
	return v;
}
static int readMilli(void) {
	int v = 0;
	skipWs();
	while (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') v = v * 10 + (inBuf[inPos++] - '0');
	v *= 1000;
	if (inPos < inLen && inBuf[inPos] == '.') {
		int mul = 100;
		inPos++;
		while (inPos < inLen && inBuf[inPos] >= '0' && inBuf[inPos] <= '9') {
			v += (inBuf[inPos++] - '0') * mul;
			mul /= 10;
		}
	}
	return v;
}
static void readInput(void) {
	int i, j;
	readAll();
	N = (int)readInt(); L0 = readInt(); Bud = readInt();
	Qsum = 0;
	for (i = 0; i < N; i++) {
		Qsum += readMilli();
		OO[i] = (int)readInt(); PI[i] = (int)readInt(); PO[i] = (int)readInt();
	}
	for (i = 0; i < N; i++) for (j = 0; j < N; j++) W[i * SZ + j] = (u32)readMilli() << 12;
	for (i = 0; i < N; i++) for (j = 0; j < N; j++) W[i * SZ + j] |= (u32)readMilli();
	M = (int)readInt();
	if (M > MAXM - 8) M = MAXM - 8;
	for (i = 0; i < M; i++) { eu[i] = (int)readInt() - 1; ev[i] = (int)readInt() - 1; }
	for (i = 0; i < N; i++) { lo0[i] = (int)readInt(); hi0[i] = (int)readInt(); }
	free(inBuf);
}
static void preprocess(void) {
	static int rs[SZ + 1], ra[MAXM], fillp[SZ + 1], indeg[SZ], queue[SZ], inTopo[SZ], ku[MAXM], kv[MAXM];
	int i, t, w, qh = 0, qt = 0, m2 = 0;
	for (i = 0; i < M; i++) rs[eu[i] + 1]++;
	for (i = 0; i < N; i++) rs[i + 1] += rs[i];
	memcpy(fillp, rs, sizeof(rs));
	for (i = 0; i < M; i++) ra[fillp[eu[i]]++] = ev[i];
	for (i = 0; i < M; i++) indeg[ev[i]]++;
	for (i = 0; i < N; i++) if (!indeg[i]) queue[qt++] = i;
	while (qh < qt) {
		int u = queue[qh++];
		inTopo[u] = 1;
		for (t = rs[u]; t < rs[u + 1]; t++) if (--indeg[ra[t]] == 0) queue[qt++] = ra[t];
	}
	for (i = 0; i < N; i++) if (!inTopo[i]) queue[qt++] = i;
	memcpy(topo, queue, sizeof(int) * (size_t)N);
	for (t = N - 1; t >= 0; t--) {
		int u = topo[t], e;
		for (e = rs[u]; e < rs[u + 1]; e++) {
			int v = ra[e];
			for (w = 0; w < 8; w++) reach[u][w] |= reach[v][w];
			setBit(reach[u], v);
		}
	}
	for (i = 0; i < N; i++) { int v; for (v = 0; v < N; v++) if (getBit(reach[i], v)) setBit(ancs[v], i); }
	for (i = 0; i < N; i++) {
		ull un[8]; int e;
		memset(un, 0, sizeof(un));
		for (e = rs[i]; e < rs[i + 1]; e++) for (w = 0; w < 8; w++) un[w] |= reach[ra[e]][w];
		for (e = rs[i]; e < rs[i + 1]; e++) if (!getBit(un, ra[e])) { ku[m2] = i; kv[m2] = ra[e]; m2++; }
	}
	memset(sStart, 0, sizeof(sStart)); memset(pStart, 0, sizeof(pStart));
	for (i = 0; i < m2; i++) { sStart[ku[i] + 1]++; pStart[kv[i] + 1]++; }
	for (i = 0; i < N; i++) { sStart[i + 1] += sStart[i]; pStart[i + 1] += pStart[i]; }
	memcpy(fillp, sStart, sizeof(sStart));
	for (i = 0; i < m2; i++) sAdj[fillp[ku[i]]++] = kv[i];
	memcpy(fillp, pStart, sizeof(pStart));
	for (i = 0; i < m2; i++) pAdj[fillp[kv[i]]++] = ku[i];
	for (i = 0; i < N; i++) {
		int na = 0, nd = 0;
		for (w = 0; w < 8; w++) { na += popc(ancs[i][w]); nd += popc(reach[i][w]); }
		lo[i] = lo0[i] > na + 1 ? lo0[i] : na + 1;
		hi[i] = hi0[i] < N - nd ? hi0[i] : N - nd;
	}
	for (t = 0; t < N; t++) {
		int u = topo[t], e;
		for (e = sStart[u]; e < sStart[u + 1]; e++) if (lo[sAdj[e]] < lo[u] + 1) lo[sAdj[e]] = lo[u] + 1;
	}
	for (t = N - 1; t >= 0; t--) {
		int u = topo[t], e;
		for (e = sStart[u]; e < sStart[u + 1]; e++) if (hi[u] > hi[sAdj[e]] - 1) hi[u] = hi[sAdj[e]] - 1;
	}
	for (i = 0; i < N; i++) {
		int y;
		for (y = 0; y < N; y++) {
			int a, b, ok = 1;
			if (y == i || getBit(reach[y], i)) continue;
			for (w = 0; w < 8 && ok; w++) if (reach[i][w] & ancs[y][w]) ok = 0;
			if (!ok) continue;
			a = lo[i] > lo[y] - 1 ? lo[i] : lo[y] - 1;
			b = hi[i] < hi[y] - 1 ? hi[i] : hi[y] - 1;
			if (a <= b) setBit(canF[i], y);
		}
	}
}
static int perm[SZ + 2];
static int pos[SZ + 1];
static double prefO[SZ + 2], prefP[SZ + 2];
static double dOO[SZ + 1], dPI[SZ + 1];
static int slL[SZ + 2], slR[SZ + 2];
static float LW[SZ * SZ], LWT[SZ * SZ];
static float ewf[SZ + 2];
static int lwKind = -1;
static ll curG, curE, curCost, gRef;
static double curF, invB, invBe, slack, curT;
static double gMu = 1.0;
static double muRate = 0.03, muMax = 200.0;
static int nUp, nBlk;
static int costMode;
static int bestPerm[SZ + 2];
static double bestF;
static int haveBest;
static int tmpBuf[SZ + 2];
static float tmpF[SZ + 2];
#define LOGN 4096
static double logTab[LOGN];
static int candS[SZ + 1][KC], candP[SZ + 1][KC], nCandS[SZ + 1], nCandP[SZ + 1];
static float candSW[SZ + 1][KC], candPW[SZ + 1][KC];
static void fullEval(const int *p, ll *G, ll *E, ll *C) {
	ll g = 0, e = 0, c = 0, tok = L0;
	int k;
	for (k = 1; k <= N; k++) {
		int x = p[k];
		c += (ll)PI[x] * tok + (ll)PO[x] * OO[x];
		tok += OO[x];
		if (k > 1) { u32 w = W[p[k - 1] * SZ + x]; g += (ll)(w >> 12); e += (ll)(w & 4095); }
	}
	*G = g; *E = e; *C = c;
}
static double objective(ll G, ll E, ll C) {
	return log((double)(Qsum + G) + 1e-9) - (double)C * invB - 2e-6 * (double)E;
}
static void fillLW(void) {
	int x, y, p;
	if (costMode) {
		if (lwKind != 0) { memset(LW, 0, sizeof(LW)); memset(LWT, 0, sizeof(LWT)); lwKind = 0; }
		for (p = 0; p <= N; p++) ewf[p] = 0;
		return;
	}
	{
		double lam = 1.0 / ((double)(Qsum + curG) + 1e-9);
		gRef = curG; lwKind = 1;
		for (x = 0; x < N; x++) {
			const u32 *w = W + x * SZ;
			float *o = LW + x * SZ;
			for (y = 0; y < N; y++) o[y] = (float)((double)(w[y] >> 12) * lam - 2e-6 * (double)(w[y] & 4095));
		}
		for (x = 0; x < N; x += 16) for (y = 0; y < N; y += 16) {
			int x1 = x + 16 < N ? x + 16 : N, y1 = y + 16 < N ? y + 16 : N, u, v;
			for (u = x; u < x1; u++) for (v = y; v < y1; v++) LWT[v * SZ + u] = LW[u * SZ + v];
		}
	}
	for (p = 0; p <= N; p++) ewf[p] = LW[perm[p] * SZ + perm[p + 1]];
}
static inline int lwStale(void) {
	double d = (double)(curG - gRef);
	if (d < 0) d = -d;
	return d > 0.01 * ((double)(Qsum + gRef) + 1.0);
}
static void refreshF(void) {
	double qg = (double)(Qsum + curG) + 1e-9;
	curF = costMode ? -(double)curCost * invB : log(qg) - (double)curCost * invB - 2e-6 * (double)curE;
	slack = costMode ? 1e300 : (double)(Bud - curCost);
}
static void precPlaces(void);
static void bkFix(int a, int b);
static void setState(const int *ord) {
	int p;
	perm[0] = N; perm[N + 1] = N;
	prefO[0] = 0; prefP[0] = 0;
	for (p = 1; p <= N; p++) {
		int x = ord[p];
		perm[p] = x; pos[x] = p;
		prefO[p] = prefO[p - 1] + OO[x]; prefP[p] = prefP[p - 1] + PI[x];
		slL[p] = p - lo0[x]; slR[p] = hi0[x] - p;
	}
	fullEval(perm, &curG, &curE, &curCost);
	if (costMode || lwKind != 1 || lwStale()) fillLW();
	else for (p = 0; p <= N; p++) ewf[p] = LW[perm[p] * SZ + perm[p + 1]];
	invBe = invB * gMu;
	refreshF();
	precPlaces();
	bkFix(1, N);
}
static inline void noteBest(void) {
	if (slack < 0) return;
	if (!haveBest || curF > bestF) { haveBest = 1; bestF = curF; memcpy(bestPerm, perm, sizeof(int) * (size_t)(N + 2)); }
}
static int hasPrec, hasWin, hasCons;
static int fsPos[SZ + 1], lpPos[SZ + 1];
static void precRefS(int u) {
	int e, f = N + 1;
	for (e = sStart[u]; e < sStart[u + 1]; e++) { int q = pos[sAdj[e]]; if (q < f) f = q; }
	fsPos[u] = f;
}
static void precRefP(int w) {
	int e, l = 0;
	for (e = pStart[w]; e < pStart[w + 1]; e++) { int q = pos[pAdj[e]]; if (q > l) l = q; }
	lpPos[w] = l;
}
static void precPlaces(void) {
	int x;
	for (x = 0; x < N; x++) { precRefS(x); precRefP(x); }
}
static inline void precMoved(int v, int o) {
	int t = pos[v], e;
	if (t < o) {
		for (e = pStart[v]; e < pStart[v + 1]; e++) { int u = pAdj[e]; if (t < fsPos[u]) fsPos[u] = t; }
		for (e = sStart[v]; e < sStart[v + 1]; e++) { int w = sAdj[e]; if (lpPos[w] == o) precRefP(w); }
	} else {
		for (e = sStart[v]; e < sStart[v + 1]; e++) { int w = sAdj[e]; if (t > lpPos[w]) lpPos[w] = t; }
		for (e = pStart[v]; e < pStart[v + 1]; e++) { int u = pAdj[e]; if (fsPos[u] == o) precRefS(u); }
	}
}
static int validExchange(int i, int j, int k) {
	int lenL = j - i + 1, lenR = k - j, p, e;
	if (hasWin) {
		for (p = i; p <= j; p++) if (slR[p] < lenR) return 0;
		for (p = j + 1; p <= k; p++) if (slL[p] < lenL) return 0;
	}
	if (!hasPrec) return 1;
	if (lenL <= lenR) {
		for (p = i; p <= j; p++) {
			int u = perm[p], f = fsPos[u];
			if (f > k) continue;
			if (f > j) return 0;
			for (e = sStart[u]; e < sStart[u + 1]; e++) { int q = pos[sAdj[e]]; if (q > j && q <= k) return 0; }
		}
	} else {
		for (p = j + 1; p <= k; p++) {
			int v = perm[p], l = lpPos[v];
			if (l < i) continue;
			if (l <= j) return 0;
			for (e = pStart[v]; e < pStart[v + 1]; e++) { int q = pos[pAdj[e]]; if (q >= i && q <= j) return 0; }
		}
	}
	return 1;
}
static void applyExchange(int i, int j, int k) {
	int lenL = j - i + 1, lenR = k - j, p;
	if (lenL <= lenR) {
		memcpy(tmpBuf, perm + i, sizeof(int) * (size_t)lenL);
		memmove(perm + i, perm + j + 1, sizeof(int) * (size_t)lenR);
		memcpy(perm + i + lenR, tmpBuf, sizeof(int) * (size_t)lenL);
	} else {
		memcpy(tmpBuf, perm + j + 1, sizeof(int) * (size_t)lenR);
		memmove(perm + i + lenR, perm + i, sizeof(int) * (size_t)lenL);
		memcpy(perm + i, tmpBuf, sizeof(int) * (size_t)lenR);
	}
	for (p = i; p <= k; p++) {
		int x = perm[p];
		pos[x] = p;
		prefO[p] = prefO[p - 1] + dOO[x]; prefP[p] = prefP[p - 1] + dPI[x];
		slL[p] = p - lo0[x]; slR[p] = hi0[x] - p;
	}
	if (hasWin) bkFix(i, k);
	if (hasPrec) {
		int m = i + lenR;
		for (p = i; p < m; p++) precMoved(perm[p], p + lenL);
		for (p = m; p <= k; p++) precMoved(perm[p], p - lenR);
	}
}
static void doExchange(int i, int j, int k, double dC) {
	int a = perm[i - 1], b = perm[i], c = perm[j], d = perm[j + 1], e = perm[k], f = perm[k + 1];
	int lenL = j - i + 1, lenR = k - j;
	u32 wo = W[a * SZ + b] + W[c * SZ + d] + W[e * SZ + f], wn = W[a * SZ + d] + W[e * SZ + b] + W[c * SZ + f];
	if (lenL > 1) memcpy(tmpF, ewf + i, sizeof(float) * (size_t)(lenL - 1));
	if (lenR > 1) memmove(ewf + i, ewf + j + 1, sizeof(float) * (size_t)(lenR - 1));
	if (lenL > 1) memcpy(ewf + i + lenR, tmpF, sizeof(float) * (size_t)(lenL - 1));
	ewf[i - 1] = LW[a * SZ + d]; ewf[i + lenR - 1] = LW[e * SZ + b]; ewf[k] = LW[c * SZ + f];
	applyExchange(i, j, k);
	curG += (ll)(wn >> 12) - (ll)(wo >> 12); curE += (ll)(wn & 4095) - (ll)(wo & 4095); curCost += (ll)dC;
	refreshF();
	noteBest();
}
static inline int acceptDelta(double d) {
	if (d >= 0) return 1;
	return d > curT * logTab[rng() >> 52];
}
static int tryExchange(int i, int j, int k) {
	double OL = prefO[j] - prefO[i - 1], PL = prefP[j] - prefP[i - 1], OR_ = prefO[k] - prefO[j], PR = prefP[k] - prefP[j];
	double dC = OR_ * PL - OL * PR, d;
	if (dC > 0) { nUp++; if (dC > slack) { nBlk++; return 0; } }
	d = (double)LW[perm[i - 1] * SZ + perm[j + 1]] + (double)LW[perm[k] * SZ + perm[i]] + (double)LW[perm[j] * SZ + perm[k + 1]]
		- (double)ewf[i - 1] - (double)ewf[j] - (double)ewf[k] - dC * invBe;
	if (!acceptDelta(d)) return 0;
	if (!validExchange(i, j, k)) return 0;
	doExchange(i, j, k, dC);
	return 1;
}
static void doSwap(int a, int b, double dC) {
	int x = perm[a], y = perm[b], A = perm[a - 1], Cn = perm[a + 1], Dp = perm[b - 1], Fn = perm[b + 1], p;
	u32 wo = W[A * SZ + x] + W[x * SZ + Cn] + W[Dp * SZ + y] + W[y * SZ + Fn];
	u32 wn = W[A * SZ + y] + W[y * SZ + Cn] + W[Dp * SZ + x] + W[x * SZ + Fn];
	double dO = dOO[y] - dOO[x], dP = dPI[y] - dPI[x];
	perm[a] = y; perm[b] = x; pos[y] = a; pos[x] = b;
	if (hasPrec) { precMoved(y, b); precMoved(x, a); }
	ewf[a - 1] = LW[A * SZ + y]; ewf[a] = LW[y * SZ + Cn]; ewf[b - 1] = LW[Dp * SZ + x]; ewf[b] = LW[x * SZ + Fn];
	for (p = a; p < b; p++) { prefO[p] += dO; prefP[p] += dP; }
	slL[a] = a - lo0[y]; slR[a] = hi0[y] - a; slL[b] = b - lo0[x]; slR[b] = hi0[x] - b;
	if (hasWin) { bkFix(a, a); bkFix(b, b); }
	curG += (ll)(wn >> 12) - (ll)(wo >> 12); curE += (ll)(wn & 4095) - (ll)(wo & 4095); curCost += (ll)dC;
	refreshF();
	noteBest();
}
static int trySwap(int a, int b) {
	int x, y, dist;
	double sOM, sPM, dC, d;
	if (a > b) { int t = a; a = b; b = t; }
	if (a == b) return 0;
	if (b == a + 1) return tryExchange(a, a, b);
	x = perm[a]; y = perm[b]; dist = b - a;
	if (slR[a] < dist || slL[b] < dist) return 0;
	if (hasPrec && (fsPos[x] <= b || lpPos[y] >= a)) return 0;
	sOM = prefO[b - 1] - prefO[a]; sPM = prefP[b - 1] - prefP[a];
	dC = (dPI[x] - dPI[y]) * sOM + (dOO[y] - dOO[x]) * sPM + dOO[y] * dPI[x] - dOO[x] * dPI[y];
	if (dC > 0) { nUp++; if (dC > slack) { nBlk++; return 0; } }
	d = (double)LW[perm[a - 1] * SZ + y] + (double)LW[y * SZ + perm[a + 1]] + (double)LW[perm[b - 1] * SZ + x] + (double)LW[x * SZ + perm[b + 1]]
		- (double)ewf[a - 1] - (double)ewf[a] - (double)ewf[b - 1] - (double)ewf[b] - dC * invBe;
	if (!acceptDelta(d)) return 0;
	doSwap(a, b, dC);
	return 1;
}
#define LIM_ADD(n)
static int bkR[SZ / 16 + 2], bkL[SZ / 16 + 2];
static int winLong = 48;
static double limG = 1.5;
static void bkFix(int a, int b) {
	int t, u;
	for (t = a >> 4; t <= b >> 4; t++) {
		int u0 = t << 4, u1 = u0 + 15, mr = 1 << 30, ml = 1 << 30;
		if (u0 < 1) u0 = 1;
		if (u1 > N) u1 = N;
		for (u = u0; u <= u1; u++) { if (slR[u] < mr) mr = slR[u]; if (slL[u] < ml) ml = slL[u]; }
		bkR[t] = mr; bkL[t] = ml;
	}
}
static int minOver(const int *v, const int *bk, int a, int b) {
	int m = 1 << 30, t;
	if (b - a < 24) { for (t = a; t <= b; t++) if (v[t] < m) m = v[t]; LIM_ADD((b - a + 2) >> 1); return m; }
	{
		int ba = (a + 15) >> 4, bb = (b + 1) >> 4;
		for (t = a; t < (ba << 4); t++) if (v[t] < m) m = v[t];
		for (t = ba; t < bb; t++) if (bk[t] < m) m = bk[t];
		for (t = bb << 4; t <= b; t++) if (v[t] < m) m = v[t];
		LIM_ADD(8 + ((bb - ba) >> 1));
	}
	return m;
}
static int rP, rQ, rL, aV, aStop, cV, cStop, aCap, cCap, capKnown, rOut, rSteps, rCnt;
static double limC = 0;
static int limM(int p, int q, int *kHiOut, int *iLoOut) {
	int L = q - 1 - p, kHi = N, iLo = 1, t, e;
	if (hasWin) { if (slL[q] < L) kHi = q - 1; if (slR[p] < L) iLo = p + 1; }
	if (hasPrec) { if (lpPos[perm[q]] > p) kHi = q - 1; if (fsPos[perm[p]] < q) iLo = p + 1; }
	if (kHi < q && iLo > p) return 0;
	for (t = p + 1; t < q; t++) {
		if (hasWin) {
			if (q - 1 + slR[t] < kHi) kHi = q - 1 + slR[t];
			if (p + 1 - slL[t] > iLo) iLo = p + 1 - slL[t];
		}
		if (hasPrec) {
			int u = perm[t], f = fsPos[u], l = lpPos[u];
			if (f <= kHi) {
				if (f < q) { f = N + 1; for (e = sStart[u]; e < sStart[u + 1]; e++) { int z = pos[sAdj[e]]; if (z >= q && z < f) f = z; } }
				if (f - 1 < kHi) kHi = f - 1;
			}
			if (l >= iLo) {
				if (l > p) { l = 0; for (e = pStart[u]; e < pStart[u + 1]; e++) { int z = pos[pAdj[e]]; if (z <= p && z > l) l = z; } }
				if (l + 1 > iLo) iLo = l + 1;
			}
		}
		if (kHi < q && iLo > p) { LIM_ADD(t - p); return 0; }
	}
	LIM_ADD(L);
	if (hasWin) {
		for (t = q; t <= kHi && slL[t] >= L; t++) { }
		LIM_ADD(t - q);
		kHi = t - 1;
		for (t = p; t >= iLo && slR[t] >= L; t--) { }
		LIM_ADD(p - t);
		iLo = t + 1;
		if (kHi < q && iLo > p) return 0;
	}
	*kHiOut = kHi; *iLoOut = iLo;
	return 1;
}
static void rowCaps(void) {
	aCap = rQ - 1 + minOver(slR, bkR, rP + 1, rQ - 1);
	cCap = rP + 1 - minOver(slL, bkL, rP + 1, rQ - 1);
	capKnown = 1;
}
static inline int okA(int k) {
	while (aV < k) {
		int t = aV + 1;
		if (aStop) return 0;
		LIM_ADD(1); rSteps++;
		if (hasWin && slL[t] < rL) { aStop = 1; return 0; }
		if (hasPrec) {
			int w = perm[t], l = lpPos[w], e;
			if (l > rP) {
				if (l < rQ) { aStop = 1; return 0; }
				for (e = pStart[w]; e < pStart[w + 1]; e++) { int z = pos[pAdj[e]]; if (z > rP && z < rQ) { aStop = 1; return 0; } }
			}
		}
		aV = t;
	}
	if (hasWin) { if (!capKnown) rowCaps(); if (k > aCap) return 0; }
	return 1;
}
static inline int okC(int i) {
	while (cV > i) {
		int t = cV - 1;
		if (cStop) return 0;
		LIM_ADD(1); rSteps++;
		if (hasWin && slR[t] < rL) { cStop = 1; return 0; }
		if (hasPrec) {
			int v = perm[t], f = fsPos[v], e;
			if (f < rQ) {
				if (f > rP) { cStop = 1; return 0; }
				for (e = sStart[v]; e < sStart[v + 1]; e++) { int z = pos[sAdj[e]]; if (z > rP && z < rQ) { cStop = 1; return 0; } }
			}
		}
		cV = t;
	}
	if (hasWin) { if (!capKnown) rowCaps(); if (i < cCap) return 0; }
	return 1;
}
static int bP, bQ, bLo, bHi, bA, bB, wA, wB;
static int bMaxS[SZ + 2], bMinP[SZ + 2], bMinR[SZ + 2], bMinL[SZ + 2];
static int limB(int p, int q) {
	int jLo = q, jHi = p - 1, e;
	bP = p; bQ = q;
	if (hasWin) { if (p - slR[q] > jLo) jLo = p - slR[q]; if (q - 1 + slL[p] < jHi) jHi = q - 1 + slL[p]; }
	if (hasPrec) {
		int y = perm[q], x = perm[p];
		if (fsPos[y] <= p) { int l = 0; for (e = sStart[y]; e < sStart[y + 1]; e++) { int z = pos[sAdj[e]]; if (z <= p && z > l) l = z; } if (l > jLo) jLo = l; }
		if (lpPos[x] >= q) { int f = N + 1; for (e = pStart[x]; e < pStart[x + 1]; e++) { int z = pos[pAdj[e]]; if (z >= q && z < f) f = z; } if (f - 1 < jHi) jHi = f - 1; }
	}
	if (jLo > jHi) return 0;
	bLo = jLo; bHi = jHi; bA = q - 1; bB = p + 1; wA = q - 1; wB = p + 1;
	bMaxS[q - 1] = 0; bMinP[p + 1] = 1 << 30; bMinR[q - 1] = 1 << 30; bMinL[p + 1] = 1 << 30;
	return 1;
}
static inline int okB(int j) {
	int e;
	if (j < bLo || j > bHi) return 0;
	if (hasPrec) {
		if (bA < j && bB > j + 1) {
			if (bMaxS[bA] > j || bMinP[bB] <= j) return 0;
			if (j - bA <= bB - j - 1) {
				while (bA < j) {
					int t = ++bA, z = bMaxS[t - 1], u = perm[t];
					if (fsPos[u] <= bP) for (e = sStart[u]; e < sStart[u + 1]; e++) { int w = pos[sAdj[e]]; if (w <= bP && w > z) z = w; }
					bMaxS[t] = z;
					LIM_ADD(1);
					if (z > j) return 0;
				}
			} else {
				while (bB > j + 1) {
					int t = --bB, m = bMinP[t + 1], v = perm[t];
					if (lpPos[v] >= bQ) for (e = pStart[v]; e < pStart[v + 1]; e++) { int w = pos[pAdj[e]]; if (w >= bQ && w < m) m = w; }
					bMinP[t] = m;
					LIM_ADD(1);
					if (m <= j) return 0;
				}
			}
		}
		if (bA >= j) { if (bMaxS[j] > j) return 0; }
		else if (bMinP[j + 1] <= j) return 0;
	}
	if (hasWin) {
		if (bP - bQ >= winLong) return minOver(slR, bkR, bQ, j) >= bP - j && minOver(slL, bkL, j + 1, bP) >= j - bQ + 1;
		if (bMinR[wA < j ? wA : j] < bP - j || bMinL[wB > j + 1 ? wB : j + 1] < j - bQ + 1) return 0;
		while (wA < j) { int t = ++wA, m = bMinR[t - 1]; if (slR[t] < m) m = slR[t]; bMinR[t] = m; LIM_ADD(1); if (m < bP - j) return 0; }
		while (wB > j + 1) { int t = --wB, m = bMinL[t + 1]; if (slL[t] < m) m = slL[t]; bMinL[t] = m; LIM_ADD(1); if (m < j - bQ + 1) return 0; }
	}
	return 1;
}
#define MAXC 48
static int cI[MAXC], cJ[MAXC], cK[MAXC];
static double cD[MAXC], cC[MAXC], cWt[MAXC];
static float cE1[MAXC], cE2[MAXC], cE3[MAXC];
static int stampA[SZ + 2], stampB[SZ + 2], stampCur;
#define PUT_S(aa, bb) { int a_ = (aa), b_ = (bb), u_ = perm[a_], v_ = perm[b_], dist = b_ - a_; \
	if ((!hasWin || (slR[a_] >= dist && slL[b_] >= dist)) && (!hasPrec || (fsPos[u_] > b_ && lpPos[v_] < a_))) { \
		double dC = (dPI[u_] - dPI[v_]) * (prefO[b_ - 1] - prefO[a_]) + (dOO[v_] - dOO[u_]) * (prefP[b_ - 1] - prefP[a_]) + dOO[v_] * dPI[u_] - dOO[u_] * dPI[v_]; \
		cI[n] = a_; cJ[n] = -1; cK[n] = b_; cC[n] = dC; \
			cD[n] = (double)LW[perm[a_ - 1] * SZ + v_] + (double)LW[v_ * SZ + perm[a_ + 1]] + (double)LW[perm[b_ - 1] * SZ + u_] + (double)LW[u_ * SZ + perm[b_ + 1]] \
					- (double)ewf[a_ - 1] - (double)ewf[a_] - (double)ewf[b_ - 1] - (double)ewf[b_] - dC * invBe; n++; } }
static int nGS[SZ + 1], nGP[SZ + 1];
static int inG = 4, inL = 2;
static int badW = 24;
#define LSKIP(t, ng) (!swaps && ((t) < (ng) ? (t) >= inG : (t) - (ng) >= inL))
static int rowEnum(int x, int y, double wxy, int swaps) {
	int p = pos[x], q = pos[y], n = 0, t;
	double base;
	if (q == p + 1) return 0;
	stampCur++;
	if (q > p + 1) {
		int b = perm[p + 1], c = perm[q - 1], nb = nCandP[b], nc = nCandS[c];
		double OM = prefO[q - 1] - prefO[p], PM = prefP[q - 1] - prefP[p], oq = prefO[q - 1], pq = prefP[q - 1], op = prefO[p], pp = prefP[p];
		const float *inB = LWT + b * SZ, *outC = LW + c * SZ, *wb = candPW[b], *wc = candSW[c];
		const int *lb = candP[b], *lc = candS[c];
		if (hasCons) {
			rP = p; rQ = q; rL = q - 1 - p; rSteps = 0;
			rOut = limG * (double)rL * (double)rL > limC || (++rCnt & 31) == 0;
			if (rOut) { aV = q - 1; cV = p + 1; aStop = 0; cStop = 0; capKnown = 0; }
			else {
				int kHi = N, iLo = 1;
				if (!limM(p, q, &kHi, &iLo)) { nb = 0; nc = 0; kHi = q - 1; iLo = p + 1; }
				aV = kHi; cV = iLo; aStop = 1; cStop = 1; capKnown = 1; aCap = N + 1; cCap = 0;
			}
		}
		base = wxy - (double)ewf[p] - (double)ewf[q - 1];
#define PUT_A(kk, win, wout) { int k_ = (kk); if (stampA[k_] != stampCur && (!hasCons || okA(k_))) { double dC = (prefO[k_] - oq) * PM - OM * (prefP[k_] - pq); stampA[k_] = stampCur; \
			{ float e2 = (win), e3 = (wout); cI[n] = p + 1; cJ[n] = q - 1; cK[n] = k_; cC[n] = dC; cE1[n] = (float)wxy; cE2[n] = e2; cE3[n] = e3; \
				cD[n] = base + (double)e2 + (double)e3 - (double)ewf[k_] - dC * invBe; n++; } } }
#define PUT_C(ii, win, wout) { int i_ = (ii); if (stampB[i_] != stampCur && (!hasCons || okC(i_))) { double dC = OM * (pp - prefP[i_ - 1]) - (op - prefO[i_ - 1]) * PM; stampB[i_] = stampCur; \
			{ float e1 = (win), e2 = (wout); cI[n] = i_; cJ[n] = p; cK[n] = q - 1; cC[n] = dC; cE1[n] = e1; cE2[n] = e2; cE3[n] = (float)wxy; \
				cD[n] = base + (double)e1 + (double)e2 - (double)ewf[i_ - 1] - dC * invBe; n++; } } }
		for (t = 0; t < 3 && q + t <= N; t++) PUT_A(q + t, inB[perm[q + t]], outC[perm[q + t + 1]])
		for (t = 0; t < 3 && p - t >= 1; t++) PUT_C(p - t, inB[perm[p - t - 1]], outC[perm[p - t]])
		if (hasCons && aStop && cStop && aV < q && cV > p) { nb = 0; nc = 0; }
		else if (badW > 0) {
			int k, kb = -1, lim = q + badW;
			float mv = 1e30f;
			if (lim > N) lim = N;
			for (k = q + 3; k <= lim; k++) if (ewf[k] < mv) { mv = ewf[k]; kb = k; }
			if (kb >= 0) PUT_A(kb, inB[perm[kb]], outC[perm[kb + 1]])
			kb = -1; mv = 1e30f; lim = p - badW;
			if (lim < 1) lim = 1;
			for (k = p - 3; k >= lim; k--) if (ewf[k - 1] < mv) { mv = ewf[k - 1]; kb = k; }
			if (kb >= 0) PUT_C(kb, inB[perm[kb - 1]], outC[perm[kb]])
		}
		for (t = 0; t < nb; t++) {
			if (LSKIP(t, nGP[b])) continue;
			int pe = pos[lb[t]];
			if (pe >= q) PUT_A(pe, wb[t], outC[perm[pe + 1]])
			else if (pe < p) PUT_C(pe + 1, wb[t], outC[perm[pe + 1]])
		}
		for (t = 0; t < nc; t++) {
			if (LSKIP(t, nGS[c])) continue;
			int pg = pos[lc[t]];
			if (pg > q) PUT_A(pg - 1, inB[perm[pg - 1]], wc[t])
			else if (pg <= p) PUT_C(pg, inB[perm[pg - 1]], wc[t])
		}
		if (swaps && q >= p + 3) { PUT_S(p + 1, q) PUT_S(p, q - 1) }
		if (hasCons && rOut) limC += ((double)rSteps * (double)rL - limC) * (1.0 / 64.0);
	} else {
		int a = perm[q - 1], f = perm[p + 1], na = nCandS[a], nf = nCandP[f];
		const float *outA = LW + a * SZ, *inF = LWT + f * SZ, *wa = candSW[a], *wf = candPW[f];
		const int *la = candS[a], *lf = candP[f];
		double oq = prefO[q - 1], pq = prefP[q - 1], op = prefO[p], pp = prefP[p];
		if (hasCons && !limB(p, q)) { na = 0; nf = 0; bLo = 1; bHi = 0; }
		base = wxy - (double)ewf[q - 1] - (double)ewf[p];
#define PUT_B(jj, wout, win) { int j_ = (jj); if (stampA[j_] != stampCur && (!hasCons || okB(j_))) { double dC = (op - prefO[j_]) * (prefP[j_] - pq) - (prefO[j_] - oq) * (pp - prefP[j_]); stampA[j_] = stampCur; \
			{ float e1 = (wout), e3 = (win); cI[n] = q; cJ[n] = j_; cK[n] = p; cC[n] = dC; cE1[n] = e1; cE2[n] = (float)wxy; cE3[n] = e3; \
				cD[n] = base + (double)e1 + (double)e3 - (double)ewf[j_] - dC * invBe; n++; } } }
		for (t = 0; t < 3; t++) {
			if (q + t <= p - 1) PUT_B(q + t, outA[perm[q + t + 1]], inF[perm[q + t]])
			if (p - 1 - t >= q) PUT_B(p - 1 - t, outA[perm[p - t]], inF[perm[p - 1 - t]])
		}
		if (badW > 0 && p - q > 7) {
			int j, jb = -1, lim = q + badW;
			float mv = 1e30f;
			if (lim > p - 4) lim = p - 4;
			for (j = q + 3; j <= lim; j++) if (ewf[j] < mv) { mv = ewf[j]; jb = j; }
			if (jb >= 0) PUT_B(jb, outA[perm[jb + 1]], inF[perm[jb]])
			jb = -1; mv = 1e30f; lim = p - 1 - badW;
			if (lim < q + 3) lim = q + 3;
			for (j = p - 4; j >= lim; j--) if (ewf[j] < mv) { mv = ewf[j]; jb = j; }
			if (jb >= 0) PUT_B(jb, outA[perm[jb + 1]], inF[perm[jb]])
		}
		for (t = 0; t < na; t++) { int j = pos[la[t]] - 1; if (LSKIP(t, nGS[a])) continue; if (j >= q && j <= p - 1) PUT_B(j, wa[t], inF[perm[j]]) }
		for (t = 0; t < nf; t++) { int j = pos[lf[t]]; if (LSKIP(t, nGP[f])) continue; if (j >= q && j <= p - 1) PUT_B(j, outA[perm[j + 1]], wf[t]) }
		if (swaps && p < N) PUT_S(q, p + 1)
		if (swaps && q > 1) PUT_S(q - 1, p)
	}
	return n;
}
static double hu[SZ + 2], hv[SZ + 2], du[SZ + 2], dv[SZ + 2], lamD;
static int haveDual = 0, useDual = 1;
static float penF[SZ * SZ];
static double kapP = 1.0, muD = 1.0;
static int usePen = 1, pCon = 1, preAP = 1;
static double gEst = 0.93;
static int cmpSmith(const void *a, const void *b);
static void buildPen(void) {
	static int o[SZ];
	double *I = (double *)malloc(sizeof(double) * (size_t)N * (size_t)N);
	int a, b, c;
	if (!I) { usePen = 0; return; }
	for (a = 0; a < N; a++) o[a] = a;
	qsort(o, (size_t)N, sizeof(int), cmpSmith);
	for (a = 0; a < N; a++) for (c = 0; c < N; c++) {
		int u = o[a], z = o[c];
		double d = (double)OO[u] * (double)PI[z] - (double)OO[z] * (double)PI[u];
		if (d < 0) d = -d;
		if (pCon && c != a) {
			int zFirst = getBit(ancs[u], z) || hi[z] < lo[u], zLast = getBit(reach[u], z) || lo[z] > hi[u];
			if (c > a ? zFirst : zLast) d = 0; else if (c > a ? zLast : zFirst) d = 1e30;
		}
		I[(size_t)a * (size_t)N + (size_t)c] = d;
	}
	for (a = 0; a < N; a++) {
		const double *Ia = I + (size_t)a * (size_t)N;
		penF[o[a] * SZ + o[a]] = 0;
		for (b = a + 1; b < N; b++) {
			const double *Ib = I + (size_t)b * (size_t)N;
			double sum = 0;
			for (c = a + 1; c < b; c++) sum += Ia[c] < Ib[c] ? Ia[c] : Ib[c];
			if (sum > 1e30) sum = 1e30;
			penF[o[a] * SZ + o[b]] = (float)(sum * invB);
			penF[o[b] * SZ + o[a]] = (float)((sum + Ia[b]) * invB);
		}
	}
	free(I);
}
static int locW = 0;
static void insertCand(int *lst, float *val, int *cnt, int cap, int y, float v) {
	int t;
	if (*cnt == cap && v <= val[cap - 1]) return;
	t = *cnt < cap ? *cnt : cap - 1;
	while (t > 0 && val[t - 1] < v) { val[t] = val[t - 1]; lst[t] = lst[t - 1]; t--; }
	val[t] = v; lst[t] = y;
	if (*cnt < cap) (*cnt)++;
}
static double sdu[SZ + 2], sdv[SZ + 2];
static int rcG = -1;
static void buildCandidates(int global) {
	int x, y, q;
	for (x = 0; x < N; x++) {
		int cnt, p = pos[x], qa, qb;
		if (global && haveDual && useDual) {
			cnt = 0;
			for (y = 0; y < N; y++) if (getBit(canF[x], y)) { u32 w = W[x * SZ + y];
				insertCand(candS[x], candSW[x], &cnt, kG, y, (float)((double)(w >> 12) * lamD - 2e-6 * (double)(w & 4095) - muD * (double)penF[x * SZ + y] + du[x + 1] + dv[y + 1])); }
			nGS[x] = cnt;
			cnt = 0;
			for (y = 0; y < N; y++) if (getBit(canF[y], x)) { u32 w = W[y * SZ + x];
				insertCand(candP[x], candPW[x], &cnt, kG, y, (float)((double)(w >> 12) * lamD - 2e-6 * (double)(w & 4095) - muD * (double)penF[y * SZ + x] + du[y + 1] + dv[x + 1])); }
			nGP[x] = cnt;
		} else if (global) {
			cnt = 0;
			for (y = 0; y < N; y++) if (getBit(canF[x], y)) insertCand(candS[x], candSW[x], &cnt, kG, y, LW[x * SZ + y]);
			nGS[x] = cnt;
			cnt = 0;
			for (y = 0; y < N; y++) if (getBit(canF[y], x)) insertCand(candP[x], candPW[x], &cnt, kG, y, LWT[x * SZ + y]);
			nGP[x] = cnt;
		}
		nCandS[x] = nGS[x]; nCandP[x] = nGP[x];
		if (locW <= 0 || kL <= 0) continue;
		qa = p - locW < 1 ? 1 : p - locW; qb = p + locW > N ? N : p + locW;
		cnt = 0;
		for (q = qa; q <= qb; q++) if (q != p) {
			float v;
			int t, dup = 0;
			y = perm[q]; v = LW[x * SZ + y];
			if ((cnt == kL && v <= candSW[x][nGS[x] + kL - 1]) || !getBit(canF[x], y)) continue;
			for (t = 0; t < nGS[x]; t++) if (candS[x][t] == y) { dup = 1; break; }
			if (!dup) insertCand(candS[x] + nGS[x], candSW[x] + nGS[x], &cnt, kL, y, v);
		}
		nCandS[x] += cnt;
		cnt = 0;
		for (q = qa; q <= qb; q++) if (q != p) {
			float v;
			int t, dup = 0;
			y = perm[q]; v = LWT[x * SZ + y];
			if ((cnt == kL && v <= candPW[x][nGP[x] + kL - 1]) || !getBit(canF[y], x)) continue;
			for (t = 0; t < nGP[x]; t++) if (candP[x][t] == y) { dup = 1; break; }
			if (!dup) insertCand(candP[x] + nGP[x], candPW[x] + nGP[x], &cnt, kL, y, v);
		}
		nCandP[x] += cnt;
	}
}
typedef struct { int i, j, k, q; double d, c, of; float e1, e2, e3; } ChCand;
static int chDepth = 12;
static int chFirst = 1;
static double bestOutW[SZ + 1], bestInW[SZ + 1], wMaxAll;
static double rcThr = 0.085;
static void bestEdges(void) {
	int x, t;
	for (x = 0; x < N; x++) {
		for (t = 0; t < nCandS[x]; t++) candSW[x][t] = LW[x * SZ + candS[x][t]];
		for (t = 0; t < nCandP[x]; t++) candPW[x][t] = LW[candP[x][t] * SZ + x];
		bestOutW[x] = -1e300; bestInW[x] = -1e300;
		for (t = 0; t < nGS[x]; t++) if ((double)candSW[x][t] > bestOutW[x]) bestOutW[x] = (double)candSW[x][t];
		for (t = 0; t < nGP[x]; t++) if ((double)candPW[x][t] > bestInW[x]) bestInW[x] = (double)candPW[x][t];
	}
	bestOutW[N] = 0; bestInW[N] = 0;
	if (haveDual) { double r = 1.0 / (((double)(Qsum + gRef) + 1e-9) * lamD); for (x = 0; x <= N; x++) { sdu[x] = du[x + 1] * r; sdv[x] = dv[x + 1] * r; } }
	wMaxAll = -1e300;
	for (x = 0; x < N; x++) if (bestOutW[x] > wMaxAll) wMaxAll = bestOutW[x];
}
static void applyLight(int i, int j, int k, double dC, float e1, float e2, float e3) {
	int lenL = j - i + 1, lenR = k - j;
	{
		int a = perm[i - 1], b = perm[i], c = perm[j], d = perm[j + 1], e = perm[k], f = perm[k + 1];
		u32 wo = W[a * SZ + b] + W[c * SZ + d] + W[e * SZ + f], wn = W[a * SZ + d] + W[e * SZ + b] + W[c * SZ + f];
		curG += (ll)(wn >> 12) - (ll)(wo >> 12); curE += (ll)(wn & 4095) - (ll)(wo & 4095); curCost += (ll)dC;
	}
	if (lenL > 1) memcpy(tmpF, ewf + i, sizeof(float) * (size_t)(lenL - 1));
	if (lenR > 1) memmove(ewf + i, ewf + j + 1, sizeof(float) * (size_t)(lenR - 1));
	if (lenL > 1) memcpy(ewf + i + lenR, tmpF, sizeof(float) * (size_t)(lenL - 1));
	ewf[i - 1] = e1; ewf[i + lenR - 1] = e2; ewf[k] = e3;
	applyExchange(i, j, k);
	slack -= dC;
}
static void chCommit(void) {
	refreshF();
	noteBest();
}
static double gCum, gBestTot, gOfThr;
static int gHave, gCap, gNTop, gNoI, gNoJ, gNoK;
static ChCand gBc, gTop;
static void chTake(int i, int j, int k, double dC, double tot, float e1, float e2, float e3) {
	if (i == gNoI && k == gNoK && j == gNoJ) return;
	if (tot > gBestTot && dC <= slack && (gNoK < 0 || tot > 1e-10 || tot < -1e-10)) {
		gBestTot = tot; gHave = 1;
		gBc.i = i; gBc.j = j; gBc.k = k; gBc.d = tot - gCum; gBc.c = dC; gBc.e1 = e1; gBc.e2 = e2; gBc.e3 = e3;
		return;
	}
	if (gCap) {
		int q2 = -1, cc = N, ff = N;
		double w = 1e300, of;
		if (rcG > 0 && haveDual) {
			double r1 = (double)e1 + sdu[perm[i - 1]] + sdv[perm[j + 1]], r2 = (double)e2 + sdu[perm[k]] + sdv[perm[i]], r3 = (double)e3 + sdu[perm[j]] + sdv[perm[k + 1]];
			if (i > 1) { w = r1; q2 = i - 1; }
			if (r2 < w) { w = r2; q2 = i + (k - j) - 1; }
			if (k < N && r3 < w) { w = r3; q2 = k; }
			of = tot - w;
		} else {
		if (i > 1) { w = (double)e1; q2 = i - 1; cc = perm[i - 1]; ff = perm[j + 1]; }
		if ((double)e2 < w) { w = (double)e2; q2 = i + (k - j) - 1; cc = perm[k]; ff = perm[i]; }
		if (k < N && (double)e3 < w) { w = (double)e3; q2 = k; cc = perm[j]; ff = perm[k + 1]; }
		of = tot - w + (bestOutW[cc] > bestInW[ff] ? bestOutW[cc] : bestInW[ff]);
		}
		if (of <= gOfThr) return;
		gTop.i = i; gTop.j = j; gTop.k = k; gTop.q = q2; gTop.d = tot - gCum; gTop.c = dC; gTop.of = of;
		gTop.e1 = e1; gTop.e2 = e2; gTop.e3 = e3;
		gNTop = 1; gOfThr = of;
	}
}
static void chRow(int x, int y, double wxy) {
	int n = rowEnum(x, y, wxy, 0), t;
	for (t = 0; t < n; t++) chTake(cI[t], cJ[t], cK[t], cC[t], gCum + cD[t], cE1[t], cE2[t], cE3[t]);
}
static int chainRepair(int q, double cum, int depth, double thr, int ni, int nj, int nk);
static int chFinish(double cum, int depth, double thr) {
	if (gHave) {
		applyLight(gBc.i, gBc.j, gBc.k, gBc.c, gBc.e1, gBc.e2, gBc.e3);
		return 1;
	}
	if (gNTop) {
		ChCand z = gTop;
		int lenR = z.k - z.j;
		float o1 = ewf[z.i - 1], o2 = ewf[z.j], o3 = ewf[z.k];
		applyLight(z.i, z.j, z.k, z.c, z.e1, z.e2, z.e3);
		if (chainRepair(z.q, cum + z.d, depth + 1, thr, z.i, z.i + lenR - 1, z.k)) return 1;
		applyLight(z.i, z.i + lenR - 1, z.k, -z.c, o1, o2, o3);
	}
	return 0;
}
static int chainRepair(int q, double cum, int depth, double thr, int ni, int nj, int nk) {
	int c = perm[q], f = perm[q + 1], t, rg = rcG > 0 && haveDual;
	double g0 = cum - (double)ewf[q] - thr;
	gCum = cum; gBestTot = thr; gHave = 0; gNTop = 0; gOfThr = thr;
	gNoI = ni; gNoJ = nj; gNoK = nk;
	gCap = depth < chDepth - 1;
	for (t = 0; t < nCandS[c]; t++) {
		int y = candS[c][t];
		double w1 = (double)candSW[c][t];
		if (y == f || g0 + w1 + (rg ? sdv[y] - sdv[f] : 0.0) <= 0) continue;
		chRow(c, y, w1);
		if (chFirst && gHave) return chFinish(cum, depth, thr);
	}
	for (t = 0; t < nCandP[f]; t++) {
		int x = candP[f][t];
		double w1 = (double)candPW[f][t];
		if (x == c || g0 + w1 + (rg ? sdu[x] - sdu[c] : 0.0) <= 0) continue;
		chRow(x, f, w1);
		if (chFirst && gHave) break;
	}
	return chFinish(cum, depth, thr);
}
static int rowStep(int x, int y, double wxy, double thr) {
	int n, t, r;
	double best = -1e300;
	n = rowEnum(x, y, wxy, 1);
	if (n == 0) return 0;
	for (t = 0; t < n; t++) if (cC[t] <= slack && cD[t] > best) best = cD[t];
	if (best > -30.0 * curT) {
		double invT = 1.0 / curT, ref = best > 0 ? best : 0, lim = ref - 30.0 * curT, stayW = exp(-ref * invT), sum = stayW, rr;
		for (t = 0; t < n; t++) {
			if (cD[t] > lim && cC[t] <= slack) { cWt[t] = exp((cD[t] - ref) * invT); sum += cWt[t]; } else cWt[t] = 0;
		}
		rr = (double)(rng() >> 11) * (1.0 / 9007199254740992.0) * sum - stayW;
		if (rr >= 0) {
			for (t = 0; t < n; t++) { if (cWt[t] > 0) { rr -= cWt[t]; if (rr < 0) break; } }
			if (t >= n) for (t = n - 1; t >= 0 && cWt[t] <= 0; t--) { }
			if (t >= 0) {
				if (cJ[t] < 0) doSwap(cI[t], cK[t], cC[t]); else doExchange(cI[t], cJ[t], cK[t], cC[t]);
				return 1;
			}
		}
	}
	if (best < -1e299) return 0;
	gCum = 0; gBestTot = 1e300; gHave = 0; gNTop = 0; gOfThr = thr;
	gNoI = -1; gNoJ = -1; gNoK = -1;
	gCap = 1;
	for (t = 0; t < n; t++) if (cJ[t] >= 0) chTake(cI[t], cJ[t], cK[t], cC[t], cD[t], cE1[t], cE2[t], cE3[t]);
	r = chFinish(0.0, 0, thr);
	if (r) chCommit();
	return r;
}
static int pRow = 180, pBlk = 225, pSwp = 248;
static double cT0 = 0.5, cT1 = 0.008;
static double cT1m = 0.03;
static int minCalls = 4000;
static double cTB0 = 0.05;
static double fracP = 0.12;
static double gateB = 0.02;
static int minNB = 40;
static double cLocW = 0.1;
static double candStep = 0.025;
static int cmBlock = 128, cmSwap = 224;
static double cmT0 = 1.0, cmT1 = 0.0003, cmSlice = 0.2, cmGrow = 2.0;
static unsigned short distTab[1024];
static const unsigned char sizeTab[16] = {1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 4, 5};
#define NBIN 40
static int aN[NBIN], aA[NBIN], aBin;
static double aStart = 0.3, aEnd = 0.01;
static double t0Min = 0.1, t1Max = 0.08;
static double qFr = 0.04, qRat = 0.2;
static double fitC[NBIN], fitV[NBIN];
static int fitN;
static void fitAcc(void) {
	static double bw[NBIN], bs[NBIN], bc[NBIN];
	int k, n = 0;
	for (k = 0; k < NBIN; k++) {
		double w = (double)aN[k] + 1e-9;
		bw[n] = w; bs[n] = (double)aA[k]; bc[n] = w * ((double)k + 0.5); n++;
		while (n >= 2 && bs[n - 2] * bw[n - 1] < bs[n - 1] * bw[n - 2]) {
			bw[n - 2] += bw[n - 1]; bs[n - 2] += bs[n - 1]; bc[n - 2] += bc[n - 1]; n--;
		}
	}
	for (k = 0; k < n; k++) { double v = bs[k] / bw[k]; fitC[k] = bc[k] / bw[k] / NBIN; fitV[k] = log(v > 1e-7 ? v : 1e-7); }
	fitN = n;
}
static double progAt(double a) {
	double la = log(a);
	int k;
	if (fitN == 0 || fitV[0] <= la) return 0.0;
	for (k = 1; k < fitN; k++) if (fitV[k] <= la) return fitC[k - 1] + (fitC[k] - fitC[k - 1]) * (fitV[k - 1] - la) / (fitV[k - 1] - fitV[k]);
	return 1.0;
}
static void anneal(double tStart, double tEnd, double T0, double T1) {
	double logRatio = log(T1 / T0), nextCand = 0.0, nextGlob = 0.0;
	ull it = 0;
	int maxLen = N / 2 < 40 ? N / 2 : 40;
	int tRow = costMode ? 0 : pRow, tBlk = costMode ? cmBlock : pBlk, tSwp = costMode ? cmSwap : pSwp;
	curT = T0;
	if (N < 2) return;
	memset(aN, 0, sizeof(aN)); memset(aA, 0, sizeof(aA)); aBin = 0;
	for (;;) {
		ull r1, r2;
		u32 a1, a2, b1, b2;
		int type;
		if ((it & 255) == 0) {
			double now = elapsed(), pr;
			if (now >= tEnd) break;
			pr = (now - tStart) / (tEnd - tStart);
			curT = T0 * exp(logRatio * pr);
			aBin = (int)(pr * NBIN);
			if (aBin >= NBIN) aBin = NBIN - 1;
			if (aBin < 0) aBin = 0;
			if (costMode && curCost <= Bud) break;
			if (!costMode && muRate > 0 && nUp >= 48) {
				if (2 * nBlk > nUp) { gMu *= 1.0 + muRate; if (gMu > muMax) gMu = muMax; }
				else if (4 * nBlk < nUp && gMu > 1.0) { gMu /= 1.0 + muRate; if (gMu < 1.0) gMu = 1.0; }
				nUp = 0; nBlk = 0;
				invBe = invB * gMu;
			}
			if (!costMode) {
				int fresh = 0;
				if (lwStale()) { fillLW(); fresh = 1; }
				if (pr >= nextCand) {
					int g = pr >= nextGlob;
					buildCandidates(g);
					if (g) { nextGlob += haveDual && useDual ? 9.0 : 0.2; fresh = 1; }
					nextCand += locW > 0 ? candStep : 0.2;
				}
				if (fresh) bestEdges();
			}
		}
		it++;
		r1 = rng(); r2 = rng();
		a1 = (u32)r1; a2 = (u32)(r1 >> 32); b1 = (u32)r2; b2 = (u32)(r2 >> 32);
		type = (int)(a1 & 255); a1 >>= 8;
		if (type < tRow) {
			int x, y, t;
			double w;
			if (a1 & 1) {
				x = rnd32(a2, N);
				if (!nCandS[x]) continue;
				t = rnd32(b1, nCandS[x]); y = candS[x][t]; w = (double)candSW[x][t];
			} else {
				y = rnd32(a2, N);
				if (!nCandP[y]) continue;
				t = rnd32(b1, nCandP[y]); x = candP[y][t]; w = (double)candPW[y][t];
			}
			if (pos[y] != pos[x] + 1) { aN[aBin]++; aA[aBin] += rowStep(x, y, w, curT * logTab[b2 >> 20]); }
		} else if (type < tBlk) {
			int s = sizeTab[a1 & 15], a, e, q;
			a1 >>= 4;
			if (s >= N) s = 1;
			a = 1 + rnd32(a2, N - s + 1); e = a + s - 1;
			{ int d = distTab[b1 >> 22]; q = (a1 & 8) ? e + d : a - d; }
			if (q > e) { if (q <= N) tryExchange(a, e, q); }
			else if (q < a) { if (q >= 1) tryExchange(q, a - 1, e); }
		} else if (type < tSwp) {
			int a = 1 + rnd32(a2, N), d, b;
			d = distTab[b1 >> 22];
			b = (a1 & 16) ? a + d : a - d;
			if (b >= 1 && b <= N) trySwap(a, b);
		} else {
			int lenL = 1 + rnd32(a2, maxLen), lenR = 1 + rnd32(b1, maxLen), i = 1 + rnd32(b2, N), j = i + lenL - 1, k = j + lenR;
			if (k <= N) tryExchange(i, j, k);
		}
	}
}
static double calibrate(void) {
	double sum = 0;
	int cnt = 0, tries;
	if (N < 2) return 1e-9;
	for (tries = 0; tries < 20000 && cnt < 2000; tries++) {
		ull r = rng();
		int i = 1 + rnd32((u32)r, N - 1), d = 1 + (int)((r >> 40) & 3), k = i + d;
		double dC, dl;
		if (k > N) continue;
		if (!validExchange(i, i, k)) continue;
		dC = (prefO[k] - prefO[i]) * (prefP[i] - prefP[i - 1]) - (prefO[i] - prefO[i - 1]) * (prefP[k] - prefP[i]);
		dl = (double)LW[perm[i - 1] * SZ + perm[i + 1]] + (double)LW[perm[k] * SZ + perm[i]] + (double)LW[perm[i] * SZ + perm[k + 1]]
			 - (double)ewf[i - 1] - (double)ewf[i] - (double)ewf[k] - dC * invBe;
		sum += fabs(dl);
		cnt++;
	}
	if (cnt == 0 || sum <= 0) return 1e-9;
	return sum / cnt;
}
static void edfOrder(int *ord) {
	static int done[SZ], need[SZ];
	int t, x, e;
	memset(done, 0, sizeof(done));
	for (x = 0; x < N; x++) need[x] = pStart[x + 1] - pStart[x];
	for (t = 1; t <= N; t++) {
		int best = -1;
		for (x = 0; x < N; x++) {
			if (done[x] || need[x] || lo[x] > t) continue;
			if (best < 0 || hi[x] < hi[best] ||
				(hi[x] == hi[best] && (ll)OO[x] * PI[best] < (ll)OO[best] * PI[x])) best = x;
		}
		if (best < 0) for (x = 0; x < N; x++) if (!done[x] && !need[x] && (best < 0 || hi[x] < hi[best])) best = x;
		if (best < 0) for (x = 0; x < N; x++) if (!done[x]) { best = x; break; }
		ord[t] = best; done[best] = 1;
		for (e = sStart[best]; e < sStart[best + 1]; e++) need[sAdj[e]]--;
	}
}
static int byLo[SZ];
static int feasibleRest(const char *placed, int t0) {
	static int heap[SZ + 1];
	int hn = 0, ptr = 0, t;
	for (t = t0; t <= N; t++) {
		int top, last, i;
		while (ptr < N && lo[byLo[ptr]] <= t) {
			int x = byLo[ptr++];
			if (!placed[x]) {
				int v = hi[x];
				i = ++hn;
				while (i > 1 && heap[i >> 1] > v) { heap[i] = heap[i >> 1]; i >>= 1; }
				heap[i] = v;
			}
		}
		if (hn == 0) return 0;
		top = heap[1];
		if (top < t) return 0;
		last = heap[hn--];
		i = 1;
		for (;;) {
			int c = i << 1;
			if (c > hn) break;
			if (c < hn && heap[c + 1] < heap[c]) c++;
			if (heap[c] >= last) break;
			heap[i] = heap[c]; i = c;
		}
		heap[i] = last;
	}
	return 1;
}
static int cmpLo(const void *a, const void *b) {
	int x = *(const int *)a, y = *(const int *)b;
	return lo[x] != lo[y] ? (lo[x] < lo[y] ? -1 : 1) : (x < y ? -1 : (x > y));
}
static int cmpSmith(const void *a, const void *b) {
	int x = *(const int *)a, y = *(const int *)b;
	ll l = (ll)OO[x] * PI[y], r = (ll)OO[y] * PI[x];
	return l != r ? (l < r ? -1 : 1) : (x < y ? -1 : (x > y));
}
static void smithOrder(int *ord) {
	static char placed[SZ];
	static int need[SZ], bySmith[SZ];
	int t, x, e, i;
	memset(placed, 0, sizeof(placed));
	for (x = 0; x < N; x++) { need[x] = pStart[x + 1] - pStart[x]; bySmith[x] = x; }
	qsort(bySmith, (size_t)N, sizeof(int), cmpSmith);
	for (t = 1; t <= N; t++) {
		int chosen = -1, checks = 0;
		for (i = 0; i < N && checks < 12; i++) {
			x = bySmith[i];
			if (placed[x] || need[x] || lo[x] > t || hi[x] < t) continue;
			checks++;
			placed[x] = 1;
			if (feasibleRest(placed, t + 1)) { chosen = x; break; }
			placed[x] = 0;
		}
		if (chosen < 0) {
			for (x = 0; x < N; x++) if (!placed[x] && !need[x] && lo[x] <= t && (chosen < 0 || hi[x] < hi[chosen])) chosen = x;
			if (chosen < 0) for (x = 0; x < N; x++) if (!placed[x] && !need[x] && (chosen < 0 || hi[x] < hi[chosen])) chosen = x;
			if (chosen < 0) for (x = 0; x < N; x++) if (!placed[x]) { chosen = x; break; }
			placed[chosen] = 1;
		}
		ord[t] = chosen;
		for (e = sStart[chosen]; e < sStart[chosen + 1]; e++) need[sAdj[e]]--;
	}
}
static void costDescent(double tLimit) {
	int improved = 1, sweeps = 0;
	while (improved && sweeps < 2000) {
		int x;
		improved = 0; sweeps++;
		for (x = 0; x < N; x++) {
			int a = pos[x], p, e, bestT = a, lim;
			ll cum = 0, best = 0;
			lim = hi[x];
			for (e = sStart[x]; e < sStart[x + 1]; e++) if (pos[sAdj[e]] - 1 < lim) lim = pos[sAdj[e]] - 1;
			for (p = a + 1; p <= lim; p++) {
				int y = perm[p];
				if (slL[p] < 1) break;
				cum += (ll)PI[x] * OO[y] - (ll)OO[x] * PI[y];
				if (cum < best) { best = cum; bestT = p; }
			}
			lim = lo[x];
			for (e = pStart[x]; e < pStart[x + 1]; e++) if (pos[pAdj[e]] + 1 > lim) lim = pos[pAdj[e]] + 1;
			cum = 0;
			for (p = a - 1; p >= lim; p--) {
				int y = perm[p];
				if (slR[p] < 1) break;
				cum += (ll)OO[x] * PI[y] - (ll)PI[x] * OO[y];
				if (cum < best) { best = cum; bestT = p; }
			}
			if (best < 0) {
				if (bestT > a) applyExchange(a, a, bestT); else applyExchange(bestT, a - 1, a);
				curCost += best;
				improved = 1;
			}
		}
		if ((sweeps & 3) == 0 && elapsed() > tLimit) break;
	}
	memcpy(tmpBuf, perm, sizeof(int) * (size_t)(N + 2));
	setState(tmpBuf);
}
#define KW 12
static unsigned char segPc[1 << KW], segLow[1 << KW];
static int segK = KW, segStride = 3;
static int segBest(int s, int k) {
	static ll dp[1 << KW], so[1 << KW];
	static unsigned char par[1 << KW];
	int el[KW], pm[KW], nel[KW], full = (1 << k) - 1, mask, t, e;
	ll cur = 0, acc = 0;
	const ll INF = (ll)4e18;
	for (t = 0; t < k; t++) {
		int x = perm[s + t];
		el[t] = x; pm[t] = 0;
		cur += (ll)PI[x] * acc; acc += OO[x];
	}
	for (t = 0; t < k; t++)
		for (e = pStart[el[t]]; e < pStart[el[t] + 1]; e++) {
			int q = pos[pAdj[e]];
			if (q >= s) pm[t] |= 1 << (q - s);
		}
	dp[0] = 0; so[0] = 0;
	for (mask = 1; mask <= full; mask++) { so[mask] = so[mask & (mask - 1)] + OO[el[segLow[mask]]]; dp[mask] = INF; }
	for (mask = 0; mask < full; mask++) {
		ll base = dp[mask], sm;
		int p, rest;
		if (base >= INF) continue;
		p = s + segPc[mask]; sm = so[mask];
		for (rest = full & ~mask; rest; rest &= rest - 1) {
			int j = segLow[rest], x = el[j], nm;
			ll c;
			if ((pm[j] & ~mask) || lo[x] > p || hi[x] < p) continue;
			c = base + (ll)PI[x] * sm; nm = mask | (1 << j);
			if (c < dp[nm]) { dp[nm] = c; par[nm] = (unsigned char)j; }
		}
	}
	if (dp[full] >= cur) return 0;
	for (mask = full, t = k - 1; t >= 0; t--) { int j = par[mask]; nel[t] = el[j]; mask ^= 1 << j; }
	for (t = 0; t < k; t++) {
		int x = nel[t], p = s + t;
		perm[p] = x; pos[x] = p;
		prefO[p] = prefO[p - 1] + OO[x]; prefP[p] = prefP[p - 1] + PI[x];
		slL[p] = p - lo0[x]; slR[p] = hi0[x] - p;
	}
	curCost += dp[full] - cur;
	return 1;
}
static void segDescent(double tLimit) {
	int k = segK < N ? segK : N, improved = 1, s, rounds = 0;
	if (k < 3) return;
	while (improved && rounds < 200) {
		improved = 0; rounds++;
		for (s = 1; ; s += segStride) {
			if (s > N - k + 1) s = N - k + 1;
			improved |= segBest(s, k);
			if (s == N - k + 1) break;
		}
		if (elapsed() > tLimit) break;
	}
	memcpy(tmpBuf, perm, sizeof(int) * (size_t)(N + 2));
	setState(tmpBuf);
}
static u32 exPred[SZ];
static int exCur[SZ + 2], exBest[SZ + 2], exFound;
static double exBestF;
static void exDfs(int k, int last, ll G, ll E, ll cost, ll tok, u32 used) {
	int j;
	if (k > N) {
		double F = objective(G, E, cost);
		if (!exFound || F > exBestF) { exFound = 1; exBestF = F; memcpy(exBest, exCur, sizeof(exCur)); }
		return;
	}
	for (j = 0; j < N; j++) {
		ll nc; u32 w;
		if ((used >> j) & 1u) continue;
		if (exPred[j] & ~used) continue;
		if (lo[j] > k || hi[j] < k) continue;
		nc = cost + (ll)PI[j] * tok + (ll)PO[j] * OO[j];
		if (nc > Bud) continue;
		w = W[last * SZ + j];
		exCur[k] = j;
		exDfs(k + 1, j, G + (ll)(w >> 12), E + (ll)(w & 4095), nc, tok + OO[j], used | (1u << j));
	}
}
static int dpMinCost(int *ord) {
	int full = 1 << N, mask, j, k, ok = 0;
	ll *dp = (ll *)malloc(sizeof(ll) * (size_t)full);
	int *so = (int *)malloc(sizeof(int) * (size_t)full);
	unsigned char *par = (unsigned char *)malloc((size_t)full), *pc = (unsigned char *)malloc((size_t)full);
	if (dp && so && par && pc) {
		for (mask = 0; mask < full; mask++) dp[mask] = -1;
		dp[0] = 0; so[0] = 0; pc[0] = 0;
		for (mask = 0; mask < full; mask++) {
			ll tok;
			if (mask) {
				int low = 0, rest = mask & (mask - 1);
				while (!((mask >> low) & 1)) low++;
				so[mask] = so[rest] + OO[low]; pc[mask] = (unsigned char)(pc[rest] + 1);
			}
			if (dp[mask] < 0) continue;
			k = pc[mask] + 1; tok = L0 + so[mask];
			for (j = 0; j < N; j++) {
				ll nc; int nm;
				if ((mask >> j) & 1) continue;
				if (exPred[j] & ~(u32)mask) continue;
				if (lo[j] > k || hi[j] < k) continue;
				nc = dp[mask] + (ll)PI[j] * tok; nm = mask | (1 << j);
				if (dp[nm] < 0 || nc < dp[nm]) { dp[nm] = nc; par[nm] = (unsigned char)j; }
			}
		}
		if (dp[full - 1] >= 0) {
			mask = full - 1;
			for (k = N; k >= 1; k--) { j = par[mask]; ord[k] = j; mask ^= 1 << j; }
			ok = 1;
		}
	}
	free(dp); free(so); free(par); free(pc);
	return ok;
}
static double edgeVal(int x, int y) {
	return (double)LW[x * SZ + y];
}
static int hungarian(int n, const double *cost, int *colOfRow) {
	static double u[SZ + 2], v[SZ + 2], minv[SZ + 2];
	static int p[SZ + 2], way[SZ + 2];
	static char used[SZ + 2];
	int i, j;
	for (j = 0; j <= n; j++) { u[j] = 0; v[j] = 0; p[j] = 0; way[j] = 0; }
	for (i = 1; i <= n; i++) {
		int j0 = 0;
		p[0] = i;
		for (j = 0; j <= n; j++) { minv[j] = 1e300; used[j] = 0; }
		do {
			int i0 = p[j0], j1 = 0;
			double delta = 1e300;
			const double *row = cost + (size_t)i0 * (size_t)(n + 1);
			used[j0] = 1;
			for (j = 1; j <= n; j++) if (!used[j]) {
				double cur = row[j] - u[i0] - v[j];
				if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
				if (minv[j] < delta) { delta = minv[j]; j1 = j; }
			}
			for (j = 0; j <= n; j++) {
				if (used[j]) { u[p[j]] += delta; v[j] -= delta; } else minv[j] -= delta;
			}
			j0 = j1;
		} while (p[j0] != 0);
		do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
	}
	for (j = 1; j <= n; j++) colOfRow[p[j]] = j;
	for (j = 1; j <= n; j++) { hu[j] = u[j]; hv[j] = v[j]; }
	return 1;
}
static int assignmentPath(int *path, int pen, double lam) {
	int n = N + 1, i, j, comps, k;
	double *cost = (double *)malloc(sizeof(double) * (size_t)(n + 1) * (size_t)(n + 1));
	static int col[SZ + 2], succ[SZ + 2], cyc[SZ + 2], csize[SZ + 2];
	const double BIG = 1e6;
	if (!cost) return 0;
	for (i = 0; i <= N; i++) for (j = 0; j <= N; j++) {
		double c;
		if (i == N && j == N) c = BIG;
		else if (i == N) c = (lo[j] <= 1 && pStart[j + 1] == pStart[j]) ? 0.0 : BIG;
		else if (j == N) c = (hi[i] >= N && sStart[i + 1] == sStart[i]) ? 0.0 : BIG;
		else c = getBit(canF[i], j) ? -((double)(W[i * SZ + j] >> 12) * lam - 2e-6 * (double)(W[i * SZ + j] & 4095)) + (pen ? (muD * (double)penF[i * SZ + j] < 1e3 ? muD * (double)penF[i * SZ + j] : 1e3) : 0.0) : BIG;
		cost[(size_t)(i + 1) * (size_t)(n + 1) + (size_t)(j + 1)] = c;
	}
	if (!hungarian(n, cost, col)) { free(cost); return 0; }
	if (pen || !usePen) { haveDual = 1; lamD = lam; for (j = 1; j <= n; j++) { du[j] = hu[j]; dv[j] = hv[j]; } }
	if (pen) { free(cost); return 1; }
	for (i = 0; i <= N; i++) succ[i] = col[i + 1] - 1;
	for (;;) {
		int best = -1, bi = -1, bk = -1;
		double bestGain = -1e300;
		for (i = 0; i <= N; i++) cyc[i] = -1;
		comps = 0;
		for (i = 0; i <= N; i++) if (cyc[i] < 0) {
			int c = 0;
			for (j = i; cyc[j] < 0; j = succ[j]) { cyc[j] = comps; c++; }
			csize[comps++] = c;
		}
		if (comps == 1) break;
		for (k = 0; k < comps; k++) if (best < 0 || csize[k] < csize[best]) best = k;
		for (i = 0; i <= N; i++) if (cyc[i] == best) {
			double ci = cost[(size_t)(i + 1) * (size_t)(n + 1) + (size_t)(succ[i] + 1)];
			for (k = 0; k <= N; k++) if (cyc[k] != best) {
				double g = ci + cost[(size_t)(k + 1) * (size_t)(n + 1) + (size_t)(succ[k] + 1)]
						 - cost[(size_t)(i + 1) * (size_t)(n + 1) + (size_t)(succ[k] + 1)]
						 - cost[(size_t)(k + 1) * (size_t)(n + 1) + (size_t)(succ[i] + 1)];
				if (g > bestGain) { bestGain = g; bi = i; bk = k; }
			}
		}
		{ int t = succ[bi]; succ[bi] = succ[bk]; succ[bk] = t; }
	}
	free(cost);
	for (i = succ[N], k = 1; i != N && k <= N; i = succ[i]) path[k++] = i;
	return k == N + 1;
}
static int feasibleRest(const char *placed, int t0);
static void repairOrder(const int *path, int *ord) {
	static char placed[SZ];
	static int need[SZ], nxt[SZ + 1];
	int t, x, e, last = N, checks = 0;
	memset(placed, 0, sizeof(placed));
	for (x = 0; x < N; x++) need[x] = pStart[x + 1] - pStart[x];
	for (t = 1; t < N; t++) nxt[path[t]] = path[t + 1];
	nxt[path[N]] = -1; nxt[N] = path[1];
	for (t = 1; t <= N; t++) {
		int ed = -1, cand = nxt[last], choose;
		double bestV = -1e300;
		for (x = 0; x < N; x++) if (!placed[x] && !need[x] && lo[x] <= t) {
			double v = edgeVal(last, x);
			if (ed < 0 || hi[x] < hi[ed] || (hi[x] == hi[ed] && v > bestV)) { ed = x; bestV = v; }
		}
		if (ed < 0) for (x = 0; x < N; x++) if (!placed[x] && !need[x] && (ed < 0 || hi[x] < hi[ed])) ed = x;
		if (ed < 0) for (x = 0; x < N; x++) if (!placed[x]) { ed = x; break; }
		choose = ed;
		if (cand >= 0 && cand != ed && !placed[cand] && !need[cand] && lo[cand] <= t && hi[cand] >= t) {
			if (hi[cand] == hi[ed]) choose = cand;
			else if (checks < 3 * N) {
				checks++;
				placed[cand] = 1;
				for (e = sStart[cand]; e < sStart[cand + 1]; e++) need[sAdj[e]]--;
				if (feasibleRest(placed, t + 1)) choose = cand;
				placed[cand] = 0;
				for (e = sStart[cand]; e < sStart[cand + 1]; e++) need[sAdj[e]]++;
			}
		}
		ord[t] = choose; placed[choose] = 1; last = choose;
		for (e = sStart[choose]; e < sStart[choose + 1]; e++) need[sAdj[e]]--;
	}
}
static int verify(const int *p) {
	static int ps[SZ], seen[SZ];
	int k, i;
	ll G, E, C;
	memset(seen, 0, sizeof(seen));
	for (k = 1; k <= N; k++) {
		int x = p[k];
		if (x < 0 || x >= N || seen[x]) return 0;
		seen[x] = 1; ps[x] = k;
	}
	for (i = 0; i < N; i++) if (ps[i] < lo0[i] || ps[i] > hi0[i]) return 0;
	for (i = 0; i < M; i++) if (ps[eu[i]] >= ps[ev[i]]) return 0;
	fullEval(p, &G, &E, &C);
	return C <= Bud;
}
static void printOrder(const int *p) {
	static char out[SZ * 8];
	int k, n = 0;
	for (k = 1; k <= N; k++) n += sprintf(out + n, k < N ? "%d " : "%d\n", p[k] + 1);
	fwrite(out, 1, (size_t)n, stdout);
}
int main(void) {
	static int start[SZ + 2], safe[SZ + 2];
	int i, e, haveSafe = 0;
	double tl = TIME_LIMIT, scale, tNow;
	clk0 = clock();
	readInput();
	invB = 1.0 / (double)Bud; invBe = invB * gMu;
	for (i = 0; i < N; i++) { dOO[i] = (double)OO[i]; dPI[i] = (double)PI[i]; }
	preprocess();
	hasPrec = sStart[N] > 0;
	for (i = 0; i < N; i++) if (lo0[i] > 1 || hi0[i] < N) hasWin = 1;
	hasCons = hasPrec | hasWin;
	for (i = 0; i < LOGN; i++) logTab[i] = log(((double)i + 0.5) / (double)LOGN);
	for (i = 0; i < 1024; i++) {
		int d = (int)exp(log((double)(N > 2 ? N - 1 : 1) + 0.999) * ((double)i + 0.5) / 1024.0);
		distTab[i] = (unsigned short)(d < 1 ? 1 : (d > N - 1 && N > 1 ? N - 1 : d));
	}
	locW = cLocW > 0 ? (int)(cLocW * N) + 4 : 0;
	if (N <= 20) {
		for (i = 0; i < N; i++) {
			exPred[i] = 0;
			for (e = pStart[i]; e < pStart[i + 1]; e++) exPred[i] |= 1u << pAdj[e];
		}
	}
	if (N <= 10) {
		exCur[0] = N; exCur[N + 1] = N;
		exDfs(1, N, 0, 0, 0, L0, 0);
		if (exFound && verify(exBest)) { printOrder(exBest); return 0; }
	}
	edfOrder(start);
	start[0] = N; start[N + 1] = N;
	if (N <= 20) {
		static int dpo[SZ + 2];
		if (dpMinCost(dpo)) { dpo[0] = N; dpo[N + 1] = N; memcpy(start, dpo, sizeof(dpo)); }
	}
	for (i = 0; i < N; i++) byLo[i] = i;
	qsort(byLo, (size_t)N, sizeof(int), cmpLo);
	setState(start);
	costDescent(0.4);
	{
		static int alt[SZ + 2];
		ll c1 = curCost;
		memcpy(start, perm, sizeof(int) * (size_t)(N + 2));
		smithOrder(alt);
		alt[0] = N; alt[N + 1] = N;
		setState(alt);
		costDescent(0.6);
		if (curCost >= c1) setState(start);
	}
	if (curCost > Bud) {
		double slice = cmSlice, tc = tl - 0.1;
		for (i = 1; i < (1 << KW); i++) {
			segPc[i] = (unsigned char)(segPc[i >> 1] + (i & 1));
			segLow[i] = (unsigned char)((i & 1) ? 0 : segLow[i >> 1] + 1);
		}
		costMode = 1;
		segDescent(tc);
		if (curCost > Bud) { costDescent(tc); segDescent(tc); }
		refreshF();
		haveBest = 0;
		noteBest();
		while (curCost > Bud && elapsed() < tc) {
			double t0 = elapsed(), t1 = t0 + slice < tc ? t0 + slice : tc;
			scale = calibrate();
			anneal(t0, t1, scale * cmT0, scale * cmT1);
			if (curCost > Bud) {
				setState(bestPerm);
				costDescent(tc);
				segDescent(tc);
				noteBest();
			}
			slice *= cmGrow;
		}
		costMode = 0;
		memcpy(start, perm, sizeof(int) * (size_t)(N + 2));
		setState(start);
	}
	if (curCost <= Bud) { memcpy(safe, perm, sizeof(int) * (size_t)(N + 2)); haveSafe = 1; }
	if (haveSafe) {
		haveBest = 0;
		noteBest();
		scale = calibrate();
		tNow = elapsed();
		if (tl - tNow < 0.5) {
			anneal(tNow, tl, scale * cTB0, scale * cT1);
		} else if (N < minNB) {
			int runs = N <= 30 ? 6 : 2, r;
			for (r = 0; r < runs; r++) {
				double a = tNow + (tl - tNow) * r / runs, b = tNow + (tl - tNow) * (r + 1) / runs;
				if (r > 0) setState(bestPerm);
				anneal(a, b, scale * cT0, scale * cT1);
			}
		} else {
			static int path[SZ + 2], ordB[SZ + 2];
			double fProbe, t0m = scale * cT0, t1m = scale * cT1m;
			int useB = 0;
			double apTime = 0;
			if (useDual && usePen && preAP) {
				double gs = 0, t0 = elapsed();
				int x, y;
				for (x = 0; x < N; x++) { u32 m = 0; for (y = 0; y < N; y++) if (getBit(canF[x], y) && (W[x * SZ + y] >> 12) > m) m = W[x * SZ + y] >> 12; gs += (double)m; }
				buildPen(); muD = kapP * gMu;
				assignmentPath(path, 1, 1.0 / ((double)Qsum + gEst * gs + 1e-9));
				if (rcG < 0) {
					static double bo[SZ], bi[SZ];
					double lam = 1.0 / ((double)Qsum + gEst * gs + 1e-9), vLo = 1e300, vHi = -1e300, so = 0, qo = 0, si = 0, qi = 0, d;
					for (x = 0; x < N; x++) { bo[x] = -1e300; bi[x] = -1e300; }
					for (x = 0; x < N; x++) for (y = 0; y < N; y++) if (x != y) {
						double v = (double)(W[x * SZ + y] >> 12) * lam - 2e-6 * (double)(W[x * SZ + y] & 4095);
						if (v < vLo) vLo = v;
						if (v > vHi) vHi = v;
						if (v > bo[x]) bo[x] = v;
						if (v > bi[y]) bi[y] = v;
					}
					for (x = 0; x < N; x++) { so += bo[x]; qo += bo[x] * bo[x]; si += bi[x]; qi += bi[x] * bi[x]; }
					qo = qo / N - so * so / N / N; qi = qi / N - si * si / N / N;
					d = sqrt(qo > qi ? (qo > 0 ? qo : 0) : (qi > 0 ? qi : 0)) / (vHi - vLo + 1e-300);
					rcG = d > rcThr;
				}
				apTime = elapsed() - t0;
			}
			if (fracP > 0) anneal(tNow, tNow + (tl - tNow) * fracP, scale * cT0, scale * cT1);
			if (fracP > 0) {
				int k, calls = 0;
				for (k = 0; k < NBIN; k++) calls += aN[k];
				if (calls >= minCalls) {
					double lr = log(cT1 / cT0);
					fitAcc();
					t1m = scale * cT0 * exp(lr * progAt(aEnd));
					if (t1m < scale * cT1) t1m = scale * cT1;
					if (t1m > scale * t1Max) t1m = scale * t1Max;
					t0m = scale * cT0 * exp(lr * progAt(aStart));
					if (t0m < scale * t0Min) t0m = scale * t0Min;
					if (t0m < 2.0 * t1m) t0m = 2.0 * t1m;
				}
			}
			fProbe = bestF;
			setState(bestPerm);
			if (useDual && usePen && (!preAP || apTime < 0.03 * tl)) { if (!preAP) buildPen(); muD = kapP * gMu; assignmentPath(path, 1, 1.0 / ((double)(Qsum + gRef) + 1e-9)); }
			if (fracP > 0 && assignmentPath(path, 0, 1.0 / ((double)(Qsum + gRef) + 1e-9))) {
				repairOrder(path, ordB);
				ordB[0] = N; ordB[N + 1] = N;
				setState(ordB);
				if (curCost <= Bud && curF >= fProbe - gateB && verify(perm)) useB = 1;
			}
			if (useB) {
				noteBest();
				anneal(elapsed(), tl, scale * cTB0, scale * cT1);
			} else {
				double ta, tq;
				setState(safe);
				ta = elapsed(); tq = tl - (tl - ta) * qFr;
				anneal(ta, tq, t0m, t1m);
				setState(bestPerm);
				anneal(elapsed(), tl, t1m, t1m * qRat);
			}
		}
	}
	if (haveBest && verify(bestPerm)) printOrder(bestPerm);
	else if (haveSafe) printOrder(safe);
	else printOrder(haveBest ? bestPerm : start);
	return 0;
}
