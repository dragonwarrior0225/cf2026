// Local scorer written from the problem statement: ./scorer INSTANCE OUTPUT -> prints points (0 if invalid) and details
#include <bits/stdc++.h>
using namespace std;
int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage\n"); return 2; }
    FILE *f = fopen(argv[1], "r"); if (!f) { printf("0 noinst\n"); return 1; }
    int N; long long L0, B;
    if (fscanf(f, "%d %lld %lld", &N, &L0, &B) != 3) return 1;
    vector<double> Q(N + 1); vector<long long> O(N + 1), pin(N + 1), pout(N + 1);
    for (int i = 1; i <= N; i++) fscanf(f, "%lf %lld %lld %lld", &Q[i], &O[i], &pin[i], &pout[i]);
    vector<vector<double>> S(N + 1, vector<double>(N + 1)), R(N + 1, vector<double>(N + 1));
    for (int i = 1; i <= N; i++) for (int j = 1; j <= N; j++) fscanf(f, "%lf", &S[i][j]);
    for (int i = 1; i <= N; i++) for (int j = 1; j <= N; j++) fscanf(f, "%lf", &R[i][j]);
    int M; fscanf(f, "%d", &M);
    vector<pair<int,int>> E(M);
    for (auto &e : E) fscanf(f, "%d %d", &e.first, &e.second);
    vector<int> l(N + 1), r(N + 1);
    for (int i = 1; i <= N; i++) fscanf(f, "%d %d", &l[i], &r[i]);
    fclose(f);
    FILE *g = fopen(argv[2], "r"); if (!g) { printf("0 noout\n"); return 0; }
    vector<int> p(N + 1), pos(N + 1, 0);
    for (int k = 1; k <= N; k++) { if (fscanf(g, "%d", &p[k]) != 1) { printf("0 short_output\n"); return 0; }
        if (p[k] < 1 || p[k] > N || pos[p[k]]) { printf("0 not_permutation\n"); return 0; } pos[p[k]] = k; }
    int extra; if (fscanf(g, "%d", &extra) == 1) { printf("0 extra_tokens\n"); return 0; }
    fclose(g);
    for (auto &e : E) if (pos[e.first] >= pos[e.second]) { printf("0 precedence %d %d\n", e.first, e.second); return 0; }
    for (int i = 1; i <= N; i++) if (pos[i] < l[i] || pos[i] > r[i]) { printf("0 interval %d\n", i); return 0; }
    long long T = L0; __int128 cost = 0; double Qs = 0, G = 0, Er = 0;
    for (int k = 1; k <= N; k++) { int x = p[k]; cost += (__int128)pin[x] * T + (__int128)pout[x] * O[x]; T += O[x]; Qs += Q[x];
        if (k > 1) { G += S[p[k-1]][x]; Er += R[p[k-1]][x]; } }
    if (cost > (__int128)B) { printf("0 budget cost=%.0f B=%lld\n", (double)cost, B); return 0; }
    double U = Qs + 100.0 * (N - 1);
    double qf = U > 0 ? (Qs + G) / U : 1.0;
    double pts = 100.0 * qf * exp(-(double)cost / (double)B) * exp(-0.002 * Er);
    printf("%.10f qual=%.4f costfac=%.4f riskfac=%.4f G/edge=%.2f E/edge=%.4f cost/B=%.4f\n", pts, qf, exp(-(double)cost / (double)B), exp(-0.002 * Er),
           N > 1 ? G / (N - 1) : 0.0, N > 1 ? Er / (N - 1) : 0.0, (double)cost / (double)B);
    return 0;
}
