/*
 * USA Computing Olympiad, USACO February 2016 Contest
 * Platinum 3. Circular Barn
 * BOJ 11992
 *
 * DP, convex hull trick
 * Date: 2026.12.24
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

    int n, k; cin >> n >> k;
    vector<int> a(n); for (int& x : a) cin >> x;
    vector<ll> S(n+1), T(n+1);
    vector<ll> dp(n+1), ndp(n+1);
    ll ans = LLONG_MAX;

    for (int s = 0; s < n; ++s) {
        for (int i = 0; i < n; ++i) {
            S[i+1] = S[i] + a[(s + i)%n];
            dp[i+1] = T[i+1] = T[i] + (ll)i*a[(s + i)%n];
        }

        for (int c = 2; c <= k; ++c) {
            deque<line> h {{(c-1)*S[c-1] - T[c-1], -(c-1)}};
            int sz = 1;

            for (int i = c; i <= n; ++i) {
                while (sz > 1 && h[0](S[i]) >= h[1](S[i])) {
                    h.pop_front(); --sz;
                }
                ndp[i] = T[i] + h[0](S[i]);

                line f(dp[i] + i*S[i] - T[i], -i);
                while (sz > 1 && cx(h[sz-2], h[sz-1]) >= cx(h[sz-1], f)) {
                    h.pop_back(); --sz;
                }
                h.push_back(f); ++sz;
            }

            dp.swap(ndp);
        }

        ans = min(ans, dp[n]);
    }

    cout << ans;
    return 0;
}
