/*
 * ICPC, Regionals, Europe, Central Europe Regional Contest, CTU Open Contest 2011
 * G. Simple Polygon
 * QOJ 19482
 *
 * Shamos-Hoey alg.
 * Date: 2026.11.15
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;

using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (; n; cin >> n) {
        vector<point> p(n); for (auto& a : p) cin >> a;
        {
            auto q = p; sort(q.begin(), q.end());
            if (adjacent_find(q.begin(), q.end()) != q.end()) {
                cout << "NO\n"; continue;
            }
        }
        vector<pair<point, point>> s(n);
        for (int i = 0; i < n; ++i) s[i] = {p[i], p[(i+1)%n]};

        // allow shared endpoints; proper crosses and T-junctions are flagged
        auto bad = [](point a, point b, point c, point d) {
            bool shared = a == c || a == d || b == c || b == d;
            return intersects(a, b, c, d, shared);
        };

        auto [i, j] = intersects(s, bad);
        cout << (i == -1 ? "YES\n" : "NO\n");
    }
    return 0;
}
