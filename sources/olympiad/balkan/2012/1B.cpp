/*
 * Balkan Olympiad in Informatics, BOI 2012 Day 1
 * B. Shortest Paths
 * BOJ 5250
 *
 * Dijkstra's, DSU
 * Date: 2026.12.7
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ii = pair<int, int>;
constexpr int inf = INT32_MAX;

vector<ii> gph[2048];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m, a, b; cin >> n >> m >> a >> b;
    while (m--) {
        int x, y, w; cin >> x >> y >> w;
        gph[x].emplace_back(y, w);
        gph[y].emplace_back(x, w);
    }

    vector<int> path_idx(n+1, -1);
    vector<int> dist_a(n+1, inf), dist_b(n+1, inf);
    vector<int> loa_a(n+1, -1), loa_b(n+1, -1); // lowest on-path ancestor

    int k; cin >> k;
    for (int i = 0; i < k; ++i) {
        int x; cin >> x;
        path_idx[x] = i; loa_a[x] = x; loa_b[x] = x;
    }

    auto dijkstra = [&](int s, vector<int>& dist, vector<int>& loa) {
        priority_queue<ii> pq; pq.emplace(0, s);
        dist[s] = 0;
        while (!pq.empty()) {
            auto [dx, x] = pq.top(); pq.pop(); dx = -dx;
            if (dist[x] < dx) continue;
            for (const auto& [y, w] : gph[x]) if (dist[y] > dx + w) {
                dist[y] = dx + w;
                if (path_idx[y] == -1) loa[y] = loa[x];
                pq.emplace(-dist[y], y);
            }
        }
    };

    dijkstra(a, dist_a, loa_a);
    dijkstra(b, dist_b, loa_b);

    vector<tuple<int,int,int>> upd;

    for (int x = 1; x <= n; ++x) for (const auto& [y, w] : gph[x]) {
        int i = path_idx[x], j = path_idx[y];
        if (i != -1 && j != -1 && abs(i - j) == 1) continue;
        if (dist_a[x] == inf || dist_b[y] == inf) continue;

        i = path_idx[loa_a[x]], j = path_idx[loa_b[y]];
        upd.emplace_back(dist_a[x] + w + dist_b[y], i, j);
    }
    sort(upd.begin(), upd.end());

    vector<int> top(k); iota(top.begin(), top.end(), 0);
    vector<int> ans(k-1, -1);
    union_find dsu(k);

    for (auto [v, i, j] : upd) {
        int r = dsu.root(i);
        while (top[r] < j) {
            ans[top[r]] = v;
            int s = dsu.root(top[r]+1);
            int nr = dsu.merge(r, s);
            top[nr] = top[s];
            r = nr;
        }
    }

    for (int v : ans) cout << v << '\n';
    return 0;
}
