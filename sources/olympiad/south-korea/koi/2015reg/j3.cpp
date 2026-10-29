/*
 * 한국정보올림피아드, KOI 2015 지역대회, 중등부 3. 369 게임
 * BOJ 10802
 * JUNGOL 2861
 *
 * DP
 * Date: 2023.6.20
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using mint = modint<20150523>;

mint dp[100004][4];
mint pow_10[100004];

mint solve(const string& a) {
    const int n = a.size();
    bool has369 = false;
    int mod3 = 0;
    mint ans(0);

    for (int i = 0; i < n; ++i) {
        int x = a[i] - '0';
        for (int j = 0; j < x; ++j) {
            if (has369 || j == 3 || j == 6 || j == 9)
                ans += pow_10[n-1 - i];
            else
                ans += dp[n-1 - i][(12 - mod3 - j)%3] + dp[n-1 - i][3];
        }
        has369 = has369 || x == 3 || x == 6 || x == 9;
        mod3 = (mod3 + x)%3;
    }
    if (has369 || !mod3) ans += 1;
    return ans;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    dp[0][0] = 1;
    dp[0][1] = 0;
    dp[0][2] = 0;
    dp[0][3] = 0;
    pow_10[0] = 1;
    for (int i = 0; i < 100003; ++i) {
        dp[i+1][0] =   dp[i][0] + 3*dp[i][1] + 3*dp[i][2];
        dp[i+1][1] = 3*dp[i][0] +   dp[i][1] + 3*dp[i][2];
        dp[i+1][2] = 3*dp[i][0] + 3*dp[i][1] +   dp[i][2];
        dp[i+1][3] = 3*dp[i][0] + 3*dp[i][1] + 3*dp[i][2] + 10*dp[i][3];
        pow_10[i+1] = 10*pow_10[i];
    }

    string a, b; cin >> a >> b;
    mint ans = solve(b) - solve(a);

    int sum = 0;
    for (char c : a) {
        if (c == '3' || c == '6' || c == '9') {
            cout << ans + 1; return 0;
        }
        sum += c - '0';
    }
    if (sum % 3 == 0) ans += 1;
    cout << ans;
    return 0;
}
