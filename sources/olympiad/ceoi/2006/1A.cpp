/*
 * Central Europe Olympiad in Informatics, CEOI 2006, Day 1
 * A. Antenna
 * BOJ 3333
 *
 * binary search, sweep
 * Date: 2026.12.20
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<double>;
using vec = vec2<double>;
const double PI2 = 2*acos(-1.);

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    int n, k; cin >> n >> k;
    vector<point> p(n); for (auto& a : p) cin >> a;
    point q;

    auto decide = [&](double r) {
        for (int i = 0; i < n; ++i) {
            vector<pair<double, int>> ev;
            int cnt = 1;
            for (int j = 0; j < n; ++j) if (i != j) {
                double d = l2dist(p[i], p[j]);
                if (d > 2*r) continue;
                double a = (p[j] - p[i]).angle();
                double b = acos(min(1., d/(2*r)));
                double s = a - b;
                if (s < 0) s += PI2;
                double e = s + 2*b;
                if (e >= PI2) e -= PI2, ++cnt;
                ev.emplace_back(s, -1); // ins
                ev.emplace_back(e, +1); // del
            }
            if (cnt >= k) {
                q = p[i] + r*vec(1, 0);
                return true;
            }
            if ((int)ev.size()/2 < k-1) continue;
            sort(ev.begin(), ev.end());
            for (auto [t, op] : ev) {
                cnt -= op;
                if (cnt >= k) {
                    q = p[i] + r*vec(cos(t), sin(t));
                    return true;
                }
            }
        }
        return false;
    };

    double lo = 0., hi = 2e4;
    while (lo + 1e-6 < hi) {
        double mid = (lo + hi)/2;
        (decide(mid) ? hi : lo) = mid;
    }
    decide(hi);
    cout << hi << '\n' << q;
    return 0;
}
