/*
 * ICPC, Regionals, Asia Pacific, Korea, Daejeon Nationalwide Internet Competition 2014
 * E. Highway
 * BOJ 10254
 *
 * rotating calipers
 * Date: 2023.6.5
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(9);

    int tc; cin >> tc;
    while (tc--) {
        int n; cin >> n;
        vector<point> pts(n); for (auto& p : pts) cin >> p;
        auto h = convex_hull(pts);
        n = h.size();
        if (n < 3) {
            cout << h[0] << ' ' << h[1] << '\n';
            continue;
        }

        auto A = [&](int i, int j, int k) {
            return cross(h[i%n], h[j%n], h[k%n]);
        };

        tuple<double,int,int> ans(-1,-1,-1);

        auto update = [&](int i, int j) {
            ans = max(ans, make_tuple(l2dist(h[i%n], h[j%n]), i%n, j%n));
        };

        for (int i = 0, j = 0; i < n; ++i) {
            j = max(j, i+1);
            while (A(i, i+1, j) < A(i, i+1, j+1)) ++j;
            update(i, j);
            update(i+1, j);
        }
        cout << h[get<1>(ans)] << ' ' << h[get<2>(ans)] << '\n';
    }

    return 0;
}
