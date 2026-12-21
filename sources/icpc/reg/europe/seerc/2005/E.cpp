/*
 * ICPC, Regionals, Europe, Southeastern Europe Regional Contest, SEERC 2005
 * E. Mothy
 * BOJ 2125
 *
 * visibility graph, Dijkstra's
 * Date: 2026.12.21
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;

vector<point> p[300];
double w[302][302];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; point s, t; cin >> n >> s >> t;
    vector<point> q {s, t};
    for (int i = 0; i < n; ++i) {
        int k; cin >> k;
        p[i].resize(k); for (auto& a : p[i]) cin >> a;
        p[i] = convex_hull(p[i]);   // no CCW guarantee
        q.insert(q.end(), p[i].begin(), p[i].end());
    }
    int m = q.size();

    for (int u = 0; u < m; ++u)
    for (int v = u+1; v < m; ++v) {
        bool visible = true;
        for (int i = 0; i < n && visible; ++i) {
            visible = !intersects(p[i], q[u], q[v]);
        }
        w[u][v] = w[v][u] = (visible ? l2dist(q[u], q[v]) : -1);
    }

    vector<double> dist(m, 1e18); dist[0] = 0.;
    priority_queue<pair<double, int>> pq; pq.emplace(0, 0);
    while (!pq.empty()) {
        auto [du, u] = pq.top(); du = -du; pq.pop();
        if (dist[u] < du) continue;
        for (int v = 0; v < m; ++v) {
            if (w[u][v] >= 0 && dist[v] > du + w[u][v] + 1e-9) {
                dist[v] = du + w[u][v];
                pq.emplace(-dist[v], v);
            }
        }
    }
    if (dist[1] == 1e18) cout << -1;
    else cout << fixed << setprecision(9) << dist[1];
    return 0;
}
