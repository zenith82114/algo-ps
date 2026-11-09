/*
 * 한국정보올림피아드, KOI 2014, 고등부 4. 안전한 비상연락망
 * QOJ 23202
 *
 * minimum spanning tree, HLD, segment tree
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
const int MAXN = 1e5 + 4, MAXM = 3e5 + 4;

struct edge {
    int w, id, x, y;
    bool operator<(const edge& o) const {
        return tie(w, id, x, y) < tie(o.w, o.id, o.x, o.y);
    };
};

array<vector<ii>, MAXN> mst;
array<int, MAXN> par, sz, ch_id, ch_dep, ch_pos, ord;
array<int, MAXM> edge_to_ord;

void dfs(int px, int x) {
    par[x] = px;
    sz[x] = 1;
    for (const auto& [y, i] : mst[x]) if (y != px) {
        dfs(x, y); sz[x] += sz[y];
    }
}

void hld(int x, int ci, int cd, int cp) {
    static int clk = 0;
    ch_id[x] = ci;
    ch_dep[x] = cd;
    ch_pos[x] = cp;
    ord[x] = clk++;

    int hy = 0, hid = 0;
    for (const auto& [y, id] : mst[x]) {
        if (y != par[x] && (!hy || sz[hy] < sz[y])) hy = y, hid = id;
    }
    if (!hy) return;

    hld(hy, ci, cd, cp + 1);
    edge_to_ord[hid] = ord[hy];
    for (const auto& [y, id] : mst[x]) if (y != par[x] && y != hy) {
        hld(y, y, cd + 1, 0);
        edge_to_ord[id] = ord[y];
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<edge> edges(m);
    for (int i = 0; i < m; ++i) {
        auto& [w, id, x, y] = edges[i];
        id = i; cin >> x >> y >> w;
    }

    ll W = 0;
    union_find dsu(n + 1);
    sort(begin(edges), end(edges));
    for (const auto& [w, id, x, y] : edges) if (!dsu.same(x, y)) {
        dsu.merge(x, y);
        W += w;
        mst[x].emplace_back(y, id);
        mst[y].emplace_back(x, id);
    }

    dfs(0, 1);
    edge_to_ord.fill(-1);
    hld(1, 1, 0, 0);

    dual_segment_tree<int, int, ranges::min, ranges::min, numeric_limits<int>::max> segt(n+1, INT_MAX);
    for (auto [w, id, x, y] : edges) if (edge_to_ord[id] == -1) {
        while (ch_id[x] != ch_id[y]) {
            if (ch_dep[x] > ch_dep[y]) swap(x, y);
            segt.apply(ord[ch_id[y]], ord[y]+1, w);
            y = par[ch_id[y]];
        }
        if (ch_pos[x] > ch_pos[y]) swap(x, y);
        if (ord[x] < ord[y]) segt.apply(ord[x]+1, ord[y]+1, w);
    }

    vector<ll> ans(m, W);
    for (const auto& [w, id, x, y] : edges) if (edge_to_ord[id] != -1) {
        int r = segt.get(edge_to_ord[id]);
        ans[id] = (r != INT32_MAX) ? (W - w + r) : -1;
    }
    for (ll a : ans) cout << a << '\n';
    return 0;
}
