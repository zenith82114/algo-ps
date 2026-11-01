/*
 * ICPC, Regionals, Europe, Northwestern Europe Regional Contest, German Collegiate Programming Contest, GCPC 2018
 * M. Mountaineers
 * QOJ 3888
 *
 * disjoint sets, smaller to larger
 * Date: 2026.10.31
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ii = pair<int, int>;

int height[500][500];
set<int> qids[500*500];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m, q; cin >> n >> m >> q;

    struct event { int x, y; }; vector<event> evt;
    for (int x = 0; x < n; ++x)
    for (int y = 0; y < m; ++y) {
        cin >> height[x][y];
        evt.push_back({x, y});
    }
    sort(evt.begin(), evt.end(), [](event a, event b) {
        return height[a.x][a.y] < height[b.x][b.y];
    });

    vector<int> ans(q);

    for (int i = 0; i < q; ++i) {
        int x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
        --x1; --y1; --x2; --y2;
        if (x1 == x2 && y1 == y2) ans[i] = height[x1][y1];
        else {
            qids[x1*m + y1].emplace(i);
            qids[x2*m + y2].emplace(i);
        }
    }

    constexpr int dt[] {0,-1,0,1,0};
    union_find dsu(n*m);

    for (auto s = evt.begin(); s < evt.end();) {
        auto e = s;
        int h = height[s->x][s->y];
        while (e < evt.end() && h == height[e->x][e->y]) ++e;

        for (auto j = s; j < e; ++j) {
            auto [x, y] = *j;

            for (int k = 0; k < 4; ++k) {
                int nx = x + dt[k], ny = y + dt[k+1];
                if (nx < 0 || n == nx || ny < 0 || m == ny) continue;

                if (height[nx][ny] <= h) {
                    int a = dsu.root(x*m + y), b = dsu.root(nx*m + ny);
                    if (a == b) continue;
                    if (a != dsu.merge(a, b)) swap(a, b);

                    if (qids[a].size() < qids[b].size()) qids[a].swap(qids[b]);
                    for (int i : qids[b]) {
                        if (qids[a].count(i)) {
                            ans[i] = h;
                            qids[a].erase(i);
                        }
                        else qids[a].emplace(i);
                    }
                    qids[b].clear();
                }
            }
        }
        s = e;
    }

    for (int i = 0; i < q; ++i) cout << ans[i] << '\n';
    return 0;
}
