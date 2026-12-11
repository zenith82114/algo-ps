/*
 * Balkan Olympiad in Informatics, BOI 2012 Day 2
 * C. Balls
 * BOJ 5254
 *
 * convex hull trick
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
    vector<ll> c(n); for (ll& ci : c) cin >> ci;

    auto solve = [&]() {
        vector<ll> s(n);
        s[0] = c[0];
        for (int i = 1; i < n; ++i) s[i] = s[i-1] + c[i];

        ll ans = LLONG_MIN;
        vector<line> h {{0, 0}}; int sz = 1;
        for (int j = 1; j < n; ++j) {
            int lo = 0, hi = sz;
            while (lo +1 < hi) {
                int mid = (lo + hi)/2;
                ((!mid || h[mid-1](c[j]) < h[mid](c[j])) ? lo : hi) = mid;
            }
            ans = max(ans, (j+1)*c[j] - s[j] + h[lo](c[j]));

            line f(s[j-1], -j);
            while (sz > 1 && cx(h[sz-2], h[sz-1]) <= cx(h[sz-1], f)) {
                h.pop_back(); --sz;
            }
            h.push_back(f); ++sz;
        }
        return ans + s[n-1];
    };

    cout << solve() << '\n';
    reverse(c.begin(), c.end());
    cout << solve() << '\n';
    return 0;
}
