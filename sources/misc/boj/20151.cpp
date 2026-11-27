/*
 * 선분 교차 5
 * BOJ 20151
 *
 * Shamos-Hoey
 * Date: 2024.11.17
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
    vector<pair<point, point>> seg(n);
    for (auto& [u, v] : seg) cin >> u >> v;

    // allow shared endpoints; proper crosses and T-junctions are flagged
    auto bad = [](point a, point b, point c, point d) {
        bool shared = a == c || a == d || b == c || b == d;
        return intersects(a, b, c, d, shared);
    };
    cout << (intersects(seg, bad).first == -1 ? 0 : 1);

    return 0;
}
