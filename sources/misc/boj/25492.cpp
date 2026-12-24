/*
 * 2022 ICPC Sinchon Summer Algorithm Camp Contest
 * 중급 F. 전깃줄 연결
 * BOJ 25492
 *
 * DP
 * Date: 2026.12.24
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<ll> c(n+1), s(n+1);
    for (int i = 1; i <= n; ++i) cin >> c[i];
    for (int i = 1; i <= n; ++i) cin >> s[i], s[i] += s[i-1];

    vector<ll> dp(n+1);
    vector<pair<ll, ll>> v, nv;
    v.emplace_back(c[1], c[1] - s[1]);
    for (int i = 2; i <= n; ++i) {
        ll best = LLONG_MAX;
        ll h = c[i];
        nv.clear();
        for (auto [g, w] : v) {
            h = gcd(g, h);
            if (!nv.empty() && nv.back().first == h) {
                nv.back().second = min(nv.back().second, w);
            }
            else nv.emplace_back(h, w);
            best = min(best, w - 2*h);
        }
        dp[i] = c[i] + s[i-1] + best;

        ll w = dp[i] + c[i] - s[i];
        if (nv[0].first == c[i]) nv[0].second = min(nv[0].second, w);
        else nv.insert(nv.begin(), {c[i], w});
        v.swap(nv);
    }
    cout << dp[n];
    return 0;
}
