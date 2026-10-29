/*
 * 한국정보올림피아드, KOI 2019 2차대회, 고등부 4. 고압선
 * QOJ 19929
 *
 * Bulldozer trick
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using point = vec2<int>;

struct orient {
    vec2<int> v;
    int i, j;
    bool prll;
    orient(int i, int j, const point& a, const point& b, bool prll)
    : v(b - a), i(i), j(j), prll(prll) {}

    bool operator<(const orient& o) const {
        int c = ccw(v, o.v);
        return c ? c > 0 : tie(i, j) < tie(o.i, o.j);
    }
    bool operator==(const orient& o) const {
        return ccw(v, o.v) == 0;
    }
};

double pv_dist(const point& a, const point& b, const point& c) {
    return abs((b - a).cross(c - a))/l2dist(a, b);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> pt(n);
    for (auto& p : pt) cin >> p;
    sort(pt.begin(), pt.end());

    vector<orient> v;
    for (int i =   0; i < n; ++i)
    for (int j = i+1; j < n; ++j) {
        v.emplace_back(i, j, pt[i], pt[j], true);
        point a = pt[i].perp();
        point b = pt[j].perp();
        if (!(a < b)) swap(a, b);
        v.emplace_back(i, j, a, b, false);
    }
    sort(v.begin(), v.end());

    vector<int> pos(n); iota(pos.begin(), pos.end(), 0);

    double ans = 0.;

    for (const auto& [v, i, j, prll] : v) {
        if (prll) {
            swap(pos[i], pos[j]);
            swap(pt[pos[i]], pt[pos[j]]);

            int pi = pos[i], pj = pos[j];
            if (pi > pj) swap(pi, pj);
            if (pi > 0) {
                ans = max(ans, pv_dist(pt[pi], pt[pj], pt[pi-1]));
            }
            if (pj < n-1) {
                ans = max(ans, pv_dist(pt[pi], pt[pj], pt[pj+1]));
            }
        }
        else if (abs(pos[i] - pos[j]) == 1) {
            ans = max(ans, l2dist(pt[pos[i]], pt[pos[j]]));
        }
    }

    cout << setprecision(9) << .5*ans;
    return 0;
}
