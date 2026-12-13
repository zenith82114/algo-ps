/*
 * 한국정보올림피아드, KOI 2016, 고등부 4. 먼 별
 * BOJ 13310
 *
 * rotating calipers, binary search
 * Date: 2026.12.13
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, T; cin >> n >> T;
    vector<vec2<int>> p(n), v(n);
    for (int i = 0; i < n; ++i) cin >> p[i] >> v[i];

    auto f = [&](int t) {
        vector<vec2<int>> q;
        for (int i = 0; i < n; ++i) q.push_back(p[i] + t*v[i]);
        auto [u, v] = farthest_pair(q);
        return l2dist_squared(u, v);
    };

    if (!T) {
        cout << 0 << '\n' << f(0); return 0;
    }
    if (f(T-1) > f(T)) {
        cout << T << '\n' << f(T); return 0;
    }
    int lo = 0, hi = T;
    while (lo+1 < hi) {
        int mid = (lo + hi)/2;
        (!mid || f(mid-1) > f(mid) ? lo : hi) = mid;
    }
    cout << lo << '\n' << f(lo);
    return 0;
}
