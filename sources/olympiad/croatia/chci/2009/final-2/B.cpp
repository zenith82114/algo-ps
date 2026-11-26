/*
 * Croatian Highschool Competitions in Informatics, 2009, Final Exam #2
 * A. DVAPRAVCA
 * BOJ 3121
 *
 * Bulldozer trick, segment tree (maximum subarray sum monoid)
 * Date: 2024.3.3
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
#include"library/segment_tree.hpp"
using namespace std;

struct point {
    int x, y, val;
    bool operator<(const point& o) const {
        return tie(x, y) < tie(o.x, o.y);
    }
};

struct orient {
    int i, j;
    vec2<int> v;

    orient(int i, int j, const point& a, const point& b)
    : i(i), j(j), v(b.x - a.x, b.y - a.y) {}

    bool operator<(const orient& o) const {
        int c = ccw(v, o.v);
        return c ? c > 0 : tie(i, j) < tie(o.i, o.j);
    }
    bool operator==(const orient& o) const {
        return ccw(v, o.v) == 0;
    }
};

struct S {
    int sum, lmx, rmx, mx;
    S(int v = 0) : sum(v), lmx(v), rmx(v), mx(v) {}
};
S op(S l, S r) {
    S s;
    s.sum = l.sum + r.sum;
    s.lmx = max(l.lmx, l.sum + r.lmx);
    s.rmx = max(r.rmx, r.sum + l.rmx);
    s.mx = max(max(l.mx, r.mx), l.rmx + r.lmx);
    return s;
}
S e() { return S(); }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> pt(n);
    for (auto& [x, y, val] : pt) {
        cin >> x >> y;
        char c; cin >> c;
        val = (c == 'R' ? +1 : -n);
    }
    sort(pt.begin(), pt.end());
    if (n == 1) {
        cout << max(0, pt[0].val);
        return 0;
    }

    vector<orient> v;
    for (int i =   0; i < n; ++i)
    for (int j = i+1; j < n; ++j) {
        v.emplace_back(i, j, pt[i], pt[j]);
    }
    sort(v.begin(), v.end());

    vector<int> pos(n); iota(pos.begin(), pos.end(), 0);

    segment_tree<S, op, e> segt(n);
    for (int i = 0; i < n; ++i) segt.set(i, pt[i].val);

    const int nC2 = v.size();
    int ans = 0;

    for (int st = 0, en = 0; st < nC2; st = en) {
        while (en < nC2 && v[st] == v[en]) ++en;
        for (int id = st; id < en; ++id) {
            int i = v[id].i, j = v[id].j;
            segt.set(pos[i], pt[pos[j]].val);
            segt.set(pos[j], pt[pos[i]].val);
            swap(pos[i], pos[j]);
            swap(pt[pos[i]], pt[pos[j]]);
        }
        ans = max(ans, segt.all_prod().mx);
    }
    cout << ans;
    return 0;
}
