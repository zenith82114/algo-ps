/*
 * ICPC, Regionals, Asia Pacific, Korea, Asia Regional - Seoul 2020
 * F. Ink Mix
 * QOJ 2527
 *
 * dominator
 * Date: 2026.11.20
 */

#include<bits/stdc++.h>
#include"library/dominator.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m, k; cin >> n >> m >> k;
    vector<vector<int>> adj(n+1);
    while (k--) {
        int x, y; cin >> x >> y;
        adj[x].push_back(y);
    }
    for (int x = 1; x <= m; ++x) adj[0].push_back(x);

    auto idom = get_dominators(adj, 0);
    cout << count(idom.begin()+1, idom.end(), 0);

    return 0;
}
