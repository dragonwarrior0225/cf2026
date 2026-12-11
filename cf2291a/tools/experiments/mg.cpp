// mg.cpp INSTANCE ORDER [MAXIT] [OUT] [L]: best interleaving of two adjacent blocks of up to L agents that keeps the order inside each block (exact DP)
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
    int L = argc > 5 ? atoi(argv[5]) : 40;
    for (int it = 0; it < maxIt; it++) {
        double G = 0; for (int k = 1; k < N; k++) G += S[p[k-1]][p[k]];
        double lam = 1.0 / (Qs + G);
        auto w = [&](int a, int b) -> double { if (a < 0 || b < 0) return 0.0; return lam * S[a][b] - 0.002 * R[a][b]; };
        vector<double> pO(N + 1, 0); for (int k = 0; k < N; k++) pO[k+1] = pO[k] + O[p[k]];
        double bestGain = 1e-9; vector<int> bestQ;
        for (int s = 1; s < N; s++) {
            int la = min(L, s), lb = min(L, N - s), a0 = s - la;   // A = p[a0..s-1], B = p[s..s+lb-1]
            const int *A = &p[a0], *Bk = &p[s];
            int prev = a0 > 0 ? p[a0 - 1] : -1, next = s + lb < N ? p[s + lb] : -1;
            // need[j]: how many agents of A must stand before B[j] (precedence); windows by position a0 + i + j
            vector<int> need(lb, 0);
            for (int j = 0; j < lb; j++) for (int i = la - 1; i >= 0; i--) if (before[A[i]][Bk[j]]) { need[j] = i + 1; break; }
            vector<double> oA(la + 1, 0), oB(lb + 1, 0);
            for (int i = 0; i < la; i++) oA[i+1] = oA[i] + O[A[i]];
            for (int j = 0; j < lb; j++) oB[j+1] = oB[j] + O[Bk[j]];
            double tok0 = (double)L0 + pO[a0];
            const double NEG = -1e300;
            // f[i][j][t]: best value with i of A and j of B placed, the last one from A (t=0) or B (t=1)
            vector<double> f((la + 1) * (lb + 1) * 2, NEG); vector<char> bp((la + 1) * (lb + 1) * 2, -1);
            auto id = [&](int i, int j, int t) { return ((i * (lb + 1)) + j) * 2 + t; };
            for (int i = 0; i <= la; i++) for (int j = 0; j <= lb; j++) for (int t = 0; t < 2; t++) {
                double cur; int last;
                if (i == 0 && j == 0) { if (t) continue; cur = 0; last = prev; }
                else { cur = f[id(i, j, t)]; if (cur == NEG) continue; if (t == 0) { if (i == 0) continue; last = A[i-1]; } else { if (j == 0) continue; last = Bk[j-1]; } }
                int place = a0 + i + j + 1; double tok = tok0 + oA[i] + oB[j];
                if (i < la) { int x = A[i]; if (place >= lo[x] && place <= hi[x]) { double v = cur + w(last, x) - (double)P[x] * tok / (double)B; int d = id(i + 1, j, 0); if (v > f[d]) { f[d] = v; bp[d] = (char)t; } } }
                if (j < lb && i >= need[j]) { int x = Bk[j]; if (place >= lo[x] && place <= hi[x]) { double v = cur + w(last, x) - (double)P[x] * tok / (double)B; int d = id(i, j + 1, 1); if (v > f[d]) { f[d] = v; bp[d] = (char)t; } } }
            }
            double e0 = f[id(la, lb, 0)], e1 = f[id(la, lb, 1)];
            if (e0 != NEG) e0 += w(A[la-1], next); if (e1 != NEG) e1 += w(Bk[lb-1], next);
            // the present order = all of A, then all of B
            double cur = 0; { int last = prev; double tok = tok0; for (int k = a0; k < s + lb; k++) { cur += w(last, p[k]) - (double)P[p[k]] * tok / (double)B; tok += O[p[k]]; last = p[k]; } cur += w(last, next); }
            int t = e0 >= e1 ? 0 : 1; double best = max(e0, e1);
            if (best - cur > bestGain) {
                vector<int> seq; int i = la, j = lb;
                while (i > 0 || j > 0) { int d = id(i, j, t); int pt = bp[d]; if (t == 0) { seq.push_back(A[i-1]); i--; } else { seq.push_back(Bk[j-1]); j--; } t = pt; }
                reverse(seq.begin(), seq.end());
                vector<int> q = p; for (int k = 0; k < la + lb; k++) q[a0 + k] = seq[k];
                bool ok2; double F2 = evalF(q, ok2);
                if (ok2 && F2 > F + 1e-12 && F2 - F > bestGain) { bestGain = F2 - F; bestQ = q; }
            }
        }
        if (bestQ.empty()) break;
        if (!moves) first = bestGain;
        if (moves < 10) { int ch = 0; for (int k = 0; k < N; k++) if (bestQ[k] != p[k]) ch++; fprintf(stderr, "  merge %d: gain %.5f%% places changed %d\n", moves, 100 * bestGain, ch); }
        p = bestQ; F += bestGain; moves++;
    }
    { bool ok3; double Fc = evalF(p, ok3); F = Fc; }
    printf("%s F0 %.6f -> %.6f  gain %.4f%%  moves %d first %.5f%%\n", argv[1], F0, F, 100 * (F - F0), moves, 100 * first);
    if (argc > 4) { f = fopen(argv[4], "w"); for (int x : p) fprintf(f, "%d ", x + 1); fprintf(f, "\n"); fclose(f); }
    return 0;
}
