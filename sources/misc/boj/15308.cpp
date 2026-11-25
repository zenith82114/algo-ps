/*
 * 경기과학고등학교 나는코더다 2017 송년대회
 * D. 비밀 요원
 * BOJ 15308
 *
 * planar graph dual, Floyd-Warshall
 * Date: 2023.4.9
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using point = vec2<int>;

struct line {
    static double t;
    double y0, m;
    int id;
    line(point p1, point p2, int id) : id(id) {
        if (p2 < p1) swap(p1, p2);
        assert(p1.x < p2.x);
        m = (double)(p2.y - p1.y) / (p2.x - p1.x);
        y0 = p1.y - m*p1.x;
    }
    bool operator<(const line& o) const {
        return y0 + m*t < o.y0 + o.m*t;
    }
};
double line::t = 0.;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;

    vector<point> pt(n+1);
    for (int u = 1; u <= n; ++u) cin >> pt[u];

    vector<vector<ii>> adj(n+1);
    vector<ll> wgt(m);
    for (int i = 0; i < m; ++i) {
        int u, v; cin >> u >> v >> wgt[i];
        adj[u].emplace_back(i, v);
        adj[v].emplace_back(i, u);
    }

    union_find uf(2*m); // auxiliary vertex [0, 2m) -> dual vertex

    for (int u = 1; u <= n; ++u) {
        const auto& o = pt[u];
        auto& nbr = adj[u];

        sort(nbr.begin(), nbr.end(), [&](const ii& a, const ii& b) {
            auto pa = pt[a.second], pb = pt[b.second];
            if ((o < pa) != (o < pb)) return pb < pa;
            return ccw(o, pa, pb) > 0;
        });

        int deg = nbr.size();
        for (int j = 0; j < deg; ++j) {
            auto [i1, v1] = nbr[j];
            auto [i2, v2] = nbr[(j+1)%deg];
            auto p1 = pt[v1], p2 = pt[v2];
            i1 = 2*i1 + 1; i2 *= 2;
            if (p1.x > o.x) i1 ^= 1;
            if (p1.x == o.x && p1.y < o.y) i1 ^= 1;
            if (p2.x > o.x) i2 ^= 1;
            if (p2.x == o.x && p2.y < o.y) i2 ^= 1;
            uf.merge(i1, i2);
        }
    }

    vector<int> sr; // sorted roots
    for (int i = 0; i < 2*m; ++i) {
        if (i == uf.root(i)) sr.push_back(i);
    }

    const auto get_dv = [&sr, &uf](int i) {
        return lower_bound(sr.begin(), sr.end(), uf.root(i)) - sr.begin();
    };

    int F = sr.size();
    assert(n - m + F == 2);

    vector<vector<ll> > dist(F, vector<ll>(F, LLONG_MAX>>1));
    for (int a = 0; a < F; ++a) dist[a][a] = 0;
    for (int i = 0; i < m; ++i) {
        int a = get_dv(2*i);
        int b = get_dv(2*i + 1);
        dist[a][b] = min(dist[a][b], wgt[i]);
        dist[b][a] = min(dist[b][a], wgt[i]);
    }
    for (int c = 0; c < F; ++c)
    for (int a = 0; a < F; ++a)
    for (int b = 0; b < F; ++b) {
        dist[a][b] = min(dist[a][b], dist[a][c] + dist[c][b]);
    }

    vector<pair<point, int>> evt;
    for (int u = 1; u <= n; ++u) evt.emplace_back(pt[u], u);
    int q; cin >> q;
    for (int k = 1; k <= q; ++k) {
        int x, y; cin >> x >> y;
        evt.emplace_back(point(x, y), -k);
    }
    sort(evt.begin(), evt.end());

    vector<int> dv(q+1);    // query id -> dual vertex
    set<line> bbst;
    vector<bool> chk(m);

    // dual vertex corresponding to the outer face of primal graph
    int f = min_element(pt.begin()+1, pt.end()) - pt.begin();
    dv[0] = get_dv(adj[f][0].first*2 + 1);

    for (const auto& [p, u] : evt) {
        if (u > 0) {    // primal vertex
            line::t = p.x - 0.5;
            for (const auto& [i, v] : adj[u]) {
                if (!chk[i]) continue;
                if (pt[u].x == pt[v].x) continue;
                bbst.erase(bbst.lower_bound(line(pt[u], pt[v], i)));
            }
            line::t = p.x + 0.5;
            for (const auto& [i, v] : adj[u]) {
                if (chk[i]) continue;
                if (pt[u].x == pt[v].x) continue;
                chk[i] = true;
                bbst.emplace(pt[u], pt[v], i);
            }
        } else {        // query point
            line::t = p.x;
            int k = -u;
            auto lb = bbst.lower_bound(line(p, point(p.x+1, p.y), 0));
            dv[k] = lb != bbst.end() ? get_dv((lb->id)*2 + 1) : dv[0];
        }
    }

    for (int k = 1; k <= q; ++k) {
        cout << dist[dv[k-1]][dv[k]] << '\n';
    }

    return 0;
}
