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
        vector<tuple<double,int,int,int>> cand; vector<int> c4;
        double thr = 1e-7; int LB = argc > 5 ? atoi(argv[5]) : 30;
        // double bridge: blocks B=[i..j], C=[j+1..k], D=[k+1..l]  ->  D C B   (C not empty)
        for (int i = 0; i < N; i++) for (int j = i; j < N && j - i < LB; j++) {
            double OB = pO[j+1] - pO[i], PB = pP[j+1] - pP[i];
            double e0 = -w(at(i-1), p[i]) - w(p[j], at(j+1));
            for (int k = j + 1; k < N - 1; k++) {
                double OC = pO[k+1] - pO[j+1], PC = pP[k+1] - pP[j+1];
                double e1 = e0 - w(p[k], p[k+1]) + w(at(i-1), p[k+1]) + w(p[k], p[i]);
                for (int l = k + 1; l < N && l - k <= LB; l++) {
                    double OD = pO[l+1] - pO[k+1], PD = pP[l+1] - pP[k+1];
                    double dC = OD * PC + OD * PB + OC * PB - OB * PC - OB * PD - OC * PD;
                    double dl = e1 - w(p[l], at(l+1)) + w(p[l], p[j+1]) + w(p[j], at(l+1)) - dC / (double)B;
                    if (dl > thr) { cand.emplace_back(dl, i, j, (int)c4.size()); c4.push_back(k); c4.push_back(l); }
                }
            }
        }
        sort(cand.rbegin(), cand.rend());
        bool done = true; int tried = 0;
        for (auto &t : cand) {
            int i = get<1>(t), j = get<2>(t), k = get<3>(t);
            int kk = c4[k], ll_ = c4[k + 1]; vector<int> q(p.begin(), p.begin() + i); q.insert(q.end(), p.begin() + kk + 1, p.begin() + ll_ + 1); q.insert(q.end(), p.begin() + j + 1, p.begin() + kk + 1); q.insert(q.end(), p.begin() + i, p.begin() + j + 1); q.insert(q.end(), p.begin() + ll_ + 1, p.end());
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
