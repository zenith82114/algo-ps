/*
 * Balkan Olympiad in Informatics, BOI 2011 Day 1
 * A. 2circles
 * BOJ 5255
 *
 * binary search, half plane intersection, rotating calipers
 * Date: 2026.9.20
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ii = pair<int, int>;

using point = vec2<double>;
using vec = vec2<double>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> p(n);
    for (int i = 0; i < n; ++i) cin >> p[i];

    auto decide = [&](double r) {
        vector<halfplane<double>> hp;
        for (int i = 0; i < n; ++i) {
            vec d = (p[(i+1)%n] - p[i]).unit();
            point q = p[i] + r * d.perp();
            hp.emplace_back(q, d);
        }

        auto ker = halfplane_intersection(std::move(hp));
        int m = ker.size();
        if (m < 3) return false;
        vector<point> kerP;
        for (int i = 0; i < m; ++i) kerP.push_back(intersection(ker[i], ker[(i+1)%m]));

        auto [u, v] = farthest_pair(kerP);
        return l2dist(u, v) >= 2*r;
    };

    double lo = 0., hi = 3e7;
    while (lo + 1e-4 < hi) {
        double mid = (lo+hi)/2;
        (decide(mid) ? lo : hi) = mid;
    }
    cout << fixed << setprecision(3) << lo;
    return 0;
}
