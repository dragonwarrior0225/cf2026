# Builds the version 8 dev source from the version 7 dev source (backup_v7/solution_dev.cpp, called v9/v19.cpp here)
# mk22.py: v19.cpp (= version 7 dev) -> v22.cpp = version 8 candidate, on instances with position windows:
#  (1) swaps of two blocks of equal length 2..bswN (no agent between them moves) in the guided step and in chains,
#  (2) a chain may start with a swap or a block swap of the step's row (they compete with its exchanges).
# Knobs (LOCAL only): BSW (bswN; 1 = no block swaps), PCS (1 = swap starts).
src = open('v9/v19.cpp').read()
def rep(old, new, cnt=1):
    global src
    assert src.count(old) == cnt, (old[:70], src.count(old))
    src = src.replace(old, new)

rep("#define MAXC 48\nstatic int cI[MAXC], cJ[MAXC], cK[MAXC];",
    "#define MAXC 64\nstatic int cI[MAXC], cJ[MAXC], cK[MAXC], cM[MAXC];")

gen = r'''/* Swap of the blocks [i1..i1+a-1] and [i2..i2+a-1] (listed with j = -4 and a in cM): every agent between the blocks keeps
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
            if (fsPos[u] <= j2) for (e = sStart[u]; e < sStart[u + 1]; e++) { int z = pos[sAdj[e]]; if (z > j1 && z <= j2) return n; }
            if (lpPos[v] >= i1) for (e = pStart[v]; e < pStart[v + 1]; e++) { int z = pos[pAdj[e]]; if (z >= i1 && z < i2) return n; }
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
'''
rep("static int nGS[SZ + 1], nGP[SZ + 1];    /* how many entries", gen + "static int nGS[SZ + 1], nGP[SZ + 1];    /* how many entries")
rep("        if (swaps && q >= p + 3) { PUT_S(p + 1, q) PUT_S(p, q - 1) }",
    "        if (swaps && q >= p + 3) { PUT_S(p + 1, q) PUT_S(p, q - 1) }\n"
    "        if (swaps && bswOn) for (t = 2; t <= bswN; t++) { n = putBsw(n, p + 1, q, t); n = putBsw(n, p - t + 1, q - t, t); }")
rep("        if (swaps && q > 1) PUT_S(q - 1, p)",
    "        if (swaps && q > 1) PUT_S(q - 1, p)\n"
    "        if (swaps && bswOn) for (t = 2; t <= bswN; t++) { if (q + t - 1 < p) n = putBsw(n, q, p + 1, t); if (p - t + 1 > q) n = putBsw(n, q - t, p - t + 1, t); }")

# block swap: light version (chains) and committed version (guided step)
bl = r'''static void bswLight(int i1, int i2, int a, double dC) {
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
    if (hasPrec) for (t = 0; t < a; t++) { precMoved(perm[i1 + t], i2 + t); precMoved(perm[i2 + t], i1 + t); }
    curG += (ll)(wn >> 12) - (ll)(wo >> 12); curE += (ll)(wn & 4095) - (ll)(wo & 4095); curCost += (ll)dC;
    slack -= dC;
}
'''
rep("static void chCommit(void) {", bl + "static void chCommit(void) {")
rep("                if (cJ[t] < 0) doSwap(cI[t], cK[t], cC[t]); else doExchange(cI[t], cJ[t], cK[t], cC[t]);",
    "                if (cJ[t] == -4) { bswLight(cI[t], cK[t], cM[t], cC[t]); chCommit(); }\n"
    "                else if (cJ[t] < 0) doSwap(cI[t], cK[t], cC[t]); else doExchange(cI[t], cJ[t], cK[t], cC[t]);")

# chains
rep("typedef struct { int i, j, k, q; double d, c, of; float e1, e2, e3; } ChCand;",
    "typedef struct { int i, j, k, q, m; double d, c, of; float e1, e2, e3; } ChCand;")
tk = r'''/* a block swap as a step of a chain (j = -4, block length m) */
static void chTakeB(int i1, int i2, int a, double dC, double tot) {
    int j1 = i1 + a - 1, j2 = i2 + a - 1;
    if (gNoJ == -4 && i1 == gNoI && i2 == gNoK) return;
    if (tot > gBestTot && dC <= slack && (gNoK < 0 || tot > 1e-10 || tot < -1e-10)) {
        gBestTot = tot; gHave = 1;
        gBc.i = i1; gBc.j = -4; gBc.k = i2; gBc.m = a; gBc.d = tot - gCum; gBc.c = dC;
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
        gTop.i = i1; gTop.j = -4; gTop.k = i2; gTop.m = a; gTop.q = q2; gTop.d = tot - gCum; gTop.c = dC; gTop.of = of;
        gNTop = 1; gOfThr = of;
    }
}
'''
rep("static void chRow(int x, int y, double wxy) {", tk + "static void chRow(int x, int y, double wxy) {")
rep("        if (cJ[t] < 0) chTakeS(cI[t], cK[t], cC[t], gCum + cD[t]);",
    "        if (cJ[t] == -4) chTakeB(cI[t], cK[t], cM[t], cC[t], gCum + cD[t]);\n        else if (cJ[t] < 0) chTakeS(cI[t], cK[t], cC[t], gCum + cD[t]);")
rep("""        if (gBc.j < 0) swapLight(gBc.i, gBc.k, gBc.c);""",
    """        if (gBc.j == -4) bswLight(gBc.i, gBc.k, gBc.m, gBc.c);
        else if (gBc.j < 0) swapLight(gBc.i, gBc.k, gBc.c);""")
rep("""    if (gNTop && gTop.j < 0) {
        ChCand z = gTop;
        swapLight(z.i, z.k, z.c);
        if (chainRepair(z.q, cum + z.d, depth + 1, thr, z.i, -1, z.k)) return 1;
        swapLight(z.i, z.k, -z.c);                                     /* undo */
        return 0;
    }""",
"""    if (gNTop && gTop.j == -4) {
        ChCand z = gTop;
        bswLight(z.i, z.k, z.m, z.c);
        if (chainRepair(z.q, cum + z.d, depth + 1, thr, z.i, -4, z.k)) return 1;
        bswLight(z.i, z.k, z.m, -z.c);                                 /* undo */
        return 0;
    }
    if (gNTop && gTop.j < 0) {
        ChCand z = gTop;
        swapLight(z.i, z.k, z.c);
        if (chainRepair(z.q, cum + z.d, depth + 1, thr, z.i, -1, z.k)) return 1;
        swapLight(z.i, z.k, -z.c);                                     /* undo */
        return 0;
    }""")
# chain starts
rep("    for (t = 0; t < n; t++) if (cJ[t] >= 0) chTake(cI[t], cJ[t], cK[t], cC[t], cD[t], cE1[t], cE2[t], cE3[t]);",
    "    for (t = 0; t < n; t++) {\n"
    "        if (cJ[t] >= 0) chTake(cI[t], cJ[t], cK[t], cC[t], cD[t], cE1[t], cE2[t], cE3[t]);\n"
    "        else if (pcS && bswOn) { if (cJ[t] == -4) chTakeB(cI[t], cK[t], cM[t], cC[t], cD[t]); else chTakeS(cI[t], cK[t], cC[t], cD[t]); }\n"
    "    }")

# description and notes
rep(""" * steps from candidate lists (cost-aware assignment duals), Lin-Kernighan style chains (of block exchanges, and of
 * swaps where position windows hold agents in place), exact validity limits,""",
""" * steps from candidate lists (cost-aware assignment duals), Lin-Kernighan style chains (of block exchanges, and of
 * swaps of single agents and of short blocks where position windows hold agents in place), exact validity limits,""")
rep(""" *       where a whole run of agents that fit together can move) plus the two swaps that create the pair, and
 *       one of the listed moves - or none - is drawn with Boltzmann weights.""",
""" *       where a whole run of agents that fit together can move) plus the two swaps that create the pair (with
 *       windows also the swaps of two blocks of 2-4 agents that create it), and one of the listed moves - or
 *       none - is drawn with Boltzmann weights.""")
rep("""/* all listed exchanges that create x->y, as continuations of the chain so far */
/* A swap as a step of a chain""", """/* A swap as a step of a chain""")
rep("""static void chRow(int x, int y, double wxy) {""", """/* all listed exchanges that create x->y, as continuations of the chain so far */
static void chRow(int x, int y, double wxy) {""")
rep("""    for (t = 0; t < n; t++) {
        if (cJ[t] >= 0) chTake(cI[t], cJ[t], cK[t], cC[t], cD[t], cE1[t], cE2[t], cE3[t]);
        else if (pcS""", """    for (t = 0; t < n; t++) {                 /* with windows, a chain may also start with a swap or a block swap */
        if (cJ[t] >= 0) chTake(cI[t], cJ[t], cK[t], cC[t], cD[t], cE1[t], cE2[t], cE3[t]);
        else if (pcS""")
rep("    hasCons = hasPrec | hasWin;\n", "    hasCons = hasPrec | hasWin;\n    { int nar = 0; for (i = 0; i < N; i++) if ((double)(hi0[i] - lo0[i]) < 0.1 * N) nar++; bswOn = nar >= bswGate * N; }\n")
rep('      if ((s = getenv("PCD")) != NULL) pcD = atoi(s);',
    '      if ((s = getenv("PCD")) != NULL) pcD = atoi(s);\n      if ((s = getenv("BSW")) != NULL) bswN = atoi(s);\n      if ((s = getenv("PCS")) != NULL) pcS = atoi(s);\n      if ((s = getenv("BSG")) != NULL) bswGate = atof(s);')
open('v9/v22.cpp', 'w').write(src)
print('ok', len(src))
