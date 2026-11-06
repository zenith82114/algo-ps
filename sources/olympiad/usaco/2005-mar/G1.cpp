/*
 * USA Computing Olympiad, USACO March 2005 Contest, Gold
 * 1. Ombrophobic Bovines
 * QOJ 22662
 *
 * Floyd-Warshall, maximum flow, binary search
 * Date: 2026.11.6
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;
using ll = long long;
constexpr ll inf = LLONG_MAX/2;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;

    vector<int> a(n+1), b(n+1);
    for (int i = 1; i <= n; ++i) cin >> a[i] >> b[i];
    int asum = accumulate(a.begin(), a.end(), 0);

    vector<vector<ll>> dist(n+1, vector<ll>(n+1, inf));
    for (int x = 1; x <= n; ++x) dist[x][x] = 0;
    while (m--) {
        int x, y; ll d; cin >> x >> y >> d;
        dist[x][y] = min(dist[x][y], d);
        dist[y][x] = min(dist[y][x], d);
    }
    for (int z = 1; z <= n; ++z)
    for (int x = 1; x <= n; ++x)
    for (int y = 1; y <= n; ++y) {
        dist[x][y] = min(dist[x][y], dist[x][z] + dist[z][y]);
    }

    auto decide = [&](ll k) {
        max_flow<int> mf(2*n + 2);
        const int s = 0, t = 2*n + 1;

        for (int i = 1; i <= n; ++i) {
            mf.add_edge(s, i, a[i]);
            mf.add_edge(i + n, t, b[i]);
        }
        for (int x = 1; x <= n; ++x)
        for (int y = 1; y <= n; ++y) {
            if (dist[x][y] <= k) mf.add_edge(x, y + n, INT32_MAX);
        }

        return mf.flow(s, t) == asum;
    };

    if (!decide(1e12)) { cout << -1; return 0; }

    ll lo = -1, hi = 1e12;
    while (lo + 1 < hi) {
        ll mid = (lo + hi)>>1;
        (!decide(mid) ? lo : hi) = mid;
    }

    cout << hi;
    return 0;
}
