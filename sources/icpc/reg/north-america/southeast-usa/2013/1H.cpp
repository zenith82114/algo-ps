/*
 * ICPC, Regionals, North America, 2013 Southeast USA Regional Programming Contest, Division 1
 * H. Triangles
 * JUNGOL 3678
 *
 * Bulldozer trick
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using point = vec2<int>;

struct orient {
    int i, j;
    vec2<int> v;

    orient(int i, int j, const point& a, const point& b) : i(i), j(j), v(b - a) {}

    bool operator<(const orient& o) const {
        int c = ccw(v, o.v);
        return c ? c > 0 : tie(i, j) < tie(o.i, o.j);
    }
    bool operator==(const orient& o) const {
        return ccw(v, o.v) == 0;
    }
};

int prod(const point& a, const point& b, const point& c) {
    return abs((b - a).cross(c - a));
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n;
    for (cin >> n; n; cin >> n) {
        vector<point> pt(n);
        for (auto& p : pt) cin >> p;
        sort(pt.begin(), pt.end());

        vector<orient> v;
        for (int i =   0; i < n; ++i)
        for (int j = i+1; j < n; ++j) {
            v.emplace_back(i, j, pt[i], pt[j]);
        }
        sort(v.begin(), v.end());

        vector<int> pos(n); iota(pos.begin(), pos.end(), 0);
        int ans_min = INT32_MAX, ans_max = 0;

        for (auto [i, j, _] : v) {
            swap(pos[i], pos[j]);
            swap(pt[pos[i]], pt[pos[j]]);

            int pi = pos[i], pj = pos[j];
            if (pi > pj) swap(pi, pj);

            if (pi > 0) {
                ans_min = min(ans_min, prod(pt[pi], pt[pj], pt[pi-1]));
                ans_max = max(ans_max, prod(pt[pi], pt[pj], pt[0]));
            }
            if (pj < n-1) {
                ans_min = min(ans_min, prod(pt[pi], pt[pj], pt[pj+1]));
                ans_max = max(ans_max, prod(pt[pi], pt[pj], pt[n-1]));
            }
        }

        cout << (ans_min/2)<<'.'<<(ans_min&1 ? 5 : 0) << ' ';
        cout << (ans_max/2)<<'.'<<(ans_max&1 ? 5 : 0) << '\n';
    }

    return 0;
}
