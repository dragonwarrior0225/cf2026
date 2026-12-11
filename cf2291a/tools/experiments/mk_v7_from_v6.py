# mk19.py: v6f.cpp (= tools/solution_dev.cpp, version 6) -> v19.cpp = version 7 candidate:
# swaps of two agents are also steps of a chain (position windows keep most agents where they are, so a chain of block
# exchanges, which shifts every agent between the cuts, is blocked; a swap moves only the two agents).
# Knob (LOCAL only): PCD = 0 off, 1 on instances with position windows, 2 always, 3 with any constraint.
src = open('v9/v6f.cpp').read()
def rep(old, new, cnt=1):
    global src
    assert src.count(old) == cnt, (old[:70], src.count(old))
    src = src.replace(old, new)

# 1. swap without the bookkeeping of a committed move (a chain applies and undoes it)
rep("static void doSwap(int a, int b, double dC) {", "static void swapLight(int a, int b, double dC) {")
rep("""    curG += (ll)(wn >> 12) - (ll)(wo >> 12); curE += (ll)(wn & 4095) - (ll)(wo & 4095); curCost += (ll)dC;
    refreshF();
    noteBest();
}
/* swap of the elements at positions a and b */""",
"""    curG += (ll)(wn >> 12) - (ll)(wo >> 12); curE += (ll)(wn & 4095) - (ll)(wo & 4095); curCost += (ll)dC;
    slack -= dC;
}
static void doSwap(int a, int b, double dC) {
    swapLight(a, b, dC);
    refreshF();
    noteBest();
}
/* swap of the elements at positions a and b */""")

# 2. rows inside a chain (swaps == 2) list the swaps too, with the short lists of a chain
rep("#define LSKIP(t, ng) (!swaps && ((t) < (ng) ? (t) >= inG : (t) - (ng) >= inL))",
    "#define LSKIP(t, ng) (swaps != 1 && ((t) < (ng) ? (t) >= inG : (t) - (ng) >= inL))")

# 3. a swap as a step of a chain
tk = r'''/* A swap as a step of a chain (listed with j = -1).  Where position windows hold most agents near their places,
 * an exchange of two blocks, which moves every agent between its cuts, is rarely allowed; a swap moves only two
 * agents, so chains through swaps reach orders that chains of exchanges cannot (+0.4 % on instances where half
 * the agents have windows, +0.9 % where the windows are narrow). */
#ifdef LOCAL
static int pcD = 1;
#else
#define pcD 1
#endif
static void chTakeS(int a, int b, double dC, double tot) {
    if (gNoJ == -1 && a == gNoI && b == gNoK) return;     /* the swap that would undo the previous one */
    if (tot > gBestTot && dC <= slack && (gNoK < 0 || tot > 1e-10 || tot < -1e-10)) {
        gBestTot = tot; gHave = 1;
        gBc.i = a; gBc.j = -1; gBc.k = b; gBc.d = tot - gCum; gBc.c = dC;
        return;
    }
    if (gCap) {
        int u = perm[a], v = perm[b], q2 = -1, cc = N, ff = N;
        double w = 1e300, of, e;
        e = (double)LW[perm[a - 1] * SZ + v]; if (a > 1) { w = e; q2 = a - 1; cc = perm[a - 1]; ff = v; }
        e = (double)LW[v * SZ + perm[a + 1]]; if (e < w) { w = e; q2 = a; cc = v; ff = perm[a + 1]; }
        e = (double)LW[perm[b - 1] * SZ + u]; if (e < w) { w = e; q2 = b - 1; cc = perm[b - 1]; ff = u; }
        e = (double)LW[u * SZ + perm[b + 1]]; if (b < N && e < w) { w = e; q2 = b; cc = u; ff = perm[b + 1]; }
        of = tot - w + (bestOutW[cc] > bestInW[ff] ? bestOutW[cc] : bestInW[ff]);
        if (of <= gOfThr) return;
        gTop.i = a; gTop.j = -1; gTop.k = b; gTop.q = q2; gTop.d = tot - gCum; gTop.c = dC; gTop.of = of;
        gNTop = 1; gOfThr = of;
    }
}
'''
rep("static void chRow(int x, int y, double wxy) {", tk + "static void chRow(int x, int y, double wxy) {")
a = src.index("static void chRow(int x, int y, double wxy) {")
b = src.index("}", a)
body = src[a:b + 1]
assert "int n = rowEnum(x, y, wxy, 0), t;" in body and "chTake(cI[t], cJ[t], cK[t], cC[t], gCum + cD[t], cE1[t], cE2[t], cE3[t]);" in body, body
newbody = body.replace("int n = rowEnum(x, y, wxy, 0), t;", "int n = rowEnum(x, y, wxy, pcD == 2 || (pcD == 1 && hasWin) || (pcD == 3 && hasCons) ? 2 : 0), t;")
newbody = newbody.replace("for (t = 0; t < n; t++) chTake(cI[t], cJ[t], cK[t], cC[t], gCum + cD[t], cE1[t], cE2[t], cE3[t]);",
    "for (t = 0; t < n; t++) {\n        if (cJ[t] < 0) chTakeS(cI[t], cK[t], cC[t], gCum + cD[t]);\n        else chTake(cI[t], cJ[t], cK[t], cC[t], gCum + cD[t], cE1[t], cE2[t], cE3[t]);\n    }")
src = src[:a] + newbody + src[b + 1:]

# 4. end of a level: a swap is applied / followed / undone like an exchange
rep("""    if (gHave) {
        applyLight(gBc.i, gBc.j, gBc.k, gBc.c, gBc.e1, gBc.e2, gBc.e3);
        return 1;
    }
    if (gNTop) {
        ChCand z = gTop;""",
"""    if (gHave) {
        if (gBc.j < 0) swapLight(gBc.i, gBc.k, gBc.c);
        else applyLight(gBc.i, gBc.j, gBc.k, gBc.c, gBc.e1, gBc.e2, gBc.e3);
        return 1;
    }
    if (gNTop && gTop.j < 0) {
        ChCand z = gTop;
        swapLight(z.i, z.k, z.c);
        if (chainRepair(z.q, cum + z.d, depth + 1, thr, z.i, -1, z.k)) return 1;
        swapLight(z.i, z.k, -z.c);                                     /* undo */
        return 0;
    }
    if (gNTop) {
        ChCand z = gTop;""")

# 5. knob
rep('      if ((s = getenv("CHECK")) != NULL) chkOn = atoi(s);',
    '      if ((s = getenv("CHECK")) != NULL) chkOn = atoi(s);\n      if ((s = getenv("PCD")) != NULL) pcD = atoi(s);')
open('v9/v19.cpp', 'w').write(src)
print('ok', len(src))
