/*
 * Asia-Pacific Informatics Olympiad, APIO 2009
 * C. The Great ATM Robbery
 * JUNGOL 2423
 *
 * SCC, DAG DP
 * Date: 2026.10.31
 */

#include<bits/stdc++.h>
#include"library/scc.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, M; cin >> N >> M;
    scc_graph gph(N+1);
    while (M--) {
        int x, y; cin >> x >> y;
        gph.add_edge(x, y);
    }
    auto sccid = gph.get_scc_id();
    int SN = *max_element(sccid.begin(), sccid.end()) + 1;

    vector<vector<int>> sccs(SN);
    for (int x = 1; x <= N; ++x) sccs[sccid[x]].push_back(x);

    vector<int> f(SN, 0);
    for (int x = 1; x <= N; ++x) {
        int a; cin >> a;
        f[sccid[x]] += a;
    }

    int S, P; cin >> S >> P;
    vector<char> dest(SN, 0);
    while (P--) {
        int x; cin >> x;
        dest[sccid[x]] = 1;
    }

    int ans = 0;
    vector<int> dp(SN, -1);
    dp[sccid[S]] = f[sccid[S]];
    for (int i = sccid[S]; i < SN; ++i) if (dp[i] >= 0) {
        if (dest[i]) ans = max(ans, dp[i]);

        for (int x : sccs[i]) for (int y : gph.adj[x]) {
            int j = sccid[y];
            if (i != j) dp[j] = max(dp[j], dp[i] + f[j]);
        }
    }

    cout << ans << '\n';
    return 0;
}
