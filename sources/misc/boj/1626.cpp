/*
 * 두 번째로 작은 스패닝 트리
 * BOJ 1626
 *
 * minimum spanning tree, sparse table
 * Date: 2023.3.16
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

vector<vector<ii>> mst;
vector<vector<pair<int, ii>>> sptb;
vector<int> dep;

void dfs(int px, int x) {
    for (auto& [y, w] : mst[x]) if (y != px) {
        sptb[0][y] = make_pair(x, make_pair(w, w));
        dep[y] = dep[x] +1;
        dfs(x, y);
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int V, E; cin >> V >> E;

    struct edge { int id, x, y, w; };
    vector<edge> edges; edges.reserve(E);
    for (int id = 0; id < E; ++id) {
        int x, y, w; cin >> x >> y >> w;
        edges.push_back({id, x, y, w});
    }
    sort(edges.begin(), edges.end(), [] (const edge& e1, const edge& e2) {
        return e1.w < e2.w;
    });

    union_find dsu(V+1);
    mst.resize(V+1);
    bitset<200'000> used;

    int W = 0;
    for (auto& [id, x, y, w] : edges) if (!dsu.same(x, y)) {
        dsu.merge(x, y);
        mst[x].emplace_back(y, w);
        mst[y].emplace_back(x, w);
        used.set(id);
        W += w;
    }
    if ((int)used.count() < V-1 || E == V-1) {
        cout << -1;
        return 0;
    }

    int logV = 0;
    for (int n = 1; n < V; n <<= 1, ++logV);
    sptb.resize(logV+1, vector<pair<int, ii>>(V+1));
    dep.resize(V+1);

    dfs(0, 1);

    auto greatest_two = [] (const ii& a, const ii& b) {
        set<int> s {a.first, a.second, b.first, b.second};
        int g = *s.rbegin(); s.erase(g);
        if (s.size()) return make_pair(g, *s.rbegin());
        return make_pair(g, g);
    };

    for (int k = 0; k < logV; ++k)
    for (int x = 2; x <= V; ++x) {
        int& y = sptb[k][x].first;
        sptb[k+1][x].first  = sptb[k][y].first;
        sptb[k+1][x].second = greatest_two(sptb[k][x].second, sptb[k][y].second);
    }

    int W2 = INT_MAX;
    for (auto& [id, x, y, w] : edges) if (!used[id]) {
        set<int> s;

        if (dep[x] < dep[y]) swap(x, y);
        for (int t = dep[x] - dep[y], k = 0; t; t >>= 1, ++k) {
            if (t&1) {
                auto& [m1, m2] = sptb[k][x].second;
                s.emplace(m1); s.emplace(m2);
                x = sptb[k][x].first;
            }
        }
        if (x != y) {
            for (int k = logV; k >= 0; --k) {
                if (sptb[k][x].first != sptb[k][y].first) {
                    auto& [m1, m2] = sptb[k][x].second;
                    s.emplace(m1); s.emplace(m2);
                    auto& [m3, m4] = sptb[k][y].second;
                    s.emplace(m3); s.emplace(m4);
                    x = sptb[k][x].first;
                    y = sptb[k][y].first;
                }
            }
            auto& [m1, m2] = sptb[0][x].second;
            s.emplace(m1); s.emplace(m2);
            auto& [m3, m4] = sptb[0][y].second;
            s.emplace(m3); s.emplace(m4);
        }

        int g1 = *s.rbegin(); s.erase(g1);
        if (g1 < w) W2 = min(W2, W + w - g1);
        else if (s.size()) {
            int g2 = *s.rbegin();
            if (g2 < w) W2 = min(W2, W + w - g2);
        }
    }

    cout << (W < W2 && W2 != INT_MAX ? W2 : -1);
    return 0;
}
