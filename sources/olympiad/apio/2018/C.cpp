/*
 * Asia-Pacific Informatics Olympiad, APIO 2018
 * C. Duathlon
 * QOJ 192
 *
 * block-cut tree
 * Date: 2026.10.27
 */

#include<bits/stdc++.h>
#include"library/bcc.hpp"
using namespace std;
using i64 = int64_t;
using ll = long long;
using ii = pair<int, int>;

int n, m;
vector<int> par, cnt;

void dfs(const vector<vector<int>>& bcf, int px, int x, vector<int>& bs) {
    par[x] = px;
    cnt[x] = (int)(x <= n);
    if (x > n) bs.push_back(x);

    for (int y : bcf[x]) if (y != px) {
        dfs(bcf, x, y, bs);
        cnt[x] += cnt[y];
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    cin >> n >> m;
    bcc_graph gph(n+1);
    while (m--) {
        int x, y; cin >> x >> y;
        gph.add_edge(x, y, m);  // id unused
    }
    gph.build_bcf();
    const auto& bcf = gph.bcf;
    par.assign(bcf.size(), 0);
    cnt.assign(bcf.size(), 0);

    ll ans = 0;
    for (int root = 1; root <= n; ++root) if (!par[root]) {
        vector<int> bs;
        dfs(bcf, -1, root, bs);

        ll k = cnt[root];
        ans -= k*(k-1);

        for (int b : bs) {
            ll pairs = k*k;
            for (int x : bcf[b]) {
                ll a = (par[x] == b ? cnt[x] : k - cnt[b]);
                pairs -= a*a;
            }
            ans += (bcf[b].size() - 1) * pairs;
        }
    }

    cout << ans;
    return 0;
}
