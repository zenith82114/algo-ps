/*
 * Croatian Highschool Competitions in Informatics, 2009, Croatian Olympiad in Informatics 2009
 * B. POLICIJA
 * BOJ 1734
 *
 * block-cut tree, Euler tour, LCA
 * Date: 2026.11.23
 */

#include<bits/stdc++.h>
#include"library/bcc.hpp"
#include"library/static_rmq.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    bcc_graph gph(n+1);
    while (m--) {
        int x, y; cin >> x >> y;
        gph.add_edge(x, y, m);  // id unused
    }
    gph.build_bcf();
    const auto& bcf = gph.bcf;
    const int tn = bcf.size();

    vector<int> par(tn), dep(tn), itime(tn), otime(tn);
    vector<ii> et;

    auto dfs = [&](auto self, int x) -> void {
        itime[x] = et.size();
        et.emplace_back(dep[x], x);
        for (int y : bcf[x]) if (y != par[x]) {
            par[y] = x;
            dep[y] = dep[x] + 1;
            self(self, y);
            et.emplace_back(dep[x], x);
        }
        otime[x] = et.size()-1;
    };
    dfs(dfs, 1);

    static_rmq<ii> rmq(et);

    auto lca = [&](int x, int y) {
        int l = itime[x], r = itime[y];
        if (l > r) swap(l, r);
        return rmq.get_min(l, r).second;
    };

    auto is_anc = [&](int p, int x) {
        return itime[p] <= itime[x] && itime[x] <= otime[p];
    };

    auto on_path = [&](int x, int y, int a) {
        return is_anc(lca(x, y), a) && (is_anc(a, x) || is_anc(a, y));
    };

    int q; cin >> q;
    while (q--) {
        int t; cin >> t;
        if (t == 1) {
            int x, y, g1, g2; cin >> x >> y >> g1 >> g2;
            if (dep[g1] < dep[g2]) swap(g1, g2);
            int blk = par[g1];
            if (bcf[blk].size() > 2) cout << "yes\n";
            else cout << (on_path(x, y, blk) ? "no\n" : "yes\n");
        } else {
            int x, y, z; cin >> x >> y >> z;
            cout << (on_path(x, y, z) ? "no\n" : "yes\n");
        }
    }

    return 0;
}
