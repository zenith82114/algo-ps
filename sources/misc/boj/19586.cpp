/*
 * 신촌지역 대학생 프로그래밍 대회 동아리 연합 여름 대회 (SUAPC 2020) Div. 1
 * F. 울타리
 * BOJ 19586
 *
 * rotating calipers
 * Date: 2023.6.6
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;

using point = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout.precision(9);

    int n; cin >> n;
    vector<point> points(n); for (auto& p : points) cin >> p;
    auto hull = convex_hull(points);

    auto f = [&hull] (int i, int j, int k) {
        return cross(hull[i], hull[j], hull[k]);
    };
    auto g = [&hull] (int i, int j, int k) {
        return (hull[j] - hull[i]).dot(hull[k] - hull[i]);
    };

    int m = hull.size();
    auto nxt = [m](int i) { return i+1 < m ? i+1 : 0; };

    if (m > 2) {
        int j = 1;
        while (j < m && f(m-1, 0, j) < f(m-1, 0, j+1)) ++j;
        int k = 0;
        while (k < m && g(m-1, 0, k) < g(m-1, 0, k+1)) ++k;
        int l = j;
        while (l < m && g(0, m-1, l) < g(0, m-1, l+1)) ++l;

        double ans = DBL_MAX;
        for (int i = 0; i < m; ++i) {
            int ni = nxt(i);
            while (f(i, ni, j) < f(i, ni, nxt(j))) j = nxt(j);
            while (g(i, ni, k) < g(i, ni, nxt(k))) k = nxt(k);
            while (g(ni, i, l) < g(ni, i, nxt(l))) l = nxt(l);
            double h = f(i, ni, j) / l2dist(hull[i], hull[ni]);
            double w = (hull[ni] - hull[i]).dot(hull[k] - hull[l]) / l2dist(hull[i], hull[ni]);
            ans = min(ans, 2.*(h + w));
        }
        cout << ans;
    }
    else cout << 2*l2dist(hull[0], hull[1]);

    return 0;
}
