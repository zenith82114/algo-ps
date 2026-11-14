/*
 * 한국정보올림피아드, KOI 2013, 고등부 4. 수족관 3
 * QOJ 23181
 *
 * DP, Cartesian tree, greedy
 * Date: 2026.11.14
 */

#include<bits/stdc++.h>
#include"library/cartesian_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> X, Y;
    for (int i = 0; i < n; i += 2) {
        int x, y; cin >> x >> y >> x >> y;
        X.push_back(x); Y.push_back(y);
    }
    Y.pop_back();
    n = Y.size();
    int k; cin >> k;

    auto par = cartesian_tree(Y);
    vector<int> lc(n, -1), rc(n, -1);
    int root = -1;
    for (int i = 0; i < n; ++i) {
        if (i == par[i]) root = i;
        else (i < par[i] ? lc : rc)[par[i]] = i;
    }

    vector<int> s(n), e(n);
    vector<ll> dp(n), v;

    auto dfs = [&](auto self, int i) {
        if (i == -1) return;
        self(self, lc[i]); self(self, rc[i]);

        s[i] = lc[i] == -1 ? i   : s[lc[i]];
        e[i] = rc[i] == -1 ? i+1 : e[rc[i]];
        int yp = i == root ? 0 : Y[par[i]];
        ll vol = ll(X[e[i]] - X[s[i]]) * (Y[i] - yp);
        ll dpl = lc[i] == -1 ? 0 : dp[lc[i]];
        ll dpr = rc[i] == -1 ? 0 : dp[rc[i]];
        dp[i] = vol + max(dpl, dpr);
        v.push_back(min(dpl, dpr));
    };
    dfs(dfs, root);
    v.push_back(dp[root]);
    sort(v.begin(), v.end(), greater<>());

    ll ans = 0;
    for (int j = 0; j < k; ++j) ans += v[j];
    cout << ans;
    return 0;
}
