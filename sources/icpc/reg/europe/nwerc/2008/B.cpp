/*
 * ICPC, Regionals, Europe, Northwestern Europe Regional Contest, NWERC 2008
 * B. Proving Equivalences
 * JUNGOL 15565
 *
 * graph theory, SCC
 * Date: 2026.10.31
 */

#include<bits/stdc++.h>
#include"library/scc.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        int n, m; cin >> n >> m;
        scc_graph gph(n+1);
        while (m--) {
            int x, y; cin >> x >> y;
            gph.add_edge(x, y);
        }
        auto sccid = gph.get_scc_id();
        int sn = *max_element(sccid.begin(), sccid.end()) + 1;

        if (sn == 1) { cout << "0\n"; continue; }

        vector<int> indeg(sn), outdeg(sn);
        for (int x = 1; x <= n; ++x) for (int y : gph.adj[x]) {
            if (sccid[x] < sccid[y]) {
                ++outdeg[sccid[x]];
                ++indeg[sccid[y]];
            }
        }

        int s = 0, t = 0;
        for (int i = 0; i < sn; ++i) {
            if (i == sccid[0]) continue; // library is 0-based
            if (!indeg[i]) ++s;
            if (!outdeg[i]) ++t;
        }
        cout << max(s, t) << '\n';
    }

    return 0;
}
