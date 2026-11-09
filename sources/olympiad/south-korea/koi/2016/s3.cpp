/*
 * 한국정보올림피아드, KOI 2016, 고등부 3. 트리
 * QOJ 23238
 *
 * Euler tour, LCA, segment tree
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
#include"library/static_rmq.hpp"
using namespace std;
using ii = pair<int, int>;
constexpr int MAXN = 2e5+4;

vector<int> chd[MAXN];
array<int, MAXN> t_in, t_out;
vector<ii> et;

void dfs(int x, int dep) {
    t_in[x] = et.size();
    et.emplace_back(dep, x);
    for (int y : chd[x]) {
        dfs(y, dep + 1);
        et.emplace_back(dep, x);
    }
    t_out[x] = et.size();
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    for (int x = 2; x <= n; ++x) {
        int px; cin >> px;
        chd[px].push_back(x);
    }

    dfs(1, 0);
    static_rmq<ii> rmq(et);

    segment_tree<int, plus{}, integral_constant<int, 0>{}> segt(2*n);

    auto lca = [&](int x, int y) {
        int l = t_in[x], r = t_in[y];
        if (l > r) swap(l, r);
        return rmq.get_min(l, r).second;
    };

    while (q--) {
        int x, y, op; cin >> x >> y >> op;
        int r = segt.prod(0, t_in[x] + 1) + segt.prod(0, t_in[y] + 1)
                - 2*segt.prod(0, t_in[lca(x, y)] + 1);
        cout << (r == 0 ? "YES\n" : "NO\n");
        if (op) {
            int z = r == 0 ? x : y;
            segt.set(t_in[z], +1);
            segt.set(t_out[z], -1);
        }
    }

    return 0;
}
