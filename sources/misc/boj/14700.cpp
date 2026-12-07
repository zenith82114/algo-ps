/*
 * 2017 서울대학교 프로그래밍 경시대회 Division 1
 * C. 넴모넴모
 * BOJ 14700
 *
 * bitmask DP
 * Date: 2026.12.7
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using mint = modint<int(1e9)+7>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    if (n < m) swap(n, m);

    vector<mint> dp(1<<(m+1), 0), ndp(1<<(m+1), 0);
    dp[0] = 1;

    auto no_2x2 = [m](int a) {
        static int b = 1 | 2 | (1<<m);
        return (a & b) != b;
    };

    for (int i = 0; i < n; ++i)
    for (int j = 0; j < m; ++j) {
        fill(ndp.begin(), ndp.end(), 0);

        for (int a = 0; a < (int)dp.size(); ++a) {
            ndp[a>>1] += dp[a];
            if (j == 0 || no_2x2(a)) ndp[a>>1|(1<<m)] += dp[a];
        }
        dp.swap(ndp);
    }

    cout << accumulate(dp.begin(), dp.end(), mint(0));
    return 0;
}
