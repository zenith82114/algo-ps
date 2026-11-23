/*
 * Russian Code Cup 2017 Third Qualification Round
 * E. Nice Report
 * BOJ 16269
 *
 * SCC, randomization (Cohen's min-exp sketch)
 * Date: 2026.11.23
 */

#include<bits/stdc++.h>
#include"library/scc.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

constexpr int TRIALS = 150;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    scc_graph gph(n+1);
    while (m--) {
        int x, y; cin >> x >> y;
        gph.add_edge(x, y);
    }
    auto scc = gph.get_scc_id();
    const int cn = 1 + *max_element(scc.begin(), scc.end());

    vector<int> sz(cn);
    for (int x = 1; x <= n; ++x) ++sz[scc[x]];

    vector<vector<int>> dag(cn);
    for (int x = 1; x <= n; ++x) for (int y : gph.adj[x]) {
        if (scc[x] != scc[y]) dag[scc[x]].push_back(scc[y]);
    }

    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<double> dis(1e-9, 1);

    vector<double> dp(cn), sum(cn);
    for (int iter = 0; iter < TRIALS; ++iter) {
        for (int v = cn-1; v >= 0; --v) {
            dp[v] = -log(dis(gen))/sz[v];      // ~ Exp(sz[v])
            for (int w : dag[v]) dp[v] = min(dp[v], dp[w]);
            sum[v] += dp[v];
        }
    }

    for (int x = 1; x <= n; ++x) {
        cout << (int)round(TRIALS/sum[scc[x]]) << '\n';
    }

    return 0;
}
