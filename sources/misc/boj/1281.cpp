/*
 * 보석상
 * BOJ 1281
 *
 * LP duality, Hungarian
 * Date: 2023.5.10
 */

#include<bits/stdc++.h>
#include"library/hungarian.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<vector<ll>> w(n, vector<ll>(m));
    for (auto& i : w) for (ll& j : i) {
        cin >> j;
        j = -j;
    }
    auto p = hungarian(w);
    ll ans = 0;
    for (int i = 0; i < n; ++i) if (p[i] != -1) ans += w[i][p[i]];
    cout << -ans;
    return 0;
}
