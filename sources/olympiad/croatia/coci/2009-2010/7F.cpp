/*
 * Croatian Open Competition in Informatics, COCI 2009/2010, Contest #7
 * F. RESTORAN
 * QOJ 17059
 *
 * Eulerian circuit
 * Date: 2026.11.15
 */

#include<bits/stdc++.h>
#include"library/eulerian_path.hpp"
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<ii> edges(m);
    vector<int> deg(n+1, 0);
    {
        union_find dsu(n+1);
        for (auto& [x, y] : edges) {
            cin >> x >> y;
            dsu.merge(x, y);
            ++deg[x], ++deg[y];
        }

        for (int x = 1; x <= n; ++x) {
            if (deg[x] & 1) edges.emplace_back(0, x), dsu.merge(0, x);
        }

        vector<int> argmaxdeg(n+1, -1);
        for (int x = 1; x <= n; ++x) if (deg[x] && !dsu.same(0, x)) {
            // components with even (>0) degrees only
            int& a = argmaxdeg[dsu.root(x)];
            if (a == -1 || deg[a] < deg[x]) a = x;
        }
        for (int a : argmaxdeg) if (a != -1) {
            edges.emplace_back(0, a);
            edges.emplace_back(0, a);
        }
    }

    int s = -1;
    auto ec = eulerian_path_undirected(n+1, edges, &s);
    {
        // rotate to start at 0
        int p = 0;
        for (int x = s; x != 0; ++p) x ^= edges[ec[p]].first ^ edges[ec[p]].second;
        rotate(ec.begin(), ec.begin() + p, ec.end());
    }

    vector<int> ans(m), has(n+1, 0);
    int c = 1;
    for (int i : ec) {
        if (i < m) {
            ans[i] = c;
            auto [x, y] = edges[i];
            has[x] |= c;
            has[y] |= c;
        }
        c ^= 3;
    }

    for (int x = 1; x <= n; ++x) if (deg[x] >= 2 && has[x] != 3) {
        cout << 0; return 0;
    }

    for (int c : ans) cout << c << '\n';
    return 0;
}
