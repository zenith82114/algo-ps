/*
 * Bergen Open, Bergen Open 2019
 * G. Great GDP
 * QOJ 3950
 *
 * greedy, disjoint sets, priority queue
 * Date: 2026.11.7
 */

#include<bits/stdc++.h>
#include"library/rational.hpp"
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;

    vector<int> c(n+1), k(n+1);
    vector<vector<int>> adj(n+1);
    for (int x = 1; x <= n; ++x) cin >> c[x];
    for (int x = 1; x <= n; ++x) cin >> k[x];
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    vector<int> par(n+1);
    auto dfs = [&](auto self, int x) -> void {
        for (int y : adj[x]) if (y != par[x]) {
            par[y] = x; self(self, y);
        }
    };
    dfs(dfs, 1);

    union_find dsu(n+1);
    vector<bool> seen(n+1, false);
    priority_queue<pair<rational, int>> pq;
    for (int x = 1; x <= n; ++x) pq.emplace(rational(c[x], k[x]), x);

    while (!pq.empty()) {
        auto [fx, x] = pq.top(); pq.pop();
        if (x == 1) {
            cout << fixed << setprecision(9) << (double)fx;
            return 0;
        }
        if (seen[x]) continue;
        seen[x] = true;
        int y = dsu.root(par[x]);
        c[y] += c[x]; k[y] += k[x];
        dsu.p[x] = y;
        pq.emplace(rational(c[y], k[y]), y);
    }

    return 0;
}
