/*
 * Baltic Olympiad in Informatics, BOI 2009 Day 2
 * A. Rectangle
 * JUNGOL 2451
 *
 * geometry, two pointers
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using point = vec2<int>;
using vect = vec2<int>;

struct elem {
    vect base, dir;

    bool operator<(const elem& o) const {
        if (base != o.base) return base < o.base;

        ll ns = dir.l2norm_squared(), other_ns = o.dir.l2norm_squared();
        if (ns != other_ns) return ns < other_ns;

        return dir.cross(o.dir) > 0;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> a(n);
    for (auto& ai : a) cin >> ai;

    vector<elem> v;
    for (int i = 0; i < n; ++i)
    for (int j = i + 1; j < n; ++j) {
        v.push_back({a[i] + a[j], a[i] - a[j]});
        auto& d = v.back().dir;
        if (d.y < 0 || (d.y == 0 && d.x < 0)) d = -d;
    }
    const int m = v.size();
    sort(begin(v), end(v));

    ll ans = 0;
    for (int s = 0, e = 0; s < m; s = e) {
        while (e < m &&
            v[s].base == v[e].base &&
            v[s].dir.l2norm_squared() == v[e].dir.l2norm_squared()) ++e;

        for (int i = s, j = s; j < e; ++i) {
            while (j < e && v[i].dir.dot(v[j].dir) > 0) {
                ans = max(ans, v[i].dir.cross(v[j].dir) / 2);
                ++j;
            }
            if (j < e) ans = max(ans, v[i].dir.cross(v[j].dir) / 2);
        }
    }

    cout << ans;
    return 0;
}
