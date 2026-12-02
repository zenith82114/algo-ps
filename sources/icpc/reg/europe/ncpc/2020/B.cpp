/*
 * ICPC, Regionals, Europe, Nordic Collegiate Programming Contest, NCPC 2020
 * B. Big Brother
 * Petrozavodsk Programming Camp, Winter 2021, Day 3: Nordic+ Contest 2020
 * B. Big Brother
 * BOJ 21048
 *
 * half plane intersection
 * Date: 2026.12.2
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using point = vec2<double>;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    int n; cin >> n;
    vector<point> P(n); for (auto& p : P) cin >> p;
    reverse(P.begin(), P.end());    // input is CW

    vector<halfplane<double>> hp;
    for (int i = 0; i < n; ++i) hp.emplace_back(P[i], P[(i+1)%n] - P[i]);

    auto ker = halfplane_intersection(hp);
    int m = ker.size();
    vector<point> kerP;
    for (int i = 0; i < m; ++i) kerP.push_back(intersection(ker[i], ker[(i+1)%m]));
    cout << polygon_area(kerP)/2 << '\n';

    return 0;
}
