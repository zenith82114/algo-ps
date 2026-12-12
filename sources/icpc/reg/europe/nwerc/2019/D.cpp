/*
 * ICPC, Regionals, Europe, Northwestern Europe Regional Contest, NWERC 2019
 * D. Disposable Switches
 * BOJ 18083
 *
 * DP, convex hull trick
 * Date: 2026.12.13
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 2001;
constexpr ll INF = ll(1e15);

vector<ii> adj[MAXN];
ll dist[MAXN][MAXN];
bool seen[MAXN][MAXN];

struct line { ll y0, m; };

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    while (m--) {
        int x, y, w; cin >> x >> y >> w;
        adj[x].emplace_back(y, w);
        adj[y].emplace_back(x, w);
    }

    fill_n(dist[0], n+1, INF); dist[0][1] = 0;
    for (int k = 1; k < n; ++k) {
        fill_n(dist[k], n+1, INF);
        for (int x = 1; x <= n; ++x) for (auto [y, w] : adj[x]) {
            dist[k][y] = min(dist[k][y], dist[k-1][x] + w);
        }
    }

    // strict inequality; ties must be kept
    auto check = [](line L1, line L2, line L3) {
        return (L3.y0 - L2.y0)*(L1.m - L2.m) < (L2.y0 - L1.y0)*(L2.m - L3.m);
    };

    deque<line> h; int sz = 0;
    for (int k = n-1; k > 0; --k) if (dist[k][n] < INF) {
        line f(dist[k][n], k);
        while (sz > 1 && check(h[sz-2], h[sz-1], f)) {
            h.pop_back(); --sz;
        }
        h.push_back(f); ++sz;
    }
    while (sz > 1 && h[0].y0 > h[1].y0) {
        h.pop_front(); --sz;
    }

    queue<ii> q;
    vector<bool> used(n+1); used[n] = true;
    for (auto& f : h) {
        seen[f.m][n] = true;
        q.emplace(f.m, n);
    }
    while (!q.empty()) {
        auto [k, x] = q.front(); q.pop();
        if (!k) continue;
        for (auto [y, w] : adj[x]) {
            if (!seen[k-1][y] && dist[k-1][y] + w == dist[k][x]) {
                seen[k-1][y] = true;
                q.emplace(k-1, y);
                used[y] = true;
            }
        }
    }

    int cnt = 0;
    for (int x = 1; x <= n; ++x) cnt += !used[x];
    cout << cnt << '\n';
    for (int x = 1; x <= n; ++x) if (!used[x]) cout << x << ' ';
    return 0;
}
