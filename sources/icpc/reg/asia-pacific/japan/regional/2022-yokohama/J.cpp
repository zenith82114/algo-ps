/*
 * ICPC, Regionals, Asia Pacific, Japan, 2022 ICPC Asia Yokohama Regional Contest
 * J. Traveling Salesperson in an Island
 * BOJ 27425
 *
 * segment-polygon inclusion, Floyd-Warshall
 * Date: 2026.12.23
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;
constexpr int MAXV = 200;

double dist[MAXV][MAXV];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<point> a(n), b(m);
    for (auto& p : a) cin >> p;
    for (auto& p : b) cin >> p;
    {
        vector<point> v(a);
        v.insert(v.end(), b.begin(), b.end());
        for (int i = 0; i < n+m; ++i)
        for (int j = i+1; j < n+m; ++j) {
            dist[i][j] = dist[j][i] =
                inside_nonconvex(a, v[i], v[j]) ? l2dist(v[i], v[j]) : 1e9;
        }
    }
    for (int k = 0; k < n+m; ++k)
    for (int i = 0; i < n+m; ++i)
    for (int j = 0; j < n+m; ++j) {
        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
    }

    vector<int> e(m);
    for (int j = 0; j < m; ++j) {
        int i = 0;
        while (!on_segment(b[j], a[i], a[(i+1)%n])) ++i;
        e[j] = i;
    }
    vector<int> ord(m); iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int j1, int j2) {
        if (e[j1] != e[j2]) return e[j1] < e[j2];
        int i = e[j1];
        return on_segment(b[j1], a[i], b[j2]);
    });

    double ans = 0;
    for (int t = 0; t < m; ++t) {
        int j1 = ord[t], j2 = ord[(t+1)%m];
        ans += dist[n + j1][n + j2];
    }
    cout << fixed << setprecision(9) << ans;
    return 0;
}
