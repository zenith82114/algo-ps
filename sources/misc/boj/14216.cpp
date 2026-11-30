/*
 * 할 일 정하기 2
 * BOJ 14216
 *
 * Hungarian
 * Date: 2022.2.24
 */

#include<bits/stdc++.h>
#include"library/hungarian.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<vector<ll>> D(n, vector<ll>(n));
    for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j) cin >> D[i][j];
    auto p = hungarian(D);
    ll ans = 0;
    for (int i = 0; i < n; ++i) ans += D[i][p[i]];
    cout << ans;
    return 0;
}
