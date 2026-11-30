/*
 * Google Code Jam 2016 World Finals
 * B. Family Hotel
 * BOJ 14341
 *
 * DP
 * Date: 2024.2.18
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using mint = modint<int(1e9)+7>;
constexpr int MAXN = 1e7;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    vector<mint> f(MAXN+1);
    f[MAXN] = 1;
    for (int i = 2; i < MAXN; ++i) f[MAXN] *= i;
    f[MAXN] = f[MAXN].inv();
    for (int i = MAXN; i > 0; --i) f[i-1] = f[i] * (i-1);
    for (int i = 1; i <= MAXN; ++i) {
        f[i] = f[i-1] + (i&1 ? f[i] : -f[i]);
    }
    // f[n] = \sum_k:[0,n) (-1)^k * 1/(k!)

    int tc; cin >> tc;
    for (int i = 1; i <= tc; ++i) {
        int n, k; cin >> n >> k;
        mint ans = 1 - f[k]*f[n-k+1];
        cout << "Case #"<<i<<": "<<ans<<'\n';
    }
    return 0;
}
