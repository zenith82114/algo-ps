/*
 * ICPC, Regionals, Europe, Northeastern Europe Regional Contest, NEERC 2010
 * J. Jungle Outpost
 * BOJ 3527
 *
 * half plane intersection, binary search
 * Date: 2026.11.28
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<ll>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> p(n); for (auto& a : p) cin >> a;
    reverse(p.begin(), p.end());    // input is given in CW

    auto decide = [&](int k) {
        vector<halfplane<ll>> hp;
        for (int i = 0; i < n; ++i) {
            hp.emplace_back(p[i], p[(i+1)%n] - p[i]);
            hp.emplace_back(p[i], p[(i+k)%n] - p[i]);
        }
        return !halfplane_intersection(hp, true).empty();
    };
    int lo = 1, hi = n-1;
    while (lo+1 < hi) {
        int mid = (lo + hi)/2;
        (decide(mid) ? lo : hi) = mid;
    }
    cout << lo;
    return 0;
}
