/*
 * ICPC Japanese Alumni Group, JAG Practice Contest for ACM-ICPC Asia Regional 2017
 * D. Revenge of the Broken Door
 * BOJ 15521
 *
 * Dijkstra's, DSU
 * Date: 2026.12.2
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4;
constexpr ll INF = LLONG_MAX;

vector<ii> adj[MAXN];
ll d[MAXN];
int par[MAXN], dep[MAXN];
// R[x] := minimum remaining distance to t
// since arriving at x and discovering (x, par[x]) is blocked
ll R[MAXN];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m, s, t; cin >> n >> m >> s >> t;
    while (m--) {
        int x, y, w; cin >> x >> y >> w;
        adj[x].emplace_back(y, w);
        adj[y].emplace_back(x, w);
    }
    {
        priority_queue<pair<ll, int>> pq; pq.emplace(0, t);
        memset(d, 0x3f, sizeof d);
        fill(d, d+n+1, INF); d[t] = 0;
        while (!pq.empty()) {
            auto [dx, x] = pq.top(); pq.pop(); dx = -dx;
            if (d[x] < dx) continue;
            for (auto [y, w] : adj[x]) if (d[y] > d[x] + w) {
                d[y] = d[x] + w;
                par[y] = x;
                dep[y] = dep[x] + 1;
                pq.emplace(-d[y], y);
            }
        }
    }
    {
        vector<tuple<ll, int, int>> nte;    // non-tree edges
        for (int x = 1; x <= n; ++x) for (auto [y, w] : adj[x]) {
            if (x > y) continue;
            if (x != par[y] && y != par[x]) {
                nte.emplace_back(d[x] + d[y] + w, x, y);
            }
        }
        sort(nte.begin(), nte.end());

        union_find dsu(n+1);
        vector<int> top(n+1); iota(top.begin(), top.end(), 0);
        fill(R, R+n+1, INF);

        for (auto [k, x, y] : nte) {
            while (true) {
                int a = top[dsu.root(x)];
                int b = top[dsu.root(y)];
                if (a == b) break;
                if (dep[a] < dep[b]) swap(a, b);
                R[a] = k - d[a];
                int z = top[dsu.root(par[a])];
                dsu.merge(a, par[a]);
                top[dsu.root(a)] = z;
            }
        }
    }
    {
        priority_queue<pair<ll, int>> pq; pq.emplace(0, t);
        fill(d, d+n+1, INF); d[t] = 0;
        while (!pq.empty()) {
            auto [dx, x] = pq.top(); pq.pop(); dx = -dx;
            if (d[x] < dx) continue;
            for (auto [y, w] : adj[x]) {
                ll nd = d[x] + w;
                if (par[y] == x) nd = max(nd, R[y]);
                if (d[y] > nd) {
                    d[y] = nd;
                    pq.emplace(-d[y], y);
                }
            }
        }
    }

    cout << (d[s] < INF ? d[s] : -1);
    return 0;
}
