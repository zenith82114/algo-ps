/*
 * 한국정보올림피아드, KOI 2022 2차대회, 중등부 3. 주차 타워
 * QOJ 23313
 *
 * DP, segment tree
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr ll inf = INT64_MAX/2;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<ii> v;
    for (int x = 0; x < n; ++x) {
        int a; cin >> a;
        v.emplace_back(a, x);
    }
    sort(v.begin(), v.end());

    vector<ll> dp(n, inf);
    segment_tree<ll, ranges::min, integral_constant<ll, inf>{}> segt_p(n), segt_m(n);
    segt_p.set(0, 0);
    segt_m.set(0, 0);
    vector<int> dirty { 0 };

    for (int i = 0, j = 0; i < n; i = ++j) {
        while (j+1 < n && v[i].first == v[j+1].first) ++j;

        int y0 = v[i].second;
        int y1 = v[j].second;
        dp[y0] = min(dp[y0], segt_p.prod(0, y1+1) + n - y0);
        dp[y0] = min(dp[y0], segt_m.prod(0, y1+1) + 2*y1 - y0);
        dp[y0] = min(dp[y0], segt_p.prod(y1, n) - y0);
        dp[y0] = min(dp[y0], segt_m.prod(y1, n) + n + 2*y1 - y0);
        dp[y1] = min(dp[y1], segt_p.prod(0, y0+1) + n - 2*y0 + y1);
        dp[y1] = min(dp[y1], segt_m.prod(0, y0+1) + y1);
        dp[y1] = min(dp[y1], segt_p.prod(y0, n) - 2*y0 + y1);
        dp[y1] = min(dp[y1], segt_m.prod(y0, n) + n + y1);

        if (i < j) {
            for (int k = i; k < j; ++k) {
                int y0 = v[k].second;
                int y1 = v[k+1].second;
                dp[y0] = min(dp[y0], segt_p.prod(0, y1+1) + 2*n + y0 - 2*y1);
                dp[y0] = min(dp[y0], segt_m.prod(0, y1+1) + n + y0);
                dp[y0] = min(dp[y0], segt_p.prod(y1, n) + n + y0 - 2*y1);
                dp[y0] = min(dp[y0], segt_m.prod(y1, n) + 2*n + y0);
                dp[y1] = min(dp[y1], segt_p.prod(0, y0+1) + 2*n - y1);
                dp[y1] = min(dp[y1], segt_m.prod(0, y0+1) + n + 2*y0 - y1);
                dp[y1] = min(dp[y1], segt_p.prod(y0, n) + n - y1);
                dp[y1] = min(dp[y1], segt_m.prod(y0, n) + 2*n + 2*y0 - y1);
            }
        }

        for (int x : dirty) { segt_p.set(x, inf); segt_m.set(x, inf); }
        dirty.clear();
        for (int k = i; k <= j; ++k) {
            int x = v[k].second;
            dirty.emplace_back(x);
            segt_p.set(x, dp[x] + x);
            segt_m.set(x, dp[x] - x);
        }
    }

    ll ans = inf;
    for (int i = n-1; i >= 0 && v[i].first == v[n-1].first; --i) {
        ans = min(ans, dp[v[i].second]);
    }
    cout << ans;
    return 0;
}
