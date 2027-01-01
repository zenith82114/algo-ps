/*
 * FunctionCup 2016
 * FC. FunctionCup
 * BOJ 13130
 *
 * bitmask DP
 * Date: 2027.1.1
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> a(n); for (int& x : a) cin >> x;

    vector<ll> fact(n); fact[0] = 1;
    for (int i = 1; i < n; ++i) fact[i] = i * fact[i-1];

    int N = 1<<n;
    vector<int> g(N);
    for (int m = 1; m < N; ++m) {
        int i = __builtin_ctz(m);
        g[m] = gcd(g[m ^ (1<<i)], a[i]);
    }

    vector<ll> dp(N); dp[0] = 1;

    for (int m = 1; m < N; ++m) {
        int lsb = m & -m;
        int r = m ^ lsb;
        for (int s = r; ; s = (s-1) & r) {
            int c = s | lsb;
            int sz = __builtin_popcount(c);
            if (g[c] % sz == 0) {
                dp[m] += dp[m ^ c] * fact[sz-1];
            }
            if (!s) break;
        }
    }

    cout << dp[N-1];
    return 0;
}
