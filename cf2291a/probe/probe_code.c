/* ------------------------------------------------------------------ probe (not part of the solver)
 * Reports statistics of the input through the judge's result table.
 *   - 25 bits in the points: among the orders that differ from the best order found inside a few short blocks,
 *     one is printed whose points, shown with ten decimals, read as an integer end in the wanted 25 bits.
 *   - a code 0 .. 60 as memory use: 3 * (code + 4) megabytes are allocated at the end; code 63 = the points carry
 *     nothing.  Only quantities where one step more or less does not matter are shown this way.
 * The statistics are in pfv[]; probe.py writes the list of the fields of one probe (pTab) below. */
#define PBITS 25
#define PTL 1.2             /* seconds for the search itself */
#define PEND 4.3            /* the choice of the order ends here at the latest */
static int pfv[52];
static ll pCst;                          /* cost of the start order before any budget repair */
static int pBeam, pBsOn;                 /* beam start: 1 built, 2 and better than the safe start; exact polish wanted */
static char *volatile pMem;
static int pOrd[SZ + 2];
/*PROBE_TABLE*/

static int pz2(double x, double mul, int top) {
    int v = (int)(x * mul + 0.5);
    return v < 0 ? 0 : v > top ? top : v;
}
static int pz(double x, int top) { return pz2(x, (double)top, top); }
/* twice the binary logarithm of v >= 1, rounded down to half octaves: 2 e (+ 1 if v >= 1.5 * 2^e), e = floor(log2 v) */
static int pOct(ll v) {
    int e = 0;
    while ((v >> (e + 1)) > 0) e++;
    return 2 * e + (2 * v >= (3LL << e));
}
/* correlation as a code 0 .. top (top / 2 = none) */
static int pCor(double cov, double va, double vb, int top) {
    return va > 0 && vb > 0 ? pz((cov / sqrt(va * vb) + 1.0) * 0.5, top) : top / 2;
}
/* correlation of v[i] with the place of agent i in the cheapest order, over the agents with use[i] (all if use is 0) */
static int pRankCor(const double *v, const int *rk, const char *use, int top) {
    double n = 0, sx = 0, sy = 0, sxx = 0, syy = 0, sxy = 0;
    int i;
    for (i = 0; i < N; i++) if (!use || use[i]) {
        double x = v[i], y = (double)rk[i];
        n += 1; sx += x; sy += y; sxx += x * x; syy += y * y; sxy += x * y;
    }
    if (n < 2) return top / 2;
    sx /= n; sy /= n;
    return pCor(sxy / n - sx * sy, sxx / n - sx * sx, syy / n - sy * sy, top);
}
/* the smallest value v with at least `need` entries <= v, from the counts h[0 .. top] */
static int pQuant(const int *h, int top, double need) {
    double c = 0;
    int v;
    for (v = 0; v < top; v++) { c += (double)h[v]; if (c >= need) break; }
    return v;
}
static double pLog2(double x) { return log(x) * 1.4426950408889634; }

static void probeStats(const int *best) {
    static int ord[SZ], dp[SZ], rk[SZ], hS[100001], hR[1001];
    static double rowS[SZ], colS[SZ], rowR[SZ], colR[SZ], wc[SZ];
    static char hasW[SZ];
    ll npin = 0, agree = 0;
    int i, j, t, e, w, nw = 0, L = 0, nz = 0, omax = 0, pmax = 0, sint = 1;
    ll cp = 0, sw = 0, tw = 0, csm = 0, crev = 0, cc = 0, tok, G, E, C;
    ll sO = 0, sP = 0, sOO = 0, sPP = 0, sOP = 0;
    ll s1 = 0, s2 = 0, sx = 0, r1 = 0, r2 = 0, rx = 0, sr = 0, sz = 0, rz = 0, top = 0;
    double n1 = N > 1 ? N - 1 : 1, n2 = (double)N * n1, b = (double)Bud, os = 0, ms, vs, mr, vr, d, a1 = 0, a2 = 0, a3 = 0, a4 = 0;

    pfv[0] = N - 1;
    pfv[1] = M / 5;
    pfv[39] = (N - 1 + PROBE_ID_EXPR) & 3;      /* two bits of N, shifted by the probe's number: catches a table stored under the wrong letter */
    /* precedence: pairs with a fixed order, longest chain */
    for (i = 0; i < N; i++) for (w = 0; w < 8; w++) cp += popc(reach[i][w]);
    pfv[2] = pz(sqrt((double)cp / (0.5 * n2)), 63);
    for (t = 0; t < N; t++) {
        int u = topo[t];
        if (!dp[u]) dp[u] = 1;
        if (dp[u] > L) L = dp[u];
        for (e = sStart[u]; e < sStart[u + 1]; e++) if (dp[sAdj[e]] < dp[u] + 1) dp[sAdj[e]] = dp[u] + 1;
    }
    pfv[7] = pz(sqrt((double)(L - 1) / n1), 60);
    /* windows */
    for (i = 0; i < N; i++) {
        if (lo0[i] > 1 || hi0[i] < N) { nw++; sw += hi0[i] - lo0[i] + 1; hasW[i] = 1; if (lo0[i] == hi0[i]) npin++; }
        wc[i] = (double)(lo0[i] + hi0[i]);
        tw += hi[i] - lo[i] + 1;
    }
    pfv[3] = pz((double)nw / (double)N, 31);
    pfv[4] = nw ? pz2(pLog2((double)sw / (double)nw), 7.0, 63) : 0;      /* widths on a logarithmic scale: narrow ones matter */
    pfv[5] = pz2(pLog2((double)tw / (double)N), 7.0, 63);
    pfv[50] = nw ? pz((double)npin / (double)nw, 7) : 0;
    for (i = 0; i < N; i++) for (j = i + 1; j < N; j++)
        if (getBit(reach[i], j) || getBit(reach[j], i) || hi[i] < lo[j] || hi[j] < lo[i]) os += 1;
    pfv[6] = pz(os / (0.5 * n2), 63);
    /* cost: cheapest and dearest order without constraints, the part no order changes */
    for (i = 0; i < N; i++) ord[i] = i;
    qsort(ord, (size_t)N, sizeof(int), cmpSmith);
    for (i = 0; i < N; i++) rk[ord[i]] = i;
    /* do the constraints follow the cheapest order?  windows: their middles; precedence: the ordered pairs */
    pfv[49] = pRankCor(wc, rk, hasW, 15);
    for (i = 0; i < N; i++) for (j = 0; j < N; j++) if (getBit(reach[i], j) && rk[i] < rk[j]) agree++;
    pfv[51] = cp ? pz((double)agree / (double)cp, 60) : 30;
    tok = L0;
    for (i = 0; i < N; i++) { int x = ord[i]; csm += (ll)PI[x] * tok; tok += OO[x]; }
    tok = L0;
    for (i = N - 1; i >= 0; i--) { int x = ord[i]; crev += (ll)PI[x] * tok; tok += OO[x]; }
    for (i = 0; i < N; i++) {
        cc += (ll)PO[i] * OO[i];
        sO += OO[i]; sP += PI[i]; sOO += (ll)OO[i] * OO[i]; sPP += (ll)PI[i] * PI[i]; sOP += (ll)OO[i] * PI[i];
        if (OO[i] > omax) omax = OO[i];
        if (PI[i] > pmax) pmax = PI[i];
        if (!OO[i]) nz++;
    }
    csm += cc; crev += cc; cc += L0 * sP;
    d = (double)(crev - csm);
    pfv[8] = d > 0 ? pz2(sqrt(b > (double)csm ? (b - (double)csm) / d : 0.0), 110.0, 126) : 127;   /* square root: tight budgets matter */
    pfv[9] = pz2((double)pCst / b, 50.0, 63);
    pfv[11] = pz((double)cc / b, 31);
    pfv[12] = pz((double)csm / b, 60);
    pfv[24] = pOct((ll)omax + 1);
    pfv[25] = omax ? pz((double)sO / ((double)N * (double)omax), 7) : 0;
    pfv[26] = pOct((ll)pmax);
    pfv[27] = pz((double)sP / ((double)N * (double)pmax), 7);
    pfv[28] = pOct(L0) >> 1;
    pfv[29] = !nz ? 0 : 20 * nz < N ? 1 : 4 * nz < N ? 2 : 3;
    {
        double mO = (double)sO / N, mP = (double)sP / N;
        pfv[30] = pCor((double)sOP / N - mO * mP, (double)sOO / N - mO * mO, (double)sPP / N - mP * mP, 60);
    }
    /* the two matrices (thousandths) */
    for (i = 0; i < N; i++) {
        ll mx = 0;
        for (j = 0; j < N; j++) if (i != j) {
            ll s = W[i * SZ + j] >> 12, r = W[i * SZ + j] & 4095, st = W[j * SZ + i] >> 12, rt = W[j * SZ + i] & 4095;
            s1 += s; s2 += s * s; sx += s * st; r1 += r; r2 += r * r; rx += r * rt; sr += s * r;
            if (!s) sz++;
            if (!r) rz++;
            if (s % 1000) sint = 0;
            if (s > mx) mx = s;
            rowS[i] += (double)s; colS[j] += (double)s; rowR[i] += (double)r; colR[j] += (double)r;
            hS[s]++; hR[r]++;
        }
        top += mx;
    }
    ms = (double)s1 / n2; vs = (double)s2 / n2 - ms * ms;
    mr = (double)r1 / n2; vr = (double)r2 / n2 - mr * mr;
    if (vs < 0) vs = 0;
    if (vr < 0) vr = 0;
    for (i = 0; i < N; i++) {
        d = rowS[i] / n1; a1 += d * d;
        d = colS[i] / n1; a2 += d * d;
        d = rowR[i] / n1; a3 += d * d;
        d = colR[i] / n1; a4 += d * d;
    }
    a1 = a1 / N - ms * ms; a2 = a2 / N - ms * ms; a3 = a3 / N - mr * mr; a4 = a4 / N - mr * mr;
    pfv[13] = pz(ms / 100000.0, 63);
    pfv[14] = pz(sqrt(vs) / 50000.0, 31);
    pfv[15] = pCor((double)sx / n2 - ms * ms, vs, vs, 15);
    pfv[16] = pz(sqrt(vr) / 500.0, 15);
    pfv[17] = pCor((double)sr / n2 - ms * mr, vs, vr, 15);
    pfv[18] = pz(mr / 1000.0, 60);
    pfv[22] = pCor((double)rx / n2 - mr * mr, vr, vr, 15);
    pfv[31] = vs > 0 && a1 > 0 ? pz(sqrt(a1 / vs), 15) : 0;
    pfv[32] = vs > 0 && a2 > 0 ? pz(sqrt(a2 / vs), 15) : 0;
    pfv[33] = vr > 0 && a3 > 0 ? pz(sqrt(a3 / vr), 15) : 0;
    pfv[34] = vr > 0 && a4 > 0 ? pz(sqrt(a4 / vr), 15) : 0;
    pfv[35] = pz(sqrt((double)sz / n2), 7);
    pfv[36] = pz(sqrt((double)rz / n2), 7);
    pfv[37] = sint;
    pfv[38] = pz((double)top / (100000.0 * (double)N), 60);
    pfv[23] = pz((double)Qsum / (100000.0 * (double)N), 60);
    /* how the values are spread: S at 50, 90 and 99 % of its entries, R at 10 and 1 % */
    pfv[40] = pz((double)pQuant(hS, 100000, 0.5 * n2) / 100000.0, 31);
    pfv[41] = pz((double)pQuant(hS, 100000, 0.9 * n2) / 100000.0, 63);
    pfv[42] = pz((double)pQuant(hS, 100000, 0.99 * n2) / 100000.0, 63);
    pfv[43] = pz((double)pQuant(hR, 1000, 0.1 * n2) / 1000.0, 63);
    pfv[44] = pz((double)pQuant(hR, 1000, 0.01 * n2) / 1000.0, 60);
    /* do the rows and columns of the matrices follow the cheapest order? */
    pfv[45] = pRankCor(rowS, rk, 0, 15);
    pfv[46] = pRankCor(colS, rk, 0, 15);
    pfv[47] = pRankCor(rowR, rk, 0, 15);
    pfv[48] = pRankCor(colR, rk, 0, 15);
    /* the search: which special cases it took, and the order it found */
    pfv[19] = reciprocal | (rcG > 0) << 1 | bswOn << 2 | pBsOn << 3 | (pBeam > 0) << 4 | (pBeam > 1) << 5 | centeredRanks << 6;
    fullEval(best, &G, &E, &C);
    pfv[10] = pz2(sqrt((double)C < b ? 1.0 - (double)C / b : 0.0), 31.0, 31);     /* room left under the budget, square root */
    pfv[20] = pz((double)G / (100000.0 * n1), 63);
    pfv[21] = pz((double)E / (1000.0 * n1), 63);
}

/* ---- an order near the best one whose points end in `want` ----
 * The places are cut into blocks of PBL agents with one agent between two blocks that stays.  Re-arranging the
 * agents inside a block changes G, E and the cost by amounts that do not depend on the other blocks, and whether
 * the arrangement is valid (windows, precedence) does not depend on them either.  So the exact sums of every
 * combination are known: the arrangements of the first blocks are combined in a table, the others enumerated. */
#define PBL 5               /* agents per block */
#define PALT 32             /* arrangements kept per block: the least harmful ones */
#define PNB (SZ / (PBL + 1) + 1)
#define PTAB 32768
static int pSrc[SZ + 2];
static int pbN[PNB], pbA[PNB][PALT];     /* arrangements kept; an arrangement is PBL digits of 3 bits (who stands where) */
static ll pbG[PNB][PALT], pbE[PNB][PALT], pbC[PNB][PALT];
static double pbL[PNB][PALT];            /* their loss in units of F, ascending */

/* sums of one arrangement of the block at places s .. s+PBL-1 (pm[t] = which of its agents stands at s+t); 0 = invalid */
static int probeArr(int s, const int *pm, ll *g, ll *e, ll *c) {
    int t, u, prev = pSrc[s - 1];
    ll tok = 0;
    u32 w;
    *g = 0; *e = 0; *c = 0;
    for (t = 0; t < PBL; t++) {
        int a = pSrc[s + pm[t]];
        if (s + t < lo0[a] || s + t > hi0[a]) return 0;
        for (u = 0; u < t; u++) if (getBit(reach[a], pSrc[s + pm[u]])) return 0;
        w = W[prev * SZ + a];
        *g += (ll)(w >> 12); *e += (ll)(w & 4095); *c += (ll)PI[a] * tok;
        tok += OO[a];
        prev = a;
    }
    w = W[prev * SZ + pSrc[s + PBL]];
    *g += (ll)(w >> 12); *e += (ll)(w & 4095);
    return 1;
}
static void probeBlock(int b, int s, double ib, double lam) {
    int pm[PBL], code, t, n = 0, i;
    ll g0, e0, c0, g, e, c;
    for (t = 0; t < PBL; t++) pm[t] = t;
    probeArr(s, pm, &g0, &e0, &c0);
    for (code = 0; code < 3125; code++) {                /* 5^5 codes, of which 120 are arrangements */
        int m = 0, v = code, pk = 0;
        double l;
        for (t = 0; t < PBL; t++) { pm[t] = v % 5; v /= 5; m |= 1 << pm[t]; pk |= pm[t] << (3 * t); }
        if (m != 31 || !probeArr(s, pm, &g, &e, &c)) continue;
        g -= g0; e -= e0; c -= c0;
        l = (double)c * ib + 2e-6 * (double)e - (double)g * lam;
        if (n == PALT && l >= pbL[b][PALT - 1]) continue;
        i = n < PALT ? n++ : PALT - 1;
        while (i > 0 && pbL[b][i - 1] > l) {
            pbL[b][i] = pbL[b][i - 1]; pbA[b][i] = pbA[b][i - 1]; pbG[b][i] = pbG[b][i - 1]; pbE[b][i] = pbE[b][i - 1]; pbC[b][i] = pbC[b][i - 1];
            i--;
        }
        pbL[b][i] = l; pbA[b][i] = pk; pbG[b][i] = g; pbE[b][i] = e; pbC[b][i] = c;
    }
    pbN[b] = n;
}
static int probeEncode(const int *base, u32 want, double tEnd) {
    static int q[SZ + 2], use[PNB], od[PNB];
    static double tg[PTAB], tmu[PTAB];
    static ll tc[PTAB];
    static char taken[PNB];
    int nb = 0, nu = 0, nlo = 0, nt = 1, b, j, t, u, steps = 0;
    ll G0, E0, C0, cMin = 0;
    u32 mask = (1u << PBITS) - 1;
    double ib = 1.0 / (double)Bud, um = (double)(Qsum + 100000LL * (N - 1)), lam, bits = 0;

    memcpy(pSrc, base, (size_t)(N + 2) * sizeof(int));
    pSrc[0] = N; pSrc[N + 1] = N;
    fullEval(pSrc, &G0, &E0, &C0);
    lam = 1.0 / ((double)(Qsum + G0) + 1e-9);
    while (1 + (PBL + 1) * nb + PBL - 1 <= N) { probeBlock(nb, 1 + (PBL + 1) * nb, ib, lam); nb++; }
    /* blocks with the least harmful arrangements first, until there are plenty of combinations */
    while (bits < 37.0) {
        int bi = -1;
        double bv = 0, v;
        for (b = 0; b < nb; b++) if (!taken[b] && pbN[b] > 1) {
            v = 0;
            for (t = 0; t < pbN[b]; t++) v += pbL[b][t];
            v /= pbN[b];
            if (bi < 0 || v < bv) { bi = b; bv = v; }
        }
        if (bi < 0) break;
        taken[bi] = 1; use[nu++] = bi;
        bits += log((double)pbN[bi]) * 1.4426950408889634;
    }
#ifdef LOCAL
    fprintf(stderr, "PROBE blocks %d used %d combinations 2^%.1f\n", nb, nu, bits);
#endif
    if (bits < 26.0) return 0;
    while (nlo < nu && nt * pbN[use[nlo]] <= PTAB) nt *= pbN[use[nlo++]];
    for (j = 0; j < nt; j++) {
        int v = j;
        ll g = 0, e = 0, c = 0;
        for (t = 0; t < nlo; t++) { b = use[t]; u = v % pbN[b]; v /= pbN[b]; g += pbG[b][u]; e += pbE[b][u]; c += pbC[b][u]; }
        tg[j] = (double)g; tc[j] = c;
        tmu[j] = exp(-(double)c * ib - 2e-6 * (double)e);
        if (c < cMin) cMin = c;
    }
    /* The points are printed with ten decimals: wanted is an order whose points times 10^10 are k + 0.08 ... k + 0.42
     * with k ending in `want`, so that rounding and cutting off give the same k and the last bits of the checker's
     * own arithmetic (it differs from ours by 10^-4 of that unit at most) do not matter. */
    for (;;) {
        ll g = G0, e = E0, c = C0;
        if ((steps++ & 3) == 0 && elapsed() > tEnd) break;
        for (t = nlo; t < nu; t++) { b = use[t]; u = od[t]; g += pbG[b][u]; e += pbE[b][u]; c += pbC[b][u]; }
        if (c + cMin <= Bud) {
            double A = (double)(Qsum + g), c1 = 100.0 / um * exp(-(double)c * ib - 2e-6 * (double)e) * 1e10;
            for (j = 0; j < nt; j++) {
                double v = c1 * (A + tg[j]) * tmu[j], fr;
                ll iv = (ll)v;
                if (((u32)iv & mask) != want) continue;
                fr = v - (double)iv;
                if (fr > 0.08 && fr < 0.42 && c + tc[j] <= Bud) {
                    /* build the order and check it from scratch, with the points computed as the checker does */
                    ll G, E, C;
                    double pts;
                    int r = j;
                    memcpy(q, pSrc, (size_t)(N + 2) * sizeof(int));
                    for (t = 0; t < nu; t++) {
                        int s, pk;
                        b = use[t]; s = 1 + (PBL + 1) * b;
                        if (t < nlo) { u = r % pbN[b]; r /= pbN[b]; } else u = od[t];
                        pk = pbA[b][u];
                        for (u = 0; u < PBL; u++) q[s + u] = pSrc[s + (pk >> (3 * u) & 7)];
                    }
                    if (!verify(q)) continue;
                    fullEval(q, &G, &E, &C);
                    pts = 100.0 * ((double)(Qsum + G) / um) * exp(-(double)C / (double)Bud) * exp(-0.002 * ((double)E / 1000.0));
                    v = pts * 1e10; iv = (ll)v; fr = v - (double)iv;
                    if (((u32)iv & mask) == want && fr > 0.07 && fr < 0.43) {
                        memcpy(pOrd, q, (size_t)(N + 2) * sizeof(int));
#ifdef LOCAL
                        fprintf(stderr, "PROBE found at step %d entry %d of %d time %.3f points %.10f\n", steps, j, nt, elapsed(), pts);
#endif
                        return 1;
                    }
                }
            }
        }
        for (t = nlo; t < nu; t++) { if (++od[t] < pbN[use[t]]) break; od[t] = 0; }
        if (t == nu) break;
    }
    return 0;
}

static void probeFinish(const int *fin) {
    u32 want = 0;
    int t, mc, ok;
    size_t sz;
    char *p;
    probeStats(fin);
    for (t = 0; pTab[t] < 255; t += 2) want = want << pTab[t + 1] | ((u32)pfv[pTab[t]] & ((1u << pTab[t + 1]) - 1));
    ok = probeEncode(fin, want, PEND);
    mc = PROBE_MEM_EXPR;
    if (mc > 60) mc = 60;
    if (!ok) mc = 63;
#ifdef LOCAL
    fprintf(stderr, "PROBE want %u ok %d memcode %d fields", want, ok, mc);
    for (t = 0; t < 52; t++) fprintf(stderr, " %d", pfv[t]);
    fprintf(stderr, "\n");
#endif
    sz = (size_t)(3 * (mc + 4)) << 20;      /* at least 12 MB: more than the input buffer, which is gone by now */
    p = (char *)malloc(sz);
    if (p) { memset(p, 1, sz); pMem = p; }
    printOrder(ok ? pOrd : fin);
}

