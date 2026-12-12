// Prototype: beam-search window repair on a given order (post-optimizer test).
// usage: beam INSTANCE ORDER L D SECONDS [HEDGE]  -> prints start F, end F, gains; writes improved order to stdout? (stderr stats)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull;
int N; ll L0, Bud; vector<double> Q, O, PI, PO; vector<vector<double>> S, R;
vector<int> lo, hi; vector<vector<int>> succ, pred;
double QS;
static double fullF(const vector<int>& p, double* costOut = nullptr, double* Gout = nullptr) {
    double T = L0, C = 0, G = 0, E = 0;
    for (int k = 0; k < N; k++) { int x = p[k]; C += PI[x] * T + PO[x] * O[x]; T += O[x]; if (k) { G += S[p[k-1]][x]; E += R[p[k-1]][x]; } }
    if (costOut) *costOut = C; if (Gout) *Gout = G;
    return log(QS + G) - C / (double)Bud - 0.002 * E;
}
struct Node { ull s0, s1; int last; int par; double g, f, T; };
int main(int argc, char** argv) {
    FILE* f = fopen(argv[1], "r");
    double tmp; fscanf(f, "%d %lld %lld", &N, &L0, &Bud);
    Q.resize(N); O.resize(N); PI.resize(N); PO.resize(N);
    for (int i = 0; i < N; i++) fscanf(f, "%lf %lf %lf %lf", &Q[i], &O[i], &PI[i], &PO[i]);
    S.assign(N, vector<double>(N)); R.assign(N, vector<double>(N));
    for (auto& r : S) for (auto& v : r) fscanf(f, "%lf", &v);
    for (auto& r : R) for (auto& v : r) fscanf(f, "%lf", &v);
    int M; fscanf(f, "%d", &M); succ.resize(N); pred.resize(N);
    for (int e = 0; e < M; e++) { int a, b; fscanf(f, "%d %d", &a, &b); a--; b--; succ[a].push_back(b); pred[b].push_back(a); }
    lo.resize(N); hi.resize(N); for (int i = 0; i < N; i++) fscanf(f, "%d %d", &lo[i], &hi[i]);
    fclose(f);
    QS = 0; for (double q : Q) QS += q;
    vector<int> p(N); { FILE* g = fopen(argv[2], "r"); for (int i = 0; i < N; i++) { fscanf(g, "%d", &p[i]); p[i]--; } fclose(g); }
    int L = atoi(argv[3]), D = atoi(argv[4]); double secs = atof(argv[5]); int hEdge = argc > 6 ? atoi(argv[6]) : 0;
    vector<int> smithRank(N); { vector<int> o(N); iota(o.begin(), o.end(), 0); sort(o.begin(), o.end(), [&](int a, int b){ return O[a] * PI[b] < O[b] * PI[a]; }); for (int i = 0; i < N; i++) smithRank[o[i]] = i; }
    double cost0, G0; double F0 = fullF(p, &cost0, &G0), Fcur = F0, costCur = cost0;
    mt19937_64 rng(12345);
    auto t0 = chrono::steady_clock::now();
    auto el = [&]{ return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };
    int tries = 0, gains = 0; vector<int> pos(N);
    while (el() < secs) {
        tries++;
        int Lx = min(L, N); int a = (int)(rng() % (ull)(N - Lx + 1)); int b = a + Lx; // segment positions [a,b)
        vector<int> seg(p.begin() + a, p.begin() + b);
        vector<int> idx(N, -1); for (int i = 0; i < Lx; i++) idx[seg[i]] = i;
        // precedence inside segment: predecessor masks
        vector<ull> pm0(Lx, 0), pm1(Lx, 0);
        for (int i = 0; i < Lx; i++) for (int u : pred[seg[i]]) if (idx[u] >= 0) { int j = idx[u]; if (j < 64) pm0[i] |= 1ULL << j; else pm1[i] |= 1ULL << (j - 64); }
        double Tstart = L0; for (int k = 0; k < a; k++) Tstart += O[p[k]];
        int prevAg = a > 0 ? p[a - 1] : -1, nextAg = b < N ? p[b] : -1;
        double G = 0; { double c; fullF(p, &c, &G); }
        double lam = 1.0 / (QS + G);
        auto ev = [&](int x, int y) { return lam * S[x][y] - 0.002 * R[x][y]; };
        // segment order in Smith rank for the cost bound of the rest
        vector<int> sm(Lx); iota(sm.begin(), sm.end(), 0); sort(sm.begin(), sm.end(), [&](int i, int j){ return smithRank[seg[i]] < smithRank[seg[j]]; });
        // old segment value (linearised): edges incl. boundary + cost of segment jobs
        double oldV = 0; { double T = Tstart; for (int i = 0; i < Lx; i++) { int x = seg[i]; oldV -= (PI[x] * T) / Bud; T += O[x]; if (i) oldV += ev(seg[i-1], x); } if (prevAg >= 0) oldV += ev(prevAg, seg[0]); if (nextAg >= 0) oldV += ev(seg[Lx-1], nextAg); }
        vector<Node> all; all.reserve((size_t)D * Lx * 2);
        vector<int> beam;
        all.push_back({0, 0, -1, -1, 0.0, 0.0, Tstart}); beam.push_back(0);
        unordered_map<ull, int> best; best.reserve(D * Lx * 4);
        vector<double> restO(Lx + 1), restP(Lx + 1);
        for (int depth = 0; depth < Lx; depth++) {
            best.clear(); vector<int> nb;
            int position = a + depth + 1; // 1-based position of the next job
            for (int ni : beam) {
                Node nd = all[ni];
                // rest in Smith order: prefix sums of O (before) and pin (after)
                vector<int> rest; rest.reserve(Lx);
                for (int i : sm) { bool in = i < 64 ? (nd.s0 >> i) & 1 : (nd.s1 >> (i - 64)) & 1; if (!in) rest.push_back(i); }
                int rn = rest.size(); double PINr = 0, Cr = 0, ob = 0;
                vector<double> oBefore(rn), pAfter(rn);
                for (int t = 0; t < rn; t++) { oBefore[t] = ob; ob += O[seg[rest[t]]]; }
                double pa = 0; for (int t = rn - 1; t >= 0; t--) { pAfter[t] = pa; pa += PI[seg[rest[t]]]; }
                PINr = pa; for (int t = 0; t < rn; t++) Cr += PI[seg[rest[t]]] * oBefore[t];
                for (int t = 0; t < rn; t++) {
                    int i = rest[t], x = seg[i];
                    if (position < lo[x] || position > hi[x]) continue;
                    if ((pm0[i] & ~nd.s0) || (pm1[i] & ~nd.s1)) continue;
                    double g = nd.g - PI[x] * nd.T / Bud;
                    if (nd.last >= 0) g += ev(seg[nd.last], x); else if (prevAg >= 0) g += ev(prevAg, x);
                    double T2 = nd.T + O[x];
                    if (depth == Lx - 1 && nextAg >= 0) g += ev(x, nextAg);
                    // cost bound of the remaining jobs (Smith order, ignoring constraints)
                    double Cr2 = Cr - O[x] * pAfter[t] - PI[x] * oBefore[t];
                    double h = -(T2 * (PINr - PI[x]) + Cr2) / Bud;
                    ull s0 = nd.s0, s1 = nd.s1; if (i < 64) s0 |= 1ULL << i; else s1 |= 1ULL << (i - 64);
                    ull key = (s0 * 0x9E3779B97F4A7C15ULL) ^ (s1 * 0xC2B2AE3D27D4EB4FULL) ^ ((ull)i * 0x165667B19E3779F9ULL);
                    double fval = g + h;
                    auto it = best.find(key);
                    if (it != best.end()) { Node& o = all[it->second]; if (o.g >= g) continue; o.g = g; o.f = fval; o.par = ni; continue; }
                    all.push_back({s0, s1, i, ni, g, fval, T2}); best[key] = (int)all.size() - 1; nb.push_back((int)all.size() - 1);
                }
            }
            if (nb.empty()) { beam.clear(); break; }
            if ((int)nb.size() > D) { nth_element(nb.begin(), nb.begin() + D, nb.end(), [&](int x, int y){ return all[x].f > all[y].f; }); nb.resize(D); }
            beam = nb;
        }
        if (beam.empty()) continue;
        int bi = *max_element(beam.begin(), beam.end(), [&](int x, int y){ return all[x].g < all[y].g; });
        if (all[bi].g <= oldV + 1e-12) continue;
        vector<int> ns(Lx); { int k = Lx - 1, c = bi; while (c > 0 && k >= 0) { ns[k--] = seg[all[c].last]; c = all[c].par; } }
        vector<int> q = p; for (int i = 0; i < Lx; i++) q[a + i] = ns[i];
        double c2; double F2 = fullF(q, &c2);
        if (F2 > Fcur + 1e-12 && c2 <= Bud) { p = q; Fcur = F2; gains++; }
    }
    fprintf(stderr, "L=%d D=%d tries %d gains %d F %.6f -> %.6f (%+.4f%% score)\n", L, D, tries, gains, F0, Fcur, 100 * (exp(Fcur - F0) - 1));
    for (int i = 0; i < N; i++) printf("%d ", p[i] + 1); printf("\n");
}
