/*
 * Balkan Olympiad in Informatics, BOI 2011 Day 2
 * B. timeismoney
 * BOJ 5257
 *
 * convex hull, DnC
 * Date: 2026.12.1
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct edge { int u, v, x, y; };
struct point {
    ll X = 0, Y = 0;
    int a = 0, b = 0;
    bool operator<(const point& o) const {
        return X * Y < o.X * o.Y;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<edge> edges(m);
    for (auto& [u, v, x, y] : edges) cin >> u >> v >> x >> y;

    vector<int> ids(m); iota(ids.begin(), ids.end(), 0);
    vector<ll> cost(m);
    vector<int> mst;

    auto oracle = [&](ll a, ll b) {
        for (int i = 0; i < m; ++i) {
            cost[i] = a*edges[i].x + b*edges[i].y;
        }
        sort(ids.begin(), ids.end(),
            [&](int i, int j) { return cost[i] < cost[j]; }
        );

        union_find dsu(n);
        mst.clear();
        point p; p.a = a; p.b = b;
        for (int i : ids) {
            auto& e = edges[i];
            if (!dsu.same(e.u, e.v)) {
                dsu.merge(e.u, e.v);
                mst.push_back(i);
                p.X += e.x;
                p.Y += e.y;
            }
        }
        return p;
    };

    point L = oracle(1, 0);
    point R = oracle(0, 1);
    point best = min(L, R);

    auto dnc = [&](auto&& self, point l, point r) -> void {
        ll a = l.Y - r.Y;
        ll b = r.X - l.X;
        if (a <= 0 || b <= 0) return;

        point m = oracle(a, b);
        if (a*m.X + b*m.Y == a*l.X + b*l.Y) return;
        best = min(best, m);
        self(self, l, m);
        self(self, m, r);
    };
    dnc(dnc, L, R);

    cout << best.X << ' ' << best.Y << "\n\n";
    oracle(best.a, best.b);
    for (int i : mst) {
        cout << edges[i].u << ' ' << edges[i].v << '\n';
    }
    return 0;
}
