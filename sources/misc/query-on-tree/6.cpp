/*
 * 트리와 쿼리 6
 * QOJ 18809
 *
 * HLD, BBST, centroid DnC
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;
const int MAXN = 1e5 +4;

array<vector<int>, MAXN> gph;
array<int, MAXN> par, sz, ch_no, vis, ivis;
bitset<MAXN> color; // 0,1 = B,W
set<int> color_set[MAXN][2];

int dfs(int px, int x) {
    par[x] = px;
    sz[x] = 1;
    for (int y : gph[x]) if (y != px) sz[x] += dfs(x, y);
    return sz[x];
}

void hld(int x, int cn) {
    static int clk = 0;
    ch_no[x] = cn;
    vis[x] = clk++;
    ivis[vis[x]] = x;

    int hy = 0;
    for (int y : gph[x]) {
        if (y != par[x] && sz[hy] < sz[y]) hy = y;
    }
    if (hy) hld(hy, cn);
    for (int y : gph[x]) {
        if (y != par[x] && y != hy) hld(y, y);
    }
}

int top(int x) {
    int k = !color[x];
    for (int y = x, cy = 0; y; y = par[cy]) {
        cy = ch_no[y];
        auto& s = color_set[cy][k];
        if (s.size()) {
            auto lb = s.lower_bound(vis[y]);
            if (lb != s.begin()) return ivis[*prev(lb) + 1];
        }
        if (par[cy] && color[par[cy]] == k) return cy;
    }
    return 1;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        gph[x].emplace_back(y);
        gph[y].emplace_back(x);
    }
    sz[0] = 0;
    dfs(0, 1);
    hld(1, 1);

    using tree = dual_segment_tree<int, int, plus{}, plus{}, integral_constant<int, 0>{}>;
    vector<int> init0(n), init1(n, 1);
    for (int x = 1; x <= n; ++x) {
        color_set[ch_no[x]][0].emplace(vis[x]);
        init0[vis[x]] = sz[x];
    }
    array<tree, 2> segt{ tree(init0), tree(init1) };

    auto add = [&](int k, int x, int y, int d) { segt[k].apply(vis[x], vis[y]+1, d); };
    auto query = [&](int k, int x) { return segt[k].get(vis[x]); };

    int m; cin >> m;
    while (m--) {
        int op, x; cin >> op >> x;
        if (op&1) {
            int k = !color[x];

            if (x != 1 && color[par[x]] != k) {
                int y = par[top(x)]; if (!y) y = 1;
                int z = par[x];

                int delta = -query(k^1, x);
                for (; ch_no[z] != ch_no[y]; z = par[ch_no[z]]) {
                    add(k^1, ch_no[z], z, delta);
                }
                add(k^1, y, z, delta);

                delta = query(k, x);
                add(k, par[x], par[x], delta);
            }

            color.flip(x);
            color_set[ch_no[x]][k].emplace(vis[x]);
            color_set[ch_no[x]][k^1].erase(vis[x]);

            if (x != 1 && color[par[x]] == k) {
                int y = par[top(x)]; if (!y) y = 1;
                int z = par[x];

                int delta = query(k, x);
                for (; ch_no[z] != ch_no[y]; z = par[ch_no[z]]) {
                    add(k, ch_no[z], z, delta);
                }
                add(k, y, z, delta);

                delta = -query(k^1, x);
                add(k^1, par[x], par[x], delta);
            }
        } else {
            cout << query(color[x], top(x)) << '\n';
        }
    }

    return 0;
}
