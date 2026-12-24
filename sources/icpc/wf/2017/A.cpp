/*
 * ICPC, World Finals, ACM-ICPC World Finals 2017
 * A. Airport Construction
 * BOJ 14633
 *
 * geometry
 * Date: 2026.12.24
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;
using vec = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> P(n); for (auto& a : P) cin >> a;
    double ans = 0;

    auto maxlen = [&](const point p, const vec d) {
        double len = 1e9;

        // exit at edge interior
        for (int k = 0; k < n; ++k) {
            auto a = P[k];
            auto e = P[(k+1)%n] - P[k];
            ll z = d.cross(e);
            if (z <= 0) continue;
            ll t = (a - p).cross(e), u = (a - p).cross(d);
            if (t > 0 && 0 < u && u < z) {
                len = min(len, d.l2norm() * t/z);
            }
        }

        // exit at vertex
        for (int k = 0; k < n; ++k) {
            auto a = P[k];
            if ((a - p).cross(d) != 0 || (a - p).dot(d) < 0) continue;
            auto e1 = P[k] - P[(k+n-1)%n];
            auto e2 = P[(k+1)%n] - P[k];
            auto c1 = e1.cross(d), c2 = e2.cross(d);
            if (e1.cross(e2) > 0 ? min(c1, c2) < 0 : max(c1, c2) < 0) {
                len = min(len, l2dist(p, P[k]));
            }
        }

        return len;
    };

    for (int i = 0; i < n; ++i)
    for (int j = i+1; j < n; ++j) {
        auto p = P[i];
        auto d = P[j] - P[i];
        ans = max(ans, maxlen(p, d) + maxlen(p, -d));
    }
    cout << fixed << setprecision(9) << ans;
    return 0;
}
