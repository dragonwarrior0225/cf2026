// pm.cpp INSTANCE ORDER [MAXIT] [OUT]: for every given precedence pair u -> v, take both agents out and put them back at any two places
// (exact F evaluation of the best ones), steepest descent until none improves.  Constraints checked by brute force.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N, M; ll L0, B; vector<double> Q; vector<ll> O, P, PO; vector<vector<double>> S, R; vector<int> lo, hi; vector<pair<int,int>> pr;
double Qs;
double evalF(const vector<int>& p, bool &ok) {
    double G = 0, E = 0; ll c = 0, tok = L0; vector<int> pos(N);
    for (int k = 0; k < N; k++) { int x = p[k]; pos[x] = k; c += P[x] * tok + PO[x] * O[x]; tok += O[x]; if (k) { G += S[p[k-1]][x]; E += R[p[k-1]][x]; } }
    ok = c <= B;
    for (int i = 0; i < N && ok; i++) if (pos[i] + 1 < lo[i] || pos[i] + 1 > hi[i]) ok = false;
    for (auto &e : pr) if (pos[e.first] >= pos[e.second]) { ok = false; break; }
    return log(Qs + G) - (double)c / (double)B - 0.002 * E;
}
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "r"); if (!fscanf(f, "%d %lld %lld", &N, &L0, &B)) return 1;
    Q.resize(N); O.resize(N); P.resize(N); PO.resize(N); S.assign(N, vector<double>(N)); R = S; lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) if (fscanf(f, "%lf %lld %lld %lld", &Q[i], &O[i], &P[i], &PO[i]) != 4) return 1;
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) if (fscanf(f, "%lf", &S[i][j]) != 1) return 1;
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) if (fscanf(f, "%lf", &R[i][j]) != 1) return 1;
    if (fscanf(f, "%d", &M) != 1) return 1; pr.resize(M);
    for (auto &e : pr) { if (fscanf(f, "%d %d", &e.first, &e.second) != 2) return 1; e.first--; e.second--; }
    for (int i = 0; i < N; i++) if (fscanf(f, "%d %d", &lo[i], &hi[i]) != 2) return 1;
    fclose(f); Qs = 0; for (double q : Q) Qs += q;
    vector<int> p(N); f = fopen(argv[2], "r"); for (int &x : p) { if (fscanf(f, "%d", &x) != 1) return 1; x--; } fclose(f);
    int maxIt = argc > 3 ? atoi(argv[3]) : 1000;
    bool ok; double F0 = evalF(p, ok), F = F0; int moves = 0; double first = 0;
    vector<vector<char>> before(N, vector<char>(N, 0)); // before[u][v]: u must precede v (direct edges only is not enough -> closure)
    for (auto &e : pr) before[e.first][e.second] = 1;
    for (int k = 0; k < N; k++) for (int i = 0; i < N; i++) if (before[i][k]) for (int j = 0; j < N; j++) if (before[k][j]) before[i][j] = 1;
    for (int it = 0; it < maxIt; it++) {
        double G = 0; for (int k = 1; k < N; k++) G += S[p[k-1]][p[k]];
        double lam = 1.0 / (Qs + G);
        auto w = [&](int a, int b) -> double { if (a < 0 || b < 0) return 0.0; return lam * S[a][b] - 0.002 * R[a][b]; };
        vector<int> pos(N); for (int k = 0; k < N; k++) pos[p[k]] = k;
        vector<tuple<double,int,int,int,int>> cand;
        double thr = 1e-7;
        // value of the present order in the linear model, relative: only differences matter
        for (auto &e : pr) {
            int u = e.first, v = e.second;
            vector<int> r; r.reserve(N); for (int k = 0; k < N; k++) if (p[k] != u && p[k] != v) r.push_back(p[k]);
            int n = (int)r.size();
            vector<double> pO(n + 1, 0), pP(n + 1, 0); for (int k = 0; k < n; k++) { pO[k+1] = pO[k] + O[r[k]]; pP[k+1] = pP[k] + P[r[k]]; }
            auto at = [&](int k) { return k < 0 || k >= n ? -1 : r[k]; };
            // allowed gaps by precedence (gap g = before r[g]); u: after its last predecessor, before its first successor (v apart)
            int uLo = 0, uHi = n, vLo = 0, vHi = n;
            for (int k = 0; k < n; k++) { int a = r[k]; if (before[a][u]) uLo = k + 1; if (before[a][v]) vLo = k + 1; }
            for (int k = n - 1; k >= 0; k--) { int a = r[k]; if (before[u][a]) uHi = k; if (before[v][a]) vHi = k; }
            // linear value of a placement (g1 <= g2), against the order without both agents
            auto val = [&](int g1, int g2) -> double {
                double de, dc;
                if (g1 == g2) de = w(at(g1-1), u) + w(u, v) + w(v, at(g1)) - w(at(g1-1), at(g1));
                else de = w(at(g1-1), u) + w(u, at(g1)) - w(at(g1-1), at(g1)) + w(at(g2-1), v) + w(v, at(g2)) - w(at(g2-1), at(g2));
                dc = (double)P[u] * ((double)L0 + pO[g1]) + (double)O[u] * (pP[n] - pP[g1]) + (double)P[v] * ((double)L0 + pO[g2]) + (double)O[v] * (pP[n] - pP[g2]) + (double)O[u] * (double)P[v];
                return de - dc / (double)B;
            };
            // present placement
            int cu = 0, cv = 0; for (int k = 0; k < pos[u]; k++) if (p[k] != v) cu++; for (int k = 0; k < pos[v]; k++) if (p[k] != u) cv++;
            double cur = val(cu, cv);
            for (int g1 = uLo; g1 <= uHi; g1++) for (int g2 = max(g1, vLo); g2 <= vHi; g2++) {
                if (g1 == cu && g2 == cv) continue;
                double dl = val(g1, g2) - cur;
                if (dl > thr) cand.emplace_back(dl, u, v, g1, g2);
            }
        }
        sort(cand.rbegin(), cand.rend());
        bool done = true; int tried = 0;
        for (auto &t : cand) {
            int u = get<1>(t), v = get<2>(t), g1 = get<3>(t), g2 = get<4>(t);
            vector<int> r, q; for (int k = 0; k < N; k++) if (p[k] != u && p[k] != v) r.push_back(p[k]);
            for (int g = 0; g <= (int)r.size(); g++) { if (g == g1) q.push_back(u); if (g == g2) q.push_back(v); if (g < (int)r.size()) q.push_back(r[g]); }
            bool ok2; double F2 = evalF(q, ok2); tried++;
            if (ok2 && F2 > F + 1e-12) { if (!moves) first = F2 - F; int du = 0, dv = 0; for (int k = 0; k < N; k++) { if (q[k] == u) du = k; if (q[k] == v) dv = k; }
                vector<int> ps(N); for (int k = 0; k < N; k++) ps[p[k]] = k;
                if (moves < 12) fprintf(stderr, "  move %d: u %d->%d v %d->%d gain %.5f%% (est %.5f%%)\n", moves, ps[u], du, ps[v], dv, 100 * (F2 - F), 100 * get<0>(t));
                p = q; F = F2; moves++; done = false; break; }
            if (tried > 3000) break;
        }
        if (it == 0) fprintf(stderr, "improving by estimate: %zu\n", cand.size());
        if (done) break;
    }
    printf("%s F0 %.6f -> %.6f  gain %.4f%%  moves %d first %.5f%%\n", argv[1], F0, F, 100 * (F - F0), moves, 100 * first);
    if (argc > 4) { f = fopen(argv[4], "w"); for (int x : p) fprintf(f, "%d ", x + 1); fprintf(f, "\n"); fclose(f); }
    return 0;
}
