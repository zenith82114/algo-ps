/*
 * USA Computing Olympiad, USACO 2018 December Contest
 * Platinum 1. Balance Beam
 * BOJ 16760
 *
 * probability, convex hull
 * Date: 2026.12.16
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> p {{0, 0}, {n+1, 0}};
    for (int x = 1; x <= n; ++x) {
        int fx; cin >> fx;
        p.emplace_back(x, fx);
    }
    auto h = convex_hull(p);
    reverse(h.begin()+1, h.end());
    for (int x = 1, i = 0; x <= n; ++x) {
        if (x == h[i+1].x) ++i;
        ll a = h[i+1].cross(h[i]) + (ll)x * (h[i+1].y - h[i].y);
        ll b = h[i+1].x - h[i].x;
        cout << (100000ll*(a/b) + 100000ll*(a%b)/b) << '\n';
    }

    return 0;
}
