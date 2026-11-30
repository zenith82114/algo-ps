/*
 * ICPC, Regionals, Asia Pacific, Japan, 2007 Asia Tokyo Regional Contest
 * I. Most Distant Point from the Sea
 * BOJ 3903
 *
 * half plane intersection, binary search
 * Date: 2026.11.27
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using point = vec2<double>;
using vec = vec2<double>;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout.precision(9);

    int n; cin >> n;
    for (; n; cin >> n) {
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
            return !ker.empty();
        };

        double lo = 0., hi = 2e4;
        while (lo + 1e-6 < hi) {
            double mid = (lo + hi)/2;
            (decide(mid) ? lo : hi) = mid;
        }
        cout << lo << '\n';
    }

    return 0;
}
