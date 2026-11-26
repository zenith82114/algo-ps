/*
 * 서울과학고등학교 2020 SciOI #1
 * E. Bridge Construction
 * BOJ 18802
 *
 * DP, combinatorics
 * Date: 2024.12.14
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;

using mint = dynamic_modint<0>;

mint dp[5][3001] {};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, p; cin >> n >> p;
    mint::set_mod(p);
    dp[0][0] = 1;
    mint h[5];
    h[0] = 1;

    for (int m = 1; m <= (n - 1)/2; ++m) {
        mint g;
        for (int i = 0; i < 4; ++i) g += dp[i][m - 1];
        for (int i = 1; i < 5; ++i) h[i] = h[i - 1] * (g + i - 1) / i;

        for (int i = 4; i > 0; --i)
        for (int j = n; j >= m; --j)
        for (int c = 1; c <= i; ++c) {
            int k = j - c*m;
            if (k >= 0) dp[i][j] += h[c] * dp[i - c][k];
        }
    }

    mint ans;
    for (int i = 0; i < 5; ++i) ans += dp[i][n - 1];
    if (~n & 1) {
        mint g;
        for (int i = 0; i < 4; ++i) g += dp[i][n/2 - 1];
        ans += g * (g + 1) / 2;
    }
    cout << ans;
    return 0;
}
