/*
 * 국제 메시 기구
 * BOJ 17429
 *
 * Euler tour, HLD, lazy segment tree
 * Date: 2023.1.7
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct hld_tree {
    int n;
    vector<vector<int>> adj;
    vector<int> par, sz, chtop, chdep, chpos, eti, eto;

    hld_tree(int n)
      : n(n), adj(n), par(n), sz(n),
        chtop(n), chdep(n), chpos(n), eti(n), eto(n) {}

    void add_edge(int x, int y) {
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    int dfs(int px, int x) {
        par[x] = px;
        sz[x] = 1;
        for (int y : adj[x]) if (y != px) sz[x] += dfs(x, y);
        return sz[x];
    }

    void hld(int x, int ci, int cd, int cp, int& clk) {
        eti[x] = clk++;
        chtop[x] = ci;
        chdep[x] = cd;
        chpos[x] = cp;

        int hy = -1;
        for (int y : adj[x]) {
            if (y != par[x] && (hy == -1 || sz[hy] < sz[y])) hy = y;
        }
        if (hy != -1) hld(hy, ci, cd, cp+1, clk);
        for (int y : adj[x]) {
            if (y != par[x] && y != hy) hld(y, y, cd+1, 0, clk);
        }
        eto[x] = clk;
    }

    void hld(int root) {
        par[root] = -1;
        dfs(-1, root);
        int clk = 0;
        hld(root, 0, 0, 0, clk);
    }

    vector<ii> path_chunks(int x, int y) {
        vector<ii> chunks;

        while (chtop[x] != chtop[y]) {
            if (chdep[x] > chdep[y]) swap(x, y);
            chunks.emplace_back(eti[chtop[y]], eti[y]);
            y = par[chtop[y]];
        }

        if (chpos[x] > chpos[y]) swap(x, y);
        chunks.emplace_back(eti[x], eti[y]);
        return chunks;
    }
};

struct S { uint sum, len; };
S op(S x, S y) { return S{x.sum + y.sum, x.len + y.len}; };
S e() { return S{0, 0}; };
struct F { uint a, b; };
S Map(F f, S x) { return S{f.a*x.sum + f.b*x.len, x.len}; };
F Compose(F f, F g) { return F{f.a*g.a, f.a*g.b + f.b}; };
F Id() { return F{1, 0}; };

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    hld_tree T(n+1);
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        T.add_edge(x, y);
    }

    T.hld(1);
    lazy_segment_tree<S, op, e, F, Map, Compose, Id> segt(vector<S>(n, {0, 1}));

    while (q--) {
        int op, x, y; uint v;
        cin >> op;

        if (op == 1) {
            cin >> x >> v;
            segt.apply(T.eti[x], T.eto[x], F{1, v});
        } else
        if (op == 2) {
            cin >> x >> y >> v;
            for (auto [i, j] : T.path_chunks(x, y)) {
                segt.apply(i, j+1, F{1, v});
            }
        } else
        if (op == 3) {
            cin >> x >> v;
            segt.apply(T.eti[x], T.eto[x], F{v, 0});
        } else
        if (op == 4) {
            cin >> x >> y >> v;
            for (auto [i, j] : T.path_chunks(x, y)) {
                segt.apply(i, j+1, F{v, 0});
            }
        } else
        if (op == 5) {
            cin >> x;
            cout << segt.prod(T.eti[x], T.eto[x]).sum << '\n';
        } else
        {
            cin >> x >> y;
            uint sum = 0;
            for (auto [i, j] : T.path_chunks(x, y)) {
                sum += segt.prod(i, j+1).sum;
            }
            cout << sum << '\n';
        }
    }

    return 0;
}
