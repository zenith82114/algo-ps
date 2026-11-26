/*
 * FunctionCup 2016
 * M. Masonry Bridge
 * BOJ 13145
 *
 * planar graph dual, Dijkstra's
 * Date: 2023.9.1
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;
constexpr int MAXN = 5e4+4;

point pt[MAXN];
vector<ii> adj[MAXN], adj_dual[6*MAXN];
int wgt[3*MAXN];
ll dist[MAXN], dist_dualS[6*MAXN], dist_dualT[6*MAXN];

void dijkstra(vector<ii> _adj[], ll _dist[], int _sz, int _src) {
    fill_n(_dist, _sz, LLONG_MAX); _dist[_src] = 0;
    priority_queue<pair<ll, int>> pq; pq.emplace(0, _src);
    while (!pq.empty()) {
        auto [du, u] = pq.top(); pq.pop(); du = -du;
        if (_dist[u] < du) continue;
        for (auto [i, v] : _adj[u]) {
            if (_dist[v] > _dist[u] + wgt[i]) {
                _dist[v] = _dist[u] + wgt[i];
                pq.emplace(-_dist[v], v);
            }
        }
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int u = 1; u <= n; ++u) cin >> pt[u];

    int m; cin >> m;
    for (int i = 0; i < m; ++i) {
        int u, v; cin >> u >> v >> wgt[i];
        adj[u].emplace_back(i, v);
        adj[v].emplace_back(i, u);
    }

    dijkstra(adj, dist, n+1, 1);

    pt[n+1] = point(0,   1e6);
    pt[n+2] = point(1e6, 1e6);
    pt[n+3] = point(0,   0);
    pt[n+4] = point(1e6, 0);

    adj[n+1].emplace_back(m,   n+2); adj[n+2].emplace_back(m,   n+1);
    adj[n+1].emplace_back(m+1, 1  ); adj[1  ].emplace_back(m+1, n+1);
    adj[n+2].emplace_back(m+2, n  ); adj[n  ].emplace_back(m+2, n+2);
    adj[n+3].emplace_back(m+3, 1  ); adj[1  ].emplace_back(m+3, n+3);
    adj[n+4].emplace_back(m+4, n  ); adj[n  ].emplace_back(m+4, n+4);
    adj[n+3].emplace_back(m+5, n+4); adj[n+4].emplace_back(m+5, n+3);

    union_find dsu(2*(m+6));

    for (int u = 1; u <= n+4; ++u) {
        auto o = pt[u];
        auto& nbr = adj[u];

        sort(nbr.begin(), nbr.end(), [&] (const ii& a, const ii& b) {
            auto pa = pt[a.second], pb = pt[b.second];
            if ((o < pa) != (o < pb)) return pb < pa;
            return ccw(o, pa, pb) > 0;
        });

        int deg = nbr.size();
        for (int j = 0; j < deg; ++j) {
            auto [i1, v1] = nbr[j];
            auto [i2, v2] = nbr[(j+1)%deg];
            auto p1 = pt[v1], p2 = pt[v2];
            i1 = 2*i1 + 1; i2 = 2*i2;

            if (p1.x > o.x) i1 ^= 1;
            if (p1.x == o.x && p1.y < o.y) i1 ^= 1;
            if (p2.x > o.x) i2 ^= 1;
            if (p2.x == o.x && p2.y < o.y) i2 ^= 1;
            dsu.merge(i1, i2);
        }
    }

    for (int i = 0; i < m; ++i) {
        int u = dsu.root(2*i), v = dsu.root(2*i + 1);
        adj_dual[u].emplace_back(i, v);
        adj_dual[v].emplace_back(i, u);
    }

    int S = dsu.root(2*m + 1);
    int T = dsu.root(2*(m+5));
    dijkstra(adj_dual, dist_dualS, 2*(m+6), S);
    dijkstra(adj_dual, dist_dualT, 2*(m+6), T);

    ll ans = LLONG_MAX;
    for (int i = 0; i < m; ++i) {
        int u = dsu.root(2*i), v = dsu.root(2*i + 1);
        ans = min(ans, dist_dualS[u] + dist_dualT[v]);
        ans = min(ans, dist_dualS[v] + dist_dualT[u]);
    }
    ans = -ans;
    for (int i = 0; i < m; ++i) ans += wgt[i];

    cout << dist[n] << ' ' << ans;
    return 0;
}
