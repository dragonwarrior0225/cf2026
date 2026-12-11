// polish.cpp INSTANCE ORDER : exhaustive scan of all adjacent block exchanges (i<=j<k) and all swaps on the final order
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
        vector<double> pO(N + 1, 0), pP(N + 1, 0); for (int k = 0; k < N; k++) { pO[k+1] = pO[k] + O[p[k]]; pP[k+1] = pP[k] + P[p[k]]; }
        auto at = [&](int k) { return k < 0 || k >= N ? -1 : p[k]; };
        vector<tuple<double,int,int,int>> cand;
        double thr = 1e-7;
        for (int i = 0; i < N; i++) for (int j = i + 1; j < N; j++) {
            int a = p[i], b2 = p[j]; double de;
            if (j == i + 1) de = w(at(i-1), b2) + w(b2, a) + w(a, at(j+1)) - w(at(i-1), a) - w(a, b2) - w(b2, at(j+1));
            else de = w(at(i-1), b2) + w(b2, p[i+1]) + w(p[j-1], a) + w(a, at(j+1)) - w(at(i-1), a) - w(a, p[i+1]) - w(p[j-1], b2) - w(b2, at(j+1));
            double Ti = (double)L0 + pO[i], Tj = (double)L0 + pO[j], dO = (double)(O[b2] - O[a]);
            double dC = (double)P[b2] * Ti + (double)P[a] * (Tj + dO) - (double)P[a] * Ti - (double)P[b2] * Tj + dO * (pP[j] - pP[i+1]);
            double dl = de - dC / (double)B;
            if (dl > thr) cand.emplace_back(dl, i, j, 0);
        }
        sort(cand.rbegin(), cand.rend());
        bool done = true; int tried = 0;
        for (auto &t : cand) {
            int i = get<1>(t), j = get<2>(t), k = get<3>(t);
            vector<int> q = p; (void)k; swap(q[i], q[j]);
            bool ok2; double F2 = evalF(q, ok2); tried++;
            if (ok2 && F2 > F + 1e-12) { if (!moves) first = F2 - F; p = q; F = F2; moves++; done = false; break; }
            if (tried > 3000) break;
        }
        if (it == 0) fprintf(stderr, "improving by estimate: %zu\n", cand.size());
        if (done) break;
    }
    printf("%s F0 %.6f -> %.6f  gain %.4f%%  moves %d first %.5f%%\n", argv[1], F0, F, 100 * (F - F0), moves, 100 * first);
    if (argc > 4) { f = fopen(argv[4], "w"); for (int x : p) fprintf(f, "%d ", x + 1); fprintf(f, "\n"); fclose(f); }
    return 0;
}
