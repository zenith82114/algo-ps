/*
 * ICPC, Regionals, Asia Pacific, Korea, Daejeon Nationalwide Internet Competition 2016
 * H. Project Team
 * BOJ 13332
 *
 * circulation
 * Date: 2025.11.17
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct edge { int from, to, lb, ub; };

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int m, n, p1, p2; cin >> m >> n >> p1 >> p2;
    vector<edge> edges;
    for (int i = 1; i <= m; ++i) edges.emplace_back(0, i, p1, p2);
    for (int j = 1; j <= n; ++j) {
        int q1, q2; cin >> q1 >> q2;
        edges.emplace_back(m+j, m+n+1, q1, q2);
    }
    edges.emplace_back(m+n+1, 0, 0, INT_MAX);

    int v = m+n+2;
    vector<vector<int>> to_see(m);

    for (int i = 0; i < m; ++i) {
        int last = 0;
        int k; cin >> k;
        while (k--) {
            int d, r1, r2; cin >> d >> r1 >> r2;

            for (int j = last+1; j < r1; ++j) {
                edges.emplace_back(i+1, m+j, 1, 1);
            }
            last = r2;

            edges.emplace_back(i+1, v, 0, r2-r1+1 - d);
            for (int j = r1; j <= r2; ++j) {
                to_see[i].push_back(edges.size());
                edges.emplace_back(v, m+j, 0, 1);
            }
            ++v;
        }
        for (int j = last+1; j <= n; ++j) {
            edges.emplace_back(i+1, m+j, 1, 1);
        }
    }

    int s = v, t = v+1;
    vector<int> demand(v+2);
    max_flow<int> mf(v+2);

    for (auto [x, y, l, u] : edges) {
        demand[x] -= l;
        demand[y] += l;
        mf.add_edge(x, y, u - l);
    }
    for (int x = 0; x < v; ++x) {
        if (demand[x] > 0) mf.add_edge(s, x, demand[x]);
        if (demand[x] < 0) mf.add_edge(x, t, -demand[x]);
    }

    mf.flow(s, t);

    bool ok = true;
    for (auto [_, e] : mf.adj[s]) if (mf.cap[e]) { ok = false; break; }
    if (ok) {
        cout << "1\n";
        for (int i = 0; i < m; ++i) {
            vector<int> ans;
            for (int e : to_see[i]) {
                if (mf.cap[2*e]) ans.push_back(edges[e].to - m);
            }
            cout << ans.size();
            for (int j : ans) cout << ' ' << j;
            cout << '\n';
        }
    } else cout << -1;

    return 0;
}
