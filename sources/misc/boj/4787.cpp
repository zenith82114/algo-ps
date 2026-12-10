/*
 * The University of Chicago Invitational Programming Contest (UCIPC) 2012
 * B. Covered Walkway
 * BOJ 4787
 *
 * convex hull trick
 * Date: 2026.12.10
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct line {
    ll y0, m;
    ll eval(ll x) const { return y0 + m*x; }
};

ll cx(const line& f, const line& g) {
    return (g.y0 - f.y0)/(f.m - g.m);
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, c;
    while (cin >> n >> c && (n || c)) {
        vector<ll> x(n); for (ll& xi : x) cin >> xi;
        x.erase(unique(x.begin(), x.end()), x.end());
        n = x.size();

        deque<line> h {{x[0]*x[0], -2*x[0]}};
        int sz = 1;
        for (int i = 0; i < n; ++i) {
            while (sz > 1 && h[0].eval(x[i]) >= h[1].eval(x[i])) {
                h.pop_front(); --sz;
            }
            ll dp = c + x[i]*x[i] + h[0].eval(x[i]);
            if (i == n-1) { cout << dp << '\n'; break; }

            line f(dp + x[i+1]*x[i+1], -2*x[i+1]);
            while (sz > 1 && cx(h[sz-2], h[sz-1]) >= cx(h[sz-1], f)) {
                h.pop_back(); --sz;
            }
            h.push_back(f); ++sz;

        }
    }
    return 0;
}
