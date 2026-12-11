// beam.cpp INSTANCE REF_ORDER WIDTH [BRANCH] > order : free beam search over prefixes, dominance on (set placed, last agent),
// guide = value of the prefix (edges linearised at the gain of the reference order, minus cost so far / B).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef unsigned long long ull;
int N, M; ll L0, B; vector<double> Q; vector<ll> O, P, PO; vector<vector<double>> S, R; vector<int> lo, hi;
struct BS { ull w[8]; };
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "r"); if (!fscanf(f, "%d %lld %lld", &N, &L0, &B)) return 1;
    Q.resize(N); O.resize(N); P.resize(N); PO.resize(N); S.assign(N, vector<double>(N)); R = S; lo.resize(N); hi.resize(N);
    for (int i = 0; i < N; i++) if (fscanf(f, "%lf %lld %lld %lld", &Q[i], &O[i], &P[i], &PO[i]) != 4) return 1;
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) if (fscanf(f, "%lf", &S[i][j]) != 1) return 1;
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) if (fscanf(f, "%lf", &R[i][j]) != 1) return 1;
    if (fscanf(f, "%d", &M) != 1) return 1;
    vector<vector<int>> pr(N), su(N);
    for (int e = 0; e < M; e++) { int u, v; if (fscanf(f, "%d %d", &u, &v) != 2) return 1; u--; v--; pr[v].push_back(u); su[u].push_back(v); }
    for (int i = 0; i < N; i++) if (fscanf(f, "%d %d", &lo[i], &hi[i]) != 2) return 1;
    fclose(f);
    double Qs = 0; for (double q : Q) Qs += q;
    vector<int> ref(N); f = fopen(argv[2], "r"); for (int &x : ref) { if (fscanf(f, "%d", &x) != 1) return 1; x--; } fclose(f);
    double G = 0; for (int k = 1; k < N; k++) G += S[ref[k-1]][ref[k]];
    double lam = 1.0 / (Qs + G);
    int W = atoi(argv[3]), BR = argc > 4 ? atoi(argv[4]) : 12;
    // closure for window tightening
    vector<BS> anc(N), predM(N); for (auto &b : anc) memset(&b, 0, sizeof(b)); predM = anc;
    vector<int> indeg(N, 0), topo; for (int v = 0; v < N; v++) indeg[v] = pr[v].size();
    for (int v = 0; v < N; v++) if (!indeg[v]) topo.push_back(v);
    for (size_t h = 0; h < topo.size(); h++) { int u = topo[h]; for (int v : su[u]) { for (int w = 0; w < 8; w++) anc[v].w[w] |= anc[u].w[w]; anc[v].w[u >> 6] |= 1ULL << (u & 63); if (!--indeg[v]) topo.push_back(v); } }
    vector<int> nAnc(N, 0), nDes(N, 0);
    for (int v = 0; v < N; v++) for (int u = 0; u < N; u++) if (anc[v].w[u >> 6] >> (u & 63) & 1) { nAnc[v]++; nDes[u]++; }
    for (int v = 0; v < N; v++) { lo[v] = max(lo[v], nAnc[v] + 1); hi[v] = min(hi[v], N - nDes[v]); for (int u : pr[v]) predM[v].w[u >> 6] |= 1ULL << (u & 63); }
    for (int v : topo) for (int u : pr[v]) lo[v] = max(lo[v], lo[u] + 1);
    for (int h = N - 1; h >= 0; h--) { int u = topo[h]; for (int v : su[u]) hi[u] = min(hi[u], hi[v] - 1); }
    vector<BS> due(N + 2), open_(N + 2); for (auto &b : due) memset(&b, 0, sizeof(b)); open_ = due;
    for (int t = 1; t <= N; t++) for (int v = 0; v < N; v++) { if (hi[v] <= t) due[t].w[v >> 6] |= 1ULL << (v & 63); if (lo[v] <= t) open_[t].w[v >> 6] |= 1ULL << (v & 63); }
    mt19937_64 rng(12345); vector<ull> zs(N), zl(N + 1); for (auto &z : zs) z = rng(); for (auto &z : zl) z = rng();
    vector<vector<double>> w(N, vector<double>(N));
    for (int a = 0; a < N; a++) for (int b = 0; b < N; b++) w[a][b] = lam * S[a][b] - 0.002 * R[a][b];
    struct St { BS set; ull key; double v; ll tok; int last; };
    struct Ch { double v; ull key; int par, x; };
    vector<St> cur(1), nxt; memset(&cur[0].set, 0, sizeof(BS)); cur[0].key = 0; cur[0].v = 0; cur[0].tok = L0; cur[0].last = -1;
    vector<vector<pair<int,int>>> back(N + 1);     // per layer: (parent index, agent)
    vector<Ch> ch; int HS = 1 << 21; vector<int> ht(HS, -1), hstamp(HS, -1);
    for (int t = 1; t <= N; t++) {
        ch.clear();
        for (int s = 0; s < (int)cur.size(); s++) {
            const St &st = cur[s]; BS must, av; int nm = 0, mx = -1;
            for (int k = 0; k < 8; k++) { must.w[k] = due[t].w[k] & ~st.set.w[k]; nm += __builtin_popcountll(must.w[k]); av.w[k] = open_[t].w[k] & ~st.set.w[k]; }
            if (nm > 1) continue;
            if (nm == 1) for (int k = 0; k < 8; k++) if (must.w[k]) mx = k * 64 + __builtin_ctzll(must.w[k]);
            vector<pair<double,int>> loc;
            for (int k = 0; k < 8; k++) for (ull m = av.w[k]; m; m &= m - 1) {
                int x = k * 64 + __builtin_ctzll(m); if (x >= N) break;
                if (mx >= 0 && x != mx) continue;
                bool ok = true; for (int q = 0; q < 8 && ok; q++) if (predM[x].w[q] & ~st.set.w[q]) ok = false;
                if (!ok) continue;
                double v = st.v + (st.last >= 0 ? w[st.last][x] : 0.0) - (double)P[x] * (double)st.tok / (double)B;
                loc.emplace_back(v, x);
            }
            if ((int)loc.size() > BR) { nth_element(loc.begin(), loc.begin() + BR, loc.end(), greater<pair<double,int>>()); loc.resize(BR); }
            for (auto &c : loc) ch.push_back({c.first, st.key ^ zs[c.second] ^ (st.last >= 0 ? zl[st.last] : 0) ^ zl[c.second], s, c.second});
        }
        if (ch.empty()) { fprintf(stderr, "beam died at position %d\n", t); return 2; }
        // dominance: same set and last agent
        vector<int> keep;
        for (int c = 0; c < (int)ch.size(); c++) {
            ull h = (ch[c].key * 0x9E3779B97F4A7C15ULL) >> 43;
            while (hstamp[h] == t && ch[ht[h]].key != ch[c].key) h = (h + 1) & (HS - 1);
            if (hstamp[h] != t) { hstamp[h] = t; ht[h] = c; keep.push_back(c); }
            else if (ch[c].v > ch[ht[h]].v) { int o = ht[h]; ch[o].v = ch[c].v; ch[o].par = ch[c].par; ch[o].x = ch[c].x; }
        }
        if ((int)keep.size() > W) { nth_element(keep.begin(), keep.begin() + W, keep.end(), [&](int a, int b) { return ch[a].v > ch[b].v; }); keep.resize(W); }
        nxt.resize(keep.size()); back[t].resize(keep.size());
        for (int i = 0; i < (int)keep.size(); i++) { const Ch &c = ch[keep[i]]; St &n = nxt[i]; n.set = cur[c.par].set; n.set.w[c.x >> 6] |= 1ULL << (c.x & 63); n.key = c.key; n.v = c.v; n.tok = cur[c.par].tok + O[c.x]; n.last = c.x; back[t][i] = {c.par, c.x}; }
        cur.swap(nxt);
    }
    int b = 0; for (int i = 1; i < (int)cur.size(); i++) if (cur[i].v > cur[b].v) b = i;
    vector<int> ord(N); for (int t = N; t >= 1; t--) { ord[t - 1] = back[t][b].second; b = back[t][b].first; }
    for (int x : ord) printf("%d ", x + 1); printf("\n");
    return 0;
}
