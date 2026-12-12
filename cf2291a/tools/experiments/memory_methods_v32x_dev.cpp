/* CF 2291A. See tools/solution_dev.cpp. */
/* Notes (development file only)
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
 *       where a whole run of agents that fit together can move) plus the two swaps that create the pair (with
 *       windows also the swaps of two blocks of 2-4 agents that create it), and one of the listed moves - or
 *       none - is drawn with Boltzmann weights.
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
 *       The probe's time window starts when the candidate lists are ready (the assignment used to run inside
 *       it, so on large instances the probe lost its hot part and the band depended on the time available).
 * 5. Candidate lists.  Cost = cost of the cheapest order (ascending O/pin) + the sum of |O_a pin_b - O_b pin_a|
 *    over the pairs that stand against that order.  If y follows x directly, every agent between them in the
 *    cheapest order stands against it with x or with y: pen(x,y), a lower bound on the cost of that pair.
 *    The assignment problem on value - pen (Hungarian algorithm) gives dual values; the lists hold the 8
 *    pairs with the best reduced value per agent, plus the 4 best among the agents standing near.  When the
 *    matrices show row / column effects, the chains also judge pairs by their reduced value.
 *    After the probe, compare the cost of moving each agent into each of 24 position bands.
 *    Propagate incoming and outgoing costs through two candidate edges in each
 *    band. Price x->y with an incoming continuation at x and an outgoing
 *    continuation at y, then recompute the assignment and candidate lists.
 *    Save near-best orders during the main run. In the final polish, two orders that scheduled
 *    the same prefix set may exchange continuations. Dynamic programming accounts for the
 *    connecting arc and exact accumulated tokens. Verify the reconstructed order and its score.
 *    When proposing repairs, sometimes sample three installed arcs and choose the
 *    least attractive one at the assignment prices. Keep more uniform proposals
 *    on instances with strongly correlated forward and reverse gains.
 * 6. Where most job pairs have a fixed order, search a band of the incumbent
 *    order with Balas and Simonetti's dynamic program. Rank each prefix by
 *    the value of its complete reference-order continuation. If time runs out,
 *    reconstruct promising partial paths, append their remaining jobs, and
 *    compare feasible complete orders using the original scoring function.
 * 7. All sums are exact integers (S, R, Q in thousandths, cost in 64 bits); the answer is re-checked against
 *    the original input before printing.
 * 8. Time: the judge counts processor time; under Windows, where clock() is real time, the processor time of
 *    the process is read (GetProcessTimes), and the real time is capped as well.
 * 9. After the original schedule, refine intervals of intact route fragments.
 *    Also compare the incumbent against saved routes. Cut where their arcs differ,
 *    then optimize the order of fragments between their common prefix sets.
 *    Compare feasible complete routes with the exact objective before replacing the incumbent.
 * 10. On constrained instances with strong reciprocal gains, use directed segment
 *     reversals during annealing and widen the candidate lists.
 * 11. Speed (same search, more of it per second): the first successor / last predecessor of an agent are kept as
 *    agent ids, so an exchange updates them from its shorter block only; rows visit only the list entries they
 *    use; the weakest pair of a stretch is found with SSE2 where available; a chain row skips exchanges that can neither close
 *    the chain nor become its best continuation; a row whose limits leave no third cut lists nothing.
 *
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <algorithm>
#ifdef __SSE2__
#include <emmintrin.h>
#endif

typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int u32;

#define CLEAR(array) memset((array),0,sizeof(array))
#define SZ 512              /* row length of the weight table, > N + 1 */
#define MAXM 5008
#define KG 16                /* candidate neighbours kept per agent: best over all agents ... */
#define KL 4                /* ... and best among the agents that currently stand near */
#define KC (KG + KL)
static int reciprocal;  /* strong forward/reverse gain correlation */
static int kG = 8, kL = KL;
#define TIME_LIMIT 4.76     /* seconds of processor time used out of 5 (v32: 60 ms more margin; the last phase ends at TIME_LIMIT + 0.122) */
#define WALL_EXTRA 2.68     /* Wall-time allowance above each CPU deadline, shared by all search phases. */

/* ------------------------------------------------------------------ instance */
static int N, M;
static ll L0, Bud, Qsum;                 /* Qsum, S and R are kept in thousandths (exact integers) */
static int OO[SZ], PI[SZ], PO[SZ];
static u32 W[SZ * SZ];                   /* W[i*SZ+j] = (S_ij*1000) << 12 | (R_ij*1000); index N is a zero sentinel */
static int lo[SZ], hi[SZ];               /* tightened position windows, 1-based */
static int lo0[SZ], hi0[SZ];             /* windows as given */
static int eu[MAXM], ev[MAXM];           /* precedence edges as given */
static int sStart[SZ + 1], sAdj[MAXM], pStart[SZ + 1], pAdj[MAXM];   /* reduced DAG: successors / predecessors */
static ull reach[SZ][8], ancs[SZ][8];    /* descendants / ancestors as bit sets */
static ull canF[SZ][8];                  /* canF[x] bit y: y may stand directly after x */
static int topo[SZ];

/* ------------------------------------------------------------------ small helpers */
static clock_t clk0;
#ifdef LOCAL
static ull gIter = 0, limWork = 0;       /* work done: about one unit per examined exchange, limWork / 4 for the limits */
static int limSh = 2;
static double gVirt = 0;                 /* > 0: virtual clock, iterations per second (deterministic benchmarking) */
#endif
#ifdef _WIN64
/* The judge counts processor time, while clock() on Windows is real time: when the machine is busy the two differ by
   5 - 35 %.  The process times are read directly (two kernel32 functions, declared here under private names). */
typedef struct { unsigned long lo, hi; } WinFt;
extern void *winProc(void) __asm__("GetCurrentProcess");
extern int winTimes(void *, WinFt *, WinFt *, WinFt *, WinFt *) __asm__("GetProcessTimes");
#endif

static double elapsed(void) {
    double w;
#ifdef LOCAL
    if (gVirt > 0) return (double)(gIter + (limWork >> limSh)) / gVirt;
#endif
    w = (double)(clock() - clk0) / CLOCKS_PER_SEC;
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
/* uniform integer in [0, n) from the top 32 bits of r */
static inline int rnd32(u32 r, int n) { return (int)(((ull)r * (ull)(u32)n) >> 32); }

static int popc(ull x) { int c = 0; while (x) { x &= x - 1; c++; } return c; }
static inline int getBit(const ull *b, int i) { return (int)((b[i >> 6] >> (i & 63)) & 1ULL); }
static inline void setBit(ull *b, int i) { b[i >> 6] |= 1ULL << (i & 63); }

/* ------------------------------------------------------------------ input */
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
/* a real "ddd" or "ddd.ddd" -> thousandths, exactly */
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

/* ------------------------------------------------------------------ preprocessing */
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
    for (i = 0; i < N; i++) if (!inTopo[i]) queue[qt++] = i;      /* cannot happen: the graph is acyclic */
    memcpy(topo, queue, sizeof(int) * (size_t)N);

    /* transitive closure */
    for (t = N - 1; t >= 0; t--) {
        int u = topo[t], e;
        for (e = rs[u]; e < rs[u + 1]; e++) {
            int v = ra[e];
            for (w = 0; w < 8; w++) reach[u][w] |= reach[v][w];
            setBit(reach[u], v);
        }
    }
    for (i = 0; i < N; i++) { int v; for (v = 0; v < N; v++) if (getBit(reach[i], v)) setBit(ancs[v], i); }

    /* transitive reduction: u->v is redundant when v is reachable from another successor of u */
    for (i = 0; i < N; i++) {
        ull un[8]; int e;
        CLEAR(un);
        for (e = rs[i]; e < rs[i + 1]; e++) for (w = 0; w < 8; w++) un[w] |= reach[ra[e]][w];
        for (e = rs[i]; e < rs[i + 1]; e++) if (!getBit(un, ra[e])) { ku[m2] = i; kv[m2] = ra[e]; m2++; }
    }
    CLEAR(sStart); CLEAR(pStart);
    for (i = 0; i < m2; i++) { sStart[ku[i] + 1]++; pStart[kv[i] + 1]++; }
    for (i = 0; i < N; i++) { sStart[i + 1] += sStart[i]; pStart[i + 1] += pStart[i]; }
    memcpy(fillp, sStart, sizeof(sStart));
    for (i = 0; i < m2; i++) sAdj[fillp[ku[i]]++] = kv[i];
    memcpy(fillp, pStart, sizeof(pStart));
    for (i = 0; i < m2; i++) pAdj[fillp[kv[i]]++] = ku[i];

    /* windows: every ancestor stands before, every descendant after; then chains */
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

    /* which y may stand directly after x */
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

/* ------------------------------------------------------------------ search state */
static int perm[SZ + 2];                 /* perm[1..N]; perm[0] = perm[N+1] = N (sentinel with zero weights) */
static int pos[SZ + 1];
static double prefO[SZ + 2], prefP[SZ + 2];   /* prefix sums of O and pin over positions (exact integers < 2^53) */
static double dOO[SZ + 1], dPI[SZ + 1];
static int slL[SZ + 2], slR[SZ + 2];     /* how far the element at p may still shift left / right */
static float LW[SZ * SZ], LWT[SZ * SZ];  /* LW[x*SZ+y] = value of the edge x->y in units of F (linearised); LWT = transpose */
static float ewf[SZ + 2];                /* ewf[p] = LW of the edge between positions p and p+1 (0 at both ends) */
static int lwKind = -1;                  /* what LW holds: 0 zeros (cost mode), 1 edge values */
static ll curG, curE, curCost, gRef;
static double curF, invB, invBe, slack, curT;
static double gMu = 1.0;
/* While the budget binds, the cost is priced higher than in F (factor gMu >= 1).  The factor rises while more
 * than half of the cost-raising simple moves are over the budget and falls while less than a quarter are. */
static double muRate = 0.03, muMax = 200.0;
static int nUp, nBlk;                    /* simple moves that would raise the cost / of these, over the budget */
static int costMode;                     /* 1: only the cost is minimised (used while over budget) */
static int bestPerm[SZ + 2];
static double bestF;
static int haveBest;
static int tmpBuf[SZ + 2];
static float tmpF[SZ + 2];
#define LOGN 4096
static double logTab[LOGN];           /* log of a uniform random number, for the acceptance test */
static int candS[SZ + 1][KC], candP[SZ + 1][KC], nCandS[SZ + 1], nCandP[SZ + 1];
static float candSW[SZ + 1][KC], candPW[SZ + 1][KC];   /* their edge values */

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
static inline double arcValue(u32 weight,double scale) {
    return (weight>>12)*scale-2e-6*(weight&4095);
}
/* For a tour through the dummy endpoint, every job contributes one
 * outgoing and one incoming arc. Subtracting job-specific row and column
 * constants changes which arcs look weak, while canceling in a complete move. */
static double outgoingBias[SZ], incomingBias[SZ];
static int centeredRanks;
static void estimateBias(double scale) {
    double total = 0, squares = 0, between = 0;
    for (int x = 0; x < N; x++) for (int y = 0; y < N; y++) if (x != y) {
        double v = arcValue(W[x * SZ + y], scale);
        outgoingBias[x] += v;
        incomingBias[y] += v;
        total += v;
        squares += v * v;
    }
    double avg = total / (N * (N - 1));
    for (int x = 0; x < N; x++) {
        double out = outgoingBias[x] / (N - 1) - avg;
        double in = incomingBias[x] / (N - 1) - avg;
        between += out * out + in * in;
        outgoingBias[x] = 0.8 * out;
        incomingBias[x] = 0.8 * in;
    }
    double spread = squares - total * avg;
    centeredRanks = spread > 0 && between * (N - 1) > 0.16 * spread;
}
static void fillLW(void) {
    int x, y, p;
    if (costMode) {
        if (lwKind != 0) { CLEAR(LW); CLEAR(LWT); lwKind = 0; }
        for (p = 0; p <= N; p++) ewf[p] = 0;
        return;
    }
    {
        double lam = 1.0 / ((double)(Qsum + curG) + 1e-9);
        gRef = curG; lwKind = 1;
        for (x = 0; x < N; x++) {
            const u32 *w = W + x * SZ;
            float *o = LW + x * SZ;
            if(centeredRanks){
                double out=outgoingBias[x];
                for(y=0;y<N;y++)o[y]=(float)(arcValue(w[y],lam)-out-incomingBias[y]);
                o[N]=LWT[N*SZ+x]=(float)-out;
                LW[N*SZ+x]=LWT[x*SZ+N]=(float)-incomingBias[x];
            }else for (y = 0; y < N; y++) o[y] = (float)(arcValue(w[y],lam));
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
    curF = costMode ? -(double)curCost * invB : objective(curG, curE, curCost);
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
static void copyOrder(int *to,const int *from) {
    memcpy(to,from,(N+2)*sizeof(*to));
}
static inline void noteBest(void) {
    if (slack < 0) return;
    if (!haveBest || curF > bestF) { haveBest = 1; bestF = curF; copyOrder(bestPerm, perm); }
}

/* exchange of the adjacent blocks [i..j] and [j+1..k] */
static int hasPrec, hasWin, hasCons;      /* are there precedence pairs / position windows / any of the two */
/* the first direct successor / the last direct predecessor of every agent in the present order, as agent ids
   (N / N + 1: none; pos[N] = N + 1 and pos[N + 1] = 0, so pos[fsAg[u]] and pos[lpAg[w]] are always places).
   Kept as ids, they change only when two agents that both follow (precede) the same agent swap their order. */
static int fsAg[SZ + 1], lpAg[SZ + 1];
static void precRefS(int u) {
    int e, f = N + 1, a = N;
    for (e = sStart[u]; e < sStart[u + 1]; e++) { int s = sAdj[e], q = pos[s]; if (q < f) { f = q; a = s; } }
    fsAg[u] = a;
}
static void precRefP(int w) {
    int e, l = 0, a = N + 1;
    for (e = pStart[w]; e < pStart[w + 1]; e++) { int s = pAdj[e], q = pos[s]; if (q > l) { l = q; a = s; } }
    lpAg[w] = a;
}
static void precPlaces(void) {
    int x;
    pos[N] = N + 1; pos[N + 1] = 0;
    for (x = 0; x < N; x++) { precRefS(x); precRefP(x); }
}
/* the agent v has moved to the left / to the right past other agents (all places are up to date already) */
static inline void precMovedL(int v) {
    int t = pos[v], e;
    for (e = pStart[v]; e < pStart[v + 1]; e++) { int u = pAdj[e]; if (t < pos[fsAg[u]]) fsAg[u] = v; }
    for (e = sStart[v]; e < sStart[v + 1]; e++) { int w = sAdj[e]; if (lpAg[w] == v) precRefP(w); }
}
static inline void precMovedR(int v) {
    int t = pos[v], e;
    for (e = sStart[v]; e < sStart[v + 1]; e++) { int w = sAdj[e]; if (t > pos[lpAg[w]]) lpAg[w] = v; }
    for (e = pStart[v]; e < pStart[v + 1]; e++) { int u = pAdj[e]; if (fsAg[u] == v) precRefS(u); }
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
            int u = perm[p], f = pos[fsAg[u]];
            if (f > k) continue;
            if (f > j) return 0;
            for (e = sStart[u]; e < sStart[u + 1]; e++) { int q = pos[sAdj[e]]; if (q > j && q <= k) return 0; }
        }
    } else {
        for (p = j + 1; p <= k; p++) {
            int v = perm[p], l = pos[lpAg[v]];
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
        int m = i + lenR;                 /* the order changes only between the two blocks: the shorter one is enough */
        if (lenR <= lenL) { for (p = i; p < m; p++) precMovedL(perm[p]); }
        else { for (p = m; p <= k; p++) precMovedR(perm[p]); }
    }
}
/* carry out the exchange (already found acceptable and valid); dC is its exact cost change */
static void doExchange(int i, int j, int k, double dC) {
    int a = perm[i - 1], b = perm[i], c = perm[j], d = perm[j + 1], e = perm[k], f = perm[k + 1];
    int lenL = j - i + 1, lenR = k - j;
    u32 wo = W[a * SZ + b] + W[c * SZ + d] + W[e * SZ + f], wn = W[a * SZ + d] + W[e * SZ + b] + W[c * SZ + f];
    /* the edges inside the two blocks travel with them; only the three boundary edges are new */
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
/* swap of the elements at positions a < b - 1 (already found acceptable and valid); dC is its exact cost change */
static void swapLight(int a, int b, double dC) {
    int x = perm[a], y = perm[b], A = perm[a - 1], Cn = perm[a + 1], Dp = perm[b - 1], Fn = perm[b + 1], p;
    u32 wo = W[A * SZ + x] + W[x * SZ + Cn] + W[Dp * SZ + y] + W[y * SZ + Fn];
    u32 wn = W[A * SZ + y] + W[y * SZ + Cn] + W[Dp * SZ + x] + W[x * SZ + Fn];
    double dO = dOO[y] - dOO[x], dP = dPI[y] - dPI[x];
    perm[a] = y; perm[b] = x; pos[y] = a; pos[x] = b;
    if (hasPrec) { precMovedL(y); precMovedR(x); }
    ewf[a - 1] = LW[A * SZ + y]; ewf[a] = LW[y * SZ + Cn]; ewf[b - 1] = LW[Dp * SZ + x]; ewf[b] = LW[x * SZ + Fn];
    for (p = a; p < b; p++) { prefO[p] += dO; prefP[p] += dP; }
    slL[a] = a - lo0[y]; slR[a] = hi0[y] - a; slL[b] = b - lo0[x]; slR[b] = hi0[x] - b;
    if (hasWin) { bkFix(a, a); bkFix(b, b); }
    curG += (ll)(wn >> 12) - (ll)(wo >> 12); curE += (ll)(wn & 4095) - (ll)(wo & 4095); curCost += (ll)dC;
    slack -= dC;
}
static void doSwap(int a, int b, double dC) {
    swapLight(a, b, dC);
    refreshF();
    noteBest();
}
/* swap of the elements at positions a and b */
static int trySwap(int a, int b) {
    int x, y, dist;
    double sOM, sPM, dC, d;
    if (a > b) { int t = a; a = b; b = t; }
    if (a == b) return 0;
    if (b == a + 1) return tryExchange(a, a, b);
    x = perm[a]; y = perm[b]; dist = b - a;
    if (slR[a] < dist || slL[b] < dist) return 0;
    if (hasPrec && (pos[fsAg[x]] <= b || pos[lpAg[y]] >= a)) return 0;
    sOM = prefO[b - 1] - prefO[a]; sPM = prefP[b - 1] - prefP[a];
    dC = (dPI[x] - dPI[y]) * sOM + (dOO[y] - dOO[x]) * sPM + dOO[y] * dPI[x] - dOO[x] * dPI[y];
    if (dC > 0) { nUp++; if (dC > slack) { nBlk++; return 0; } }
    d = (double)LW[perm[a - 1] * SZ + y] + (double)LW[y * SZ + perm[a + 1]] + (double)LW[perm[b - 1] * SZ + x] + (double)LW[x * SZ + perm[b + 1]]
        - (double)ewf[a - 1] - (double)ewf[a] - (double)ewf[b - 1] - (double)ewf[b] - dC * invBe;
    if (!acceptDelta(d)) return 0;
    doSwap(a, b, dC);
    return 1;
}

/* Which third cuts do the position windows and the precedence relation allow?  Every cut that a row asks
 * for is tested on its own, and the tests look only as far as the cut lies from the two fixed ones:
 * okA/okC: y stands behind x and the block M between them is one of the two blocks.  The other block grows
 *        away from M agent by agent; it ends at the first agent that may not pass M.
 * okB:   y stands before x; both blocks [q..j]|[j+1..p] end at the free cut j.  The cut is lost when an agent
 *        of the left block has a successor in the right one; the running maximum of the successors' places is
 *        extended from the left, the running minimum of the predecessors' places from the right, whichever
 *        is nearer to the cut.
 * How far a whole block may be shifted inside the windows is a minimum over the block (minR / minL, with the
 * minima of every 16 places kept up to date). */
#ifdef LOCAL
#define LIM_ADD(n) limWork += (ull)(n)
#else
#define LIM_ADD(n)
#endif
static int bkR[SZ / 16 + 2], bkL[SZ / 16 + 2];
static int winLong = 48;                 /* rows at least this long use the block minima for the windows */
static double limG = 1.5;                /* cost of a step of the scan of M relative to a step of the outward tests */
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
static double limC = 0;                  /* running mean of (steps of the outward tests) * (length of M) */
static int limM(int p, int q, int *kHiOut, int *iLoOut) {
    int L = q - 1 - p, kHi = N, iLo = 1, t, e;
    if (hasWin) { if (slL[q] < L) kHi = q - 1; if (slR[p] < L) iLo = p + 1; }
    if (hasPrec) { if (pos[lpAg[perm[q]]] > p) kHi = q - 1; if (pos[fsAg[perm[p]]] < q) iLo = p + 1; }
    if (kHi < q && iLo > p) return 0;
    for (t = p + 1; t < q; t++) {
        if (hasWin) {
            if (q - 1 + slR[t] < kHi) kHi = q - 1 + slR[t];
            if (p + 1 - slL[t] > iLo) iLo = p + 1 - slL[t];
        }
        if (hasPrec) {
            int u = perm[t], f = pos[fsAg[u]], l = pos[lpAg[u]];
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
/* may the blocks [p+1..q-1] | [q..k] be exchanged? */
static inline int okA(int k) {
    while (aV < k) {
        int t = aV + 1;
        if (aStop) return 0;
        LIM_ADD(1); rSteps++;
        if (hasWin && slL[t] < rL) { aStop = 1; return 0; }
        if (hasPrec) {
            int w = perm[t], l = pos[lpAg[w]], e;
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
/* may the blocks [i..p] | [p+1..q-1] be exchanged? */
static inline int okC(int i) {
    while (cV > i) {
        int t = cV - 1;
        if (cStop) return 0;
        LIM_ADD(1); rSteps++;
        if (hasWin && slR[t] < rL) { cStop = 1; return 0; }
        if (hasPrec) {
            int v = perm[t], f = pos[fsAg[v]], e;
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
        if (pos[fsAg[y]] <= p) { int l = 0; for (e = sStart[y]; e < sStart[y + 1]; e++) { int z = pos[sAdj[e]]; if (z <= p && z > l) l = z; } if (l > jLo) jLo = l; }
        if (pos[lpAg[x]] >= q) { int f = N + 1; for (e = pStart[x]; e < pStart[x + 1]; e++) { int z = pos[pAdj[e]]; if (z >= q && z < f) f = z; } if (f - 1 < jHi) jHi = f - 1; }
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
                    if (pos[fsAg[u]] <= bP) for (e = sStart[u]; e < sStart[u + 1]; e++) { int w = pos[sAdj[e]]; if (w <= bP && w > z) z = w; }
                    bMaxS[t] = z;
                    LIM_ADD(1);
                    if (z > j) return 0;
                }
            } else {
                while (bB > j + 1) {
                    int t = --bB, m = bMinP[t + 1], v = perm[t];
                    if (pos[lpAg[v]] >= bQ) for (e = pStart[v]; e < pStart[v + 1]; e++) { int w = pos[pAdj[e]]; if (w >= bQ && w < m) m = w; }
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
#ifdef LOCAL
static int chkLim = 0;
static ull chkN = 0;
static void chkFail(const char *w, int i, int j, int k, int r) { fprintf(stderr, "LIMIT MISMATCH %s (%d,%d,%d) fast=%d\n", w, i, j, k, r); abort(); }
static int ckA(int k) { int r = okA(k); if (chkLim) { chkN++; if (r != validExchange(rP + 1, rQ - 1, k)) chkFail("A", rP + 1, rQ - 1, k, r); } return r; }
static int ckC(int i) { int r = okC(i); if (chkLim) { chkN++; if (r != validExchange(i, rP, rQ - 1)) chkFail("C", i, rP, rQ - 1, r); } return r; }
static int ckB(int j) { int r = okB(j); if (chkLim) { chkN++; if (r != validExchange(bQ, j, bP)) chkFail("B", bQ, j, bP, r); } return r; }
#define okA ckA
#define okC ckC
#define okB ckB
#endif
#ifdef LOCAL
#define MAXC (2 * KC + 2 * SZ + 16)
#else
#define MAXC (2 * KC + 16)
#endif
static int cI[MAXC], cJ[MAXC], cK[MAXC], cM[MAXC];
static double cD[MAXC], cC[MAXC], cWt[MAXC];
static float cE1[MAXC], cE2[MAXC], cE3[MAXC];
static int stampA[SZ + 2], stampB[SZ + 2], stampCur;
/* a swap of the agents at the places a < b - 1: nobody else changes his place.  Listed with cJ = -1. */
#define PUT_S(aa, bb) { int a_ = (aa), b_ = (bb), u_ = perm[a_], v_ = perm[b_], dist = b_ - a_; \
    if ((!hasWin || (slR[a_] >= dist && slL[b_] >= dist)) && (!hasPrec || (pos[fsAg[u_]] > b_ && pos[lpAg[v_]] < a_))) { \
        double dC = (dPI[u_] - dPI[v_]) * (prefO[b_ - 1] - prefO[a_]) + (dOO[v_] - dOO[u_]) * (prefP[b_ - 1] - prefP[a_]) + dOO[v_] * dPI[u_] - dOO[u_] * dPI[v_]; \
        cI[n] = a_; cJ[n] = -1; cK[n] = b_; cC[n] = dC; \
            cD[n] = (double)LW[perm[a_ - 1] * SZ + v_] + (double)LW[v_ * SZ + perm[a_ + 1]] + (double)LW[perm[b_ - 1] * SZ + u_] + (double)LW[u_ * SZ + perm[b_ + 1]] \
                    - (double)ewf[a_ - 1] - (double)ewf[a_] - (double)ewf[b_ - 1] - (double)ewf[b_] - dC * invBe; n++; } }
/* Swap of the blocks [i1..i1+a-1] and [i2..i2+a-1] (listed with j = -4 and a in cM): every agent between the blocks keeps
 * its place.  Where many agents are held at their places by narrow windows (or pinned), the free agents form short
 * runs between them, and a run can only change by such swaps (+1.3 % on instances with 10-50 % pinned agents). */
#ifdef LOCAL
static int bswN = 4, pcS = 1;
static double bswGate = 0.1;
#else
#define bswN 4
#define pcS 1
#define bswGate 0.1
#endif
static int bswOn;           /* block swaps and swap starts: only if >= 10 % of the agents have windows narrower than N/10
                            * (with wide windows only, the extra candidates cost more time than they gain: -0.14 %) */
static int putBsw(int n, int i1, int i2, int a) {
    int j1 = i1 + a - 1, j2 = i2 + a - 1, d = i2 - i1, t, e;
    double OC, PC, OA, PA, OM, PM, dC;
    if (i1 < 1 || j2 > N || i2 < j1 + 2 || n >= MAXC) return n;
    for (t = 0; t < a; t++) {
        int u = perm[i1 + t], v = perm[i2 + t];
        if (slR[i1 + t] < d || slL[i2 + t] < d) return n;
        if (hasPrec) {
            if (pos[fsAg[u]] <= j2) for (e = sStart[u]; e < sStart[u + 1]; e++) { int z = pos[sAdj[e]]; if (z > j1 && z <= j2) return n; }
            if (pos[lpAg[v]] >= i1) for (e = pStart[v]; e < pStart[v + 1]; e++) { int z = pos[pAdj[e]]; if (z >= i1 && z < i2) return n; }
        }
    }
    OC = prefO[j1] - prefO[i1 - 1]; PC = prefP[j1] - prefP[i1 - 1]; OA = prefO[j2] - prefO[i2 - 1]; PA = prefP[j2] - prefP[i2 - 1];
    OM = prefO[i2 - 1] - prefO[j1]; PM = prefP[i2 - 1] - prefP[j1];
    dC = (PC - PA) * OM + (OA - OC) * PM + OA * PC - OC * PA;
    cI[n] = i1; cJ[n] = -4; cK[n] = i2; cM[n] = a; cC[n] = dC;
    cD[n] = (double)LW[perm[i1 - 1] * SZ + perm[i2]] + (double)LW[perm[j2] * SZ + perm[j1 + 1]] + (double)LW[perm[i2 - 1] * SZ + perm[i1]] + (double)LW[perm[j1] * SZ + perm[j2 + 1]]
            - (double)ewf[i1 - 1] - (double)ewf[j1] - (double)ewf[i2 - 1] - (double)ewf[j2] - dC * invBe;
    return n + 1;
}
static int nGS[SZ + 1], nGP[SZ + 1];    /* how many entries of the candidate lists are of the first kind (see below) */
/* Inside a chain (swaps == 0) a row uses only the first inG / inL entries of the two kinds of the lists for the
 * third cut: a chain tries many rows, and a cheaper row lets it try more of them. */
static int inG = 4, inL = 2;
/* Third cuts are also tried at the weakest edge within badW places beyond the nearest ones: where runs of agents
 * that fit together meet (teams, clusters), a cut between two runs costs little, and a whole run can move. */
static int badW = 24;
/* list entries used by a row: all of them in the guided step, the first inG global and the first inL local ones in a chain */
#define LSPLIT(n, ng) { a1 = (n); b0 = b1 = 0; if (swaps != 1) { int g_ = (ng); if (g_ > (n)) g_ = (n); a1 = inG < g_ ? inG : g_; b0 = g_; b1 = g_ + inL < (n) ? g_ + inL : (n); } }
#define LLOOP for (r = 0; r < 2; r++) for (t = r ? b0 : 0; t < (r ? b1 : a1); t++)
/* Index of the smallest value in v[a..b]. Reverse scans break ties at the right end. */
static inline int weakestEdge(const float *v, int a, int b, int reverse) {
    const float *w = v + a;
    int n = b - a + 1, i, k = -1;
    float mv = 1e30f;
#ifdef __SSE2__
    if (n >= 8) {
        __m128 m = _mm_loadu_ps(w);
        for (i = 4; i + 4 <= n; i += 4) m = _mm_min_ps(m, _mm_loadu_ps(w + i));
        m = _mm_min_ps(m, _mm_loadu_ps(w + n - 4));
        m = _mm_min_ps(m, _mm_shuffle_ps(m, m, 0x4E));
        m = _mm_min_ps(m, _mm_shuffle_ps(m, m, 0x11));
        int step = reverse ? -4 : 4;
        for (i = reverse ? n-4 : 0; i >= 0 && i+4 <= n; i += step) {
            unsigned z = (unsigned)_mm_movemask_ps(_mm_cmpeq_ps(_mm_loadu_ps(w+i),m));
            if (z) return a+i+(reverse ? 31-__builtin_clz(z) : __builtin_ctz(z));
        }
        mv = _mm_cvtss_f32(m);
        for (i += reverse ? 3 : 0; i >= 0 && i < n; i += reverse ? -1 : 1)
            if (w[i] == mv) return a+i;
    }
#endif
    for(int h=0;h<n;h++){i=reverse?n-1-h:h;if(w[i]<mv){mv=w[i];k=a+i;}}
    return k;
}
static int rowEnum(int x, int y, double wxy, int swaps) {
    int p = pos[x], q = pos[y], n = 0, t, r, a1, b0, b1;
    double base;
    if (q == p + 1) return 0;
    stampCur++;
    if (q > p + 1) {
        /* the block between x and y is the left block (third cut k behind y) or the right block (third cut before x) */
        int b = perm[p + 1], c = perm[q - 1], nb = nCandP[b], nc = nCandS[c];
        double OM = prefO[q - 1] - prefO[p], PM = prefP[q - 1] - prefP[p], oq = prefO[q - 1], pq = prefP[q - 1], op = prefO[p], pp = prefP[p];
        const float *inB = LWT + b * SZ, *outC = LW + c * SZ, *wb = candPW[b], *wc = candSW[c];
        const int *lb = candP[b], *lc = candS[c];
        if (hasCons) {
            rP = p; rQ = q; rL = q - 1 - p; rSteps = 0;
            rOut = limG * (double)rL * (double)rL > limC || (++rCnt & 31) == 0;
            if (rOut) { aV = q - 1; cV = p + 1; aStop = 0; cStop = 0; capKnown = 0; }
            else {
                /* short M: scan it once, which gives both limits */
                int kHi = N, iLo = 1;
                if (!limM(p, q, &kHi, &iLo)) { nb = 0; nc = 0; kHi = q - 1; iLo = p + 1; }
                aV = kHi; cV = iLo; aStop = 1; cStop = 1; capKnown = 1; aCap = N + 1; cCap = 0;
            }
        }
        base = wxy - (double)ewf[p] - (double)ewf[q - 1];
        /* blocks [p+1..q-1] | [q..k]: new edges x->y, perm[k]->b, c->perm[k+1] */
#define PUT_A(kk, win, wout) { int k_ = (kk); if (stampA[k_] != stampCur && (!hasCons || okA(k_))) { double dC = (prefO[k_] - oq) * PM - OM * (prefP[k_] - pq); stampA[k_] = stampCur; \
            { float e2 = (win), e3 = (wout); cI[n] = p + 1; cJ[n] = q - 1; cK[n] = k_; cC[n] = dC; cE1[n] = (float)wxy; cE2[n] = e2; cE3[n] = e3; \
                cD[n] = base + (double)e2 + (double)e3 - (double)ewf[k_] - dC * invBe; n++; } } }
        /* blocks [i..p] | [p+1..q-1]: new edges perm[i-1]->b, c->perm[i], x->y */
#define PUT_C(ii, win, wout) { int i_ = (ii); if (stampB[i_] != stampCur && (!hasCons || okC(i_))) { double dC = OM * (pp - prefP[i_ - 1]) - (op - prefO[i_ - 1]) * PM; stampB[i_] = stampCur; \
            { float e1 = (win), e2 = (wout); cI[n] = i_; cJ[n] = p; cK[n] = q - 1; cC[n] = dC; cE1[n] = e1; cE2[n] = e2; cE3[n] = (float)wxy; \
                cD[n] = base + (double)e1 + (double)e2 - (double)ewf[i_ - 1] - dC * invBe; n++; } } }
        for (t = 0; t < 3 && q + t <= N; t++) PUT_A(q + t, inB[perm[q + t]], outC[perm[q + t + 1]])
        for (t = 0; t < 3 && p - t >= 1; t++) PUT_C(p - t, inB[perm[p - t - 1]], outC[perm[p - t]])
        if (hasCons && aStop && cStop && aV < q && cV > p) { nb = 0; nc = 0; }   /* no block exchange; a swap may do */
        else if (badW > 0) {
            int kb, lim = q + badW;
            if (lim > N) lim = N;
            kb = weakestEdge(ewf, q + 3, lim, 0);
            if (kb >= 0) PUT_A(kb, inB[perm[kb]], outC[perm[kb + 1]])
            lim = p - badW;
            if (lim < 1) lim = 1;
            kb = weakestEdge(ewf, lim - 1, p - 4, 1) + 1;
            if (kb > 0) PUT_C(kb, inB[perm[kb - 1]], outC[perm[kb]])
        }
        LSPLIT(nb, nGP[b])
        LLOOP {
            int pe = pos[lb[t]];
            if (pe >= q) PUT_A(pe, wb[t], outC[perm[pe + 1]])
            else if (pe < p) PUT_C(pe + 1, wb[t], outC[perm[pe + 1]])
        }
        LSPLIT(nc, nGS[c])
        LLOOP {
            int pg = pos[lc[t]];
            if (pg > q) PUT_A(pg - 1, inB[perm[pg - 1]], wc[t])
            else if (pg <= p) PUT_C(pg, inB[perm[pg - 1]], wc[t])
        }
        if (swaps && q >= p + 3) { PUT_S(p + 1, q) PUT_S(p, q - 1) }
        if (swaps && bswOn) {
            int d = q - p - 1, c1 = slR[p + 1] >= d && slL[q] >= d, c2 = slR[p] >= d && slL[q - 1] >= d;
            if (c1 | c2) for (t = 2; t <= bswN; t++) { if (c1) n = putBsw(n, p + 1, q, t); if (c2) n = putBsw(n, p - t + 1, q - t, t); }
        }
        if (hasCons && rOut) limC += ((double)rSteps * (double)rL - limC) * (1.0 / 64.0);
    } else {
        /* y stands before x: blocks [q..j] | [j+1..p]: new edges perm[q-1]->perm[j+1], x->y, perm[j]->perm[p+1] */
        int a = perm[q - 1], f = perm[p + 1], na = nCandS[a], nf = nCandP[f];
        const float *outA = LW + a * SZ, *inF = LWT + f * SZ, *wa = candSW[a], *wf = candPW[f];
        const int *la = candS[a], *lf = candP[f];
        double oq = prefO[q - 1], pq = prefP[q - 1], op = prefO[p], pp = prefP[p];
        if (hasCons && !limB(p, q)) { na = 0; nf = 0; bLo = 1; bHi = 0; }
        base = wxy - (double)ewf[q - 1] - (double)ewf[p];
#define PUT_B(jj, wout, win) { int j_ = (jj); if (stampA[j_] != stampCur && (!hasCons || okB(j_))) { double dC = (op - prefO[j_]) * (prefP[j_] - pq) - (prefO[j_] - oq) * (pp - prefP[j_]); stampA[j_] = stampCur; \
            { float e1 = (wout), e3 = (win); cI[n] = q; cJ[n] = j_; cK[n] = p; cC[n] = dC; cE1[n] = e1; cE2[n] = (float)wxy; cE3[n] = e3; \
                cD[n] = base + (double)e1 + (double)e3 - (double)ewf[j_] - dC * invBe; n++; } } }
        if (!hasCons || bLo <= bHi) {
            for (t = 0; t < 3; t++) {
                if (q + t <= p - 1) PUT_B(q + t, outA[perm[q + t + 1]], inF[perm[q + t]])
                if (p - 1 - t >= q) PUT_B(p - 1 - t, outA[perm[p - t]], inF[perm[p - 1 - t]])
            }
            if (badW > 0 && p - q > 7) {
                int jb, lim = q + badW;
                if (lim > p - 4) lim = p - 4;
                jb = weakestEdge(ewf, q + 3, lim, 0);
                if (jb >= 0) PUT_B(jb, outA[perm[jb + 1]], inF[perm[jb]])
                lim = p - 1 - badW;
                if (lim < q + 3) lim = q + 3;
                jb = weakestEdge(ewf, lim, p - 4, 1);
                if (jb >= 0) PUT_B(jb, outA[perm[jb + 1]], inF[perm[jb]])
            }
            LSPLIT(na, nGS[a])
            LLOOP { int j = pos[la[t]] - 1; if (j >= q && j <= p - 1) PUT_B(j, wa[t], inF[perm[j]]) }
            LSPLIT(nf, nGP[f])
            LLOOP { int j = pos[lf[t]]; if (j >= q && j <= p - 1) PUT_B(j, outA[perm[j + 1]], wf[t]) }
        }
        if (swaps && p < N) PUT_S(q, p + 1)
        if (swaps && q > 1) PUT_S(q - 1, p)
        if (swaps && bswOn) {
            int d = p + 1 - q, c1 = p < N && slR[q] >= d && slL[p + 1] >= d, c2 = q > 1 && slR[q - 1] >= d && slL[p] >= d;
            if (c1 | c2) for (t = 2; t <= bswN; t++) { if (c1 && q + t - 1 < p) n = putBsw(n, q, p + 1, t); if (c2 && p - t + 1 > q) n = putBsw(n, q - t, p - t + 1, t); }
        }
    }
#ifdef LOCAL
    gIter += (ull)n + 4;
#endif
    return n;
}
/* lists of the most attractive successors / predecessors of every agent, for guided moves: entries 0..nG-1
 * are the best over all agents (rebuilt rarely), the rest the best among the agents that stand within locW
 * positions at the moment (rebuilt often). */
static double hu[SZ + 2], hv[SZ + 2], du[SZ + 2], dv[SZ + 2], lamD;   /* duals of the assignment problem and the scale they belong to */
static int haveDual = 0, useDual = 1;
static float penF[SZ * SZ];              /* Adjacency price in units of B. buildPen sets a lower bound and priceLocations blends in a route-based estimate. */
static double kapP = 1.0, muD = 1.0;
static int usePen = 1, pCon = 1, preAP = 1;
static double gEst = 0.93;
static int cmpSmith(const void *a, const void *b);
/* Cost = cost of the cheapest order + sum over the pairs standing against that order of |O_a pin_b - O_b pin_a|.
 * If y follows x directly, every agent between them in the cheapest order stands against it with x or with y. */
static void buildPen(void) {
    static int o[SZ];
    double *I = (double *)malloc(sizeof(double)*N*N);
    int a, b, c;
    if (!I) { usePen = 0; return; }
    for (a = 0; a < N; a++) o[a] = a;
    qsort(o, (size_t)N, sizeof(int), cmpSmith);
    for (a = 0; a < N; a++) for (c = 0; c < N; c++) {
        int u = o[a], z = o[c];
        double d = (double)OO[u] * (double)PI[z] - (double)OO[z] * (double)PI[u];
        if (d < 0) d = -d;
        /* c > a: the price of z standing before u; c < a: of z standing behind u.  Nothing if z has to stand there
         * anyway, impossible if it must not. */
        if (pCon && c != a) {
            int zFirst = getBit(ancs[u], z) || hi[z] < lo[u], zLast = getBit(reach[u], z) || lo[z] > hi[u];
            if (c > a ? zFirst : zLast) d = 0; else if (c > a ? zLast : zFirst) d = 1e30;
        }
        I[a*N +c] = d;
    }
    for (a = 0; a < N; a++) {
        const double *Ia = I + a*N;
        penF[o[a] * SZ + o[a]] = 0;
        for (b = a + 1; b < N; b++) {
            const double *Ib = I + b*N;
            double sum = 0;
            for (c = a + 1; c < b; c++) sum += Ia[c] < Ib[c] ? Ia[c] : Ib[c];
            if (sum > 1e30) sum = 1e30;
            penF[o[a] * SZ + o[b]] = (float)(sum * invB);
            penF[o[b] * SZ + o[a]] = (float)((sum + Ia[b]) * invB);
        }
    }
    free(I);
}
/* Positions are grouped so repricing costs O(N squared times CELLS). The
   price of an adjacency is the least combined excess cost of a shared
   location, relative to the two independent placement minima. */
#ifndef CELLS
#define CELLS 24
#endif
static float places[SZ][CELLS];
static void priceLocations(double blend){
    int n=N<CELLS?N:CELLS;
    for(int i=1;i<=N;i++){
        int x=perm[i];
        float *row=places[x];
        double lowest=1e50;
        for(int t=0;t<n;t++)row[t]=1e30f;
        int left=pos[lpAg[x]]+1,right=pos[fsAg[x]]-1;
        if(left<lo[x])left=lo[x];
        if(right>hi[x])right=hi[x];
        for(int k=1;k<=N;k++){
            double o,p;
            if(k>=i){o=prefO[k]-prefO[i];p=prefP[k]-prefP[i];}
            else {o=prefO[k-1]-prefO[i-1];p=prefP[k-1]-prefP[i-1];}
            double value=(dPI[x]*o-dOO[x]*p)*invB;
            int miss=k<left?left-k:k>right?k-right:0;
            if(miss){double dist=miss/(double)N;value+=8*dist*dist/N+0.08/N;}
            int t=(k-1)*n/N;
            if(value<row[t])row[t]=(float)value;
            if(value<lowest)lowest=value;
        }
        for(int t=0;t<n;t++)row[t]-=(float)lowest;
    }
    /* Min-sum messages estimate the cost of extending a job at a given
     * position. An edge x -> y needs a predecessor at x and a successor
     * at y. Keep these directions separate for asymmetric gain matrices. */
    static float field[2][2][SZ][CELLS];
    for (int outgoing = 0; outgoing < 2; outgoing++)
        memcpy(field[0][outgoing], places, sizeof(places));
    for (int step = 1; step <= 2; step++) {
        for (int outgoing = 0; outgoing < 2; outgoing++) {
            float (*previous)[CELLS] = field[(step - 1) & 1][outgoing];
            float (*next)[CELLS] = field[step & 1][outgoing];
            for (int x = 0; x < N; x++) {
                float *row = next[x];
                for (int t = 0; t < n; t++) row[t] = 1e25f;
                int count = outgoing ? nCandS[x] : nCandP[x];
                for (int i = 0; i < count; i++) {
                    int y = outgoing ? candS[x][i] : candP[x][i];
                    int a = outgoing ? x : y, b = outgoing ? y : x;
                    float loss = (float)(-arcValue(W[a * SZ + b], lamD) - du[a + 1] - dv[b + 1]);
                    for (int t = 0; t < n; t++) {
                        float value = loss + previous[y][t] * gMu;
                        if (value < row[t]) row[t] = value;
                    }
                }
                /* Only differences between bands matter. An empty list
                 * gives zero excess everywhere and retains the job's prior. */
                float low = row[0];
                for (int t = 1; t < n; t++) if (row[t] < low) low = row[t];
                for (int t = 0; t < n; t++)
                    row[t] = places[x][t] + (float)(0.6 / gMu) * (row[t] - low);
            }
        }
    }

    /* Balance a fractional job-to-band assignment. Every job contributes one
     * unit. The column capacities count the ranks mapped to each band above,
     * including the shorter bands when N is not a multiple of n. */
    static double kernel[SZ][CELLS];
    double scaling[CELLS], mass[CELLS], bias[CELLS], thermal = 0.1 / N;
    for (int t = 0; t < n; t++) scaling[t] = 1;
    for (int x = 0; x < N; x++) {
        double low = 1e90;
        for (int t = 0; t < n; t++) {
            /* Both directed messages include the job's own placement cost. */
            double v = field[0][0][x][t] + field[0][1][x][t] - places[x][t];
            kernel[x][t] = v;
            if (v < low) low = v;
        }
        for (int t = 0; t < n; t++)
            kernel[x][t] = exp(fmax(-45., (low - kernel[x][t]) / thermal));
    }
    for (int it = 0; it < 48; it++) {
        memset(mass, 0, sizeof(mass));
        for (int x = 0; x < N; x++) {
            double sum = 0;
            for (int t = 0; t < n; t++) sum += kernel[x][t] * scaling[t];
            double inv = 1 / sum;
            for (int t = 0; t < n; t++) mass[t] += kernel[x][t] * inv;
        }
        for (int t = 0; t < n; t++) {
            int capacity = ((t + 1) * N + n - 1) / n - (t * N + n - 1) / n;
            scaling[t] = capacity / mass[t];
        }
    }
    for (int t = 0; t < n; t++) bias[t] = -thermal * 0.65 * log(scaling[t]);
    for (int side = 0; side < 2; side++) for (int x = 0; x < N; x++) {
        float *row = field[0][side][x];
        double low = 1e90;
        for (int t = 0; t < n; t++) {
            row[t] += (float)bias[t];
            if (row[t] < low) low = row[t];
        }
        for (int t = 0; t < n; t++) row[t] -= (float)low;
    }

    /* The dot product of two normalized placement profiles measures how
     * often their directed endpoints can share a band. */
    static float likelihood[2][SZ][CELLS];
    double smooth = 0.055 / N;
    for (int side = 0; side < 2; side++) for (int x = 0; x < N; x++) {
        float *p = likelihood[side][x];
        double sum = 0;
        for (int t = 0; t < n; t++) {
            p[t] = (float)exp(fmax(-45., -field[0][side][x][t] / smooth));
            sum += p[t];
        }
        for (int t = 0; t < n; t++) p[t] /= (float)sum;
    }
    for (int x = 0; x < N; x++) for (int y = x + 1; y < N; y++) {
        float forward = 1e30f, back = 1e30f;
        for (int t = 0; t < n; t++) {
            float v = field[0][0][x][t] + field[0][1][y][t];
            if (v < forward) forward = v;
            v = field[0][0][y][t] + field[0][1][x][t];
            if (v < back) back = v;
        }
        double ab = 0, ba = 0;
        for (int t = 0; t < n; t++) {
            ab += likelihood[0][x][t] * likelihood[1][y][t];
            ba += likelihood[0][y][t] * likelihood[1][x][t];
        }
        forward = .45 * forward - .55 * smooth * log(n * ab + 1e-40);
        back = .45 * back - .55 * smooth * log(n * ba + 1e-40);
        double old = penF[x * SZ + y], reverse = penF[y * SZ + x];
        double base = old < reverse ? old : reverse;
        if (base < 10) {
            penF[x * SZ + y] = (float)(old + blend * (forward - base));
            penF[y * SZ + x] = (float)(reverse + blend * (back - base));
        }
    }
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
static double sdu[SZ + 2], sdv[SZ + 2];  /* the duals in the present scale of the edge values: value + sdu[x] + sdv[y] <= 0 says how far x->y is from ideal */
static int rcG = -1;                    /* reduced values guide the chains: 0 no, 1 yes, -1 decided from the matrices */
/* Both directions use the same ranking. Transposing the accessors swaps
 * the endpoints in the directed gain, price, and feasibility tables. */
static inline __attribute__((always_inline)) void buildList(int x, int global, int incoming) {
    int *ids=incoming?candP[x]:candS[x], *ng=incoming?nGP+x:nGS+x;
    int *count=incoming?nCandP+x:nCandS+x;
    float *weights=incoming?candPW[x]:candSW[x];
    const float *row=(incoming?LWT:LW)+x*SZ;
    if(global) {
        int n=0;
        for(int y=0;y<N;y++) {
            int a=incoming?y:x,b=incoming?x:y;
            if(!getBit(canF[a],b))continue;
            float v=row[y];
            if(haveDual && useDual){
                int k=a*SZ+b;u32 w=W[k];
                v=(float)(arcValue(w,lamD)-muD*(double)penF[k]+du[a+1]+dv[b+1]);
            }
            insertCand(ids,weights,&n,kG,y,v);
        }
        *ng=n;
    }
    *count=*ng;
    if(locW<=0 || kL<=0)return;
    int low=pos[x]-locW,high=pos[x]+locW,n=0;
    if(low<1)low=1;
    if(high>N)high=N;
    float threshold=-3e38f;
    for(int q=low;q<=high;q++){
        int y=perm[q],a=incoming?y:x,b=incoming?x:y;
        float v=row[y];
        if(v<=threshold || y==x || !getBit(canF[a],b))continue;
        int t=0;
        while(t<*ng && ids[t]!=y)t++;
        if(t<*ng)continue;
        insertCand(ids+*ng,weights+*ng,&n,kL,y,v);
        if(n==kL)threshold=weights[*ng+kL-1];
    }
    *count+=n;
}
static void buildCandidates(int global){
    for(int x=0;x<N;x++){buildList(x,global,0);buildList(x,global,1);}
#ifdef LOCAL
    gIter += (ull)N * (ull)((global ? N : 0) + 2 * locW) * 2 / 4;
#endif
}

/* ---------- chains of exchanges ----------
 * An exchange may leave one poor edge behind (the worst of its three new edges); the next exchange has to remove
 * exactly that edge.  A chain is kept as soon as its total gain exceeds the threshold; otherwise the most
 * promising continuation (gain without the poor edge plus the best edge that could replace it) is followed. */
typedef struct { int i, j, k, q, m; double d, c, of; float e1, e2, e3; } ChCand;
static int chDepth = 12;                  /* how many exchanges a chain may have */
static int chFirst = 1;                  /* 1: a chain stops at the first row that gives an exchange passing the threshold */
static double bestOutW[SZ + 1], bestInW[SZ + 1], wMaxAll, wMaxB;   /* wMaxB: the best of all of them (never below 0) */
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
    if (haveDual) { double r = 1.0 / (((double)(Qsum + gRef) + 1e-9) * lamD); for (x = 0; x <= N; x++) { sdu[x] = du[x + 1] * r; sdv[x] = dv[x + 1] * r; if(centeredRanks){sdu[x]+=outgoingBias[x];sdv[x]+=incomingBias[x];} } }
    wMaxAll = -1e300;
    for (x = 0; x < N; x++) if (bestOutW[x] > wMaxAll) wMaxAll = bestOutW[x];
    wMaxB = 0;
    for (x = 0; x < N; x++) { if (bestOutW[x] > wMaxB) wMaxB = bestOutW[x]; if (bestInW[x] > wMaxB) wMaxB = bestInW[x]; }
}
/* tentative exchange: the order, the prefix sums and the edge values follow, the totals do not */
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
#ifdef LOCAL
    gIter += (ull)(k - i + 1) / 2 + 8;
#endif
}
static void bswLight(int i1, int i2, int a, double dC) {
    int j1 = i1 + a - 1, j2 = i2 + a - 1, t, p;
    u32 wo = W[perm[i1 - 1] * SZ + perm[i1]] + W[perm[j1] * SZ + perm[j1 + 1]] + W[perm[i2 - 1] * SZ + perm[i2]] + W[perm[j2] * SZ + perm[j2 + 1]], wn;
    for (t = 0; t < a; t++) { int u = perm[i1 + t]; perm[i1 + t] = perm[i2 + t]; perm[i2 + t] = u; }
    for (t = 0; t + 1 < a; t++) { float f = ewf[i1 + t]; ewf[i1 + t] = ewf[i2 + t]; ewf[i2 + t] = f; }
    wn = W[perm[i1 - 1] * SZ + perm[i1]] + W[perm[j1] * SZ + perm[j1 + 1]] + W[perm[i2 - 1] * SZ + perm[i2]] + W[perm[j2] * SZ + perm[j2 + 1]];
    ewf[i1 - 1] = LW[perm[i1 - 1] * SZ + perm[i1]]; ewf[j1] = LW[perm[j1] * SZ + perm[j1 + 1]];
    ewf[i2 - 1] = LW[perm[i2 - 1] * SZ + perm[i2]]; ewf[j2] = LW[perm[j2] * SZ + perm[j2 + 1]];
    for (p = i1; p <= j2; p++) {
        int x = perm[p];
        prefO[p] = prefO[p - 1] + dOO[x]; prefP[p] = prefP[p - 1] + dPI[x];
        if (p <= j1 || p >= i2) { pos[x] = p; slL[p] = p - lo0[x]; slR[p] = hi0[x] - p; }
    }
    bkFix(i1, j1); bkFix(i2, j2);
    if (hasPrec) for (t = 0; t < a; t++) { precMovedL(perm[i1 + t]); precMovedR(perm[i2 + t]); }
    curG += (ll)(wn >> 12) - (ll)(wo >> 12); curE += (ll)(wn & 4095) - (ll)(wo & 4095); curCost += (ll)dC;
    slack -= dC;
}
static void chCommit(void) {
    refreshF();
    noteBest();
}
/* what one level of a chain has found so far: the best closing exchange and the most promising continuation */
static double gCum, gBestTot, gOfThr;
static int gHave, gCap, gNTop, gNoI, gNoJ, gNoK;   /* gNo*: the exchange that would undo the previous one */
static ChCand gBc, gTop;
static void chTake(int i, int j, int k, double dC, double tot, float e1, float e2, float e3) {
    if (i == gNoI && k == gNoK && j == gNoJ) return;
    if (tot > gBestTot && dC <= slack && (gNoK < 0 || tot > 1e-10 || tot < -1e-10)) {   /* a longer way back to the start has gain 0 */
        gBestTot = tot; gHave = 1;
        gBc.i = i; gBc.j = j; gBc.k = k; gBc.d = tot - gCum; gBc.c = dC; gBc.e1 = e1; gBc.e2 = e2; gBc.e3 = e3;
        return;
    }
    if (gCap) {
        int q2 = -1, cc = N, ff = N;
        double w = 1e300, of;
        if (rcG > 0 && haveDual) {
            /* the poor pair is the one farthest from ideal; a perfect replacement would win that distance back */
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
/* A swap as a step of a chain (listed with j = -1).  Where position windows hold most agents near their places,
 * an exchange of two blocks, which moves every agent between its cuts, is rarely allowed; a swap moves only two
 * agents, so chains through swaps reach orders that chains of exchanges cannot (+0.4 % on instances where half
 * the agents have windows, +0.9 % where the windows are narrow). */
#ifdef LOCAL
static int pcD = 1;
#else
#define pcD 1
#endif
static void chTakeSwap(int i1, int i2, int a, double dC, double tot) {
    int j1 = i1 + a - 1, j2 = i2 + a - 1;
    int kind = a == 1 ? -1 : -4;
    if (gNoJ == kind && i1 == gNoI && i2 == gNoK) return;
    if (tot > gBestTot && dC <= slack && (gNoK < 0 || tot > 1e-10 || tot < -1e-10)) {
        gBestTot = tot; gHave = 1;
        gBc.i = i1; gBc.j = kind; gBc.k = i2; gBc.m = a; gBc.d = tot - gCum; gBc.c = dC;
        return;
    }
    if (gCap) {
        int q2 = -1, cc = N, ff = N;
        double w = 1e300, of, e;
        e = (double)LW[perm[i1 - 1] * SZ + perm[i2]]; if (i1 > 1) { w = e; q2 = i1 - 1; cc = perm[i1 - 1]; ff = perm[i2]; }
        e = (double)LW[perm[j2] * SZ + perm[j1 + 1]]; if (e < w) { w = e; q2 = j1; cc = perm[j2]; ff = perm[j1 + 1]; }
        e = (double)LW[perm[i2 - 1] * SZ + perm[i1]]; if (e < w) { w = e; q2 = i2 - 1; cc = perm[i2 - 1]; ff = perm[i1]; }
        e = (double)LW[perm[j1] * SZ + perm[j2 + 1]]; if (j2 < N && e < w) { w = e; q2 = j2; cc = perm[j1]; ff = perm[j2 + 1]; }
        of = tot - w + (bestOutW[cc] > bestInW[ff] ? bestOutW[cc] : bestInW[ff]);
        if (of <= gOfThr) return;
        gTop.i = i1; gTop.j = kind; gTop.k = i2; gTop.m = a; gTop.q = q2; gTop.d = tot - gCum; gTop.c = dC; gTop.of = of;
        gNTop = 1; gOfThr = of;
    }
}
/* all listed exchanges that create x->y, as continuations of the chain so far */
static void chRow(int x, int y, double wxy) {
    int n = rowEnum(x, y, wxy, pcD == 2 || (pcD == 1 && hasWin) || (pcD == 3 && hasCons) ? 2 : 0), t, rg = rcG > 0 && haveDual;
    for (t = 0; t < n; t++) {
        if (cJ[t] < 0) chTakeSwap(cI[t], cK[t], cJ[t] == -4 ? cM[t] : 1, cC[t], gCum + cD[t]);
        else {
            double tot = gCum + cD[t];
            if (tot <= gBestTot) {            /* no closing exchange: worth a look only if it can be the best continuation */
                if (!gCap) continue;
                if (!rg) { float m = cE1[t] < cE2[t] ? cE1[t] : cE2[t]; if (cE3[t] < m) m = cE3[t]; if (tot - (double)m + wMaxB <= gOfThr) continue; }
            }
            chTake(cI[t], cJ[t], cK[t], cC[t], tot, cE1[t], cE2[t], cE3[t]);
        }
    }
}
static int chainRepair(int q, double cum, int depth, double thr, int ni, int nj, int nk);
/* end of a level: take the closing exchange if there is one, else follow the most promising continuation */
static int chFinish(double cum, int depth, double thr) {
    if (gHave) {
        if (gBc.j == -4) bswLight(gBc.i, gBc.k, gBc.m, gBc.c);
        else if (gBc.j < 0) swapLight(gBc.i, gBc.k, gBc.c);
        else applyLight(gBc.i, gBc.j, gBc.k, gBc.c, gBc.e1, gBc.e2, gBc.e3);
        return 1;
    }
    if (gNTop && gTop.j < 0) {
        ChCand z = gTop;
        if (z.j == -4) bswLight(z.i, z.k, z.m, z.c);
        else swapLight(z.i, z.k, z.c);
        if (chainRepair(z.q, cum + z.d, depth + 1, thr, z.i, z.j, z.k)) return 1;
        if (z.j == -4) bswLight(z.i, z.k, z.m, -z.c);
        else swapLight(z.i, z.k, -z.c);
        return 0;
    }
    if (gNTop) {
        ChCand z = gTop;
        int lenR = z.k - z.j;
        float o1 = ewf[z.i - 1], o2 = ewf[z.j], o3 = ewf[z.k];
        applyLight(z.i, z.j, z.k, z.c, z.e1, z.e2, z.e3);
        if (chainRepair(z.q, cum + z.d, depth + 1, thr, z.i, z.i + lenR - 1, z.k)) return 1;
        applyLight(z.i, z.i + lenR - 1, z.k, -z.c, o1, o2, o3);       /* undo */
    }
    return 0;
}
/* the edge behind place q is the poor edge of the chain so far (gain cum): look at all exchanges that replace it
 * by a candidate edge, as long as the chain without the poor edge and with the new one would be good enough */
static int extendChain(int q, double cum, int depth, double thr, int ni, int nj, int nk) {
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
/* A failed repair is only a hint. The outer neighbours and a position bin describe
 * the local configuration, while the rest of the order and the budget can change.
 * Retry every eighth matching failure. The active path separately detects loops. */
#define CHAIN_HISTORY 32
static int pathArc[CHAIN_HISTORY];
static double pathMargin[CHAIN_HISTORY];
static u32 failedChainKey[SZ * SZ], chainRetries;
static float failedChainMargin[SZ * SZ];

static int chainRepair(int q, double cum, int depth, double thr, int ni, int nj, int nk) {
    int x = perm[q], y = perm[q + 1], id = x * SZ + y;
    double margin = cum - thr;
    int remembered = depth;
#ifdef LOCAL
    /* Debug runs can request longer chains. Track only the stored prefix. */
    if (remembered > CHAIN_HISTORY) remembered = CHAIN_HISTORY;
#endif
    for (int j = 1; j < remembered; j++) {
        if (pathArc[j] == id && pathMargin[j] >= margin) return 0;
    }
#ifdef LOCAL
    if (depth < CHAIN_HISTORY)
#endif
    {
        pathArc[depth] = id;
        pathMargin[depth] = margin;
    }
    u32 key = (u32)(perm[q - 1] + 1) * 0x9e3779b1u ^ (u32)(perm[q + 2] + 1) * 0x85ebca6bu
            ^ (u32)(q >> 3) * 0xc2b2ae35u;
    key |= 1;
    if (depth > 0 && failedChainKey[id] == key && failedChainMargin[id] >= margin && (++chainRetries & 7)) return 0;
    int result = extendChain(q, cum, depth, thr, ni, nj, nk);
    if (!result) {
        failedChainKey[id] = key;
        failedChainMargin[id] = (float)margin;
    }
    return result;
}
/* One guided step of the annealing for the candidate edge x->y: one of the listed moves, or none, is drawn with
 * Boltzmann weights.  When none is drawn, a chain is tried that starts with the most promising listed exchange
 * (which may exceed the budget or lose) and is kept if its total gain ends above thr. */
/* A reversal joins the two selected endpoints and keeps both outside runs intact.
 * The cost delta sums the flipped pairwise token charges in one pass. */
static int tryReverse(int a,int b,double threshold){
    if(b<=a)return 0;
    int left=perm[a-1],first=perm[a],last=perm[b],right=perm[b+1];
    u32 old=W[left*SZ+first]+W[last*SZ+right],add=W[left*SZ+last]+W[first*SZ+right];
    ll g=(int)(add>>12)-(int)(old>>12),e=(int)(add&4095)-(int)(old&4095),dc=0;
    for(int p=a;p<=b;p++){
        int x=perm[p],dest=a+b-p;
        if(dest<lo[x] || dest>hi[x] || pos[lpAg[x]]>=a)return 0;
        if(p>a){
            int y=perm[p-1];old=W[y*SZ+x];add=W[x*SZ+y];
            g+=(int)(add>>12)-(int)(old>>12);e+=(int)(add&4095)-(int)(old&4095);
            /* Moving x before the earlier jobs replaces their output times its
             * price with its output times their prices. */
            dc+=(ll)(dOO[x]*(prefP[p-1]-prefP[a-1])-dPI[x]*(prefO[p-1]-prefO[a-1]));
        }
    }
    if(dc>slack || log1p(g/((double)(Qsum+curG)+1e-9))-2e-6*e-dc*invBe<=threshold)return 0;
    for(int i=a,j=b;i<j;i++,j--){int x=perm[i];perm[i]=perm[j];perm[j]=x;}
    ll previous=gRef;setState(perm);noteBest();if(gRef!=previous)bestEdges();
    return 1;
}

static int rowStep(int x, int y, double wxy, double thr) {
    int n, t, r;
    double best = -1e300;
    if(reciprocal){
        u32 z=(u32)rng();
        if((z&255)<100){
            int a=pos[x],b=pos[y];if(a>b){int t=a;a=b;b=t;}
            if((z&256)?tryReverse(a+1,b,thr):tryReverse(a,b-1,thr))return 1;
        }
    }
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
                if (cJ[t] == -4) { bswLight(cI[t], cK[t], cM[t], cC[t]); chCommit(); }
                else if (cJ[t] < 0) doSwap(cI[t], cK[t], cC[t]); else doExchange(cI[t], cJ[t], cK[t], cC[t]);
                return 1;
            }
        }
    }
    if (best < -1e299) return 0;         /* every listed move breaks the budget: a chain from here rarely gets back under it */
    gCum = 0; gBestTot = 1e300; gHave = 0; gNTop = 0; gOfThr = thr;   /* worth starting only if a second exchange can pass */
    gNoI = -1; gNoJ = -1; gNoK = -1;
    gCap = 1;
    for (t = 0; t < n; t++) {                 /* with windows, a chain may also start with a swap or a block swap */
        if (cJ[t] >= 0) {
            if (!(rcG > 0 && haveDual)) { float m = cE1[t] < cE2[t] ? cE1[t] : cE2[t]; if (cE3[t] < m) m = cE3[t]; if (cD[t] - (double)m + wMaxB <= gOfThr) continue; }
            chTake(cI[t], cJ[t], cK[t], cC[t], cD[t], cE1[t], cE2[t], cE3[t]);
        }
        else if (pcS && bswOn) chTakeSwap(cI[t], cK[t], cJ[t] == -4 ? cM[t] : 1, cC[t], cD[t]);
    }
    r = chFinish(0.0, 0, thr);
    if (r) chCommit();
    return r;
}

/* ------------------------------------------------------------------ tunables */
/* move kinds of the main annealing, thresholds out of 256:
 * [0,pRow) guided step, [pRow,pBlk) short block to another place, [pBlk,pSwp) swap, [pSwp,256) two random blocks */
static int pRow = 180, pBlk = 225, pSwp = 248;
#ifdef LOCAL
static int noExact = 0;
#else
#define noExact 0
#endif
static double cT0 = 0.5, cT1 = 0.008;    /* start / end temperature, in units of the typical |delta F| of a short move */
static double cT1m = 0.03;               /* end temperature of the main run when the probe run is too short to tell */
static int minCalls = 4000;              /* guided steps the probe run needs for that */
static double cTB0 = 0.05;               /* start temperature when the run continues from the assignment start */
static double fracP = 0.12;              /* share of the time for the probe run that calibrates the main search */
static int minNB = 40;                   /* smaller instances: several plain runs instead */
static double cLocW = 0.1;               /* "near" for the local candidate lists, as a fraction of N */
static double candStep = 0.025;          /* the local lists are rebuilt after this fraction of a run */
/* while only the cost is minimised: move kinds (thresholds out of 256: short block, swap, rest = two blocks),
 * temperatures relative to the typical move, first time slice and its growth */
static int cmBlock = 128, cmSwap = 224;
static double cmT0 = 1.0, cmT1 = 0.0003, cmSlice = 0.2, cmGrow = 2.0;
static unsigned short distTab[1024];
static const unsigned char sizeTab[16] = {1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 4, 5};

#ifdef LOCAL
/* development aid (CHECK=1): everything that is kept up to date step by step is compared with a fresh computation */
static int chkOn = 0;
static ull chkCount = 0;
static void selfCheck(void) {
    static int seen[SZ];
    ll G, E, C;
    int p, x, e, bad = 0;
    CLEAR(seen);
    for (p = 1; p <= N && !bad; p++) {
        x = perm[p];
        if (x < 0 || x >= N || seen[x] || pos[x] != p) { bad = 1; break; }
        seen[x] = 1;
        if (p < lo[x] || p > hi[x]) bad = 2;
        if (slL[p] != p - lo0[x] || slR[p] != hi0[x] - p) bad = 3;
        if (prefO[p] != prefO[p - 1] + dOO[x] || prefP[p] != prefP[p - 1] + dPI[x]) bad = 4;
    }
    if (!bad) {
        for (x = 0; x < N; x++) {
            int f = N + 1, l = 0;
            for (e = sStart[x]; e < sStart[x + 1]; e++) { int q = pos[sAdj[e]]; if (q < f) f = q; if (q <= pos[x]) bad = 5; }
            for (e = pStart[x]; e < pStart[x + 1]; e++) { int q = pos[pAdj[e]]; if (q > l) l = q; }
            if (pos[fsAg[x]] != f || pos[lpAg[x]] != l) bad = 6;
        }
        for (e = 0; e < M; e++) if (pos[eu[e]] >= pos[ev[e]]) bad = 7;
        fullEval(perm, &G, &E, &C);
        if (G != curG || E != curE || C != curCost) bad = 8;
        if (!costMode && slack != (double)(Bud - curCost)) bad = 9;
        if (!costMode && C > Bud) bad = 10;
        for (p = 0; p <= N; p++) if (ewf[p] != LW[perm[p] * SZ + perm[p + 1]]) bad = 11;
    }
    if (bad) { fprintf(stderr, "SELF-CHECK FAILED: %d\n", bad); exit(3); }
    chkCount++;
}
#endif
/* ---------- temperature band of the main run ----------
 * Every run counts, by progress (NBIN bins), how often a guided step changed the order.  After the probe run
 * fitAcc() replaces the counts by the closest non-increasing curve (pool adjacent violators) and progAt(a)
 * gives the progress at which it falls to the acceptance a.  The main run cools from the temperature where
 * the probe accepted aStart of the guided steps to the one where it accepted aEnd.
 * (Measured: a hot start, ASTART=1, is as good on unstructured matrices, 0.5 % worse where teams of agents fit
 * together and nothing else constrains them - the safe start already has the right large-scale order there -
 * and 0.6 % better where such teams or a metric meet precedence constraints.  The cold start stays.) */
#define NBIN 40
static int aN[NBIN], aA[NBIN], aBin;
#ifdef LOCAL
static double fSum[NBIN], tBin[NBIN]; static int fCnt[NBIN];   /* mean F and temperature per bin of the last run */
static int trOn = 0;
#endif
static double aStart = 0.3, aEnd = 0.01; /* acceptance of guided steps at the start / end of the main run */
static double t0Min = 0.1, t1Max = 0.08; /* limits for the two temperatures, in the units of cT0 */
static double qFr = 0.04, qRat = 0.2;    /* final quench from the best order: share of the time, temperature ratio */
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
static int verify(const int *p);
#define BANK 512
#define BUCKETS 2048
static unsigned short routes[BANK][SZ], ancestry[SZ][BANK];
static int samples, cursor;
static ull salt[SZ], hashes[BANK], keys[BUCKETS];
static int heads[BUCKETS], links[BANK], groups[BANK], ages[BUCKETS];
static int uniqueLast[SZ], edgeSource[SZ], edgeEpoch[SZ], edgeChoice[SZ];
static double values[2][BANK], tokens[BANK], edgeValue[SZ];
static int generation, joinEpoch;
static void sampleOrder(const int *order) {
    int slot=cursor++%(BANK-1); /* Reserve the last slot for the incumbent. */
    if(samples<BANK-1)samples++;
    for(int t=0;t<N;t++) routes[slot][t]=(unsigned short)order[t+1];
}
static void combineOrders(double until) {
    /* A layer groups equal prefix sets. Among prefixes ending at the same
       agent only the best linearized value can improve a given continuation.
       ancestry[t][i] identifies the chosen predecessor for route i at step t. */
    if(!samples)return;
    for(int t=0;t<N;t++) routes[samples][t]=(unsigned short)bestPerm[t+1];
    int count=samples+1;
    for(int x=0;x<N;x++){
        ull z=(ull)(x+1)*0x9e3779b97f4a7c15ULL;
        z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
        z=(z^(z>>27))*0x94d049bb133111ebULL;
        salt[x]=z^(z>>31);
    }
    for(int i=0;i<count;i++){hashes[i]=0;tokens[i]=L0;values[0][i]=0;}
    int layer=0;
    for(int t=0;t<N;t++,layer^=1){
        if(!(t&7) && elapsed()>=until)return;
        ++generation;
        int num=0;
        for(int i=0;i<count;i++){
            ull h=hashes[i];
            unsigned b=(unsigned)(h>>41)&(BUCKETS-1);
            while(ages[b]==generation && keys[b]!=h)b=(b+1)&(BUCKETS-1);
            if(ages[b]!=generation){ages[b]=generation;keys[b]=h;heads[b]=-1;groups[num++]=b;}
            links[i]=heads[b];heads[b]=i;
        }
        for(int h=0;h<num;h++){
            int i=heads[groups[h]];
            if(links[i]<0){
                int x=routes[i][t],last=t?routes[i][t-1]:N;
                values[layer^1][i]=values[layer][i]+LW[last*SZ+x]-tokens[i]*dPI[x]*invBe;
                ancestry[t][i]=(unsigned short)i;
                continue;
            }
            int n=0;
            ++joinEpoch;
            for(int j=i;j>=0;j=links[j]){
                int last=t?routes[j][t-1]:N;
                if(edgeEpoch[last]!=joinEpoch){edgeEpoch[last]=joinEpoch;uniqueLast[n++]=last;edgeSource[last]=j;}
                else if(values[layer][j]>values[layer][edgeSource[last]])edgeSource[last]=j;
            }
            ++joinEpoch;
            for(int j=i;j>=0;j=links[j]){
                int x=routes[j][t];
                if(edgeEpoch[x]!=joinEpoch){
                    edgeEpoch[x]=joinEpoch;
                    double best=-1e100;int parent=i;
                    for(int k=0;k<n;k++){
                        int last=uniqueLast[k],p=edgeSource[last];
                        double v=values[layer][p]+LW[last*SZ+x];
                        if(v>best){best=v;parent=p;}
                    }
                    edgeValue[x]=best-tokens[j]*dPI[x]*invBe;edgeChoice[x]=parent;
                }
                values[layer^1][j]=edgeValue[x];ancestry[t][j]=(unsigned short)edgeChoice[x];
            }
        }
        for(int i=0;i<count;i++){int x=routes[i][t];tokens[i]+=dOO[x];hashes[i]^=salt[x];}
    }
    /* A linearized winner can exceed the budget. Prefixes with another
     * last job have different cost and gain, so score each terminal job. */
    unsigned char checked[SZ]={0};
    int trial[SZ+2];
    trial[0]=trial[N+1]=N;
    for(int i=0;i<count;i++){
        int last=routes[i][N-1],pick=i;
        if(checked[last])continue;
        checked[last]=1;
        for(int t=N-1;t>=0;t--){trial[t+1]=routes[pick][t];pick=ancestry[t][pick];}
        ll gain,risk,cost;fullEval(trial,&gain,&risk,&cost);
        double f=objective(gain,risk,cost);
        if(cost<=Bud && f>bestF && verify(trial)){copyOrder(bestPerm,trial);bestF=f;}
    }
}

/* A directed pair has its own cache slot. Remember its four adjacent jobs
 * and approximate separation so moves elsewhere need not invalidate the slot. */
static u32 rejected[SZ][SZ];
static float blockedThreshold[SZ][SZ];
static inline u32 routeSignature(int x, int y) {
    int p = pos[x], q = pos[y];
    u32 h = (u32)(perm[p - 1] + 1) * 0x9e3779b1u ^ (u32)(perm[p + 1] + 1) * 0x85ebca6bu;
    h ^= (u32)(perm[q - 1] + 1) * 0xc2b2ae35u ^ (u32)(perm[q + 1] + 1) * 0x27d4eb2fu;
    h ^= (u32)((p - q + SZ) >> 4) * 0x165667b1u;
    return h | 1u;
}
/* Use related successor and predecessor candidates to nominate destination
 * ranks for displaced jobs. Move the job at each rank to the next selected rank.
 * Separated ranks have disjoint incoming and outgoing arcs. */
static int slotTarget(int x,u32 bits){
    if(bits&1){
        if(!nCandP[x])return 0;
        int y=candP[x][rnd32(bits*2654435761u,nCandP[x])];return pos[y]+1;
    }
    if(!nCandS[x])return 0;
    int y=candS[x][rnd32(bits*2654435761u,nCandS[x])];return pos[y]-1;
}
static double cycleValue(const int *r,int n,ll *charge){
    double delta=0,c=0,od[5],pd[5];
    for(int i=0;i<n;i++){
        int p=r[i],x=perm[r[i?i-1:n-1]],y=perm[p];
        if(p<lo[x] || p>hi[x])return -1e90;
        int l=perm[p-1],h=perm[p+1];
        delta+=(double)LW[l*SZ+x]+LW[x*SZ+h]-ewf[p-1]-ewf[p];
        od[i]=dOO[x]-dOO[y];pd[i]=dPI[x]-dPI[y];
        c+=pd[i]*prefO[p-1]+od[i]*(prefP[N]-prefP[p]);
    }
    /* Account for pairs whose output and input prices both change. */
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(r[i]<r[j])c+=od[i]*pd[j];
    *charge=(ll)c;return c<=slack?delta-c*invBe:-1e90;
}
static int cycleAllowed(const int *r,int n){
    for(int i=0;i<n;i++){
        int x=perm[r[i]],dest=r[(i+1)%n];
        for(int e=pStart[x];e<pStart[x+1];e++){
            int p=pos[pAdj[e]];
            for(int j=0;j<n;j++)if(r[j]==p){p=r[(j+1)%n];break;}
            if(p>=dest)return 0;
        }
        for(int e=sStart[x];e<sStart[x+1];e++){
            int p=pos[sAdj[e]];
            for(int j=0;j<n;j++)if(r[j]==p){p=r[(j+1)%n];break;}
            if(p<=dest)return 0;
        }
    }
    return 1;
}
static int extendSlots(int *r,int n,int maxDepth,int width,double threshold){
    int x=perm[r[n-1]];
    for(int t=0;t<width;t++){
        int p=slotTarget(x,(u32)rng());if(p<1 || p>N || p<lo[x] || p>hi[x])continue;
        int j=0;while(j<n && abs(p-r[j])>1)j++;if(j<n)continue;
        r[n]=p;
        if(n>=2){
            ll charge=0;
            if(cycleValue(r,n+1,&charge)>threshold && (!hasPrec || cycleAllowed(r,n+1))){
                int trial[SZ+2];copyOrder(trial,perm);
                for(j=0;j<=n;j++)trial[r[(j+1)%(n+1)]]=perm[r[j]];
                ll gain,risk,cost;fullEval(trial,&gain,&risk,&cost);
                if(cost<=Bud && objective(gain,risk,cost)-curF-charge*(invBe-invB)>threshold){
                    ll old=gRef;setState(trial);noteBest();if(old!=gRef)bestEdges();return 1;
                }
            }
        }
        if(n+1<maxDepth && extendSlots(r,n+1,maxDepth,width,threshold))return 1;
    }
    return 0;
}

static int collect;
static void anneal(double tStart, double tEnd, double T0, double T1) {
    double logRatio = log(T1 / T0), nextCand = 0.0, nextGlob = 0.0;
    ull it = 0;
    int maxLen = N / 2 < 40 ? N / 2 : 40;
    int tRow = costMode ? 0 : pRow, tBlk = costMode ? cmBlock : pBlk, tSwp = costMode ? cmSwap : pSwp;
    double nextSample=0;
    curT = T0;
    if (N < 2) return;
    CLEAR(aN); CLEAR(aA); aBin = 0;
#ifdef LOCAL
    CLEAR(fSum); CLEAR(fCnt);
#endif
    for (;;) {
        ull r1, r2;
        u32 a1, a2, b1, b2;
        int type;
        if ((it & 255) == 0) {
            double now = elapsed(), pr;
#ifdef LOCAL
            if (chkOn) selfCheck();
#endif
            if (now >= tEnd) break;
            pr = (now - tStart) / (tEnd - tStart);
            curT = T0 * exp(logRatio * pr);
            aBin = (int)(pr * NBIN);
            if (aBin >= NBIN) aBin = NBIN - 1;
            if (aBin < 0) aBin = 0;
#ifdef LOCAL
            fSum[aBin] += curF; fCnt[aBin]++; tBin[aBin] = curT;
#endif
            if(collect && pr>=nextSample) {
                int saveBest = (cursor & 3) == 0;
                if (pr >= (collect == 1 ? 0.25 : 0.0) && (curF > bestF - 0.020 || saveBest))
                    sampleOrder(saveBest ? bestPerm : perm);
                nextSample=pr+(collect==1?0.74/(BANK-1):0.008);
            }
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
#ifdef LOCAL
        gIter += 2;
#endif
        r1 = rng(); r2 = rng();
        a1 = (u32)r1; a2 = (u32)(r1 >> 32); b1 = (u32)r2; b2 = (u32)(r2 >> 32);
        type = (int)(a1 & 255); a1 >>= 8;
        if (type < tRow) {
            int x, y, t;
            double w;
            int pivot=rnd32(a2,N);
            if(hasPrec && collect && (a1&1023)<36){
                int ranks[5]={pos[pivot]};
                if(extendSlots(ranks,1,4,2,0.85*curT*logTab[b2>>20]))continue;
            }
            /* An arc with a low reduced value is expensive relative to its
             * assignment alternatives. Try repairing one of its endpoints. */
            if (((a1>>2)&255)<(reciprocal?48:150) && !costMode) {
                int p=pos[pivot]-(int)(!(a1&1));
                double weakness=ewf[p]+(haveDual?sdu[perm[p]]+sdv[perm[p+1]]:0);
                u32 bits=b2;
                for (int k=1;k<3;k++) {
                    bits=bits*1664525u+1013904223u;
                    int q=rnd32(bits,N-1)+1;
                    double score=ewf[q]+(haveDual?sdu[perm[q]]+sdv[perm[q+1]]:0);
                    if(score<weakness){weakness=score;pivot=(a1&1)?perm[q]:perm[q+1];}
                }
            }
            if (a1 & 1) {
                x = pivot;
                if (!nCandS[x]) continue;
                t = rnd32(b1, nCandS[x]); y = candS[x][t]; w = (double)candSW[x][t];
            } else {
                y = pivot;
                if (!nCandP[y]) continue;
                t = rnd32(b1, nCandP[y]); x = candP[y][t]; w = (double)candPW[y][t];
            }
            if (pos[y] != pos[x] + 1) {
                u32 key = routeSignature(x, y);
                double threshold = curT * logTab[b2 >> 20];
                /* Retry more often when the new draw can accept a larger loss.
                 * Use low random bits disjoint from the threshold draw. */
                if (collect && rejected[x][y] == key && (b2 & 255) < 252 &&
                    (threshold >= blockedThreshold[x][y] || (a2 & 255) < 120)) continue;
                aN[aBin]++;
                int success = rowStep(x, y, w, threshold);
                aA[aBin] += success;
                if (rejected[x][y] != key || threshold < blockedThreshold[x][y])
                    blockedThreshold[x][y] = (float)threshold;
                rejected[x][y] = success ? 0 : key;
            }
        } else if (type < tBlk) {
            /* move a short block to a near or a random place */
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


/* typical |delta F| of a valid short move at the current state: sets the temperature scale */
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

/* ------------------------------------------------------------------ construction */
/* earliest deadline first: a permutation that respects precedence and windows whenever one exists */
static void edfOrder(int *ord) {
    static int done[SZ], need[SZ];
    int t, x, e;
    CLEAR(done);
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

/* Can the agents that are not placed yet still be put on positions t0..N ?
 * The tightened windows are consistent with the precedence order (a predecessor is released earlier and is due
 * earlier), so "earliest deadline first" on the windows alone decides it exactly.  O(N log N). */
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
    ll l = (ll)OO[x] * PI[y], r = (ll)OO[y] * PI[x];            /* O_x / pin_x  against  O_y / pin_y */
    return l != r ? (l < r ? -1 : 1) : (x < y ? -1 : (x > y));
}
/* cheapest-first construction: at every position take the agent with the smallest O/pin that can stand there
 * without making the rest impossible */
static void smithOrder(int *ord) {
    static char placed[SZ];
    static int need[SZ], bySmith[SZ];
    int t, x, e, i;
    CLEAR(placed);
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

/* cost only: move single elements to their best place until nothing improves */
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
    copyOrder(tmpBuf, perm);
    setState(tmpBuf);
}

/* cost only: the best arrangement of the k agents on positions s..s+k-1, by DP over subsets.
 * Everything outside the segment stays, so only the pairs inside it count:
 * putting agent j after the set "mask" costs pin_j * (sum of O over mask). */
#define KW 12                            /* segment length: 2^KW subsets */
static unsigned char segPc[1 << KW], segLow[1 << KW];       /* number of bits / lowest bit of a subset */
static int segK = KW, segStride = 3;
static int segBest(int s, int k) {
    static ll dp[1 << KW], so[1 << KW];
    static unsigned char par[1 << KW];
    int el[KW], pm[KW], nel[KW], full = (1 << k) - 1, mask, t, e;
    ll cur = 0, acc = 0;
    const ll INF = (ll)4e18;
#ifdef LOCAL
    gIter += (ull)(((1 << k) * k) / 48);
#endif
    for (t = 0; t < k; t++) {
        int x = perm[s + t];
        el[t] = x; pm[t] = 0;
        cur += (ll)PI[x] * acc; acc += OO[x];
    }
    for (t = 0; t < k; t++)
        for (e = pStart[el[t]]; e < pStart[el[t] + 1]; e++) {
            int q = pos[pAdj[e]];
            if (q >= s) pm[t] |= 1 << (q - s);          /* a predecessor is never behind its successor */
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
/* slide the segment over the whole order until no segment can be improved */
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
    copyOrder(tmpBuf, perm);
    setState(tmpBuf);
}

/* N <= 10: try every order */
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

/* N <= 20: the cheapest order by DP over subsets (the cost of a step depends only on the set placed before it) */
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

/* ---------- assignment problem (Hungarian algorithm): its dual values rank the candidate pairs ---------- */
static int hungarian(int n, const double *cost, int *colOfRow) {
    /* minimises; cost is (n+1) x (n+1), 1-based; n <= SZ */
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
            const double *row = cost + i0*(n+1);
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
/* every agent gets one successor (a dummy node closes the path) at the best total of value - penalty */
static void assignDuals(double lam) {
    int n = N + 1, i, j;
    double *cost = (double *)malloc(sizeof(double) * (n+1) * (n+1));
    static int col[SZ + 2];
    const double BIG = 1e6;
    if (!cost) return;
    /* node index 0..N-1 = agents, N = dummy; rows/cols are index + 1 */
    for (i = 0; i <= N; i++) for (j = 0; j <= N; j++) {
        double c;
        if (i == N && j == N) c = BIG;
        else if (i == N) c = (lo[j] <= 1 && pStart[j + 1] == pStart[j]) ? 0.0 : BIG;
        else if (j == N) c = (hi[i] >= N && sStart[i + 1] == sStart[i]) ? 0.0 : BIG;
        else c = getBit(canF[i], j) ? -(arcValue(W[i * SZ + j],lam)) + (muD * (double)penF[i * SZ + j] < 1e3 ? muD * (double)penF[i * SZ + j] : 1e3) : BIG;
        cost[(i+1)*(n+1)+j+1] = c;
    }
    hungarian(n, cost, col);
    haveDual = 1; lamD = lam;
    for (j = 1; j <= n; j++) { du[j] = hu[j]; dv[j] = hv[j]; }
    free(cost);
}

/* check against the original input */
static int verify(const int *p) {
    static int ps[SZ], seen[SZ];
    int k, i;
    ll G, E, C;
    CLEAR(seen);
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


/* ---- exact re-arrangement with bounded moves (Balas and Simonetti) ----
 * Among all orders in which the agent now at place i stays before the agent now at place j whenever i + K <= j,
 * the best one is found by a dynamic programme over the places.  A state is the set of agents placed so far (it differs
 * from "the first t agents of the present order" only inside a band of 2K-1 places: a bit mask) and the last agent.
 * Windows and precedence are checked exactly and the cost is exact (the tokens so far follow from the set); the gain
 * is linearised as in the annealing.  Layers with more than bsBeam states are cut to the best ones (the state of the
 * present order is exempt from the score cutoff), so larger bands use beam search. */
#ifndef BSW
#define BSW 8192
#endif
#define BS BSW
#define BHS (4*BSW)
static int bsBeam = 2048, bsK0 = 8, bsStep = 4, bsOn = -1, bsKmax = 28;
static double bsRes = 0.015;
static double bsFrac = 0.06, bsOrdThr = 0.8, ordShare;
static ull bKey[2][BS], bPM[SZ + 2];
static double bVal[2][BS];
static int bHt[BHS], bHst[BHS], bStamp, bsCut;
static u32 *bBk;
static int bsOrd[SZ + 2];
#ifdef LOCAL
static int bsPasses, bsGains, bsMaxSt; static double bsGainF, bsTime;
#endif

static int bsPass(int K, double tLim) {
    int W = 2 * K - 1, t, s, cur = 0, cnt = 1, base = 0, b, e;
    ull full = (1ULL << W) - 1;
    if (!bBk) { bBk = (u32 *)malloc(sizeof(u32) * (size_t)(N + 1) * BS); if (!bBk) return 0; }
    for (b = 1; b <= N; b++) {
        int x = perm[b];
        ull m = 0;
        for (e = pStart[x]; e < pStart[x + 1]; e++) { int d = b - pos[pAdj[e]]; if (d <= W) m |= 1ULL << (W - d); }
        bPM[b] = m;
    }
    bKey[0][0] = (((1ULL << K) - 1) << 6) | 63; bVal[0][0] = 0;
    bsCut = 0;
    for (t = 0; t < N; t++) {
        int b0 = t - K + 1, nx = cur ^ 1, nc = 0, nb = -1;
        double thr = -1e300;
        u32 *bk = bBk + (size_t)(t + 1) * BS;
        if ((t & 3) == 0 && elapsed() > tLim) break;
        if (cnt > bsBeam) {
            int hist[64], k;
            double vLo = 1e300, vHi = -1e300, sc;
            for (s = 0; s < cnt; s++) { if (bVal[cur][s] < vLo) vLo = bVal[cur][s]; if (bVal[cur][s] > vHi) vHi = bVal[cur][s]; }
            CLEAR(hist); sc = 63.999 / (vHi - vLo + 1e-300);
            for (s = 0; s < cnt; s++) hist[(int)((bVal[cur][s] - vLo) * sc)]++;
            for (k = 63, s = 0; k > 0 && s + hist[k] < bsBeam; k--) s += hist[k];
            thr = vLo + (double)k / sc; bsCut = 1;
        }
#ifdef LOCAL
        if (cnt > bsMaxSt) bsMaxSt = cnt;
#endif
        bStamp++;
        for (s = 0; s < cnt; s++) {
            double v = bVal[cur][s], skippedO = 0, skippedP = 0;
            int previous = N, first = N;
            ull k0, mask, fr;
            int lb, la, z, rmax;
            if (v < thr && s != base) continue;
            k0 = bKey[cur][s]; mask = k0 >> 6; lb = (int)(k0 & 63); la = lb == 63 ? N : perm[b0 + lb - 1];
            z = __builtin_ctzll(~mask); rmax = z ? z + K - 1 : 0;
            for (fr = (~mask & full) | (1ULL << W); fr; fr &= fr - 1) {
                int r = __builtin_ctzll(fr), x, i;
                ull need, nk;
                double nv;
                u32 h;
                if (r > rmax) break;
                b = b0 + r;
                if (b < 1) continue;
                if (b > N) break;
                x = perm[b];
                /* The suffix keeps its reference order. Moving x to its front
                 * changes three arcs and the token charges between x and
                 * the skipped jobs. At a fixed (mask,last) this is equivalent
                 * to ranking prefixes, and across masks it accounts for all
                 * remaining jobs before pruning the beam. */
                nv = v;
                if (previous != N) {
                    ull suffixBits = (fr & (fr-1)) | (1ULL << (W+1));
                    int nextPos = b0 + __builtin_ctzll(suffixBits), next = nextPos > N ? N : perm[nextPos];
                    nv += (double)LW[la*SZ+x] + LW[x*SZ+first] + LW[previous*SZ+next]
                        - LW[la*SZ+first] - LW[previous*SZ+x] - LW[x*SZ+next]
                        - (dOO[x]*skippedP - dPI[x]*skippedO)*invBe;
                } else first=x;
                previous=x; skippedO+=dOO[x]; skippedP+=dPI[x];
                if (t + 1 < lo[x] || t + 1 > hi[x]) continue;
                need = bPM[b] >> (W - r);
                if ((mask & need) != need) continue;
                nk = (((mask | (1ULL << r)) >> 1) << 6) | (ull)r;
                h = (u32)((nk * 0x9E3779B97F4A7C15ULL) >> 40) & (BHS - 1);
                while (bHst[h] == bStamp && bKey[nx][bHt[h]] != nk) h = (h + 1) & (BHS - 1);
                if (bHst[h] != bStamp) {
                    if (nc == BS) continue;
                    bHst[h] = bStamp; bHt[h] = i = nc++;
                    bKey[nx][i] = nk; bVal[nx][i] = nv; bk[i] = (u32)s << 6 | (u32)r;
                } else { i = bHt[h]; if (nv > bVal[nx][i]) { bVal[nx][i] = nv; bk[i] = (u32)s << 6 | (u32)r; } }
                if (s == base && b == t + 1) nb = i;
            }
        }
        if (!nc) return 0;
        cur = nx; cnt = nc; base = nb;
    }
    /* A partially explored layer can still contain profitable complete orders.
     * All unplaced jobs keep their reference order. Verify the suffix windows,
     * the token budget and the nonlinear gain before accepting it. */
    if (!t) return 0;
    for (int trial=0; trial<6 && trial<cnt; trial++) {
        int used[SZ] = {0}, end=t;
        for (s=0, b=1; b<cnt; b++) if (bVal[cur][b]>bVal[cur][s]) s=b;
        if (bVal[cur][s] <= 1e-13) return 0;
        bVal[cur][s]=-1e300;
        for (b=t; b>=1; b--) {
            u32 w=bBk[(size_t)b*BS+s];
            int rank=b-K+(int)(w&63);
            bsOrd[b]=perm[rank]; used[rank]=1; s=(int)(w>>6);
        }
        for (b=1; b<=N; b++) if (!used[b]) bsOrd[++end]=perm[b];
        bsOrd[0]=bsOrd[N+1]=N;
        ll G,E,C;
        fullEval(bsOrd,&G,&E,&C);
        double gain=objective(G,E,C)-objective(curG,curE,curCost);
        if (gain <= 1e-12 || C>Bud || !verify(bsOrd)) continue;
#ifdef LOCAL
        bsGains++; bsGainF+=gain;
#endif
        setState(bsOrd); noteBest(); return 1;
    }
    return 0;
}
/* passes with growing K until the time is up; a larger K is tried while passes still gain or the layers are not cut */
static void bsPolish(double tLim) {
    int K = bsK0, gained = 0;
#ifdef LOCAL
    double t0 = elapsed();
#endif
    while (K <= bsKmax && elapsed() < tLim) {
#ifdef LOCAL
        bsPasses++;
#endif
        if (bsPass(K, tLim)) { gained = 1; continue; }
        if (bsCut && !gained) break;
        K += bsStep; gained = 0;
    }
#ifdef LOCAL
    bsTime += elapsed() - t0;
#endif
}

/* Reorder a short interval. A Hamilton path is also an assignment: its
 * reduced edge costs are nonnegative and the sum of its dual potentials
 * is constant. For token cost, charge only inversions above the cheapest
 * orientation of each unordered pair; mandatory orientations are fixed.
 * Concavity of log makes the linearized gain an upper bound. Branch
 * ordering and memoization use that surrogate. Retain a completed
 * order only if its exact score rises and all constraints hold. */
#define BN 28
static int windowStart, jobs, path[BN], choices[BN+1][BN+1], incoming[BN+1][BN+1], loDepth[BN], hiDepth[BN];
static u32 required[BN];
static int cutPos[BN+1];
static int fragmentLen[BN];
static double edgeLoss[BN+1][BN+1], limitLoss, baseLoss, sliceEnd;
static ll inversion[BN][BN], inversionBudget;
static int gainEdge[BN+1][BN+1];
static double fixedQuality, windowLambda;
static int allFit;
static u32 overdue[SZ+1];
static ull memoKey[8192];
static double memoLoss[8192];
static ll memoInversions[8192];
static int memoGain[8192];
static int visits, finished;

static void searchWindow(int last, u32 remaining, int depth,int offset,double spent, ll inv, int gain) {
    if (spent >= limitLoss || inv > inversionBudget || finished || (remaining & overdue[offset])) return;
    if ((++visits&127)==0 && elapsed()>=sliceEnd) { finished=1; return; }
    if (!remaining) {
        spent+=edgeLoss[last][jobs];
        if (spent<limitLoss) {
            int trial[SZ+2]; ll g,e,c;
            copyOrder(trial, perm);
            int dst = windowStart;
            for (int i = 0; i < jobs; i++) {
                int j = path[i], len = fragmentLen[j];
                memcpy(trial + dst, perm + cutPos[j], len * sizeof(int));
                dst += len;
            }
            fullEval(trial,&g,&e,&c);
            double f=objective(g,e,c);
            if (f>bestF && c<=Bud && verify(trial)) {
                bestF = f;
                copyOrder(bestPerm, trial);
                limitLoss = baseLoss - (f - curF);
            }
        }
        return;
    }
    ull key=((ull)remaining<<5)+last+1;
    int h=(int)((key*0x9E3779B97F4A7C15ULL)>>51);
    if (memoKey[h] == key && (allFit || inv >= memoInversions[h])) {
        int dg = memoGain[h] - gain;
        /* Two prefixes at (remaining,last) have identical suffix costs.
         * Concavity bounds the smaller of the possible log-quality gains
         * by dg / finalQuality at the appropriate extreme. */
        double maxQ = fixedQuality + memoGain[h];
        if (dg > 0) maxQ += 100000.0 * (jobs - depth + 1);
        double penalty = (memoLoss[h] - spent) + windowLambda * dg;
        if ((dg == 0 && spent >= memoLoss[h]) ||
            (maxQ > 0 && penalty + 1e-12 <= dg / maxQ)) return;
    }
    memoKey[h]=key; memoLoss[h]=spent; memoInversions[h]=inv; memoGain[h]=gain;
    u32 dest=remaining|(1u<<jobs);
    double bound=spent;
    for (u32 rows=remaining|(1u<<last);rows;rows&=rows-1) {
        int u=__builtin_ctz(rows), k=0;
        while (!(dest&(1u<<choices[u][k]))) k++;
        bound+=edgeLoss[u][choices[u][k]];
        if (bound>=limitLoss) return;
    }
    /* Every remaining destination also needs an incoming arc. */
    double colBound = spent;
    u32 rows=remaining|(1u<<last);
    for (u32 cols = dest; cols; cols &= cols - 1) {
        int x = __builtin_ctz(cols), q = 0;
        while (!(rows&(1u<<incoming[x][q]))) q++;
        colBound += edgeLoss[incoming[x][q]][x];
        if (colBound >= limitLoss) return;
    }
    for (int t=0;t<=jobs;t++) {
        int x=choices[last][t];
        double v=spent+edgeLoss[last][x];
        if (v>=limitLoss) break;
        if (!(remaining&(1u<<x)) || (remaining&required[x]) || offset<loDepth[x] || offset>hiDepth[x]) continue;
        u32 rest=remaining^(1u<<x);
        ll charge=0;
        for (u32 m=rest;m;m&=m-1) charge+=inversion[x][__builtin_ctz(m)];
        path[depth] = x;
        searchWindow(x, rest, depth + 1, offset + fragmentLen[x], v + charge*invB, inv + charge, gain + gainEdge[last][x]);
    }
}

/* The nodes of this subproblem are consecutive fragments. Every internal
 * arc is fixed. A fragment's output and input price are sums over its jobs.
 * Its first position must satisfy the window of every job at its offset. */
static void refineFragments(int n, double end) {
    double cost[(BN+2)*(BN+2)], lam = 1.0 / ((double)(Qsum + curG) + 1e-9);
    int col[BN+2], head[BN+1], tail[BN+1], owner[SZ+2];
    ll outputs[BN], prices[BN];
    int start = cutPos[0];
    windowStart = start; jobs = n; sliceEnd = end;
    for (int i = 0; i < n; i++) {
        int a = cutPos[i], b = cutPos[i+1];
        head[i] = perm[a]; tail[i] = perm[b-1]; fragmentLen[i] = b-a;
        outputs[i] = prefO[b-1]-prefO[a-1]; prices[i] = prefP[b-1]-prefP[a-1];
        loDepth[i] = 0; hiDepth[i] = N; required[i] = 0;
        for (int p = a; p < b; p++) {
            int x = perm[p], offset = start + p-a;
            if (lo[x]-offset > loDepth[i]) loDepth[i] = lo[x]-offset;
            if (hi[x]-offset < hiDepth[i]) hiDepth[i] = hi[x]-offset;
            owner[p] = i;
            for (int e = pStart[x]; e < pStart[x+1]; e++) {
                int q = pos[pAdj[e]];
                if (q >= start && q < a) required[i] |= 1u << owner[q];
            }
        }
        for (int j = 0; j < i; j++)
            if (required[i] & (1u << j)) required[i] |= required[j];
    }
    tail[n] = perm[start-1]; head[n] = perm[cutPos[n]];
    for (int i=0;i<=n;i++) {
        int x=tail[i];

        for (int j=0;j<=n;j++) {
            int y=head[j]; u32 w=W[x*SZ+y];
            gainEdge[i][j]=(int)(w>>12);
            double c=-arcValue(w,lam);
            if (i==j || (x!=N && y!=N && !getBit(canF[x],y))) c=1e4;
            cost[(i+1)*(n+2)+j+1]=c;
            if (i<n && j<n) {
                ll d = outputs[i]*prices[j] - outputs[j]*prices[i];
                inversion[i][j]=d > 0 && !(required[j] & (1u << i)) && hiDepth[i] >= loDepth[j] + fragmentLen[j] ? d : 0;
            }
        }
    }
    hungarian(n+1,cost,col);
    for (int i=0;i<=n;i++) for (int j=0;j<=n;j++) {
        double d=cost[(i+1)*(n+2)+j+1]-hu[i+1]-hv[j+1];
        edgeLoss[i][j]=d>0?d:0;
        int t=j;
        while (t && edgeLoss[i][choices[i][t-1]]>edgeLoss[i][j]) {
            choices[i][t]=choices[i][t-1]; t--;
        }
        choices[i][t]=j;
    }
    for (int j=0;j<=n;j++) for (int i=0;i<=n;i++) {
        int t=i;
        while(t && edgeLoss[incoming[j][t-1]][j]>edgeLoss[i][j]){
            incoming[j][t]=incoming[j][t-1];t--;
        }
        incoming[j][t]=i;
    }
    limitLoss=edgeLoss[n][0]+edgeLoss[n-1][n];
    ll startInv=0;
    for (int i=0;i<n;i++) {
        if (i) limitLoss+=edgeLoss[i-1][i];
        for (int j=i+1;j<n;j++) startInv+=inversion[i][j];
    }
    limitLoss += (double)startInv * invB;
    baseLoss = limitLoss;
    /* The rest of the route has fixed token cost for this window. */
    inversionBudget = startInv + (Bud - curCost);
    fixedQuality = (double)(Qsum + curG) + 1e-9 - gainEdge[n][0] - gainEdge[n-1][n];
    windowLambda = lam;
    ll worst = 0;
    for (int i=0;i<n;i++) {
        if(i)fixedQuality -= gainEdge[i-1][i];
        for(int j=0;j<i;j++)worst += inversion[i][j] + inversion[j][i];
    }
    allFit = worst <= inversionBudget;
    int width = cutPos[n] - start;
    memset(overdue, 0, (width+1)*sizeof(*overdue));
    for(int i=0;i<n;i++)if(hiDepth[i]<width)overdue[hiDepth[i]+1] |= 1u<<i;
    for(int i=1;i<=width;i++)overdue[i] |= overdue[i-1];
    CLEAR(memoKey); visits=finished=0;
    searchWindow(n,(1u<<n)-1,0,0,0,0,0);
}

static void refineWindow(int start, int n, double end) {
    for (int i = 0; i <= n; i++) cutPos[i] = start+i;
    refineFragments(n, end);
}

/* Cut preferentially where saved routes disagree or the current arc has
 * a poor reduced value. Explore the order of the fragments from the best
 * known complete route. Each short slice can return an improved route. */
static void groupSearch(double end) {
    int bag[SZ], next[SZ], votes[SZ];
    for (int it = 0; elapsed() < end; it++) {
        int n = 10 + it % 9;
        if (n > N) n = N;
        int span = n + 2 + rnd32((u32)rng(), 35);
        if (span > N) span = N;
        int a = 1 + rnd32((u32)rng(), N-span+1), b = a+span;
        setState(bestPerm);
        memset(votes+a, 0, span*sizeof(int));
        for (int h = 0; samples && h < 4; h++) {
            const unsigned short *route = routes[rnd32((u32)rng(), samples)];
            for (int p = 1; p < N; p++) next[route[p-1]] = route[p];
            next[route[N-1]] = N;
            for (int p = a+1; p < b; p++) votes[p] += next[perm[p-1]] != perm[p];
        }
        cutPos[0] = a; cutPos[n] = b;
        int live = 0;
        for (int p = a+1; p < b; p++) bag[live++] = p;
        for (int j = 1; j < n; j++) {
            int pick = 0;
            double best = -1e90;
            for (int t = 0; t < 4; t++) {
                int idx = rnd32((u32)rng(), live), p = bag[idx];
                double value = (double)votes[p]/N - ewf[p-1];
                if (haveDual) value -= sdu[perm[p-1]] + sdv[perm[p]];
                if (value > best) { best = value; pick = idx; }
            }
            int p = bag[pick], k = j;
            bag[pick] = bag[--live];
            while (p < cutPos[k-1]) { cutPos[k] = cutPos[k-1]; k--; }
            cutPos[k] = p;
        }
        double stop = elapsed() + 0.0003;
        refineFragments(n, stop < end ? stop : end);
    }
}

/* Each maximal run of shared arcs stays intact. A common prefix ends at p
 * exactly when the first p incumbent jobs have maximum donor rank p.
 * Consecutive common prefixes therefore delimit the same set in both orders.
 * Two optional boundary jobs let the exact search also change the joins. */
static void refineDisagreements(double end){
    if(!samples)return;
    int rank[SZ],next[SZ],boundary[SZ+2];
    int offset=rnd32((u32)rng(),samples),stride=samples%37?37:1;
    ull seen[1024]={0};
    setState(bestPerm);
    for(int pass=0;pass<samples && elapsed()<end;pass++){
        const unsigned short *donor=routes[(offset+pass*stride)%samples];
        for(int j=0;j<N;j++){
            rank[donor[j]]=j+1;
            next[donor[j]]=j+1<N?donor[j+1]:N;
        }
        int first=1,furthest=0,cuts=0;
        boundary[0]=1;
        for(int p=1;p<=N;p++){
            int x=perm[p];
            if(rank[x]>furthest)furthest=rank[x];
            if(p<N && next[x]!=perm[p+1])boundary[++cuts]=p+1;
            if(furthest!=p)continue;
            if(p>first){
                if(boundary[cuts]!=p+1)boundary[++cuts]=p+1;
                const int width=22;
                int left=cuts>width?rnd32((u32)rng(),cuts-width+1):0;
                int right=cuts>width?left+width:cuts;
                if(right-left>=3){
                    int n=0;
                    if(!left && first>1)cutPos[n++]=first-1;
                    for(int j=left;j<=right;j++)cutPos[n++]=boundary[j];
                    if(right==cuts && p<N)cutPos[n++]=p+2;
                    ull key=0xcbf29ce484222325ULL;
                    for(int j=0;j<n;j++)key=(key^(unsigned)cutPos[j])*0x100000001b3ULL;
                    unsigned k=(unsigned)(key^(key>>36))&1023;
                    if(seen[k]!=key){
                        seen[k]=key;
                        double now=elapsed(),before=bestF;
                        if(now>=end)return;
                        refineFragments(n-1,fmin(end,now+.00024));
                        if(bestF>before){
                            setState(bestPerm);memset(seen,0,sizeof(seen));break;
                        }
                    }
                }
            }
            first=p+1;cuts=0;boundary[0]=first;
        }
    }
}

/* Grow a prefix from one feasible order and retain the relative order of
 * remaining jobs from the other. Consecutive cuts move exactly one job.
 * A Fenwick tree gives the token charge of crossing all surviving jobs
 * before it. The linked list gives the three changed arcs. */
static void splicePrefixes(const int *donor, const int *base) {
    int next[SZ], prev[SZ], rank[SZ], trial[SZ+2];
    ll outputs[SZ+1], prices[SZ+1], gain, risk, cost;
    fullEval(base, &gain, &risk, &cost);
    outputs[0] = prices[0] = 0;
    for (int i=1; i<=N; i++) {
        int x=base[i];
        rank[x]=i; next[base[i-1]]=x; prev[x]=base[i-1];
        outputs[i]=outputs[i-1]+OO[x]; prices[i]=prices[i-1]+PI[x];
    }
    next[base[N]]=N;
    for (int i=N; i>0; i--) {
        int lower=i-(i&-i);
        outputs[i]-=outputs[lower]; prices[i]-=prices[lower];
    }
    for (int i=1; i<N; i++) {
        int x=donor[i], at=rank[x], head=next[N], left=prev[x], right=next[x];
        if (x!=head) {
            int last=donor[i-1];
            u32 old=W[last*SZ+head]+W[left*SZ+x]+W[x*SZ+right];
            u32 add=W[last*SZ+x]+W[x*SZ+head]+W[left*SZ+right];
            gain+=(int)(add>>12)-(int)(old>>12);
            risk+=(int)(add&4095)-(int)(old&4095);
            ll out=0, price=0;
            for (int j=at-1; j; j-=j&-j) { out+=outputs[j]; price+=prices[j]; }
            cost+=OO[x]*price-PI[x]*out;
        }
        for (int j=at; j<=N; j+=j&-j) { outputs[j]-=OO[x]; prices[j]-=PI[x]; }
        next[left]=right; prev[right]=left;
        if (x!=head && cost<=Bud && objective(gain,risk,cost)>bestF) {
            memcpy(trial,donor,(i+1)*sizeof(int));
            int p=i;
            for (int y=next[N]; y!=N; y=next[y]) trial[++p]=y;
            trial[N+1]=N;
            if (verify(trial)) {
                bestF=objective(gain,risk,cost);
                copyOrder(bestPerm,trial);
            }
        }
    }
}
static void trySplices(double end) {
    if (!samples) return;
    int donor[SZ+2], base[SZ+2];
    donor[0]=donor[N+1]=N;
    int offset=rnd32((u32)rng(),samples);
    for (int t=0; t<samples && elapsed()<end; t++) {
        int slot=(offset+t)%samples;
        for (int j=1; j<=N; j++) donor[j]=routes[slot][j-1];
        copyOrder(base,bestPerm);
        splicePrefixes(donor,base);
        splicePrefixes(base,donor);
    }
}


/* ===================== experiments: memory-heavy methods (LOCAL switches) ===================== */
/* #2 Held-Karp: exact subset DP over a window of K consecutive agents (2^K*K states, 8+1 bytes each) */
static int hkK = 0; static double hkF = 0.06;
static double *hkDp, *hkSo; static unsigned char *hkPar;
static int hkTried, hkGain; static double hkGainF;
static int hkWindow(int s, int K) {
    int el[24], pm[24], full = (1 << K) - 1, prev = perm[s - 1], nxt = perm[s + K];
    double tok0 = (double)L0 + prefO[s - 1];
    const double NEG = -1e300;
    size_t ns = ((size_t)full + 1) * (size_t)K;
    for (int t = 0; t < K; t++) {
        el[t] = perm[s + t]; pm[t] = 0;
        for (int e = pStart[el[t]]; e < pStart[el[t] + 1]; e++) { int q = pos[pAdj[e]]; if (q >= s) pm[t] |= 1 << (q - s); }
    }
    hkSo[0] = 0;
    for (int m = 1; m <= full; m++) hkSo[m] = hkSo[m & (m - 1)] + dOO[el[__builtin_ctz(m)]];
    for (size_t i = 0; i < ns; i++) hkDp[i] = NEG;
    for (int j = 0; j < K; j++) if (!pm[j] && lo[el[j]] <= s && hi[el[j]] >= s)
        hkDp[(size_t)(1 << j) * K + j] = LW[prev * SZ + el[j]] - dPI[el[j]] * tok0 * invB;
    for (int m = 1; m < full; m++) {
        int p = s + __builtin_popcount(m);
        double tk = (tok0 + hkSo[m]) * invB, *row = hkDp + (size_t)m * K;
        for (int a = 0; a < K; a++) {
            double v = row[a];
            if (v <= NEG) continue;
            const float *lw = LW + el[a] * SZ;
            for (int rest = full & ~m; rest; rest &= rest - 1) {
                int j = __builtin_ctz(rest), x = el[j];
                if ((pm[j] & ~m) || lo[x] > p || hi[x] < p) continue;
                double nv = v + lw[x] - dPI[x] * tk;
                size_t id = (size_t)(m | (1 << j)) * K + j;
                if (nv > hkDp[id]) { hkDp[id] = nv; hkPar[id] = (unsigned char)a; }
            }
        }
    }
    double cur = 0, tk = tok0, best = NEG;
    int a = prev, bl = -1;
    for (int t = 0; t < K; t++) { int x = el[t]; cur += LW[a * SZ + x] - dPI[x] * tk * invB; tk += dOO[x]; a = x; }
    cur += LW[el[K - 1] * SZ + nxt];
    for (a = 0; a < K; a++) { double v = hkDp[(size_t)full * K + a]; if (v <= NEG) continue; v += LW[el[a] * SZ + nxt]; if (v > best) { best = v; bl = a; } }
    hkTried++;
    if (bl < 0 || best <= cur + 1e-12) return 0;
    int trial[SZ + 2];
    copyOrder(trial, perm);
    for (int m = full, b = bl, t = K - 1; t >= 0; t--) { trial[s + t] = el[b]; int pa = hkPar[(size_t)m * K + b]; m ^= 1 << b; b = pa; }
    ll G, E, C;
    fullEval(trial, &G, &E, &C);
    double f = objective(G, E, C);
    if (C > Bud || f <= curF + 1e-12 || !verify(trial)) return 0;
    hkGain++; hkGainF += f - curF;
    setState(trial); noteBest();
    return 1;
}
static void hkPolish(double tLim) {
    if (N < hkK + 2) return;
    if (!hkDp) {
        size_t ns = ((size_t)1 << hkK) * (size_t)hkK;
        hkDp = (double *)malloc(ns * sizeof(double)); hkPar = (unsigned char *)malloc(ns); hkSo = (double *)malloc(sizeof(double) << hkK);
    }
    setState(bestPerm);
    while (elapsed() < tLim) hkWindow(1 + rnd32((u32)rng(), N - hkK + 1), hkK);
}

/* #6 all insertions of blocks of length 1..L, best-improvement descent (a full table is rebuilt after every move) */
static int orL = 0; static double orF = 0.04; static int orMoves, orScans;
static void orPolish(double tLim) {
    setState(bestPerm);
    while (elapsed() < tLim) {
        double bestD = 1e-12, bc = 0;
        int bi = -1, bj = -1, bk = -1;
        orScans++;
        for (int i = 1; i <= N; i++) for (int len = 1; len <= orL && i + len - 1 <= N; len++) {
            int j = i + len - 1;
            for (int r = 0; r < 2; r++) {
                int kLo = r ? 1 : j + 1, kHi = r ? i - 1 : N;
                for (int k = kLo; k <= kHi; k++) {
                    int a = r ? k : i, b = r ? i - 1 : j, c = r ? j : k;     /* exchange [a..b] | [b+1..c] */
                    double OL = prefO[b] - prefO[a - 1], PL = prefP[b] - prefP[a - 1], OR_ = prefO[c] - prefO[b], PR = prefP[c] - prefP[b];
                    double dC = OR_ * PL - OL * PR;
                    if (dC > slack) continue;
                    double d = (double)LW[perm[a - 1] * SZ + perm[b + 1]] + (double)LW[perm[c] * SZ + perm[a]] + (double)LW[perm[b] * SZ + perm[c + 1]]
                             - (double)ewf[a - 1] - (double)ewf[b] - (double)ewf[c] - dC * invB;
                    if (d > bestD && validExchange(a, b, c)) { bestD = d; bi = a; bj = b; bk = c; bc = dC; }
                }
            }
        }
        if (bi < 0) break;
        doExchange(bi, bj, bk, bc); orMoves++;
        if (lwStale()) { fillLW(); }
    }
}

/* #3 beam search that builds the whole order, dominance on (set placed, last agent) */
static int bmW = 0; static double bmT = 0.5; static double bmF = -1e300; static int bmLayers;
typedef struct { ull set[8], h; double val, tok, pir, opt; int ps, ph; short last; } BmNode;
static int beamBuild(int *out, double tLim) {
    static ull zob[SZ]; static int bySm[SZ], byHi[SZ], succ[SZ][16], nsucc[SZ];
    static double bestIn[SZ];
    double lam = haveDual ? lamD : 1.0 / ((double)(Qsum + curG) + 1e-9);
    int BW = bmW, x, y;
    for (x = 0; x < N; x++) { ull z = (ull)(x + 7) * 0x9E3779B97F4A7C15ULL; z ^= z >> 29; z *= 0xBF58476D1CE4E5B9ULL; z ^= z >> 32; zob[x] = z; bySm[x] = x; byHi[x] = x; }
    qsort(bySm, (size_t)N, sizeof(int), cmpSmith);
    for (int i = 1; i < N; i++) { int v = byHi[i], j = i; while (j > 0 && hi[byHi[j - 1]] > hi[v]) { byHi[j] = byHi[j - 1]; j--; } byHi[j] = v; }
    for (x = 0; x < N; x++) {
        float val[16]; int n = 0;
        bestIn[x] = 0;
        for (y = 0; y < N; y++) if (y != x && getBit(canF[y], x)) { double v = arcValue(W[y * SZ + x], lam); if (v > bestIn[x] || bestIn[x] == 0) bestIn[x] = v > bestIn[x] ? v : bestIn[x]; }
        for (y = 0; y < N; y++) if (getBit(canF[x], y)) insertCand(succ[x], val, &n, 16, y, (float)arcValue(W[x * SZ + y], lam));
        nsucc[x] = n;
    }
    BmNode *cur = (BmNode *)malloc(sizeof(BmNode) * (size_t)BW), *nxt = (BmNode *)malloc(sizeof(BmNode) * (size_t)BW);
    int cap = BW * 24, hsz = 1; while (hsz < 2 * cap) hsz <<= 1;
    double *cs = (double *)malloc(sizeof(double) * (size_t)cap); int *cp = (int *)malloc(sizeof(int) * (size_t)cap), *cx = (int *)malloc(sizeof(int) * (size_t)cap);
    ull *ck = (ull *)malloc(sizeof(ull) * (size_t)cap); int *ht = (int *)malloc(sizeof(int) * (size_t)hsz), *hs = (int *)malloc(sizeof(int) * (size_t)hsz);
    int *sel = (int *)malloc(sizeof(int) * (size_t)cap);
    int *bPar = (int *)malloc(sizeof(int) * (size_t)BW * (size_t)(N + 1)); short *bLast = (short *)malloc(sizeof(short) * (size_t)BW * (size_t)(N + 1));
    int cnt = 1, ok = 0, stamp = 0, t;
    memset(hs, 0, sizeof(int) * (size_t)hsz);
    memset(&cur[0], 0, sizeof(BmNode));
    cur[0].last = (short)N; cur[0].tok = (double)L0;
    for (x = 0; x < N; x++) { cur[0].pir += dPI[x]; cur[0].opt += bestIn[x]; }
    for (t = 0; t < N; t++) {
        int nc = 0, p = t + 1;
        if ((t & 7) == 0 && elapsed() > tLim) break;
        stamp++;
        for (int s = 0; s < cnt; s++) {
            BmNode *nd = &cur[s];
            int cand[48], nca = 0, forced = -1, sc;
            while (nd->ph < N && getBit(nd->set, byHi[nd->ph])) nd->ph++;
            while (nd->ps < N && getBit(nd->set, bySm[nd->ps])) nd->ps++;
            if (nd->ph < N && hi[byHi[nd->ph]] < p) continue;
            if (nd->ph < N && hi[byHi[nd->ph]] == p) { forced = byHi[nd->ph]; cand[nca++] = forced; }
            else {
                if (nd->last < N) for (int k = 0; k < nsucc[nd->last]; k++) cand[nca++] = succ[nd->last][k];
                sc = 0; for (int k = nd->ps; k < N && sc < 24 && nca < 44; k++) { int z = bySm[k]; if (getBit(nd->set, z)) continue; sc++; if (lo[z] <= p) { cand[nca++] = z; if (sc >= 3 && nca >= 20) break; } }
                sc = 0; for (int k = nd->ph; k < N && sc < 8 && nca < 48; k++) { int z = byHi[k]; if (getBit(nd->set, z)) continue; sc++; if (lo[z] <= p) cand[nca++] = z; if (sc >= 2) break; }
            }
            for (int k = 0; k < nca; k++) {
                int z = cand[k], e, okp = 1;
                if (getBit(nd->set, z) || lo[z] > p || hi[z] < p) continue;
                for (e = pStart[z]; e < pStart[z + 1]; e++) if (!getBit(nd->set, pAdj[e])) { okp = 0; break; }
                if (!okp) continue;
                ull key = (nd->h ^ zob[z]) * 0x100000001B3ULL + (ull)z;
                double g = nd->val + (nd->last < N ? arcValue(W[nd->last * SZ + z], lam) : 0.0) - dPI[z] * nd->tok * invB;
                double score = g - (nd->pir - dPI[z]) * (nd->tok + dOO[z]) * invB + nd->opt - bestIn[z];
                u32 h = (u32)(key >> 20) & (u32)(hsz - 1);
                while (hs[h] == stamp && ck[ht[h]] != key) h = (h + 1) & (u32)(hsz - 1);
                if (hs[h] == stamp) { int i = ht[h]; if (score > cs[i]) { cs[i] = score; cp[i] = s; cx[i] = z; } continue; }
                if (nc >= cap) continue;
                hs[h] = stamp; ht[h] = nc; ck[nc] = key; cs[nc] = score; cp[nc] = s; cx[nc] = z; nc++;
            }
        }
        if (!nc) break;
        for (int i = 0; i < nc; i++) sel[i] = i;
        int keep = nc < BW ? nc : BW;
        if (nc > BW) std::nth_element(sel, sel + BW, sel + nc, [&](int a, int b) { return cs[a] > cs[b]; });
        for (int i = 0; i < keep; i++) {
            int c = sel[i], s = cp[c], z = cx[c];
            BmNode *nd = &nxt[i]; *nd = cur[s];
            setBit(nd->set, z); nd->h ^= zob[z];
            nd->val += (cur[s].last < N ? arcValue(W[cur[s].last * SZ + z], lam) : 0.0) - dPI[z] * cur[s].tok * invB;
            nd->tok += dOO[z]; nd->pir -= dPI[z]; nd->opt -= bestIn[z]; nd->last = (short)z;
            bPar[(size_t)(t + 1) * BW + i] = s; bLast[(size_t)(t + 1) * BW + i] = (short)z;
        }
        { BmNode *tm = cur; cur = nxt; nxt = tm; }
        cnt = keep;
    }
    bmLayers = t;
    if (t == N) {
        double bf = -1e300;
        for (int s = 0; s < cnt && s < 64; s++) {
            int trial[SZ + 2], b = s;
            for (int q = N; q >= 1; q--) { trial[q] = bLast[(size_t)q * BW + b]; b = bPar[(size_t)q * BW + b]; }
            trial[0] = trial[N + 1] = N;
            ll G, E, C; fullEval(trial, &G, &E, &C);
            double f = objective(G, E, C);
            if (C <= Bud && f > bf && verify(trial)) { bf = f; copyOrder(out, trial); ok = 1; }
        }
        bmF = bf;
    }
    free(cur); free(nxt); free(cs); free(cp); free(cx); free(ck); free(ht); free(hs); free(sel); free(bPar); free(bLast);
    return ok;
}

/* #7 parallel tempering: R replicas on a temperature ladder, each annealed in turn for a short slice */
static int ptR = 0; static double ptRho = 1.5, ptS = 0.2; static int ptSw, ptTry;
static void ptAnneal(double ta, double tq, double T0, double T1) {
    static int rep[16][SZ + 2]; double F[16]; int R = ptR > 16 ? 16 : ptR, r;
    for (r = 0; r < R; r++) { copyOrder(rep[r], bestPerm); F[r] = bestF; }
    double now;
    while ((now = elapsed()) < tq) {
        double pr = (now - ta) / (tq - ta), Tb = T0 * exp(log(T1 / T0) * pr);
        for (r = 0; r < R; r++) {
            double t0 = elapsed(), t1 = t0 + ptS / R;
            if (t0 >= tq) break;
            if (t1 > tq) t1 = tq;
            setState(rep[r]);
            double Tr = Tb * pow(ptRho, r);
            anneal(t0, t1, Tr, Tr);
            copyOrder(rep[r], perm); F[r] = curF;
        }
        for (r = 0; r + 1 < R; r++) {
            double Ti = Tb * pow(ptRho, r), Tj = Ti * ptRho, xx = (F[r + 1] - F[r]) * (1 / Ti - 1 / Tj);
            ptTry++;
            if (xx >= 0 || logTab[rng() >> 52] < xx) {
                int tmp[SZ + 2]; double tf;
                copyOrder(tmp, rep[r]); copyOrder(rep[r], rep[r + 1]); copyOrder(rep[r + 1], tmp);
                tf = F[r]; F[r] = F[r + 1]; F[r + 1] = tf; ptSw++;
            }
        }
    }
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
#ifdef LOCAL
    { const char *s;
      if ((s = getenv("VIRT")) != NULL) gVirt = atof(s);
      if ((s = getenv("CHFIRST")) != NULL) chFirst = atoi(s);
      if ((s = getenv("ING")) != NULL) inG = atoi(s);
      if ((s = getenv("INL")) != NULL) inL = atoi(s);
      if ((s = getenv("BADW")) != NULL) badW = atoi(s);
      if ((s = getenv("LIMSH")) != NULL) limSh = atoi(s);
      if ((s = getenv("CHKLIM")) != NULL) chkLim = atoi(s);
      if ((s = getenv("WINLONG")) != NULL) winLong = atoi(s);
      if ((s = getenv("LIMG")) != NULL) limG = atof(s);
      if ((s = getenv("DUAL")) != NULL) useDual = atoi(s);
      if ((s = getenv("PEN")) != NULL) usePen = atoi(s);
      if ((s = getenv("KAP")) != NULL) kapP = atof(s);
      if ((s = getenv("RCG")) != NULL) rcG = atoi(s);
      if ((s = getenv("RCTHR")) != NULL) rcThr = atof(s);
      if ((s = getenv("PRE")) != NULL) preAP = atoi(s);
      if ((s = getenv("GEST")) != NULL) gEst = atof(s);
      if ((s = getenv("PCON")) != NULL) pCon = atoi(s);
      if ((s = getenv("KGV")) != NULL && atoi(s) <= KG) kG = atoi(s);
      if ((s = getenv("KLV")) != NULL && atoi(s) <= KL) kL = atoi(s);
      if ((s = getenv("CHECK")) != NULL) chkOn = atoi(s);
      if ((s = getenv("PCD")) != NULL) pcD = atoi(s);
      if ((s = getenv("BSW")) != NULL) bswN = atoi(s);
      if ((s = getenv("PCS")) != NULL) pcS = atoi(s);
      if ((s = getenv("BSG")) != NULL) bswGate = atof(s);
      if ((s = getenv("TL")) != NULL) tl = atof(s);
      if ((s = getenv("SEED")) != NULL) rngS += (ull)atoll(s) * 0xD1B54A32D192ED03ULL;
      if ((s = getenv("CT0")) != NULL) cT0 = atof(s);
      if ((s = getenv("CT1")) != NULL) cT1 = atof(s);
      if ((s = getenv("CT1M")) != NULL) cT1m = atof(s);
      if ((s = getenv("MINCALLS")) != NULL) minCalls = atoi(s);
      if ((s = getenv("ASTART")) != NULL) aStart = atof(s);
      if ((s = getenv("AEND")) != NULL) aEnd = atof(s);
      if ((s = getenv("T0MIN")) != NULL) t0Min = atof(s);
      if ((s = getenv("T1MAX")) != NULL) t1Max = atof(s);
      if ((s = getenv("QF")) != NULL) qFr = atof(s);
      if ((s = getenv("QR")) != NULL) qRat = atof(s);
      if ((s = getenv("PROW")) != NULL) pRow = atoi(s);
      if ((s = getenv("PBLK")) != NULL) pBlk = atoi(s);
      if ((s = getenv("PSWP")) != NULL) pSwp = atoi(s);
      if ((s = getenv("CHDS")) != NULL) chDepth = atoi(s);
      if ((s = getenv("MUR")) != NULL) muRate = atof(s);
      if ((s = getenv("MUMAX")) != NULL) muMax = atof(s);
      if ((s = getenv("CW")) != NULL) cLocW = atof(s);
      if ((s = getenv("CSTEP")) != NULL) candStep = atof(s);
      if ((s = getenv("NOEX")) != NULL) noExact = atoi(s);
      if ((s = getenv("CTB0")) != NULL) cTB0 = atof(s);
      if ((s = getenv("FP")) != NULL) fracP = atof(s);
      if ((s = getenv("TRACE")) != NULL) trOn = atoi(s);
      if ((s = getenv("MINNB")) != NULL) minNB = atoi(s);
      if ((s = getenv("BSON")) != NULL) bsOn = atoi(s);
      if ((s = getenv("BSF")) != NULL) bsFrac = atof(s);
      if ((s = getenv("BSB")) != NULL && atoi(s) <= BS) bsBeam = atoi(s);
      if ((s = getenv("BSK0")) != NULL) bsK0 = atoi(s);
      if ((s = getenv("BSSTEP")) != NULL) bsStep = atoi(s);
      if ((s = getenv("BSKMAX")) != NULL && atoi(s) <= 29) bsKmax = atoi(s);
      if ((s = getenv("BSORD")) != NULL) bsOrdThr = atof(s);
      if ((s = getenv("HKK")) != NULL) hkK = atoi(s);
      if ((s = getenv("HKF")) != NULL) hkF = atof(s);
      if ((s = getenv("ORL")) != NULL) orL = atoi(s);
      if ((s = getenv("ORF")) != NULL) orF = atof(s);
      if ((s = getenv("BMW")) != NULL) bmW = atoi(s);
      if ((s = getenv("BMT")) != NULL) bmT = atof(s);
      if ((s = getenv("PTR")) != NULL) ptR = atoi(s);
      if ((s = getenv("PTRHO")) != NULL) ptRho = atof(s);
      if ((s = getenv("PTS")) != NULL) ptS = atof(s);
      if ((s = getenv("BSRES")) != NULL) bsRes = atof(s); }
#endif
    readInput();
    invB = 1.0 / (double)Bud; invBe = invB * gMu;
    for (i = 0; i < N; i++) { dOO[i] = (double)OO[i]; dPI[i] = (double)PI[i]; }
    preprocess();
    hasPrec = sStart[N] > 0;
    for (i = 0; i < N; i++) if (lo0[i] > 1 || hi0[i] < N) hasWin = 1;
    hasCons = hasPrec | hasWin;
    { int nar = 0; for (i = 0; i < N; i++) if ((double)(hi0[i] - lo0[i]) < 0.1 * N) nar++; bswOn = nar >= bswGate * N; }
    for (i = 0; i < LOGN; i++) logTab[i] = log(((double)i + 0.5) / (double)LOGN);
    for (i = 0; i < 1024; i++) {                       /* distances with density ~ 1/d between 1 and N-1 */
        int d = (int)exp(log((double)(N > 2 ? N - 1 : 1) + 0.999) * ((double)i + 0.5) / 1024.0);
        distTab[i] = (unsigned short)(d < 1 ? 1 : (d > N - 1 && N > 1 ? N - 1 : d));
    }
    locW = cLocW > 0 ? (int)(cLocW * N) + 4 : 0;

    /* Strong reciprocal interactions produce many nearby alternatives.
     * Estimate it with the centered covariance of the two directed gains.
     * The reverse move still scores both directions of every changed internal arc. */
    if (hasCons && N >= 40) {
        double sum=0, sq=0, cross=0; int pairs=0, step=(N+47)/48;
        for (int x=0;x<N;x+=step) for (int y=x+step;y<N;y+=step) {
            double u=W[x*SZ+y]>>12, v=W[y*SZ+x]>>12;
            sum+=u+v; sq+=u*u+v*v; cross+=u*v; pairs++;
        }
        double meanTerm=sum*sum/(2*pairs), spread=sq-meanTerm;
        if (spread>0 && 2*cross-meanTerm>0.55*spread) {reciprocal=1;kG=KG;}
    }
    if (N <= 20) {
        for (i = 0; i < N; i++) {
            exPred[i] = 0;
            for (e = pStart[i]; e < pStart[i + 1]; e++) exPred[i] |= 1u << pAdj[e];
        }
    }
    if (N <= 10 && !(noExact & 1)) {
        exCur[0] = N; exCur[N + 1] = N;
        exDfs(1, N, 0, 0, 0, L0, 0);
        if (exFound && verify(exBest)) { printOrder(exBest); return 0; }
    }

    edfOrder(start);
    start[0] = N; start[N + 1] = N;
    if (N <= 20 && !(noExact & 2)) {
        static int dpo[SZ + 2];
        if (dpMinCost(dpo)) { dpo[0] = N; dpo[N + 1] = N; memcpy(start, dpo, sizeof(dpo)); }
    }
    for (i = 0; i < N; i++) byLo[i] = i;
    qsort(byLo, (size_t)N, sizeof(int), cmpLo);
    setState(start);
#ifdef LOCAL
    fprintf(stderr, "cost: edf %lld", curCost);
#endif
    costDescent(0.4);
    {
        /* a second, cheapest-first start; keep the cheaper of the two */
        static int alt[SZ + 2];
        ll c1 = curCost;
        copyOrder(start, perm);
        smithOrder(alt);
        alt[0] = N; alt[N + 1] = N;
        setState(alt);
#ifdef LOCAL
        fprintf(stderr, " +descent %lld | smith %lld", c1, curCost);
#endif
        costDescent(0.6);
#ifdef LOCAL
        fprintf(stderr, " +descent %lld | B %lld  t=%.3f\n", curCost, Bud, (double)(clock() - clk0) / CLOCKS_PER_SEC);
#endif
        if (curCost >= c1) setState(start);
    }

    if (curCost > Bud) {
        /* still over budget: work on the cost alone until the budget is met (descent by exact segment
         * re-arrangement, then annealing slices, each followed by the two descents) */
        double slice = cmSlice, tc = tl - 0.1;      /* an order over the budget is worth nothing: take the time */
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
                setState(bestPerm);             /* the cheapest order seen so far */
                costDescent(tc);
                segDescent(tc);
                noteBest();
            }
            slice *= cmGrow;
        }
#ifdef LOCAL
        fprintf(stderr, "cost phase: cost %lld B %lld reached=%d at t=%.3f\n", curCost, Bud, curCost <= Bud, elapsed());
#endif
        costMode = 0;
        copyOrder(start, perm);
        setState(start);
    }
    if (curCost <= Bud) { copyOrder(safe, perm); haveSafe = 1; }

    if (haveSafe) {
        haveBest = 0;
        noteBest();
        scale = calibrate();
        tNow = elapsed();
        if (bsOn < 0) {
            /* how many pairs of agents have their order fixed by precedence or by the windows? */
            int x, y; double c = 0;
            for (x = 0; x < N; x++) for (y = x + 1; y < N; y++) if (getBit(reach[x], y) || getBit(reach[y], x) || hi[x] < lo[y] || hi[y] < lo[x]) c += 1;
            ordShare = N > 1 ? c / (0.5 * N * (N - 1)) : 0;
            bsOn = N >= minNB && ordShare >= bsOrdThr;
        }
        if (tl - tNow < 0.5) {
            /* the budget was met late: no time for anything but one short run */
            anneal(tNow, tl, scale * cTB0, scale * cT1);
        } else if (N < minNB) {
            /* small instance: a few independent annealing runs */
            int runs = N <= 30 ? 6 : 2, r;
            for (r = 0; r < runs; r++) {
                double a = tNow + (tl - tNow) * r / runs, b = tNow + (tl - tNow) * (r + 1) / runs;
                if (r > 0) setState(bestPerm);
                anneal(a, b, scale * cT0, scale * cT1);
            }
        } else {
            double t0m = scale * cT0, t1m = scale * cT1m;
            if (useDual && usePen && preAP) {
                /* candidate lists from the start: the scale of the gains is guessed from the best gain of every agent */
                double gs = 0;
                int x, y;
                for (x = 0; x < N; x++) { u32 m = 0; for (y = 0; y < N; y++) if (getBit(canF[x], y) && (W[x * SZ + y] >> 12) > m) m = W[x * SZ + y] >> 12; gs += (double)m; }
                buildPen(); muD = kapP * gMu;
                assignDuals(1.0 / ((double)Qsum + gEst * gs + 1e-9));
                if (rcG < 0) {
                    /* do the agents differ much in the best pair they can hope for?  (row / column effects, agent types) */
                    static double bo[SZ], bi[SZ];
                    double lam = 1.0 / ((double)Qsum + gEst * gs + 1e-9), vLo = 1e300, vHi = -1e300, so = 0, qo = 0, si = 0, qi = 0, d;
                    for (x = 0; x < N; x++) { bo[x] = -1e300; bi[x] = -1e300; }
                    for (x = 0; x < N; x++) for (y = 0; y < N; y++) if (x != y) {
                        double v = arcValue(W[x * SZ + y],lam);
                        if (v < vLo) vLo = v;
                        if (v > vHi) vHi = v;
                        if (v > bo[x]) bo[x] = v;
                        if (v > bi[y]) bi[y] = v;
                    }
                    for (x = 0; x < N; x++) { so += bo[x]; qo += bo[x] * bo[x]; si += bi[x]; qi += bi[x] * bi[x]; }
                    qo = qo / N - so * so / N / N; qi = qi / N - si * si / N / N;
                    d = sqrt(qo > qi ? (qo > 0 ? qo : 0) : (qi > 0 ? qi : 0)) / (vHi - vLo + 1e-300);
                    rcG = d > rcThr;
#ifdef LOCAL
                    fprintf(stderr, "STRUCT spread of the best pairs %.4f of the range -> chains guided by reduced values: %d\n", d, rcG);
#endif
                }
            }
            /* Calibrate the main search and retain the best feasible probe route. */
#ifdef LOCAL
            if (bmW > 0) {
                static int bo[SZ + 2];
                double f0 = curF, tb = elapsed();
                int ok = beamBuild(bo, tb + bmT);
                if (ok && bmF > curF) { setState(bo); noteBest(); }
                fprintf(stderr, "BEAM W %d layers %d ok %d F %.6f safe %.6f time %.3f\n", bmW, bmLayers, ok, bmF, f0, elapsed() - tb);
            }
#endif
            tNow = elapsed();                /* the probe starts when the lists are ready (its hot part was lost before) */
            if (fracP > 0) anneal(tNow, tNow + (tl - tNow) * fracP, scale * cT0, scale * cT1);
            if (fracP > 0) {
                int k, calls = 0;
#ifdef LOCAL
                if (trOn) for (k = 0; k < NBIN; k++) fprintf(stderr, "PROBE %2d T %.4f rows %6d acc %6.2f F %.6f\n", k, tBin[k] / scale, aN[k], 100.0 * aA[k] / (aN[k] + 1e-9), fSum[k] / (fCnt[k] + 1e-9));
#endif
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
#ifdef LOCAL
            fprintf(stderr, "band: start %.4f end %.4f (units of the typical move)\n", t0m / scale, t1m / scale);
#endif
            setState(bestPerm);                 /* edge values are linearised at the best G found so far */
            if (useDual && usePen) {
                if (!preAP) buildPen();
                priceLocations(0.8);
                muD = kapP * gMu;
                assignDuals(1.0 / ((double)(Qsum + gRef) + 1e-9));
            }
            {
                double ta, tq;
                /* Continue from the best feasible probe order using the updated assignment prices. */
                setState(bestPerm);
                estimateBias(1.0 / (Qsum + curG + 1e-9));
                if (centeredRanks) fillLW();
                ta = elapsed(); tq = tl - (tl - ta) * (qFr + (bsOn ? bsFrac : 0.0) + (hkK ? hkF : 0.0) + (orL ? orF : 0.0));
                collect=1;
                if (reciprocal) { t0m *= 1.6; t1m *= 1.5; }
                if (ptR > 1) ptAnneal(ta, tq, t0m, t1m); else
                anneal(ta, tq, t0m, t1m);
                collect=2;
                if (hkK) { double f0 = bestF; hkPolish(elapsed() + (tl - ta) * hkF); fprintf(stderr, "HK K %d windows %d gains %d dF %.6f (%.6f)\n", hkK, hkTried, hkGain, hkGainF, bestF - f0); }
                if (orL) { double f0 = bestF; orPolish(elapsed() + (tl - ta) * orF); fprintf(stderr, "OROPT L %d scans %d moves %d dF %.6f\n", orL, orScans, orMoves, bestF - f0); }
                if (ptR > 1) fprintf(stderr, "PT R %d swaps %d/%d\n", ptR, ptSw, ptTry);
#ifdef LOCAL
                if (trOn) { int k; for (k = 0; k < NBIN; k++) fprintf(stderr, "MAIN %2d T %.4f rows %6d acc %6.2f F %.6f\n", k, tBin[k] / scale, aN[k], 100.0 * aA[k] / (aN[k] + 1e-9), fSum[k] / (fCnt[k] + 1e-9)); }
#endif
                setState(bestPerm);             /* the rest of the time: cool the best order down quickly */
                if (bsOn) {
                    /* exact polish, then the quench from the polished order, then a last short polish */
                    bsPolish(tq + (tl - ta) * bsFrac);
                    setState(bestPerm);
                    anneal(elapsed(), tl - bsRes * tl, t1m, t1m * qRat);
                    setState(bestPerm);
                    bsPolish(tl);
                } else
                anneal(elapsed(), tl, t1m, t1m * qRat);
            }
        }
#ifdef LOCAL
        fprintf(stderr, "ordered pairs %.3f  polish: on %d passes %d gains %d dF %.6f time %.3f max states %d\n", ordShare, bsOn, bsPasses, bsGains, bsGainF, bsTime, bsMaxSt);
#endif
    }
#ifdef LOCAL
    fprintf(stderr, "N=%d units=%llu (iter %llu lim/4 %llu) bestF=%.6f cost price %.3f time=%.2f\n", N, gIter + (limWork >> 2), gIter, limWork >> 2, bestF, gMu, (double)(clock() - clk0) / CLOCKS_PER_SEC);
#endif
#ifdef LOCAL
    if (chkOn) fprintf(stderr, "self-checks passed: %llu\n", chkCount);
    if (haveBest && !verify(bestPerm)) fprintf(stderr, "WARNING: the best order failed the final check, falling back\n");
#endif
    if (haveSafe && haveBest && N>=40) {
        const double end=tl+0.08;


        setState(bestPerm);
        double now=elapsed();
        if (now<tl-0.10) anneal(now,tl,scale*0.04,scale*0.004);
        setState(bestPerm);
        invBe=invB;  /* Rank complete archive paths at the scoring price. */
        combineOrders(end);
        trySplices(fmin(end,elapsed()+0.025));
        for (int pass=0;elapsed()<end;pass++) {
            int n=14+3*(pass%5);
            setState(bestPerm);
            int start=1+rnd32((u32)rng(),N-n+1);
            double slice=elapsed()+0.001;
            refineWindow(start,n,slice<end?slice:end);
        }
    }
    if (haveBest && haveSafe && N > 10) {
        double end = tl + 0.112;
        if (N <= BN) {
            setState(bestPerm);
            refineWindow(1, N, end);
        } else groupSearch(end);
    }
    /* Keep the completed search result. Spend at most 10 ms beyond its
     * planned deadline, within the same five-second limit. */
    if(haveSafe && haveBest && samples && N>=40)
        refineDisagreements(tl+.122);
    if (haveBest && verify(bestPerm)) printOrder(bestPerm);
    else if (haveSafe) printOrder(safe);
    else printOrder(haveBest ? bestPerm : start);
    return 0;
}
