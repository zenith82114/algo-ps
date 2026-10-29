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
    point p;
    vect v;

    elem(const point& p, const vect& v): p(p), v(v) {}

    bool operator<(const elem& o) const {
        if (v != o.v) return v < o.v;
        return p.dot(v) < o.p.dot(o.v);
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> a(n);
    for (auto& p : a) cin >> p;

    vector<elem> b;
    for (const auto& i : a)
    for (const auto& j : a) if (i != j) {
        if (i.x < j.x && i.y <= j.y) b.emplace_back(i, j - i);
    }
    sort(begin(b), end(b));

    ll ans = 0;
    for (auto i = begin(b), j = begin(b); i < end(b); i = j) {
        auto ymin = i, ymax = i;
        for (; j < end(b) && i->v == j->v && i->p.dot(i->v) == j->p.dot(j->v); ++j) {
            if (j->p.y < ymin->p.y) ymin = j;
            if (j->p.y > ymax->p.y) ymax = j;
        }
        ans = max(ans, i->v.cross(ymax->p - ymin->p));
    }

    cout << ans;
    return 0;
}
