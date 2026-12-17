/*
 * ICPC, Regionals, Europe, Northwestern Europe Regional Contest, NWERC 2008
 * C. Cat vs. Dog
 * QOJ 16077
 *
 * bipartite matching, Konig's theorem
 * Date: 2026.10.28
 */

#include<bits/stdc++.h>
#include"library/bipartite_matching.hpp"
using namespace std;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        int v; cin >> v >> v >> v;

        vector<pair<int, int>> gc, gd;
        for (int i = 0; i < v; ++i) {
            char t1, t2;
            int a, b;
            cin >> t1 >> a >> t2 >> b;
            (t1 == 'C'? gc : gd).emplace_back(a, b);
        }
        const int vc = gc.size();
        const int vd = gd.size();

        bipartite_matching gph(vc, vd);

        for (int i = 0; i < vc; ++i)
        for (int j = 0; j < vd; ++j) {
            auto [ai, bi] = gc[i];
            auto [bj, aj] = gd[j];
            if (ai == aj || bi == bj) gph.add_edge(i, j);
        }

        cout << (v - gph.max_matching().size()) << '\n';
    }

    return 0;
}
