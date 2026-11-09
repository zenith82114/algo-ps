/*
 * 트리와 쿼리 1
 * QOJ 18804
 *
 * HLD, segment tree
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;
const int MAXN = 1e5 +4;

struct edge { int x, y, w; } edges[MAXN];
vector<int> gph[MAXN];
array<int, MAXN> par, sz, ch_id, ch_dep, ch_pos, st_idx;

int dfs(int px, int x) {
    par[x] = px;
    sz[x] = 1;
    for (int y : gph[x]) if (y != px) sz[x] += dfs(x, y);
    return sz[x];
}

void hld(int x, int ci, int cd, int cp) {
    static int clk = 0;
    ch_id[x] = ci;
    ch_dep[x] = cd;
    ch_pos[x] = cp;
    st_idx[x] = clk++;

    int hy = 0;
    for (int y : gph[x]) if (y != par[x] && (!hy || sz[y] > sz[hy])) hy = y;
    if (hy) hld(hy, ci, cd, cp+1);
    for (int y : gph[x]) if (y != par[x] && y != hy) hld(y, y, cd+1, 0);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int i = 1; i < n; ++i) {
        int x, y, w; cin >> x >> y >> w;
        gph[x].push_back(y);
        gph[y].push_back(x);
        edges[i] = { x, y, w };
    }

    par[1] = 0;
    sz[0] = 0;

    dfs(0, 1);
    hld(1, 1, 0, 0);

    segment_tree<int, ranges::max, integral_constant<int, 0>{}> segt(n);

    for (int i = 1; i < n; ++i) {
        auto& [x, y, w] = edges[i];

        if (ch_id[x] != ch_id[y]) {
            if (ch_dep[x] > ch_dep[y]) swap(x, y);
        }
        else if (ch_pos[x] > ch_pos[y]) swap(x, y);
        segt.set(st_idx[y], w);
    }

    int m; cin >> m;
    while (m--) {
        int q; cin >> q;

        if (q&1) {
            int i, w; cin >> i >> w;
            segt.set(st_idx[edges[i].y], w);
        }
        else {
            int x, y; cin >> x >> y;
            int ans = 0;

            while (ch_id[x] != ch_id[y]) {
                if (ch_dep[x] > ch_dep[y]) swap(x, y);
                ans = max(ans, segt.prod(st_idx[ch_id[y]], st_idx[y]+1));
                y = par[ch_id[y]];
            }
            if (ch_pos[x] > ch_pos[y]) swap(x, y);
            ans = max(ans, segt.prod(st_idx[x]+1, st_idx[y]+1));
            cout << ans << '\n';
        }
    }

    return 0;
}
