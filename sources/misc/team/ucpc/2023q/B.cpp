/*
 * UCPC 2023 Qualifier
 * B. 물류창고
 * JUNGOL 9751
 *
 * disjoint sets, small to large
 * Date: 2026.11.1
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;

map<int, int> mp[100'001];
ll ans[50'001];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, K, M; cin >> N >> K >> M;
    for (int x = 1; x <= N; ++x) {
        int c; cin >> c; mp[x].emplace(c, 1);
    }

    vector<tuple<int, int, int>> edges(M);
    for (auto& [w, x, y] : edges) cin >> x >> y >> w;
    sort(edges.begin(), edges.end(), greater<>());

    union_find dsu(N+1);

    for (auto [w, x, y] : edges) if (!dsu.same(x, y)) {
        x = dsu.root(x), y = dsu.root(y);
        int r = dsu.merge(x, y);
        if (r != x) swap(x, y);

        if (mp[x].size() < mp[y].size()) swap(mp[x], mp[y]);
        for (auto& [c, n] : mp[y]) {
            if (!mp[x].count(c)) mp[x].emplace(c, 0);
            ans[c] += (ll)w * n * mp[x][c];
            mp[x][c] += n;
        }
        mp[y].clear();
    }

    for (int c = 1; c <= K; ++c) cout << ans[c] << '\n';
    return 0;
}
