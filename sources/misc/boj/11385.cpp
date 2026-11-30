/*
 * 제3회 kriiicon
 * ㅆ. 씽크스몰
 * BOJ 11385
 *
 * convolution, Chinese remainder theorem
 * Date: 2023.5.14
 */

#include<bits/stdc++.h>
#include"library/convolution.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<ll> f(n+1), g(m+1);
    for (int i = 0; i <= n; ++i) cin >> f[i];
    for (int j = 0; j <= m; ++j) cin >> g[j];
    auto h = convolve_mod(f, g);
    ll ans = 0;
    for (ll c : h) ans ^= c;
    cout << ans;
    return 0;
}
