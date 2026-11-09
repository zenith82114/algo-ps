/*
 * ICPC Japanese Alumni Group, JAG Spring Contest 2013
 * E. Minimum Spanning Tree
 * AtCoder
 *
 * HLD, segment tree
 * Date: 2026.11.7
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using iiii = tuple<int, int, int, int>;

array<vector<ii>, 100'001> mst;
array<int, 100'001> par, sz, ch_id, ch_dep, ch_pos, ord;
array<int, 200'000> edge_to_ord;

void dfs(int px, int x) {
    par[x] = px;
    sz[x] = 1;
    for (const auto& [y, i] : mst[x])
        if (y != px) dfs(x, y), sz[x] += sz[y];
}

void hld(int x, int ci, int cd, int cp, int& clk) {
    ch_id[x] = ci;
    ch_dep[x] = cd;
    ch_pos[x] = cp;
    ord[x] = clk++;

    int hy = 0, hi = 0;
    for (const auto& [y, i] : mst[x])
        if (y != par[x] && (!hy || sz[hy] < sz[y])) hy = y, hi = i;
    if (!hy) return;

    hld(hy, ci, cd, cp+1, clk);
    edge_to_ord[hi] = ord[hy];
    for (const auto& [y, i] : mst[x]) if (y != par[x] && y != hy) {
        hld(y, y, cd+1, 0, clk);
        edge_to_ord[i] = ord[y];
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, M; cin >> N >> M;
    vector<iiii> edges(M);
    for (int m = 0; m < M; ++m) {
        auto& [w, i, x, y] = edges[m];
        i = m; cin >> x >> y >> w;
    }

    ll W = 0;
    union_find dsu(N+1);
    sort(edges.begin(), edges.end());
    for (const auto& [w, i, x, y] : edges) if (!dsu.same(x, y)) {
        dsu.merge(x, y);
        W += w;
        mst[x].emplace_back(y, i);
        mst[y].emplace_back(x, i);
    }
    if (dsu.get_size(1) != N) {
        while (M--) cout << "-1\n";
        return 0;
    }

    dfs(0, 1);
    edge_to_ord.fill(-1);
    int clk = 0; hld(1, 1, 0, 0, clk);

    dual_segment_tree<int, int, ranges::min, ranges::min, numeric_limits<int>::max> segt(N+1, INT_MAX);
    for (auto [w, i, x, y] : edges) if (edge_to_ord[i] == -1) {
        while (ch_id[x] != ch_id[y]) {
            if (ch_dep[x] > ch_dep[y]) swap(x, y);
            segt.apply(ord[ch_id[y]], ord[y]+1, w);
            y = par[ch_id[y]];
        }
        if (ch_pos[x] > ch_pos[y]) swap(x, y);
        if (ord[x] < ord[y]) segt.apply(ord[x]+1, ord[y]+1, w);
    }

    vector<ll> ans(M, W);
    for (const auto& [w, i, x, y] : edges) if (edge_to_ord[i] != -1) {
        int r = segt.get(edge_to_ord[i]);
        ans[i] = (r != INT_MAX)? (ans[i] - w + r) : -1;
    }
    for (ll a : ans) cout << a << '\n';
    return 0;
}
