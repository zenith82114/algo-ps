/*
 * USA Computing Olympiad, USACO US Open 2016 Contest, Platinum
 * 1. 262144
 * BOJ 12008
 *
 * DP
 * Date: 2026.12.7
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int dp[60][1<<18 |1];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        dp[x][i] = i+1;
    }

    int ans = 0;
    for (int x = 2; x < 60; ++x)
    for (int i = 0; i < n; ++i) {
        if (!dp[x][i] && dp[x-1][i]) dp[x][i] = dp[x-1][dp[x-1][i]];
        if (dp[x][i]) ans = x;
    }
    cout << ans;
    return 0;
}
