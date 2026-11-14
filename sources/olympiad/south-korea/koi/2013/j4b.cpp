/*
 * 한국정보올림피아드, KOI 2013, 중등부 4. 수족관 2
 * QOJ 23179
 *
 * DP, Cartesian tree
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

    vector<int> holes(n, 0);
    int k; cin >> k;
    while (k--) {
        int x1, x2, y; cin >> x1 >> y >> x2 >> y;
        ++holes[lower_bound(X.begin(), X.end(), x1) - X.begin()];
    }

    auto par = cartesian_tree(Y);
    int root = -1;
    vector<int> deg(n, 0);
    for (int i = 0; i < n; ++i) {
        if (i == par[i]) root = i;
        else ++deg[par[i]];
    }
    queue<int> q;
    for (int i = 0; i < n; ++i) if (!deg[i]) q.push(i);

    vector<int> s(n); iota(s.begin(), s.end(), 0);
    vector<int> e(n); iota(e.begin(), e.end(), 1);
    vector<double> dp(n, 0.);
    vector<ll> vol(n, 0);

    while (!q.empty()) {
        int i = q.front(); q.pop();
        int yp = i == root ? 0 : Y[par[i]];
        ll v = ll(X[e[i]] - X[s[i]]) * (Y[i] - yp);
        if (holes[i]) dp[i] += (double)v / holes[i];
        else vol[i] += v;

        if (i != root) {
            int p = par[i];
            if (--deg[p] == 0) q.push(p);
            holes[p] += holes[i];
            if (i < p) s[p] = s[i];
            else       e[p] = e[i];
            dp[p] = max(dp[p], dp[i]);
            vol[p] += vol[i];
        }
    }

    cout << fixed << setprecision(2) << dp[root] << '\n';
    cout << vol[root];
    return 0;
}
