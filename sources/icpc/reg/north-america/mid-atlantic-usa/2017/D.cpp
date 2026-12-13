/*
 * ICPC, Regionals, North America, Mid-Atlantic Regional, 2017 Mid-Atlantic USA Regional Contest
 * D. Avoiding Airports
 * ICPC, Regionals, North America, Pacific Northwest Regional, 2017 Pacific Northwest Region Programming Contest, Division 1
 * A. Avoiding Airports
 * BOJ 15111
 *
 * DP, sweep line, convex hull trick
 * Date: 2026.12.13
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 2e5+4;

struct line {
    ll y0, m;
    ll operator()(ll x) const { return y0 + m*x; }
};

ll cx(const line& f, const line& g) {
    return (g.y0 - f.y0)/(f.m - g.m);
};

deque<line> h[MAXN];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<int> a(m), b(m);
    vector<ii> ev;
    for (int i = 0; i < m; ++i) {
        int s, e; cin >> a[i] >> b[i] >> s >> e;
        ev.emplace_back(s, i);
        ev.emplace_back(e, i);
    }
    sort(ev.begin(), ev.end()); // tie-free guaranteed

    vector<ll> dp(m, -1);       // dp[-1] = 0;
    h[1].emplace_back(0, 0);    // b[-1] = 1, e[-1] = 0

    for (auto [t, i] : ev) {
        if (dp[i] == -1) {                      // t = s[i]
            auto& hl = h[a[i]];
            int sz = hl.size();
            if (!sz) { dp[i] = -2; continue; }  // unreachable
            while (sz > 1 && hl[0](t) >= hl[1](t)) {
                hl.pop_front(); --sz;
            }
            dp[i] = (ll)t*t + hl[0](t);
        } else {                                // t = e[i]
            if (dp[i] == -2) continue;
            auto& hl = h[b[i]];
            int sz = hl.size();
            line f(dp[i] + (ll)t*t, -2*t);
            while (sz > 1 && cx(hl[sz-2], hl[sz-1]) >= cx(hl[sz-1], f)) {
                hl.pop_back(); --sz;
            }
            hl.push_back(f);
        }
    }

    ll ans = LLONG_MAX;
    for (int i = 0; i < m; ++i) {
        if (b[i] == n && dp[i] >= 0) ans = min(ans, dp[i]);
    }
    cout << ans;
    return 0;
}
