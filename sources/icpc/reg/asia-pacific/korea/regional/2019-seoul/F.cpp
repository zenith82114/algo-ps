/*
 * ICPC, Regionals, Asia Pacific, Korea, Asia Regional - Seoul 2019
 * F. Quadrilaterals
 * QOJ 10951
 *
 * Bulldozer trick
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;
using vec = vec2<int>;

struct orient {
    vec v;
    int i, j;

    orient(int i, int j, const point& a, const point& b) : v(b - a), i(i), j(j) {}

    bool operator<(const orient& o) const {
        int c = ccw(v, o.v);
        return c ? c > 0 : tie(i, j) < tie(o.i, o.j);
    }
    bool operator==(const orient& o) const {
        return ccw(v, o.v) == 0;
    }
};

ll prod(const point& a, const point& b, const point& c) {
    return (b - a).cross(c - a);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> p(n);
    for (auto& pi : p) cin >> pi;
    sort(begin(p), end(p));

    vector<orient> v;
    for (int i = 0; i < n; ++i)
    for (int j = i+1; j < n; ++j) v.emplace_back(i, j, p[i], p[j]);
    sort(begin(v), end(v));

    vector<int> loc(n); iota(begin(loc), end(loc), 0);

    ll min_area = LLONG_MAX;
    ll ans_cnvx = 0, ans_area = 0;

    for (const auto& [v, i, j] : v) {
        int k = min(loc[i], loc[j]);
        ans_cnvx += k*(n - k - 2);

        for (int i = max(0, k-2); i < k; ++i)
        for (int j = k+2; j < min(k+4, n); ++j) {
            ll area = abs(prod(p[k], p[k+1], p[i])) + abs(prod(p[k], p[k+1], p[j]));

            if (min_area > area) min_area = area, ans_area = 0;
            if (min_area == area) {
                bool convex = ((prod(p[i], p[j], p[k]) ^ prod(p[i], p[j], p[k+1])) < 0);
                ans_area += convex? 1 : 2;
            }
        }

        swap(loc[i], loc[j]);
        swap(p[loc[i]], p[loc[j]]);
    }

    cout << (ans_cnvx + ans_area);
    return 0;
}
