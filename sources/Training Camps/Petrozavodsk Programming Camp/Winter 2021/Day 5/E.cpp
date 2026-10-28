/*
 * Petrozavodsk Programming Camp, Winter 2021, Day 5: Almost Retired Dandelion Contest, ICPC Camp Contest 2
 * E. Smol Vertex Cover
 * Open Cup 2020/2021 Stage 11: Grand Prix of Nizhny Novgorod
 * E. Smol Vertex Cover
 * QOJ 961
 *
 * general maximum matching, 2-SAT
 * Date: 2026.10.11
 */

#include<bits/stdc++.h>
#include"library/general_matching.hpp"
#include"library/two_sat.hpp"
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    gm_graph gph(n+1);
    while (m--) {
        int x, y; cin >> x >> y;
        gph.add_edge(x, y);
    }

    int M = gph.maximum_matching();
    const auto& mate = gph.mate;

    two_sat sat(n);
    vector<char> val;

    auto del_clause = [&](int x, int y) {
        if (x < 0) x = sat.neg(-x);
        if (y < 0) y = sat.neg(-y);

        auto& enx = sat.adj[sat.neg(x)];
        int p = find(begin(enx), end(enx), y) - begin(enx);
        swap(enx[p], enx.back());
        enx.pop_back();

        auto& eny = sat.adj[sat.neg(y)];
        p = find(begin(eny), end(eny), x) - begin(eny);
        swap(eny[p], eny.back());
        eny.pop_back();
    };

    for (int x = 1; x <= n; ++x) {
        if (mate[x] == -1) sat.add_clause(-x, -x);
        if (x < mate[x]) sat.add_clause(-x, -mate[x]);

        for (int y : gph.adj[x]) {
            if (x < y) sat.add_clause(x, y);
        }
    }
    if (val = sat.solve(); !val.empty()) {
        cout << M << '\n';
        for (int x = 1; x <= n; ++x) if (val[x]) cout << x << ' ';
        cout << '\n';
        return 0;
    }

    for (int x = 1; x <= n; ++x) {
        if (mate[x] == -1) {
            del_clause(-x, -x);
            sat.add_clause(x, x);
            if (val = sat.solve(); !val.empty()) break;
            del_clause(x, x);
            sat.add_clause(-x, -x);
        }
        if (x < mate[x]) {
            int y = mate[x];

            del_clause(-x, -y);
            sat.add_clause(x, x);
            sat.add_clause(y, y);
            if (val = sat.solve(); !val.empty()) break;
            del_clause(x, x);
            del_clause(y, y);
            sat.add_clause(-x, -y);
        }
    }
    if (!val.empty()) {
        cout << (M+1) << '\n';
        for (int x = 1; x <= n; ++x) if (val[x]) cout << x << ' ';
        cout << '\n';
    }
    else cout << "not smol\n";

    return 0;
}
