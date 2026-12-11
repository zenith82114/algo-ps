/*
 * 한국정보올림피아드, KOI 2014, 고등부 3. 파발마
 * BOJ 10168
 *
 * DP, convex hull trick
 * Date: 2026.12.11
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct line {
    ll y0, m;
    ll operator()(ll x) const { return y0 + m*x; }
};

ll cx(const line& f, const line& g) {
    return (g.y0 - f.y0)/(f.m - g.m);
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> x {0};
    for (int i = 1; i <= n; ++i) {
        int b; cin >> b;
        if (b) x.push_back(i);
    }
    int m = x.size()-1;

    auto solve = [&]() {
        vector<ll> dp(m+1);
        deque<line> h {{0, 0}}; int sz = 1;

        for (int i = 1; i <= m; ++i) {
            while (sz > 1 && h[0](x[i]) >= h[1](x[i])) {
                h.pop_front(); --sz;
            }
            dp[i] = ll(i+1)*x[i] + h[0](x[i]);
            line f(dp[i], -i);
            while (sz > 1 && cx(h[sz-2], h[sz-1]) >= cx(h[sz-1], f)) {
                h.pop_back(); --sz;
            }
            h.push_back(f); ++sz;
        }
        return dp;
    };

    auto R = solve();
    reverse(x.begin()+1, x.end());
    for (int i = 1; i <= m; ++i) x[i] = n+1 - x[i];
    auto L = solve();

    ll ans = LLONG_MAX;
    for (int i = 0; i <= m; ++i) ans = min(ans, R[i] + L[m - i]);
    cout << ans;
    return 0;
}
