#include<bits/stdc++.h>
#include"library/fenwick_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct tree {
    int n;
    vector<vector<int>> adj;
    vector<int> par, sz, ord, chtop, chdep, chpos;

    tree(int n) :
        n(n), adj(n), par(n), sz(n),
        ord(n), chtop(n), chdep(n), chpos(n) {}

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
        ord[x] = clk++;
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
            chunks.emplace_back(ord[chtop[y]], ord[y]);
            y = par[chtop[y]];
        }

        if (chpos[x] > chpos[y]) swap(x, y);
        chunks.emplace_back(ord[x], ord[y]);
        return chunks;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    tree T(n);
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        T.add_edge(x, y);
    }
    T.hld(0);

    fenwick_tree<ll> fw(n);
    for (int x = 0; x < n; ++x) fw.add(T.ord[x], a[x]);

    while (q--) {
        int op; cin >> op;
        if (op == 0) {
            int x, v; cin >> x >> v;
            fw.add(T.ord[x], v);
        }
        else {
            int x, y; cin >> x >> y;
            ll s = 0;
            for (auto [l, r] : T.path_chunks(x, y)) s += fw.sum(l, r);
            cout << s << '\n';
        }
    }

    return 0;
}
