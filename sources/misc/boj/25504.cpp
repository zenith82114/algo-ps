/*
 * 선린인터넷고등학교 2022 선린 정보 알고리즘경시대회
 * D. 최적 경로와 쿼리
 * BOJ 25504
 *
 * Regions trick
 * Date: 2026.11.27
 */

#include<bits/stdc++.h>
using namespace std;
using ii = pair<int, int>;
constexpr int MAXN = 5e4+4, inf = 0x3f3f3f3f;

vector<ii> adj[MAXN];
vector<int> ppc[MAXN];
map<ii, int> cache;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m, q; cin >> n >> m >> q;
    const int k = round(cbrt(2. * m * m / (q * log2(m + 1))) + .5);
    while (m--) {
        int x, y, t; cin >> x >> y >> t;
        adj[x].emplace_back(y, t);
        adj[y].emplace_back(x, t);
    }
    for (auto& gx : adj) sort(gx.begin(), gx.end());
    auto heavy = [&k](int x) { return (int)adj[x].size() > k; };

    {
        vector<int> temp(n+1, inf);
        for (int x = 1; x <= n; ++x) if (heavy(x)) {
            temp[x] = 0;
            for (auto [y, t] : adj[x]) temp[y] = t;
            ppc[x].reserve(n+1);
            ppc[x].insert(ppc[x].end(), temp.begin(), temp.end());
            for (auto [y, _] : adj[x]) for (auto [v, t] : adj[y]) {
                ppc[x][v] = min(ppc[x][v], temp[y] + t);
            }
            temp[x] = inf;
            for (auto [y, _] : adj[x]) temp[y] = inf;
        }
    }

    while (q--) {
        int x, y; cin >> x >> y;
        if (make_pair(adj[x].size(), x) < make_pair(adj[y].size(), y)) swap(x, y);

        ii key(x, y);
        if (cache.find(key) == cache.end()) {
            int ans = inf;
            if (heavy(x)) {
                ans = ppc[x][y];
                for (auto [v, t] : adj[y]) ans = min(ans, ppc[x][v] + t);
            } else {
                for (auto [u, t1] : adj[x]) for (auto [v, t2] : adj[y]) {
                    if (u == y) ans = min(ans, t1);
                    if (v == x) ans = min(ans, t2);
                    if (u == v) ans = min(ans, t1 + t2);
                    auto lb = lower_bound(adj[u].begin(), adj[u].end(), ii(v, 0));
                    if (lb != adj[u].end() && lb->first == v) {
                        ans = min(ans, t1 + lb->second + t2);
                    }
                }
            }
            cache.emplace(key, ans < inf ? ans : -1);
        }
        cout << cache[key] << '\n';
    }

    return 0;
}
