/*
 * JOI Open Contest, JOI Open Contest 2022
 * C. School Road
 * QOJ 4357
 *
 * block-cut tree, series-parallel graph
 * Date: 2026.11.20
 */

#include<bits/stdc++.h>
#include"library/bcc.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    bcc_graph gph(n+1);
    vector<ii> edges(m);
    vector<int> wgt(m);
    for (int i = 0; i < m; ++i) {
        auto& [x, y] = edges[i];
        cin >> x >> y >> wgt[i];
        gph.add_edge(x, y, i);
    }
    gph.build_bcf();
    const auto& bcf = gph.bcf;
    const auto& bce = gph.bce;

    vector<int> path;
    {
        queue<int> q; q.push(1);
        vector<int> pred(bcf.size(), 0); pred[1] = -1;
        while (!q.empty()) {
            int x = q.front(); q.pop();
            for (int y : bcf[x]) if (!pred[y]) {
                pred[y] = x;
                q.push(y);
            }
        }
        for (int x = n; x != -1; x = pred[x]) path.push_back(x);
        reverse(path.begin(), path.end());
    }

    vector<map<int, ll>> nbr(n+1);
    vector<bool> dead(n+1, false);

    for (size_t j = 1; j < path.size(); j += 2) {
        int blk = path[j];
        int s = path[j-1], e = path[j+1];

        auto add_edge = [&](int u, int v, ll w) {
            auto [it, ok] = nbr[u].emplace(v, w);
            if (!ok) return it->second == w;
            nbr[v].emplace(u, w);
            return true;
        };

        for (int i : bce[blk - (n+1)]) {
            auto [x, y] = edges[i];
            if (!add_edge(x, y, wgt[i])) { cout << 1; return 0; }
        }
        int alive = bcf[blk].size();

        queue<int> q;
        for (int v : bcf[blk]) {
            if (v != s && v != e && nbr[v].size() == 2) q.push(v);
        }
        while (!q.empty()) {
            int v = q.front(); q.pop();
            if (dead[v] || nbr[v].size() != 2) continue;
            auto [a, wa] = *nbr[v].begin();
            auto [b, wb] = *nbr[v].rbegin();
            nbr[a].erase(v); nbr[b].erase(v); nbr[v].clear();
            dead[v] = true; --alive;
            if (!add_edge(a, b, wa + wb)) { cout << 1; return 0; }
            for (int u : {a, b}) {
                if (u != s && u != e && nbr[u].size() == 2) q.push(u);
            }
        }
        if (alive != 2) { cout << 1; return 0; }

        for (int v : bcf[blk]) nbr[v].clear();
    }

    cout << 0;
    return 0;
}
